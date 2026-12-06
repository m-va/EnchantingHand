// hand_firmware: general firmware of the EnchantingHand palm board (Teensy 4.0) for PC programs and ROS 2.
// 8 servos (IDs 1-8: index 1-2, middle 3-4, ring 5-6, thumb 7-8), 2x Paxini PX6AX on the index (A) and
// thumb (B), STS3032 or HLS3606M servos.
//
// Every 12 ms it reads all servos and both sensors and (after the PC sends 'B') streams:
//   type 4 servo frame (8 servos), type 5 grip frame (grip state, forces, fingertip / PIP positions, mode),
//   type 1 sensor data; type 2 status every second; type 3 text messages.
// It takes commands from the PC (binary frames, see tools/handlib/hand_protocol.py):
//   0x10 servo targets (degrees from MiddlePos, deg/s), 0x11 torque on/off per servo,
//   0x12 grip: mode 0 = one finger (index on an object), 1 = pinch (index and thumb); target force, Kp, Ki
//        (also changes target / gains while gripping), 0x13 release, 0x14 recalibrate the sensors.
// Grip (HLS3606M only, as in grip_control / pinch_control): the fingers close slowly in position mode; on
// contact the thumb holds its position and the index switches to current mode; PI from the grip force
// (pinch: mean |F| of both sensors, one finger: |F| of the index) to the index closing current; safety stops.
// While a grip runs, position commands to the gripping servos are ignored.
// The servos start with the torque off; the PC switches it on (0x11). The single-letter commands of the
// other sketches still work in the Serial Monitor: g (pinch), r, F<N>, P<val>, I<val>, c, s, p, B, T.
//
// Compiled only; not tested on hardware. With HLS3606M check CURRENT_SIGN first (see grip_control).
//
// SPDX-License-Identifier: MIT

// ---- servo type: STS3032 (default) or HLS3606M ----
// #define SERVO_HLS3606M
#include <SPI.h>
#include "BoardServo.h"
#include "FingerKinematics.h"

// ---------------------------------------------------------------- hand
const int Side = 1;                // 1 = right hand, 2 = left hand (thumb pinch pose)
const int N_SERVOS = 8;
const int SERVO_ID[N_SERVOS] = {1, 2, 3, 4, 5, 6, 7, 8};
// middle position offsets (degrees), as in ah_demo's MiddlePos
const float MiddlePos[N_SERVOS] = {0, 0, 0, 0, 0, 0, 0, 0};
const int IDX = 0, THB = 6;        // first servo of the index (0, 1) and the thumb (6, 7) in the arrays
const int SENSOR_INDEX = 0;        // fingertip sensors: 0 = A (J1), 1 = B (J2)
const int SENSOR_THUMB = 1;

// poses: angles of the two servos (degrees from the middle position), as in ah_demo (OpenHand / Pinched)
const float IDX_OPEN[2] = {-30, 30}, IDX_PINCH[2] = {80, -80};
const float THB_OPEN[2] = {-30, 30};
const float THB_PINCH_R[2] = {-10, -80}, THB_PINCH_L[2] = {80, 10};

// ---------------------------------------------------------------- grip control (tune these)
float targetN = 1.0f;              // target grip force [N]
float Kp = 80.0f;                  // [mA per N]
float Ki = 300.0f;                 // [mA per N per second]
const float I_MIN_MA = 0;          // index closing current range of the PI output
const float I_MAX_MA = 800;        // stall current of the HLS3606M is about 1300 mA
const float CURRENT_SIGN = +1;     // set to -1 if a positive closing current opens the index
const float K_ABD = 15.0f;         // index sideways hold [mA per degree]
const float I_ABD_MAX_MA = 300;
const float F_CONTACT_N = 0.3f;    // contact detection (|F|) during the approach
const float F_ABORT_N = 8.0f;      // safety stop (grip force)
const float FLEX_LIMIT_DEG = 85;   // safety stop: index closed this far while gripping
const uint32_t GRIP_TIMEOUT_MS = 30000;
const u16 THUMB_HOLD_LIMIT = 200;  // thumb current limit while holding its position (6.5 mA units, 1.3 A)

