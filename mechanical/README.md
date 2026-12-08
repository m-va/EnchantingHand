English | [日本語](README.ja.md) · [← Top page](../README.md)

# Mechanical: 3D-printed parts

Printed parts for **AmazingHand Enhanced** and the **original AmazingHand**: palm parts modified to hold the palm board (three for each version, plus an optional Palm_Shell for Enhanced), and a slim finger with a tactile fingertip for the index finger and thumb (the same for both).
All parts are modified from Pollen Robotics' **AmazingHand** (https://github.com/pollen-robotics/AmazingHand, CC BY 4.0)
and are released under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).

## STL files

<table>
<tr><th width="170"></th><th>File</th><th>Replaces (original part)</th><th>Qty</th><th>Changes</th></tr>
<tr><th colspan="5" align="left">Palm: for AmazingHand Enhanced (<code>palm/enhanced/</code>)</th></tr>
<tr><td width="170" align="center"><img src="images/palm_Hand_Plate.png" width="160" alt="Hand_Plate"></td><td><a href="palm/enhanced/R-Hand_Plate_pcb.stl"><code>palm/enhanced/R-Hand_Plate_pcb.stl</code></a></td><td><code>R-Hand_Plate</code></td><td>1</td><td>Three grooves on the top for the servo cables (one per finger, 7 mm wide × 1.4 mm deep). They pass under the top edge of the board (the finger side) into the space on the palm side</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Top_Shell.png" width="160" alt="Top_Shell"></td><td><a href="palm/enhanced/R-Top_Shell_pcbmount.stl"><code>palm/enhanced/R-Top_Shell_pcbmount.stl</code></a></td><td><code>R-Top_Shell</code></td><td>1</td><td>The two rear screw bosses are 1.6 mm shorter (to clamp the board's ears). Cut-outs in the rear wall for the Teensy micro-USB and a USB-C plug. The knuckle band in front of the servos is lowered by up to 8 mm (see below)</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Palm_Shell.png" width="160" alt="Palm_Shell"></td><td><a href="palm/enhanced/R-Palm_Shell_sides.stl"><code>palm/enhanced/R-Palm_Shell_sides.stl</code></a></td><td><code>R-Palm_Shell</code></td><td>1</td><td>Both side walls carried forward beside the outer fingers (index and ring). Little visible difference, so optional (see below)</td></tr>
<tr><td width="170" align="center"><img src="images/palm_Wrist_Interface.png" width="160" alt="Wrist_Interface"></td><td><a href="palm/enhanced/R-Wrist_Interface_pcb.stl"><code>palm/enhanced/R-Wrist_Interface_pcb.stl</code></a></td><td><code>R-Wrist_Interface</code></td><td>1</td><td>One wide pocket (about 34 mm wide, 5 mm deep) under the Teensy pin rows and the USB-C mounting legs, so the header pins need no trimming</td></tr>
<tr><th colspan="5" align="left">Palm: for the original AmazingHand (<code>palm/original/</code>)</th></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Hand_Plate.png" width="160" alt="Hand_Plate (original)"></td><td><a href="palm/original/R-Hand_Plate_pcb.stl"><code>palm/original/R-Hand_Plate_pcb.stl</code></a></td><td><code>R-Hand_Plate</code></td><td>1</td><td>Three grooves on the top for the servo cables (placed for the original servo positions, 7 mm wide × 1.4 mm deep). Screw holes unchanged</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Top_Shell.png" width="160" alt="Top_Shell (original)"></td><td><a href="palm/original/R-Top_Shell_pcbmount.stl"><code>palm/original/R-Top_Shell_pcbmount.stl</code></a></td><td><code>R-Top_Shell</code></td><td>1</td><td>The two rear screw bosses are 1.6 mm shorter (to clamp the board's ears). A cut-out in the rear wall for the Teensy micro-USB plug (the USB-C plug clears the original wall)</td></tr>
<tr><td width="170" align="center"><img src="images/palm_orig_Wrist_Interface.png" width="160" alt="Wrist_Interface (original)"></td><td><a href="palm/original/R-Wrist_Interface_pcb.stl"><code>palm/original/R-Wrist_Interface_pcb.stl</code></a></td><td><code>R-Wrist_Interface</code></td><td>1</td><td>One wide pocket (about 34 mm wide, 5 mm deep) under the Teensy pin rows and the USB-C mounting legs, so the header pins need no trimming</td></tr>
<tr><th colspan="5" align="left">Fingers (<code>finger/</code>, for both Enhanced and the original)</th></tr>
<tr><td width="170" align="center"><img src="images/thumb_Proximal_Slim.png" width="160" alt="Proximal_Slim"></td><td><a href="finger/Proximal_Slim.stl"><code>finger/Proximal_Slim.stl</code></a></td><td><code>Proximal</code> + <code>Proximal_Shell</code></td><td>2</td><td>Slim base segment with a rounded section (16.2 × 18.3 mm)</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Palm_Cover.png" width="160" alt="Palm_Cover"></td><td><a href="finger/Palm_Cover.stl"><code>finger/Palm_Cover.stl</code></a></td><td><code>Proximal_Shell</code></td><td>2</td><td>Palm-side cover. <b>TPU recommended</b></td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_S2015.png" width="160" alt="Fingertip_S2015"></td><td><a href="finger/Fingertip_S2015.stl"><code>finger/Fingertip_S2015.stl</code></a></td><td><code>Distal</code> + <code>Distal_Shell</code></td><td>2</td><td>Fingertip that holds the Paxini sensor (GEN4 DP-S2015-Elite or GEN3 15 mm fingertip sensor)</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Fingertip_Cover_S2015.png" width="160" alt="Fingertip_Cover_S2015"></td><td><a href="finger/Fingertip_Cover_S2015.stl"><code>finger/Fingertip_Cover_S2015.stl</code></a></td><td><code>Distal_Shell</code></td><td>2</td><td>Pad-side cover of the fingertip (closes the plug pocket)</td></tr>
<tr><td width="170" align="center"><img src="images/thumb_Dummy_S2015_TPU.png" width="160" alt="Dummy_S2015_TPU"></td><td><a href="finger/Dummy_S2015_TPU.stl"><code>finger/Dummy_S2015_TPU.stl</code></a></td><td>(the sensor)</td><td>as needed</td><td>Pad with the sensor's size, for fingers without a sensor. <b>TPU recommended</b></td></tr>
</table>

- Palm parts: changed areas are shown in orange. Print them with the same material, orientation, and settings as the original parts.
- Finger parts: print one set per finger that gets a sensor (index finger and thumb). `Proximal_Slim`, `Fingertip_S2015`, and `Fingertip_Cover_S2015`: PLA or PETG. `Palm_Cover` and the dummy pad: **TPU (95A) recommended**, so the palm side and the pad are soft. For a slim finger without a sensor, use the dummy pad instead of the sensor.
- Coordinates are the same as the original STLs.

## Palm parts (`palm/`)

The palm parts of Enhanced and the original have different shapes. Use the three parts from the folder that matches your hand.

| Hand | Folder | Modified from | Board screws |
|---|---|---|---|
| AmazingHand Enhanced (STS3032) | [`palm/enhanced/`](palm/enhanced/) | branch `Amazing-Hand-Enhanced` | 3 (the board's two bottom corners and the top slot) |
| Original AmazingHand (SCS0009) | [`palm/original/`](palm/original/) | `cad/` on the main branch | 3 (the board's two bottom corners and the top slot) |

How to fit the board and route the servo cables is in the [Electronics guide, section 6](../electronics/README.md#6-assembly).

### For the original AmazingHand (`palm/original/`)

The board is the same as for Enhanced and is fixed the same way: the board's two bottom ears are clamped by the Top_Shell screws, and the top slot by the middle finger frame's rear screw (2.5 × 10) (top and bottom as in the board pictures on the [Electronics](../electronics/README.md) page).
On the original, that screw hole is about 2.3 mm to the left of the Enhanced one. The top hole of the board is a slot joining the two, so on the original the screw sits at the left end of the slot. The Hand_Plate screw hole stays where it is.

The other changes follow the Enhanced parts (cable grooves, shorter bosses, USB cut-out, pin clearance grooves).
The lowered Top_Shell front and the extended Palm_Shell are for Enhanced only.
The board's parts and plugs were checked in CAD against the original Top_Shell, Hand_Plate, Wrist_Interface, and Palm_Shell (no contact).

The next two sections (Top_Shell front, Palm_Shell) describe Enhanced parts.

### Lowered knuckle band of the Top_Shell

![Top_Shell, before and after lowering the knuckle band](images/palm_Top_Shell_low.png)

The band in front of the servos is lowered by up to 8 mm so the back of the hand comes down toward the fingers (roof top about Z 19.5–20, underside 2.2 mm above the Hand_Plate). The roof over the servos and the screw bosses are unchanged.
The lowered Top_Shell was checked in CAD against the Hand_Plate, Palm_Shell, finger frames, and the three fingers over MCP −5° to 90° and ±20° side swing (no new contact).

### Palm_Shell side walls carried forward

![Palm_Shell, before and after (side views)](images/palm_Palm_Shell_sides.png)

To make the rods and servo horns under the finger base harder to see from the side, both side walls were carried forward beside the outer fingers (index and ring), as far as the fingers allow. It made little visible difference, so replacing the Palm_Shell is not really recommended; the original `R-Palm_Shell` is fine.
It was checked in CAD against the fingers (slim and original, MCP −5° to 90°, ±20° side swing), the Link, the servo horns (full turn), the Hand_Plate, Top_Shell, and finger frames (no new contact; designed with 0.6 mm clearance to the fingers). The thumb (mounted at the wrist) has not been checked.

## Slim finger with a tactile fingertip (`finger/`)

Parts that turn an AmazingHand finger into a slim, round finger (16.2 × 18.3 mm) and put a
**Paxini PX6AX GEN4 DP-S2015-Elite** tactile sensor on its tip (the **PX6AX-GEN3 15 mm fingertip sensor** also fits, see below). The original finger (with shells) is 23.8 × 24.3 mm.
`Link`, `Gimbal`, the shafts and pins, and the other parts are unchanged.
The finger parts are the same in Enhanced and the original, so they work on either hand. Contact with the palm parts was checked for both Enhanced and the original (index-finger position, MCP −5° to 90°, ±20° side swing; no new contact).

![Assembled finger](images/finger_assembled.png)

> **Status (2026-11)**: not printed or tested on real hardware yet. Interference over the range of motion has been checked in CAD.
> The cable path, screws, and fits may change after testing.

### Proximal_Slim (base segment)

![Proximal_Slim](images/finger_Proximal_Slim.png)

- The original `Proximal`, trimmed to a superellipse section (a tube with rounded corners). The axle holes and the inside are unchanged.
- The holes on the sides that held `Proximal_Shell` (three per side) are filled flush, chamfers included.
- The front of the PIP lugs is a true 3.32 mm radius circle around the PIP axis. The fingertip follows this circle, so the joint gap stays about 0.4 mm. The end of the back is one plane from the top end (Y 49.5, Z 11.3) down to a tangent on the lug front (leaning back about 29° towards the top), so the seam is straight seen from the side. The side walls are filled out to this plane, and the plane meets the lug circle without a step. Inside the U nothing is added, since the fingertip's bone, the Link and the cable move there. The inner faces of the PIP lugs are flat planes at X ±5.25 (0.25 mm clear of the fingertip's bone and the Link, as in the original).
- One pilot hole (Ø1.6, 5.5 mm deep) for the cover screw, in the underside of the −X wall, in the middle of its thickness (X −5.4, Y 31.75).
- The face against `Palm_Cover` is at Z −2.6, 0.7 mm above the original `Proximal`'s bottom face (Z −3.3): where the cover is (Y 12–47) the bottoms of the side walls are cut back to it (so that `Palm_Cover` can close the bottom of the fairing at the base, see below). The gap to the cover's rear end is 0.2 mm.
- On the +X wall (Y 19–46.5) the lower outer part (outside X 6.0, up to Z 0) gives way to the cover's lip, and just inside it there is a groove (about 1.2 mm deep, 1.6 mm high) for the cover's tooth. The tooth rests on the ledge left below the groove (1.0 mm thick), which keeps the +X side of the cover from dropping. The groove and the ledge's edge are relieved for the swing that fits the cover. The middle of the U stays open, so the cable can go in from below.
- The sensor cable (round, about Ø2 mm) runs **inside the finger** at the PIP joint. At the MCP joint it runs outside the finger on the −X side, where a thin fairing hides it.
  - MCP side: the cable crosses at the height of the MCP axis (Z 0), running right along the outside of the finger's side face (cable centre X −9.5; the inner side of the exit bore is flush with the side face, so there is no gap between cable and finger). Because it crosses the axis, flexing hardly changes its length. It runs straight along the side face to Y 5, and from there a smooth S-curve takes it into the inner bottom corner of the U (Y 23, cable centre at X −4; bend radius about 8 mm). The groove is Ø3.0 and open downward to the mating face.
  - At the MCP-side exit, the wall on the inner side of the groove is filled out to the wall's inner face (X −3.25) before the groove is cut (only where nothing moves). The groove passes 1.3 mm from the corner of the Gimbal pocket, so the inner wall has no thin spots or steps.
  - **Fairing at the base**: where the cable is outside the finger, from the end of the MCP axle to where it enters the side (Y about 2–14), a tube bulging out on the −X side covers it (0.8 mm wall). Section by section it wraps the side face (Z −4 to 5) and an oval of radius 2.3 mm reaching from around the cable down to the mating face, and these are joined, so it swells smoothly out of the side (up to about 3.7 mm beyond the side face). Above the mating face it belongs to `Proximal_Slim`, below it to `Palm_Cover`; the outer face is vertical where they meet, so there is no step. The `Proximal_Slim` part is open underneath, so the cable goes in from below and `Palm_Cover` then closes it. At the front end (Y 2.5) the top wall, the outer wall and the `Palm_Cover` plate all end in one plane, clear of the MCP axle end (screw head etc.). The exit is flared like a trumpet (0.6 mm radius), so the cable meets no edge. Only about 2.5 mm of cable, lying against the side face over the axle end, shows from outside. The space the palm parts, Gimbal, Link and ball joints move through is cut away.
  - PIP side: from the corner groove the cable drops smoothly onto `Palm_Cover`. Beside the cover screw (Y 30.5–33) it runs a little into the U (centre about 0.35 mm inside the wall's inner face; about 0.6 mm from the screw's pilot hole), so that the screw can sit in the middle of the wall. Then it moves back to the wall, and **at Y 38–42.5 it is clamped in a notch in the wall**: the inner bottom corner of the −X wall has a notch of radius 1.0 mm (open to the U and downward), so the wall holds the cable's outer side and top. The cable stands 0.2 mm proud of the wall's inner face; the flat top of `Palm_Cover` presses it in from below and a rib on `Palm_Cover` on the U side (1.6 mm wide, up to Z −1.0) from the side, each by about 0.2 mm. The rib's top edge on the cable side is chamfered (0.4 mm) to guide the cable into the notch as the cover closes. It stays clear of the Link and the fingertip's bone.
  - In front of that it leaves the wall through a slightly looser groove in its corner (radius 1.25 mm, open downward), lies on `Palm_Cover` and passes right under the PIP shaft, touching it, into the fingertip. (The shaft is in the way, so it cannot run on the axis itself, but it runs as close as possible.) From Y 44 to the shaft it passes through empty space between the fingertip's arms (outside X ±2.2) and the Link.
  - Flexing the finger changes the cable length by the amount it passes below the shaft. In front of the clamp the cable is free, so this is taken up by the cable bowing inside the hollow fingertip (see below). Inside `Proximal_Slim` the cable does not move.
  - CAD check: over the full flexion and abduction range, the fingertip, Link, ball joints, Gimbal and palm parts stay clear of the cable path.

![Cable path (cut at the middle of the finger, seen from −X; the cable in red, its bow as calculated)](images/finger_cable_route.png)

- At the base (MCP joint), the lugs on both sides of the Gimbal are filled out up to just below the Finger_Frame ring. The filled shape clears the palm parts (at the index finger position), the Gimbal, and the Link for MCP −5° to 90° and ±20° side-to-side swing. Below the bottom face, the sides are also filled down to Z −5.8 for 13 mm around the MCP axle (Y −4 to 9.3). Seen from the side, the gap under the finger base is shorter. From Y 3 its underside rises in one smooth curve (zero slope at both ends) to the mating face at Y 9.3, clear of the servo-rod ball joints (size assumed, see below) by at least 0.4 mm, so the ball-joint path leaves no stair-step facets. On the back, the shell's front edge at the sides is cut flat at Y 5 above the lug tops (Z 4.25), so no thin pointed corners are left beside the Gimbal pocket. The top over the Gimbal (Y 4–12) follows the original's middle face, which curves down toward the front, across the full width, so the narrow ridges at X ±5 and their front corners are gone. The original shell-pin holes in the side walls are filled flush with the U's inner faces. On the cable side (−X), the inner face beside the Gimbal pocket is shaped like the +X one, and where the S groove comes out through the inner face the thin wall beside it tapers off without a blunt end. The middle (where the Gimbal and Link move) and the back are as in the original.

### Palm_Cover

![Palm_Cover](images/finger_Palm_Cover.png)

- Covers only the palm side, in place of `Proximal_Shell`. It sits against the underside of `Proximal_Slim`.
- **TPU (95A) recommended**, so the palm side of the finger is soft and grips. Tighten the screw gently so the heads do not sink into the TPU. PLA or PETG also works.
- Seen from the base, **the +X side hooks onto the wall and the −X side (the cable side) is fixed with one M2 × 6 pan-head self-tapping screw**.
  - +X side (Y 19–46.5): an L-section hook: the cover's lip rises outside the wall from the mating face up to Z −0.2 (1.2–1.8 mm thick), and from its top a tooth (1.0 mm deep, 1.2 mm thick) reaches inward into the wall's groove. Nothing rises above the tooth (above it is the `Proximal_Slim` wall). The tooth rests on the wall's ledge, so the +X side cannot drop.
  - −X side: the screw is in the middle of the wall's thickness (X −5.4), at about the middle of the cover's length (Y 31.75). Its head sits in a flat counterbore (Ø4.4, 0.8 mm of cover left above it). The cover's underside curves up towards its edge here, so a countersunk head would stick out; hence a pan head.
  - Clearance 0.2 mm.
  - To fit: tilt the cover about 15° with its −X side down, push the tooth on the +X side into the wall's groove, swing the −X side up, and screw it. The swing axis is well above the tooth, so the tooth goes into the groove almost horizontally. CAD checks: nothing is hit during this motion, and once closed the cover cannot come off without removing the screw.
  - The +X lip and tooth and the ribs that hold the cable rise above the top face.
- The top face (against `Proximal_Slim`) is flat (the old cable channel is filled). It closes the bottom of the cable grooves in `Proximal_Slim`, and at the front (Y 38–42.5) it presses the cable into the wall's notch together with a rib on the U side. It is at Z −2.6.
- From the −X side of the rear end an arm reaches out beyond the finger (Y 2.5–14), still in the plane of the top face, and closes the bottom of the fairing at the base into a tube.
  - Towards the front (Y 2.5–10) it is a flat 0.8 mm plate under the cable. Its underside is a plane just above the path of the servo-rod ball joints (Ø7; about 0.2 mm clearance at the closest point).
  - So that the plate does not break, a rib along its middle rises into the open slot under the cable, up to 0.2 mm below the cable (2.6 mm wide, 0.2 mm from the slot walls). Along the cable the plate is then 2.2 mm thick, the same all the way to its front end. The rib also holds the cable at the height of the MCP axis. It is narrowed just enough that it does not touch the slot walls while the cover swings closed.
  - The root (Y 10–14.5) is thickened so it does not break. The underside curves down smoothly from the plate (a cubic with zero slope at both ends) into the side and bottom of the cover body. Section by section it wraps the −X half of the cover body and a circle around the cable, so it grows out of the body without a step. This curve also stays clear of the ball joints' path.
- The front end is cut back to clear the Link's swing, and the rear end to clear the fingertip's swing.

### Fingertip_S2015

![Fingertip_S2015](images/finger_Fingertip_S2015.png)

- The original `Distal` (core) and `Distal_Shell` (cover) combined into one part that holds the sensor. The PIP axle hole and the link pin hole are in their original positions.
- The sensor slides onto a shallow boss from the pad side and is held by **four M1.4 × 3 pan-head self-tapping screws** from the back. The screw heads sit in counterbores.
- The sensor stands 0.5 mm proud of the outline, so it touches objects first.
- **Takes either GEN4 or GEN3.** The PX6AX-GEN3 15 mm fingertip sensor has the same size, mounting face, and screw holes as the GEN4 DP-S2015-Elite (outer pad shape within about 0.6 mm). The insert is cut to clear both sensors with 0.15 mm (it has a shallow recess in the middle for the GEN3's chip), so either sensor fits with the same four M1.4 × 3 screws. Only the mechanical fit has been checked. The GEN3 appears to use the same DF53 connector as the GEN4, but whether its pinout and protocol are the same is not confirmed, and the GEN3 has not been tried with the palm board and firmware.
- The back of the sensor is covered by a flat 4.0 mm plate (2.0 mm warped when printed). The fingertip is 14 mm thick (sensor 10 mm + plate 4 mm). The screw counterbores are 3 mm deep; the screws are still M1.4 × 3.
- **It is hollow.** From the sensor and plug pocket back to the PIP axis (Y 44–70) it is hollowed out leaving 3 mm on the back, so its section is a U. The hollow is 4 mm wide near the PIP (inside the fingertip's arms) and 8 mm wide (the plug pocket's width) further forward. It is open on the pad side; from Y 57.5 forward the fingertip cover closes it. Under and behind the PIP shaft (Y 44–57.5) the middle is open right through to the pad side.
- The sensor cable runs from behind the plug through this hollow and right under the PIP shaft into `Proximal_Slim`.
  - The cable is clamped in `Proximal_Slim`, so the length left over when the finger flexes (about 3 mm from full extension to full flexion) is taken up by the cable bowing towards the back inside the hollow.
  - CAD calculation (2D, the cable as a line with bending stiffness): at full flexion the bow reaches Z about 3 mm (about 4 mm below the roof of the hollow), the smallest bend radius is about 6 mm, and it touches no part at any angle. With 1 mm more cable it still fits, with a bend radius of about 5.7 mm.
  - The old groove on the −X side is gone and the side is closed.
- At the base, only the space the joint moves through is cut away, with 0.4 mm clearance. When the finger bends, the visible faces are smooth surfaces around the PIP axis (except for a recess in the middle where the Link passes). The rear face on the back is a plane parallel to the end of `Proximal_Slim`; at full extension (PIP −6.5°) the two faces meet with a 0.4 mm gap, and flexing only opens it.

### Fingertip_Cover_S2015 (pad-side cover of the fingertip)

![Fingertip_Cover_S2015](images/finger_Fingertip_Cover_S2015.png)

- Covers the pad side of the fingertip (Y 57.5–76) from below and closes the plug pocket and the groove. Behind the cover (towards the PIP) the fingertip's underside ends flat in the mating plane carried on back, with nothing hanging down round the cover's rounded rear edge.
- As `Palm_Cover`: seen from the base, **the +X side hooks onto the wall and the −X side is fixed from the pad side with one M1.4 × 3 pan-head self-tapping screw** (the same screw as the sensor).
  - +X side (Y 59–75.5): an L-section hook: the cover's lip rises outside the wall 2.4 mm above the mating face, and from its top a tooth (0.7 mm deep, 1.0 mm thick) reaches inward from it into a groove in the wall. The tooth rests on the wall's ledge (1.2 mm thick). The lip's inner root has a sloped fillet (0.6 mm across, 1.2 mm high), and the ledge's corner is chamfered to match. The groove runs out through the face at the sensor, leaving no thin wall at its end. Heights are measured from the tilted mating face.
  - −X side: the screw is in the middle of the wall's thickness (X −5.7), at about the middle of the cover's length (Y 66.75). Its head sits in a counterbore. Pilot hole in the fingertip: Ø1.1 × 3.5 mm.
  - The old front tongues and the L-shaped corners beside the plug pocket are gone: everything below the mating face, right to the front end, is cover.
  - Clearance 0.2 mm.
  - To fit: tilt the cover about 15° with its −X side down, push the tooth into the groove, swing the −X side up, and screw it (this motion was checked in CAD for contact).
- The mating face is one plane, tilted slightly (1.2 mm higher at the front than at the rear), so the channel floor is a flat slope with no steps.
- The rear top edge is rounded (2 mm).
- PLA or PETG. Print with the flat top face (the mating face) on the bed. No supports are needed.

### Dummy_S2015_TPU (pad for fingers without a sensor)

![Dummy_S2015_TPU](images/finger_Dummy_S2015_TPU.png)

![Dummy on the fingertip](images/finger_dummy_on_tip.png)

- Fits on `Fingertip_S2015` in place of the sensor (GEN4 or GEN3), for slim fingers without one. All fingers then look the same and have a soft pad.
- About the size of the sensor (15 × 20 × 9.9 mm). The shape is our own design: the fingertip's outline grown by 0.5 mm, with a rounded pad. It is not taken from the sensor's 3D model.
- Mounted like the sensor: push it onto the fingertip's insert from the pad side, and fix it from the back with **four M1.4 × 3 pan-head self-tapping screws**. Pilot holes are Ø1.0 × 3 mm for TPU. If the screws do not hold, glue it instead.
- Clearance to the insert is 0.1 mm (a little tighter than for the sensor). Over the bending range it does not touch the other parts (checked in CAD).
- **TPU (95A) recommended.** Print with the flat back face on the bed and the pad facing up. No supports are needed.
- Fit the fingertip cover even without a sensor, so the hollow is closed and all fingers look the same.

### Bending

![Bending](images/finger_flexed.png)

- Range: PIP −6.5° (hyperextension) to 74°, about the same as the original finger (the original shells touch at −8.8°).
- Over this range, the new parts do not interfere with each other, the Link, or the Gimbal (checked in CAD).

### What you need (per finger)

| Item | Qty | Use |
|---|---|---|
| Paxini PX6AX GEN4 DP-S2015-Elite (or PX6AX-GEN3 15 mm fingertip sensor, mechanical fit only) | 1 | Tactile sensor |
| DF53 cable (included with the sensor or sold separately) | 1 | Sensor → palm board |
| M1.4 × 3 pan-head self-tapping screw | 4 + 1 | Sensor and fingertip cover |
| M2 × 6 pan-head self-tapping screw | 1 | `Palm_Cover` |
| (without a sensor) `Dummy_S2015_TPU` + M1.4 × 3 pan-head self-tapping screws | 1 + 4 | Instead of the sensor and its cable |
| Axles, pins, Link, Gimbal | — | Same as the original AmazingHand |

### Assembly

1. With the fingertip cover off, plug the cable into the sensor.
2. Push the sensor onto the boss from the pad side. The plug goes straight into the plug pocket at the root of the sensor, which is open on the pad side.
3. Fix the sensor from the back with four M1.4 × 3 screws.
4. Lay the cable from behind the plug straight back into the fingertip's hollow from the pad side. Tilt the fingertip cover with its −X side down, push the tooth on its +X side into the wall's groove, close the −X side, and fix it from the pad side with one M1.4 × 3 screw. Do not pinch the cable.
5. Assemble the fingertip, `Proximal_Slim`, Link, and Gimbal with the axles and pins, as in the original instructions.
6. From below, pass the cable under the PIP shaft (between the fingertip's arms) into the U of `Proximal_Slim`, press it into the notch in the bottom corner of the −X wall (the clamp), and behind that lay it past the inside of the screw's pilot hole into the corner groove.
   - **With the finger at its hyperextension stop (PIP −6.5°)**, feed the cable so it is just lightly taut on the fingertip side, then fit the cover to clamp it. All of the slack from flexing then goes into the fingertip's hollow.
   - Tilt the cover with its −X side down, push the tooth on its +X side into the wall's groove, swing the −X side up (the rib presses the cable into the notch), and fix it with one M2 × 6 screw.
7. Lay the cable that comes out of the base end of the groove into the fairing from below, then run it at the height of the MCP axis, past the outer end of the axle, into the palm. The supplied cable (about 130 mm) does not reach the board, so it is lengthened just past the base of the finger ([Electronics guide](../electronics/README.md#extending-the-sensor-cables-splicing)).

### To check on real hardware

- Whether the cable and plug fit (plug pocket 8 mm wide; the length behind the plug is assumed). Whether the cable stays in its Ø3.0 grooves. Whether the clamp (notch radius 1.0 mm, pressed in about 0.2 mm from below and from the side) holds the cable without slipping or damaging it. Whether the cable bows neatly in the fingertip's hollow when the finger flexes. Whether the axle ends (screw heads etc.) stay flush, since the cable lies directly against the side face over them, and clear the fairing. For the GEN3, the size of its cable and plug is not known
- Screw lengths: M1.4 × 3 (about 2 mm into the sensor's pilot holes; for the fingertip cover, 0.8 mm of cover + about 2.2 mm into the fingertip), M2 × 6 (0.8 mm of cover above the counterbore + about 5.2 mm into the Proximal)
- Whether the 0.4 mm joint clearance runs freely after printing
- Whether the covers' lips and teeth survive printing and sit without play (clearance 0.2 mm), and whether one screw keeps the −X side down. With a TPU `Palm_Cover` the tooth is soft: whether it stays hooked
- The size of the servo-rod ball joints ("Ball joint M2 L19"). Assumed: socket Ø7, from the Link's side face out to X ±10.5 (the X extent is assumed). With that size the socket reaches the original `Proximal` at MCP 75°, so the check stops at MCP 73°
- The side-to-side swing range (assumed ±20°). The thumb is mounted differently, so its base has not been checked against the palm parts
- Print orientation has not been tested yet. Print with supports.
- Whether M1.4 screws hold in the TPU dummy's Ø1.0 pilot holes, and how the 0.1 mm fit feels in TPU. Whether the TPU `Palm_Cover` stays flat and the screw holds

The sensor's 3D model (Paxini data) is not included. The fingertip STL has a mounting shape that matches the sensor. The dummy pad is our own design, not taken from the sensor's model.

## License

[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/).
Adapted from AmazingHand by Pollen Robotics (CC BY 4.0): the Enhanced palm parts from branch `Amazing-Hand-Enhanced`; the original palm parts, `Proximal`, and `Distal` from `cad/` on the main branch.

---

[← Top page](../README.md)
