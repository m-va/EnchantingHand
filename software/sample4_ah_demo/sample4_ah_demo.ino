// ah_demo: AmazingHand demo sequence (whole hand, 8 servos), running on the Teensy 4.0 of the EnchantingHand palm board.
//
// Port of AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_Demo_R.py
// (Pollen Robotics, https://github.com/pollen-robotics/AmazingHand, branch Amazing-Hand-Enhanced, Apache-2.0).
// With SERVO_SCS0009 the poses, timings and speeds are those of PythonExample/AmazingHand_Demo.py (branch main,
// original AmazingHand).
// Changes: rewritten in C++ for Teensy + FTServo instead of Python + rustypot; bus direction and
// echo handling for the palm board, STS3032, HLS3606M or SCS0009 servos (BoardServo.h); servo positions are sent to
// the PC viewer (software/hand_viewer, graphs and 3D hand) while the demo runs. Poses, timings and speeds are the
// same as in the Python examples.
//
// With ROTATING_THUMB the thumb poses are our own: servo 7 bends the thumb, servo 8 turns it (RotatingThumb.h). The thumb
// closes after the fingers and opens before them, and a pose that touches the three fingertips in turn is added.
// The timing was checked by calculation only, not on a real hand.
//
// The demo starts by itself about 1 s after power-on. Serial commands:
//   m      : stop (torque off) / go on
//   B / T  : binary stream for the viewer / back to text
//
// Servo IDs: index 1-2, middle 3-4, ring 5-6, thumb 7-8.
//
// SPDX-License-Identifier: Apache-2.0

// ---- servo type: STS3032 (default), HLS3606M or SCS0009 (original AmazingHand) ----
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
// ---- thumb: fixed thumb (default) or rotating thumb (STS3032 or HLS3606M) ----
// #define ROTATING_THUMB
#include "BoardServo.h"
#if defined(ROTATING_THUMB)
#include "RotatingThumb.h"
#endif

// Side
const int Side = 1;  // 1 = right hand, 2 = left hand
#if defined(ROTATING_THUMB)
static_assert(Side == 1, "the rotating thumb is a right-hand design");
#endif

// Speed (rad/s, as in the Python example)
#if defined(SERVO_SCS0009)
const float MaxSpeed = 7;
#else
const float MaxSpeed = 10;
#endif
const float CloseSpeed = 3;

// index angle of the pinch (Enhanced): the rotating thumb meets the index at 73 deg
#if defined(ROTATING_THUMB)
const float PinchIndex = 73;
#else
const float PinchIndex = 80;
#endif

// Pose angles of one finger: Enhanced (STS3032, HLS3606M) e1, e2 / original AmazingHand (SCS0009) o1, o2
#if defined(SERVO_SCS0009)
#define POSE(e1, e2, o1, o2) o1, o2
#define ENH_OR_ORIG(e, o) (o)
#else
#define POSE(e1, e2, o1, o2) e1, e2
#define ENH_OR_ORIG(e, o) (e)
#endif

// Fingers middle poses: offsets in degrees, replace with your calibration results
const float MiddlePos[8] = {0, 0, 0, 0, 0, 0, 0, 0};

BoardServo sc;

static const int PIN_VSENSE = 14;  // VIN_RAW * 10/57
static const int PIN_PD_PG = 15;   // low = USB-C PD contract OK

struct ServoState {
  int16_t goal;                    // servo steps, -1 = none
  bool ok;
  int16_t pos, speed, load, current;
  uint8_t volt, temp;
  uint32_t retryAt;                // a servo that does not answer is asked again only after a while
};
static ServoState servos[8];
static bool running = true;
static bool binaryMode = false;

static void setTorque(bool on) {
  for (int k = 0; k < 8; k++) {
    sc.EnableTorque(k + 1, on);
    if (!on) servos[k].goal = -1;
  }
}

void MoveFinger(int k, float Angle_1, float Angle_2, float Speed) {
  u8 id[2] = {(u8)(2 * k + 1), (u8)(2 * k + 2)};
  s16 pos[2] = {(s16)servoPos(MiddlePos[2 * k] + Angle_1), (s16)servoPos(MiddlePos[2 * k + 1] + Angle_2)};
  u16 spd[2] = {(u16)servoSpeed(Speed), (u16)servoSpeed(Speed)};
  u8 acc[2] = {0, 0};
  sc.SyncMoveTo(id, 2, pos, spd, acc);
  for (int j = 0; j < 2; j++) servos[2 * k + j].goal = pos[j];
}
void Move_Index(float a1, float a2, float s) { MoveFinger(0, a1, a2, s); }
void Move_Middle(float a1, float a2, float s) { MoveFinger(1, a1, a2, s); }
void Move_Ring(float a1, float a2, float s) { MoveFinger(2, a1, a2, s); }
#if defined(ROTATING_THUMB)
void Move_Thumb(float, float, float) {}            // the poses of the fixed thumb are not used
void Turn_Thumb(float rotation, float bend, float s) { MoveFinger(3, thumbBendServo(bend), thumbRotationServo(rotation), s); }
#else
void Move_Thumb(float a1, float a2, float s) { MoveFinger(3, a1, a2, s); }
void Turn_Thumb(float, float, float) {}            // rotating thumb only
#endif