const float OPEN_SPEED = 6.0f, APPROACH_SPEED = 1.5f;   // rad/s
const u16 APPROACH_LIMIT = 80;     // current limit while approaching, 6.5 mA units (80 = 520 mA)
const uint32_t APPROACH_TIMEOUT_MS = 5000;

// ---------------------------------------------------------------- Paxini sensor generation
#define PAXINI_GEN 4           // 4 = PX6AX GEN4, 3 = PX6AX GEN3

static const uint32_t SPI_HZ = 1000000;
static const SPISettings PX_SPI(SPI_HZ, MSBFIRST, SPI_MODE3);

enum ReadResult { RD_OK, RD_CRC, RD_NORESP };

struct Sensor {
  const char *name;
  uint8_t cs1, cs2, cs3;
  uint32_t ok, crcErr, noResp;
};
static Sensor sensors[2] = {
  {"A", 3, 4, 5, 0, 0, 0},
  {"B", 6, 7, 8, 0, 0, 0},
};

#if PAXINI_GEN == 4
static const uint16_t N_TAXELS = 85;
static const uint16_t ADDR_RESULTANT = 20050;
static const uint16_t LEN_RESULTANT = 6;
#elif PAXINI_GEN == 3
static const uint16_t N_TAXELS = 52;
static const uint16_t ADDR_RESULTANT = 1008;
static const uint16_t LEN_RESULTANT = 3;
#else
#error "PAXINI_GEN must be 3 or 4"
#endif
static const uint16_t ADDR_ARRAY = 1038;
static const uint16_t ADDR_RECALIB = 3;

static const int PIN_VSENSE = 14;
static const int PIN_PD_PG = 15;

static uint8_t buf[600];

static const uint8_t auchCRCLo[] = {
  0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04,
  0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8,
  0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
  0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3, 0x11, 0xD1, 0xD0, 0x10,
  0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
  0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
  0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C,
  0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26, 0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0,
  0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
  0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
  0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C,
  0xB4, 0x74, 0x75, 0xB5, 0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
  0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54,
  0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98,
  0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
  0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80, 0x40};

static uint8_t crc8_cal(const uint8_t *p, uint32_t n) {
  uint8_t crc = 0xFF;
  while (n--) crc = auchCRCLo[crc ^ *p++];
  return crc;
}

static void csSelect(const Sensor &s) {
  digitalWriteFast(s.cs3, LOW);
  digitalWriteFast(s.cs2, HIGH);
  digitalWriteFast(s.cs1, HIGH);
}
static void csRelease(const Sensor &s) {
  digitalWriteFast(s.cs3, HIGH);
  digitalWriteFast(s.cs2, HIGH);
  digitalWriteFast(s.cs1, HIGH);
}

static ReadResult pxRead(Sensor &s, uint16_t addr, uint16_t len) {
  if ((size_t)len + 7 > sizeof(buf)) return RD_NORESP;
  buf[0] = 0x7B | 0x80;
  buf[1] = addr & 0xFF;
  buf[2] = addr >> 8;
  buf[3] = len & 0xFF;
  buf[4] = len >> 8;
  SPI.beginTransaction(PX_SPI);
  csSelect(s);
  delayMicroseconds(8);
  for (int i = 0; i < 5; i++) SPI.transfer(buf[i]);
  delayMicroseconds(25);
  for (int i = 0; i < len + 2; i++) buf[5 + i] = SPI.transfer(0x00);
  delayMicroseconds(25);
  csRelease(s);
  SPI.endTransaction();
  delayMicroseconds(8);
  bool allFF = true, all00 = true;
  for (int i = 5; i < 5 + len + 2; i++) {
    if (buf[i] != 0xFF) allFF = false;
    if (buf[i] != 0x00) all00 = false;
  }
  if (allFF || all00) { s.noResp++; return RD_NORESP; }
  if (crc8_cal(buf, 5 + 1 + len + 1) != 0) { s.crcErr++; return RD_CRC; }
  s.ok++;
  return RD_OK;
}

