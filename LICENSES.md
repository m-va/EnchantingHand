# Licenses

## Software — MIT

The programs in `software/` are released under the MIT License (see [LICENSE](LICENSE)), except the two
AmazingHand example ports below.

### Adapted software — Apache-2.0

`software/sample3_ah_finger_test/sample3_ah_finger_test.ino` and `software/sample4_ah_demo/sample4_ah_demo.ino` are C++ ports of
`AmazingHand-Enhanced_FingerTest.py` and `AmazingHand-Enhanced_Demo_R.py` (with the SCS0009 poses of `AmazingHand_Demo.py`, branch `main`) from **AmazingHand** by **Pollen Robotics**
(https://github.com/pollen-robotics/AmazingHand, branch `Amazing-Hand-Enhanced`), licensed under the Apache License 2.0.
They are distributed under the same license (see [software/LICENSE-Apache-2.0.txt](software/LICENSE-Apache-2.0.txt));
the changes are listed at the top of each file. `software/sample5_finger_monitor/sample5_finger_monitor.ino` contains the same finger
test motion and is also Apache-2.0. `BoardServo.h` in those folders, `software/sample8_grip_control/`, `software/sample9_pinch_control/`, `software/sample6_fingertip_monitor/`, `software/sample7_hand_firmware/`,
`software/handlib/`, `software/sample7_hand_simple/` and `software/sample10_ros2/` are MIT
(the finger dimensions in the kinematics come from the AmazingHand CAD, CC BY 4.0, Pollen Robotics).

## Hardware — CC BY 4.0

The palm PCB design (`electronics/`) and the printed parts (`mechanical/`) are released under the
[Creative Commons Attribution 4.0 International License](https://creativecommons.org/licenses/by/4.0/).
Attribution: "EnchantingHand (https://github.com/m-va/EnchantingHand)".

### Adapted material

The STL files in `mechanical/palm/` and `mechanical/finger/` are modified versions of parts of
**AmazingHand** and **AmazingHand Enhanced** by **Pollen Robotics** (https://github.com/pollen-robotics/AmazingHand:
`mechanical/palm/enhanced/` from branch `Amazing-Hand-Enhanced`; `mechanical/palm/original/` and the finger parts `Proximal` and `Distal`
from `cad/` on the main branch; the palm and back covers in `mechanical/palm/original/` are adapted from the Enhanced ones), whose mechanical design is licensed under
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Changes are listed in
[mechanical/FIXED_THUMB.md](mechanical/FIXED_THUMB.md) and [mechanical/FINGER.md](mechanical/FINGER.md).
`mechanical/rotating_thumb/` is adapted from `Amazing-Hand-Enhanced`, from `cad/` on the main branch and from the parts above; its changes are listed in
[mechanical/ROTATING_THUMB.md](mechanical/ROTATING_THUMB.md). The 3D page `docs/index.html` contains simplified versions of all these parts and of the original
`Finger_Frame`, `Link`, `Gimbal`, `Proximal`, `Proximal_Shell`, `Distal` and `Distal_Shell` (its shapes: CC BY 4.0, its code: MIT). Pollen Robotics does not endorse this project.

## Third-party components (not included)

| Component | Notes |
|---|---|
| Teensyduino core (PJRC) | installed separately through the Arduino IDE Boards Manager |
| FTServo Arduino library (FEETECH, MIT) | installed separately through the Arduino IDE Library Manager |
| rustypot (Pollen Robotics) and the AmazingHand Python examples | installed / downloaded separately; not included |
| pyqtgraph (MIT), pyserial (BSD), numpy (BSD), matplotlib (PSF-based), PySide6 (LGPL-3.0) | installed separately with pip; not bundled |
| three.js (MIT) | loaded by `docs/index.html` from cdnjs; not included |
| KiCad standard symbols/footprints (CC BY-SA 4.0 with an exception for designs) | used in the PCB design |
| Paxini PX6AX GEN4 documentation, example code, 3D models, taxel tables | **not redistributed**. The firmware implements the communication protocol described in Paxini's user manual. The PC viewer reads the taxel table from the user's own copy of the product bundle. |

Paxini, Teensy, and AmazingHand are names of their respective owners; this project is not affiliated with them.
