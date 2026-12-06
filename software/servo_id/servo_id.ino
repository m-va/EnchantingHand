// servo_id: list the servos on the EnchantingHand palm board and set a servo's ID.
//
// Plug in ONE servo (new servos all have ID 1), upload, open the Serial Monitor (any baud, "Newline" or "Both NL & CR").
// It shows the board's power, checks the servo bus and lists the IDs that answer.
// With exactly one servo found, type the new ID (e.g. 2) and press Enter. Press Enter alone to scan again.
// AmazingHand IDs: index 1-2, middle 3-4, ring 5-6, thumb 7-8.
//
// SPDX-License-Identifier: MIT

// ---- servo type: STS3032 (default), HLS3606M or SCS0009 (original AmazingHand) ----
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
#include "BoardServo.h"

static const int PIN_TXEN = 2, PIN_VSENSE = 14, PIN_PD_PG = 15;
static const uint8_t ADDR_ID = 5;   // same on SCS0009, STS3032, HLS3606M

BoardServo sc;
int found[254], nFound = 0;

// The board's RX buffer hears our own TX: send a ping and check that it comes back.
bool busEcho() {
  uint8_t p[6] = {0xFF, 0xFF, 0xFE, 0x02, 0x01, 0};
  p[5] = ~(uint8_t)(0xFE + 0x02 + 0x01);
  while (Serial1.available()) Serial1.read();
  Serial1.write(p, 6);
  Serial1.flush();
  uint8_t r[6]; int n = 0;
  elapsedMicros t;
  while (t < 3000 && n < 6) if (Serial1.available()) r[n++] = Serial1.read();
  delay(5);
  while (Serial1.available()) Serial1.read();       // drop replies to the broadcast (there should be none)
  return n == 6 && memcmp(r, p, 6) == 0;
}

void scan() {
  Serial.println("\n==== servo_id (" SERVO_NAME ") ====");
  float vin = analogRead(PIN_VSENSE) * 3.3f / 1023.0f * 57.0f / 10.0f;
  Serial.printf("power: VIN_RAW = %.2f V, PD_PG = %s\n", vin, digitalRead(PIN_PD_PG) ? "HIGH (no PD)" : "LOW (PD OK)");
  if (vin < 8.0f) Serial.println("  -> no 9 V: connect a USB-C PD charger or power bank (9 V). The servos have no power.");
  bool echo = busEcho();
  Serial.printf("servo bus: %s\n", echo ? "OK" : "NO ECHO -> check the Teensy soldering (pins 0, 1, 2) and U2/U3");
  nFound = 0;
  for (int id = 0; id <= 253; id++)
    if (sc.Ping(id) == id) found[nFound++] = id;
  Serial.print("servos found, ID:");
  for (int i = 0; i < nFound; i++) Serial.printf(" %d", found[i]);
  Serial.println(nFound ? "" : " none");
  if (nFound == 0) {
    Serial.println("  -> check the servo cable and the power. Two servos with the same ID do not answer: plug in one.");
    Serial.println("     Also check the servo type at the top of the sketch.");
  } else if (nFound == 1) {
    Serial.printf("Type the new ID for servo %d (0-253) and press Enter. Enter alone = scan again.\n", found[0]);
  } else {
    Serial.println("To change an ID, plug in only one servo. Enter = scan again.");
  }
}

void setId(int oldId, int newId) {
  sc.unLockEprom(oldId);
  sc.writeByte(oldId, ADDR_ID, newId);
  delay(10);
  sc.LockEprom(newId);
  delay(10);
  if (sc.Ping(newId) == newId) Serial.printf("ID %d -> %d: done.\n", oldId, newId);
  else Serial.printf("ID %d -> %d: no answer with the new ID. Scan again.\n", oldId, newId);
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(1000000);
  Serial1.transmitterEnable(PIN_TXEN);
  sc.pSerial = &Serial1;
  pinMode(PIN_PD_PG, INPUT_PULLUP);
  while (!Serial && millis() < 4000) {}
  delay(300);
  scan();
}

void loop() {
  static String line;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c != '\n') { line += c; continue; }
    line.trim();
    if (line.length() == 0) scan();
    else {
      int v = line.toInt();
      if (nFound != 1) Serial.println("Plug in exactly one servo and scan again (Enter).");
      else if (v < 0 || v > 253 || (v == 0 && line != "0")) Serial.println("Type a number 0-253.");
      else if (v == found[0]) Serial.println("That is already its ID.");
      else { setId(found[0], v); scan(); }
    }
    line = "";
  }
}
