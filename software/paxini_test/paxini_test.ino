// Paxini PX6AX GEN4 / GEN3 (DP-S2015-Elite) x2 bring-up test for the palm board + Teensy 4.0
//
// Port of the vendor GEN4 "SPI Example.c" to Teensyduino. Set PAXINI_GEN below to 3 for GEN3 sensors
// (GEN3 support follows the GEN3 manual and is untested on hardware).
//   - SPI0: SCK=13 (51R on board), MOSI=11, MISO=12, mode 3, MSB first
//   - Sensor A (J1): CS1=3, CS2=4, CS3=5     Sensor B (J2): CS1=6, CS2=7, CS3=8
//   - Select = factory DP address CS3/CS2/CS1 = 0/1/1, deselect = all high
//   - Read : 0xFB, addr(LE16), len(LE16) -> wait >=25us -> status + data + CRC8 -> wait >=25us
//   - Write: 0x79, addr(LE16), len(LE16), data, CRC8
//
// Output (115200 baud, also works with the Arduino Serial Plotter):
//   A_Fx:.. A_Fy:.. A_Fz:.. B_Fx:.. B_Fy:.. B_Fz:..   (resultant force in N)
// Serial commands (type in the Serial Monitor and press Enter):
//   a / b  : dump the taxel array (85 on GEN4, 52 on GEN3, Fx Fy Fz each) of sensor A / B once
//   c      : re-calibrate (zero) both sensors -- do it with nothing touching them
//   p      : pause / resume the streaming
//   s      : print power status and error counters
//   B / T  : switch to the binary stream for the PC viewer (tools/paxini_viewer) / back to text

#include <SPI.h>

static const uint32_t SPI_HZ = 1000000;        // manual gives no max; 1 MHz is conservative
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

// ---- sensor generation: 4 = PX6AX GEN4, 3 = PX6AX GEN3 (both DP-S2015-Elite) ----
#define PAXINI_GEN 4

// Both: taxel array at 1038, each taxel Fx int8, Fy int8, Fz uint8.
#if PAXINI_GEN == 4
static const uint16_t N_TAXELS = 85;
static const uint16_t ADDR_RESULTANT = 20050; // Fx, Fy, Fz int16 LE, 0.05 N/LSB
static const uint16_t LEN_RESULTANT = 6;
#elif PAXINI_GEN == 3
static const uint16_t N_TAXELS = 52;
static const uint16_t ADDR_RESULTANT = 1008;  // Fx int8, Fy int8, Fz uint8, 0.1 N/LSB
static const uint16_t LEN_RESULTANT = 3;
#else
#error "PAXINI_GEN must be 3 or 4"
#endif
static const uint16_t ADDR_ARRAY = 1038;
static const uint16_t ADDR_RECALIB = 3;       // user config area, write 1

static const int PIN_VSENSE = 14;  // VIN_RAW * 10/57
static const int PIN_PD_PG = 15;   // low = USB-C PD contract OK

static uint8_t buf[600];

// ---- CRC8 (table from the Paxini manual 4.2.6) ----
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

// ---- chip select: address 011 = CS3 low, CS2 high, CS1 high; all high = deselect ----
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


// Read `len` bytes from the application area. On success data is at buf[6 .. 6+len-1]
// (buf[5] = status byte).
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

  // all 0xFF / all 0x00 => nobody drove MISO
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

static void printPower() {
  float vin = analogRead(PIN_VSENSE) * 3.3f / 1023.0f * 57.0f / 10.0f;
  Serial.printf("# power: VIN_RAW = %.2f V, PD_PG = %s\n", vin,
                digitalRead(PIN_PD_PG) ? "HIGH (no PD contract)" : "LOW (PD OK)");
  for (auto &s : sensors)
    Serial.printf("# sensor %s: ok=%lu crc_err=%lu no_response=%lu\n", s.name, s.ok, s.crcErr, s.noResp);
}

// Resultant force in 0.05 N units, same sign convention for both generations (pressing = negative Fz,
// as the GEN4 outputs it; the GEN3 gives Fz as 0..255, so it is negated here). Data comes from buf.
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

static void dumpArray(Sensor &s) {
  ReadResult r = pxRead(s, ADDR_ARRAY, N_TAXELS * 3);
  if (r != RD_OK) {
    Serial.printf("# sensor %s: array read failed (%s)\n", s.name, r == RD_CRC ? "CRC" : "no response");
    return;
  }
  Serial.printf("# sensor %s taxels (idx: Fx Fy Fz raw)\n", s.name);
  for (int i = 0; i < N_TAXELS; i++) {
    int8_t fx = (int8_t)buf[6 + 3 * i];
    int8_t fy = (int8_t)buf[6 + 3 * i + 1];
    uint8_t fz = buf[6 + 3 * i + 2];
    Serial.printf("%2d:%4d%4d%4u%s", i + 1, fx, fy, fz, (i % 5 == 4) ? "\n" : "  |  ");
  }
  Serial.println();
}

