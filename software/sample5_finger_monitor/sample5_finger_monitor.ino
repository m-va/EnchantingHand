// finger_monitor: AmazingHand Enhanced finger test + Paxini sensors + servo feedback, for the PC viewer.
// EnchantingHand palm board (Teensy 4.0), 2x Paxini PX6AX (DP-S2015-Elite), STS3032, HLS3606M or SCS0009 servos.
//
// Runs the finger test of AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_FingerTest.py
// (Pollen Robotics, https://github.com/pollen-robotics/AmazingHand, branch Amazing-Hand-Enhanced, Apache-2.0)
// without blocking: close 3 s -> open 1 s -> torque off 3 s, repeated. While it runs, every 12 ms it reads
//   - both servos: goal, position, speed, load, current, voltage, temperature (one 15-byte read each)
//   - both Paxini sensors: resultant force and taxel array (same as paxini_test)
// and streams them to software/hand_viewer (binary) or prints a short summary (text).
// Changes from the Python example: C++/FTServo instead of Python/rustypot, palm-board bus handling and
// STS3032 / HLS3606M / SCS0009 selection (BoardServo.h), torque switched on at the start of every cycle, non-blocking timing, data streaming.
//
// With ROTATING_THUMB it moves the rotating thumb instead (turn to 60 deg and bend 30 deg -> open -> torque off).
//
// Serial commands:
//   m      : start / stop the finger motion (starts stopped; stopping switches the torque off)
//   c      : re-calibrate (zero) both sensors -- nothing may touch them
//   p      : pause / resume the streaming
//   s      : status (power, error counters)
//   B / T  : binary stream for the viewer / back to text
//
// SPDX-License-Identifier: Apache-2.0
#include <SPI.h>
// ---- servo type: STS3032 (default), HLS3606M or SCS0009 (original AmazingHand) ----
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
// ---- thumb: fixed thumb (default) or rotating thumb (STS3032 or HLS3606M) ----
// #define ROTATING_THUMB
#include "BoardServo.h"
#if defined(ROTATING_THUMB)
#include "RotatingThumb.h"
#endif

// ---------------------------------------------------------------- finger parameters (as in the Python example)
#if defined(ROTATING_THUMB)
const int ID_1 = 7;            // bend servo of the thumb (the one with the rod)
const int ID_2 = 8;            // rotation servo of the thumb
const float TestRotation = 60, TestBend = 30;   // degrees
#else
const int ID_1 = 1;            // servo IDs of the finger under test
const int ID_2 = 2;
#endif
const float MiddlePos_1 = 0;   // middle position offset for ID_1 (degrees)
const float MiddlePos_2 = 0;   // middle position offset for ID_2 (degrees)
#if defined(SERVO_SCS0009)
const float CloseAngle = 90;   // original AmazingHand (AmazingHand_FingerTest.py on the main branch)
#else
const float CloseAngle = 80;   // AmazingHand Enhanced
#endif
#if defined(ROTATING_THUMB)
const int Speed = servoSpeed(1.5);   // 1.5 rad/s
#else
const int Speed = 0;           // 0 = servo's maximum speed
#endif
const uint32_t T_CLOSE = 3000, T_OPEN = 1000, T_OFF = 3000;   // ms per phase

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

// ---------------------------------------------------------------- servos
BoardServo sc;

enum Phase : uint8_t { PH_STOP = 0, PH_CLOSE = 1, PH_OPEN = 2, PH_OFF = 3 };
static Phase phase = PH_STOP;
static elapsedMillis tPhase;

struct Servo {
  int id;
  float middle;
  int16_t goal;     // raw goal (servo's own steps), -1 = none
  bool torque;
  bool ok;          // last feedback read succeeded
  int16_t pos, speed, load, current;
  uint8_t volt, temp;
  uint32_t okCount, errCount;
};
static Servo servos[2] = {
  {ID_1, MiddlePos_1, -1, false, false, 0, 0, 0, 0, 0, 0, 0, 0},
  {ID_2, MiddlePos_2, -1, false, false, 0, 0, 0, 0, 0, 0, 0, 0},
};

static void setTorque(bool on) {
  for (auto &s : servos) { sc.EnableTorque(s.id, on); s.torque = on; if (!on) s.goal = -1; }
}

static void moveTo(float a1, float a2) {   // degrees from each servo's middle position
  servos[0].goal = servoPos(servos[0].middle + a1);
  servos[1].goal = servoPos(servos[1].middle + a2);
  for (auto &s : servos) sc.MoveTo(s.id, s.goal, Speed, 0);
}

