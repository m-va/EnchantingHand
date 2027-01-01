"""Tests of hand_protocol (no hardware, no ROS):  python test_hand_protocol.py  (or pytest)

SPDX-License-Identifier: MIT
"""
import struct
import time

import numpy as np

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


def test_data_mixed_generations():
    rng = np.random.default_rng(1)
    sens = []
    for gen in (4, 3, 0, 4):
        n = hp.GEN_TAXELS.get(gen, 0)
        tax = np.column_stack([rng.integers(-128, 128, (n, 2)), rng.integers(0, 256, n)])
        sens.append(dict(gen=gen, res_ok=gen != 0, arr_ok=gen == 3, res=(0.5, -1.0, -2.25), tax=tax))
    (ftype, p), = hp.FrameParser().feed(hp.make_frame(6, hp.encode_data(7, 1234, sens)))
    seq, t_us, out = hp.decode_data_frame(ftype, p)
    assert (seq, t_us) == (7, 1234) and [s["gen"] for s in out] == [4, 3, 0, 4]
    assert [s["n_tax"] for s in out] == [85, 52, 0, 85]
    assert out[1]["arr_ok"] and (out[1]["tax"] == sens[1]["tax"]).all() and not out[0]["arr_ok"]
    assert np.allclose(out[3]["res"], (0.5, -1.0, -2.25)) and not out[2]["res_ok"]
    assert hp.decode_data_frame(6, p[:-1]) is None                     # wrong length
    assert hp.decode_data_frame(1, p[:8] + p[10:10 + 262] * 2)[2][1]["gen"] == 4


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
        assert [s["gen"] for s in hand.sensors[2]] == [4, 4, 4, 4] and len(hand.status[2]) == 4
    finally:
        hand.close()


def test_rotating_thumb():
    from hand_model import HandModel
    from rotating_thumb import RotatingThumb
    t = RotatingThumb()
    for rot, bend in ((0, 0), (62, 38), (110, 25), (143, 7), (150, 50)):
        assert np.allclose(t.joint_angles(*t.servo_angles(rot, bend)), (rot, bend), atol=1e-6)
    assert np.allclose(t.servo_angles(200, 90), t.servo_angles(150, 50))          # limited to the range
    # the thumb meets the fingertips: index, middle, ring (pad centres within 15 mm)
    hand = HandModel(rotating_thumb=True)
    for finger, k, a, rot, bend in (("index", 0, 73, 62, 36), ("middle", 2, 59, 110, 25), ("ring", 4, 54, 143, 7)):
        ang = [0.0] * 6 + list(t.servo_angles(rot, bend))
        ang[k], ang[k + 1] = a, -a
        p = hand.forward(ang)
        d = np.linalg.norm(p["thumb"]["tip"] - p[finger]["tip"])
        assert d < 15, (finger, d)
        v = p[finger]["tip"] - p["thumb"]["tip"]
        assert -p["thumb"]["R"][:, 2] @ v > 0 and p[finger]["R"][:, 2] @ v > 0      # each pad is on the other's side


def test_fake_hand_rotating_thumb():
    hand = hp.HandClient("fake", rotating_thumb=True).start()
    try:
        time.sleep(0.2)
        hand.torque([True] * 8)
        hand.move([None] * 6 + [30, 30], 400)             # the wrong way: stays at 0
        time.sleep(0.3)
        assert all(abs(s["pos"]) < 1 for s in hand.servos[3][6:])
        hand.move_thumb(90, 30, 400)
        time.sleep(0.6)
        assert abs(hand.servos[3][6]["pos"] + 31.4) < 1 and abs(hand.servos[3][7]["pos"] + 90) < 1
        hand.move_thumb(0, 0, 400)
        time.sleep(0.5)
        hand.start_grip(hp.GRIP_PINCH, 1.0)
        time.sleep(3.0)
        assert hand.grip["state"] == 2 and abs(hand.grip["force"] - 1.0) < 0.15
        hand.release()
        time.sleep(1.3)
        assert hand.grip["state"] == 0
    finally:
        hand.close()


if __name__ == "__main__":
    for name, fn in list(globals().items()):
        if name.startswith("test_"):
            fn()
            print("ok", name)
