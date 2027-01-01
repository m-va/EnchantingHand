"""Whole-hand geometry of the AmazingHand (Enhanced or original, right hand): the wrist frame, where the four
fingers sit in it, and the pose (position and direction) of each fingertip from the 8 servo angles.

    from hand_model import HandModel
    hand = HandModel()                       # AmazingHand Enhanced; HandModel(original=True) for the original hand
                                             # HandModel(rotating_thumb=True): Enhanced with the rotating thumb
    poses = hand.forward([30, -30, 0, 0, 0, 0, 10, -40])   # servo angles 1-8 in degrees from MiddlePos
    poses["index"]["tip"], poses["index"]["R"]              # fingertip position [mm] and orientation (3 x 3)

    python hand_model.py 30 -30 0 0 0 0 10 -40             # print the four fingertips

Wrist frame (mm), right hand:
  origin  centre of the wrist flange: the face of Wrist_Interface that mounts on the arm (6 screw holes on a
          21 mm radius around it)
  x       across the palm, from the index towards the ring finger (away from the thumb)
  y       from the wrist towards the fingertips
  z       out of the back of the hand; the palm faces -z
The axes are parallel to the hand CAD (the R- parts of AmazingHand); the CAD origin is the index MCP.

Fingertip frame (one per finger, the distal segment): origin = fingertip point (centre of the Paxini GEN4 pad),
  y = pointing direction of the distal segment (towards its end), z = nail side (the pad faces -z),
  x = y x z (towards the finger's first servo, as in finger_kinematics). R holds these three axes as columns,
  expressed in the wrist frame.

Finger bases (the finger frame of finger_kinematics, origin = MCP / gimbal centre), from the CAD screw holes:
  index, middle, ring  Finger_Frame screwed under Hand_Plate (holes F1, F2, F3)
  thumb                Finger_Frame screwed to the palm side of the Wrist_Interface front wall (3 holes in the
                       wall at y = -85 mm in CAD); it points to the palm side and slightly away from the hand.
  rotating thumb       turns about its own axis (rotating_thumb.py): servo 7 bends it, servo 8 turns it, and its base
                       moves with the rotation. "bases" holds the base at rotation 0 (open).
Checked: the placed frames do not intersect Hand_Plate / Wrist_Interface. Not checked on a real hand: which servo
of each finger is the "first" one (assumed: IDs 1, 3, 5, 7 on +x of the finger frame, as for the index).

SPDX-License-Identifier: MIT
"""
import math
import sys

import numpy as np

from finger_kinematics import Finger
from rotating_thumb import RotatingThumb

FINGERS = ("index", "middle", "ring", "thumb")
SERVOS = {"index": (0, 1), "middle": (2, 3), "ring": (4, 5), "thumb": (6, 7)}   # servo indices (IDs 1-8)

# finger frame screw holes in the frame's own coordinates: (-6, -7), (6, -7), (0, -44.5) on its top face (z = 12.5)
FRAME_HOLES = np.array([[-6.0, -7.0], [6.0, -7.0], [0.0, -44.5]])
FRAME_TOP = 12.5
# Hand_Plate holes (x, y) of F1-F3 in CAD; the frames hang under the plate (frame top = plate underside, z = 12.5)
PLATE_HOLES = {
    False: {"index": [(-6, -7), (6, -7), (0, -44.5)], "middle": [(26.44, -12.72), (38.43, -13.35), (30.47, -50.48)],
            "ring": [(58.19, -23.27), (70.1, -24.74), (59.58, -61.23)]},
    True: {"index": [(-6, -7), (6, -7), (0, -44.5)], "middle": [(26.1, -12.38), (38.04, -13.63), (28.15, -50.3)],
           "ring": [(57.53, -22.46), (69.2, -25.27), (54.61, -60.33)]},
}
# thumb: holes (x, z) in the Wrist_Interface front wall (same in both hands), wall face towards the palm at y = -85
THUMB_HOLES = [(-3.24, -30.95), (8.03, -35.05), (15.22, 2.23)]
THUMB_WALL_Y = -85.0
# wrist flange centre in CAD (x, y, z): Enhanced Wrist_Interface ends at y = -107.2, the original at y = -102.2
WRIST_CAD = {False: (24.5, -107.2, -11.5), True: (24.5, -102.2, -11.5)}


def rot_x(a):
    c, s = math.cos(a), math.sin(a)
    return np.array([[1, 0, 0], [0, c, -s], [0, s, c]])


def rot_z(a):
    c, s = math.cos(a), math.sin(a)
    return np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])