static bool paused = false;
static bool binaryMode = false;

// ---- binary stream for the PC viewer (tools/paxini_viewer) ----
// frame: 0xA5 0x5A | type u8 | len u16 LE | payload | CRC8 (same table) over type..payload
//   type 1 data  : seq u32, t_us u32, then per sensor (A, B): flags u8 (bit0 resultant ok, bit1 array ok),
//                  Fx Fy Fz int16 LE (0.05 N/LSB), N_TAXELS x (Fx int8, Fy int8, Fz uint8)
//                  (the viewer tells GEN4 / GEN3 apart by the frame length: 85 or 52 taxels)
//   type 2 status: VIN_RAW mV u16, PD_PG u8, then per sensor ok, crc_err, no_response (u32 each)
//   type 3 text  : ASCII message
static const uint16_t SENSOR_BLOCK = 1 + 6 + N_TAXELS * 3;
static uint8_t frame[5 + 8 + 2 * SENSOR_BLOCK + 1];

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

static void put32(uint8_t *p, uint32_t v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }

static void sendStatus() {
  uint8_t p[3 + 24];
  uint16_t mv = (uint16_t)(analogRead(PIN_VSENSE) * 3300.0f / 1023.0f * 5.7f);
  p[0] = mv & 0xFF; p[1] = mv >> 8;
  p[2] = digitalRead(PIN_PD_PG);
  for (int k = 0; k < 2; k++) {
    put32(p + 3 + 12 * k, sensors[k].ok);
    put32(p + 7 + 12 * k, sensors[k].crcErr);
    put32(p + 11 + 12 * k, sensors[k].noResp);
  }
  sendFrame(2, p, sizeof(p));
}

static void sendData() {
  static uint32_t seq = 0;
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
      for (int j = 0; j < 3; j++) { p[1 + 2 * j] = f[j] & 0xFF; p[2 + 2 * j] = (uint16_t)f[j] >> 8; }
    }
    if (pxRead(s, ADDR_ARRAY, N_TAXELS * 3) == RD_OK) { flags |= 2; memcpy(p + 7, buf + 6, N_TAXELS * 3); }
    p[0] = flags;
    p += SENSOR_BLOCK;
  }
  sendFrame(1, frame, 8 + 2 * SENSOR_BLOCK);
}

static void recalibrate() {
  uint8_t one = 1;
  for (auto &s : sensors) pxWrite(s, ADDR_RECALIB, &one, 1);
  delay(1000);
  sendText("# recalibrated");
}

void setup() {
  // keep every CS high (the board has 10k pull-ups too) so both sensors stay in SPI mode
  for (auto &s : sensors) {
    pinMode(s.cs1, OUTPUT);
    pinMode(s.cs2, OUTPUT);
    pinMode(s.cs3, OUTPUT);
    csRelease(s);
  }
  pinMode(PIN_PD_PG, INPUT_PULLUP);
  SPI.begin();

  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}
  delay(500);  // let the sensors finish their power-on init
  Serial.printf("# Paxini PX6AX GEN%d test, %d taxels", PAXINI_GEN, N_TAXELS);
  Serial.println("  (commands: a, b = taxel dump, c = recalibrate, p = pause, s = status,"
                 " B = binary stream for the PC viewer, T = back to text)");
  printPower();
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'B') { binaryMode = true; paused = false; }
    else if (c == 'T') { binaryMode = false; Serial.println("# text mode"); }
    else if (c == 'c') recalibrate();
    else if (c == 'p') paused = !paused;
    else if (c == 's') { if (binaryMode) sendStatus(); else printPower(); }
    else if (!binaryMode && c == 'a') dumpArray(sensors[0]);
    else if (!binaryMode && c == 'b') dumpArray(sensors[1]);
  }
  if (paused) return;

  if (binaryMode) {
    static elapsedMicros tData;
    static elapsedMillis tStatus;
    if (tData >= 12000) {          // sensor internal refresh 83.3 Hz = 12 ms
      tData -= 12000;
      if (tData > 12000) tData = 0;  // fell behind: don't burst
      sendData();
    }
    if (tStatus >= 1000) { tStatus = 0; sendStatus(); }
    return;
  }

  static uint32_t last = 0;
  if (millis() - last < 20) return;  // 50 Hz print rate (sensor updates at 83.3 Hz)
  last = millis();

  for (int k = 0; k < 2; k++) {
    Sensor &s = sensors[k];
    float f[3] = {NAN, NAN, NAN};
    int16_t r[3];
    if (readResultant(s, r)) {
      for (int j = 0; j < 3; j++) f[j] = r[j] * 0.05f;
    }
    Serial.printf("%s_Fx:%.2f %s_Fy:%.2f %s_Fz:%.2f ", s.name, f[0], s.name, f[1], s.name, f[2]);
  }
  Serial.println();
}
