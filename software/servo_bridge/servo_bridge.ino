// servo_bridge: USB <-> servo bus bridge for the EnchantingHand palm board (Teensy 4.0)
//
// Turns the Teensy into a USB serial servo adapter, so PC programs written for a Feetech/Waveshare
// bus adapter (e.g. the AmazingHand Python examples using rustypot) can drive the servos on the board.
//
//   PC --USB--> Teensy Serial --> Serial1 TX (pin 1) --> TX buffer (enabled by pin 2) --> servo bus
//   servo bus --> RX buffer --> Serial1 RX (pin 0) --> Teensy Serial --USB--> PC
//
// The board's RX buffer always listens to the bus, so every byte we send comes straight back.
// Those echo bytes are dropped here; the PC only sees the servos' replies, like with a normal adapter.
// The baud rate the PC selects is ignored (USB); the servo bus always runs at BUS_BAUD.
//
// SPDX-License-Identifier: MIT

static const uint32_t BUS_BAUD = 1000000;   // STS3032 factory setting
static const int PIN_TXEN = 2;              // high while transmitting (74AHCT1G126 OE)

static uint32_t echo = 0;                   // bytes sent that have not come back yet
static elapsedMicros sinceBusByte;

void setup() {
  Serial1.begin(BUS_BAUD);
  Serial1.transmitterEnable(PIN_TXEN);
  Serial1.addMemoryForRead(new uint8_t[1024], 1024);
  Serial1.addMemoryForWrite(new uint8_t[1024], 1024);
  Serial.begin(BUS_BAUD);
}

void loop() {
  // PC -> bus
  uint8_t buf[256];
  int n = Serial.available();
  if (n > 0) {
    if (n > (int)sizeof(buf)) n = sizeof(buf);
    n = Serial.readBytes((char *)buf, n);
    Serial1.write(buf, n);
    echo += n;
    sinceBusByte = 0;
  }

  // bus -> PC, without our own echo
  int m = 0;
  while (Serial1.available() && m < (int)sizeof(buf)) {
    int c = Serial1.read();
    sinceBusByte = 0;
    if (echo > 0) { echo--; continue; }
    buf[m++] = c;
  }
  if (m) Serial.write(buf, m);

  // safety net: if some echo bytes never arrived, don't eat the next reply
  if (echo > 0 && sinceBusByte > 2000) echo = 0;
}