static void pxWrite(Sensor &s, uint16_t addr, const uint8_t *data, uint16_t len) {
  uint8_t w[16];
  if ((size_t)len + 6 > sizeof(w)) return;
  w[0] = 0x79 & 0x7F;
  w[1] = addr & 0xFF;
  w[2] = addr >> 8;
  w[3] = len & 0xFF;
  w[4] = len >> 8;
  memcpy(w + 5, data, len);
  w[5 + len] = crc8_cal(w, 5 + len);
  SPI.beginTransaction(PX_SPI);
  csSelect(s);
  delayMicroseconds(8);
  for (int i = 0; i < 6 + len; i++) SPI.transfer(w[i]);
  delayMicroseconds(25);
  csRelease(s);
  SPI.endTransaction();
  delayMicroseconds(8);
}

static bool readResultant(Sensor &s, int16_t f[3]) {
  if (pxRead(s, ADDR_RESULTANT, LEN_RESULTANT) != RD_OK) return false;
#if PAXINI_GEN == 4
  for (int j = 0; j < 3; j++) f[j] = (int16_t)(buf[6 + 2 * j] | (buf[7 + 2 * j] << 8));
#else
  f[0] = (int8_t)buf[6] * 2;
  f[1] = (int8_t)buf[7] * 2;
  f[2] = -(int16_t)buf[8] * 2;
#endif
  return true;
}

// ---------------------------------------------------------------- servos and finger geometry
BoardServo sc;

struct Servo {
  int id;
  float middle;     // degrees
  int16_t goal;     // raw goal position (2048 = centre), -1 = none (torque off / current mode)
  bool torque;
  bool ok;
  int16_t pos, speed, load, current;
  uint8_t volt, temp;
  uint32_t okCount, errCount;
};
static Servo servos[N_SERVOS];

static void readServos() {
  for (auto &s : servos) {
    s.ok = sc.Update(s.id);
    if (!s.ok) { s.errCount++; continue; }
    s.okCount++;
    s.pos = sc.ReadPos(-1);
    s.speed = sc.SpeedSteps();
    s.load = sc.ReadLoad(-1);
    s.current = sc.ReadCurrent(-1);
    s.volt = sc.ReadVoltage(-1);
    s.temp = sc.ReadTemper(-1);
  }
}

static float relDeg(int k) { return servoDeg(servos[k].pos) - servos[k].middle; }   // int: Arduino prototypes
// index: closing turns its first servo up and the second down; sideways turns both the same way
static float flexDeg() { return (relDeg(IDX) - relDeg(IDX + 1)) / 2; }
static float abdDeg() { return (relDeg(IDX) + relDeg(IDX + 1)) / 2; }

static void setTorque(int k, bool on) {
  sc.EnableTorque(servos[k].id, on);
  servos[k].torque = on;
  if (!on) servos[k].goal = -1;
}

// position mode, one servo: angle from its middle position [deg], speed [deg/s] (0 = maximum)
static void moveServo(int k, float deg, float speedDps, u16 limit) {
  Servo &s = servos[k];
  if (!s.torque) setTorque(k, true);
  s.goal = servoPos(s.middle + deg);
  sc.MoveTo(s.id, s.goal, (u16)lroundf(speedDps * 4096.0f / 360.0f), 0, limit);
}

// two servos of a finger: k = first servo, angles relative to the middle positions, speed in rad/s
[[maybe_unused]] static void moveFinger(int k, const float a[2], float speed, u16 limit) {
  for (int j = 0; j < 2; j++) moveServo(k + j, a[j], speed * 180.0f / PI, limit);
}

// ---------------------------------------------------------------- fingertip positions
static FingerKinematics fkIndex, fkThumb;
static FingerPose poseIndex, poseThumb;
static bool fkOk[2] = {false, false};

static void updateKinematics() {
  fkOk[0] = servos[IDX].ok && servos[IDX + 1].ok && fkIndex.forward(relDeg(IDX), relDeg(IDX + 1), poseIndex);
  fkOk[1] = servos[THB].ok && servos[THB + 1].ok && fkThumb.forward(relDeg(THB), relDeg(THB + 1), poseThumb);
}

[[maybe_unused]] static const float *thumbPinch() { return Side == 1 ? THB_PINCH_R : THB_PINCH_L; }

