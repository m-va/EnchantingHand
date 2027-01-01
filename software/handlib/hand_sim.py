"""Simulated palm board for tests without hardware: the same frames as the sketches, made from a model.

  DemoSource  paxini_test / finger_monitor (blobs pressing on the sensors, finger test servos); paxini_test
              (gens = 4 generations, e.g. (4, 4, 3, 3)) sends the type 6 data frame, finger_monitor type 1
  GripDemo    grip_control (one finger closing on an object, PI on the grip force), type 1 data
  PinchDemo   pinch_control (index and thumb, fingertip positions from finger_kinematics), type 1 data
  FakeHand    hand_firmware (8 servos following position commands, grip / pinch on command), type 6 data

Each one is a thread that puts parsed frames (type, payload) into a queue, like hand_protocol.SerialLink,
and has send(bytes) for the commands.

SPDX-License-Identifier: MIT
"""
import math
import struct
import threading
import time

import numpy as np

from hand_protocol import (STEPS_DEG, GRIP_STATES, COMMAND_TYPES, GRIP_PINCH, GEN_TAXELS, FrameParser,
                           make_frame, decode_command, encode_data)

try:
    import finger_kinematics
except ImportError:          # the fingertip positions are left out without it
    finger_kinematics = None
from rotating_thumb import RotatingThumb

