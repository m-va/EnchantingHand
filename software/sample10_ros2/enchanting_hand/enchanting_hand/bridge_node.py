"""ROS 2 bridge of the EnchantingHand: owns the Teensy's USB serial port (hand_firmware) and offers the hand
to other nodes. The link to the Teensy is the plain USB protocol of handlib/hand_protocol.py (no ROS on the
Teensy); only this node's side towards other nodes uses ROS 2.

Publishes
  /hand/joint_states          sensor_msgs/JointState     8 servos: angle from MiddlePos [rad], speed [rad/s],
                                                         effort = motor current [A]
  /hand/<sensor>/wrench       geometry_msgs/WrenchStamped resultant force of each sensor in use [N]
  /hand/<sensor>/taxels       enchanting_hand_msgs/Taxels raw taxel values (85 on GEN4, 52 on GEN3)
                              <sensor> = sensor_names: index (A, J1), thumb (B, J2), middle (C, J15),
                              ring (D, J16); C and D need the palm board v0.7 and SENSOR_GEN in hand_firmware
  /hand/grip_state            enchanting_hand_msgs/GripState
  /diagnostics                diagnostic_msgs/DiagnosticArray  input voltage, PD, sensor error counters (1 Hz)
  /tf                         <finger>_tip (position and orientation) and <finger>_pip of index, middle, ring, thumb
                              in the wrist frame (wrist_frame), from the servo angles (handlib/hand_model.py)
  /tf_static                  <finger>_base (MCP, finger frame of finger_kinematics) in the wrist frame
                              (the rotating thumb's base moves with the thumb: thumb_base is in /tf then)
Subscribes
  /hand/joint_commands        trajectory_msgs/JointTrajectory  last point: positions [rad from MiddlePos],
                              velocities [rad/s] (optional; default_speed otherwise). Servo angles; rotating
                              thumb: thumb_1 = bend servo, thumb_2 = rotation servo (handlib/rotating_thumb.py)
Services
  /hand/grip                  enchanting_hand_msgs/Grip   start a grip / change target and gains (HLS3606M)
  /hand/release               std_srvs/Trigger
  /hand/recalibrate           std_srvs/Trigger            zero the sensors (only while idle, nothing touching)
  /hand/torque                std_srvs/SetBool            torque on / off for all 8 servos
Parameters
  port ("" = find the Teensy, "fake" = simulated hand), middle_pos (8 x deg, the same as the sketch's
  MiddlePos), joint_names, sensor_names (4 names for sensors A-D: topic and frame names),
  default_speed [rad/s], publish_taxels, wrist_frame (name of the wrist frame, default hand_wrist),
  original_hand (false = AmazingHand Enhanced, true = original AmazingHand: finger placement),
  rotating_thumb (true = ROTATING_THUMB in hand_firmware: thumb position in /tf, and the simulated hand)

SPDX-License-Identifier: MIT
"""
import math
import os
import sys

import rclpy
from rclpy.node import Node
from ament_index_python.packages import get_package_share_directory
from builtin_interfaces.msg import Time
from diagnostic_msgs.msg import DiagnosticArray, DiagnosticStatus, KeyValue
from geometry_msgs.msg import TransformStamped, WrenchStamped
from sensor_msgs.msg import JointState
from std_srvs.srv import SetBool, Trigger
from tf2_ros import StaticTransformBroadcaster, TransformBroadcaster
from trajectory_msgs.msg import JointTrajectory

from enchanting_hand_msgs.msg import GripState, Taxels
from enchanting_hand_msgs.srv import Grip

# shared, ROS-free modules (protocol, simulator, kinematics), installed with this package
sys.path.insert(0, os.path.join(get_package_share_directory("enchanting_hand"), "handlib"))
from hand_protocol import HandClient, N_SERVOS, NAMES, MAX_SENSORS  # noqa: E402
from hand_model import HandModel  # noqa: E402

JOINTS = ["index_1", "index_2", "middle_1", "middle_2", "ring_1", "ring_2", "thumb_1", "thumb_2"]
SENSORS = ["index", "thumb", "middle", "ring"]      # sensors A (J1), B (J2), C (J15), D (J16)


def quaternion(R):
    """Rotation matrix -> (w, x, y, z)."""
    tr = R[0, 0] + R[1, 1] + R[2, 2]
    if tr > 0:
        s = math.sqrt(tr + 1.0) * 2
        q = (0.25 * s, (R[2, 1] - R[1, 2]) / s, (R[0, 2] - R[2, 0]) / s, (R[1, 0] - R[0, 1]) / s)
    elif R[0, 0] > R[1, 1] and R[0, 0] > R[2, 2]:
        s = math.sqrt(1.0 + R[0, 0] - R[1, 1] - R[2, 2]) * 2
        q = ((R[2, 1] - R[1, 2]) / s, 0.25 * s, (R[0, 1] + R[1, 0]) / s, (R[0, 2] + R[2, 0]) / s)
    elif R[1, 1] > R[2, 2]:
        s = math.sqrt(1.0 + R[1, 1] - R[0, 0] - R[2, 2]) * 2
        q = ((R[0, 2] - R[2, 0]) / s, (R[0, 1] + R[1, 0]) / s, 0.25 * s, (R[1, 2] + R[2, 1]) / s)
    else:
        s = math.sqrt(1.0 + R[2, 2] - R[0, 0] - R[1, 1]) * 2
        q = ((R[1, 0] - R[0, 1]) / s, (R[0, 2] + R[2, 0]) / s, (R[1, 2] + R[2, 1]) / s, 0.25 * s)
    return tuple(float(x) for x in q)


