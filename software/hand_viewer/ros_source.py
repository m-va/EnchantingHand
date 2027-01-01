"""ROS 2 input of the PC viewer: subscribes to the hand_bridge topics and turns them back into the viewer's
frames (type, payload), so the viewer shows the same screens as with the USB link. Needs rclpy and the
enchanting_hand_msgs package (source the ROS 2 workspace first). The viewer's buttons call the bridge's services.

What ROS 2 does not carry is left empty: servo goal, load, voltage and temperature (only angle, speed and
current are in JointState); angles are relative to MiddlePos (the bridge's middle_pos).

SPDX-License-Identifier: MIT
"""
import math
import struct
import threading

import numpy as np
import rclpy
from rclpy.node import Node
from diagnostic_msgs.msg import DiagnosticArray
from geometry_msgs.msg import WrenchStamped
from rcl_interfaces.msg import Log
from sensor_msgs.msg import JointState
from std_srvs.srv import Trigger

from enchanting_hand_msgs.msg import GripState, Taxels
from enchanting_hand_msgs.srv import Grip

from hand_protocol import STEPS_DEG, CURRENT_MA, GRIP_PINCH, NAMES, GEN_TAXELS, encode_data
from finger_kinematics import Finger
from rotating_thumb import RotatingThumb

FINGERS = ("index", "thumb")                        # fingertip / PIP positions for the side view
SENSORS = ("index", "thumb", "middle", "ring")      # sensors A-D, the bridge's default sensor_names


