// RotatingThumb: servo angles of the rotating thumb (EnchantingHand, AmazingHand Enhanced, right hand).
// Same numbers as software/handlib/rotating_thumb.py.
//
// On the rotating thumb one servo bends the thumb and the other one turns the whole thumb about its base:
//   ID 7  bend       the servo with the rod
//   ID 8  rotation   the servo whose shaft is fixed to the wrist part
// rotation 0 deg = thumb open (flat with the palm), up to 150 deg; bend 0 deg = straight.
// MiddlePos of both servos = the thumb at rotation 0, bend 0.
//
//   thumbBendServo(bend), thumbRotationServo(rotation)   degrees -> servo angle from MiddlePos
//   thumbBend(a7), thumbRotation(a8)                     and back
//   thumbLimit(k, deg)     keeps a servo command (k = 0: ID 7, 1: ID 8) inside the thumb's range
//   thumbForward(a7, ...)  fingertip and PIP axis in the thumb's own frame (it turns with the thumb)
//
// Calculated only, not tested on a real hand. If a servo turns the wrong way, change its sign here.
//
// SPDX-License-Identifier: MIT
#pragma once
#include <math.h>

#if defined(SERVO_SCS0009)
#error "the rotating thumb is for the AmazingHand Enhanced (STS3032 or HLS3606M), not for SCS0009"
#endif

static const float THUMB_BEND_SIGN = -1, THUMB_ROTATION_SIGN = -1;
static const float THUMB_ROTATION_MAX = 150;
static const float THUMB_BEND_MAX = 50;   // 60 deg is free up to a rotation of about 100 deg; 50 deg everywhere

// bend 0, 2.5, 5 ... 60 deg -> angle of the bend servo [deg] (27.0 mm rod)
static const int THUMB_TABLE_N = 25;
static const float THUMB_TABLE_STEP = 2.5f;
static const float THUMB_TABLE[THUMB_TABLE_N] = {
  0.00f, 2.33f, 4.72f, 7.15f, 9.63f, 12.16f, 14.74f, 17.38f, 20.07f, 22.82f, 25.63f, 28.49f, 31.41f,
  34.39f, 37.44f, 40.54f, 43.71f, 46.94f, 50.23f, 53.58f, 57.00f, 60.48f, 64.02f, 67.62f, 71.29f};

static inline float thumbClamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

static inline float thumbBendServo(float bend) {
  float x = thumbClamp(bend, 0, THUMB_BEND_MAX) / THUMB_TABLE_STEP;
  int i = (int)x;
  if (i > THUMB_TABLE_N - 2) i = THUMB_TABLE_N - 2;
  return THUMB_BEND_SIGN * (THUMB_TABLE[i] + (x - i) * (THUMB_TABLE[i + 1] - THUMB_TABLE[i]));
}

static inline float thumbRotationServo(float rotation) {
  return THUMB_ROTATION_SIGN * thumbClamp(rotation, 0, THUMB_ROTATION_MAX);
}

static inline float thumbBend(float a7) {      // past the ends of the table: same slope as at the end
  float a = THUMB_BEND_SIGN * a7;
  int i = 0;
  while (i < THUMB_TABLE_N - 2 && a > THUMB_TABLE[i + 1]) i++;
  return (i + (a - THUMB_TABLE[i]) / (THUMB_TABLE[i + 1] - THUMB_TABLE[i])) * THUMB_TABLE_STEP;
}

static inline float thumbRotation(float a8) { return THUMB_ROTATION_SIGN * a8; }

static inline float thumbLimit(int k, float deg) {
  return k == 0 ? thumbBendServo(thumbBend(deg)) : thumbRotationServo(thumbRotation(deg));
}

// a7: bend servo [deg from MiddlePos] -> fingertip (GEN4 pad centre) and PIP axis [mm], PIP flexion [deg].
// Frame: origin = MCP, y along the straight thumb, z = nail side.
static inline void thumbForward(float a7, float tip[3], float pipPt[3], float &pipDeg) {
  const float D2R = 3.14159265f / 180;
  const float L = 32, dy0 = -2.79f, dz0 = 5.32f;               // PIP axis, Link-distal pin from the PIP axis
  const float ll2 = (L + dy0) * (L + dy0) + (dz0 + 6) * (dz0 + 6), lc2 = dy0 * dy0 + dz0 * dz0;
  float bend = thumbBend(a7), p = -bend * D2R;
  float cy = L * cosf(p), cz = L * sinf(p);
  float ey = cy, ez = cz + 6, d = sqrtf(ey * ey + ez * ez);    // from the Link pivot (0, -6) to the PIP axis
  float a = (ll2 - lc2 + d * d) / (2 * d), h2 = ll2 - a * a, h = h2 > 0 ? sqrtf(h2) : 0;
  ey /= d;
  ez /= d;
  float py = a * ey - h * ez, pz = -6 + a * ez + h * ey;
  float dist = atan2f(pz - cz, py - cy) - atan2f(dz0, dy0);    // rotation of the distal segment
  float ty = 65 - L, tz = -7;
  pipPt[0] = 0; pipPt[1] = cy; pipPt[2] = cz;
  tip[0] = 0;
  tip[1] = cy + ty * cosf(dist) - tz * sinf(dist);
  tip[2] = cz + ty * sinf(dist) + tz * cosf(dist);
  pipDeg = -dist / D2R - bend;
}
