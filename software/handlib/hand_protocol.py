"""EnchantingHand palm board <-> PC protocol (USB serial), without ROS.

Used by the PC viewer (software/hand_viewer), the ROS 2 bridge node and hand_simple.py.

Frames, both directions: 0xA5 0x5A | type u8 | len u16 LE | payload | CRC8 over type..payload (Paxini CRC table).
Teensy -> PC (after the PC sends b"B"):
  6 data     every 12 ms   seq u32, t_us u32, n u8, per sensor (A, B, C, D): gen u8 (4, 3, 0 = not used),
                           flags u8, Fx Fy Fz int16 (0.05 N), taxels (85 on GEN4, 52 on GEN3, none if gen 0)
  1 data     (older sketches) as 6 but always sensors A and B of one generation, no n / gen bytes
  2 status   every 1 s     VIN mV u16, PD_PG u8, per sensor ok / crc_err / no_response u32 (2 or 4 sensors)
  3 text                   ASCII message
  4 servo    every 12 ms   seq, t_us, phase u8, n u8, per servo: id, flags, goal, pos, speed, load, current, V, temp
  5 grip     every 12 ms   seq, t_us, state u8, int16 values (see decode_grip)
PC -> Teensy (hand_firmware), see the cmd_* functions:
  0x10 servo targets, 0x11 torque, 0x12 grip, 0x13 release, 0x14 recalibrate
Single letters (b"B", b"T", b"c", ...) are still understood by every sketch.

SPDX-License-Identifier: MIT
"""
import math
import queue
import struct
import threading
import time

import numpy as np
import serial
import serial.tools.list_ports

GEN_TAXELS = {4: 85, 3: 52}      # DP-S2015-Elite taxel count per sensor generation
LSB_N = 0.05                     # resultant force in the stream: 0.05 N per LSB (the sketch converts GEN3)
TEENSY_VID = 0x16C0
NAMES = ("A", "B", "C", "D")      # J1, J2, J15, J16 (C and D: palm board v0.7)
MAX_SENSORS = 4
STEPS_DEG = 360.0 / 4096.0       # STS3032 position / speed units
CURRENT_MA = 6.5                 # mA per LSB of present_current (STS3215 value, not checked on STS3032)
PHASES = ("stop", "close", "open", "torque off", "demo")
GRIP_STATES = ("idle", "approach", "grip", "release")

# ---------------------------------------------------------------- protocol
CRC_TABLE = bytes([
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04,
    0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8,
    0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
    0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3, 0x11, 0xD1, 0xD0, 0x10,
    0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
    0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
    0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C,
    0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26, 0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0,
    0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
    0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
    0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C,
    0xB4, 0x74, 0x75, 0xB5, 0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
    0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54,
    0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98,
    0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80, 0x40])


def crc8(data, crc=0xFF):
    for b in data:
        crc = CRC_TABLE[crc ^ b]
    return crc


def make_frame(ftype, payload):
    body = bytes([ftype]) + struct.pack("<H", len(payload)) + payload
    return b"\xA5\x5A" + body + bytes([crc8(body)])


class FrameParser:
    """Byte stream -> (type, payload) frames. Text before the first frame (the sketch's banner) is kept."""

    def __init__(self, types=(1, 2, 3, 4, 5, 6)):
        """types: frame types accepted (the Teensy side of a simulator passes the command types)."""
        self.types = set(types)
        self.buf = bytearray()
        self.bad = 0
        self.txt = b""

    def feed(self, data):
        self.buf += data
        out = []
        while True:
            i = self.buf.find(b"\xA5\x5A")
            if i < 0:
                if len(self.buf) > 1:
                    self._text(self.buf[:-1], out)
                    del self.buf[:-1]
                return out
            if i:
                self._text(self.buf[:i], out)
                del self.buf[:i]
            if len(self.buf) < 5:
                return out
            ftype = self.buf[2]
            n = self.buf[3] | self.buf[4] << 8
            if ftype not in self.types or n > 2048:
                del self.buf[:2]
                self.bad += 1
                continue
            if len(self.buf) < 5 + n + 1:
                return out
            if crc8(self.buf[2:5 + n]) != self.buf[5 + n]:
                del self.buf[:2]
                self.bad += 1
                continue
            out.append((ftype, bytes(self.buf[5:5 + n])))
            del self.buf[:5 + n + 1]

    def _text(self, chunk, out):
        chunk = bytes(chunk)
        if any(b > 0x7E or (b < 0x20 and b not in b"\r\n\t") for b in chunk):
            self.txt = b""               # binary leftovers of a broken frame, not text
            return
        self.txt += chunk
        *lines, self.txt = self.txt.split(b"\n")
        for ln in lines:
            ln = ln.strip()
            if ln:
                out.append((3, ln))


