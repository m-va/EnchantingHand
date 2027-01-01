// pinch_control: index-thumb pinch with grip-force control (Paxini sensors, HLS3606M current mode).
// EnchantingHand palm board (Teensy 4.0), 2x Paxini PX6AX (DP-S2015-Elite) on the index and thumb tips.
//
//   idle --g--> approach: index and thumb close together (position mode, low current limit) towards the
//               AmazingHand "Pinched" pose
//               -> contact on either sensor: the thumb stops and holds that position (position mode),
//                  the index switches to current mode
//        grip:  grip force = mean of |F| of the two sensors (|F| = magnitude of Fx, Fy, Fz);
//               PI controller, grip force -> index closing current, every 12 ms (83 Hz);
//               index sideways angle held with a P controller
//        --r / safety stop--> release: index current 0, position mode, both fingers open
// Safety stops: sensor or servo data lost, grip force > F_ABORT_N, index closed past FLEX_LIMIT_DEG,
// GRIP_TIMEOUT_MS. Without contact, the approach ends at the pinch pose and the fingers open again.
//
// With ROTATING_THUMB the thumb turns to 62 deg and bends towards the index (servo 7 = bend, servo 8 = rotation).
// Only one servo bends it, so it holds with about half the force of the fixed thumb.
//
// Works with software/hand_viewer (Grip / Release, target and gains, graphs, fingertip positions, CSV) or the
// Serial Monitor. Fingertip positions: FingerKinematics.h, each in its own finger frame (see that file).
// Needs the FTServo library and BoardServo.h. Compiled only; not tested on hardware.
// Check CURRENT_SIGN first, with a small target and I_MAX_MA.
//
// SPDX-License-Identifier: MIT

#define SERVO_HLS3606M            // current mode exists on the HLS3606M only
// ---- thumb: fixed thumb (default) or rotating thumb (STS3032 or HLS3606M) ----
// #define ROTATING_THUMB
#include <SPI.h>
#include "BoardServo.h"
#if defined(ROTATING_THUMB)
#include "RotatingThumb.h"
#endif
#include "FingerKinematics.h"   // fingertip positions for the viewer (finger frame of each finger)

// ---------------------------------------------------------------- hand
const int Side = 1;                // 1 = right hand, 2 = left hand (thumb pinch pose)
#if defined(ROTATING_THUMB)
static_assert(Side == 1, "the rotating thumb is a right-hand design");
#endif
const int IDX_1 = 1, IDX_2 = 2;    // index servos (IDX_1 turns up when closing, IDX_2 down)
const int THB_1 = 7, THB_2 = 8;    // thumb servos (rotating thumb: THB_1 bend, THB_2 rotation)
// middle position offsets (degrees), as in ah_demo's MiddlePos
const float IDX_MID_1 = 0, IDX_MID_2 = 0, THB_MID_1 = 0, THB_MID_2 = 0;
const int SENSOR_INDEX = 0;        // fingertip sensors: 0 = A (J1), 1 = B (J2)
const int SENSOR_THUMB = 1;

// poses: angles of the two servos (degrees from the middle position), as in ah_demo (OpenHand / Pinched)
const float IDX_OPEN[2] = {-30, 30}, IDX_PINCH[2] = {80, -80};
#if defined(ROTATING_THUMB)
// rotating thumb: {bend servo, rotation servo}; open = 0 / 0, pinch = turned 62 deg towards the index and bent 38 deg
const float THB_OPEN[2] = {0, 0};
const float THB_PINCH_R[2] = {thumbBendServo(38), thumbRotationServo(62)}, THB_PINCH_L[2] = {0, 0};
#else
const float THB_OPEN[2] = {-30, 30};
const float THB_PINCH_R[2] = {-10, -80}, THB_PINCH_L[2] = {80, 10};
#endif

// ---------------------------------------------------------------- grip control (tune these)
float targetN = 1.0f;              // target grip force [N] (viewer / "F<N>")
float Kp = 80.0f;                  // [mA per N]            (viewer / "P<val>")
float Ki = 300.0f;                 // [mA per N per second] (viewer / "I<val>")
const float I_MIN_MA = 0;          // index closing current range of the PI output
const float I_MAX_MA = 800;        // stall current of the HLS3606M is about 1300 mA
const float CURRENT_SIGN = +1;     // set to -1 if a positive closing current opens the index
const float K_ABD = 15.0f;         // index sideways hold [mA per degree]
const float I_ABD_MAX_MA = 300;
const float F_CONTACT_N = 0.3f;    // contact detection (|F| of either sensor) during the approach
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
  int16_t goal;     // raw goal position (2048 = centre), -1 = none (current mode)
  bool ok;
  int16_t pos, speed, load, current;
  uint8_t volt, temp;
  uint32_t okCount, errCount;
};
// 0, 1 = index, 2, 3 = thumb
static Servo servos[4] = {
  {IDX_1, IDX_MID_1, -1, false, 0, 0, 0, 0, 0, 0, 0, 0},
  {IDX_2, IDX_MID_2, -1, false, 0, 0, 0, 0, 0, 0, 0, 0},
  {THB_1, THB_MID_1, -1, false, 0, 0, 0, 0, 0, 0, 0, 0},
  {THB_2, THB_MID_2, -1, false, 0, 0, 0, 0, 0, 0, 0, 0},
};
static const int N_SERVOS = 4;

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
// index: closing turns IDX_1 up and IDX_2 down; sideways turns both the same way
static float flexDeg() { return (relDeg(0) - relDeg(1)) / 2; }
static float abdDeg() { return (relDeg(0) + relDeg(1)) / 2; }

