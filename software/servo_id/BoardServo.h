// BoardServo: Feetech bus servos on the EnchantingHand palm board (Teensy 4.0), STS3032, HLS3606M or SCS0009.
//
// Needs the FTServo library by FEETECH (Arduino Library Manager: "FTServo"). Choose the servo in the
// sketch, before including this file:
//     // #define SERVO_HLS3606M     <- uncomment for HLS3606M; default is STS3032
//     // #define SERVO_SCS0009      <- uncomment for SCS0009 (original AmazingHand)
//     #include "BoardServo.h"
//
// Both servos use the same packet format, 4096 steps per turn (2048 = centre), and the same addresses
// for goal position (42), goal speed (46) and the feedback block (56..70). Differences handled here:
//   - library class: SMS_STS (STS3032) / HLSCL (HLS3606M)
//   - speed unit:    1 step/s (STS) / 50 steps/s = 0.732 rpm (HLS)
//   - HLS position commands also carry a current limit (address 44, 6.5 mA per unit): HLS_CURRENT_LIMIT
// SCS0009 (SCSCL): 1024 steps over 300 deg (511 = centre), speed in steps/s, no acceleration. Positions in
// MoveTo() are the servo's own steps, so use servoPos() / servoDeg() below, which follow the servo type.
//
// The board's servo bus is half duplex: Teensy Serial1 TX (pin 1) drives the bus through a buffer that
// is switched on by pin 2, and Serial1 RX (pin 0) always listens to the bus. So
//   1. call Serial1.transmitterEnable(2) after Serial1.begin(), and
//   2. every byte we send comes back on RX. BoardServo drops that echo after each packet,
//      so the library only sees the servo's reply (needed for FeedBack() and the other reads).
//
// SPDX-License-Identifier: MIT
#pragma once
#include <SCServo.h>   // from the FTServo library

// Drops the bus echo; works with any of the library's servo classes (SMS_STS, HLSCL, SCSCL).
template <class Base>
class BoardBus : public Base {
  int echo = 0;

 public:
  int writeSCS(unsigned char *d, int n) override { echo += n; return SCSerial::writeSCS(d, n); }
  int writeSCS(unsigned char b) override { echo++; return SCSerial::writeSCS(b); }
  void wFlushSCS() override {          // called by the library after each packet
    this->pSerial->flush();            // wait until the last stop bit is on the bus
    uint32_t t = micros();
    while (echo > 0 && micros() - t < 2000) {
      if (this->pSerial->read() >= 0) echo--;
    }
    echo = 0;
  }
};

// Current limit sent with every HLS position command, in 6.5 mA units. 200 = 1.3 A (HLS3606M stall current).
// Ignored on the STS3032.
#ifndef HLS_CURRENT_LIMIT
#define HLS_CURRENT_LIMIT 200
#endif

#if defined(SERVO_HLS3606M) && defined(SERVO_SCS0009)
#error "define only one of SERVO_HLS3606M and SERVO_SCS0009"
#endif
#if defined(SERVO_HLS3606M)
#define SERVO_NAME "HLS3606M"
static const int SPEED_STEPS_PER_UNIT = 50;
typedef HLSCL ServoBase;
static const float CURRENT_MA_PER_UNIT = 6.5f;   // goal current (address 44) and present current
#elif defined(SERVO_SCS0009)
#define SERVO_NAME "SCS0009"
static const int SPEED_STEPS_PER_UNIT = 1;
typedef SCSCL ServoBase;
#else
#define SERVO_NAME "STS3032"
static const int SPEED_STEPS_PER_UNIT = 1;
typedef SMS_STS ServoBase;
#endif
#if defined(SERVO_SCS0009)
static const int SERVO_CENTRE = 511;
static const float SERVO_STEPS_PER_DEG = 1024.0f / 300.0f;
#else
static const int SERVO_CENTRE = 2048;
static const float SERVO_STEPS_PER_DEG = 4096.0f / 360.0f;
#endif

class BoardServo : public BoardBus<ServoBase> {
  static u16 speedUnits(u16 stepsPerSec) {      // 0 stays 0 (= servo's maximum speed)
    if (stepsPerSec == 0) return 0;
    u16 u = (stepsPerSec + SPEED_STEPS_PER_UNIT / 2) / SPEED_STEPS_PER_UNIT;
    return u ? u : 1;
  }

