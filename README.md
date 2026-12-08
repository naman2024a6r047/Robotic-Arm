# ESP32 Robotic Arm

A 3D-printed articulated robotic arm with six servo channels, a 30-pin ESP32 DevKit and a wired dual-joystick controller. The arm has five positioning/orientation joints and a geared two-finger gripper. The firmware uses the ESP32's native LEDC PWM peripheral, so no external servo-control library is required.

<p align="center">
  <img src="assets/photos/complete-system.jpg" alt="Assembled robotic arm and dual-joystick controller" width="460">
</p>

**Project status:** Working physical prototype, as reported by the builder. The firmware in this repository is the confirmed working sketch (Stable V1), unchanged from that version. Mechanical travel, payload and electrical capacity still require validation before use on another build.

## Contents

- [Features](#features)
- [Hardware](#hardware)
- [3D printing and assembly](#3d-printing-and-assembly)
- [Wiring](#wiring)
- [Firmware installation](#firmware-installation)
- [Controls](#controls)
- [Calibration](#calibration)
- [Documentation and cost](#documentation-and-cost)
- [Project gallery](#project-gallery)
- [Troubleshooting](#troubleshooting)
- [Repository structure](#repository-structure)
- [Credits and licensing](#credits-and-licensing)

## Features

- Six independently commanded servo outputs at 50 Hz.
- Two joystick modes controlling base, shoulder, elbow, wrist roll and wrist pitch.
- Dedicated gripper button in both modes; open/close and incremental serial control.
- Proportional joystick speed, center calibration, 300-count dead zone and button debouncing.
- Per-axis re-centering after mode changes, smooth target ramping and sequential startup.
- Preconfigured home pose, per-joint PWM limits, home/stop commands and serial diagnostics.

## Hardware

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 DevKit (30-pin) | 1 | Main controller |
| MG995 positional servo | 3 | Base, shoulder, elbow |
| SG90S / MG90S-class positional micro servo | 3 | Wrist roll, wrist pitch, claw |
| 5-pin analog joystick module | 2 | Manual control |
| Regulated 5 V servo supply | 1 | Size for combined peak current; 10 A headroom suggested |
| Rated power distribution, fuse, jumper/servo extension wires | As required | Power and signal connections |
| USB data cable | 1 | Upload and ESP32 power |
| 3D-printed PLA kit | 23 reference pieces | Structure and gripper |
| Printed controller enclosure | 1 set | Joystick mounting |
| M2/M3/M4 screws, nuts, servo horns, cable ties | As required | Assembly and cable management |

The original design specifies SG90S micro servos; the prototype photo appears to show an MG90S at the gripper. Check actual model labels, voltage ratings and current requirements before purchasing. The reference design lists a horizontal reach of 344.1 mm, upright height of 494.1 mm and a 75 g payload target; these are not measured performance claims for this prototype. Standard positional servos and wiring do not support unrestricted 360° rotation.

## 3D printing and assembly

The reference design uses 18 STL files for 23 printed pieces, plus a separate controller enclosure. See the [parts manifest](hardware/printed-parts.csv) and [STL folder instructions](hardware/stl/README.md). **Actual STL/CAD/G-code files are not included**, because they were not supplied.

Suggested starting settings: FDM, PLA, 0.4 mm nozzle, 0.20 mm layers, four walls, 30–40% infill (consider more at load-bearing joints), and a bed of at least 180 × 180 mm. Use the filament manufacturer's temperature profile and inspect the slicer preview. These are recommendations, not recorded production settings.

1. Print the mechanical parts and controller enclosure; inspect holes, gear teeth and structural layers.
2. Fit nuts, assemble the pedestal and turntable, and install the base servo.
3. Assemble shoulder, upper arm and elbow; route wiring without pinching it.
4. Fit the wrist roll and pitch mechanisms, then assemble the geared claw.
5. Secure the joysticks and ESP32; add slack at rotating joints and strain relief at connectors.
6. Connect power and signals as below; test each joint slowly before operating the full arm.

For a new build, align unloaded servo horns to a known reference before assembly. For the already-calibrated prototype, do not reset the horns to 90°. See the [technical build manual](docs/Robotic_Arm_Technical_Documentation.pdf) for the complete procedure and assembly illustrations.

## Wiring

### Servo signals

| Servo | ESP32 GPIO | Power | Ground |
|---|---:|---|---|
| Base | 13 | External 5 V | Common GND |
| Shoulder | 14 | External 5 V | Common GND |
| Elbow / forearm | 27 | External 5 V | Common GND |
| Wrist roll | 26 | External 5 V | Common GND |
| Wrist pitch | 25 | External 5 V | Common GND |
| Claw | 33 | External 5 V | Common GND |

### Joystick connections

| Module pin | Joystick 1 | Joystick 2 |
|---|---|---|
| VCC | ESP32 3V3 | ESP32 3V3 |
| GND | ESP32 GND | ESP32 GND |
| VRx | GPIO 34 | GPIO 36 (VP) |
| VRy | GPIO 35 | GPIO 39 (VN) |
| SW | GPIO 32 | GPIO 23 |

```mermaid
flowchart LR
    USB[USB / computer] --> ESP[ESP32 DevKit]
    ESP -->|3.3 V and GND| J1[Joystick 1]
    ESP -->|3.3 V and GND| J2[Joystick 2]
    J1 -->|X / Y / SW| ESP
    J2 -->|X / Y / SW| ESP
    ESP -->|Six independent PWM signals| S[Six servos]
    PSU[Regulated 5 V supply] -->|Fused rated power distribution| S
    PSU ---|Common ground| ESP
```

**Power safety:** Power the ESP32 by USB and the servos from a separate regulated 5 V supply. Connect the supply negative to ESP32 GND. Do not connect external +5 V to VIN while USB is connected unless the board's power-path design explicitly supports it. Do not power servos from ESP32 3V3 or route their combined current through a small solderless breadboard. Do not connect a 9 V adapter directly to the servos. Joystick analog outputs must remain within the ESP32's 3.3 V input range. Use suitable wire sizes, connectors and overcurrent protection.

## Firmware installation

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. In Boards Manager, install **esp32 by Espressif Systems**, Arduino-ESP32 core 3.x (the builder used 3.3.7).
3. Open [`firmware/RoboticArm_Stable_V1/RoboticArm_Stable_V1.ino`](firmware/RoboticArm_Stable_V1/RoboticArm_Stable_V1.ino).
4. Select **ESP32 Dev Module** and the appropriate serial port.
5. Verify and upload with servo power disconnected and the arm physically supported.
6. Keep both joysticks centered during startup calibration. Connect the servo supply with the workspace clear and the arm supported. The program commands its saved home values directly during initialization, so restarting with the arm away from home can cause sudden movement.
7. Open Serial Monitor at **115200 baud** and check for the `READY` message. If PWM initialization fails, disconnect servo power and investigate before continuing.

No `ESP32Servo` or `Preferences` dependency is needed. The sketch is an exact copy of the builder-confirmed working version, not a newly tested firmware release.

## Controls

| Input | Mode 1 — Arm | Mode 2 — Wrist |
|---|---|---|
| Joystick 1 X (left/right) | Base rotation | Wrist roll |
| Joystick 1 Y (up/down) | Shoulder | Wrist pitch |
| Joystick 2 X (left/right) | Wrist roll | Unassigned |
| Joystick 2 Y (up/down) | Elbow / forearm | Elbow / forearm |
| Joystick 1 push button | Switch mode | Switch mode |
| Joystick 2 push button | Toggle claw | Toggle claw |

Mode 1 is selected at boot. Center the joystick axes after switching modes before moving them again. Small deflection produces slower motion; full deflection gives the configured maximum speed. The arm holds its commanded target when the sticks are released. Actual direction depends on joystick orientation and servo mounting.

### Serial commands (115200 baud)

| Command | Function |
|---|---|
| `O` | Open claw |
| `C` | Close claw |
| `+` | Increase claw pulse by 50 µs (toward closed) |
| `-` | Decrease claw pulse by 50 µs (toward open) |
| `H` | Command all servos toward home |
| `X` | Stop the current commanded ramp; re-center sticks before resuming |
| `P` | Print current/target PWM values, joystick readings and button states |

`X` is a software stop, not an emergency power disconnect. `H` is not collision-aware; joystick movement after re-centering may modify the home targets. Keep the workspace clear.

## Calibration

| Joint | Minimum (µs) | Home (µs) | Maximum (µs) | Command speed (µs/s) |
|---|---:|---:|---:|---:|
| Base | 600 | 1406 | 2400 | 600 |
| Shoulder | 1050 | 1667 | 1950 | 450 |
| Elbow | 800 | 1333 | 2200 | 500 |
| Wrist roll | 600 | 1750 | 2400 | 800 |
| Wrist pitch | 800 | 1667 | 2200 | 700 |
| Claw | 500 | 1100 | 1100 | 700 |

The claw opens at 500 µs and closes at 1100 µs on this prototype. All values are commanded pulse widths, not actual joint-angle measurements. The three-wire servos provide no independent shaft feedback. The wide limits in the working sketch are not certified mechanical endpoints; check each joint and its cable clearance, and narrow limits immediately if binding, buzzing or overheating occurs. Do not assume these limits are safe on another build.

Adjust `MIN_US`, `MAX_US`, `HOME_US`, `SPEED` and `JOY_DIR` in the sketch as needed. Keep home values within the chosen limits. When changing claw endpoints, keep `CLAW_OPEN`, `CLAW_CLOSED`, home and limits consistent. Back up the working sketch first.

## Documentation and cost

| Document | Contents |
|---|---|
| [Technical Build Manual](docs/Robotic_Arm_Technical_Documentation.pdf) | 16 pages: printing, parts, assembly, wiring, firmware and troubleshooting |
| [Controls Manual](docs/Robotic_Arm_Controls_Manual.pdf) | 4 pages: joystick modes, gripper, commands and operation |
| [Costing Report](docs/Robotic_Arm_Costing_Report.pdf) | 3 pages: component price references, printing assumptions and project budget |

The costing report estimates ₹5,228 for purchased components and ₹935 for in-house printing, for a total of **₹6,163** (₹6,779 including 10% contingency). These are December 2026 estimates based on tracked Amazon India pricing and assumed print consumption, not verified invoices or live checkout prices.

## Project gallery

Original prototype photographs (resized and stripped of embedded metadata for repository use):

| Upright arm | Extended arm |
|---|---|
| <img src="assets/photos/upright-arm.jpg" alt="Upright arm" width="300"> | <img src="assets/photos/extended-arm.jpg" alt="Arm extended horizontally" width="300"> |
| **Gripper closed / near closed** | **Gripper open** |
| <img src="assets/photos/gripper-closed.jpg" alt="Gripper near closed" width="300"> | <img src="assets/photos/gripper-open.jpg" alt="Open gripper" width="300"> |
| **Controller** | **Printed parts** |
| <img src="assets/photos/dual-joystick-controller.jpg" alt="Dual joystick controller" width="300"> | <img src="assets/photos/printed-parts.jpg" alt="Printed mechanical components" width="300"> |

Additional views are in [`assets/photos/`](assets/photos/).

## Troubleshooting

| Symptom | Checks |
|---|---|
| Claw not responding | Confirm GPIO 33, power/ground and `O`/`C` commands; check `P` and the calibrated pulse endpoints. |
| Joint has limited travel | Inspect programmed PWM limits and mechanical clearance. Do not force the shaft or blindly widen the limits. |
| Servo buzzes or stalls | Stop the movement; disconnect power if needed; inspect binding, load, endpoint and supply capacity. |
| Joystick does not respond | Verify 3.3 V, GND, axis connections, selected mode and center readings via `P`. |
| ESP32 resets or servos twitch | Check supply voltage under load, common ground, power wiring and connectors. |
| Unexpected startup movement | Verify the physical pose and recorded home pulses; support the arm before powering up. |

## Repository structure

```text
ESP32-Robotic-Arm/
├── README.md
├── .gitignore
├── firmware/
│   └── RoboticArm_Stable_V1/
│       └── RoboticArm_Stable_V1.ino
├── docs/
│   ├── Robotic_Arm_Technical_Documentation.pdf
│   ├── Robotic_Arm_Controls_Manual.pdf
│   └── Robotic_Arm_Costing_Report.pdf
├── hardware/
│   ├── printed-parts.csv
│   └── stl/
│       └── README.md
└── assets/
    └── photos/
        └── Original prototype photographs (.jpg)
```

## Credits and licensing

- Prototype photographs, working firmware and build details: project builder.
- Mechanical reference: the supplied six-page `Robotic_Arm_Assembly_Guide.pdf`; original author and distribution license were not supplied. The technical manual includes selected diagrams from that reference, and some illustrative AI-assisted image edits.
- PWM API reference: [Espressif Arduino-ESP32 LEDC documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html).

No repository-wide license has been assigned. Confirm permission to publish the original design, reproduced assembly diagrams and any third-party CAD/STL assets before making the repository public. Add appropriate attribution and a license for material you have the rights to distribute. Until then, use a private repository. The source assembly guide is not redistributed separately in this package.
