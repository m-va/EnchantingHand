// grip_control: grip-force control with a Paxini fingertip sensor and HLS3606M servos in current mode.
// EnchantingHand palm board (Teensy 4.0), 2x Paxini PX6AX (DP-S2015-Elite), one AmazingHand finger.
//
//   idle --g--> approach: position mode, closes slowly with a low current limit
//               -> contact (force > F_CONTACT_N): both servos switch to current mode
//        grip:  PI controller, grip force (Paxini) -> closing current, every 12 ms (83 Hz)
//               sideways angle held with a P controller on the two servos' common current
//        --r / safety stop--> release: current 0, position mode, open
// Safety stops: sensor or servo data lost, force > F_ABORT_N, finger closed past FLEX_LIMIT_DEG,
// GRIP_TIMEOUT_MS. Without contact, the approach ends at APPROACH_FLEX and the finger opens again.
//
// Works with software/hand_viewer (Grip / Release buttons, target and gains, graphs, CSV) or the
// Serial Monitor (commands below). Needs the FTServo library and BoardServo.h.
// Compiled only; not tested on hardware. Check CURRENT_SIGN first, with a small target and I_MAX_MA.
//
// SPDX-License-Identifier: MIT

#define SERVO_HLS3606M            // current mode exists on the HLS3606M only
#include <SPI.h>
#include "BoardServo.h"

// ---------------------------------------------------------------- finger
const int ID_1 = 1;                // servo IDs of the finger (ID_1 turns up when closing, ID_2 down)
const int ID_2 = 2;
const float MiddlePos_1 = 0;       // middle position offsets (degrees), as in ah_finger_test
const float MiddlePos_2 = 0;
const int SENSOR = 0;              // fingertip sensor of this finger: 0 = A (J1), 1 = B (J2)

// ---------------------------------------------------------------- grip control (tune these)
float targetN = 1.0f;              // target grip force [N] (viewer / "F<N>")
float Kp = 80.0f;                  // [mA per N]            (viewer / "P<val>")
float Ki = 300.0f;                 // [mA per N per second] (viewer / "I<val>")
const float I_MIN_MA = 0;          // closing current range of the PI output
const float I_MAX_MA = 800;        // stall current of the HLS3606M is about 1300 mA
const float CURRENT_SIGN = +1;     // set to -1 if a positive closing current opens the finger
const float K_ABD = 15.0f;         // sideways hold [mA per degree]
const float I_ABD_MAX_MA = 300;
const float F_CONTACT_N = 0.3f;    // contact detection during the approach
const float F_ABORT_N = 8.0f;      // safety stop
const float FLEX_LIMIT_DEG = 85;   // safety stop: closed this far while gripping
const uint32_t GRIP_TIMEOUT_MS = 30000;

// approach / open (position mode). Flexion angle = finger-test angle (close +80 / open -30)
const float OPEN_FLEX = -30, APPROACH_FLEX = 80;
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
  int16_t goal;     // raw goal position (2048 = centre), -1 = none (current mode / torque off)
  bool ok;
  int16_t pos, speed, load, current;
  uint8_t volt, temp;
  uint32_t okCount, errCount;
};
static Servo servos[2] = {
  {ID_1, MiddlePos_1, -1, false, 0, 0, 0, 0, 0, 0, 0, 0},
  {ID_2, MiddlePos_2, -1, false, 0, 0, 0, 0, 0, 0, 0, 0},
};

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

// The two servos of an AmazingHand finger work as a differential: closing turns ID_1 up and ID_2 down,
// sideways motion turns both the same way. Angles relative to the middle positions:
static float flexDeg() {
  return ((servoDeg(servos[0].pos) - servos[0].middle) - (servoDeg(servos[1].pos) - servos[1].middle)) / 2;
}
static float abdDeg() {
  return ((servoDeg(servos[0].pos) - servos[0].middle) + (servoDeg(servos[1].pos) - servos[1].middle)) / 2;
}