// ---------------------------------------------------------------- grip controller
enum State : uint8_t { ST_IDLE = 0, ST_APPROACH = 1, ST_GRIP = 2, ST_RELEASE = 3 };
enum GripMode : uint8_t { MODE_ONE_FINGER = 0, MODE_PINCH = 1 };
static State state = ST_IDLE;
static uint8_t mode = MODE_PINCH;
static elapsedMillis tState;

static float fIndex = 0, fThumb = 0;   // |F| of the two fingertip sensors [N]
static bool okIndex = false, okThumb = false;
static float force = 0;                // grip force [N]: pinch = mean of the two, one finger = index
[[maybe_unused]] static int badCount = 0;
static float iFlex = 0;
[[maybe_unused]] static float integ = 0, iAbd = 0;
static float iCmd[2] = {0, 0};         // index servo current commands [mA]
[[maybe_unused]] static float abdRef = 0;

static void sendText(const char *msg);

// servos the grip controller drives (position commands to them are ignored while a grip runs)
static bool owned(int k) {
  if (state == ST_IDLE) return false;
  if (k == IDX || k == IDX + 1) return true;
  return mode == MODE_PINCH && (k == THB || k == THB + 1);
}

[[maybe_unused]] static void setState(int newState, const char *why) {   // int: Arduino prototypes come before the enum
  state = (State)newState;
  tState = 0;
  char line[96];
  static const char *names[] = {"idle", "approach", "grip", "release"};
  snprintf(line, sizeof(line), "# %s%s%s", names[state], why ? ": " : "", why ? why : "");
  sendText(line);
}

#if defined(SERVO_HLS3606M)
static void release(const char *why) {
  for (int k = 0; k < 2; k++) sc.SetCurrent(servos[IDX + k].id, 0);
  for (int k = 0; k < 2; k++) sc.PositionMode(servos[IDX + k].id);
  moveFinger(IDX, IDX_OPEN, OPEN_SPEED, HLS_CURRENT_LIMIT);
  if (mode == MODE_PINCH) moveFinger(THB, THB_OPEN, OPEN_SPEED, HLS_CURRENT_LIMIT);
  iFlex = iAbd = integ = 0;
  iCmd[0] = iCmd[1] = 0;
  setState(ST_RELEASE, why);
}

static void startApproach(int newMode) {
  if (state == ST_GRIP || state == ST_APPROACH) return;
  mode = (uint8_t)newMode;
  for (int k = 0; k < 2; k++) sc.PositionMode(servos[IDX + k].id);
  moveFinger(IDX, IDX_PINCH, APPROACH_SPEED, APPROACH_LIMIT);
  if (mode == MODE_PINCH) moveFinger(THB, thumbPinch(), APPROACH_SPEED, APPROACH_LIMIT);
  badCount = 0;
  setState(ST_APPROACH, mode == MODE_PINCH ? "pinch" : "one finger");
}

static void startGrip(const char *who) {
  if (mode == MODE_PINCH) {      // thumb: stop where it is and hold that position
    for (int k = THB; k < THB + 2; k++) {
      Servo &s = servos[k];
      s.goal = s.pos;
      sc.MoveTo(s.id, s.goal, 0, 0, THUMB_HOLD_LIMIT);
    }
  }
  abdRef = abdDeg();             // index: current mode, starting from the closing current it already uses
  float cur = ((float)servos[IDX].current - (float)servos[IDX + 1].current) / 2 * CURRENT_MA_PER_UNIT * CURRENT_SIGN;
  integ = constrain(cur, I_MIN_MA, I_MAX_MA);
  for (int k = 0; k < 2; k++) { sc.CurrentMode(servos[IDX + k].id); servos[IDX + k].goal = -1; }
  setState(ST_GRIP, who);
}