// ---------------------------------------------------------------- stream for the PC viewer
// frame: 0xA5 0x5A | type u8 | len u16 LE | payload | CRC8 (same table as the Paxini sensors) over type..payload
//   type 4 servo (as finger_monitor, 8 servos), type 2 status (VIN_RAW mV u16, PD_PG u8; no sensors), type 3 text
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

static uint8_t crc8(const uint8_t *p, int n, uint8_t crc) {
  while (n--) crc = auchCRCLo[crc ^ *p++];
  return crc;
}

static void sendFrame(uint8_t type, const uint8_t *payload, uint16_t len) {
  uint8_t h[5] = {0xA5, 0x5A, type, (uint8_t)(len & 0xFF), (uint8_t)(len >> 8)};
  uint8_t crc = crc8(payload, len, crc8(h + 2, 3, 0xFF));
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

static void readServos() {
  for (int k = 0; k < 8; k++) {
    ServoState &s = servos[k];
    if (!s.ok && (int32_t)(millis() - s.retryAt) < 0) continue;
    s.ok = sc.Update(k + 1);
    if (!s.ok) { s.retryAt = millis() + 1000 + 50 * k; continue; }
    s.pos = sc.ReadPos(-1);
    s.speed = sc.SpeedSteps();
    s.load = sc.ReadLoad(-1);
    s.current = sc.ReadCurrent(-1);
    s.volt = sc.ReadVoltage(-1);
    s.temp = sc.ReadTemper(-1);
  }
}

static void sendServos() {
  static uint32_t seq = 0;
  uint8_t p[10 + 8 * 14];
  put32(p, seq++);
  put32(p + 4, micros());
  p[8] = running ? 4 : 0;         // phase: 4 = demo, 0 = stop
  p[9] = 8;
  uint8_t *q = p + 10;
  for (int k = 0; k < 8; k++, q += 14) {
    const ServoState &s = servos[k];
    q[0] = k + 1;
    q[1] = (s.ok ? 1 : 0) | (running ? 2 : 0) | (s.goal >= 0 ? 4 : 0);
    put16(q + 2, s.goal < 0 ? -1 : viewerPos(s.goal));
    put16(q + 4, viewerPos(s.pos));
    put16(q + 6, viewerSpeed(s.speed));
    put16(q + 8, s.load);
    put16(q + 10, s.current);
    q[12] = s.volt;
    q[13] = s.temp;
  }
  sendFrame(4, p, sizeof(p));
}

static void sendStatus() {
  uint8_t p[3];
  put16(p, (uint16_t)(analogRead(PIN_VSENSE) * 3300.0f / 1023.0f * 5.7f));
  p[2] = digitalRead(PIN_PD_PG);
  sendFrame(2, p, sizeof(p));
}

// Commands and the viewer's data; called all the time while the demo waits.
static void service() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'B') binaryMode = true;
    else if (c == 'T') { binaryMode = false; Serial.println("# text mode"); }
    else if (c == 'm') {
      running = !running;
      setTorque(running);
      sendText(running ? "# demo running" : "# demo stopped (torque off)");
    }
  }
  static elapsedMillis tServo, tStatus;
  if (!binaryMode) return;
  if (tServo >= 12) { tServo = 0; readServos(); sendServos(); }
  if (tStatus >= 1000) { tStatus = 0; sendStatus(); }
}

// delay() that keeps the viewer supplied; while the demo is stopped it waits here.
static void wait(uint32_t ms) {
  elapsedMillis t;
  while (t < ms || !running) service();
}

// ---------------------------------------------------------------- poses
// Each pose has a Move_Thumb() for the fixed thumb and a Turn_Thumb(rotation, bend) for the rotating thumb; the one that
// does not apply does nothing. The rotating thumb crosses in front of the fingers, so it must move in the right order:
// Thumb_Away() before the fingers open, Thumb_Over() after they have closed. Both do nothing on the fixed thumb.
void Thumb_Away() {
#if defined(ROTATING_THUMB)
  Turn_Thumb(0, 0, MaxSpeed);
  wait(400);
#endif
}

void Thumb_Over(float rotation, float bend, uint32_t ms) {
#if defined(ROTATING_THUMB)
  wait(ms);
  Turn_Thumb(rotation, bend, MaxSpeed);
#else
  (void)rotation; (void)bend; (void)ms;
#endif
}