// Position mode: flexion / sideways angles in degrees, speed in rad/s, current limit in 6.5 mA units.
static void moveFinger(float flex, float abd, float speed, u16 limit) {
  float a[2] = {abd + flex, abd - flex};
  for (int k = 0; k < 2; k++) {
    servos[k].goal = servoPos(servos[k].middle + a[k]);
    sc.MoveTo(servos[k].id, servos[k].goal, servoSpeed(speed), 0, limit);
  }
}

// ---------------------------------------------------------------- grip controller
enum State : uint8_t { ST_IDLE = 0, ST_APPROACH = 1, ST_GRIP = 2, ST_RELEASE = 3 };
static State state = ST_IDLE;
static elapsedMillis tState;

static float force = 0;        // grip force [N] = -Fz of the fingertip sensor (pressing makes Fz negative)
static bool forceOk = false;
static int badCount = 0;       // consecutive cycles without sensor or servo data while gripping
static float integ = 0;        // PI integrator [mA]
static float iFlex = 0;        // PI output: closing current [mA]
static float iAbd = 0;         // sideways hold current [mA]
static float iCmd[2] = {0, 0}; // current command per servo [mA]
static float abdRef = 0;       // sideways angle held while gripping

static void sendText(const char *msg);

static void setState(int newState, const char *why) {   // int: Arduino prototypes come before the enum
  State s = (State)newState;
  state = s;
  tState = 0;
  char line[96];
  static const char *names[] = {"idle", "approach", "grip", "release"};
  snprintf(line, sizeof(line), "# %s%s%s", names[s], why ? ": " : "", why ? why : "");
  sendText(line);
}

static void release(const char *why) {
  for (auto &s : servos) sc.SetCurrent(s.id, 0);
  for (auto &s : servos) sc.PositionMode(s.id);
  moveFinger(OPEN_FLEX, 0, OPEN_SPEED, HLS_CURRENT_LIMIT);
  iFlex = iAbd = integ = 0;
  iCmd[0] = iCmd[1] = 0;
  setState(ST_RELEASE, why);
}

static void startApproach() {
  if (state == ST_GRIP) return;
  for (auto &s : servos) sc.PositionMode(s.id);
  moveFinger(APPROACH_FLEX, 0, APPROACH_SPEED, APPROACH_LIMIT);
  badCount = 0;
  setState(ST_APPROACH, nullptr);
}

static void startGrip() {
  abdRef = abdDeg();
  // bumpless start: begin from the closing current the servos are already using
  float cur = ((float)servos[0].current - (float)servos[1].current) / 2 * CURRENT_MA_PER_UNIT * CURRENT_SIGN;
  integ = constrain(cur, I_MIN_MA, I_MAX_MA);
  for (auto &s : servos) { sc.CurrentMode(s.id); s.goal = -1; }
  setState(ST_GRIP, nullptr);
}

static void gripStep(float dt) {
  bool servoOk = servos[0].ok && servos[1].ok;
  badCount = (forceOk && servoOk) ? 0 : badCount + 1;
  if (badCount > 5) { release("lost sensor or servo data"); return; }
  if (force > F_ABORT_N) { release("force over F_ABORT_N"); return; }
  if (flexDeg() > FLEX_LIMIT_DEG) { release("finger closed past FLEX_LIMIT_DEG (no object?)"); return; }
  if (tState > GRIP_TIMEOUT_MS) { release("GRIP_TIMEOUT_MS"); return; }

  // PI on the grip force, output = closing current. Integrate only while not pushing further into a limit.
  float e = targetN - force;
  float u = Kp * e + integ;
  if (!((u >= I_MAX_MA && e > 0) || (u <= I_MIN_MA && e < 0))) integ += Ki * e * dt;
  integ = constrain(integ, I_MIN_MA, I_MAX_MA);
  iFlex = constrain(Kp * e + integ, I_MIN_MA, I_MAX_MA);

  // keep the sideways angle where it was at contact (P control)
  iAbd = constrain(-K_ABD * (abdDeg() - abdRef), -I_ABD_MAX_MA, I_ABD_MAX_MA);

  iCmd[0] = CURRENT_SIGN * (iFlex + iAbd);
  iCmd[1] = CURRENT_SIGN * (-iFlex + iAbd);
  for (int k = 0; k < 2; k++) sc.SetCurrent(servos[k].id, iCmd[k]);
}

