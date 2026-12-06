"""AmazingHand finger: side-view linkage viewer with a slider.

    python linkage_viewer.py                         # interactive window
    python linkage_viewer.py --png out.png --rod -4  # headless snapshot

Side plane, mm: x = along finger (CAD Y), y = CAD Z. Origin = MCP axis.
  O  = MCP axis, proximal pivots on gimbal (ground)
  O2 = Link pivot on gimbal (ground)
  C  = PIP axis (proximal <-> distal)
  D  = Link <-> distal pin
  R  = servo-rod ball joint on the Link's lower arm (M2 hole, CAD Y=3.6 Z=-11.05)

The servo rods push/pull R roughly along the finger axis -> Link rotates about O2 ->
4-bar O-O2-D-C sets both the proximal (MCP) and distal (PIP) angles.
The servo horn is not modelled: the rod is drawn horizontal and "rod travel" is
the x-displacement of R (pull toward the servo = negative).
"""
import argparse
import numpy as np
import matplotlib

O = np.array([0.0, 0.0])
O2 = np.array([0.0, -6.0])
C0 = np.array([52.0, 0.0])
D0 = np.array([49.21, 5.32])
R0 = np.array([3.6, -11.05])
DIST_LEN = 40.0   # approx. distal length beyond PIP, drawing only
ROD_LEN = 35.0    # drawing only

L_LINK = np.linalg.norm(D0 - O2)
L_CD = np.linalg.norm(D0 - C0)
A0 = np.arctan2(*(D0 - C0)[::-1])
B0 = np.arctan2(*(D0 - O2)[::-1])


def rot(a):
    c, s = np.cos(a), np.sin(a)
    return np.array([[c, -s], [s, c]])


def solve(phi_deg):
    """phi_deg = proximal (MCP) flexion, + = flex. Returns dict or None."""
    phi = -np.radians(phi_deg)  # flexion = negative rotation in this frame
    C = rot(phi) @ C0
    d = np.linalg.norm(C - O2)
    if d > L_LINK + L_CD or d < abs(L_LINK - L_CD):
        return None
    a = (L_LINK**2 - L_CD**2 + d**2) / (2 * d)
    h = np.sqrt(max(L_LINK**2 - a**2, 0))
    e = (C - O2) / d
    n = np.array([-e[1], e[0]])
    D = O2 + a * e + h * n
    t = np.arctan2(*(D - C)[::-1])
    theta = (t - A0) - phi
    pip = -np.degrees((theta + np.pi) % (2 * np.pi) - np.pi)
    psi = np.arctan2(*(D - O2)[::-1]) - B0          # Link rotation
    R = O2 + rot(psi) @ (R0 - O2)
    u, w = D - O2, D - C
    mu = np.degrees(np.arccos(abs(u @ w) / np.linalg.norm(u) / np.linalg.norm(w)))
    tip = C + DIST_LEN * (rot(phi + theta) @ np.array([1.0, 0.0]))
    return dict(C=C, D=D, R=R, psi=-np.degrees(psi), rod=R[0] - R0[0],
                pip=pip, mu=mu, tip=tip, dO2C=d)


PHI = np.linspace(-20, 110, 521)
TABLE = [(p, solve(p)) for p in PHI]
TABLE = [(p, s) for p, s in TABLE if s]


def phi_from_rod(rod):
    """Invert rod travel -> MCP angle on the monotonic branch."""
    ph = np.array([p for p, _ in TABLE]); rd = np.array([s["rod"] for _, s in TABLE])
    i = np.argmin(rd)  # rod is monotonic up to its extreme
    ph, rd = ph[: i + 1], rd[: i + 1]
    return float(np.interp(rod, rd[::-1], ph[::-1]))