static void gripStep(float dt) {
  bool servoOk = servos[IDX].ok && servos[IDX + 1].ok;
  bool sensorOk = okIndex;
  if (mode == MODE_PINCH) {
    servoOk = servoOk && servos[THB].ok && servos[THB + 1].ok;
    sensorOk = sensorOk && okThumb;
  }
  badCount = (sensorOk && servoOk) ? 0 : badCount + 1;
  if (badCount > 5) { release("lost sensor or servo data"); return; }
  if (force > F_ABORT_N) { release("grip force over F_ABORT_N"); return; }
  if (flexDeg() > FLEX_LIMIT_DEG) { release("index closed past FLEX_LIMIT_DEG (no object?)"); return; }
  if (tState > GRIP_TIMEOUT_MS) { release("GRIP_TIMEOUT_MS"); return; }

  float e = targetN - force;
  float u = Kp * e + integ;
  if (!((u >= I_MAX_MA && e > 0) || (u <= I_MIN_MA && e < 0))) integ += Ki * e * dt;
  integ = constrain(integ, I_MIN_MA, I_MAX_MA);
  iFlex = constrain(Kp * e + integ, I_MIN_MA, I_MAX_MA);
  iAbd = constrain(-K_ABD * (abdDeg() - abdRef), -I_ABD_MAX_MA, I_ABD_MAX_MA);

  iCmd[0] = CURRENT_SIGN * (iFlex + iAbd);
  iCmd[1] = CURRENT_SIGN * (-iFlex + iAbd);
  for (int k = 0; k < 2; k++) sc.SetCurrent(servos[IDX + k].id, iCmd[k]);
}

static void controlStep(float dt) {
  switch (state) {
    case ST_IDLE: break;
    case ST_APPROACH:
      if (okIndex && fIndex > F_CONTACT_N) startGrip("contact on the index");
      else if (mode == MODE_PINCH && okThumb && fThumb > F_CONTACT_N) startGrip("contact on the thumb");
      else if (flexDeg() > (IDX_PINCH[0] - IDX_PINCH[1]) / 2 - 3) release("closed without contact");
      else if (tState > APPROACH_TIMEOUT_MS) release("APPROACH_TIMEOUT_MS");
      break;
    case ST_GRIP: gripStep(dt); break;
    case ST_RELEASE:
      if (tState > 800) setState(ST_IDLE, nullptr);
      break;
  }
}
#else
// STS3032: no current mode, so no grip control
static void release(const char *) {}
static void startApproach(int) { sendText("# grip needs HLS3606M servos (current mode)"); }
static void controlStep(float) {}
#endif

// ---------------------------------------------------------------- stream (same framing as paxini_test)
//   type 1 data, 2 status, 3 text: as paxini_test
//   type 4 servo : as finger_monitor, 8 servos; phase = grip state; goal = -1 with the torque off / in current mode
//   type 5 grip  : as pinch_control (force = grip force, iFlex / iCmd / angles = index, |F| index and thumb,
//                  fingertip and PIP positions), plus the grip mode (0 one finger, 1 pinch)
static bool paused = false;
static bool binaryMode = false;
static uint32_t seq = 0;

static const uint16_t SENSOR_BLOCK = 1 + 6 + N_TAXELS * 3;
static uint8_t frame[8 + 2 * SENSOR_BLOCK];

static void sendFrame(uint8_t type, const uint8_t *payload, uint16_t len) {
  uint8_t h[5] = {0xA5, 0x5A, type, (uint8_t)(len & 0xFF), (uint8_t)(len >> 8)};
  uint8_t crc = 0xFF;
  for (int i = 2; i < 5; i++) crc = auchCRCLo[crc ^ h[i]];
  for (int i = 0; i < len; i++) crc = auchCRCLo[crc ^ payload[i]];
  Serial.write(h, 5);
  Serial.write(payload, len);
  Serial.write(crc);
}

static void sendText(const char *msg) {
  if (binaryMode) sendFrame(3, (const uint8_t *)msg, strlen(msg));
  else Serial.println(msg);
}