static void controlStep(float dt) {
  switch (state) {
    case ST_IDLE: break;
    case ST_APPROACH:
      if (forceOk && force > F_CONTACT_N) startGrip();
      else if (flexDeg() > APPROACH_FLEX - 3) release("closed without contact (no object?)");
      else if (tState > APPROACH_TIMEOUT_MS) release("APPROACH_TIMEOUT_MS");
      break;
    case ST_GRIP: gripStep(dt); break;
    case ST_RELEASE:
      if (tState > 800) setState(ST_IDLE, nullptr);
      break;
  }
}

// ---------------------------------------------------------------- stream (same framing as paxini_test)
//   type 1 data, 2 status, 3 text, 4 servo: as finger_monitor (goal = -1 while in current mode)
//   type 5 grip  : seq u32 (= seq of the data frame that follows), t_us u32, state u8, then int16:
//                  target, force (0.01 N), iFlex, iCmd1, iCmd2 (mA), flexion, sideways angle (0.1 deg),
//                  Kp (0.1 mA/N), Ki (0.1 mA/N/s)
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

// Reads both sensors (resultant + taxels) into `frame` and sets the grip force from SENSOR.
static void readSensors() {
  uint8_t *p = frame + 8;
  forceOk = false;
  for (int k = 0; k < 2; k++) {
    Sensor &s = sensors[k];
    uint8_t flags = 0;
    memset(p, 0, SENSOR_BLOCK);
    int16_t f[3];
    if (readResultant(s, f)) {
      flags |= 1;
      for (int j = 0; j < 3; j++) put16(p + 1 + 2 * j, f[j]);
      if (k == SENSOR) { force = -f[2] * 0.05f; forceOk = true; }
    }
    if (binaryMode && pxRead(s, ADDR_ARRAY, N_TAXELS * 3) == RD_OK) { flags |= 2; memcpy(p + 7, buf + 6, N_TAXELS * 3); }
    p[0] = flags;
    p += SENSOR_BLOCK;
  }
}

static void sendServo() {
  uint8_t p[10 + 2 * 14];
  put32(p, seq);
  put32(p + 4, micros());
  p[8] = state;
  p[9] = 2;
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
  uint8_t p[9 + 9 * 2];
  put32(p, seq);
  put32(p + 4, micros());
  p[8] = state;
  int16_t v[9] = {clamp16(targetN * 100), clamp16(force * 100), clamp16(iFlex), clamp16(iCmd[0]), clamp16(iCmd[1]),
                  clamp16(flexDeg() * 10), clamp16(abdDeg() * 10), clamp16(Kp * 10), clamp16(Ki * 10)};
  for (int i = 0; i < 9; i++) put16(p + 9 + 2 * i, v[i]);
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
  Serial.printf("%-8s F %6.2f / %5.2f N  iFlex %6.0f mA  i1 %6.0f  i2 %6.0f  flex %6.1f  abd %5.1f deg\n",
                names[state], forceOk ? force : NAN, targetN, iFlex, iCmd[0], iCmd[1], flexDeg(), abdDeg());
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
  Serial.printf("# grip_control: " SERVO_NAME " servos %d/%d, Paxini GEN%d, fingertip sensor %s\n",
                ID_1, ID_2, PAXINI_GEN, sensors[SENSOR].name);
  Serial.println("# commands: g = grip, r = release, F<N> = target, P<val> = Kp, I<val> = Ki, c = recalibrate, s = status,"
                 " B = binary, T = text");

  for (auto &s : servos) { sc.PositionMode(s.id); sc.EnableTorque(s.id, 1); }
  moveFinger(OPEN_FLEX, 0, OPEN_SPEED, HLS_CURRENT_LIMIT);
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
