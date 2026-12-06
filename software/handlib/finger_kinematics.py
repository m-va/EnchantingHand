"""Forward kinematics of one AmazingHand Enhanced finger: two servo angles -> fingertip position.

    from finger_kinematics import Finger
    f = Finger()                         # Enhanced finger (STS3032 / HLS3606M) with the Paxini GEN4 fingertip
    f = Finger.original()                # original AmazingHand (SCS0009): same finger, different servo side
    r = f.forward(80, -80)               # servo angles in degrees from the middle position (as in the sketches)
    r["tip"], r["mcp"], r["pip"], r["abd"]

    python finger_kinematics.py 80 -80   # print one pose
    python finger_kinematics.py --table  # a few poses

Finger frame (mm): origin = gimbal centre (MCP), y along the straight finger, z towards the back of the hand
(palm side negative), x towards the first servo (ID 1, 3, 5, 7). Same frame as the finger CAD parts.

Mechanism (dimensions from the AmazingHand CAD; the finger parts are the same in the original and the Enhanced hand):
  servo i turns its horn about a vertical axis -> horn ball (radius 6 mm) -> 33 mm rod -> ball on the Link
  (+-8.05, 3.6, -11.05). The Link pivots on the gimbal at O2 = (y 0, z -6); the four-bar O-O2-D-C sets the
  MCP angle and the PIP angle together. The gimbal turns about the vertical axis through the origin (abduction).
  Both rods pulled: the finger bends; one pulled and one pushed: it turns sideways.
Calibration: angles 0 / 0 (servo at its MiddlePos) = straight finger, no abduction, as in the AmazingHand
calibration (FingerMiddlePos). The horn orientation at 0 is solved from that.

Assumptions (check on the real hand): servo shafts at x +-6.05, y -32.0 (STS3032 drawing: shaft 8.21 mm from the
rear mounting hole); horn ball centre 9.9 mm below the gimbal plane; the first servo (positive angle closes) is on
the +x side, i.e. a positive servo angle turns the horn clockwise seen from the back of the hand.

SPDX-License-Identifier: MIT
"""
import math
import sys

import numpy as np

# ---------------------------------------------------------------- side plane of the finger (y, z), mm
O = np.array([0.0, 0.0])          # MCP axis (proximal on the gimbal)
O2 = np.array([0.0, -6.0])        # Link pivot on the gimbal
C0 = np.array([52.0, 0.0])        # PIP axis (straight finger)
D0 = np.array([49.21, 5.32])      # Link <-> distal pin (straight finger)
L_LINK = float(np.linalg.norm(D0 - O2))
L_CD = float(np.linalg.norm(D0 - C0))
A0 = math.atan2(D0[1] - C0[1], D0[0] - C0[0])
B0 = math.atan2(D0[1] - O2[1], D0[0] - O2[0])

LINK_BALL = np.array([8.05, 3.6, -11.05])   # rod ball on the Link (x = +-8.05), straight finger
ROD = 33.0                                   # ball centre to ball centre


def rot2(a):
    c, s = math.cos(a), math.sin(a)
    return np.array([[c, -s], [s, c]])


def four_bar(mcp_deg):
    """MCP flexion (deg, + = bend) -> (link rotation [rad], distal rotation [rad]) in the side plane, or None."""
    phi = -math.radians(mcp_deg)                  # bending is a negative rotation in the (y, z) plane
    C = rot2(phi) @ C0
    d = float(np.linalg.norm(C - O2))
    if d > L_LINK + L_CD or d < abs(L_LINK - L_CD):
        return None
    a = (L_LINK ** 2 - L_CD ** 2 + d ** 2) / (2 * d)
    h = math.sqrt(max(L_LINK ** 2 - a ** 2, 0.0))
    e = (C - O2) / d
    n = np.array([-e[1], e[0]])
    D = O2 + a * e + h * n
    link = math.atan2(D[1] - O2[1], D[0] - O2[0]) - B0
    distal = math.atan2(D[1] - C[1], D[0] - C[0]) - A0      # absolute rotation of the distal segment
    return link, distal


def rot_z(a):
    c, s = math.cos(a), math.sin(a)
    return np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])