// position mode: k = first servo index (0 index, 2 thumb), angles relative to the middle positions
static void moveServos(int k, const float a[2], float speed, u16 limit) {
  for (int j = 0; j < 2; j++) {
    Servo &s = servos[k + j];
    s.goal = servoPos(s.middle + a[j]);
    sc.MoveTo(s.id, s.goal, servoSpeed(speed), 0, limit);
  }
}

// ---------------------------------------------------------------- fingertip positions
static FingerKinematics fkIndex, fkThumb;
static FingerPose poseIndex, poseThumb;
static bool fkOk[2] = {false, false};

static void updateKinematics() {
  fkOk[0] = servos[0].ok && servos[1].ok && fkIndex.forward(relDeg(0), relDeg(1), poseIndex);
#if defined(ROTATING_THUMB)
  fkOk[1] = servos[2].ok && servos[3].ok;      // in the thumb's own frame, which turns with the thumb
  if (fkOk[1]) thumbForward(relDeg(2), poseThumb.tip, poseThumb.pipPt, poseThumb.pip);
#else
  fkOk[1] = servos[2].ok && servos[3].ok && fkThumb.forward(relDeg(2), relDeg(3), poseThumb);
#endif
}

static const float *thumbPinch() { return Side == 1 ? THB_PINCH_R : THB_PINCH_L; }

// ---------------------------------------------------------------- grip controller
enum State : uint8_t { ST_IDLE = 0, ST_APPROACH = 1, ST_GRIP = 2, ST_RELEASE = 3 };
static State state = ST_IDLE;
static elapsedMillis tState;

static float fIndex = 0, fThumb = 0;   // |F| of the two fingertip sensors [N]
static bool okIndex = false, okThumb = false;
static float force = 0;                // grip force = mean of the two [N]
static int badCount = 0;
static float integ = 0, iFlex = 0, iAbd = 0;
static float iCmd[2] = {0, 0};         // index servo current commands [mA]
static float abdRef = 0;

static void sendText(const char *msg);

static void setState(int newState, const char *why) {   // int: Arduino prototypes come before the enum
  state = (State)newState;
  tState = 0;
  char line[96];
  static const char *names[] = {"idle", "approach", "grip", "release"};
  snprintf(line, sizeof(line), "# %s%s%s", names[state], why ? ": " : "", why ? why : "");
  sendText(line);
}

static void openHand(float speed) {
  moveServos(0, IDX_OPEN, speed, HLS_CURRENT_LIMIT);
  moveServos(2, THB_OPEN, speed, HLS_CURRENT_LIMIT);
}

static void release(const char *why) {
  for (int k = 0; k < 2; k++) sc.SetCurrent(servos[k].id, 0);
  for (int k = 0; k < 2; k++) sc.PositionMode(servos[k].id);
  openHand(OPEN_SPEED);
  iFlex = iAbd = integ = 0;
  iCmd[0] = iCmd[1] = 0;
  setState(ST_RELEASE, why);
}

static void startApproach() {
  if (state == ST_GRIP) return;
  for (auto &s : servos) sc.PositionMode(s.id);
  moveServos(0, IDX_PINCH, APPROACH_SPEED, APPROACH_LIMIT);
  moveServos(2, thumbPinch(), APPROACH_SPEED, APPROACH_LIMIT);
  badCount = 0;
  setState(ST_APPROACH, nullptr);
}

static void startGrip(const char *who) {
  // thumb: stop where it is and hold that position
  for (int k = 2; k < 4; k++) {
    Servo &s = servos[k];
    s.goal = s.pos;
    sc.MoveTo(s.id, s.goal, 0, 0, THUMB_HOLD_LIMIT);
  }
  // index: current mode, starting from the closing current it already uses
  abdRef = abdDeg();
  float cur = ((float)servos[0].current - (float)servos[1].current) / 2 * CURRENT_MA_PER_UNIT * CURRENT_SIGN;
  integ = constrain(cur, I_MIN_MA, I_MAX_MA);
  for (int k = 0; k < 2; k++) { sc.CurrentMode(servos[k].id); servos[k].goal = -1; }
  setState(ST_GRIP, who);
}

