// Paxini.h: Paxini PX6AX fingertip sensors (DP-S2015-Elite, GEN4 or GEN3) on the EnchantingHand palm board.
//
// Up to 4 sensors on one SPI bus (SPI0: SCK 13 via 51R, MOSI 11, MISO 12, mode 3, MSB first):
//   A = J1 (CS1..3 = pins 3, 4, 5)     B = J2 (6, 7, 8)
//   C = J15 (9, 10, 20)                D = J16 (21, 22, 23)        (J15 / J16: palm board v0.7)
// Each sensor has its own generation (4 = GEN4, 3 = GEN3, 0 = not used), so GEN4 and GEN3 can be mixed.
// The sketch passes them to pxBegin():   const uint8_t SENSOR_GEN[PX_MAX] = {4, 4, 0, 0};  pxBegin(SENSOR_GEN);
//
// Select = factory DP address CS3/CS2/CS1 = 0/1/1, deselect = all high (the sensors choose SPI at power-on
// because all CS lines are high; the board has 10k pull-ups).
// Read : 0xFB, addr LE16, len LE16 -> wait >= 25 us -> status + data + CRC8 -> wait >= 25 us
// Write: 0x79, addr LE16, len LE16, data, CRC8
//   GEN4: 85 taxels, resultant at 20050 (Fx Fy Fz int16, 0.05 N/LSB, pressing = negative Fz)
//   GEN3: 52 taxels, resultant at 1008 (Fx Fy int8, Fz uint8, 0.1 N/LSB); converted here to the GEN4 units
//   both: taxel array at 1038 (Fx int8, Fy int8, Fz uint8 per taxel), recalibrate = write 1 to 3
// A sensor that stops answering is only retried every PX_RETRY_EVERY polls, so unplugged connectors
// cost almost no time.
//
// Binary stream to the PC (software/handlib/hand_protocol.py):
//   type 6 data payload  : seq u32, t_us u32, n u8, per sensor: gen u8, flags u8 (bit0 resultant ok,
//                          bit1 taxels ok), Fx Fy Fz int16 LE (0.05 N/LSB), taxels (n x 3 bytes, none if gen 0)
//   type 2 status payload: VIN_RAW mV u16, PD_PG u8, per sensor ok, crc_err, no_response (u32 each)
//
// SPDX-License-Identifier: MIT
#pragma once
#include <SPI.h>

#ifndef PX_SPI_HZ
#define PX_SPI_HZ 1000000          // the manual gives no maximum; 1 MHz is conservative
#endif
static const SPISettings PX_SPI(PX_SPI_HZ, MSBFIRST, SPI_MODE3);

static const int PX_MAX = 4;
static const uint16_t PX_MAX_TAXELS = 85;
static const uint16_t PX_ADDR_ARRAY = 1038;
static const uint16_t PX_ADDR_RECALIB = 3;
static const uint16_t PX_MISS_LIMIT = 25;     // polls without an answer before the sensor is retried less often
static const uint16_t PX_RETRY_EVERY = 40;    // then: one try every 40 polls (about 0.5 s at 12 ms)

enum PxResult { PXR_OK, PXR_CRC, PXR_NORESP };

struct PxSensor {
  const char *name;
  uint8_t cs1, cs2, cs3;
  uint8_t gen;                     // 4, 3, 0 = not used
  uint32_t ok, crcErr, noResp;     // read counters
  bool resOk, arrOk;               // latest resultant / taxel array valid
  int16_t f[3];                    // resultant Fx Fy Fz, 0.05 N/LSB
  uint8_t tax[PX_MAX_TAXELS * 3];  // latest taxel array (kept until the next successful read)
  uint16_t misses, skip;
};

static PxSensor pxSensors[PX_MAX] = {
  {"A", 3, 4, 5, 0, 0, 0, 0, false, false, {0, 0, 0}, {0}, 0, 0},
  {"B", 6, 7, 8, 0, 0, 0, 0, false, false, {0, 0, 0}, {0}, 0, 0},
  {"C", 9, 10, 20, 0, 0, 0, 0, false, false, {0, 0, 0}, {0}, 0, 0},
  {"D", 21, 22, 23, 0, 0, 0, 0, false, false, {0, 0, 0}, {0}, 0, 0},
};

static uint8_t pxBuf[5 + PX_MAX_TAXELS * 3 + 2];