def sensor_block(n_tax):
    return 1 + 6 + n_tax * 3


def taxels_in_frame(length):
    """Taxel count of a type 1 data frame from its length, or None if it is neither GEN4 nor GEN3."""
    for n in GEN_TAXELS.values():
        if length == 8 + 2 * sensor_block(n):
            return n
    return None


def _sensor(p, o, gen):
    """One sensor block at offset o -> (dict, next offset)."""
    n_tax = GEN_TAXELS.get(gen, 0)
    flags = p[o]
    res = np.array(struct.unpack_from("<hhh", p, o + 1), float) * LSB_N
    tax = np.frombuffer(p, np.uint8, n_tax * 3, o + 7).reshape(n_tax, 3).astype(int)
    tax[:, :2] = np.where(tax[:, :2] > 127, tax[:, :2] - 256, tax[:, :2])   # Fx, Fy are int8
    return dict(gen=gen, n_tax=n_tax, res_ok=bool(flags & 1), arr_ok=bool(flags & 2), res=res, tax=tax),         o + sensor_block(n_tax)


def decode_data(p, n_tax=None):
    """Data frame payload -> (seq, t_us, [sensor dicts]). Type 6 (any mix of GEN4 / GEN3, up to 4 sensors) or,
    with n_tax given, type 1 (two sensors, n_tax taxels each). Sensor dict: gen (4, 3, 0 = not used), n_tax,
    res_ok, arr_ok, res (Fx Fy Fz [N]), tax (n_tax x 3: Fx, Fy int8, Fz 0..255)."""
    seq, t_us = struct.unpack_from("<II", p, 0)
    sens = []
    if n_tax is not None:                                       # type 1
        gen = next(g for g, n in GEN_TAXELS.items() if n == n_tax)
        o = 8
        for _ in range(2):
            s, o = _sensor(p, o, gen)
            sens.append(s)
        return seq, t_us, sens
    o = 9
    for _ in range(p[8]):
        gen = p[o]
        if gen not in GEN_TAXELS:
            gen = 0
        s, o = _sensor(p, o + 1, gen)
        sens.append(s)
    if o != len(p):
        raise struct.error("data frame length does not match its sensor generations")
    return seq, t_us, sens


def decode_data_frame(ftype, p):
    """Type 1 or 6 data frame -> (seq, t_us, sensors), or None if it is not a valid data frame."""
    try:
        if ftype == 6:
            return decode_data(p)
        if ftype == 1:
            n = taxels_in_frame(len(p))
            return decode_data(p, n) if n else None
    except (struct.error, ValueError, IndexError):
        return None
    return None


def encode_data(seq, t_us, sensors):
    """Type 6 payload (for simulators and the ROS 2 viewer input). sensors: list of dicts with gen, res_ok,
    arr_ok, res (N) and tax (n x 3 ints, Fx Fy may be negative); gen 0 = not used."""
    p = struct.pack("<IIB", seq & 0xFFFFFFFF, t_us & 0xFFFFFFFF, len(sensors))
    for s in sensors:
        gen = s.get("gen", 0)
        n_tax = GEN_TAXELS.get(gen, 0)
        res = [int(round(min(max(x / LSB_N, -32768), 32767))) for x in s.get("res", (0, 0, 0))]             if s.get("res_ok") else [0, 0, 0]
        tax = np.zeros((n_tax, 3), np.uint8)
        if s.get("arr_ok") and n_tax:
            t = np.asarray(s["tax"], int)
            if t.shape == (n_tax, 3):
                tax = (t & 0xFF).astype(np.uint8)
        flags = (1 if s.get("res_ok") else 0) | (2 if s.get("arr_ok") and n_tax else 0)
        p += bytes([gen, flags]) + struct.pack("<hhh", *res) + tax.tobytes()
    return p


