"""Tests of hand_protocol (no hardware, no ROS):  python test_hand_protocol.py  (or pytest)

SPDX-License-Identifier: MIT
"""
import struct
import time

import hand_protocol as hp


def test_crc_and_frame():
    f = hp.make_frame(3, b"hello")
    assert f[:2] == b"\xA5\x5A" and f[2] == 3 and struct.unpack("<H", f[3:5])[0] == 5
    assert hp.crc8(f[2:-1]) == f[-1]


def test_commands_round_trip():
    targets = [10.5, -20.0, None, None, 0.0, 30.0, None, -45.3]
    for ftype, p in hp.FrameParser(hp.COMMAND_TYPES).feed(hp.cmd_servo_targets(targets, 120)):
        c = hp.decode_command(ftype, p)
        assert c["cmd"] == "servo"
        assert c["targets"] == [10.5, -20.0, None, None, 0.0, 30.0, None, -45.3]
        assert c["speeds"] == [120] * 8
    (ftype, p), = hp.FrameParser(hp.COMMAND_TYPES).feed(hp.cmd_torque([True, False, None] + [True] * 5))
    assert hp.decode_command(ftype, p)["on"] == [True, False, None] + [True] * 5
    (ftype, p), = hp.FrameParser(hp.COMMAND_TYPES).feed(hp.cmd_grip(hp.GRIP_PINCH, 1.25, kp=80))
    c = hp.decode_command(ftype, p)
    assert (c["mode"], c["target"], c["kp"], c["ki"]) == (1, 1.25, 80.0, None)
    for cmd, name in ((hp.cmd_release(), "release"), (hp.cmd_recalibrate(), "recalibrate")):
        (ftype, p), = hp.FrameParser(hp.COMMAND_TYPES).feed(cmd)
        assert hp.decode_command(ftype, p)["cmd"] == name


def test_parser_split_garbage_and_text():
    a, b = hp.make_frame(3, b"one"), hp.make_frame(2, bytes(27))
    bad = bytearray(hp.make_frame(3, b"broken"))
    bad[-1] ^= 0xFF                                   # wrong CRC
    stream = b"# banner line\n" + a + bytes([0x00, 0xA5, 0x12]) + bytes(bad) + b + b"tail"
    parser = hp.FrameParser()
    out = []
    for i in range(0, len(stream), 3):                # fed in small pieces
        out += parser.feed(stream[i:i + 3])
    types = [t for t, _ in out]
    assert (3, b"# banner line") in out and (3, b"one") in out and 2 in types
    assert (3, b"broken") not in out and parser.bad >= 1


def test_fake_hand_client():
    hand = hp.HandClient("fake").start()
    try:
        time.sleep(0.3)
        hand.torque([True] * 8)
        hand.move([None, None, 25, -25, None, None, None, None], 400)
        time.sleep(0.5)
        pos = [s["pos"] for s in hand.servos[3]]
        assert abs(pos[2] - 25) < 1 and abs(pos[3] + 25) < 1
        hand.start_grip(hp.GRIP_PINCH, 1.0)
        time.sleep(3.0)
        assert hand.grip["state"] == 2 and abs(hand.grip["force"] - 1.0) < 0.15
        hand.release()
        time.sleep(1.3)
        assert hand.grip["state"] == 0
        assert hand.n_tax == 85 and hand.status is not None
    finally:
        hand.close()


if __name__ == "__main__":
    for name, fn in list(globals().items()):
        if name.startswith("test_"):
            fn()
            print("ok", name)