def build(phi0, interactive):
    import matplotlib.pyplot as plt
    from matplotlib.widgets import Slider
    from matplotlib.patches import Polygon, Rectangle

    fig = plt.figure(figsize=(14, 7))
    ax = fig.add_axes([0.04, 0.17, 0.56, 0.78])
    ax2 = fig.add_axes([0.67, 0.60, 0.30, 0.35])
    ax3 = fig.add_axes([0.67, 0.17, 0.30, 0.33])
    ax.set_aspect("equal"); ax.grid(True, lw=0.3)
    ax.set_xlim(-45, 105); ax.set_ylim(-118, 45)
    ax.set_title("AmazingHand finger – side view (rod → Link → 4-bar)")
    ax.set_xlabel("along finger [mm]"); ax.set_ylabel("[mm]")

    ax.add_patch(Rectangle((-9, -9), 5, 13, hatch="///", fill=False, color="gray"))
    ax.text(-26, 6, "gimbal (ground)", fontsize=8, color="gray")
    ax.plot(*zip(O, O2), color="k", lw=5, alpha=0.5, solid_capstyle="round")

    tr = np.array([s["tip"] for _, s in TABLE])
    ax.plot(tr[:, 0], tr[:, 1], ":", color="tab:green", lw=1, label="fingertip path")
    rr = np.array([s["R"] for _, s in TABLE])
    ax.plot(rr[:, 0], rr[:, 1], "-", color="tab:orange", lw=1.5, alpha=0.6)

    prox, = ax.plot([], [], color="tab:blue", lw=8, alpha=0.7, solid_capstyle="round", label="proximal O–C (52)")
    dist_body = ax.add_patch(Polygon(np.zeros((3, 2)), closed=True, fc="tab:green", ec="none", alpha=0.25))
    dist, = ax.plot([], [], color="tab:green", lw=7, alpha=0.6, solid_capstyle="round", solid_joinstyle="round",
                    label=f"distal (rigid: C–D {L_CD:.1f} + body ≈{DIST_LEN:.0f})")
    link_body = ax.add_patch(Polygon(np.zeros((3, 2)), closed=True, fc="tab:red", ec="none", alpha=0.2))
    link, = ax.plot([], [], color="tab:red", lw=3, solid_joinstyle="round",
                    label=f"Link (rigid: O2–D {L_LINK:.1f}, O2–R {np.linalg.norm(R0 - O2):.1f})")
    rod, = ax.plot([], [], color="0.25", lw=2.5, label="servo rod (drawn horizontal)")
    rodpt, = ax.plot([], [], "D", ms=9, mfc="tab:orange", mec="k", zorder=6, label="R: rod ball joint (on Link)")
    joints, = ax.plot([], [], "o", ms=8, mfc="white", mec="k", zorder=5)
    labels = {k: ax.text(0, 0, k, fontsize=10, weight="bold") for k in ("O", "O2", "C", "D", "R")}
    arrow = ax.annotate("", xy=(0, 0), xytext=(0, 0), arrowprops=dict(arrowstyle="->", color="tab:orange", lw=2))
    info = ax.text(0.02, 0.97, "", transform=ax.transAxes, va="top", family="monospace", fontsize=10,
                   bbox=dict(fc="white", ec="0.7"))
    ax.legend(loc="upper right", fontsize=8)

    ph = np.array([p for p, _ in TABLE])
    ax2.plot(ph, [s["pip"] for _, s in TABLE], color="tab:purple", label="PIP")
    ax2.plot(ph, ph, "--", color="0.6", lw=1, label="1:1")
    pt2, = ax2.plot([], [], "o", color="tab:red", ms=8)
    ax2.set_ylabel("PIP [deg]"); ax2.set_title("coupling"); ax2.grid(True, lw=0.3); ax2.legend(fontsize=8)
    ax3.plot(ph, [s["rod"] for _, s in TABLE], color="tab:orange")
    pt3, = ax3.plot([], [], "o", color="tab:red", ms=8)
    ax3.set_xlabel("MCP flexion φ [deg]"); ax3.set_ylabel("rod travel ΔR_x [mm]")
    ax3.set_title("rod travel (− = pulled toward servo)"); ax3.grid(True, lw=0.3)

    def update(phi):
        s = solve(phi)
        if s is None:
            return
        C, D, R, tip = s["C"], s["D"], s["R"], s["tip"]
        prox.set_data(*zip(O, C))
        dist.set_data(*zip(D, C, tip)); dist_body.set_xy([C, D, tip])
        link.set_data(*zip(D, O2, R)); link_body.set_xy([O2, D, R])
        rod.set_data([R[0], R[0] - ROD_LEN], [R[1], R[1]])
        rodpt.set_data([R[0]], [R[1]])
        joints.set_data(*zip(O, O2, C, D))
        arrow.xy = (R[0], R[1] - 6); arrow.set_position((R0[0], R[1] - 6))
        for k, p, off in (("O", O, (-6, 3)), ("O2", O2, (-10, -2)), ("C", C, (-8, -2)),
                          ("D", D, (3, 3)), ("R", R, (2, -6))):
            labels[k].set_position(p + np.array(off))
        info.set_text(f"rod ΔR_x = {s['rod']:6.2f} mm\nLink ψ   = {s['psi']:6.1f}°\n"
                      f"MCP φ    = {phi:6.1f}°\nPIP      = {s['pip']:6.1f}°\n"
                      f"μ (PIP)  = {s['mu']:5.1f}°")
        pt2.set_data([phi], [s["pip"]]); pt3.set_data([phi], [s["rod"]])
        fig.canvas.draw_idle()

    update(phi0)
    if interactive:
        rods = [s["rod"] for _, s in TABLE]
        sax = fig.add_axes([0.12, 0.05, 0.76, 0.035])
        sl = Slider(sax, "rod travel ΔR_x [mm]", min(rods), max(rods), valinit=solve(phi0)["rod"], valstep=0.05)
        sl.on_changed(lambda v: update(phi_from_rod(v)))
        fig._slider = sl
    return fig


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--png", help="save a snapshot instead of opening a window")
    ap.add_argument("--phi", type=float, default=None, help="MCP angle [deg]")
    ap.add_argument("--rod", type=float, default=None, help="rod travel [mm] (overrides --phi)")
    a = ap.parse_args()
    phi0 = phi_from_rod(a.rod) if a.rod is not None else (a.phi if a.phi is not None else 30.0)
    if a.png:
        matplotlib.use("Agg")
        build(phi0, False).savefig(a.png, dpi=90)
        print("saved", a.png, "phi", round(phi0, 1))
    else:
        import matplotlib.pyplot as plt
        build(phi0, True)
        plt.show()
