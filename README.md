# 🤖 Zeven — SLRC 2025 Autonomous Robot 🏆

> A fully autonomous robot that runs the entire **Sri Lanka Robotics Challenge (SLRC) 2025 — University Category** arena on its own: grid line-following, colour-sorted ball handling, barcode (binary) decoding, box collection with a gripper arm, a 20° ramp, and a water-transfer task. Built by **Team ZEVEN (University of Moratuwa)** — which **won the University Category** as first-semester undergraduates in their very first university competition.

![Result](https://img.shields.io/badge/🏆_University_Category-Champions-gold) ![Prize](https://img.shields.io/badge/Prize-Rs_150%2C000-gold) ![Team](https://img.shields.io/badge/Team-ZEVEN-orange) ![University](https://img.shields.io/badge/University_of-Moratuwa-8A1538)

![Platform](https://img.shields.io/badge/Arduino_Mega-ATmega2560-00979D) ![Steppers](https://img.shields.io/badge/NEMA_17_%2B_A4988-blue) ![Colour](https://img.shields.io/badge/TCS34725_Colour-blue) ![IMU](https://img.shields.io/badge/GY--521_IMU-blue) ![Proximity](https://img.shields.io/badge/APDS9960_%2B_Ultrasonic-blue) ![OLED](https://img.shields.io/badge/SSD1306_OLED-blue) ![CAD](https://img.shields.io/badge/Fusion_360_%7C_Laser--cut_%7C_3D_Printed-informational)

<p align="center">
  <img src="images/arena_grand_finale.jpg" alt="Zeven on the SLRC 2025 Grand Finale arena" width="760"><br>
  <em>Zeven on the SLRC 2025 Grand Finale arena. Photo: Banula Balasooriya.</em>
</p>

---

## Overview

**SLRC** (the Sri Lanka Robotics Challenge, organised by the ENTC, University of Moratuwa) sets a multi-task arena that a robot must complete **fully autonomously** — no remote control. **Zeven** navigates a line-grid course and chains six tasks end to end: moving and sorting coloured balls, decoding a barcode into a number, collecting boxes with a gripper arm, climbing a ramp, and transferring water to a target.

Team **ZEVEN** took this on as **first-semester undergraduates** at the University of Moratuwa, in our first-ever university competition — and finished as **University Category Champions (Rs 150,000)**.

My contribution: I worked on the **firmware and the robot's electronics and mechatronic integration** alongside the team, which handled mechanical design, fabrication and the full build.

🎓 First university competition · 🥇 Champions · 💰 Rs 150,000

## The tasks

The firmware runs as a single **state machine** ([`firmware/zzMain/zzMain.ino`](firmware/zzMain/zzMain.ino)) that steps through the arena task by task:

1. **Grid navigation & ball sorting** — follow the line grid row by row, detect coloured markers, pick up balls with the arm, read each ball's colour, and sort it left/right by colour into the correct bay.
2. **Lane sweep (Task 2)** — sweep the lanes using ultrasonic/proximity ranging and encoder-counted distance to find and approach the target.
3. **Barcode decode (Task 3)** — drive across a striped barcode, time the dark/light bands with the IR array, and reconstruct a **4-bit binary number** that drives later decisions (odd/even parity selects which bay to use).
4. **Box collection (Task 4)** — search a grid of positions with 45°/90° scans, approach a box by proximity, check its colour, and grab the correct one with the gripper.
5. **Ramp & relocation (Task 5)** — climb the **20° ramp** and place items, using the arm as a movable counterweight to shift the centre of gravity and keep traction.
6. **Water transfer (Task 6)** — read the final ball colours, then run a **submersible pump** to transfer water from the reservoir to the target before signalling completion.

## How Zeven works

### Sensing
- **IR line-sensor array** — row/junction detection drives all grid navigation and the barcode decode (bands are timed as the robot drives over them).
- **TCS34725 colour sensor** with **FastLED** illumination — reads ball, box and marker colours under controlled lighting.
- **APDS9960** proximity + **HC-SR04 ultrasonic** sonar — ranging for walls, boxes and lane edges.
- **GY-521 (MPU6050) IMU** — orientation reference for turns and the ramp.
- **SSD1306 128×32 OLED** — live state, decoded values and debug readouts during runs.

### Motion
- **NEMA 17 stepper motors** driven through **A4988**-style STEP/DIR/ENABLE drivers, with **software acceleration/deceleration ramps** and enable-based coasting.
- The team started with **DC gear motors + encoders**, but even after extensive PID tuning they couldn't hold position accurately — switching to steppers gave the precise, repeatable motion the tasks needed.
- Calibrated **step-counted moves and turns** (45° / 90° / 180°) give odometry without needing encoders.

### Manipulation
- A **gripper arm** on servos picks up balls and boxes; a **sorting servo** routes balls left/right by colour.
- The gripper evolved from a **lead-screw linear rail** (heavy, unstable) to a **lighter fixed gripper** that proved more reliable.
- A **submersible pump** handles the water-transfer task — a single pump with an extended tube, chosen over on-board tanks to save weight and complexity.

## Mechanical design

- All mechanical parts designed in **Fusion 360**, with **custom 3D-printed components** and a **laser-cut Perspex chassis** — light, rigid, and modular so sub-assemblies could be swapped during debugging.
- **Larger, grippier custom wheels** cut slippage and improved control on sudden turns and the ramp.
- For the **20° ramp**, the bottom plate was raised for ground clearance and the arm doubled as a **movable counterweight** to shift the centre of gravity forward and prevent tipping.

<p align="center">
  <img src="images/robot_gripper_detail.jpg" alt="Zeven — gripper arm, stepper driver and water reservoir" width="440">
  <img src="images/robot_side.jpg" alt="Zeven — side view with pump tubing and ultrasonic sensors" width="440"><br>
  <em>Left: the gripper arm, A4988 driver and water reservoir. Right: side view with the pump tubing, drive wheel and ultrasonic sensors.</em>
</p>

## 🏆 Recognition

- 🥇 **Champions — SLRC 2025, University Category** (Rs 150,000), organised by the ENTC, University of Moratuwa.
- Achieved as **first-semester undergraduates** in the team's first university competition.

<p align="center">
  <img src="images/champions_team.jpg" alt="Team ZEVEN — SLRC 2025 University Category Champions" width="440"><br>
  <em>Team ZEVEN — SLRC 2025 University Category Champions.</em>
</p>

## What I learned

- **Pick the actuator that matches the tolerance.** No amount of PID tuning made the DC-gearmotor + encoder drive repeatable enough; moving to steppers solved the accuracy problem outright.
- **Lighter and simpler wins.** Both the gripper (lead-screw → fixed) and the water system (tanks → one pump) got more reliable by removing weight and moving parts.
- **Design for debugging.** A modular, laser-cut chassis let us swap sub-assemblies fast — which mattered under competition time pressure.

## 📂 Repository contents

- [`firmware/zzMain/`](firmware/zzMain) — the competition firmware: the [`zzMain.ino`](firmware/zzMain/zzMain.ino) state machine plus per-subsystem modules (`Motor`, `Servo`, `ColorSensor`, `IRSensor`, `Sonar`, `WaterPump`, `I2C`, `IO`)
- [`firmware/test_sketches/`](firmware/test_sketches) — bring-up sketches used to validate each subsystem on its own (colour sensor, I²C/OLED, IO, IR panel, motor encoder)
- [`docs/`](docs) — the official SLRC 2025 University Category rulebook (task specifications)

> Firmware targets an **Arduino Mega (ATmega2560)**. Open `firmware/zzMain/zzMain.ino` in the Arduino IDE (all `.ino` files in that folder compile together as one sketch). Dependencies: `Adafruit_SSD1306`, `Adafruit_GFX`, `Adafruit_TCS34725`, `SparkFun_APDS9960`, `FastLED`, `GY521`.

---

### Team ZEVEN
Thisulaka Gunaweera · Mindiya Karunasinghe · Lahiru Perera · Isath Manvidu · Ravitha Perera