class DemoSource(threading.Thread):
    """Fake firmware: a blob pressing on each sensor, encoded and parsed like the real stream."""

    def __init__(self, q, taxels=None, gens=None):
        """taxels: taxel positions, one array or {generation: array} (a plain grid where none fits).
        gens: generation per sensor (4, 3, 0 = not used) for the type 6 frame; None = type 1 frame with
        sensors A and B of the generation of `taxels` (GEN4 without it)."""
        super().__init__(daemon=True)
        layouts = taxels if isinstance(taxels, dict) else {}
        if taxels is not None and not isinstance(taxels, dict):
            t = np.asarray(taxels)
            layouts = {g: t for g, n in GEN_TAXELS.items() if n == len(t)}
        self.legacy = gens is None
        if gens is None:
            gens = [next(iter(layouts), 4)] * 2
        self.gens = list(gens)
        self.xys = []
        for g in self.gens:
            n = GEN_TAXELS.get(g, 0)
            if g in layouts and len(layouts[g]) == n:
                self.xys.append(np.asarray(layouts[g])[:, :2])
            else:                                # plain grid, like the viewer without the xlsx
                i = np.arange(n)
                cols = 9 if n > 60 else 7
                self.xys.append(np.column_stack([(i % cols - cols // 2) * 1.8, (i // cols) * 2.0]))
        self.q = q
        self.parser = FrameParser()
        self.running = True
        self.offset = np.zeros(2)
        self.port = "demo"
        self.finger = False
        self.pos = np.zeros(2)
        self.t_phase = 0.0

    def send(self, cmd):
        if cmd == b"c":
            self.offset[:] = 0
            self.q.put((3, b"# recalibrated (demo)"))
        elif cmd == b"m":
            self.finger = not self.finger
            self.t_phase = time.perf_counter()
            self.q.put((3, b"# finger test running (demo)" if self.finger else b"# finger stopped (demo)"))

    def servo_frame(self, seq, t):
        """Finger test cycle: close 3 s, open 1 s, torque off 3 s. The finger meets an object at +50 deg."""
        phase, goal = 0, None
        if self.finger:
            c = (t - self.t_phase) % 7.0
            phase, goal = (1, (80, -80)) if c < 3 else (2, (-30, 30)) if c < 4 else (3, None)
        p = struct.pack("<IIBB", seq, int(t * 1e6) & 0xFFFFFFFF, phase, 2)
        contact = 0.0
        for k in range(2):
            sign = 1 if k == 0 else -1
            if goal is not None:
                target = min(goal[k] * sign, 50) * sign       # the object stops the finger
                self.pos[k] += np.clip(target - self.pos[k], -12, 12)
                contact = max(contact, max(0, goal[k] * sign - 50) if goal[k] * sign > 50 and abs(self.pos[k]) >= 49 else 0)
            else:
                self.pos[k] *= 0.98                             # relaxes when the torque is off
            load = (60 if goal is not None and goal[k] * sign > 50 and abs(self.pos[k]) >= 49 else 8) * sign
            load += np.random.normal(0, 1.5)
            g = int(round(goal[k] / STEPS_DEG)) + 2048 if goal is not None else 0
            flags = 1 | (2 if phase in (1, 2) else 0) | (4 if goal is not None else 0)
            p += struct.pack("<BBhhhhhBB", k + 1, flags, g, int(round(self.pos[k] / STEPS_DEG)) + 2048, 0,
                             int(load * 10), int(load * 10 * 0.25), 60 + int(np.random.normal(0, 1)), 35)
        self.contact = contact
        return p

    def run(self):
        seq, t0, last_status = 0, time.perf_counter(), 0
        while self.running:
            t = time.perf_counter() - t0
            for f in self.parser.feed(make_frame(4, self.servo_frame(seq, t))):
                self.q.put(f)
            for ftype, payload in self.extra_frames(seq, t):
                for f in self.parser.feed(make_frame(ftype, payload)):
                    self.q.put(f)
            sens = []
            fa = self.fingertip_force()
            for k, (gen, xy) in enumerate(zip(self.gens, self.xys)):
                if gen == 0:
                    sens.append(dict(gen=0))
                    continue
                ph = t * (0.7 + 0.3 * k) + 1.1 * k
                press = max(0.0, math.sin(ph)) ** 2 * (8 + 4 * (k % 2))          # N
                if fa is not None:                                      # simulated fingertip forces (A, B)
                    press = fa[k] if k < len(fa) else 0.0
                c = np.array([4 * math.cos(ph * 1.3), 8 + 6 * math.sin(ph * 0.9)])
                d2 = ((xy - c) ** 2).sum(1)
                fz = np.clip(press * 25 * np.exp(-d2 / 8), 0, 255)
                shear = np.array([math.cos(ph * 2), math.sin(ph * 2)]) * press * 0.3
                fxy = np.clip(fz[:, None] / 255 * shear * 30, -128, 127)
                tax = np.column_stack([fxy, fz]).round().astype(int)
                sens.append(dict(gen=gen, res_ok=True, arr_ok=True, res=(shear[0], shear[1], -press), tax=tax))
            p = encode_data(seq, int(t * 1e6), sens)
            if self.legacy:                      # type 1: no count, no generation bytes
                p = p[:8] + b"".join(self._legacy_blocks(p))
            for f in self.parser.feed(make_frame(1 if self.legacy else 6, p)):
                self.q.put(f)
            if t - last_status > 1:
                last_status = t
                cnt = []
                for g in self.gens:
                    cnt += [seq, 0, 0] if g else [0, 0, 0]
                self.q.put((2, struct.pack("<HB", 9010, 0) + struct.pack(f"<{len(cnt)}I", *cnt)))
            seq += 1
            time.sleep(0.012)

    def _legacy_blocks(self, p):
        o = 9
        for g in self.gens:
            n = 1 + 6 + 3 * GEN_TAXELS.get(g, 0)
            yield p[o + 1:o + 1 + n]
            o += 1 + n

    def fingertip_force(self):
        return (self.contact * 0.2, 0.0) if self.finger else None

    def extra_frames(self, seq, t):
        return []

    def close(self):
        self.running = False


class GripDemo(DemoSource):
    """Fake grip_control: the finger closes on an object at 45 deg (0.4 N/deg) and a PI loop holds the force."""
    THETA_C, K_OBJ = 45.0, 0.4

    def __init__(self, q, taxels, gens=None):
        super().__init__(q, taxels, gens)
        self.state, self.t_state, self.t_last = 0, 0.0, None
        self.theta, self.force = -30.0, 0.0
        self.target, self.kp, self.ki = 1.0, 80.0, 300.0
        self.integ, self.iflex, self.icmd = 0.0, 0.0, (0.0, 0.0)

    def say(self, text):
        self.q.put((3, text.encode()))

    def set_state(self, st, why=None):
        self.state, self.t_state = st, time.perf_counter()
        self.say(f"# {GRIP_STATES[st]}" + (f": {why}" if why else "") + " (demo)")

    def send(self, cmd):
        c, arg = cmd[:1], cmd[1:].strip()
        if c == b"g" and self.state != 2:
            self.set_state(1)
        elif c == b"r" and self.state in (1, 2):
            self.release("command")
        elif c in (b"F", b"P", b"I"):
            try:
                v = float(arg)
            except ValueError:
                return
            if c == b"F":
                self.target = min(max(v, 0.0), 6.4)
            elif c == b"P":
                self.kp = max(v, 0.0)
            else:
                self.ki = max(v, 0.0)
            self.say(f"# {dict(F='target', P='Kp', I='Ki')[c.decode()]} {v:g} (demo)")
        elif c == b"c":
            self.say("# recalibrated (demo)")

    def release(self, why):
        self.integ = self.iflex = 0.0
        self.icmd = (0.0, 0.0)
        self.set_state(3, why)

    def step(self, dt):
        st = self.state
        if st == 1:                                  # approach at 1.5 rad/s
            self.theta += math.degrees(1.5) * dt
            if self.force > 0.3:
                self.integ = 120.0
                self.set_state(2)
            elif self.theta > 77:
                self.release("closed without contact")
        elif st == 2:                                # PI on the force, current -> finger motion
            e = self.target - self.force
            u = self.kp * e + self.integ
            if not ((u >= 800 and e > 0) or (u <= 0 and e < 0)):
                self.integ += self.ki * e * dt
            self.integ = min(max(self.integ, 0.0), 800.0)
            self.iflex = min(max(self.kp * e + self.integ, 0.0), 800.0)
            self.icmd = (self.iflex, -self.iflex)
            self.theta += (self.iflex - 60 - 150 * self.force) / 7.5 * dt
            if self.theta > 85:
                self.release("finger closed past FLEX_LIMIT_DEG")
        elif st == 3:                                # open at 6 rad/s
            self.theta = max(-30.0, self.theta - math.degrees(6) * dt)
            if time.perf_counter() - self.t_state > 0.8:
                self.set_state(0)
        self.force = max(0.0, self.K_OBJ * (self.theta - self.THETA_C)) + np.random.normal(0, 0.02)

    def fingertip_force(self):
        return (max(self.force, 0.0), 0.0)

    def servo_frame(self, seq, t):
        now = time.perf_counter()
        dt = 0.012 if self.t_last is None else min(now - self.t_last, 0.05)
        self.t_last = now
        self.step(dt)
        goal = {1: 80, 2: None}.get(self.state, -30)
        p = struct.pack("<IIBB", seq, int(t * 1e6) & 0xFFFFFFFF, self.state, 2)
        for k, sign in enumerate((1, -1)):
            g = int(round(goal * sign / STEPS_DEG)) + 2048 if goal is not None else -1
            flags = 1 | 2 | (4 if goal is not None else 0)
            cur = self.icmd[k] if self.state == 2 else (80 * sign if self.state == 1 else 10 * sign)
            p += struct.pack("<BBhhhhhBB", k + 1, flags, g, int(round(self.theta * sign / STEPS_DEG)) + 2048, 0,
                             int(cur / 1.3), int(cur / 6.5), 60, 35)
        return p

    def extra_frames(self, seq, t):
        v = [self.target * 100, self.force * 100, self.iflex, self.icmd[0], self.icmd[1], self.theta * 10, 0,
             self.kp * 10, self.ki * 10]
        return [(5, struct.pack("<IIB9h", seq, int(t * 1e6) & 0xFFFFFFFF, self.state,
                                *[int(round(min(max(x, -32768), 32767))) for x in v]))]


class PinchDemo(GripDemo):
    """Fake pinch_control: index (theta) and thumb (phi, 0 open .. 1 pinch pose) close together on an object.
    The object touches the index at theta = 45 deg and the thumb at phi = 0.7; whichever touches first
    pushes it towards the other. Compression c = (theta - 45) + (phi - 0.7) * 60 [index degrees]."""

    def __init__(self, q, taxels, gens=None, rotating_thumb=False):
        super().__init__(q, taxels, gens)
        self.phi, self.f_index, self.f_thumb = 0.0, 0.0, 0.0
        self.thumb = RotatingThumb() if rotating_thumb else None
        # thumb servo angles (IDs 7, 8) of the open and the pinch pose (right hand), as in the sketches
        self.thumb_open = (0.0, 0.0) if rotating_thumb else (-30.0, 30.0)
        self.thumb_pinch = self.thumb.servo_angles(62, 38) if rotating_thumb else (-10.0, -80.0)
        fk = finger_kinematics
        self.fk = (fk.Finger(), self.thumb or fk.Finger()) if fk else None

    def phi_from_angles(self):
        a0, a1 = self.thumb_open[1], self.thumb_pinch[1]
        return float(np.clip((self.ang[7] - a0) / (a1 - a0), 0, 1))

    def thumb_angles(self):
        """Servo angles at phi (0 open .. 1 pinch pose)."""
        return [a0 + (a1 - a0) * self.phi for a0, a1 in zip(self.thumb_open, self.thumb_pinch)]

    def contact_forces(self):
        c = (self.theta - 45) + (self.phi - 0.7) * 60
        if c > 0:
            f = self.K_OBJ * c + 0.4
            return f, f
        if self.theta > 45:
            return 0.4, 0.0                           # pushing the object along, not yet on the thumb
        if self.phi > 0.7:
            return 0.0, 0.4
        return 0.0, 0.0

    def step(self, dt):
        st = self.state
        if st == 1:
            self.theta += math.degrees(1.5) * dt
            self.phi = min(1.0, self.phi + dt / 1.2)
            fi, ft = self.contact_forces()
            if fi > 0.3 or ft > 0.3:
                self.integ = 120.0
                self.set_state(2, "contact on the " + ("index" if fi > 0.3 else "thumb"))
            elif self.theta > 77:
                self.release("pinch pose reached without contact")
        elif st == 2:
            e = self.target - self.force
            u = self.kp * e + self.integ
            if not ((u >= 800 and e > 0) or (u <= 0 and e < 0)):
                self.integ += self.ki * e * dt
            self.integ = min(max(self.integ, 0.0), 800.0)
            self.iflex = min(max(self.kp * e + self.integ, 0.0), 800.0)
            self.icmd = (self.iflex, -self.iflex)
            self.theta += (self.iflex - 60 - 150 * self.f_index) / 7.5 * dt
            if self.theta > 85:
                self.release("index closed past FLEX_LIMIT_DEG")
        elif st == 3:
            self.theta = max(-30.0, self.theta - math.degrees(6) * dt)
            self.phi = max(0.0, self.phi - dt / 0.3)
            if time.perf_counter() - self.t_state > 0.8:
                self.set_state(0)
        fi, ft = self.contact_forces()
        self.f_index = max(0.0, fi + np.random.normal(0, 0.02))
        self.f_thumb = max(0.0, ft + np.random.normal(0, 0.02))
        self.force = (self.f_index + self.f_thumb) / 2

    def fingertip_force(self):
        return (self.f_index, self.f_thumb)

    def servo_frame(self, seq, t):
        p = super().servo_frame(seq, t)[:10]
        p = p[:9] + bytes([4])
        hold = self.state == 2
        for k, sign in enumerate((1, -1)):               # index
            g = (80 if self.state == 1 else -30) * sign if not hold else None
            gr = int(round(g / STEPS_DEG)) + 2048 if g is not None else -1
            cur = self.icmd[k] if hold else (80 * sign if self.state == 1 else 10 * sign)
            p += struct.pack("<BBhhhhhBB", k + 1, 1 | 2 | (4 if g is not None else 0), gr,
                             int(round(self.theta * sign / STEPS_DEG)) + 2048, 0, int(cur / 1.3), int(cur / 6.5), 60, 35)
        for k, (a0, a1) in enumerate(zip(self.thumb_open, self.thumb_pinch)):   # thumb: open -> pinch pose
            a = a0 + (a1 - a0) * self.phi
            g = a if hold else (a1 if self.state == 1 else a0)
            cur = 150 * (1 if k == 0 else -1) * self.f_thumb if hold else 30
            p += struct.pack("<BBhhhhhBB", 7 + k, 1 | 2 | 4, int(round(g / STEPS_DEG)) + 2048,
                             int(round(a / STEPS_DEG)) + 2048, 0, int(cur / 1.3), int(cur / 6.5), 60, 35)
        return p

    def extra_frames(self, seq, t):
        v = [self.target * 100, self.force * 100, self.iflex, self.icmd[0], self.icmd[1], self.theta * 10, 0,
             self.kp * 10, self.ki * 10, self.f_index * 100, self.f_thumb * 100]
        tips = [-32768] * 12
        if self.fk:
            ri = self.fk[0].forward(self.theta, -self.theta)
            rt = self.fk[1].forward(*self.thumb_angles())
            tips = [x * 10 for x in list(ri["tip"]) + list(rt["tip"]) + list(ri["pip_point"]) + list(rt["pip_point"])]
        v += tips
        return [(5, struct.pack("<IIB23h", seq, int(t * 1e6) & 0xFFFFFFFF, self.state,
                                *[int(round(min(max(x, -32768), 32767))) for x in v]))]


class FakeHand(PinchDemo):
    """Simulated hand_firmware: 8 servos (IDs 1-8) follow the position commands while their torque is on;
    a grip (one finger: the index on a fixed object at 45 deg; pinch: index and thumb) runs like PinchDemo.
    Understands the binary commands of hand_protocol and the single letters (g = pinch, r, F/P/I, c)."""

    def __init__(self, q, taxels=None, gens=(4, 4, 4, 4), rotating_thumb=False):
        super().__init__(q, taxels, gens, rotating_thumb)
        self.open = {0: -30, 1: 30, 6: self.thumb_open[0], 7: self.thumb_open[1]}
        self.ang = np.zeros(8)                   # servo angles from MiddlePos [deg]
        self.goal = np.full(8, np.nan)
        self.speed = np.full(8, 400.0)
        self.on = np.zeros(8, bool)
        self.mode = GRIP_PINCH
        self.cmd_parser = FrameParser(types=COMMAND_TYPES)
        self.last_t = None
        self.port = "fake hand_firmware"

    # ---- commands
    def send(self, data):
        if data[:2] == b"\xA5\x5A":
            for ftype, p in self.cmd_parser.feed(data):
                if ftype in COMMAND_TYPES:
                    self.command(decode_command(ftype, p))
            return True
        if data[:1] == b"g":
            self.begin_grip(GRIP_PINCH, None, None, None)
        elif data[:1] in (b"B", b"T"):
            pass
        else:
            super().send(data)                   # r, F, P, I, c
        return True

    def command(self, c):
        if c["cmd"] == "servo":
            owned = self.owned()
            for k, t in enumerate(c["targets"]):
                if t is not None and k not in owned:
                    if self.thumb and k >= 6:    # kept inside the thumb's range, as in the firmware
                        rotation, bend = self.thumb.joint_angles(t if k == 6 else 0, t if k == 7 else 0)
                        t = self.thumb.servo_angles(rotation, bend)[k - 6]
                    self.goal[k] = t
                    self.speed[k] = c["speeds"][k] or 400.0
        elif c["cmd"] == "torque":
            for k, v in enumerate(c["on"]):
                if v is not None:
                    self.on[k] = v
        elif c["cmd"] == "grip":
            if self.state == 2:                  # update while gripping
                self.target = c["target"]
                self.kp = c["kp"] if c["kp"] is not None else self.kp
                self.ki = c["ki"] if c["ki"] is not None else self.ki
            else:
                self.begin_grip(c["mode"], c["target"], c["kp"], c["ki"])
        elif c["cmd"] == "release":
            if self.state in (1, 2):
                self.release("command")
        elif c["cmd"] == "recalibrate":
            self.say("# recalibrated" if self.state == 0 else "# recalibrate only while idle")

    def begin_grip(self, mode, target, kp, ki):
        if self.state == 2:
            return
        self.mode = mode
        self.target = self.target if target is None else target
        self.kp = self.kp if kp is None else kp
        self.ki = self.ki if ki is None else ki
        self.on[[0, 1, 6, 7]] = True
        self.theta = (self.ang[0] - self.ang[1]) / 2
        self.phi = self.phi_from_angles()
        self.set_state(1, "pinch" if mode == GRIP_PINCH else "one finger")

    def owned(self):
        """Servos the grip controller drives (position commands to them are ignored)."""
        if self.state == 0:
            return ()
        return (0, 1, 6, 7) if self.mode == GRIP_PINCH else (0, 1)

    # ---- model
    def contact_forces(self):
        if self.mode == GRIP_PINCH:
            return super().contact_forces()
        f = self.K_OBJ * (self.theta - 45) + 0.4 if self.theta > 45 else 0.0
        return f, 0.0

    def servo_frame(self, seq, t):
        now = time.perf_counter()
        dt = 0.012 if self.last_t is None else min(now - self.last_t, 0.05)
        self.last_t = now
        was = self.state
        if self.state == 0:                      # follow the index / thumb angles for the contact model
            self.theta = (self.ang[0] - self.ang[1]) / 2
            self.phi = self.phi_from_angles()
            fi, ft = self.contact_forces()
            self.f_index, self.f_thumb = fi, ft
            self.force = (fi + ft) / 2 if self.mode == GRIP_PINCH else fi
        else:
            self.step(dt)
            if self.mode != GRIP_PINCH:
                self.force = self.f_index
            self.ang[0], self.ang[1] = self.theta, -self.theta
            if self.mode == GRIP_PINCH:
                self.ang[6:8] = self.thumb_angles()
            if was != 0 and self.state == 0:     # release finished: hold the open pose
                for k in self.owned_after_release():
                    self.goal[k] = self.open[k]
        for k in range(8):                       # position mode for the rest
            if self.on[k] and not np.isnan(self.goal[k]) and k not in self.owned():
                step = self.speed[k] * dt
                self.ang[k] += float(np.clip(self.goal[k] - self.ang[k], -step, step))
        p = struct.pack("<IIBB", seq, int(t * 1e6) & 0xFFFFFFFF, self.state, 8)
        for k in range(8):
            gripping = self.state == 2 and k in self.owned()
            if gripping and k < 2:
                cur = self.icmd[k]
            else:
                cur = (40 if self.on[k] else 0) * (1 if k % 2 == 0 else -1)
            g = self.goal[k]
            goal_ok = self.on[k] and not np.isnan(g) and not (gripping and k < 2)
            flags = 1 | (2 if self.on[k] else 0) | (4 if goal_ok else 0)
            p += struct.pack("<BBhhhhhBB", k + 1, flags, int(round(g / STEPS_DEG)) + 2048 if goal_ok else -1,
                             int(round(self.ang[k] / STEPS_DEG)) + 2048, 0, int(cur / 1.3), int(cur / 6.5), 60, 35)
        return p

    def owned_after_release(self):
        return (0, 1, 6, 7) if self.mode == GRIP_PINCH else (0, 1)

    def fingertip_force(self):
        return (self.f_index, self.f_thumb)

    def extra_frames(self, seq, t):
        v = [self.target * 100, self.force * 100, self.iflex, self.icmd[0], self.icmd[1], self.theta * 10, 0,
             self.kp * 10, self.ki * 10, self.f_index * 100, self.f_thumb * 100]
        tips = [-32768] * 12
        if self.fk:
            ri = self.fk[0].forward(self.ang[0], self.ang[1])
            rt = self.fk[1].forward(self.ang[6], self.ang[7])
            tips = [x * 10 for x in list(ri["tip"]) + list(rt["tip"]) + list(ri["pip_point"]) + list(rt["pip_point"])]
        v += tips + [self.mode]
        return [(5, struct.pack("<IIB24h", seq, int(t * 1e6) & 0xFFFFFFFF, self.state,
                                *[int(round(min(max(x, -32768), 32767))) for x in v]))]