def _plate_base(holes):
    """Finger frame under Hand_Plate: rotation about z and origin (CAD) from its three holes."""
    a, b, c = (np.array(h, float) for h in holes)
    ang = math.atan2(b[1] - a[1], b[0] - a[0])
    R = rot_z(ang)
    o = (a + b) / 2 - R[:2, :2] @ FRAME_HOLES[:2].mean(0)
    return R, np.array([o[0], o[1], 0.0])


def _thumb_base():
    """Thumb frame on the Wrist_Interface wall: its top face (screw holes) against the wall, body towards +y."""
    a, b, c = (np.array([h[0], THUMB_WALL_Y, h[1]]) for h in THUMB_HOLES)
    m = (a + b) / 2
    y = m - c                                    # third hole lies at -y of the frame
    y /= np.linalg.norm(y)
    z = np.array([0.0, -1.0, 0.0])               # frame top faces the wall (-y in CAD)
    x = np.cross(y, z)
    R = np.column_stack([x, y, z])
    o = m - R @ np.array([0.0, FRAME_HOLES[0, 1], 0.0])     # holes at frame y = -7
    o[1] = THUMB_WALL_Y - FRAME_TOP * z[1]                   # frame top (z = 12.5) on the wall face
    return R, o


class HandModel:
    def __init__(self, original=False, rotating_thumb=False):
        if original and rotating_thumb:
            raise ValueError("the rotating thumb is for the AmazingHand Enhanced, not for the original hand")
        self.original = original
        self.wrist = np.array(WRIST_CAD[original])
        self.rotating_thumb = RotatingThumb() if rotating_thumb else None
        self.bases = {}                          # finger -> (R, p): finger frame in the wrist frame
        for f in FINGERS:
            R, p = _thumb_base() if f == "thumb" else _plate_base(PLATE_HOLES[original][f])
            self.bases[f] = (R, p - self.wrist)
        self.fingers = {f: (Finger.original() if original else Finger()) for f in FINGERS}
        if rotating_thumb:
            self.fingers["thumb"] = self.rotating_thumb
            self.bases["thumb"] = self.thumb_base(0.0)

    def thumb_base(self, rotation):
        """(R, p) of the rotating thumb's finger frame in the wrist frame at this rotation [deg]."""
        R, p = self.rotating_thumb.base(rotation)
        return R, p - self.wrist

    def forward(self, angles, fingers=FINGERS):
        """angles: 8 servo angles in degrees from MiddlePos (None / nan for a servo without data).
        Returns {finger: dict(tip, R, mcp_point, pip_point (wrist frame, mm), base_R, mcp, pip, abd (deg), at_stop)};
        the rotating thumb also has "rotation" (deg).
        for the fingers whose two servos have angles."""
        out = {}
        for f in fingers:
            i, j = SERVOS[f]
            a1, a2 = angles[i], angles[j]
            if a1 is None or a2 is None or math.isnan(a1) or math.isnan(a2):
                continue
            r = self.fingers[f].forward(a1, a2)
            if not r.get("ok"):
                continue
            Rb, pb = self.thumb_base(r["rotation"]) if "rotation" in r else self.bases[f]
            Rd = rot_z(math.radians(r["abd"])) @ rot_x(-math.radians(r["mcp"] + r["pip"]))   # distal segment
            out[f] = dict(tip=Rb @ r["tip"] + pb, R=Rb @ Rd, mcp_point=pb.copy(), pip_point=Rb @ r["pip_point"] + pb,
                          base_R=Rb, mcp=r["mcp"], pip=r["pip"], abd=r["abd"], at_stop=r["at_stop"])
            if "rotation" in r:
                out[f]["rotation"] = r["rotation"]
        return out


if __name__ == "__main__":
    rotating = "--rotating-thumb" in sys.argv
    argv = [x for x in sys.argv[1:] if x != "--rotating-thumb"]
    a = [float(x) for x in argv[:8]] if len(argv) >= 8 else [0.0] * 8
    hand = HandModel(rotating_thumb=rotating)
    print("wrist frame [mm]: x across the palm (index -> ring), y towards the fingertips, z back of the hand")
    for f, (R, p) in hand.bases.items():
        print(f"{f:6s} MCP at {p.round(1)}  finger points along {R[:, 1].round(3)}")
    for f, r in hand.forward(a).items():
        print(f"{f:6s} tip {r['tip'].round(1)}  direction {r['R'][:, 1].round(3)}  pad normal {(-r['R'][:, 2]).round(3)}"
              f"  (MCP {r['mcp']:.0f}, PIP {r['pip']:.0f}, abd {r['abd']:.0f} deg)")