class RosSource(threading.Thread):
    """Same interface as the viewer's other sources: start(), send(bytes), close(), .port, .parser.bad."""

    def __init__(self, q, rotating_thumb=False):
        super().__init__(daemon=True)
        self.q = q
        self.port = "ROS 2"
        self.parser = type("P", (), {"bad": 0})()
        self.seq = 0
        self.wrench = [None] * len(SENSORS)          # latest (Fx, Fy, Fz) per sensor
        self.taxels = [None] * len(SENSORS)
        self.kin = {f: Finger() for f in FINGERS}   # each in its own finger frame, as the firmware sends them
        if rotating_thumb:
            self.kin["thumb"] = RotatingThumb()
        self.joints = {}                            # joint name -> angle [deg from MiddlePos]
        self.target, self.kp, self.ki, self.state, self.mode = 1.0, 0.0, 0.0, 0, GRIP_PINCH
        if not rclpy.ok():
            rclpy.init()
        self.node = Node("hand_viewer")
        n = self.node
        n.create_subscription(JointState, "/hand/joint_states", self.on_joints, 10)
        for k, f in enumerate(SENSORS):
            n.create_subscription(WrenchStamped, f"/hand/{f}/wrench", lambda m, k=k: self.on_wrench(k, m), 10)
            n.create_subscription(Taxels, f"/hand/{f}/taxels", lambda m, k=k: self.on_taxels(k, m), 10)
        n.create_subscription(GripState, "/hand/grip_state", self.on_grip, 10)
        n.create_subscription(DiagnosticArray, "/diagnostics", self.on_diag, 10)
        n.create_subscription(Log, "/rosout", self.on_log, 50)
        self.cli_grip = n.create_client(Grip, "/hand/grip")
        self.cli = {name: n.create_client(Trigger, f"/hand/{name}") for name in ("release", "recalibrate")}
        self.executor = rclpy.executors.SingleThreadedExecutor()
        self.executor.add_node(n)

    def run(self):
        self.q.put((0, b"ROS 2: listening to /hand/* (start the hand_bridge node)"))
        try:
            self.executor.spin()
        except Exception:          # shutdown
            pass

    def close(self):
        self.executor.shutdown()
        self.node.destroy_node()

    # ---------------------------------------------------------------- topics -> viewer frames
    def t_us(self, stamp):
        return (stamp.sec * 1_000_000 + stamp.nanosec // 1000) & 0xFFFFFFFF

    def on_joints(self, m):
        p = struct.pack("<IIBB", self.seq, self.t_us(m.header.stamp), self.state, len(m.name))
        for i, name in enumerate(m.name):
            sid = i + 1
            for f, base in (("index", 1), ("middle", 3), ("ring", 5), ("thumb", 7)):
                if name.startswith(f + "_"):
                    sid = base + (1 if name.endswith("_2") else 0)
            deg = math.degrees(m.position[i])
            self.joints[name] = deg
            spd = math.degrees(m.velocity[i]) if i < len(m.velocity) else 0.0
            cur = m.effort[i] * 1000 if i < len(m.effort) else 0.0
            p += struct.pack("<BBhhhhhBB", sid, 1 | 2, -1, int(round(deg / STEPS_DEG)) + 2048,
                             int(round(spd / STEPS_DEG)), 0, int(round(cur / CURRENT_MA)), 0, 0)
        self.q.put((4, p))

    def on_wrench(self, k, m):
        f = m.wrench.force
        self.wrench[k] = (f.x, f.y, f.z)
        first = next(i for i, w in enumerate(self.wrench) if w is not None)
        if k == first:                              # one sensor frame per wrench of the first sensor (Teensy rate)
            self.put_data(m.header.stamp)

    def on_taxels(self, k, m):
        self.taxels[k] = (list(m.fx), list(m.fy), list(m.fz))

    def put_data(self, stamp):
        sens = []
        for w, t in zip(self.wrench, self.taxels):   # the taxel count tells the generation (GEN4 without taxels)
            gen = next((g for g, n in GEN_TAXELS.items() if t is not None and len(t[0]) == n), 4)
            if w is None and t is None:
                gen = 0                             # nothing published for this sensor: not in use
            s = dict(gen=gen, res_ok=w is not None, res=w or (0, 0, 0), arr_ok=t is not None and gen != 0)
            if s["arr_ok"]:
                s["tax"] = np.column_stack([np.array(t[0], int), np.array(t[1], int), np.array(t[2], int)])
            sens.append(s)
        self.q.put((6, encode_data(self.seq, self.t_us(stamp), sens)))
        self.seq += 1

    def on_grip(self, m):
        self.state, self.mode = m.state, m.mode
        if not self.kp:
            self.target, self.kp, self.ki = m.target, m.kp, m.ki
        a1, a2 = self.joints.get("index_1", 0.0), self.joints.get("index_2", 0.0)
        flex, abd = (a1 - a2) / 2, (a1 + a2) / 2           # as in the firmware (index servos)
        v = [m.target * 100, m.force * 100, m.current, 0, 0, flex * 10, abd * 10, m.kp * 10, m.ki * 10,
             m.force_index * 100, m.force_thumb * 100]
        tips = {}
        for f in FINGERS:
            if f"{f}_1" in self.joints and f"{f}_2" in self.joints:
                r = self.kin[f].forward(self.joints[f"{f}_1"], self.joints[f"{f}_2"])
                if r.get("ok"):
                    tips[f"tip_{f}"], tips[f"pip_{f}"] = r["tip"], r["pip_point"]
        for part in ("tip", "pip"):
            for f in FINGERS:
                xyz = tips.get(f"{part}_{f}")
                v += [x * 10 for x in xyz] if xyz is not None else [-32768] * 3
        v.append(m.mode)
        self.q.put((5, struct.pack("<IIB24h", self.seq, self.t_us(m.header.stamp), m.state,
                                   *[int(round(min(max(x, -32768), 32767))) for x in v])))

    def on_diag(self, m):
        for st in m.status:
            if not st.name.startswith("hand_bridge"):
                continue
            kv = {v.key: v.value for v in st.values}
            try:
                vin = float(kv.get("VIN_RAW [V]", "0"))
            except ValueError:
                vin = 0.0
            cnt = []
            for name, f in zip(NAMES, SENSORS):
                nums = [int(x) for x in kv.get(f"sensor {name} ({f})", "").split() if x.isdigit()]
                cnt += (nums + [0, 0, 0])[:3]
            self.q.put((2, struct.pack("<HB", int(vin * 1000), 0 if kv.get("USB-C PD") == "OK" else 1)
                        + struct.pack(f"<{len(cnt)}I", *cnt)))

    def on_log(self, m):
        if m.name == "hand_bridge":
            self.q.put((3, m.msg.encode("utf-8", "replace")))

    # ---------------------------------------------------------------- viewer buttons -> services
    def send(self, cmd):
        c, arg = cmd[:1], cmd[1:].strip()
        if c in (b"F", b"P", b"I"):
            try:
                v = float(arg)
            except ValueError:
                return
            if c == b"F":
                self.target = v
            elif c == b"P":
                self.kp = v
            else:
                self.ki = v
            if self.state == 2:                     # gripping: change target / gains now
                self.grip(self.mode)
        elif c == b"g":
            self.grip(GRIP_PINCH)
        elif c == b"r":
            self.call(self.cli["release"], Trigger.Request())
        elif c == b"c":
            self.call(self.cli["recalibrate"], Trigger.Request())

    def grip(self, mode):
        req = Grip.Request(mode=int(mode), target=float(self.target), kp=float(self.kp), ki=float(self.ki))
        self.call(self.cli_grip, req)

    def call(self, client, req):
        if not client.service_is_ready():
            self.q.put((0, f"ROS 2: service {client.srv_name} not available".encode()))
            return
        client.call_async(req)