static void enterPhase(int newPhase) {   // int, not Phase: the Arduino prototype generator runs before the enum
  Phase p = (Phase)newPhase;
  phase = p;
  tPhase = 0;
  switch (p) {
#if defined(ROTATING_THUMB)
    case PH_CLOSE: setTorque(true); moveTo(thumbBendServo(TestBend), thumbRotationServo(TestRotation)); break;
    case PH_OPEN:  moveTo(0, 0); break;
#else
    case PH_CLOSE: setTorque(true); moveTo(+CloseAngle, -CloseAngle); break;   // CloseFinger()
    case PH_OPEN:  moveTo(-30, +30); break;                    // OpenFinger()
#endif
    case PH_OFF:
    case PH_STOP:  setTorque(false); break;
  }
}

static void updateMotion() {
  if (phase == PH_CLOSE && tPhase >= T_CLOSE) enterPhase(PH_OPEN);
  else if (phase == PH_OPEN && tPhase >= T_OPEN) enterPhase(PH_OFF);
  else if (phase == PH_OFF && tPhase >= T_OFF) enterPhase(PH_CLOSE);
}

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

// ---------------------------------------------------------------- stream (same framing as paxini_test)
// frame: 0xA5 0x5A | type u8 | len u16 LE | payload | CRC8 over type..payload
//   type 1 data  : as paxini_test (seq, t_us, sensors A and B)
//   type 2 status: as paxini_test
//   type 3 text
//   type 4 servo : seq u32 (= seq of the data frame that follows), t_us u32, phase u8, n u8, then n x
//                  id u8, flags u8 (bit0 read ok, bit1 torque on, bit2 goal valid), goal i16, pos i16,
//                  speed i16 (steps/s), load i16 (0.1 %), current i16 (raw), voltage u8 (0.1 V), temp u8 (C)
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

static void sendServo() {
  uint8_t p[10 + 2 * 14];
  put32(p, seq);
  put32(p + 4, micros());
  p[8] = phase;
  p[9] = 2;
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

static void sendData() {
  uint8_t *p = frame;
  put32(p, seq++);
  put32(p + 4, micros());
  p += 8;
  for (int k = 0; k < 2; k++) {
    Sensor &s = sensors[k];
    uint8_t flags = 0;
    memset(p, 0, SENSOR_BLOCK);
    int16_t f[3];
    if (readResultant(s, f)) {
      flags |= 1;
      for (int j = 0; j < 3; j++) put16(p + 1 + 2 * j, f[j]);
    }
    if (pxRead(s, ADDR_ARRAY, N_TAXELS * 3) == RD_OK) { flags |= 2; memcpy(p + 7, buf + 6, N_TAXELS * 3); }
    p[0] = flags;
    p += SENSOR_BLOCK;
  }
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
}

static void recalibrate() {
  uint8_t one = 1;
  for (auto &s : sensors) pxWrite(s, ADDR_RECALIB, &one, 1);
  delay(1000);
  sendText("# recalibrated");
}

static void printText() {   // text mode, 10 Hz
  static const char *names[] = {"stop", "close", "open", "off"};
  Serial.printf("%-5s", names[phase]);
  for (auto &s : servos) {
    if (s.ok) Serial.printf(" | ID%d %6.1f deg load %5.1f%% cur %4d", s.id, servoDeg(s.pos),
                            s.load * 0.1f, s.current);
    else Serial.printf(" | ID%d no reply", s.id);
  }
  for (auto &s : sensors) {
    int16_t f[3];
    if (readResultant(s, f)) Serial.printf(" | %s_Fz %6.2f N", s.name, f[2] * 0.05f);
    else Serial.printf(" | %s ---", s.name);
  }
  Serial.println();
}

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
  Serial.printf("# finger_monitor: " SERVO_NAME " servos %d/%d, Paxini GEN%d (%d taxels)\n", ID_1, ID_2, PAXINI_GEN, N_TAXELS);
  Serial.println("# commands: m = start/stop finger, c = recalibrate, p = pause, s = status, B = binary, T = text");
  printStatus();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'B') { binaryMode = true; paused = false; }
    else if (c == 'T') { binaryMode = false; Serial.println("# text mode"); }
    else if (c == 'm') {
      enterPhase(phase == PH_STOP ? PH_CLOSE : PH_STOP);
      sendText(phase == PH_STOP ? "# finger stopped (torque off)" : "# finger test running");
    }
    else if (c == 'c') recalibrate();
    else if (c == 'p') paused = !paused;
    else if (c == 's') { if (binaryMode) sendStatus(); printStatus(); }
  }
  updateMotion();
  if (paused) return;

  static elapsedMicros tData;
  static elapsedMillis tStatus;
  uint32_t period = binaryMode ? 12000 : 100000;   // 83 Hz (sensor refresh) / 10 Hz text
  if (tData < period) return;
  tData -= period;
  if (tData > period) tData = 0;

  readServos();
  if (binaryMode) {
    sendServo();
    sendData();
    if (tStatus >= 1000) { tStatus = 0; sendStatus(); }
  } else {
    printText();
  }
}