def decode_status(p):
    mv, pg_ = struct.unpack_from("<HB", p, 0)
    cnt = [struct.unpack_from("<III", p, 3 + 12 * k) for k in range((len(p) - 3) // 12)]
    return mv / 1000.0, pg_, cnt


def decode_servo(p):
    """Servo frame of finger_monitor -> (seq, t_us, phase, [servo dicts]). Angles in degrees from centre."""
    seq, t_us, phase, n = struct.unpack_from("<IIBB", p, 0)
    out = []
    for k in range(n):
        sid, flags, goal, pos, spd, load, cur, volt, temp = struct.unpack_from("<BBhhhhhBB", p, 10 + 14 * k)
        out.append(dict(id=sid, ok=bool(flags & 1), torque=bool(flags & 2),
                        goal=(goal - 2048) * STEPS_DEG if flags & 4 else float("nan"),
                        pos=(pos - 2048) * STEPS_DEG, speed=spd * STEPS_DEG, load=load * 0.1,
                        current=cur * CURRENT_MA, volt=volt * 0.1, temp=temp))
    return seq, t_us, phase, out


def decode_grip(p):
    """Grip frame of grip_control / pinch_control / hand_firmware -> dict (forces in N, currents in mA, angles
    in degrees). pinch_control and hand_firmware add |F| of the index and thumb sensors (f_index, f_thumb; NaN for
    grip_control) and the fingertip / PIP positions; hand_firmware adds the grip mode (0 one finger, 1 pinch)."""
    n = (len(p) - 9) // 2
    seq, t_us, state, *v = struct.unpack_from(f"<IIB{n}h", p, 0)
    v += [None] * (24 - len(v))
    sc = lambda x, k: float("nan") if x is None or x == -32768 else x / k
    g = dict(seq=seq, t_us=t_us, state=state, target=v[0] / 100, force=v[1] / 100, iflex=v[2], i1=v[3],
             i2=v[4], flex=v[5] / 10, abd=v[6] / 10, kp=v[7] / 10, ki=v[8] / 10,
             f_index=sc(v[9], 100), f_thumb=sc(v[10], 100))
    for i, key in enumerate(TIP_KEYS):           # fingertip and PIP positions [mm] (pinch_control)
        g[key] = sc(v[11 + i], 10)
    g["mode"] = v[23] if v[23] is not None else -1
    return g


TIP_KEYS = tuple(f"{part}_{finger}_{axis}" for part in ("tip", "pip") for finger in ("index", "thumb")
                 for axis in "xyz")


def find_teensy():
    ports = list(serial.tools.list_ports.comports())
    for p in ports:
        if p.vid == TEENSY_VID:
            return p.device
    return None


# ---------------------------------------------------------------- commands PC -> Teensy (hand_firmware)
CMD_SERVO, CMD_TORQUE, CMD_GRIP, CMD_RELEASE, CMD_RECALIBRATE = 0x10, 0x11, 0x12, 0x13, 0x14
COMMAND_TYPES = (CMD_SERVO, CMD_TORQUE, CMD_GRIP, CMD_RELEASE, CMD_RECALIBRATE)
N_SERVOS = 8                     # IDs 1-8: index 1-2, middle 3-4, ring 5-6, thumb 7-8
                                 # (rotating thumb: 7 = bend, 8 = rotation, see rotating_thumb.py)
GRIP_ONE_FINGER, GRIP_PINCH = 0, 1
KEEP = 0xFFFF                    # "leave unchanged" for the grip gains


def cmd_servo_targets(targets, speed_dps=0):
    """targets: 8 angles in degrees from MiddlePos (None = leave that servo alone).
    speed_dps: one speed or 8 speeds in deg/s (0 = the servo's maximum).
    payload: mask u8, then per servo: target int16 (0.1 deg), speed u16 (deg/s)."""
    if len(targets) != N_SERVOS:
        raise ValueError("8 targets (None for servos to leave alone)")
    speeds = list(speed_dps) if hasattr(speed_dps, "__len__") else [speed_dps] * N_SERVOS
    mask, body = 0, b""
    for k, (t, v) in enumerate(zip(targets, speeds)):
        if t is not None:
            mask |= 1 << k
        body += struct.pack("<hH", int(round(max(-3000, min(3000, (t or 0) * 10)))), int(max(0, min(65535, v))))
    return make_frame(CMD_SERVO, bytes([mask]) + body)


def cmd_torque(on):
    """on: 8 values, True = torque on, False = off, None = leave unchanged. payload: mask u8, on-bits u8."""
    mask = sum(1 << k for k, v in enumerate(on) if v is not None)
    bits = sum(1 << k for k, v in enumerate(on) if v)
    return make_frame(CMD_TORQUE, bytes([mask, bits]))


def cmd_grip(mode, target_n, kp=None, ki=None):
    """Start a grip (or change target / gains while gripping). mode: GRIP_ONE_FINGER (index) or GRIP_PINCH.
    payload: mode u8, target int16 (0.01 N), Kp u16 (0.1 mA/N), Ki u16 (0.1 mA/N/s); KEEP = unchanged."""
    g = lambda v: KEEP if v is None else int(round(max(0, min(6553, v)) * 10))
    return make_frame(CMD_GRIP, struct.pack("<BhHH", mode, int(round(target_n * 100)), g(kp), g(ki)))


def cmd_release():
    return make_frame(CMD_RELEASE, b"")


def cmd_recalibrate():
    """Zero all Paxini sensors (only while nothing touches them; hand_firmware accepts it only when idle)."""
    return make_frame(CMD_RECALIBRATE, b"")


def decode_command(ftype, p):
    """For simulators: command frame -> dict."""
    if ftype == CMD_SERVO:
        mask = p[0]
        t = [struct.unpack_from("<hH", p, 1 + 4 * k) for k in range(N_SERVOS)]
        return dict(cmd="servo", targets=[v[0] / 10 if mask >> k & 1 else None for k, v in enumerate(t)],
                    speeds=[v[1] for v in t])
    if ftype == CMD_TORQUE:
        return dict(cmd="torque", on=[bool(p[1] >> k & 1) if p[0] >> k & 1 else None for k in range(N_SERVOS)])
    if ftype == CMD_GRIP:
        mode, target, kp, ki = struct.unpack_from("<BhHH", p, 0)
        return dict(cmd="grip", mode=mode, target=target / 100, kp=None if kp == KEEP else kp / 10,
                    ki=None if ki == KEEP else ki / 10)
    return dict(cmd={CMD_RELEASE: "release", CMD_RECALIBRATE: "recalibrate"}.get(ftype, "?"))


# ---------------------------------------------------------------- USB serial link
class SerialLink(threading.Thread):
    """Reads frames from the Teensy and hands them to on_frame((type, payload)); type 0 = link message.
    port=None finds the Teensy by its USB ID. Reconnects after an unplug or a sketch upload."""

    def __init__(self, port=None, on_frame=None, reconnect=True):
        super().__init__(daemon=True)
        self.port, self.on_frame, self.reconnect = port, on_frame or (lambda f: None), reconnect
        self.parser = FrameParser()
        self.ser = None
        self.running = True
        self.lock = threading.Lock()
        if not reconnect:                       # open now, so that a wrong port is reported at once
            self._open()

    def _open(self):
        port = self.port or find_teensy()
        if port is None:
            raise serial.SerialException("no Teensy found")
        self.ser = serial.Serial(port, 115200, timeout=0.05)
        self.ser.reset_input_buffer()
        self.ser.write(b"B")                    # binary stream
        self.on_frame((0, f"connected to {port}".encode()))

    def send(self, data):
        with self.lock:
            if self.ser is None:
                return False
            try:
                self.ser.write(data)
                return True
            except serial.SerialException as e:
                self.on_frame((0, f"write failed: {e}".encode()))
                return False

    def run(self):
        while self.running:
            if self.ser is None:
                try:
                    self._open()
                except (serial.SerialException, OSError):
                    time.sleep(1.0)
                    continue
            try:
                data = self.ser.read(4096)
            except (serial.SerialException, OSError) as e:
                self.on_frame((0, f"serial error: {e}".encode()))
                with self.lock:
                    try:
                        self.ser.close()
                    except (serial.SerialException, OSError):
                        pass
                    self.ser = None
                if not self.reconnect:
                    break
                time.sleep(1.0)
                continue
            for f in self.parser.feed(data):
                self.on_frame(f)

    def close(self):
        self.running = False
        with self.lock:
            if self.ser is not None:
                try:
                    self.ser.write(b"T")
                    self.ser.close()
                except (serial.SerialException, OSError):
                    pass
                self.ser = None


# ---------------------------------------------------------------- high-level client
class HandClient:
    """Latest state of the hand plus the commands, for scripts and the ROS 2 bridge (no ROS needed).

        hand = HandClient("COM5")        # or None = find the Teensy, or "fake" = simulated hand_firmware
        hand.start()
        hand.move([30, -30] + [None] * 6, speed_dps=200)
        hand.servos, hand.sensors, hand.grip, hand.status   # latest decoded frames (None until received)
        hand.move_thumb(rotation=62, bend=30)               # rotating thumb only

    on_update(kind, value) is called from the reading thread for every decoded frame:
    kind = "data" (seq, t_us, sensors: one dict per sensor A, B, (C, D), see decode_data), "servo" (seq, t_us, phase, servos), "grip" (dict), "status", "text".
    """

    def __init__(self, port=None, on_update=None, rotating_thumb=False):
        """rotating_thumb: only for port="fake" (on the real hand the firmware's ROTATING_THUMB decides)."""
        self.on_update = on_update or (lambda kind, value: None)
        self.servos = self.sensors = self.grip = self.status = None
        if port == "fake":
            import types
            from hand_sim import FakeHand
            self.link = FakeHand(types.SimpleNamespace(put=self._frame), rotating_thumb=rotating_thumb)
        else:
            self.link = SerialLink(port, on_frame=self._frame)

    def start(self):
        self.link.start()
        return self

    def close(self):
        self.link.close()

    def _frame(self, f):
        ftype, p = f
        try:
            if ftype in (1, 6):
                d = decode_data_frame(ftype, p)
                if d is None:
                    return
                self.sensors = d
                self.on_update("data", self.sensors)
            elif ftype == 4:
                self.servos = decode_servo(p)
                self.on_update("servo", self.servos)
            elif ftype == 5:
                self.grip = decode_grip(p)
                self.on_update("grip", self.grip)
            elif ftype == 2:
                self.status = decode_status(p)
                self.on_update("status", self.status)
            else:
                self.on_update("text", p.decode("ascii", "replace"))
        except struct.error:
            pass

    # commands
    def send(self, data):
        return self.link.send(data)

    def move(self, targets, speed_dps=0):
        return self.send(cmd_servo_targets(targets, speed_dps))

    def move_thumb(self, rotation, bend, speed_dps=0):
        """Rotating thumb: rotation 0 (open) - 150 deg, bend 0 - 50 deg. Needs ROTATING_THUMB in hand_firmware."""
        from rotating_thumb import RotatingThumb
        return self.move([None] * 6 + list(RotatingThumb().servo_angles(rotation, bend)), speed_dps)

    def torque(self, on):
        return self.send(cmd_torque(on))

    def start_grip(self, mode, target_n, kp=None, ki=None):
        return self.send(cmd_grip(mode, target_n, kp, ki))

    def release(self):
        return self.send(cmd_release())

    def recalibrate(self):
        return self.send(cmd_recalibrate())