void Middle() {
  Move_Index(0, 0, MaxSpeed);
  Move_Middle(0, 0, MaxSpeed);
  Move_Ring(0, 0, MaxSpeed);
  Move_Thumb(0, 0, MaxSpeed);
  Turn_Thumb(0, 0, MaxSpeed);
}

void OpenHand() {
  Thumb_Away();
  Move_Index(POSE(-30, 30, -35, 35), MaxSpeed);
  Move_Middle(POSE(-30, 30, -35, 35), MaxSpeed);
  Move_Ring(POSE(-30, 30, -35, 35), MaxSpeed);
  Move_Thumb(POSE(-30, 30, -35, 35), MaxSpeed);
}

void CloseHand() {
  Move_Index(POSE(80, -80, 90, -90), CloseSpeed);
  Move_Middle(POSE(80, -80, 90, -90), CloseSpeed);
  Move_Ring(POSE(80, -80, 90, -90), CloseSpeed);
  Move_Thumb(POSE(70, -70, 90, -90), CloseSpeed + 1);
  Thumb_Over(85, 24, 800);
}

void OpenHand_Progressive() {
  Thumb_Away();
  Move_Index(POSE(-30, 30, -35, 35), MaxSpeed - 2);
  wait(200);
  Move_Middle(POSE(-30, 30, -35, 35), MaxSpeed - 2);
  wait(200);
  Move_Ring(POSE(-30, 30, -35, 35), MaxSpeed - 2);
  wait(200);
  Move_Thumb(POSE(-30, 30, -35, 35), MaxSpeed - 2);
}

void SpreadHand() {
  if (Side == 1) {
    Move_Index(POSE(0, 65, 4, 90), MaxSpeed);
    Move_Middle(POSE(-30, 30, -32, 32), MaxSpeed);
    Move_Ring(POSE(-65, 0, -90, -4), MaxSpeed);
    Move_Thumb(POSE(-65, 0, -90, -4), MaxSpeed);
  } else {
    Move_Index(POSE(-65, 0, -60, 0), MaxSpeed);
    Move_Middle(POSE(-30, 30, -35, 35), MaxSpeed);
    Move_Ring(POSE(0, 65, -4, 90), MaxSpeed);
    Move_Thumb(POSE(0, 65, -4, 90), MaxSpeed);
  }
}

void ClenchHand() {
  if (Side == 1) {
    Move_Index(POSE(-50, 5, -60, 0), MaxSpeed);
    Move_Middle(POSE(-30, 30, -35, 35), MaxSpeed);
    Move_Ring(POSE(0, 55, 0, 70), MaxSpeed);
    Move_Thumb(POSE(0, 65, -4, 90), MaxSpeed);
    Turn_Thumb(30, 0, MaxSpeed);
  } else {
    Move_Index(POSE(-5, 50, 0, 60), MaxSpeed);
    Move_Middle(POSE(-30, 30, -35, 35), MaxSpeed);
    Move_Ring(POSE(-55, 0, -70, 0), MaxSpeed);
    Move_Thumb(POSE(-65, 0, -90, -4), MaxSpeed);
  }
}

void Index_Pointing() {
  Move_Index(POSE(-30, 30, -40, 40), MaxSpeed);
  Move_Middle(POSE(80, -80, 90, -90), MaxSpeed);
  Move_Ring(POSE(80, -80, 90, -90), MaxSpeed);
  Move_Thumb(POSE(80, -80, 90, -90), MaxSpeed);
  Thumb_Over(100, 22, 500);
}

void Nonono() {
  Index_Pointing();
  for (int i = 0; i < 3; i++) {
    wait(200);
    Move_Index(-10, 80, MaxSpeed);
    wait(200);
    Move_Index(-80, 10, MaxSpeed);
  }
  Move_Index(-35, 35, MaxSpeed);
  wait(400);
}

void Perfect() {
#if defined(ROTATING_THUMB)
  Turn_Thumb(62, 36, MaxSpeed);   // the tips of the thumb and the index almost touch
  Move_Index(73, -73, MaxSpeed - 3);
  Move_Middle(0, 0, MaxSpeed);
  Move_Ring(-20, 20, MaxSpeed);
  return;
#endif
  if (Side == 1) {
    Move_Index(POSE(45, -45, 50, -50), ENH_OR_ORIG(MaxSpeed - 3, MaxSpeed));
    Move_Middle(0, 0, MaxSpeed);
    Move_Ring(-20, 20, MaxSpeed);
    Move_Thumb(POSE(50, 5, 65, 12), MaxSpeed);
  } else {
    Move_Index(POSE(45, -45, 50, -50), ENH_OR_ORIG(MaxSpeed - 3, MaxSpeed));
    Move_Middle(0, 0, MaxSpeed);
    Move_Ring(-20, 20, MaxSpeed);
    Move_Thumb(POSE(-5, -50, -12, -65), MaxSpeed);
  }
}

