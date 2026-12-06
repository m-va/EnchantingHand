// FingerKinematics: forward kinematics of one AmazingHand Enhanced finger (two servos -> fingertip position).
// C++ port of tools/finger_kinematics.py (same model, same results within float precision). No Arduino
// dependency: plain C++ with <math.h>.
//
//   FingerKinematics fk;                     // Enhanced finger with the Paxini GEN4 fingertip
//   FingerPose p;
//   fk.forward(a1, a2, p);                   // servo angles in degrees from the middle position (MiddlePos)
//   p.tip[0..2] (mm), p.mcp, p.pip, p.abd (deg), p.atStop
//
// Finger frame (mm): origin = gimbal centre (MCP), y along the straight finger, z towards the back of the hand
// (palm side negative), x towards the first servo (ID 1, 3, 5, 7). Same frame as the finger CAD parts.
// Mechanism: servo horn ball (r 6 mm) -> 33 mm rod -> ball on the Link (+-8.05, 3.6, -11.05); Link pivot on the
// gimbal at (y 0, z -6); four-bar O-O2-D-C couples MCP and PIP; gimbal turns about the vertical axis (abduction).
// Angles 0 / 0 = straight finger (AmazingHand calibration). Checked against Pollen's MuJoCo model of the
// original hand (fingertip within 1.6 mm). Assumptions for the Enhanced hand (check on the real hand): servo
// shafts at x +-6.05, y -32.0; horn ball centre z -9.9; the first servo (positive angle closes) on the +x side.
//
// SPDX-License-Identifier: MIT
#pragma once
#include <math.h>

static constexpr float FK_PI = 3.14159265358979f;

struct FingerPose {
  float tip[3];   // fingertip point [mm], finger frame
  float pipPt[3]; // centre of the PIP axis [mm]
  float mcp;      // MCP flexion [deg], + = bend
  float pip;      // PIP flexion [deg]
  float abd;      // abduction [deg], + = towards -x
  bool ok;        // solved
  bool atStop;    // the servos ask for more opening than the hyperextension stop allows
};

class FingerKinematics {
 public:
  // dimensions [mm]; change before calling begin() if needed
  float shaftX = 6.05f, shaftY = -32.0f, ballZ = -9.9f, hornR = 6.0f, rod = 33.0f;
  float tip0[3] = {0.0f, 85.0f, -7.0f};   // fingertip of the straight finger (centre of the Paxini GEN4 S2015 pad)
  float mcpMin = -6.0f;                    // hyperextension stop [deg] (slim finger; original shells about -9)

  FingerKinematics() { begin(); }

  // Original AmazingHand (SCS0009 servos): same finger parts, different servo side.
  void useOriginal() {
    shaftX = 6.05f; shaftY = -32.4f; ballZ = -10.85f; hornR = 5.0f; mcpMin = -9.0f;
    begin();
  }

  // Recomputes the horn angles at the middle position (call after changing the dimensions).
  bool begin() {
    float L[3];
    bool ok = true;
    for (int k = 0; k < 2; k++) {
      if (!linkBall(k, 0, 0, L)) return false;
      ok &= hornAngle(k, L, k == 0 ? 0.0f : FK_PI, alpha0[k]);
    }
    lastMcp = 0;
    lastAbd = 0;
    return ok;
  }

  // a1, a2: servo angles [deg] from the middle position (servo 1 + and servo 2 - close the finger).
  bool forward(float a1, float a2, FingerPose &p) {
    float alpha[2] = {alpha0[0] - a1 * DEG, alpha0[1] - a2 * DEG};
    for (int k = 0; k < 2; k++) {
      B[k][0] = (k == 0 ? shaftX : -shaftX) + hornR * cosf(alpha[k]);
      B[k][1] = shaftY + hornR * sinf(alpha[k]);
      B[k][2] = ballZ;
    }
    float q0 = lastMcp, q1 = lastAbd;   // MCP [deg], abduction [rad]
    bool ok = false;
    for (int it = 0; it < 30; it++) {
      float r[2];
      if (!residual(q0, q1, r)) { q0 = 0; q1 = 0; continue; }
      if (fabsf(r[0]) < 1e-4f && fabsf(r[1]) < 1e-4f) { ok = true; break; }
      float r0[2], r1[2];
      const float h0 = 1e-2f, h1 = 1e-4f;
      if (!residual(q0 + h0, q1, r0)) { r0[0] = r[0]; r0[1] = r[1]; }
      if (!residual(q0, q1 + h1, r1)) { r1[0] = r[0]; r1[1] = r[1]; }
      float j00 = (r0[0] - r[0]) / h0, j10 = (r0[1] - r[1]) / h0;
      float j01 = (r1[0] - r[0]) / h1, j11 = (r1[1] - r[1]) / h1;
      float det = j00 * j11 - j01 * j10;
      if (fabsf(det) < 1e-12f) break;
      float s0 = (-r[0] * j11 + r[1] * j01) / det;
      float s1 = (-r[1] * j00 + r[0] * j10) / det;
      q0 += clampf(s0, -20.0f, 20.0f);
      q1 += clampf(s1, -0.3f, 0.3f);
    }
    p.atStop = false;
    if (!ok || q0 < mcpMin) {
      // on the hyperextension stop: MCP fixed, abduction from the best fit of both rods
      p.atStop = true;
      if (!ok) q1 = 0;
      q0 = mcpMin;
      for (int it = 0; it < 30; it++) {
        float r[2], rp[2];
        const float h = 1e-4f;
        if (!residual(q0, q1, r) || !residual(q0, q1 + h, rp)) break;
        float g0 = (rp[0] - r[0]) / h, g1 = (rp[1] - r[1]) / h;
        float gg = g0 * g0 + g1 * g1;
        float step = -(g0 * r[0] + g1 * r[1]) / (gg > 1e-12f ? gg : 1e-12f);
        q1 += clampf(step, -0.3f, 0.3f);
        if (fabsf(step) < 1e-7f) break;
      }
      ok = true;
    }
    float link, distal;
    if (!fourBar(q0, link, distal)) { p.ok = false; return false; }
    lastMcp = q0;
    lastAbd = q1;
    // PIP axis and fingertip in the side plane, then abduction about the vertical axis
    float phi = -q0 * DEG;
    float cy = C0y * cosf(phi) - C0z * sinf(phi), cz = C0y * sinf(phi) + C0z * cosf(phi);
    float ty = tip0[1] - C0y, tz = tip0[2] - C0z;
    float yy = cy + ty * cosf(distal) - tz * sinf(distal);
    float zz = cz + ty * sinf(distal) + tz * cosf(distal);
    float ca = cosf(q1), sa = sinf(q1);
    p.tip[0] = ca * tip0[0] - sa * yy;
    p.tip[1] = sa * tip0[0] + ca * yy;
    p.tip[2] = zz;
    p.pipPt[0] = -sa * cy;
    p.pipPt[1] = ca * cy;
    p.pipPt[2] = cz;
    p.mcp = q0;
    p.abd = q1 / DEG;
    float pip = -distal / DEG - q0;
    p.pip = fmodf(pip + 540.0f, 360.0f) - 180.0f;
    p.ok = ok;
    return true;
  }