// ---- CRC8 (table from the Paxini manual) ----
static const uint8_t PX_CRC[] = {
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

static inline uint8_t pxCrc8(const uint8_t *p, uint32_t n, uint8_t crc = 0xFF) {
  while (n--) crc = PX_CRC[crc ^ *p++];
  return crc;
}

static inline uint16_t pxTaxels(const PxSensor &s) { return s.gen == 4 ? 85 : s.gen == 3 ? 52 : 0; }

// ---- chip select: address 011 = CS3 low, CS2 high, CS1 high; all high = deselect ----
static inline void pxSelect(const PxSensor &s) {
  digitalWriteFast(s.cs3, LOW);
  digitalWriteFast(s.cs2, HIGH);
  digitalWriteFast(s.cs1, HIGH);
}
static inline void pxDeselect(const PxSensor &s) {
  digitalWriteFast(s.cs3, HIGH);
  digitalWriteFast(s.cs2, HIGH);
  digitalWriteFast(s.cs1, HIGH);
}

// gens: generation per sensor A..D (4, 3, 0 = not used). All CS lines are driven high, used or not.
static inline void pxBegin(const uint8_t gens[PX_MAX]) {
  for (int k = 0; k < PX_MAX; k++) {
    PxSensor &s = pxSensors[k];
    s.gen = (gens[k] == 4 || gens[k] == 3) ? gens[k] : 0;
    pinMode(s.cs1, OUTPUT);
    pinMode(s.cs2, OUTPUT);
    pinMode(s.cs3, OUTPUT);
    pxDeselect(s);
  }
  SPI.begin();
}

// Read `len` bytes from the application area. On success the data is at pxBuf[6 .. 6+len-1] (pxBuf[5] = status).
static inline PxResult pxRead(PxSensor &s, uint16_t addr, uint16_t len) {
  if ((size_t)len + 7 > sizeof(pxBuf)) return PXR_NORESP;
  pxBuf[0] = 0x7B | 0x80;
  pxBuf[1] = addr & 0xFF;
  pxBuf[2] = addr >> 8;
  pxBuf[3] = len & 0xFF;
  pxBuf[4] = len >> 8;
  memset(pxBuf + 5, 0, len + 2);
  SPI.beginTransaction(PX_SPI);
  pxSelect(s);
  delayMicroseconds(8);
  SPI.transfer(pxBuf, nullptr, 5);   // command (what comes back meanwhile is not used; pxBuf keeps it for the CRC)
  delayMicroseconds(25);
  SPI.transfer(pxBuf + 5, len + 2);  // status + data + CRC8
  delayMicroseconds(25);
  pxDeselect(s);
  SPI.endTransaction();
  delayMicroseconds(8);

  bool allFF = true, all00 = true;   // all 0xFF / all 0x00 => nobody drove MISO
  for (int i = 5; i < 5 + len + 2; i++) {
    if (pxBuf[i] != 0xFF) allFF = false;
    if (pxBuf[i] != 0x00) all00 = false;
  }
  if (allFF || all00) { s.noResp++; return PXR_NORESP; }
  if (pxCrc8(pxBuf, 5 + 1 + len + 1) != 0) { s.crcErr++; return PXR_CRC; }
  s.ok++;
  return PXR_OK;
}

static inline void pxWrite(PxSensor &s, uint16_t addr, const uint8_t *data, uint16_t len) {
  uint8_t w[16];
  if ((size_t)len + 6 > sizeof(w)) return;
  w[0] = 0x79 & 0x7F;
  w[1] = addr & 0xFF;
  w[2] = addr >> 8;
  w[3] = len & 0xFF;
  w[4] = len >> 8;
  memcpy(w + 5, data, len);
  w[5 + len] = pxCrc8(w, 5 + len);
  SPI.beginTransaction(PX_SPI);
  pxSelect(s);
  delayMicroseconds(8);
  for (int i = 0; i < 6 + len; i++) SPI.transfer(w[i]);
  delayMicroseconds(25);
  pxDeselect(s);
  SPI.endTransaction();
  delayMicroseconds(8);
}

// Resultant force into s.f (0.05 N/LSB, the same sign convention for both generations: the GEN3 gives
// Fz as 0..255, so it is negated).
static inline bool pxReadResultant(PxSensor &s) {
  s.resOk = false;
  if (s.gen == 4) {
    if (pxRead(s, 20050, 6) != PXR_OK) return false;
    for (int j = 0; j < 3; j++) s.f[j] = (int16_t)(pxBuf[6 + 2 * j] | (pxBuf[7 + 2 * j] << 8));
  } else if (s.gen == 3) {
    if (pxRead(s, 1008, 3) != PXR_OK) return false;
    s.f[0] = (int8_t)pxBuf[6] * 2;
    s.f[1] = (int8_t)pxBuf[7] * 2;
    s.f[2] = -(int16_t)pxBuf[8] * 2;
  } else {
    return false;
  }
  s.resOk = true;
  return true;
}

static inline bool pxReadArray(PxSensor &s) {
  uint16_t n = pxTaxels(s);
  if (!n || pxRead(s, PX_ADDR_ARRAY, n * 3) != PXR_OK) { s.arrOk = false; return false; }
  memcpy(s.tax, pxBuf + 6, n * 3);
  s.arrOk = true;
  return true;
}

static inline float pxMagnitude(const PxSensor &s) {   // |F| [N]
  return sqrtf((float)s.f[0] * s.f[0] + (float)s.f[1] * s.f[1] + (float)s.f[2] * s.f[2]) * 0.05f;
}

// One poll of every sensor in use: the resultant always, the taxel array of at most `maxArrays` sensors
// (taken in turn; the others keep their last array). A sensor without an answer is retried less often.
static inline void pxPollAll(int maxArrays) {
  static int next = 0;
  bool wantArray[PX_MAX] = {false, false, false, false};
  for (int i = 0, n = 0; i < PX_MAX && n < maxArrays; i++) {
    int k = (next + i) % PX_MAX;
    if (pxSensors[k].gen) { wantArray[k] = true; n++; next = (k + 1) % PX_MAX; }
  }
  for (int k = 0; k < PX_MAX; k++) {
    PxSensor &s = pxSensors[k];
    if (!s.gen) continue;
    if (s.misses >= PX_MISS_LIMIT && ++s.skip % PX_RETRY_EVERY) { s.resOk = s.arrOk = false; continue; }
    if (!pxReadResultant(s)) {
      if (s.misses < 0xFFFF) s.misses++;
      s.arrOk = false;
      continue;
    }
    s.misses = s.skip = 0;
    if (wantArray[k]) pxReadArray(s);
  }
}

static inline void pxRecalibrateAll() {
  uint8_t one = 1;
  for (auto &s : pxSensors)
    if (s.gen) pxWrite(s, PX_ADDR_RECALIB, &one, 1);
}

static inline void pxPut32(uint8_t *p, uint32_t v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }

// Largest type 6 payload: seq, t_us, n, 4 x (gen, flags, Fx Fy Fz, 85 taxels)
static const uint16_t PX_DATA_MAX = 9 + PX_MAX * (2 + 6 + PX_MAX_TAXELS * 3);

// Type 6 data payload into p (PX_DATA_MAX bytes); returns its length.
static inline uint16_t pxDataPayload(uint8_t *p, uint32_t seq, uint32_t tUs) {
  pxPut32(p, seq);
  pxPut32(p + 4, tUs);
  p[8] = PX_MAX;
  uint16_t o = 9;
  for (auto &s : pxSensors) {
    uint16_t n = pxTaxels(s);
    p[o] = s.gen;
    p[o + 1] = (s.resOk ? 1 : 0) | (s.arrOk ? 2 : 0);
    for (int j = 0; j < 3; j++) {
      int16_t v = s.resOk ? s.f[j] : 0;
      p[o + 2 + 2 * j] = v & 0xFF;
      p[o + 3 + 2 * j] = (uint16_t)v >> 8;
    }
    if (s.arrOk) memcpy(p + o + 8, s.tax, n * 3);
    else memset(p + o + 8, 0, n * 3);
    o += 8 + n * 3;
  }
  return o;
}

// Type 2 status payload into p (3 + 12 * PX_MAX bytes); returns its length.
static inline uint16_t pxStatusPayload(uint8_t *p, uint16_t vinMv, uint8_t pdPg) {
  p[0] = vinMv & 0xFF;
  p[1] = vinMv >> 8;
  p[2] = pdPg;
  for (int k = 0; k < PX_MAX; k++) {
    pxPut32(p + 3 + 12 * k, pxSensors[k].ok);
    pxPut32(p + 7 + 12 * k, pxSensors[k].crcErr);
    pxPut32(p + 11 + 12 * k, pxSensors[k].noResp);
  }
  return 3 + 12 * PX_MAX;
}