void Victory() {
  if (Side == 1) {
    Move_Index(-15, 65, MaxSpeed);
    Move_Middle(-65, 15, MaxSpeed);
  } else {
    Move_Index(-65, 15, MaxSpeed);
    Move_Middle(-15, 65, MaxSpeed);
  }
  Move_Ring(POSE(80, -80, 90, -90), MaxSpeed);
  Move_Thumb(POSE(80, -80, 90, -90), MaxSpeed);
  Thumb_Over(120, 14, 500);
}

void Scissors() {
  Victory();
  for (int i = 0; i < 3; i++) {
    wait(200);
    if (Side == 1) {
      Move_Index(-50, 20, MaxSpeed);
      Move_Middle(-20, 50, MaxSpeed);
    } else {
      Move_Index(-20, 50, MaxSpeed);
      Move_Middle(-50, 20, MaxSpeed);
    }
    wait(200);
    if (Side == 1) {
      Move_Index(-15, 65, MaxSpeed);
      Move_Middle(-65, 15, MaxSpeed);
    } else {
      Move_Index(-65, 15, MaxSpeed);
      Move_Middle(-15, 65, MaxSpeed);
    }
  }
}

void Pinched() {
  Move_Index(ENH_OR_ORIG(PinchIndex, 90), ENH_OR_ORIG(-PinchIndex, -90), MaxSpeed);
  if (Side == 1) Move_Thumb(POSE(-10, -80, 0, -75), MaxSpeed);
  else Move_Thumb(POSE(80, 10, 75, 5), MaxSpeed);
  Turn_Thumb(62, 36, MaxSpeed);
  Move_Middle(POSE(80, -80, 90, -90), MaxSpeed);
  Move_Ring(POSE(80, -80, 90, -90), MaxSpeed);
}

// Rotating thumb only: the thumb goes to the index, the middle and the ring fingertip in turn (the tips almost touch).
void Touch_Fingers() {
#if defined(ROTATING_THUMB)
  struct { float rotation, bend, finger; } p[3] = {{62, 36, 73}, {110, 25, 59}, {143, 7, 54}};
  const float speed = 3;
  for (int k = 0; k < 3; k++) {
    Turn_Thumb(p[k].rotation, 0, speed);           // turn with the thumb straight, then close both
    wait(700);
    MoveFinger(k, p[k].finger, -p[k].finger, speed);
    Turn_Thumb(p[k].rotation, p[k].bend, speed);
    wait(1000);
    MoveFinger(k, -30, 30, speed);
    Turn_Thumb(p[k].rotation, 0, speed);
    wait(500);
  }
#endif
}

void Fuck() {
  Thumb_Away();
  Move_Index(POSE(80, -80, 90, -90), MaxSpeed);
  Move_Middle(POSE(-30, 30, -35, 35), MaxSpeed);
  Move_Ring(POSE(80, -80, 90, -90), MaxSpeed);
  if (Side == 1) Move_Thumb(POSE(-10, -80, 0, -75), MaxSpeed);
  else Move_Thumb(POSE(80, 10, 75, 0), MaxSpeed);
  Thumb_Over(85, 24, 500);
}

void setup() {
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);
  sc.pSerial = &Serial1;
  Serial.begin(115200);
  pinMode(PIN_PD_PG, INPUT_PULLUP);
  for (auto &s : servos) s.goal = -1;
  delay(1000);
  setTorque(true);
#if defined(ROTATING_THUMB)
  Serial.println("# rotating thumb: servo 7 = bend, servo 8 = rotation");
#endif
  Serial.println("# ah_demo: " SERVO_NAME " servos 1-8; commands: m = stop (torque off) / go on, B = binary, T = text");
  Middle();
  wait(3000);
}

void loop() {
  OpenHand();             wait(500);
  CloseHand();            wait(3000);
  OpenHand_Progressive(); wait(500);
  SpreadHand();           wait(600);
  ClenchHand();           wait(600);
  OpenHand();             wait(200);
  Index_Pointing();       wait(400);
  Nonono();               wait(500);
  OpenHand();             wait(300);
  Perfect();              wait(800);
  OpenHand();             wait(400);
  Victory();              wait(ENH_OR_ORIG(500, 1000));
  Scissors();             wait(500);
  OpenHand();             wait(400);
  Pinched();              wait(ENH_OR_ORIG(1400, 1000));
  Fuck();                 wait(800);
#if defined(ROTATING_THUMB)
  OpenHand();             wait(400);
  Touch_Fingers();        wait(300);
#endif
}
