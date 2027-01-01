"""PC viewer of the EnchantingHand palm board (Teensy 4.0): Paxini PX6AX GEN4 / GEN3 tactile sensors
(DP-S2015-Elite), servos, grip control and the hand in 3D. It shows the panels for the data the sketch sends.

Talks to software/sample1_paxini_test: sends 'B' to switch it to the binary stream,
then shows for each sensor (A, B; C and D on the palm board v0.7, up to 4 sensors)
  - the taxel map (85 on GEN4, 52 on GEN3; top view, colour = taxel Fz, line = taxel Fx/Fy)
  - the resultant force Fx/Fy/Fz in N and its last 10 s
and can re-calibrate the sensors and record everything to CSV.

With software/sample5_finger_monitor (finger test + sensors + servo feedback) it also shows the two
servos of the finger under test: position and goal [deg from centre], load [%] and current, and logs them in
the same CSV row as the sensor frame of the same cycle. "Finger start/stop" runs the finger test.

With software/sample4_ah_demo (whole-hand demo) it shows the 8 servos and the 3D hand; the sensor panels are hidden.

With software/sample8_grip_control (HLS3606M, grip-force PI control) it also shows the grip force and
its target, the current commands, Grip / Release buttons and the target force and PI gains, and logs them too.
    python hand_viewer.py --demo grip          # simulated grip_control
pinch_control.ino (index-thumb pinch) sends the same frames with 4 servos, the |F| of both fingertips and the
fingertip / PIP positions of the index and the thumb (each in its own finger frame), shown as a side view.
    python hand_viewer.py --demo pinch         # simulated pinch_control
With software/sample7_hand_firmware (8 servos, grip and pinch on command) it shows all of the above.
    python hand_viewer.py --demo hand          # simulated hand_firmware
    python hand_viewer.py --ros                # ROS 2: data from the hand_bridge node (ros_source.py)
"3D hand" (shown when servo data arrives) opens a 3D view of the fingers in the wrist frame (hand_model.py):
the fingertip positions and directions computed from the servo angles (IDs 1-2 index ... 7-8 thumb).
    python hand_viewer.py --demo hand --hand3d --middle-pos 0,0,0,0,0,0,0,0

    python hand_viewer.py                      # Teensy auto-detect
    python hand_viewer.py --port COM5
    python hand_viewer.py --rotating-thumb     # the hand has the rotating thumb (3D hand)
    python hand_viewer.py --demo sensor        # no hardware: simulated paxini_test (sensors only)
    python hand_viewer.py --demo               # simulated finger_monitor, 4 GEN4 sensors
    python hand_viewer.py --demo --gen 4,4,3,0 # GEN4 on A and B, GEN3 on C, nothing on D
    python hand_viewer.py --taxels "<bundle>/PX6AX-GEN4-DP-S2015-Elite.xlsx"

The stream tells which sensors are used and their generation (GEN4 or GEN3, may be mixed; the sketch's
SENSOR_GEN setting decides); a panel is shown for each sensor in use.
The taxel positions come from Paxini's product bundle (Coordinates of Taxels); copy that xlsx next to this
script or pass it with --taxels (once per generation, e.g. --taxels gen4.xlsx --taxels gen3.xlsx). Without
it, or if its taxel count does not match the sensor, the taxels are drawn on a plain grid in index order.
"""
import argparse
import csv
import importlib.util
import math
import queue
import sys
import threading
import time
from pathlib import Path

import numpy as np
import pyqtgraph as pg
import serial
import serial.tools.list_ports
from pyqtgraph.Qt import QtCore, QtWidgets

HERE = Path(__file__).resolve().parent
# shared modules (protocol, simulator, finger kinematics): ../handlib
sys.path.insert(0, str(HERE.parent / "handlib"))
from hand_protocol import (GEN_TAXELS, TEENSY_VID, NAMES, CURRENT_MA, PHASES,  # noqa: E402
                           GRIP_STATES, TIP_KEYS, SerialLink, find_teensy, decode_data_frame,
                           decode_status, decode_servo, decode_grip)
from hand_sim import DemoSource, GripDemo, PinchDemo, FakeHand  # noqa: E402

GRIP_CSV = ("target_N", "force_N", "iflex_mA", "i1_mA", "i2_mA", "flex_deg", "abd_deg", "kp", "ki",
            "f_index_N", "f_thumb_N") + tuple(k + "_mm" for k in TIP_KEYS[:6])
GRIP_KEYS = ("target", "force", "iflex", "i1", "i2", "flex", "abd", "kp", "ki", "f_index", "f_thumb") + TIP_KEYS[:6]
N_SERVO_CSV = 8                  # servo column groups in the CSV (finger_monitor / grip_control use 2)

SERVO_CSV = ("ok", "torque", "goal_deg", "pos_deg", "speed_dps", "load_pct", "current_mA", "volt_V", "temp_C")


# ---------------------------------------------------------------- sources
class SerialSource(SerialLink):
    """The Teensy over USB serial (hand_protocol.SerialLink): frames go into the viewer's queue."""

    def __init__(self, port, q):
        super().__init__(port, on_frame=q.put)


class NoServo:
    """Queue front end for --demo sensor: drops the simulated servo frames."""

    def __init__(self, q):
        self.q = q

    def put(self, item):
        if item[0] != 4:
            self.q.put(item)


# ---------------------------------------------------------------- GUI
# in the Paxini product bundle: "Coordinates of Taxels" (the GEN3 file name is assumed to follow the GEN4 one)
TAXEL_FILES = {4: "PX6AX-GEN4-DP-S2015-Elite.xlsx", 3: "PX6AX-GEN3-DP-S2015-Elite.xlsx"}


def read_taxel_xlsx(path):
    """Read the X/Y/Z columns of the Paxini taxel table (first sheet) without needing openpyxl."""
    import re
    import zipfile
    z = zipfile.ZipFile(path)
    shared = []
    if "xl/sharedStrings.xml" in z.namelist():
        shared = re.findall(r"<t[^>]*>([^<]*)</t>", z.read("xl/sharedStrings.xml").decode("utf-8"))
    rows = []
    for row in re.findall(r"<row[^>]*>(.*?)</row>", z.read("xl/worksheets/sheet1.xml").decode("utf-8"), re.S):
        cells = {}
        for col, attrs, val in re.findall(r'<c r="([A-Z]+)\d+"([^>]*)>(?:<f>.*?</f>)?<v>([^<]*)</v>', row):
            cells[col] = shared[int(val)] if 't="s"' in attrs else val
        rows.append(cells)
    head = {v.strip().upper(): k for k, v in rows[0].items()}
    return np.array([[float(r[head[a]]) for a in "XYZ"] for r in rows[1:] if head["X"] in r])