class HandBridge(Node):
    def __init__(self):
        super().__init__("hand_bridge")
        self.declare_parameter("port", "")
        self.declare_parameter("middle_pos", [0.0] * N_SERVOS)
        self.declare_parameter("joint_names", JOINTS)
        self.declare_parameter("sensor_names", SENSORS)
        self.declare_parameter("default_speed", 3.0)
        self.declare_parameter("publish_taxels", True)
        self.declare_parameter("wrist_frame", "hand_wrist")
        self.declare_parameter("original_hand", False)
        self.declare_parameter("rotating_thumb", False)
        self.wrist_frame = self.get_parameter("wrist_frame").value
        rotating = bool(self.get_parameter("rotating_thumb").value)
        self.model = HandModel(original=bool(self.get_parameter("original_hand").value), rotating_thumb=rotating)
        self.middle = list(self.get_parameter("middle_pos").value)
        self.names = list(self.get_parameter("joint_names").value)
        self.default_speed = float(self.get_parameter("default_speed").value)
        self.publish_taxels = bool(self.get_parameter("publish_taxels").value)
        self.sensor_names = list(self.get_parameter("sensor_names").value)
        if len(self.middle) != N_SERVOS or len(self.names) != N_SERVOS:
            raise ValueError("middle_pos and joint_names need 8 entries")
        if len(self.sensor_names) != MAX_SENSORS:
            raise ValueError("sensor_names needs 4 entries (sensors A, B, C, D)")
        self.gens = []                            # generation per sensor in the last data frame (0 = not used)

        self.pub_joints = self.create_publisher(JointState, "/hand/joint_states", 10)
        self.pub_wrench = [self.create_publisher(WrenchStamped, f"/hand/{f}/wrench", 10) for f in self.sensor_names]
        self.pub_taxels = [self.create_publisher(Taxels, f"/hand/{f}/taxels", 10) for f in self.sensor_names]
        self.pub_grip = self.create_publisher(GripState, "/hand/grip_state", 10)
        self.pub_diag = self.create_publisher(DiagnosticArray, "/diagnostics", 10)
        self.tf = TransformBroadcaster(self)
        self.tf_static = StaticTransformBroadcaster(self)
        now = self.stamp()
        self.tf_static.sendTransform([self.transform(now, f"{f}_base", p, R) for f, (R, p) in self.model.bases.items()
                                      if not (rotating and f == "thumb")])

        self.create_subscription(JointTrajectory, "/hand/joint_commands", self.on_joint_commands, 10)
        self.create_service(Grip, "/hand/grip", self.on_grip)
        self.create_service(Trigger, "/hand/release", self.on_release)
        self.create_service(Trigger, "/hand/recalibrate", self.on_recalibrate)
        self.create_service(SetBool, "/hand/torque", self.on_torque)

        port = self.get_parameter("port").value or None
        self.hand = HandClient(port, on_update=self.on_update, rotating_thumb=rotating).start()
        self.get_logger().info(f"hand_bridge: {'simulated hand' if port == 'fake' else port or 'auto-detect Teensy'}")

    # ---------------------------------------------------------------- Teensy -> ROS
    def stamp(self):
        return self.get_clock().now().to_msg()

    def on_update(self, kind, v):
        try:
            if kind == "servo":
                self.publish_joints(v)
            elif kind == "data":
                self.publish_sensors(v)
            elif kind == "grip":
                self.publish_grip(v)
            elif kind == "status":
                self.publish_diag(v)
            elif kind == "text":
                self.get_logger().info(v)
        except Exception as e:                    # never let a bad frame stop the reading thread
            self.get_logger().warn(f"{kind}: {e}")

    def publish_joints(self, v):
        _, _, _, servos = v
        m = JointState()
        m.header.stamp = self.stamp()
        for s in servos[:N_SERVOS]:
            k = s["id"] - 1
            if not (0 <= k < N_SERVOS) or not s["ok"]:
                continue
            m.name.append(self.names[k])
            m.position.append(math.radians(s["pos"] - self.middle[k]))
            m.velocity.append(math.radians(s["speed"]))
            m.effort.append(s["current"] / 1000.0)
        self.pub_joints.publish(m)
        ang = [float("nan")] * N_SERVOS
        for name, pos in zip(m.name, m.position):
            ang[self.names.index(name)] = math.degrees(pos)
        tfs = []
        for f, r in self.model.forward(ang).items():
            tfs.append(self.transform(m.header.stamp, f"{f}_tip", r["tip"], r["R"]))
            tfs.append(self.transform(m.header.stamp, f"{f}_pip", r["pip_point"], None))
            if "rotation" in r:                   # rotating thumb: its base moves
                tfs.append(self.transform(m.header.stamp, f"{f}_base", r["mcp_point"], r["base_R"]))
        if tfs:
            self.tf.sendTransform(tfs)

    def transform(self, stamp, child, p, R):
        """TransformStamped of `child` in the wrist frame: p [mm], R (3 x 3, columns = child axes) or None."""
        t = TransformStamped()
        t.header.stamp = stamp
        t.header.frame_id = self.wrist_frame
        t.child_frame_id = child
        t.transform.translation.x, t.transform.translation.y, t.transform.translation.z = (float(x) / 1000 for x in p)
        q = (1.0, 0.0, 0.0, 0.0) if R is None else quaternion(R)
        t.transform.rotation.w, t.transform.rotation.x, t.transform.rotation.y, t.transform.rotation.z = q
        return t

    def publish_sensors(self, v):
        _, _, sensors = v
        now = self.stamp()
        self.gens = [s["gen"] for s in sensors]
        for k, (finger, s) in enumerate(zip(self.sensor_names, sensors)):
            if not s["gen"]:
                continue
            if s["res_ok"]:
                w = WrenchStamped()
                w.header.stamp = now
                w.header.frame_id = f"{finger}_tip"
                w.wrench.force.x, w.wrench.force.y, w.wrench.force.z = (float(x) for x in s["res"])
                self.pub_wrench[k].publish(w)
            if self.publish_taxels and s["arr_ok"]:
                t = Taxels()
                t.header.stamp = now
                t.header.frame_id = f"{finger}_tip"
                t.fx = [int(x) for x in s["tax"][:, 0]]
                t.fy = [int(x) for x in s["tax"][:, 1]]
                t.fz = [int(x) for x in s["tax"][:, 2]]
                self.pub_taxels[k].publish(t)

    def publish_grip(self, g):
        m = GripState()
        m.header.stamp = self.stamp()
        m.state = int(g["state"])
        m.mode = max(0, int(g["mode"]))
        for key, attr in (("target", "target"), ("force", "force"), ("f_index", "force_index"),
                          ("f_thumb", "force_thumb"), ("iflex", "current"), ("kp", "kp"), ("ki", "ki")):
            x = float(g[key])
            setattr(m, attr, 0.0 if math.isnan(x) else x)
        self.pub_grip.publish(m)

    def publish_diag(self, v):
        vin, pd, cnt = v
        st = DiagnosticStatus(name="hand_bridge: palm board", hardware_id="EnchantingHand")
        used = [k < len(self.gens) and self.gens[k] for k in range(len(cnt))] if self.gens else [True] * len(cnt)
        bad = any((c[1] or c[2]) for c, u in zip(cnt, used) if u)
        st.level = DiagnosticStatus.WARN if bad else DiagnosticStatus.OK
        st.message = "sensor errors" if bad else "OK"
        st.values = [KeyValue(key="VIN_RAW [V]", value=f"{vin:.2f}"),
                     KeyValue(key="USB-C PD", value="OK" if pd == 0 else "none")]
        for k, (c, u) in enumerate(zip(cnt, used)):
            if u:
                name = f"sensor {NAMES[k]} ({self.sensor_names[k]})"
                gen = f"GEN{self.gens[k]} " if k < len(self.gens) else ""
                st.values.append(KeyValue(key=name, value=f"{gen}ok {c[0]} crc_err {c[1]} no_response {c[2]}"))
        a = DiagnosticArray()
        a.header.stamp = self.stamp()
        a.status = [st]
        self.pub_diag.publish(a)

    # ---------------------------------------------------------------- ROS -> Teensy
    def on_joint_commands(self, msg):
        if not msg.points:
            return
        pt = msg.points[-1]
        targets, speeds = [None] * N_SERVOS, [0] * N_SERVOS
        for i, name in enumerate(msg.joint_names):
            if name not in self.names or i >= len(pt.positions):
                continue
            k = self.names.index(name)
            targets[k] = math.degrees(pt.positions[i])
            v = abs(pt.velocities[i]) if i < len(pt.velocities) and pt.velocities[i] else self.default_speed
            speeds[k] = math.degrees(v)
        self.hand.move(targets, speeds)

    def on_grip(self, req, res):
        ok = self.hand.start_grip(int(req.mode), float(req.target),
                                  float(req.kp) if req.kp > 0 else None, float(req.ki) if req.ki > 0 else None)
        res.success = bool(ok)
        res.message = "sent" if ok else "Teensy not connected"
        return res

    def _trigger(self, ok, res):
        res.success = bool(ok)
        res.message = "sent" if ok else "Teensy not connected"
        return res

    def on_release(self, req, res):
        return self._trigger(self.hand.release(), res)

    def on_recalibrate(self, req, res):
        return self._trigger(self.hand.recalibrate(), res)

    def on_torque(self, req, res):
        return self._trigger(self.hand.torque([bool(req.data)] * N_SERVOS), res)

    def destroy_node(self):
        self.hand.close()
        super().destroy_node()


def main(args=None):
    rclpy.init(args=args)
    node = HandBridge()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == "__main__":
    main()
