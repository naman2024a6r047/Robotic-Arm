<div align="center">

# ESP32 Robotic Arm

**A 3D-printed, six-servo robotic manipulator with a dual-joystick controller**

![ESP32](https://img.shields.io/badge/Controller-ESP32-2563eb?logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-Core_3.x-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Firmware-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![3D Printing](https://img.shields.io/badge/Manufacturing-FDM%20%2F%20PLA-orange)
![Servos](https://img.shields.io/badge/Actuators-6-blueviolet)
![Status](https://img.shields.io/badge/Status-Working%20Prototype-success)
![Firmware](https://img.shields.io/badge/Firmware-Stable%20V1-informational)

<img src="assets/photos/complete-system.jpg" alt="Completed robotic arm with wired dual-joystick controller" width="520">

[3D Printing Files](hardware/stl/) · [Arduino Firmware](firmware/RoboticArm_Stable_V1/RoboticArm_Stable_V1.ino) · [Build Manual](docs/Robotic_Arm_Technical_Documentation.pdf) · [Controls](docs/Robotic_Arm_Controls_Manual.pdf) · [Costing](docs/Robotic_Arm_Costing_Report.pdf)

</div>

---

## Overview

This project demonstrates the integration of additive manufacturing, mechanical assembly, embedded programming and human-operated motion control. An ESP32 drives five positioning/orientation joints and a geared two-finger gripper through six independent 50 Hz PWM outputs. Two analog joysticks provide proportional movement in two selectable modes.

The repository brings together the mechanical print files, electronics configuration, working firmware, build documentation and photographs of the physical prototype. Stable V1 is the sketch successfully operated by the builder; its calibration is specific to this assembly.

## Contents

- [Features](#features)
- [System architecture](#system-architecture)
- [Hardware requirements](#hardware-requirements)
- [3D printing and assembly](#3d-printing-and-assembly)
- [Electrical connections](#electrical-connections)
- [Firmware setup](#firmware-setup)
- [Operating controls](#operating-controls)
- [Servo calibration](#servo-calibration)
- [Documentation and budget](#documentation-and-budget)
- [Project gallery](#project-gallery)
- [Troubleshooting and safety](#troubleshooting-and-safety)
- [Repository structure](#repository-structure)
- [Roadmap](#roadmap)
- [Credits and licensing](#credits-and-licensing)

## Features

- Six independently controlled positional servos: base, shoulder, elbow, wrist roll, wrist pitch and claw.
- Two joystick modes with variable-speed manual movement and a dedicated claw button.
- Automatic joystick center calibration, 300-count dead zone and debounced buttons.
- Per-axis re-centering after mode changes to reduce unintended movement.
- Separate current and target PWM values, per-joint speed limits and smooth command ramping.
- Sequential servo initialization and a predefined startup pose.
- Serial commands for home, stop, claw positioning and diagnostic readings.
- Native ESP32 LEDC PWM; no additional servo-control library required.

## System architecture

```mermaid
flowchart LR
    J1[Joystick 1] -->|X, Y, switch| ESP[ESP32 DevKit]
    J2[Joystick 2] -->|X, Y, switch| ESP
    PC[USB / Serial Monitor] <-->|Commands and diagnostics| ESP
    ESP --> CTRL[Mode selection and target ramping]
    CTRL -->|50 Hz PWM| B[Base]
    CTRL -->|50 Hz PWM| S[Shoulder]
    CTRL -->|50 Hz PWM| E[Elbow]
    CTRL -->|50 Hz PWM| WR[Wrist roll]
    CTRL -->|50 Hz PWM| WP[Wrist pitch]
    CTRL -->|50 Hz PWM| G[Claw]
```

| Parameter | Configuration |
|---|---|
| Controller | 30-pin ESP32 DevKit |
| Firmware | Arduino C++, ESP32 core 3.x (builder used 3.3.7) |
| Actuation | Five arm joints + one gripper actuator |
| Input | Two analog joysticks with push buttons |
| PWM | 50 Hz, 16-bit LEDC |
| Serial interface | 115200 baud |
| Manufacturing | FDM 3D printing, PLA |
| Reference design reach | 344.1 mm horizontal; 494.1 mm upright height |
| Reference payload target | 75 g; not independently measured on this prototype |

## Hardware requirements

| Component | Qty. | Purpose |
|---|---:|---|
| ESP32 DevKit (30-pin) | 1 | Main controller |
| MG995 positional servo | 3 | Base, shoulder, elbow |
| SG90S / MG90S-class positional micro servo | 3 | Wrist and gripper mechanisms |
| Five-pin analog joystick | 2 | Manual control |
| Regulated 5 V servo supply | 1 | Size for combined peak demand; 10 A suggested as a design allowance |
| USB data cable | 1 | Programming and ESP32 power |
| Printed arm components | 23 reference pieces | Structural parts and gripper |
| Controller enclosure | 1 set | Joystick mounting |
| Fasteners, servo horns, wire extensions, rated distribution and fuse | As required | Mechanical and electrical assembly |

Check the actual servo labels and voltage/current specifications before purchasing. The reference design specifies SG90S micro servos; the prototype gripper photo appears to show an MG90S.

## 3D printing and assembly

### Download the models

Browse the [STL files](hardware/stl/) and consult the [printed-parts catalogue](hardware/printed-parts.csv) for part quantities. The reference arm design uses 18 distinct STL models to produce 23 components, with a separate joystick enclosure. Check the uploaded file list against the catalogue before printing; editable CAD, G-code and enclosure models are not assumed to be included.

<img src="assets/photos/printed-parts.jpg" alt="Original photograph of printed robotic arm parts" width="430">

### Recommended slicer settings

| Setting | Starting value |
|---|---|
| Filament | PLA |
| Nozzle | 0.4 mm |
| Layer height | 0.20 mm |
| Walls | 4 |
| Infill | 30–40%; increase locally if appropriate for loaded parts |
| Bed size | At least 180 × 180 mm, subject to model orientation |
| Temperature | Use filament manufacturer's profile |
| Supports | As required by part geometry and slicer preview |

These are suggested settings, not measured production parameters. Inspect fits, gear teeth, holes and structural layers before assembly.

### Assembly sequence

1. Print and inspect the parts; remove supports and clean mating surfaces.
2. Assemble the pedestal and rotating platform, then install the base servo.
3. Install the shoulder, upper arm and elbow/forearm mechanisms.
4. Assemble wrist roll, wrist pitch and the geared gripper.
5. Mount the joystick modules and ESP32 in the controller arrangement.
6. Route servo wiring with adequate slack at every moving joint and secure connections.
7. Complete wiring, support the arm, then calibrate and test one joint at a time.

For a new build, align unloaded horns to known references before assembly. Do not reset the already-calibrated prototype horns to 90°. See the [Technical Build Manual](docs/Robotic_Arm_Technical_Documentation.pdf) for illustrated instructions.

## Electrical connections

### Servo signal pins

| Joint | ESP32 GPIO |
|---|---:|
| Base rotation | 13 |
| Shoulder | 14 |
| Elbow / forearm | 27 |
| Wrist roll | 26 |
| Wrist pitch | 25 |
| Claw | 33 |

Connect servo positive leads to the regulated external 5 V distribution and negative leads to its ground. Connect that ground to ESP32 GND. Each servo signal has its own GPIO.

### Joystick connections

| Pin | Joystick 1 | Joystick 2 |
|---|---|---|
| VCC | 3V3 | 3V3 |
| GND | GND | GND |
| VRx | GPIO 34 | GPIO 36 (VP) |
| VRy | GPIO 35 | GPIO 39 (VN) |
| SW | GPIO 32 | GPIO 23 |

```mermaid
flowchart LR
    USB[USB power] --> ESP[ESP32]
    ESP -->|3.3 V and GND| J[Two joysticks]
    J -->|Analog inputs and switches| ESP
    ESP -->|Six separate PWM signals| M[Six servos]
    PSU[Regulated 5 V supply] -->|Fused power distribution| M
    PSU ---|Shared ground| ESP
```

> [!WARNING]
> Do not power the six servos from the ESP32 or a small solderless breadboard. Never connect a 9 V adapter directly to the servos. Power joysticks from 3.3 V to protect ESP32 analog inputs. Leave external +5 V disconnected from VIN while USB powers the board unless its power-path design explicitly supports simultaneous sources. Use appropriate wire sizes, connectors and overcurrent protection.

## Firmware setup

Clone the repository:

```bash
git clone https://github.com/naman2024a6r047/Robotic-Arm.git
cd Robotic-Arm
```

Alternatively, use GitHub's **Code → Download ZIP** option.

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. Install **esp32 by Espressif Systems** in Boards Manager (core 3.x).
3. Open [RoboticArm_Stable_V1.ino](firmware/RoboticArm_Stable_V1/RoboticArm_Stable_V1.ino).
4. Select **ESP32 Dev Module** and the correct COM port.
5. Disconnect servo power, support the arm and upload the sketch.
6. Keep both joysticks centered at initialization. With the arm supported and the workspace clear, supply servo power and check the startup position.
7. Open Serial Monitor at **115200 baud** and confirm the `READY` message.

The sketch directly commands its configured home pulses at startup. If the arm is away from home, it may move suddenly. Do not operate with an initialization failure.

## Operating controls

<img src="assets/photos/dual-joystick-controller.jpg" alt="Physical dual joystick controller" width="380">

| Input | Mode 1 — Arm | Mode 2 — Wrist |
|---|---|---|
| Joystick 1 X | Base rotation | Wrist roll |
| Joystick 1 Y | Shoulder | Wrist pitch |
| Joystick 2 X | Wrist roll | Unassigned |
| Joystick 2 Y | Elbow / forearm | Elbow / forearm |
| Joystick 1 button | Switch mode | Switch mode |
| Joystick 2 button | Toggle claw | Toggle claw |

Mode 1 is selected at startup. After switching modes, return the joystick axes to center before moving again. Small deflections produce slower commands; larger deflections produce faster commands. Releasing the joystick holds the commanded target. Physical directions depend on mounting and axis polarity.

### Serial commands

| Command | Action |
|---|---|
| `O` | Open claw |
| `C` | Close claw |
| `+` | Increase claw pulse by 50 µs (toward closed) |
| `-` | Decrease claw pulse by 50 µs (toward open) |
| `H` | Move targets toward home |
| `X` | Stop current commanded ramp; re-center sticks before resuming |
| `P` | Display PWM positions, targets, ADC readings and buttons |

`X` is not a physical emergency stop. Home motion is not collision-aware and may be overridden by joystick movement after re-centering.

## Servo calibration

These values match Stable V1, with PWM widths in microseconds and speeds in microseconds per second.

| Joint | Minimum (µs) | Home (µs) | Maximum (µs) | Speed (µs/s) |
|---|---:|---:|---:|---:|
| Base | 600 | 1406 | 2400 | 600 |
| Shoulder | 1050 | 1667 | 1950 | 450 |
| Elbow | 800 | 1333 | 2200 | 500 |
| Wrist roll | 600 | 1750 | 2400 | 800 |
| Wrist pitch | 800 | 1667 | 2200 | 700 |
| Claw | 500 | 1100 | 1100 | 700 |

```cpp
const int HOME_US[6] = {1406, 1667, 1333, 1750, 1667, 1100};
const int CLAW_OPEN = 500;
const int CLAW_CLOSED = 1100;
```

The claw endpoints were established on the builder's prototype. Other values are programmed limits, not independently verified mechanical endpoints. Standard three-wire servos do not report shaft position to the ESP32. Calibrate a new build before using wide ranges; do not assume 360° rotation or measured angle feedback.

To adapt the sketch, back up Stable V1, adjust `MIN_US`, `MAX_US`, `HOME_US`, `SPEED` and `JOY_DIR` as required, and keep claw endpoints consistent with the limits and home position.

## Documentation and budget

| Resource | Description |
|---|---|
| [Technical Build Manual](docs/Robotic_Arm_Technical_Documentation.pdf) | Printing, parts, assembly, wiring and full firmware |
| [Controls Manual](docs/Robotic_Arm_Controls_Manual.pdf) | Joystick diagrams, claw controls and diagnostics |
| [Costing Report](docs/Robotic_Arm_Costing_Report.pdf) | Component price references and printing estimates |
| [Printed-parts catalogue](hardware/printed-parts.csv) | Reference part quantities |
| [STL directory](hardware/stl/) | Mechanical print models |

| Expense | Estimated INR |
|---|---:|
| Purchased components and accessories | ₹5,228 |
| In-house 3D printing | ₹935 |
| **Estimated total** | **₹6,163** |
| Total with 10% contingency | ₹6,779 |

These are December 2026 estimates based on tracked Amazon India listings and assumed printing consumption, not invoices or live checkout prices.

## Project gallery

Original photographs of the physical prototype.

| Upright configuration | Extended configuration |
|:---:|:---:|
| <img src="assets/photos/upright-arm.jpg" alt="Upright robotic arm" width="310"> | <img src="assets/photos/extended-arm.jpg" alt="Extended robotic arm" width="310"> |
| **Gripper near closed** | **Gripper open** |
| <img src="assets/photos/gripper-closed.jpg" alt="Near closed claw" width="310"> | <img src="assets/photos/gripper-open.jpg" alt="Open claw" width="310"> |

More views: [Prototype photographs](assets/photos/).

## Troubleshooting and safety

| Symptom | Checks |
|---|---|
| Claw does not respond | Check GPIO 33, external supply, shared GND, `O` / `C` and `P` readings. |
| Restricted joint travel | Check PWM limits and physical clearance; do not force the joint. |
| Servo buzzes or overheats | Stop, disconnect power if necessary, and inspect binding, load and endpoints. |
| Joystick does not respond | Check 3.3 V, wiring, selected mode and center readings; re-center the stick. |
| ESP32 resets or servos twitch | Check voltage under load, current capacity and ground connections. |
| Sudden startup movement | Verify home calibration and support the arm before supplying power. |

Keep hands clear of the gripper and moving joints. Secure the base, support the arm when power is removed, and provide an accessible physical servo-power disconnect. A working prototype is not a safety-certified machine.

## Repository structure

```text
Robotic-Arm/
├── README.md
├── assets/
│   └── photos/                   # Prototype photographs
├── docs/
│   ├── Robotic_Arm_Technical_Documentation.pdf
│   ├── Robotic_Arm_Controls_Manual.pdf
│   └── Robotic_Arm_Costing_Report.pdf
├── firmware/
│   └── RoboticArm_Stable_V1/
│       └── RoboticArm_Stable_V1.ino
└── hardware/
    ├── printed-parts.csv
    └── stl/                      # 3D printing files
```

## Roadmap

- [x] Mechanical prototype and dual-joystick controller
- [x] Working six-servo firmware and claw calibration
- [x] Technical, controls and costing documents
- [x] STL upload (reported by the builder)
- [ ] Demonstration video
- [ ] Measured joint travel and payload validation
- [ ] Teach-and-replay using commanded positions
- [ ] Wireless control interface
- [ ] Improved startup interlocks and physical emergency stop

## Credits and licensing

**Project builder:** [Naman — GitHub](https://github.com/naman2024a6r047), responsible for this prototype's fabrication, integration, calibration and project documentation.

**Mechanical reference:** The supplied `Robotic_Arm_Assembly_Guide.pdf`. The original designer and redistribution terms have not yet been identified. Some build manual illustrations are derived from that reference or AI-assisted image edits. See [Espressif LEDC documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/api/ledc.html) for the PWM API.

No repository-wide license is currently declared. Public access does not itself grant reuse or redistribution rights. Confirm the original design attribution and permission for the STL files and reproduced diagrams; remove or restrict any material that cannot be distributed. Add suitable license notices only where the relevant rights are established.

---

<div align="center">

**Designed to learn. Built to move.**

If this project is useful to you, consider starring the repository.

</div>