 private:
  static constexpr float DEG = FK_PI / 180.0f;
  static constexpr float O2y = 0.0f, O2z = -6.0f, C0y = 52.0f, C0z = 0.0f, D0y = 49.21f, D0z = 5.32f;
  static constexpr float LBX = 8.05f, LBY = 3.6f, LBZ = -11.05f;   // rod ball on the Link (straight finger)
  float alpha0[2] = {0, 0};
  float B[2][3];
  float lastMcp = 0, lastAbd = 0;

  static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

  // MCP [deg] -> Link rotation and distal rotation [rad] in the side plane
  static bool fourBar(float mcpDeg, float &link, float &distal) {
    const float lLink = sqrtf((D0y - O2y) * (D0y - O2y) + (D0z - O2z) * (D0z - O2z));
    const float lCD = sqrtf((D0y - C0y) * (D0y - C0y) + (D0z - C0z) * (D0z - C0z));
    const float a0 = atan2f(D0z - C0z, D0y - C0y), b0 = atan2f(D0z - O2z, D0y - O2y);
    float phi = -mcpDeg * DEG;
    float cy = C0y * cosf(phi) - C0z * sinf(phi), cz = C0y * sinf(phi) + C0z * cosf(phi);
    float ey = cy - O2y, ez = cz - O2z;
    float d = sqrtf(ey * ey + ez * ez);
    if (d > lLink + lCD || d < fabsf(lLink - lCD)) return false;
    float a = (lLink * lLink - lCD * lCD + d * d) / (2 * d);
    float h2 = lLink * lLink - a * a;
    float h = h2 > 0 ? sqrtf(h2) : 0;
    ey /= d;
    ez /= d;
    float dy = O2y + a * ey - h * ez, dz = O2z + a * ez + h * ey;
    link = atan2f(dz - O2z, dy - O2y) - b0;
    distal = atan2f(dz - cz, dy - cy) - a0;
    return true;
  }

  // rod ball on the Link, k = 0 (+x) / 1 (-x), for MCP [deg] and abduction [rad]
  static bool linkBall(int k, float mcpDeg, float abd, float out[3]) {
    float link, distal;
    if (!fourBar(mcpDeg, link, distal)) return false;
    float ry = LBY - O2y, rz = LBZ - O2z;
    float y = O2y + ry * cosf(link) - rz * sinf(link);
    float z = O2z + ry * sinf(link) + rz * cosf(link);
    float x = k == 0 ? LBX : -LBX;
    float c = cosf(abd), s = sinf(abd);
    out[0] = c * x - s * y;
    out[1] = s * x + c * y;
    out[2] = z;
    return true;
  }

  bool residual(float mcpDeg, float abd, float r[2]) {
    for (int k = 0; k < 2; k++) {
      float L[3];
      if (!linkBall(k, mcpDeg, abd, L)) return false;
      float dx = B[k][0] - L[0], dy = B[k][1] - L[1], dz = B[k][2] - L[2];
      r[k] = sqrtf(dx * dx + dy * dy + dz * dz) - rod;
    }
    return true;
  }

  // horn angle that puts the horn ball at rod length from L, nearest to `near`
  bool hornAngle(int k, const float L[3], float nearAngle, float &out) {
    float sx = k == 0 ? shaftX : -shaftX;
    float dx = L[0] - sx, dy = L[1] - shaftY, dz = L[2] - ballZ;
    float rho = sqrtf(dx * dx + dy * dy);
    float c = (rho * rho + hornR * hornR + dz * dz - rod * rod) / (2 * hornR * rho);
    if (fabsf(c) > 1) return false;
    float base = atan2f(dy, dx), off = acosf(c);
    float best = 0, bestErr = 1e9f;
    const float sols[2] = {base + off, base - off};
    for (float a : sols) {
      float w = fmodf(a - nearAngle + 3 * FK_PI, 2 * FK_PI) - FK_PI;
      if (fabsf(w) < bestErr) { bestErr = fabsf(w); best = nearAngle + w; }
    }
    out = best;
    return true;
  }
};
