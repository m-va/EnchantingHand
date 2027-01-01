// ah_finger_test: AmazingHand Enhanced finger test, running on the Teensy 4.0 of the EnchantingHand palm board.
//
// Port of AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_FingerTest.py
// (Pollen Robotics, https://github.com/pollen-robotics/AmazingHand, branch Amazing-Hand-Enhanced, Apache-2.0).
// Changes: rewritten in C++ for Teensy + FTServo instead of Python + rustypot; bus direction and
// echo handling for the palm board, STS3032, HLS3606M or SCS0009 servos (BoardServo.h; SCS0009 closes to 90 deg as in
// the original AmazingHand example); torque is switched back
// on at the start of every cycle; positions are printed to the USB serial port.
//
// Moves one finger (two servos): close 3 s -> open 1 s -> torque off 3 s, repeated.
// With ROTATING_THUMB it moves the rotating thumb instead: turn to 60 deg, bend 30 deg -> straight and open -> torque
// off. Keep the other fingers open. Calculated only, not tested on a real hand.
// Positions are printed in degrees from the centre (Serial Monitor, any baud rate).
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

// Finger parameters
#if defined(ROTATING_THUMB)
const int ID_1 = 7;            // bend servo of the thumb (the one with the rod)
const int ID_2 = 8;            // rotation servo of the thumb
#else
const int ID_1 = 1;            // change to the servo IDs of the finger you want to test
const int ID_2 = 2;
#endif
const float MiddlePos_1 = 0;   // middle position offset for ID_1 (degrees)
const float MiddlePos_2 = 0;   // middle position offset for ID_2 (degrees)
#if defined(SERVO_SCS0009)
const float CloseAngle = 90;   // original AmazingHand (AmazingHand_FingerTest.py on the main branch)
#else
const float CloseAngle = 80;   // AmazingHand Enhanced
#endif
const float OpenAngle = 30;
const int Speed = 0;           // 0 = servo's maximum speed (the Python example does not set a speed)

BoardServo sc;

void printPosition(int id) {
  if (sc.Update(id)) Serial.printf("ID%d: %.1f  ", id, servoDeg(sc.ReadPos(-1)));
  else Serial.printf("ID%d: no reply  ", id);
}

void printPositions() {
  printPosition(ID_1);
  printPosition(ID_2);
  Serial.println();
}

#if defined(ROTATING_THUMB)
const float TestRotation = 60, TestBend = 30;   // degrees
const float ThumbSpeed = 1.5;                   // rad/s (slow, for the first test)

void CloseFinger() {
  sc.MoveTo(ID_2, servoPos(MiddlePos_2 + thumbRotationServo(TestRotation)), servoSpeed(ThumbSpeed), 0);
  delay(1000);
  sc.MoveTo(ID_1, servoPos(MiddlePos_1 + thumbBendServo(TestBend)), servoSpeed(ThumbSpeed), 0);
}

void OpenFinger() {
  sc.MoveTo(ID_1, servoPos(MiddlePos_1), servoSpeed(ThumbSpeed), 0);
  sc.MoveTo(ID_2, servoPos(MiddlePos_2), servoSpeed(ThumbSpeed), 0);
}
#else
void CloseFinger() {
  sc.MoveTo(ID_1, servoPos(MiddlePos_1 + CloseAngle), Speed, 0);
  sc.MoveTo(ID_2, servoPos(MiddlePos_2 - CloseAngle), Speed, 0);
}

void OpenFinger() {
  sc.MoveTo(ID_1, servoPos(MiddlePos_1 - OpenAngle), Speed, 0);
  sc.MoveTo(ID_2, servoPos(MiddlePos_2 + OpenAngle), Speed, 0);
}
#endif

void setup() {
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);
  sc.pSerial = &Serial1;
  Serial.begin(115200);
  delay(1000);
}

void loop() {
  sc.EnableTorque(ID_1, 1);
  sc.EnableTorque(ID_2, 1);

  CloseFinger();
  delay(3000);
  printPositions();

  OpenFinger();
  delay(1000);
  printPositions();

  Serial.println("  /  ");
  sc.EnableTorque(ID_1, 0);
  sc.EnableTorque(ID_2, 0);
  delay(3000);
}
