// hand_firmware: general firmware of the EnchantingHand palm board (Teensy 4.0) for PC programs and ROS 2.
// 8 servos (IDs 1-8: index 1-2, middle 3-4, ring 5-6, thumb 7-8), up to 4 Paxini PX6AX: A (J1) on the index
// and B (J2) on the thumb, which the grip uses; C (J15) and D (J16) on the palm board v0.7 are only streamed.
// GEN4 and GEN3 sensors may be mixed (SENSOR_GEN). STS3032 or HLS3606M servos.
// With ROTATING_THUMB servo 7 bends the thumb and servo 8 turns it (RotatingThumb.h); commands outside the thumb's
// range (rotation 0-150 deg, bend 0-50 deg) are limited.
//
// Every 12 ms it reads all servos and the sensors' resultant forces (the taxel arrays of 2 sensors per cycle,
// in turn) and (after the PC sends 'B') streams:
//   type 4 servo frame (8 servos), type 5 grip frame (grip state, forces, fingertip / PIP positions, mode),
//   type 6 sensor data (Paxini.h); type 2 status every second; type 3 text messages.
// It takes commands from the PC (binary frames, see software/handlib/hand_protocol.py):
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

// ---- servo type: STS3032 (default), HLS3606M or SCS0009 (original AmazingHand) ----
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
// ---- thumb: fixed thumb (default) or rotating thumb (STS3032 or HLS3606M) ----
// #define ROTATING_THUMB
#include "Paxini.h"
#include "BoardServo.h"
#if defined(ROTATING_THUMB)
#include "RotatingThumb.h"
#endif
#include "FingerKinematics.h"

// ---------------------------------------------------------------- hand
const int Side = 1;                // 1 = right hand, 2 = left hand (thumb pinch pose)
#if defined(ROTATING_THUMB)
static_assert(Side == 1, "the rotating thumb is a right-hand design");
#endif
const int N_SERVOS = 8;
const int SERVO_ID[N_SERVOS] = {1, 2, 3, 4, 5, 6, 7, 8};
// middle position offsets (degrees), as in ah_demo's MiddlePos
const float MiddlePos[N_SERVOS] = {0, 0, 0, 0, 0, 0, 0, 0};
const int IDX = 0, THB = 6;        // first servo of the index (0, 1) and the thumb (6, 7) in the arrays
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

// ---------------------------------------------------------------- Paxini sensors (Paxini.h)
// generation of the sensor on each connector: 4 = PX6AX GEN4, 3 = PX6AX GEN3, 0 = nothing plugged in
//                                 A (J1)  B (J2)  C (J15)  D (J16)
const uint8_t SENSOR_GEN[PX_MAX] = {4,      4,      0,       0};
const int ARRAYS_PER_CYCLE = 2;    // taxel arrays read per 12 ms cycle (about 2.2 ms each on GEN4)

static const int PIN_VSENSE = 14;
static const int PIN_PD_PG = 15;

// ---------------------------------------------------------------- servos and finger geometry
BoardServo sc;