static void put16(uint8_t *p, uint16_t v) { p[0] = v; p[1] = v >> 8; }
static void put32(uint8_t *p, uint32_t v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static int16_t clamp16(float v) { return (int16_t)constrain(lroundf(v), -32768L, 32767L); }

// Reads both sensors (resultant + taxels) into `frame` and computes |F| of each and the grip force.
static void readSensors() {
  uint8_t *p = frame + 8;
  okIndex = okThumb = false;
  for (int k = 0; k < 2; k++) {
    Sensor &s = sensors[k];
    uint8_t flags = 0;
    memset(p, 0, SENSOR_BLOCK);
    int16_t f[3];
    if (readResultant(s, f)) {
      flags |= 1;
      for (int j = 0; j < 3; j++) put16(p + 1 + 2 * j, f[j]);
      float mag = sqrtf((float)f[0] * f[0] + (float)f[1] * f[1] + (float)f[2] * f[2]) * 0.05f;
      if (k == SENSOR_INDEX) { fIndex = mag; okIndex = true; }
      if (k == SENSOR_THUMB) { fThumb = mag; okThumb = true; }
    }
    if (binaryMode && pxRead(s, ADDR_ARRAY, N_TAXELS * 3) == RD_OK) { flags |= 2; memcpy(p + 7, buf + 6, N_TAXELS * 3); }
    p[0] = flags;
    p += SENSOR_BLOCK;
  }
  force = mode == MODE_PINCH ? (fIndex + fThumb) / 2 : fIndex;
}

static void sendServo() {
  uint8_t p[10 + N_SERVOS * 14];
  put32(p, seq);
  put32(p + 4, micros());
  p[8] = state;
  p[9] = N_SERVOS;
  uint8_t *q = p + 10;
  for (auto &s : servos) {
    q[0] = s.id;
    q[1] = (s.ok ? 1 : 0) | (s.torque ? 2 : 0) | (s.goal >= 0 ? 4 : 0);
    put16(q + 2, s.goal);
    put16(q + 4, s.pos);
    put16(q + 6, s.speed);
    put16(q + 8, s.load);
    put16(q + 10, s.current);
    q[12] = s.volt;
    q[13] = s.temp;
    q += 14;
  }
  sendFrame(4, p, sizeof(p));
}

static void sendGrip() {
  uint8_t p[9 + 24 * 2];
  put32(p, seq);
  put32(p + 4, micros());
  p[8] = state;
  int16_t v[11] = {clamp16(targetN * 100), clamp16(force * 100), clamp16(iFlex), clamp16(iCmd[0]), clamp16(iCmd[1]),
                   clamp16(flexDeg() * 10), clamp16(abdDeg() * 10), clamp16(Kp * 10), clamp16(Ki * 10),
                   clamp16(fIndex * 100), clamp16(fThumb * 100)};
  for (int i = 0; i < 11; i++) put16(p + 9 + 2 * i, v[i]);
  const FingerPose *poses[2] = {&poseIndex, &poseThumb};
  uint8_t *q = p + 9 + 11 * 2;
  for (int part = 0; part < 2; part++)          // 0: fingertips, 1: PIP axes
    for (int f = 0; f < 2; f++)
      for (int j = 0; j < 3; j++) {
        float val = part == 0 ? poses[f]->tip[j] : poses[f]->pipPt[j];
        put16(q, fkOk[f] ? clamp16(val * 10) : (int16_t)-32768);
        q += 2;
      }
  put16(q, mode);
  sendFrame(5, p, sizeof(p));
}

static void sendData() {
  put32(frame, seq++);
  put32(frame + 4, micros());
  sendFrame(1, frame, sizeof(frame));
}

static void sendStatus() {
  uint8_t p[3 + 24];
  uint16_t mv = (uint16_t)(analogRead(PIN_VSENSE) * 3300.0f / 1023.0f * 5.7f);
  put16(p, mv);
  p[2] = digitalRead(PIN_PD_PG);
  for (int k = 0; k < 2; k++) {
    put32(p + 3 + 12 * k, sensors[k].ok);
    put32(p + 7 + 12 * k, sensors[k].crcErr);
    put32(p + 11 + 12 * k, sensors[k].noResp);
  }
  sendFrame(2, p, sizeof(p));
}

static void printStatus() {
  float vin = analogRead(PIN_VSENSE) * 3.3f / 1023.0f * 57.0f / 10.0f;
  char line[160];
  snprintf(line, sizeof(line), "# power: VIN_RAW = %.2f V, PD_PG = %s", vin,
           digitalRead(PIN_PD_PG) ? "HIGH (no PD)" : "LOW (PD OK)");
  sendText(line);
  for (auto &s : sensors) {
    snprintf(line, sizeof(line), "# sensor %s: ok=%lu crc_err=%lu no_response=%lu", s.name, s.ok, s.crcErr, s.noResp);
    sendText(line);
  }
  for (auto &s : servos) {
    snprintf(line, sizeof(line), "# servo %d: ok=%lu no_reply=%lu", s.id, s.okCount, s.errCount);
    sendText(line);
  }
  snprintf(line, sizeof(line), "# target %.2f N, Kp %.1f mA/N, Ki %.1f mA/N/s", targetN, Kp, Ki);
  sendText(line);
}

static void recalibrate() {
  if (state != ST_IDLE) { sendText("# recalibrate only while idle (nothing touching the sensors)"); return; }
  uint8_t one = 1;
  for (auto &s : sensors) pxWrite(s, ADDR_RECALIB, &one, 1);
  delay(1000);
  sendText("# recalibrated");
}

static void printText() {   // text mode, 10 Hz
  static const char *names[] = {"idle", "approach", "grip", "release"};
  Serial.printf("%-8s grip %6.2f / %5.2f N (index %5.2f, thumb %5.2f)  iFlex %6.0f mA |", names[state], force, targetN,
                okIndex ? fIndex : NAN, okThumb ? fThumb : NAN, iFlex);
  for (int k = 0; k < N_SERVOS; k++) {
    if (servos[k].ok) Serial.printf(" %6.1f", relDeg(k));
    else Serial.print("     --");
  }
  Serial.println();
}

// ---------------------------------------------------------------- commands
static void setGains(float target, float kp, float ki) {   // NAN = unchanged
  if (!isnan(target)) targetN = constrain(target, 0.0f, F_ABORT_N * 0.8f);
  if (!isnan(kp)) Kp = max(kp, 0.0f);
  if (!isnan(ki)) Ki = max(ki, 0.0f);
}

// binary command frames from the PC (hand_protocol.py)
static void binaryCommand(uint8_t type, const uint8_t *p, uint16_t len) {
  switch (type) {
    case 0x10:   // servo targets: mask u8, 8x (target int16 0.1 deg, speed u16 deg/s)
      if (len < 1 + 4 * N_SERVOS) return;
      for (int k = 0; k < N_SERVOS; k++) {
        if (!(p[0] >> k & 1) || owned(k)) continue;
        int16_t t = (int16_t)(p[1 + 4 * k] | p[2 + 4 * k] << 8);
        uint16_t v = p[3 + 4 * k] | p[4 + 4 * k] << 8;
        moveServo(k, t * 0.1f, v, HLS_CURRENT_LIMIT);
      }
      break;
    case 0x11:   // torque: mask u8, on-bits u8
      if (len < 2) return;
      for (int k = 0; k < N_SERVOS; k++)
        if ((p[0] >> k & 1) && !owned(k)) setTorque(k, p[1] >> k & 1);
      break;
    case 0x12: { // grip: mode u8, target int16 (0.01 N), Kp u16 (0.1), Ki u16 (0.1); 0xFFFF = unchanged
      if (len < 7) return;
      uint16_t kp = p[3] | p[4] << 8, ki = p[5] | p[6] << 8;
      setGains((int16_t)(p[1] | p[2] << 8) * 0.01f, kp == 0xFFFF ? NAN : kp * 0.1f, ki == 0xFFFF ? NAN : ki * 0.1f);
      if (state == ST_IDLE || state == ST_RELEASE) startApproach(p[0] ? MODE_PINCH : MODE_ONE_FINGER);
      break;
    }
    case 0x13: if (state == ST_APPROACH || state == ST_GRIP) release("command"); break;
    case 0x14: recalibrate(); break;
  }
}

// single letters: g grip (pinch), r release, c recalibrate, s status, p pause, B binary, T text
// with a number and Enter: F<N> target force, P<mA/N> Kp, I<mA/N/s> Ki   (e.g. "F2.5")
static void command(char c, const char *arg) {
  float v = arg ? atof(arg) : 0;
  char line[80];
  switch (c) {
    case 'g': startApproach(MODE_PINCH); break;
    case 'r': if (state == ST_APPROACH || state == ST_GRIP) release("command"); break;
    case 'c': recalibrate(); break;
    case 's': if (binaryMode) sendStatus(); printStatus(); break;
    case 'p': paused = !paused; break;
    case 'B': binaryMode = true; paused = false; break;
    case 'T': binaryMode = false; Serial.println("# text mode"); break;
    case 'F': setGains(v, NAN, NAN); snprintf(line, sizeof(line), "# target %.2f N", targetN); sendText(line); break;
    case 'P': setGains(NAN, v, NAN); snprintf(line, sizeof(line), "# Kp %.1f mA/N", Kp); sendText(line); break;
    case 'I': setGains(NAN, NAN, v); snprintf(line, sizeof(line), "# Ki %.1f mA/N/s", Ki); sendText(line); break;
  }
}

static void readCommands() {
  // binary frame receiver: A5 5A type len16 payload crc8
  static uint8_t fb[80];
  static uint16_t fn = 0, flen = 0;
  static bool inFrame = false;
  static char pending = 0;
  static char arg[16];
  static uint8_t n = 0;
  while (Serial.available()) {
    uint8_t c = Serial.read();
    if (inFrame) {
      fb[fn++] = c;
      if (fn == 5) {
        flen = fb[3] | fb[4] << 8;
        if (fb[1] != 0x5A || (size_t)flen + 6 > sizeof(fb)) { inFrame = false; continue; }
      }
      if (fn >= 5 && fn == (uint16_t)(flen + 6)) {
        inFrame = false;
        uint8_t crc = 0xFF;
        for (uint16_t i = 2; i < 5 + flen; i++) crc = auchCRCLo[crc ^ fb[i]];
        if (crc == fb[5 + flen]) binaryCommand(fb[2], fb + 5, flen);
      }
      continue;
    }
    if (c == 0xA5) { inFrame = true; fb[0] = c; fn = 1; continue; }
    if (pending) {
      if ((c >= '0' && c <= '9') || c == '.' || c == '-') { if (n < sizeof(arg) - 1) arg[n++] = c; continue; }
      arg[n] = 0;
      command(pending, arg);
      pending = 0;
      if (c == '\n' || c == '\r' || c == ' ') continue;
    }
    if (c == 'F' || c == 'P' || c == 'I') { pending = c; n = 0; continue; }
    command(c, nullptr);
  }
}

// ---------------------------------------------------------------- main
void setup() {
  for (auto &s : sensors) {
    pinMode(s.cs1, OUTPUT);
    pinMode(s.cs2, OUTPUT);
    pinMode(s.cs3, OUTPUT);
    csRelease(s);
  }
  pinMode(PIN_PD_PG, INPUT_PULLUP);
  SPI.begin();

  for (int k = 0; k < N_SERVOS; k++) servos[k] = {SERVO_ID[k], MiddlePos[k], -1, false, false, 0, 0, 0, 0, 0, 0, 0, 0};

  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // required on this board
  sc.pSerial = &Serial1;

  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}
  delay(500);
  Serial.printf("# hand_firmware: " SERVO_NAME " servos 1-8, Paxini GEN%d, index sensor %s, thumb sensor %s\n",
                PAXINI_GEN, sensors[SENSOR_INDEX].name, sensors[SENSOR_THUMB].name);
  Serial.println("# torque is off; commands: g = pinch, r = release, F<N>, P<val>, I<val>, c = recalibrate, s = status,"
                 " B = binary, T = text (PC programs: binary commands, see hand_protocol.py)");

#if defined(SERVO_HLS3606M)
  for (auto &s : servos) sc.PositionMode(s.id);
#endif
  for (int k = 0; k < N_SERVOS; k++) setTorque(k, false);
  printStatus();
}

void loop() {
  readCommands();

  static elapsedMicros tCycle;
  static elapsedMillis tStatus, tText;
  if (tCycle < 12000) return;               // 83 Hz = the sensor's internal refresh
  float dt = tCycle * 1e-6f;
  tCycle = 0;

  readSensors();
  readServos();
  controlStep(dt);
  updateKinematics();

  if (paused) return;
  if (binaryMode) {
    sendServo();
    sendGrip();
    sendData();
    if (tStatus >= 1000) { tStatus = 0; sendStatus(); }
  } else if (tText >= 100) {
    tText = 0;
    printText();
  }
}