 public:
  // Move one servo. pos in the servo's steps (servoPos()), speed in steps/s (0 = maximum).
  // HLS3606M: currentLimit (6.5 mA units) caps the motor current on the way; ignored on the others.
#if defined(SERVO_HLS3606M)
  int MoveTo(u8 id, s16 pos, u16 stepsPerSec, u8 acc = 0, u16 currentLimit = HLS_CURRENT_LIMIT) {
    return WritePosEx(id, pos, speedUnits(stepsPerSec), acc, currentLimit);
  }
#elif defined(SERVO_SCS0009)
  int MoveTo(u8 id, s16 pos, u16 stepsPerSec, u8 acc = 0, u16 currentLimit = 0) {
    (void)acc; (void)currentLimit;
    return WritePos(id, (u16)pos, 0, speedUnits(stepsPerSec));   // time 0 = use the speed
  }
#else
  int MoveTo(u8 id, s16 pos, u16 stepsPerSec, u8 acc = 0, u16 currentLimit = 0) {
    (void)currentLimit;
    return WritePosEx(id, pos, speedUnits(stepsPerSec), acc);
  }
#endif

  // Move up to 8 servos with one packet.
  void SyncMoveTo(u8 ids[], u8 n, s16 pos[], u16 stepsPerSec[], u8 acc[]) {
    u16 spd[8];
    if (n > 8) n = 8;
    for (u8 i = 0; i < n; i++) spd[i] = speedUnits(stepsPerSec[i]);
#if defined(SERVO_HLS3606M)
    u16 cur[8];
    for (u8 i = 0; i < n; i++) cur[i] = HLS_CURRENT_LIMIT;
    SyncWritePosEx(ids, n, pos, spd, acc, cur);
#elif defined(SERVO_SCS0009)
    (void)acc;
    u16 p[8], tim[8];
    for (u8 i = 0; i < n; i++) { p[i] = (u16)pos[i]; tim[i] = 0; }
    SyncWritePos(ids, n, p, tim, spd);
#else
    SyncWritePosEx(ids, n, pos, spd, acc);
#endif
  }

  // Read the feedback block of one servo. Returns false if it did not answer; then the Read*(-1) values
  // below are stale. (FTServo's ReadPos(id) does not report a missing reply, so use this instead.)
  bool Update(u8 id) { return FeedBack(id) > 0; }
  // After Update(): present speed in steps/s for both servo types.
  int SpeedSteps() { return ReadSpeed(-1) * SPEED_STEPS_PER_UNIT; }

#if defined(SERVO_HLS3606M)
  // HLS3606M current (constant-current) mode. The mode register is in the EPROM area; FTServo writes it
  // without unlocking, as in Feetech's examples. Switch back with PositionMode() before MoveTo().
  int CurrentMode(u8 id) { return EleMode(id); }
  int PositionMode(u8 id) { return ServoMode(id); }
  // Current command in mA (sign = direction, positive = towards increasing position), in current mode only.
  int SetCurrent(u8 id, float mA) {
    long u = lroundf(mA / CURRENT_MA_PER_UNIT);
    if (u > 2047) u = 2047;
    if (u < -2047) u = -2047;
    return WriteEle(id, (s16)u);
  }
#endif
};

// Angles in degrees from the centre -> steps (4096 steps per turn, centre 2048; SCS0009: 1024 per 300 deg, centre 511).
static inline int servoPos(float deg) { return SERVO_CENTRE + (int)lroundf(deg * SERVO_STEPS_PER_DEG); }
// Steps -> degrees from the centre.
static inline float servoDeg(int steps) { return (steps - SERVO_CENTRE) / SERVO_STEPS_PER_DEG; }
// Position / speed in the units of the PC viewer's servo frame (4096 steps per turn, centre 2048) for every servo type.
static inline int viewerPos(int steps) { return 2048 + (int)lroundf(servoDeg(steps) * 4096.0f / 360.0f); }
static inline int viewerSpeed(int stepsPerSec) { return (int)lroundf(stepsPerSec / SERVO_STEPS_PER_DEG * 4096.0f / 360.0f); }
// Speed in rad/s (same unit as rustypot's write_goal_speed) -> steps/s
static inline int servoSpeed(float radPerSec) { return (int)lroundf(radPerSec * SERVO_STEPS_PER_DEG * 180.0f / PI); }
