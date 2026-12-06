// ah_demo: AmazingHand Enhanced demo sequence, running on the Teensy 4.0 of the EnchantingHand palm board.
//
// Port of AmazingHand_Enhanced/PythonExample/AmazingHand-Enhanced_Demo_R.py
// (Pollen Robotics, https://github.com/pollen-robotics/AmazingHand, branch Amazing-Hand-Enhanced, Apache-2.0).
// Changes: rewritten in C++ for Teensy + FTServo instead of Python + rustypot; bus direction and
// echo handling for the palm board, STS3032 or HLS3606M servos (BoardServo.h). Poses, timings and speeds are the same as the Python example.
//
// Servo IDs: index 1-2, middle 3-4, ring 5-6, thumb 7-8.
//
// SPDX-License-Identifier: Apache-2.0

// ---- servo type: STS3032 (default) or HLS3606M ----
// #define SERVO_HLS3606M
#include "BoardServo.h"

// Side
const int Side = 1;  // 1 = right hand, 2 = left hand

// Speed (rad/s, as in the Python example)
const float MaxSpeed = 10;
const float CloseSpeed = 3;

// Fingers middle poses: offsets in degrees, replace with your calibration results
const float MiddlePos[8] = {0, 0, 0, 0, 0, 0, 0, 0};

BoardServo sc;

void MoveFinger(int k, float Angle_1, float Angle_2, float Speed) {
  u8 id[2] = {(u8)(2 * k + 1), (u8)(2 * k + 2)};
  s16 pos[2] = {(s16)servoPos(MiddlePos[2 * k] + Angle_1), (s16)servoPos(MiddlePos[2 * k + 1] + Angle_2)};
  u16 spd[2] = {(u16)servoSpeed(Speed), (u16)servoSpeed(Speed)};
  u8 acc[2] = {0, 0};
  sc.SyncMoveTo(id, 2, pos, spd, acc);
}
void Move_Index(float a1, float a2, float s) { MoveFinger(0, a1, a2, s); }
void Move_Middle(float a1, float a2, float s) { MoveFinger(1, a1, a2, s); }
void Move_Ring(float a1, float a2, float s) { MoveFinger(2, a1, a2, s); }
void Move_Thumb(float a1, float a2, float s) { MoveFinger(3, a1, a2, s); }

void Middle() {
  Move_Index(0, 0, MaxSpeed);
  Move_Middle(0, 0, MaxSpeed);
  Move_Ring(0, 0, MaxSpeed);
  Move_Thumb(0, 0, MaxSpeed);
}

void OpenHand() {
  Move_Index(-30, 30, MaxSpeed);
  Move_Middle(-30, 30, MaxSpeed);
  Move_Ring(-30, 30, MaxSpeed);
  Move_Thumb(-30, 30, MaxSpeed);
}

void CloseHand() {
  Move_Index(80, -80, CloseSpeed);
  Move_Middle(80, -80, CloseSpeed);
  Move_Ring(80, -80, CloseSpeed);
  Move_Thumb(70, -70, CloseSpeed + 1);
}

void OpenHand_Progressive() {
  Move_Index(-30, 30, MaxSpeed - 2);
  delay(200);
  Move_Middle(-30, 30, MaxSpeed - 2);
  delay(200);
  Move_Ring(-30, 30, MaxSpeed - 2);
  delay(200);
  Move_Thumb(-30, 30, MaxSpeed - 2);
}

void SpreadHand() {
  if (Side == 1) {
    Move_Index(0, 65, MaxSpeed);
    Move_Middle(-30, 30, MaxSpeed);
    Move_Ring(-65, 0, MaxSpeed);
    Move_Thumb(-65, 0, MaxSpeed);
  } else {
    Move_Index(-65, 0, MaxSpeed);
    Move_Middle(-30, 30, MaxSpeed);
    Move_Ring(0, 65, MaxSpeed);
    Move_Thumb(0, 65, MaxSpeed);
  }
}

void ClenchHand() {
  if (Side == 1) {
    Move_Index(-50, 5, MaxSpeed);
    Move_Middle(-30, 30, MaxSpeed);
    Move_Ring(0, 55, MaxSpeed);
    Move_Thumb(0, 65, MaxSpeed);
  } else {
    Move_Index(-5, 50, MaxSpeed);
    Move_Middle(-30, 30, MaxSpeed);
    Move_Ring(-55, 0, MaxSpeed);
    Move_Thumb(-65, 0, MaxSpeed);
  }
}

void Index_Pointing() {
  Move_Index(-30, 30, MaxSpeed);
  Move_Middle(80, -80, MaxSpeed);
  Move_Ring(80, -80, MaxSpeed);
  Move_Thumb(80, -80, MaxSpeed);
}

void Nonono() {
  Index_Pointing();
  for (int i = 0; i < 3; i++) {
    delay(200);
    Move_Index(-10, 80, MaxSpeed);
    delay(200);
    Move_Index(-80, 10, MaxSpeed);
  }
  Move_Index(-35, 35, MaxSpeed);
  delay(400);
}

void Perfect() {
  if (Side == 1) {
    Move_Index(45, -45, MaxSpeed - 3);
    Move_Middle(0, 0, MaxSpeed);
    Move_Ring(-20, 20, MaxSpeed);
    Move_Thumb(50, 5, MaxSpeed);
  } else {
    Move_Index(45, -45, MaxSpeed - 3);
    Move_Middle(0, 0, MaxSpeed);
    Move_Ring(-20, 20, MaxSpeed);
    Move_Thumb(-5, -50, MaxSpeed);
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
  Move_Ring(80, -80, MaxSpeed);
  Move_Thumb(80, -80, MaxSpeed);
}

void Scissors() {
  Victory();
  for (int i = 0; i < 3; i++) {
    delay(200);
    if (Side == 1) {
      Move_Index(-50, 20, MaxSpeed);
      Move_Middle(-20, 50, MaxSpeed);
    } else {
      Move_Index(-20, 50, MaxSpeed);
      Move_Middle(-50, 20, MaxSpeed);
    }
    delay(200);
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
  Move_Index(80, -80, MaxSpeed);
  if (Side == 1) Move_Thumb(-10, -80, MaxSpeed);
  else Move_Thumb(80, 10, MaxSpeed);
  Move_Middle(80, -80, MaxSpeed);
  Move_Ring(80, -80, MaxSpeed);
}

void Fuck() {
  Move_Index(80, -80, MaxSpeed);
  Move_Middle(-30, 30, MaxSpeed);
  Move_Ring(80, -80, MaxSpeed);
  if (Side == 1) Move_Thumb(-10, -80, MaxSpeed);
  else Move_Thumb(80, 10, MaxSpeed);
}

void setup() {
  Serial1.begin(1000000);
  Serial1.transmitterEnable(2);
  sc.pSerial = &Serial1;
  delay(1000);
  for (int id = 1; id <= 8; id++) sc.EnableTorque(id, 1);
  Middle();
  delay(3000);
}

void loop() {
  OpenHand();             delay(500);
  CloseHand();            delay(3000);
  OpenHand_Progressive(); delay(500);
  SpreadHand();           delay(600);
  ClenchHand();           delay(600);
  OpenHand();             delay(200);
  Index_Pointing();       delay(400);
  Nonono();               delay(500);
  OpenHand();             delay(300);
  Perfect();              delay(800);
  OpenHand();             delay(400);
  Victory();              delay(500);
  Scissors();             delay(500);
  OpenHand();             delay(400);
  Pinched();              delay(1400);
  Fuck();                 delay(800);
}