def read_taxel_file(c):
    return read_taxel_xlsx(c) if c.suffix.lower() == ".xlsx" else np.loadtxt(c, delimiter=",", skiprows=1)[:, 1:4]


def load_taxels(gen, paths=()):
    """Taxel positions [mm] in array order for a GEN4 / GEN3 sensor, and a note on where they came from.
    The coordinates are Paxini's data and are not redistributed here: pass the bundle's xlsx with --taxels or
    copy it next to this script. paths: files given with --taxels; the one with the right taxel count is used.
    Without a matching table a plain grid is shown."""
    n_tax = GEN_TAXELS[gen]
    name = TAXEL_FILES[gen]
    note = None
    for c in [Path(x) for x in paths] + [HERE / name, Path.cwd() / name]:
        if not c.exists():
            continue
        try:
            xyz = read_taxel_file(c)
        except (OSError, ValueError, KeyError, IndexError) as e:
            note = note or f"GEN{gen}: cannot read {c} ({e})"
            continue
        if len(xyz) == n_tax:
            return xyz, f"GEN{gen}, {c}"
        note = note or f"GEN{gen}: {c} has {len(xyz)} taxels, not {n_tax}"
    note = (note + " -> plain grid in index order") if note else \
        f"GEN{gen}: {name} not found -> plain grid in index order (use --taxels <path>)"
    cols = 9 if n_tax > 60 else 7      # fallback grid, NOT the real layout
    i = np.arange(n_tax)
    return np.column_stack([(i % cols - cols // 2) * 1.8, (i // cols) * 2.0, np.zeros(n_tax)]), note


class SensorPanel(QtWidgets.QWidget):
    HIST = 10.0  # seconds

    def __init__(self, name, xyz, gen):
        super().__init__()
        self.name = name
        self.gen = gen
        lay = QtWidgets.QVBoxLayout(self)
        lay.setContentsMargins(4, 4, 4, 4)
        self.title = QtWidgets.QLabel()
        self.title.setStyleSheet("font-size: 15px; font-weight: bold;")
        lay.addWidget(self.title)

        self.map = pg.PlotWidget()
        self.map.setAspectLocked(True)
        self.map.invertX(False)
        self.map.setLabel("bottom", "x [mm]")
        self.map.setLabel("left", "y [mm]  (fingertip ->)")
        self.map.showGrid(x=True, y=True, alpha=0.2)
        self.cmap = pg.colormap.get("inferno")
        self.scatter = pg.ScatterPlotItem(size=14, pen=pg.mkPen(80, 80, 80))
        self.map.addItem(self.scatter)
        self.arrows = pg.PlotDataItem(pen=pg.mkPen(0, 200, 255, width=2), connect="pairs")
        self.map.addItem(self.arrows)
        self.resArrow = pg.PlotDataItem(pen=pg.mkPen(50, 255, 50, width=4))
        self.map.addItem(self.resArrow)
        self.labels = []
        self.numbers = False
        self.set_layout(xyz)
        self.map.setXRange(-9, 9)
        self.map.setYRange(-4, 20)
        lay.addWidget(self.map, 3)

        self.plot = pg.PlotWidget()
        self.plot.setLabel("left", "resultant [N]")
        self.plot.setLabel("bottom", "time [s]")
        self.plot.addLegend(offset=(5, 5))
        self.plot.showGrid(x=True, y=True, alpha=0.2)
        self.curves = [self.plot.plot(pen=pg.mkPen(c, width=2), name=n)
                       for c, n in zip(("r", "g", (80, 160, 255)), ("Fx", "Fy", "Fz"))]
        lay.addWidget(self.plot, 2)
        self.t, self.f = [], []
        self.set_title(None, False)

    def set_layout(self, xyz, gen=None):
        self.gen = gen or self.gen
        self.xy = xyz[:, :2]
        self.last = None
        self.scatter.setData(pos=self.xy, size=14, pen=pg.mkPen(80, 80, 80))
        self.arrows.setData([], [])
        for t in self.labels:
            self.map.removeItem(t)
        self.labels = []
        for i, (x, y) in enumerate(self.xy):
            t = pg.TextItem(str(i + 1), color=(150, 150, 150), anchor=(0.5, 1.6))
            t.setPos(x, y)
            t.setVisible(self.numbers)
            self.map.addItem(t)
            self.labels.append(t)

    def show_numbers(self, on):
        self.numbers = on
        for t in self.labels:
            t.setVisible(on)

    def set_title(self, res, ok):
        name = f"{self.name} (GEN{self.gen})"
        if res is None or not ok:
            self.title.setText(f"Sensor {name}:  ---  (no data)")
            self.title.setStyleSheet("font-size: 15px; font-weight: bold; color: #e66;")
        else:
            self.title.setText(f"Sensor {name}:  Fx {res[0]:+5.2f}  Fy {res[1]:+5.2f}  Fz {res[2]:+5.2f} N")
            self.title.setStyleSheet("font-size: 15px; font-weight: bold;")

    def add(self, t, s):
        self.set_title(s["res"], s["res_ok"])
        if s["res_ok"]:
            self.t.append(t)
            self.f.append(s["res"])
        while self.t and self.t[0] < t - self.HIST:
            self.t.pop(0)
            self.f.pop(0)
        self.last = s

    def redraw(self, arrow_gain):
        if self.t:
            f = np.array(self.f)
            tt = np.array(self.t) - self.t[-1]
            for j in range(3):
                self.curves[j].setData(tt, f[:, j])
        s = getattr(self, "last", None)
        if s is None:
            return
        if s["arr_ok"]:
            tax = s["tax"]
            fz = tax[:, 2]
            cols = self.cmap.map(np.clip(fz / 255.0, 0, 1), mode="qcolor")
            self.scatter.setData(pos=self.xy, size=10 + 14 * np.clip(fz / 255.0, 0, 1) ** 0.5,
                                 brush=cols, pen=pg.mkPen(80, 80, 80))
            seg = np.empty((2 * len(self.xy), 2))
            seg[0::2] = self.xy
            seg[1::2] = self.xy + tax[:, :2] * arrow_gain
            self.arrows.setData(seg[:, 0], seg[:, 1])
        else:
            self.scatter.setData(pos=self.xy, size=10, brush=pg.mkBrush(60, 30, 30), pen=pg.mkPen(150, 50, 50))
            self.arrows.setData([], [])
        if s["res_ok"]:
            c = self.xy.mean(0)
            self.resArrow.setData([c[0], c[0] + s["res"][0]], [c[1], c[1] + s["res"][1]])


class ServoPanel(QtWidgets.QWidget):
    """Finger servos (finger_monitor): angle and goal, load, current over the last HIST seconds."""
    HIST = 10.0
    COLORS = ((255, 170, 60), (90, 200, 255), (120, 220, 120), (230, 110, 200),
              (255, 235, 90), (130, 130, 255), (20, 190, 160), (255, 110, 100))

    def __init__(self):
        super().__init__()
        lay = QtWidgets.QVBoxLayout(self)
        lay.setContentsMargins(4, 0, 4, 0)
        self.title = QtWidgets.QLabel("Servos: no data")
        self.title.setStyleSheet("font-size: 13px; font-weight: bold;")
        self.title.setWordWrap(True)                # 8 servos do not fit on one line
        self.title.setSizePolicy(QtWidgets.QSizePolicy.Policy.Ignored, QtWidgets.QSizePolicy.Policy.Preferred)
        lay.addWidget(self.title)
        h = QtWidgets.QHBoxLayout()
        lay.addLayout(h)
        self.plots, self.curves = [], []
        for label in ("angle [deg]  (dashed = goal)", "load [%]", f"current [mA]  (x{CURRENT_MA} / LSB)"):
            w = pg.PlotWidget()
            w.setLabel("left", label)
            w.setLabel("bottom", "time [s]")
            w.showGrid(x=True, y=True, alpha=0.2)
            w.addLegend(offset=(5, 5), colCount=4)  # 8 servos: two short rows
            w.setMinimumHeight(60)
            h.addWidget(w)
            self.plots.append(w)
        self.plots[1].setXLink(self.plots[0])
        self.plots[2].setXLink(self.plots[0])
        self.ids = None
        self.grip_mode = False       # set by Main when grip_control frames arrive (phase = grip state)
        self.t, self.rows = [], []

    def setup_curves(self, ids):
        self.ids = ids
        for w in self.plots:
            w.clear()
        self.curves = []
        for k, sid in enumerate(ids):
            c = self.COLORS[k % len(self.COLORS)]
            self.curves.append(dict(
                pos=self.plots[0].plot(pen=pg.mkPen(c, width=2), name=f"ID{sid}"),
                goal=self.plots[0].plot(pen=pg.mkPen(c, width=1, style=QtCore.Qt.PenStyle.DashLine)),
                load=self.plots[1].plot(pen=pg.mkPen(c, width=2), name=f"ID{sid}"),
                cur=self.plots[2].plot(pen=pg.mkPen(c, width=2), name=f"ID{sid}")))
        self.t, self.rows = [], []

    def add(self, t, phase, servos):
        ids = [s["id"] for s in servos]
        if ids != self.ids:
            self.setup_curves(ids)
        self.t.append(t)
        self.rows.append([[s["pos"], s["goal"], s["load"], s["current"]] if s["ok"] else [np.nan] * 4
                          for s in servos])
        while self.t and self.t[0] < t - self.HIST:
            self.t.pop(0)
            self.rows.pop(0)
        names = GRIP_STATES if self.grip_mode else PHASES
        txt = [f"Servos ({names[phase] if phase < len(names) else phase}):"]
        for s in servos:
            if s["ok"]:
                txt.append(f"ID{s['id']} {s['pos']:+6.1f} deg  load {s['load']:+5.1f} %  "
                           f"{s['current']:5.0f} mA  {s['volt']:.1f} V  {s['temp']} C"
                           + ("" if s["torque"] else "  (torque off)"))
            else:
                txt.append(f"ID{s['id']} no reply")
        self.title.setText("     ".join(txt))

    def redraw(self):
        if not self.t:
            return
        tt = np.array(self.t) - self.t[-1]
        a = np.array(self.rows, float)          # time x servo x (pos, goal, load, cur)
        for k, c in enumerate(self.curves):
            c["pos"].setData(tt, a[:, k, 0], connect="finite")
            c["goal"].setData(tt, a[:, k, 1], connect="finite")
            c["load"].setData(tt, a[:, k, 2], connect="finite")
            c["cur"].setData(tt, a[:, k, 3], connect="finite")


class GripPanel(QtWidgets.QWidget):
    """grip_control: force vs target, current commands, Grip / Release and the controller settings."""
    HIST = 10.0

    def __init__(self, send):
        super().__init__()
        self.send = send
        lay = QtWidgets.QVBoxLayout(self)
        lay.setContentsMargins(4, 0, 4, 0)
        bar = QtWidgets.QHBoxLayout()
        lay.addLayout(bar)
        self.title = QtWidgets.QLabel("Grip: no data")
        self.title.setStyleSheet("font-size: 14px; font-weight: bold;")
        bar.addWidget(self.title)
        bar.addStretch()
        b = QtWidgets.QPushButton("Grip")
        b.setToolTip("close slowly, then hold the target force (current mode)")
        b.clicked.connect(lambda: self.send(b"g"))
        bar.addWidget(b)
        b = QtWidgets.QPushButton("Release")
        b.clicked.connect(lambda: self.send(b"r"))
        bar.addWidget(b)
        self.spins = {}
        for key, label, lo, hi, step, dec in (("F", "target [N]", 0, 6.4, 0.1, 2), ("P", "Kp [mA/N]", 0, 2000, 10, 1),
                                              ("I", "Ki [mA/N/s]", 0, 5000, 50, 1)):
            bar.addWidget(QtWidgets.QLabel(label))
            sp = QtWidgets.QDoubleSpinBox()
            sp.setRange(lo, hi)
            sp.setSingleStep(step)
            sp.setDecimals(dec)
            sp.setKeyboardTracking(False)
            sp.valueChanged.connect(lambda v, k=key: self.send(f"{k}{v:g}\n".encode()))
            bar.addWidget(sp)
            self.spins[key] = sp
        h = QtWidgets.QHBoxLayout()
        lay.addLayout(h)
        self.fplot = pg.PlotWidget()
        self.fplot.setLabel("left", "grip force [N]  (dashed = target)")
        self.iplot = pg.PlotWidget()
        self.iplot.setLabel("left", "current command [mA]")
        for w in (self.fplot, self.iplot):
            w.setLabel("bottom", "time [s]")
            w.showGrid(x=True, y=True, alpha=0.2)
            w.addLegend(offset=(5, 5))
            h.addWidget(w)
        self.iplot.setXLink(self.fplot)
        self.kplot = pg.PlotWidget()               # fingertip side view (pinch_control)
        self.kplot.setAspectLocked(True)
        self.kplot.setLabel("bottom", "y [mm]  (along the straight finger)")
        self.kplot.setLabel("left", "z [mm]  (back of the hand +)")
        self.kplot.showGrid(x=True, y=True, alpha=0.2)
        self.kplot.addLegend(offset=(5, 5))
        self.kplot.setXRange(-30, 95)
        self.kplot.setYRange(-85, 35)
        self.kplot.setVisible(False)
        h.addWidget(self.kplot)
        self.kfinger = {}
        for name, col in (("index", (255, 170, 60)), ("thumb", (120, 220, 120))):
            trail = self.kplot.plot(pen=pg.mkPen(col + (90,), width=1))
            line = self.kplot.plot(pen=pg.mkPen(col, width=4), symbol="o", symbolSize=7, symbolBrush=col,
                                   name=f"{name} (own finger frame)")
            self.kfinger[name] = (line, trail, [])
        self.cf = self.fplot.plot(pen=pg.mkPen((80, 160, 255), width=2), name="force")
        self.ct = self.fplot.plot(pen=pg.mkPen((230, 230, 230), width=1, style=QtCore.Qt.PenStyle.DashLine), name="target")
        self.cfi = self.fplot.plot(pen=pg.mkPen((255, 170, 60), width=1), name="index |F|")
        self.cft = self.fplot.plot(pen=pg.mkPen((120, 220, 120), width=1), name="thumb |F|")
        self.ci = [self.iplot.plot(pen=pg.mkPen(c, width=w), name=n)
                   for c, w, n in (((240, 240, 240), 2, "PI output"), ((255, 170, 60), 1, "servo 1"),
                                   ((90, 200, 255), 1, "servo 2"))]
        self.t, self.rows = [], []
        self.synced = False

    def add(self, t, g):
        if not self.synced:                       # show the sketch's settings once, without sending them back
            self.synced = True
            for key, val in (("F", g["target"]), ("P", g["kp"]), ("I", g["ki"])):
                sp = self.spins[key]
                sp.blockSignals(True)
                sp.setValue(val)
                sp.blockSignals(False)
        self.t.append(t)
        self.rows.append([g["force"], g["target"], g["iflex"], g["i1"], g["i2"], g["f_index"], g["f_thumb"]])
        while self.t and self.t[0] < t - self.HIST:
            self.t.pop(0)
            self.rows.pop(0)
        st = GRIP_STATES[g["state"]] if g["state"] < len(GRIP_STATES) else g["state"]
        pinch = "" if math.isnan(g["f_index"]) else f"  (index {g['f_index']:4.2f}, thumb {g['f_thumb']:4.2f})"
        self.last_grip = g
        for name in ("index", "thumb"):
            tip = np.array([g[f"tip_{name}_{a}"] for a in "xyz"])
            if not np.isnan(tip).any():
                trail = self.kfinger[name][2]
                trail.append(tip)
                del trail[:-170]                    # about 2 s
        if not math.isnan(g["tip_index_y"]) and not self.kplot.isVisible():
            self.kplot.setVisible(True)
        self.title.setText(f"Grip ({st}):  force {g['force']:5.2f} / {g['target']:4.2f} N{pinch}   PI {g['iflex']:5.0f} mA   "
                           f"flexion {g['flex']:+6.1f} deg   sideways {g['abd']:+5.1f} deg")

    def redraw(self):
        if not self.t:
            return
        tt = np.array(self.t) - self.t[-1]
        a = np.array(self.rows, float)
        self.cf.setData(tt, a[:, 0])
        self.ct.setData(tt, a[:, 1])
        for k in range(3):
            self.ci[k].setData(tt, a[:, 2 + k])
        self.cfi.setData(tt, a[:, 5], connect="finite")
        self.cft.setData(tt, a[:, 6], connect="finite")
        g = getattr(self, "last_grip", None)
        if g is not None and self.kplot.isVisible():
            txt = []
            for name in ("index", "thumb"):
                line, trail, pts = self.kfinger[name]
                tip = [g[f"tip_{name}_{a}"] for a in "xyz"]
                pip = [g[f"pip_{name}_{a}"] for a in "xyz"]
                if math.isnan(tip[1]):
                    line.setData([], []); continue
                line.setData([0, pip[1], tip[1]], [0, pip[2], tip[2]])      # MCP -> PIP -> fingertip (y, z)
                if pts:
                    tr = np.array(pts)
                    trail.setData(tr[:, 1], tr[:, 2])
                txt.append(f"{name} tip {tip[0]:+5.1f} {tip[1]:+5.1f} {tip[2]:+5.1f}")
            self.kplot.setTitle("   ".join(txt) + "  mm (x y z)", size="9pt")


class Hand3DWindow(QtWidgets.QWidget):
    """3D view of the hand in the wrist frame (hand_model.py): the four fingers from the servo angles, and for each
    fingertip its position and orientation (x red, y = pointing direction green, z = nail side blue)."""
    COLORS = {"index": (1.0, 0.55, 0.1, 1), "middle": (0.3, 0.8, 0.3, 1), "ring": (0.35, 0.6, 1.0, 1),
              "thumb": (0.9, 0.35, 0.9, 1)}

    def __init__(self, original=False, rotating_thumb=False):
        super().__init__()
        import pyqtgraph.opengl as gl       # needs PyOpenGL; imported only when the window is opened
        from hand_model import HandModel, FINGERS
        self.gl, self.fingers = gl, FINGERS
        self.model = HandModel(original=original, rotating_thumb=rotating_thumb)
        self.setWindowTitle("Hand 3D (wrist frame, mm)" + ("  original AmazingHand" if original else "")
                            + ("  rotating thumb" if rotating_thumb else ""))
        self.resize(1000, 700)
        h = QtWidgets.QHBoxLayout(self)
        self.view = gl.GLViewWidget()
        self.view.setBackgroundColor((20, 20, 24))
        self.view.opts["center"] = pg.Vector(10, 90, -20)
        self.view.setCameraPosition(distance=320, elevation=20, azimuth=-60)
        h.addWidget(self.view, 3)
        self.table = QtWidgets.QLabel()
        self.table.setTextFormat(QtCore.Qt.TextFormat.PlainText)
        self.table.setStyleSheet("font-family: Consolas, monospace; font-size: 12px;")
        self.table.setAlignment(QtCore.Qt.AlignmentFlag.AlignTop)
        self.table.setMinimumWidth(330)
        h.addWidget(self.table, 1)

        grid = gl.GLGridItem()
        grid.setSize(300, 300)
        grid.setSpacing(20, 20)
        grid.translate(10, 90, -130)
        grid.setColor((80, 80, 80, 120))
        self.view.addItem(grid)
        self._triad(np.eye(3), np.zeros(3), 40, 3, "wrist")
        # palm outline through the MCPs (fixed)
        b = {f: self.model.bases[f][1] for f in FINGERS}
        thumb = b["thumb"]
        if rotating_thumb:                        # the thumb's base moves: draw its rotation axis instead
            from rotating_thumb import AXIS, AXIS_POINT
            thumb = AXIS_POINT - self.model.wrist
            ends = np.array([thumb - 35 * AXIS, thumb + 15 * AXIS])
            self.view.addItem(gl.GLLinePlotItem(pos=ends, color=self.COLORS["thumb"][:3] + (0.5,), width=2,
                                                antialias=True))
        palm = np.array([[0, 0, 0], b["index"], b["middle"], b["ring"], [b["ring"][0], 0, 0], [0, 0, 0], thumb,
                         b["index"]])
        self.view.addItem(gl.GLLinePlotItem(pos=palm, color=(0.7, 0.7, 0.7, 0.6), width=1.5, antialias=True))
        self.items = {}
        for f in FINGERS:
            c = self.COLORS[f]
            line = gl.GLLinePlotItem(pos=np.zeros((3, 3)), color=c, width=4, antialias=True)
            joints = gl.GLScatterPlotItem(pos=np.zeros((3, 3)), color=c, size=9)
            axes = [gl.GLLinePlotItem(pos=np.zeros((2, 3)), color=ac, width=3, antialias=True)
                    for ac in ((1, 0.2, 0.2, 1), (0.2, 1, 0.2, 1), (0.3, 0.5, 1, 1))]
            label = gl.GLTextItem(pos=b[f], text=f, color=pg.mkColor(*[int(255 * x) for x in c]))
            for it in (line, joints, *axes, label):
                it.setVisible(False)
                self.view.addItem(it)
            self.items[f] = (line, joints, axes, label)
        self.table.setText("waiting for servo data\n(IDs 1-2 index, 3-4 middle,\n 5-6 ring, 7-8 thumb)")

    def _triad(self, R, p, length, width, text):
        gl = self.gl
        for k, c in enumerate(((1, 0.2, 0.2, 1), (0.2, 1, 0.2, 1), (0.3, 0.5, 1, 1))):
            self.view.addItem(gl.GLLinePlotItem(pos=np.array([p, p + length * R[:, k]]), color=c, width=width,
                                                antialias=True))
            self.view.addItem(gl.GLTextItem(pos=p + (length + 4) * R[:, k], text="xyz"[k],
                                            color=pg.mkColor(*[int(255 * x) for x in c])))
        self.view.addItem(gl.GLTextItem(pos=p + np.array([-12.0, -12.0, 0.0]), text=text, color=pg.mkColor(200, 200, 200)))

    def update_angles(self, angles):
        """angles: 8 servo angles [deg from MiddlePos] (nan = no data)."""
        poses = self.model.forward(angles)
        lines = ["wrist frame [mm]:", " x index -> ring, y -> fingertips,", " z back of the hand", ""]
        for f in self.fingers:
            line, joints, axes, label = self.items[f]
            r = poses.get(f)
            for it in (line, joints, *axes, label):
                it.setVisible(r is not None)
            if r is None:
                lines += [f"{f}: no servo data", ""]
                continue
            pts = np.array([r["mcp_point"], r["pip_point"], r["tip"]])
            third = f"rot {r['rotation']:5.1f}" if "rotation" in r else f"abd {r['abd']:+5.1f}"
            line.setData(pos=pts)
            joints.setData(pos=pts)
            for k in range(3):
                axes[k].setData(pos=np.array([r["tip"], r["tip"] + 18 * r["R"][:, k]]))
            label.setData(pos=r["tip"] + 8 * r["R"][:, 1])
            t, d, n = r["tip"], r["R"][:, 1], -r["R"][:, 2]
            lines += [f"{f}{'  (on stop)' if r['at_stop'] else ''}",
                      f"  tip       {t[0]:+7.1f} {t[1]:+7.1f} {t[2]:+7.1f}",
                      f"  direction {d[0]:+7.3f} {d[1]:+7.3f} {d[2]:+7.3f}",
                      f"  pad normal{n[0]:+7.3f} {n[1]:+7.3f} {n[2]:+7.3f}",
                      f"  MCP {r['mcp']:5.1f}  PIP {r['pip']:5.1f}  {third} deg", ""]
        self.table.setText("\n".join(lines))


class Main(QtWidgets.QMainWindow):
    def __init__(self, args):
        super().__init__()
        self.setWindowTitle("EnchantingHand viewer")
        self.resize(1250, 850)
        self.taxel_paths = args.taxels or []
        self.layouts = {}            # generation -> taxel positions
        self.demo_gens = args.gen
        self.gens = None             # generation per sensor in the stream (0 = not used); None = no data yet
        self.early = []              # messages before the log widget exists
        self.q = queue.Queue()
        self.src = None
        self.rec = None
        self.frames, self.rate, self.t_rate = 0, 0.0, time.perf_counter()
        self.last_seq, self.lost = None, 0
        self.parse_bad = 0
        self.servo = None            # last servo frame (seq, t_us, phase, servos)
        self.servo_only = 0          # servo frames since the last data frame (ah_demo sends no sensor data)
        self.grip = None             # last grip frame (grip_control)
        self.demo_kind = args.demo or "finger"
        self.middle_pos = args.middle_pos   # MiddlePos of servos 1-8 (the sketch's values) for the 3D view
        self.original = args.original
        self.rotating_thumb = args.rotating_thumb
        self.hand3d = None

        w = QtWidgets.QWidget()
        self.setCentralWidget(w)
        v = QtWidgets.QVBoxLayout(w)
        bar = QtWidgets.QHBoxLayout()
        v.addLayout(bar)
        self.portBox = QtWidgets.QComboBox()
        self.portBox.setMinimumWidth(260)
        bar.addWidget(QtWidgets.QLabel("Port"))
        bar.addWidget(self.portBox)
        b = QtWidgets.QPushButton("Refresh")
        b.clicked.connect(self.refresh_ports)
        bar.addWidget(b)
        self.connBtn = QtWidgets.QPushButton("Connect")
        self.connBtn.clicked.connect(self.toggle_connect)
        bar.addWidget(self.connBtn)
        bar.addSpacing(20)
        b = QtWidgets.QPushButton("Recalibrate (zero)")
        b.setToolTip("Nothing may touch the sensors while this runs (~1 s)")
        b.clicked.connect(lambda: self.send(b"c"))
        bar.addWidget(b)
        self.fingerBtn = QtWidgets.QPushButton("Finger start/stop")
        self.fingerBtn.setToolTip("finger_monitor / ah_demo: run / stop the motion (stop = torque off)")
        self.fingerBtn.clicked.connect(lambda: self.send(b"m"))
        self.fingerBtn.setVisible(False)
        bar.addWidget(self.fingerBtn)
        self.hand3dBtn = QtWidgets.QPushButton("3D hand")
        self.hand3dBtn.setToolTip("3D view of the fingers and fingertip poses in the wrist frame (from the servo angles)")
        self.hand3dBtn.clicked.connect(self.show_hand3d)
        self.hand3dBtn.setVisible(False)
        bar.addWidget(self.hand3dBtn)
        self.recBtn = QtWidgets.QPushButton("Record CSV")
        self.recBtn.setCheckable(True)
        self.recBtn.toggled.connect(self.toggle_rec)
        bar.addWidget(self.recBtn)
        self.pauseBtn = QtWidgets.QPushButton("Freeze view")
        self.pauseBtn.setCheckable(True)
        bar.addWidget(self.pauseBtn)
        self.numBox = QtWidgets.QCheckBox("taxel numbers")
        self.numBox.toggled.connect(lambda on: [p.show_numbers(on) for p in self.panels])
        bar.addWidget(self.numBox)
        bar.addWidget(QtWidgets.QLabel("shear gain"))
        self.gain = QtWidgets.QDoubleSpinBox()
        self.gain.setRange(0.0, 2.0)
        self.gain.setSingleStep(0.05)
        self.gain.setValue(0.15)
        bar.addWidget(self.gain)
        bar.addStretch()

        # sensors / servos / grip in a splitter: fixed proportions, the borders can be dragged
        self.split = QtWidgets.QSplitter(QtCore.Qt.Orientation.Vertical)
        v.addWidget(self.split, 1)
        top = QtWidgets.QWidget()
        h = QtWidgets.QHBoxLayout(top)
        h.setContentsMargins(0, 0, 0, 0)
        g0 = next((g for g in args.gen if g), 4)
        self.panels = [SensorPanel(n, self.layout(g0), g0) for n in NAMES]
        for k, p in enumerate(self.panels):
            h.addWidget(p)
            p.setVisible(k < 2)                    # until the stream says which sensors are used
        self.split.addWidget(top)
        self.servoPanel = ServoPanel()
        self.servoPanel.setVisible(False)          # shown when the sketch sends servo frames
        self.split.addWidget(self.servoPanel)
        self.gripPanel = GripPanel(self.send)
        self.gripPanel.setVisible(False)           # shown when the sketch sends grip frames (grip_control)
        self.split.addWidget(self.gripPanel)
        self.log = QtWidgets.QPlainTextEdit()
        self.log.setReadOnly(True)
        self.log.setMaximumHeight(90)
        v.addWidget(self.log)
        for line in self.early:
            self.log.appendPlainText(line)
        self.status = QtWidgets.QLabel()
        self.statusBar().addWidget(self.status)
        self.power = "power: ?"
        self.counters = ""

        self.refresh_ports()
        if getattr(args, "ros", False):
            i = self.portBox.findData("ros")
            if i < 0:
                self.msg("ROS 2 not found: source the ROS 2 setup and the enchanting_hand workspace first")
            else:
                self.portBox.setCurrentIndex(i)
                self.toggle_connect()
        elif args.demo:
            self.portBox.setCurrentIndex(self.portBox.findData("demo"))
            self.toggle_connect()
        elif args.port:
            i = self.portBox.findData(args.port)
            if i < 0:                                  # not in the list: try it anyway
                self.portBox.addItem(args.port, args.port)
                i = self.portBox.count() - 1
            self.portBox.setCurrentIndex(i)
            self.toggle_connect()
        elif find_teensy():
            self.toggle_connect()

        self.timer = QtCore.QTimer()
        self.timer.timeout.connect(self.tick)
        self.timer.start(30)

    # ---- connection
    def refresh_ports(self):
        self.portBox.clear()
        teensy = find_teensy()
        for p in serial.tools.list_ports.comports():
            tag = "  [Teensy]" if p.vid == TEENSY_VID else ""
            self.portBox.addItem(f"{p.device}  {p.description}{tag}", p.device)
        self.portBox.addItem("demo (no hardware)", "demo")
        if importlib.util.find_spec("rclpy") is not None:
            self.portBox.addItem("ROS 2 (hand_bridge node)", "ros")
        if teensy:
            self.portBox.setCurrentIndex(self.portBox.findData(teensy))

    def toggle_connect(self):
        if self.src:
            self.src.close()
            self.src = None
            self.connBtn.setText("Connect")
            self.msg("disconnected")
            return
        port = self.portBox.currentData() or self.portBox.currentText().split()[0]
        try:
            if port == "ros":
                from ros_source import RosSource
                self.src = RosSource(self.q, self.rotating_thumb)
            elif port == "demo":
                gens = (self.demo_gens * 4)[:4] if len(self.demo_gens) == 1 else self.demo_gens
                layouts = {g: self.layout(g) for g in set(gens) if g}
                if self.demo_kind in ("grip", "pinch"):        # these sketches send sensors A and B (type 1)
                    g = next((g for g in gens if g), 4)
                    taxels = {g: self.layout(g)}
                    self.src = (GripDemo(self.q, taxels) if self.demo_kind == "grip" else
                                PinchDemo(self.q, taxels, rotating_thumb=self.rotating_thumb))
                elif self.demo_kind == "sensor":              # paxini_test: sensors only, no servo frames
                    self.src = DemoSource(NoServo(self.q), layouts, gens)
                else:                                         # finger_monitor / hand_firmware: up to 4, mixed
                    self.src = (FakeHand(self.q, layouts, gens, self.rotating_thumb) if self.demo_kind == "hand" else
                                DemoSource(self.q, layouts, gens))
            else:
                self.src = SerialSource(port, self.q)   # reconnects by itself after an upload / unplug
        except (serial.SerialException, ImportError) as e:
            self.msg(f"cannot open {port}: {e}")
            return
        self.src.start()
        self.last_seq, self.lost = None, 0
        self.connBtn.setText("Disconnect")
        self.msg(f"connected to {port}")

    def send(self, cmd):
        if self.src:
            self.src.send(cmd)
            if cmd == b"c":
                self.msg("recalibrating... keep the sensors untouched")

    def layout(self, gen):
        """Taxel positions of a generation (loaded once, the source is logged)."""
        if gen not in self.layouts:
            self.layouts[gen], src = load_taxels(gen, self.taxel_paths)
            self.msg(f"taxel layout: {src}")
        return self.layouts[gen]

    def set_sensors(self, gens):
        """The stream's sensors (generation per sensor, 0 = not used) changed: panels, layouts, CSV."""
        self.gens = gens
        for k, p in enumerate(self.panels):
            g = gens[k] if k < len(gens) else 0
            p.setVisible(bool(g))
            if g and (g != p.gen or len(p.xy) != GEN_TAXELS[g]):
                p.set_layout(self.layout(g), g)
        n = sum(1 for g in gens if g)
        self.split.widget(0).setVisible(n > 0)
        if n > 2:                                      # wider window for 3-4 sensors (within the screen)
            avail = self.screen().availableGeometry().width() if self.screen() else 1600
            self.resize(min(max(self.width(), 420 * n), avail), self.height())
        if self.rec:
            self.recBtn.setChecked(False)              # the CSV columns depend on the sensors
            self.msg("sensors changed: recording stopped")
        used = ", ".join(f"{NAMES[k]} GEN{g}" for k, g in enumerate(gens) if g) or "none"
        self.msg(f"sensors in the stream: {used}")

    def msg(self, s):
        line = time.strftime("%H:%M:%S  ") + s
        if hasattr(self, "log"):
            self.log.appendPlainText(line)
        else:                                          # before the log widget exists
            self.early.append(line)

    # ---- recording
    def toggle_rec(self, on):
        if on:
            out = HERE / "logs"
            out.mkdir(exist_ok=True)
            path = out / time.strftime("hand_%Y%m%d_%H%M%S.csv")
            f = open(path, "w", newline="")
            wr = csv.writer(f)
            head = ["pc_time", "seq", "t_us"]
            gens = self.gens or (4, 4)
            for n, g in zip(NAMES, gens):       # sensors in use only; the taxel count follows the generation
                if not g:
                    continue
                head += [f"{n}_ok", f"{n}_Fx_N", f"{n}_Fy_N", f"{n}_Fz_N"]
                head += [f"{n}_t{i + 1}_{a}" for i in range(GEN_TAXELS[g]) for a in ("fx", "fy", "fz")]
            head += ["servo_seq", "phase"]                 # empty unless the sketch is finger_monitor
            for k in range(1, N_SERVO_CSV + 1):
                head += [f"S{k}_id"] + [f"S{k}_{c}" for c in SERVO_CSV]
            head += ["grip_state"] + [f"grip_{c}" for c in GRIP_CSV]   # empty unless the sketch is grip_control
            wr.writerow(head)
            self.rec = (f, wr)
            self.recBtn.setText("Stop recording")
            self.msg(f"recording to {path}")
        elif self.rec:
            self.rec[0].close()
            self.rec = None
            self.recBtn.setText("Record CSV")
            self.msg("recording stopped")

    # ---- main loop
    def tick(self):
        got = False
        while True:
            try:
                ftype, p = self.q.get_nowait()
            except queue.Empty:
                break
            d = decode_data_frame(ftype, p) if ftype in (1, 6) else None
            if d:
                self.servo_only = 0
                seq, t_us, sens = d
                gens = tuple(s["gen"] for s in sens)
                if gens != self.gens:
                    self.set_sensors(gens)
                if self.last_seq is not None and seq != self.last_seq + 1:
                    self.lost += (seq - self.last_seq - 1) & 0xFFFFFFFF
                self.last_seq = seq
                self.frames += 1
                t = time.perf_counter()
                if not self.pauseBtn.isChecked():
                    for panel, s in zip(self.panels, sens):
                        panel.add(t, s)
                got = True
                if self.rec:
                    row = [f"{time.time():.4f}", seq, t_us]
                    for s in sens:
                        if not s["gen"]:
                            continue
                        row += [int(s["res_ok"] and s["arr_ok"])] + [f"{x:.2f}" for x in s["res"]]
                        row += s["tax"].ravel().tolist()
                    row += self.servo_cols(seq)
                    row += self.grip_cols(seq)
                    self.rec[1].writerow(row)
            elif ftype == 4:
                self.servo = decode_servo(p)
                if not self.servoPanel.isVisible():
                    self.servoPanel.setVisible(True)
                    self.balance()
                    self.fingerBtn.setVisible(True)
                    self.hand3dBtn.setVisible(True)
                    self.msg("servo data received ('Finger start/stop' starts and stops the motion of finger_monitor / ah_demo)")
                if not self.pauseBtn.isChecked():
                    self.servoPanel.add(time.perf_counter(), self.servo[2], self.servo[3])
                got = True
                self.servo_only += 1
                if self.servo_only == 20 and any(self.gens or (1,)):   # servo data only (ah_demo): no sensor panels
                    self.set_sensors((0, 0, 0, 0))
                    self.last_seq = None
                if self.servo_only > 20:               # no data frames: count and record the servo frames instead
                    seq = self.servo[0]
                    if self.last_seq is not None and seq != self.last_seq + 1:
                        self.lost += (seq - self.last_seq - 1) & 0xFFFFFFFF
                    self.last_seq = seq
                    self.frames += 1
                    if self.rec:
                        self.rec[1].writerow([f"{time.time():.4f}", seq, self.servo[1]] + self.servo_cols(seq)
                                             + self.grip_cols(seq))
            elif ftype == 5:
                self.grip = decode_grip(p)
                if not self.gripPanel.isVisible():
                    self.gripPanel.setVisible(True)
                    self.fingerBtn.setVisible(False)
                    self.servoPanel.grip_mode = True
                    self.resize(self.width(), max(self.height(), 1000))
                    self.balance()
                    self.msg("grip data received: Grip / Release, target and gains are below")
                if not self.pauseBtn.isChecked():
                    self.gripPanel.add(time.perf_counter(), self.grip)
                got = True
            elif ftype == 2:
                vin, pg_, cnt = decode_status(p)
                self.power = f"VIN {vin:.2f} V, PD {'OK' if pg_ == 0 else 'none'}"
                used = self.gens or (1,) * len(cnt)    # counters of the sensors in use
                self.counters = "   ".join(f"{n}: ok {c[0]} crc {c[1]} noresp {c[2]}"
                                           for n, c, g in zip(NAMES, cnt, used) if g)
            elif ftype in (0, 3):
                self.msg(p.decode("ascii", "replace"))
        if got and not self.pauseBtn.isChecked():
            for panel in self.panels:
                panel.redraw(self.gain.value())
            if self.servoPanel.isVisible():
                self.servoPanel.redraw()
            if self.gripPanel.isVisible():
                self.gripPanel.redraw()
            if self.hand3d is not None and self.hand3d.isVisible() and self.servo is not None:
                self.hand3d.update_angles(self.servo_angles())
        now = time.perf_counter()
        if now - self.t_rate >= 1.0:
            self.rate = self.frames / (now - self.t_rate)
            self.frames, self.t_rate = 0, now
            bad = self.src.parser.bad if self.src else 0
            self.status.setText(f"{self.rate:5.1f} frames/s   lost {self.lost}   bad frames {bad}   |   "
                                f"{self.power}   |   {self.counters}")

    def servo_angles(self):
        """Angles of servos 1-8 [deg from MiddlePos] from the last servo frame (nan = no data). The ROS 2 source
        sends them relative to MiddlePos already (the bridge's middle_pos)."""
        ang = [float("nan")] * 8
        ros = type(self.src).__name__ == "RosSource"
        for s in self.servo[3]:
            if 1 <= s["id"] <= 8 and s["ok"]:
                ang[s["id"] - 1] = s["pos"] - (0.0 if ros else self.middle_pos[s["id"] - 1])
        return ang

    def show_hand3d(self):
        if self.hand3d is None:
            try:
                self.hand3d = Hand3DWindow(self.original, self.rotating_thumb)
            except ImportError as e:
                self.msg(f"3D view needs PyOpenGL (pip install PyOpenGL): {e}")
                return
        self.hand3d.show()
        self.hand3d.raise_()
        if self.servo is not None:
            self.hand3d.update_angles(self.servo_angles())

    def servo_cols(self, seq):
        """CSV columns of the servo frame sent just before data frame `seq` (empty if there is none)."""
        if self.servo is None or self.servo[0] != seq:
            return [""] * (2 + N_SERVO_CSV * (1 + len(SERVO_CSV)))
        sseq, _, phase, servos = self.servo
        row = [sseq, self.phase_name(phase)]
        for s in servos[:N_SERVO_CSV]:
            row += [s["id"], int(s["ok"]), int(s["torque"])]
            row += [f"{s[c]:.2f}" if (s["ok"] or c == "goal") and not math.isnan(s[c]) else ""
                    for c in ("goal", "pos", "speed", "load", "current", "volt")]
            row += [s["temp"] if s["ok"] else ""]
        row += [""] * ((N_SERVO_CSV - min(len(servos), N_SERVO_CSV)) * (1 + len(SERVO_CSV)))
        return row

    def balance(self):
        """Share the splitter height: sensors 3, servos 2, grip 2 (only the visible ones)."""
        parts = [3, 2 if self.servoPanel.isVisible() else 0, 2 if self.gripPanel.isVisible() else 0]
        total = max(self.split.height(), 600)
        self.split.setSizes([int(total * w / sum(parts)) for w in parts])

    def phase_name(self, phase):
        names = GRIP_STATES if self.grip is not None else PHASES
        return names[phase] if phase < len(names) else phase

    def grip_cols(self, seq):
        """CSV columns of the grip frame sent just before data frame `seq` (empty if there is none)."""
        g = self.grip
        if g is None or g["seq"] != seq:
            return [""] * (1 + len(GRIP_CSV))
        return [self.phase_name(g["state"])] + ["" if math.isnan(g[c]) else f"{g[c]:.2f}" for c in GRIP_KEYS]

    def closeEvent(self, e):
        if self.src:
            self.src.close()
        if self.rec:
            self.rec[0].close()
        if self.hand3d is not None:
            self.hand3d.close()
        e.accept()


def gen_list(text):
    gens = [int(x) for x in text.split(",")]
    if not 1 <= len(gens) <= 4 or any(g not in (0, 3, 4) for g in gens) or (len(gens) == 1 and gens[0] == 0):
        raise argparse.ArgumentTypeError("4, 3 or up to 4 of 4 / 3 / 0 separated by commas")
    return gens


def middle_list(text):
    v = [float(x) for x in text.split(",")]
    if len(v) != 8:
        raise argparse.ArgumentTypeError("8 numbers separated by commas (servos 1-8)")
    return v


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", help="serial port (default: auto-detect the Teensy)")
    ap.add_argument("--demo", nargs="?", const="finger", choices=("sensor", "finger", "grip", "pinch", "hand"),
                    help="run with simulated data: sensor (paxini_test), finger (finger_monitor, default), grip (grip_control), "
                         "pinch (pinch_control) or hand (hand_firmware)")
    ap.add_argument("--ros", action="store_true", help="ROS 2: data from the hand_bridge node")
    ap.add_argument("--taxels", action="append", help="Paxini taxel table from the product bundle "
                                     f"({TAXEL_FILES[4]} or {TAXEL_FILES[3]}); once per generation")
    ap.add_argument("--gen", type=gen_list, default=[4],
                    help="--demo: sensor generations, one for all 4 sensors (4 or 3) or one per sensor A,B,C,D "
                         "(e.g. 4,4,3,0; 0 = not used). The stream decides otherwise.")
    ap.add_argument("--middle-pos", type=middle_list, default=[0.0] * 8,
                    help="3D hand: MiddlePos of servos 1-8 in degrees, as in the sketch (e.g. 0,0,3,-2,0,0,0,0); "
                         "not needed with --ros (the bridge's middle_pos applies)")
    ap.add_argument("--original", action="store_true", help="3D hand: original AmazingHand (default: Enhanced)")
    ap.add_argument("--rotating-thumb", action="store_true", help="3D hand and simulated data: the rotating thumb")
    ap.add_argument("--hand3d", action="store_true", help="open the 3D hand window at start")
    ap.add_argument("--screenshot", help=argparse.SUPPRESS)  # for testing: save a PNG after 3 s and quit
    args = ap.parse_args()
    if args.original and args.rotating_thumb:
        ap.error("--rotating-thumb is for the AmazingHand Enhanced, not for --original")
    pg.setConfigOptions(antialias=True)
    app = QtWidgets.QApplication(sys.argv)
    win = Main(args)
    win.show()
    if args.hand3d:
        win.show_hand3d()
    if args.screenshot:
        def shot():
            win.grab().save(args.screenshot)
            if win.hand3d is not None:
                win.hand3d.grab().save(args.screenshot.replace(".png", "_3d.png"))
            app.quit()
        QtCore.QTimer.singleShot(3000, shot)
    sys.exit(app.exec())


if __name__ == "__main__":
    main()
