"""Rotating thumb of the EnchantingHand (AmazingHand Enhanced, right hand, STS3032 or HLS3606M servos).

One servo bends the thumb and the other one turns the whole thumb about its base, so the two servo angles do not
mean the same as on the other fingers (and on the fixed thumb), where both servos bend the finger together.

    from rotating_thumb import RotatingThumb
    t = RotatingThumb()
    a7, a8 = t.servo_angles(rotation=62, bend=38)   # degrees -> servo angles from MiddlePos (ID 7, ID 8)
    rotation, bend = t.joint_angles(a7, a8)         # and back
    python rotating_thumb.py 62 38                  # print the servo angles and the fingertip

ID 7  bend       the servo with the rod (+x side of the thumb's servo frame)
ID 8  rotation   the servo whose shaft is fixed to the wrist part
rotation 0 deg = thumb open (flat with the palm), up to 150 deg; bend 0 deg = straight.
MiddlePos of both servos = the thumb at rotation 0, bend 0. Both angles are negative from there.

Dimensions from the CAD (the same numbers as the 3D page docs/index.html): 27.0 mm rod, 32 mm proximal segment.
Calculated only: the turning directions have not been checked on a real hand. If one servo turns the wrong way,
change BEND_SIGN / ROTATION_SIGN here and THUMB_BEND_SIGN / THUMB_ROTATION_SIGN in RotatingThumb.h (Teensy).

SPDX-License-Identifier: MIT
"""
import math
import sys

import numpy as np

BEND_SIGN, ROTATION_SIGN = -1, -1
ROTATION_MAX = 150.0
BEND_MAX = 50.0               # 60 deg is free up to a rotation of about 100 deg; 50 deg is free everywhere

# bend 0, 2.5, 5 ... 60 deg -> angle of the bend servo [deg] (27.0 mm rod)
BEND_STEP = 2.5
BEND_SERVO = np.array([0.00, 2.33, 4.72, 7.15, 9.63, 12.16, 14.74, 17.38, 20.07, 22.82, 25.63, 28.49, 31.41, 34.39,
                       37.44, 40.54, 43.71, 46.94, 50.23, 53.58, 57.00, 60.48, 64.02, 67.62, 71.29])
BENDS = np.arange(len(BEND_SERVO)) * BEND_STEP

# hand CAD frame (origin = index MCP), mm: a point on the rotation axis and the axis direction
AXIS_POINT = np.array([11.66, -54.12, -26.2])
AXIS = np.array([-0.34202, 0.939693, 0.0])
# thumb finger frame (as in finger_kinematics: origin MCP, y along the thumb, palm side -z) at rotation 0, in CAD
_BLOCK_R = np.array([[0.0, -0.939693, 0.34202], [0.0, -0.34202, -0.939693], [1.0, 0.0, 0.0]])
_BLOCK_P = np.array([-18.410164, -65.064645, -20.15])
_FINGER_R = np.array([[0.707107, 0.0, 0.707107], [-0.241845, 0.939693, 0.241845], [-0.664463, -0.34202, 0.664463]])
_FINGER_P = np.array([7.95, -1.929836, 1.055355])
BASE_R = _BLOCK_R @ _FINGER_R
BASE_P = _BLOCK_R @ _FINGER_P + _BLOCK_P

# side plane (y, z): MCP O, Link pivot O2, PIP C0, Link-distal pin D0, fingertip (GEN4 pad centre), straight thumb
O2, C0, D0 = np.array([0.0, -6.0]), np.array([32.0, 0.0]), np.array([29.21, 5.32])
TIP0 = np.array([65.0, -7.0])


def _rot2(a):
    c, s = math.cos(a), math.sin(a)
    return np.array([[c, -s], [s, c]])


def _distal(bend):
    """Bend [deg] -> (PIP axis (y, z), rotation of the distal segment [rad]): four-bar O-O2-D-C."""
    C = _rot2(-math.radians(bend)) @ C0
    ll, lc = np.linalg.norm(D0 - O2), np.linalg.norm(D0 - C0)
    e = C - O2
    d = np.linalg.norm(e)
    a = (ll ** 2 - lc ** 2 + d ** 2) / (2 * d)
    h = math.sqrt(max(ll ** 2 - a ** 2, 0.0))
    e = e / d
    D = O2 + a * e + h * np.array([-e[1], e[0]])
    return C, math.atan2(D[1] - C[1], D[0] - C[0]) - math.atan2(D0[1] - C0[1], D0[0] - C0[0])


class RotatingThumb:
    def servo_angles(self, rotation, bend):
        """Rotation 0-150 and bend 0-50 [deg] (limited to that) -> angles of servos 7 and 8 from MiddlePos [deg]."""
        rotation = min(max(rotation, 0.0), ROTATION_MAX)
        bend = min(max(bend, 0.0), BEND_MAX)
        return BEND_SIGN * float(np.interp(bend, BENDS, BEND_SERVO)), ROTATION_SIGN * rotation

    def joint_angles(self, a7, a8):
        """Angles of servos 7 and 8 from MiddlePos [deg] -> (rotation, bend) [deg]."""
        b = BEND_SIGN * a7                        # past the ends of the table: same slope as at the end
        if b < 0:
            bend = b * BEND_STEP / BEND_SERVO[1]
        elif b > BEND_SERVO[-1]:
            bend = BENDS[-1] + (b - BEND_SERVO[-1]) * BEND_STEP / (BEND_SERVO[-1] - BEND_SERVO[-2])
        else:
            bend = np.interp(b, BEND_SERVO, BENDS)
        return ROTATION_SIGN * a8, float(bend)

    def base(self, rotation):
        """(R, p): the thumb's finger frame at this rotation, in the hand CAD frame [mm]."""
        a = -math.radians(rotation)
        u = AXIS / np.linalg.norm(AXIS)
        K = np.array([[0, -u[2], u[1]], [u[2], 0, -u[0]], [-u[1], u[0], 0]])
        Q = np.eye(3) + math.sin(a) * K + (1 - math.cos(a)) * K @ K
        return Q @ BASE_R, Q @ (BASE_P - AXIS_POINT) + AXIS_POINT

    def forward(self, a7, a8):
        """Same result as Finger.forward (tip and pip_point in the thumb's finger frame, which turns with the
        thumb; mcp = bend), plus rotation [deg]."""
        rotation, bend = self.joint_angles(a7, a8)
        C, dist = _distal(bend)
        yz = C + _rot2(dist) @ (TIP0 - C0)
        return dict(ok=True, at_stop=False, tip=np.array([0.0, yz[0], yz[1]]), pip_point=np.array([0.0, C[0], C[1]]),
                    mcp=bend, pip=-math.degrees(dist) - bend, abd=0.0, rotation=rotation)


if __name__ == "__main__":
    thumb = RotatingThumb()
    rot, bnd = (float(sys.argv[1]), float(sys.argv[2])) if len(sys.argv) > 2 else (0.0, 0.0)
    s7, s8 = thumb.servo_angles(rot, bnd)
    r = thumb.forward(s7, s8)
    Rb, pb = thumb.base(r["rotation"])
    print(f"rotation {r['rotation']:.1f}, bend {r['mcp']:.1f} deg -> servo 7: {s7:.1f}, servo 8: {s8:.1f} deg from MiddlePos")
    print(f"fingertip in the wrist frame [mm]: {(Rb @ r['tip'] + pb - [24.5, -107.2, -11.5]).round(1)}")
