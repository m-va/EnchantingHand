// fingertip_monitor: prints the fingertip position of one finger, computed from its two servo positions.
// EnchantingHand palm board (Teensy 4.0), STS3032, HLS3606M or SCS0009 servos, FingerKinematics.h.
//
// The servos are left limp (torque off): move the finger by hand and compare the printed position with
// the real one. 10 lines per second in the Serial Monitor:
//   a1 a2 (servo angles from MiddlePos, deg) | MCP PIP abd (deg) | tip x y z (mm, finger frame) | time of one solve
// Finger frame: origin = gimbal centre, y along the straight finger, z towards the back of the hand,
// x towards the first servo. "stop" = the finger is on its hyperextension stop.
// With ROTATING_THUMB (servos 7 and 8) the line is: a1 a2 | rotation bend PIP (deg) | tip x y z (mm, in the thumb's own
// frame, which turns with the thumb).
// Commands: t = torque on / off (on holds the current position).
//
// SPDX-License-Identifier: MIT

// ---- servo type: STS3032 (default), HLS3606M or SCS0009 (original AmazingHand) ----
// #define SERVO_HLS3606M
// #define SERVO_SCS0009
// ---- thumb: fixed thumb (default) or rotating thumb (STS3032 or HLS3606M) ----
// #define ROTATING_THUMB
#include "BoardServo.h"
#if defined(ROTATING_THUMB)
#include "RotatingThumb.h"
#endif
#include "FingerKinematics.h"

#if defined(ROTATING_THUMB)
const int ID_1 = 7;            // bend servo of the thumb (the one with the rod)
const int ID_2 = 8;            // rotation servo of the thumb
#else
const int ID_1 = 1;            // servo IDs of the finger (ID_1 turns up when closing)
const int ID_2 = 2;
#endif
const float MiddlePos_1 = 0;   // middle position offsets (degrees), as in ah_finger_test
const float MiddlePos_2 = 0;

BoardServo sc;
FingerKinematics fk;
bool torque = false;

void setup() {
#if defined(SERVO_SCS0009)
  fk.useOriginal();               // SCS0009 = original AmazingHand
#endif
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);   // required on this board
  sc.pSerial = &Serial1;
  Serial.begin(115200);
  while (!Serial && millis() < 4000) {}
  Serial.printf("# fingertip_monitor: " SERVO_NAME " servos %d/%d (torque off, move the finger by hand; t = torque)\n",
                ID_1, ID_2);
  sc.EnableTorque(ID_1, 0);
  sc.EnableTorque(ID_2, 0);
}

static bool readAngle(int id, float middle, float &deg, int &raw) {
  if (!sc.Update(id)) return false;
  raw = sc.ReadPos(-1);
  deg = servoDeg(raw) - middle;
  return true;
}

void loop() {
  while (Serial.available()) {
    if (Serial.read() == 't') {
      torque = !torque;
      int raw;
      float deg;
      for (int k = 0; k < 2; k++) {
        int id = k ? ID_2 : ID_1;
        if (torque && readAngle(id, 0, deg, raw)) sc.MoveTo(id, raw, 0);   // hold where it is
        sc.EnableTorque(id, torque);
      }
      Serial.println(torque ? "# torque on (holding)" : "# torque off");
    }
  }

  static elapsedMillis t;
  if (t < 100) return;
  t = 0;

  float a1, a2;
  int r1, r2;
  if (!readAngle(ID_1, MiddlePos_1, a1, r1) || !readAngle(ID_2, MiddlePos_2, a2, r2)) {
    Serial.println("servo: no reply");
    return;
  }
#if defined(ROTATING_THUMB)
  float tip[3], pipPt[3], pip;
  uint32_t t0 = micros();
  thumbForward(a1, tip, pipPt, pip);
  uint32_t dt = micros() - t0;
  Serial.printf("%6.1f %6.1f | rotation %6.1f bend %6.1f PIP %6.1f | tip %6.1f %6.1f %6.1f mm | %lu us\n",
                a1, a2, thumbRotation(a2), thumbBend(a1), pip, tip[0], tip[1], tip[2], dt);
#else
  FingerPose p;
  uint32_t t0 = micros();
  bool ok = fk.forward(a1, a2, p);
  uint32_t dt = micros() - t0;
  if (!ok) {
    Serial.printf("%6.1f %6.1f | no solution\n", a1, a2);
    return;
  }
  Serial.printf("%6.1f %6.1f | MCP %6.1f PIP %6.1f abd %6.1f | tip %6.1f %6.1f %6.1f mm | %lu us%s\n",
                a1, a2, p.mcp, p.pip, p.abd, p.tip[0], p.tip[1], p.tip[2], dt, p.atStop ? "  stop" : "");
#endif
}
