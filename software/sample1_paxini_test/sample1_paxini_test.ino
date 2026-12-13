// Paxini PX6AX GEN4 / GEN3 (DP-S2015-Elite) bring-up test for the palm board + Teensy 4.0, up to 4 sensors
//
// Port of the vendor GEN4 "SPI Example.c" to Teensyduino (sensor code in Paxini.h). Set the generation of the
// sensor on each connector in SENSOR_GEN below; GEN4 and GEN3 may be mixed (GEN3 follows the GEN3 manual and is
// untested on hardware).
//   - SPI0: SCK=13 (51R on board), MOSI=11, MISO=12, mode 3, MSB first
//   - Sensor A (J1): CS1=3, CS2=4, CS3=5        Sensor B (J2): CS1=6, CS2=7, CS3=8
//   - Sensor C (J15): CS1=9, CS2=10, CS3=20     Sensor D (J16): CS1=21, CS2=22, CS3=23   (board v0.7)
//   - Select = factory DP address CS3/CS2/CS1 = 0/1/1, deselect = all high
//
// Output (115200 baud, also works with the Arduino Serial Plotter):
//   A_Fx:.. A_Fy:.. A_Fz:.. B_Fx:.. ...   (resultant force in N, sensors in use only)
// Serial commands (type in the Serial Monitor and press Enter):
//   1 2 3 4 : dump the taxel array (85 on GEN4, 52 on GEN3, Fx Fy Fz each) of sensor A / B / C / D once
//             (a / b also work for A / B)
//   c       : re-calibrate (zero) all sensors -- do it with nothing touching them
//   p       : pause / resume the streaming
//   s       : print power status and error counters
//   B / T   : switch to the binary stream for the PC viewer (software/hand_viewer) / back to text

#include "Paxini.h"

// ---- sensor generation on each connector: 4 = PX6AX GEN4, 3 = PX6AX GEN3, 0 = nothing plugged in ----
//                                 A (J1)  B (J2)  C (J15)  D (J16)
const uint8_t SENSOR_GEN[PX_MAX] = {4,      4,      4,       4};
// Connectors left at 4 / 3 without a sensor only cost a short read now and then (no_response grows).

static const int PIN_VSENSE = 14;  // VIN_RAW * 10/57
static const int PIN_PD_PG = 15;   // low = USB-C PD contract OK

static uint16_t vinMv() { return (uint16_t)(analogRead(PIN_VSENSE) * 3300.0f / 1023.0f * 5.7f); }

static void printPower() {
  Serial.printf("# power: VIN_RAW = %.2f V, PD_PG = %s\n", vinMv() / 1000.0f,
                digitalRead(PIN_PD_PG) ? "HIGH (no PD contract)" : "LOW (PD OK)");
  for (auto &s : pxSensors) {
    if (s.gen) Serial.printf("# sensor %s: GEN%d ok=%lu crc_err=%lu no_response=%lu\n", s.name, s.gen, s.ok, s.crcErr, s.noResp);
    else Serial.printf("# sensor %s: not used (SENSOR_GEN = 0)\n", s.name);
  }
}

static void dumpArray(PxSensor &s) {
  if (!s.gen) { Serial.printf("# sensor %s: not used (SENSOR_GEN = 0)\n", s.name); return; }
  if (!pxReadArray(s)) { Serial.printf("# sensor %s: array read failed\n", s.name); return; }
  Serial.printf("# sensor %s (GEN%d) taxels (idx: Fx Fy Fz raw)\n", s.name, s.gen);
  int n = pxTaxels(s);
  for (int i = 0; i < n; i++) {
    int8_t fx = (int8_t)s.tax[3 * i];
    int8_t fy = (int8_t)s.tax[3 * i + 1];
    uint8_t fz = s.tax[3 * i + 2];
    Serial.printf("%2d:%4d%4d%4u%s", i + 1, fx, fy, fz, (i % 5 == 4) ? "\n" : "  |  ");
  }
  Serial.println();
}

static bool paused = false;
static bool binaryMode = false;

// ---- binary stream for the PC viewer (software/hand_viewer) ----
// frame: 0xA5 0x5A | type u8 | len u16 LE | payload | CRC8 (same table) over type..payload
//   type 6 data  : see Paxini.h (generation per sensor, up to 4 sensors)
//   type 2 status: VIN_RAW mV u16, PD_PG u8, then per sensor ok, crc_err, no_response (u32 each)
//   type 3 text  : ASCII message
static uint8_t frame[PX_DATA_MAX];

static void sendFrame(uint8_t type, const uint8_t *payload, uint16_t len) {
  uint8_t h[5] = {0xA5, 0x5A, type, (uint8_t)(len & 0xFF), (uint8_t)(len >> 8)};
  uint8_t crc = pxCrc8(h + 2, 3);
  crc = pxCrc8(payload, len, crc);
  Serial.write(h, 5);
  Serial.write(payload, len);
  Serial.write(crc);
}

static void sendText(const char *msg) {
  if (binaryMode) sendFrame(3, (const uint8_t *)msg, strlen(msg));
  else Serial.println(msg);
}

static void sendStatus() {
  uint8_t p[3 + 12 * PX_MAX];
  sendFrame(2, p, pxStatusPayload(p, vinMv(), digitalRead(PIN_PD_PG)));
}

static void sendData() {
  static uint32_t seq = 0;
  pxPollAll(PX_MAX);               // resultant + taxels of every sensor (about 2.2 ms per GEN4 sensor)
  sendFrame(6, frame, pxDataPayload(frame, seq++, micros()));
}

static void recalibrate() {
  pxRecalibrateAll();
  delay(1000);
  sendText("# recalibrated");
}

void setup() {
  pxBegin(SENSOR_GEN);             // every CS high (the board has 10k pull-ups too): the sensors stay in SPI mode
  pinMode(PIN_PD_PG, INPUT_PULLUP);

  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}
  delay(500);  // let the sensors finish their power-on init
  Serial.print("# Paxini PX6AX test, sensors:");
  for (auto &s : pxSensors)
    if (s.gen) Serial.printf(" %s GEN%d (%d taxels)", s.name, s.gen, pxTaxels(s));
  Serial.println();
  Serial.println("# commands: 1-4 = taxel dump of A-D, c = recalibrate, p = pause, s = status,"
                 " B = binary stream for the PC viewer, T = back to text");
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
    else if (!binaryMode && c >= '1' && c <= '4') dumpArray(pxSensors[c - '1']);
    else if (!binaryMode && c == 'a') dumpArray(pxSensors[0]);
    else if (!binaryMode && c == 'b') dumpArray(pxSensors[1]);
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

  pxPollAll(0);                    // resultants only
  for (auto &s : pxSensors) {
    if (!s.gen) continue;
    float f[3] = {NAN, NAN, NAN};
    if (s.resOk)
      for (int j = 0; j < 3; j++) f[j] = s.f[j] * 0.05f;
    Serial.printf("%s_Fx:%.2f %s_Fy:%.2f %s_Fz:%.2f ", s.name, f[0], s.name, f[1], s.name, f[2]);
  }
  Serial.println();
}