static void gripStep(float dt) {
  bool servoOk = servos[0].ok && servos[1].ok && servos[2].ok && servos[3].ok;
  badCount = (okIndex && okThumb && servoOk) ? 0 : badCount + 1;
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
  for (int k = 0; k < 2; k++) sc.SetCurrent(servos[k].id, iCmd[k]);
}

static void controlStep(float dt) {
  switch (state) {
    case ST_IDLE: break;
    case ST_APPROACH:
      if (okIndex && fIndex > F_CONTACT_N) startGrip("contact on the index");
      else if (okThumb && fThumb > F_CONTACT_N) startGrip("contact on the thumb");
      else if (flexDeg() > (IDX_PINCH[0] - IDX_PINCH[1]) / 2 - 3) release("pinch pose reached without contact");
      else if (tState > APPROACH_TIMEOUT_MS) release("APPROACH_TIMEOUT_MS");
      break;
    case ST_GRIP: gripStep(dt); break;
    case ST_RELEASE:
      if (tState > 800) setState(ST_IDLE, nullptr);
      break;
  }
}

// ---------------------------------------------------------------- stream (same framing as paxini_test)
//   type 1 data, 2 status, 3 text: as paxini_test
//   type 4 servo : as finger_monitor, 4 servos (index, thumb); phase = state; goal = -1 in current mode
//   type 5 grip  : as grip_control (force = grip force, iFlex / iCmd / angles = index), plus
//                  |F| index, |F| thumb (0.01 N), then fingertip x y z of the index and the thumb, PIP axis
//                  centre x y z of the index and the thumb (0.1 mm, each in its own finger frame; -32768 = none)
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
  force = (fIndex + fThumb) / 2;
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
    q[1] = (s.ok ? 1 : 0) | 2 | (s.goal >= 0 ? 4 : 0);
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
  uint8_t p[9 + 23 * 2];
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
  Serial.printf("%-8s grip %6.2f / %5.2f N (index %5.2f, thumb %5.2f)  iFlex %6.0f mA  flex %6.1f  abd %5.1f deg\n",
                names[state], force, targetN, okIndex ? fIndex : NAN, okThumb ? fThumb : NAN, iFlex, flexDeg(), abdDeg());
}

// ---------------------------------------------------------------- commands
// single letters: g grip, r release, c recalibrate, s status, p pause, B binary, T text
// with a number and Enter: F<N> target force, P<mA/N> Kp, I<mA/N/s> Ki   (e.g. "F2.5")
static void command(char c, const char *arg) {
  float v = arg ? atof(arg) : 0;
  char line[80];
  switch (c) {
    case 'g': startApproach(); break;
    case 'r': if (state == ST_APPROACH || state == ST_GRIP) release("command"); break;
    case 'c': recalibrate(); break;
    case 's': if (binaryMode) sendStatus(); printStatus(); break;
    case 'p': paused = !paused; break;
    case 'B': binaryMode = true; paused = false; break;
    case 'T': binaryMode = false; Serial.println("# text mode"); break;
    case 'F': targetN = constrain(v, 0.0f, F_ABORT_N * 0.8f);
              snprintf(line, sizeof(line), "# target %.2f N", targetN); sendText(line); break;
    case 'P': Kp = max(v, 0.0f); snprintf(line, sizeof(line), "# Kp %.1f mA/N", Kp); sendText(line); break;
    case 'I': Ki = max(v, 0.0f); snprintf(line, sizeof(line), "# Ki %.1f mA/N/s", Ki); sendText(line); break;
  }
}

static void readCommands() {
  static char pending = 0;
  static char arg[16];
  static uint8_t n = 0;
  while (Serial.available()) {
    char c = Serial.read();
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

  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // required on this board
  sc.pSerial = &Serial1;

  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}
  delay(500);
  Serial.printf("# pinch_control: " SERVO_NAME " index %d/%d, thumb %d/%d, Paxini GEN%d, index sensor %s, thumb sensor %s\n",
                IDX_1, IDX_2, THB_1, THB_2, PAXINI_GEN, sensors[SENSOR_INDEX].name, sensors[SENSOR_THUMB].name);
  Serial.println("# commands: g = grip, r = release, F<N> = target, P<val> = Kp, I<val> = Ki, c = recalibrate, s = status,"
                 " B = binary, T = text");

  for (auto &s : servos) { sc.PositionMode(s.id); sc.EnableTorque(s.id, 1); }
  openHand(OPEN_SPEED);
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