class Finger:
    def __init__(self, shaft_x=6.05, shaft_y=-32.0, ball_z=-9.9, horn_r=6.0, rod=ROD,
                 tip=(0.0, 85.0, -7.0), mcp_min=-6.0):
        """tip: fingertip point of the straight finger (default: centre of the Paxini GEN4 S2015 pad).
        mcp_min: hyperextension stop of the MCP joint [deg] (EnchantingHand slim finger: about -6;
        original AmazingHand shells: about -9). Opening further only presses the finger against the stop."""
        self.mcp_min = mcp_min
        self.shaft = [np.array([shaft_x, shaft_y]), np.array([-shaft_x, shaft_y])]
        self.ball_z, self.horn_r, self.rod = ball_z, horn_r, rod
        self.tip0 = np.array(tip, float)
        # horn angle at the middle position: the straight finger must have both rods at their length.
        # Of the two solutions take the one closest to pointing outwards (as in the AmazingHand CAD).
        self.alpha0 = []
        for k, out in ((0, 0.0), (1, math.pi)):
            L = self.link_ball(k, 0.0, 0.0)
            self.alpha0.append(self._horn_angle(k, L, out))
        self.last = (0.0, 0.0)

    @classmethod
    def original(cls, **kw):
        """Original AmazingHand (SCS0009 servos): the finger parts are the same, the servo side differs
        (smaller horn, shafts and horn balls placed as in Pollen's MuJoCo model of the original hand)."""
        return cls(shaft_x=6.05, shaft_y=-32.4, ball_z=-10.85, horn_r=5.0, mcp_min=-9.0, **kw)

    # ---- geometry
    def link_ball(self, k, mcp_deg, abd_rad):
        """Rod ball on the Link (k = 0: +x side, 1: -x side) for an MCP angle and abduction."""
        fb = four_bar(mcp_deg)
        if fb is None:
            return None
        R0 = LINK_BALL[1:]
        yz = O2 + rot2(fb[0]) @ (R0 - O2)
        p = np.array([LINK_BALL[0] * (1 if k == 0 else -1), yz[0], yz[1]])
        return rot_z(abd_rad) @ p

    def horn_ball(self, k, alpha):
        s = self.shaft[k]
        return np.array([s[0] + self.horn_r * math.cos(alpha), s[1] + self.horn_r * math.sin(alpha), self.ball_z])

    def _horn_angle(self, k, L, near):
        """Horn angle that puts the horn ball at rod length from L, nearest to `near`."""
        s = self.shaft[k]
        dx, dy, dz = L[0] - s[0], L[1] - s[1], L[2] - self.ball_z
        rho = math.hypot(dx, dy)
        c = (rho ** 2 + self.horn_r ** 2 + dz ** 2 - self.rod ** 2) / (2 * self.horn_r * rho)
        if abs(c) > 1:
            raise ValueError("rod cannot reach: check the dimensions")
        base, off = math.atan2(dy, dx), math.acos(c)
        sols = [base + off, base - off]
        wrap = lambda a: (a - near + math.pi) % (2 * math.pi) - math.pi
        return near + min((wrap(a) for a in sols), key=abs)

    # ---- forward kinematics
    def forward(self, a1_deg, a2_deg, iters=30):
        """Servo angles (deg from the middle position; servo 1 + and servo 2 - close the finger) ->
        dict(tip=[x, y, z] mm, pip_point=[x, y, z] mm (PIP axis centre), mcp, pip, abd deg, ok, at_stop). abd > 0 turns the finger towards -x.
        at_stop: the servos ask for more opening than the hyperextension stop allows (finger on the stop)."""
        alpha = [self.alpha0[0] - math.radians(a1_deg), self.alpha0[1] - math.radians(a2_deg)]
        B = [self.horn_ball(k, alpha[k]) for k in range(2)]

        def residual(q):
            r = []
            for k in range(2):
                L = self.link_ball(k, q[0], q[1])
                if L is None:
                    return None
                r.append(float(np.linalg.norm(B[k] - L)) - self.rod)
            return np.array(r)

        q = np.array(self.last, float)           # start from the previous solution (MCP deg, abd rad)
        ok = False
        for _ in range(iters):
            r = residual(q)
            if r is None:
                q = np.array([0.0, 0.0]); continue
            if np.max(np.abs(r)) < 1e-6:
                ok = True
                break
            J = np.zeros((2, 2))
            for j, h in ((0, 1e-3), (1, 1e-5)):
                dq = np.zeros(2); dq[j] = h
                rp = residual(q + dq)
                if rp is None:
                    rp = r
                J[:, j] = (rp - r) / h
            try:
                step = np.linalg.solve(J, -r)
            except np.linalg.LinAlgError:
                break
            step[0] = max(-20.0, min(20.0, step[0]))
            step[1] = max(-0.3, min(0.3, step[1]))
            q = q + step
        at_stop = False
        if not ok or q[0] < self.mcp_min:
            # the finger rests on its hyperextension stop: MCP fixed, abduction from the best fit of both rods
            at_stop = True
            q = np.array([self.mcp_min, q[1] if ok else 0.0])
            for _ in range(iters):
                r = residual(q)
                h = 1e-5
                rp = residual(q + [0, h])
                g = (rp - r) / h
                step = -float(g @ r) / max(float(g @ g), 1e-12)
                q[1] += max(-0.3, min(0.3, step))
                if abs(step) < 1e-9:
                    break
            ok = True
        if ok:
            self.last = (float(q[0]), float(q[1]))
        mcp, abd = float(q[0]), float(q[1])
        fb = four_bar(mcp)
        if fb is None:
            return dict(ok=False)
        Cr = rot2(-math.radians(mcp)) @ C0
        yz = Cr + rot2(fb[1]) @ (self.tip0[1:] - C0)
        tip = rot_z(abd) @ np.array([self.tip0[0], yz[0], yz[1]])
        pip_point = rot_z(abd) @ np.array([0.0, Cr[0], Cr[1]])
        pip = (-math.degrees(fb[1]) - mcp + 180.0) % 360.0 - 180.0
        return dict(ok=ok, at_stop=at_stop, tip=tip, pip_point=pip_point, mcp=mcp, pip=pip, abd=math.degrees(abd))


if __name__ == "__main__":
    f = Finger()
    if len(sys.argv) == 3:
        r = f.forward(float(sys.argv[1]), float(sys.argv[2]))
        print({k: (np.round(v, 2).tolist() if isinstance(v, np.ndarray) else (round(v, 2) if isinstance(v, float) else v))
               for k, v in r.items()})
    else:
        print("horn angle at middle position [deg]:", [round(math.degrees(a), 1) for a in f.alpha0])
        print(" servo1 servo2 |   MCP    PIP    abd |  tip x   tip y   tip z")
        for a1, a2 in ((0, 0), (30, -30), (60, -60), (80, -80), (-30, 30), (20, 20), (-20, -20), (80, -40), (40, -80)):
            r = f.forward(a1, a2)
            t = r["tip"]
            print(f"{a1:6.0f} {a2:6.0f} | {r['mcp']:6.1f} {r['pip']:6.1f} {r['abd']:6.1f} | {t[0]:6.1f} {t[1]:7.1f} {t[2]:7.1f}"
                  + ("  (on the hyperextension stop)" if r["at_stop"] else ""))