struct Servo {
  int id;
  float middle;     // degrees
  int16_t goal;     // raw goal position (servo's own steps), -1 = none (torque off / current mode)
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
#if defined(ROTATING_THUMB)
  if (k >= THB) deg = thumbLimit(k - THB, deg);
#endif
  s.goal = servoPos(s.middle + deg);
  sc.MoveTo(s.id, s.goal, (u16)lroundf(speedDps * SERVO_STEPS_PER_DEG), 0, limit);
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
#if defined(ROTATING_THUMB)
  fkOk[1] = servos[THB].ok && servos[THB + 1].ok;      // in the thumb's own frame, which turns with the thumb
  if (fkOk[1]) thumbForward(relDeg(THB), poseThumb.tip, poseThumb.pipPt, poseThumb.pip);
#else
  fkOk[1] = servos[THB].ok && servos[THB + 1].ok && fkThumb.forward(relDeg(THB), relDeg(THB + 1), poseThumb);
#endif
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
// STS3032, SCS0009: no current mode, so no grip control
static void release(const char *) {}
static void startApproach(int) { sendText("# grip needs HLS3606M servos (current mode)"); }
static void controlStep(float) {}
#endif

// ---------------------------------------------------------------- stream (same framing as paxini_test)
//   type 6 data, 2 status, 3 text: as paxini_test (Paxini.h)
//   type 4 servo : as finger_monitor, 8 servos; phase = grip state; goal = -1 with the torque off / in current mode
//   type 5 grip  : as pinch_control (force = grip force, iFlex / iCmd / angles = index, |F| index and thumb,
//                  fingertip and PIP positions), plus the grip mode (0 one finger, 1 pinch)
static bool paused = false;
static bool binaryMode = false;
static uint32_t seq = 0;

static uint8_t frame[PX_DATA_MAX];

static void sendFrame(uint8_t type, const uint8_t *payload, uint16_t len) {
  uint8_t h[5] = {0xA5, 0x5A, type, (uint8_t)(len & 0xFF), (uint8_t)(len >> 8)};
  uint8_t crc = pxCrc8(payload, len, pxCrc8(h + 2, 3));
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

// Reads the sensors (resultants; taxel arrays only for the PC stream) and computes |F| of the index and
// thumb sensors and the grip force.
static void readSensors() {
  pxPollAll(binaryMode ? ARRAYS_PER_CYCLE : 0);
  const PxSensor &si = pxSensors[SENSOR_INDEX], &st = pxSensors[SENSOR_THUMB];
  okIndex = si.resOk;
  okThumb = st.resOk;
  fIndex = okIndex ? pxMagnitude(si) : 0;
  fThumb = okThumb ? pxMagnitude(st) : 0;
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
    put16(q + 2, s.goal < 0 ? -1 : viewerPos(s.goal));
    put16(q + 4, viewerPos(s.pos));
    put16(q + 6, viewerSpeed(s.speed));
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
  sendFrame(6, frame, pxDataPayload(frame, seq++, micros()));
}

static void sendStatus() {
  uint8_t p[3 + 12 * PX_MAX];
  uint16_t mv = (uint16_t)(analogRead(PIN_VSENSE) * 3300.0f / 1023.0f * 5.7f);
  sendFrame(2, p, pxStatusPayload(p, mv, digitalRead(PIN_PD_PG)));
}

static void printStatus() {
  float vin = analogRead(PIN_VSENSE) * 3.3f / 1023.0f * 57.0f / 10.0f;
  char line[160];
  snprintf(line, sizeof(line), "# power: VIN_RAW = %.2f V, PD_PG = %s", vin,
           digitalRead(PIN_PD_PG) ? "HIGH (no PD)" : "LOW (PD OK)");
  sendText(line);
  for (auto &s : pxSensors) {
    if (!s.gen) continue;
    snprintf(line, sizeof(line), "# sensor %s GEN%d: ok=%lu crc_err=%lu no_response=%lu", s.name, s.gen, s.ok, s.crcErr,
             s.noResp);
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
  pxRecalibrateAll();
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
        for (uint16_t i = 2; i < 5 + flen; i++) crc = PX_CRC[crc ^ fb[i]];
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
  pxBegin(SENSOR_GEN);             // every CS high: the sensors stay in SPI mode
  pinMode(PIN_PD_PG, INPUT_PULLUP);

  for (int k = 0; k < N_SERVOS; k++) servos[k] = {SERVO_ID[k], MiddlePos[k], -1, false, false, 0, 0, 0, 0, 0, 0, 0, 0};

#if defined(SERVO_SCS0009)
  fkIndex.useOriginal();          // SCS0009 = original AmazingHand
  fkThumb.useOriginal();
#endif

  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // required on this board
  sc.pSerial = &Serial1;

  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}
  delay(500);
  Serial.printf("# hand_firmware: " SERVO_NAME " servos 1-8, index sensor %s, thumb sensor %s, sensors:",
                pxSensors[SENSOR_INDEX].name, pxSensors[SENSOR_THUMB].name);
  for (auto &s : pxSensors)
    if (s.gen) Serial.printf(" %s GEN%d", s.name, s.gen);
#if defined(ROTATING_THUMB)
  Serial.print(", rotating thumb");
#endif
  Serial.println();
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
