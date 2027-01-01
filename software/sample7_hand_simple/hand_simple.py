"""Smallest PC program for the EnchantingHand without ROS: read the hand and move it.

Needs software/sample7_hand_firmware on the Teensy, and pyserial + numpy on the PC (no ROS, no Qt).

    python hand_simple.py              # find the Teensy by its USB ID
    python hand_simple.py --port COM5
    python hand_simple.py --fake       # simulated hand, no hardware
    python hand_simple.py --rotating-thumb    # hand with the rotating thumb (ROTATING_THUMB in hand_firmware)

What it does: torque on -> index and middle finger to 30 deg -> open -> pinch an object with the index and the
thumb at 1 N, then 2 N -> release -> torque off. With --rotating-thumb it also turns and bends the thumb before the
pinch. It prints the state twice a second.
Use HandClient (software/handlib/hand_protocol.py) the same way in your own program.

SPDX-License-Identifier: MIT
"""
import argparse
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "handlib"))
from hand_protocol import HandClient, GRIP_PINCH, GRIP_STATES  # noqa: E402

OPEN = [-30, 30, -30, 30, -30, 30, -30, 30]       # AmazingHand "OpenHand" pose (deg from MiddlePos)
OPEN_ROTATING_THUMB = OPEN[:6] + [0, 0]           # rotating thumb: open and straight


def show(hand):
    """One line: servo angles, fingertip forces, grip state."""
    if hand.servos is None or hand.sensors is None:
        print("waiting for data ...")
        return
    angles = " ".join(f"{s['pos']:6.1f}" if s["ok"] else "    --" for s in hand.servos[3])
    forces = []
    for name, s in zip(("index", "thumb"), hand.sensors[2]):
        fx, fy, fz = s["res"]
        forces.append(f"{name} {(fx * fx + fy * fy + fz * fz) ** 0.5:5.2f} N" if s["res_ok"] else f"{name}  --")
    g = hand.grip
    grip = f"{GRIP_STATES[g['state']]} {g['force']:.2f}/{g['target']:.2f} N" if g else ""
    print(f"servos [deg] {angles} | {'  '.join(forces)} | {grip}")


def wait(hand, seconds):
    end = time.time() + seconds
    while time.time() < end:
        show(hand)
        time.sleep(0.5)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", help="serial port (default: find the Teensy)")
    ap.add_argument("--fake", action="store_true", help="simulated hand instead of the Teensy")
    ap.add_argument("--rotating-thumb", action="store_true", help="the hand has the rotating thumb")
    a = ap.parse_args()
    open_pose = OPEN_ROTATING_THUMB if a.rotating_thumb else OPEN

    hand = HandClient("fake" if a.fake else a.port,
                      on_update=lambda kind, v: print("  >", v) if kind == "text" else None,
                      rotating_thumb=a.rotating_thumb).start()
    try:
        wait(hand, 1.0)
        print("torque on, open the hand")
        hand.torque([True] * 8)
        hand.move(open_pose, speed_dps=300)
        wait(hand, 1.0)

        print("index and middle finger to 30 deg (servo 1 and 3: +30, servo 2 and 4: -30)")
        hand.move([30, -30, 30, -30, None, None, None, None], speed_dps=200)
        wait(hand, 1.5)
        hand.move(open_pose, speed_dps=300)
        wait(hand, 1.0)

        if a.rotating_thumb:
            print("thumb: turn to 90 deg, bend 30 deg, and back")
            hand.move_thumb(rotation=90, bend=0, speed_dps=120)
            wait(hand, 1.0)
            hand.move_thumb(rotation=90, bend=30, speed_dps=120)
            wait(hand, 1.0)
            hand.move_thumb(rotation=0, bend=0, speed_dps=120)
            wait(hand, 1.5)

        print("pinch with the index and the thumb at 1 N (needs HLS3606M servos)")
        hand.start_grip(GRIP_PINCH, 1.0)
        wait(hand, 3.0)
        print("grip force 2 N")
        hand.start_grip(GRIP_PINCH, 2.0)            # while gripping: changes the target
        wait(hand, 2.0)

        print("release")
        hand.release()
        wait(hand, 1.5)
    finally:
        hand.torque([False] * 8)
        time.sleep(0.1)
        hand.close()


if __name__ == "__main__":
    main()
