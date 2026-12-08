# ENGR-101 Portfolio – Introduction to Engineering

**Dylan Hurtado** · College of the Canyons · Summer 2026
Computer Engineering major (planned transfer: Fall 2028)

This repo collects my work from ENGR-101 (Introduction to Engineering): 3D design, AutoCAD drawings, Arduino electronics labs, and a remote-controlled robot car that combines everything I learned.

---

## ⭐ Featured Project: IR Remote-Controlled Robot Car

A two-motor robot car that I drive with a handheld infrared (IR) remote.

<p align="center">
  <img src="06_Photos_and_Video/RC_Car_Build.jpg" width="300" alt="Robot car build: Elegoo Uno R3 on a LEGO chassis">
  <img src="06_Photos_and_Video/RC_Car_Demo.webp" width="270" alt="Robot car driving">
</p>

**What it does**
- Reads button presses from an IR remote using an IR receiver on pin 2
- Decodes the remote's NEC protocol signals with the `IRremote` library
- Maps buttons to five commands: **forward, backward, left, right, stop**
- Drives two DC motors through an L298N motor driver module using 6 control pins (direction + enable on each side)
- Built on a LEGO chassis with an Elegoo Uno R3 and battery power, so it runs untethered
- Turns by spinning one side forward and the other backward

**How I built it**
1. **Learned each piece separately first:** DC motor control (Lab: `DC_Motor`), then reading the IR remote and printing the codes to the Serial Monitor.
2. **Mapped the remote:** found the hex code for each button (for example, `0x46` = forward, `0x15` = back, `0x45` = stop).
3. **Wrote a `motors_set(state)` function** that sets the direction pins for each movement and disables the motors to stop.
4. **Tested IR decoding in the Wokwi simulator** with an IR-remote example project (see `wokwi-project.txt`).
5. **Iterated:** the `drafts/` folder shows earlier versions. The final version (`final_IR-Remote/IR-Remote.ino`) cleans up the code into separate functions for reading the remote and setting the motors.

**Skills:** C/C++ on Arduino, mechanical assembly, digital I/O, motor drivers, IR communication protocols, debugging with the Serial Monitor, circuit simulation

**Wiring model** (parts and wire colors match the real build; pins from the final code):

![Wiring model](03_RC_Car/wiring_model.png)

A simpler schematic version is in `03_RC_Car/wiring_diagram.png`.

📹 Full demo video: `06_Photos_and_Video/RC_Car_Demo.mp4`

---

## Arduino Labs

| Lab | What it does | Skills |
|---|---|---|
| **Thermometer** (`02_Arduino_Labs/Thermometer`) | Reads a thermistor, converts the reading to temperature with the Steinhart-Hart equation, shows °F on a 16×2 LCD, and switches two outputs on when it's above 85°F | Analog input, sensor math, LCD output, threshold control |
| **LCD Display** (`02_Arduino_Labs/LCD_Display`) | Wires a 16×2 LCD (HD44780) and prints custom text | Parallel LCD wiring, `LiquidCrystal` library |
| **DC Motor** (`02_Arduino_Labs/DC_Motor`) | Controls a motor with an L293D driver chip: forward/reverse, fast vs. slow stop, and PWM speed control | H-bridge motor control, PWM |

---

## 3D Design (Tinkercad)

| Design | Files |
|---|---|
| Ruler – Measuring Lengths | `01_3D_Design/Ruler - Measuring Lengths.png` |
| Measuring Cup – Measuring Volumes | `01_3D_Design/Measuring Cup - Measuring Volumes.stl` (3D model) |
| Wearable UV sensor necklace (Lab 5) – "XO" pendant with a heart loop, designed in Tinkercad and 3D printed in PLA (photo below) | `01_3D_Design/Wearable - UV Sensor Necklace.stl` (3D model), `01_3D_Design/Wearable.png`, `06_Photos_and_Video/XO_Keychain_Tinkercad.jpg` |

<p align="center"><img src="06_Photos_and_Video/XO_Necklace_3D_Printed.jpg" width="300" alt="3D-printed XO necklace"></p>

GitHub shows `.stl` files as an interactive 3D view: click one to spin the model around.

**Skills:** 3D modeling, designing for 3D printing, measurement and scale, choosing print materials (PLA, PETG, ABS, PC, carbon fiber)

---

## Water Filtration Build

<p align="center"><img src="06_Photos_and_Video/Water_Filter.jpg" width="300" alt="Layered bottle water filter"></p>

A gravity-fed water filter made from an upside-down plastic bottle packed with layers of filter media, including charcoal and cotton. Dirty, green-tinted water poured in the top came out clear in the beaker below.

**Skills:** design under material constraints, prototyping, testing and observation

---

## AutoCAD Drawings

<img src="05_AutoCAD_Drawings/Plate%20with%206%20Holes%20-%20Preview.png" width="420" alt="AutoCAD plate drawing">

A fully dimensioned 2D engineering drawing of a 6.000" × 4.000" plate with six Ø0.500" holes, R0.500 cutouts and a 0.500" offset inner profile, made in AutoCAD. The folder also has the `.dwg` source files for this drawing and two earlier practice parts.

**Skills:** AutoCAD, engineering drawing standards, dimensioning and tolerancing basics

---

## Lab Reports & Data

- **Lab 5 – 3D Modeling & Printing** (PDF): post-lab analysis of the wearable UV sensor prototype and a comparison of 3D printing materials (PLA, PETG, ABS, PC, carbon fiber)
- **Lab 6** (Excel): the raw washer measurements and the formulas behind the inspection report
- **Ozone data** – environmental data spreadsheet
- **Helping Hands Inspection Report** (PDF + Word): pre-production inspection of 50 stainless steel washers measured with a digital caliper; mean, median, mode, min, max and standard deviation vs. tolerance, with box plots. Result: all parts in spec

---

## Folder Guide

```
ENGR-101 Portfolio/
├── 01_3D_Design/            Tinkercad models and screenshots
├── 02_Arduino_Labs/         Thermometer, LCD, DC motor code
├── 03_RC_Car/
│   ├── final_IR-Remote/     Final robot car code + Wokwi link
│   ├── wiring_model.png     Picture-style wiring model
│   ├── wiring_diagram.png   Schematic version
│   └── drafts/              Earlier versions
├── 04_Lab_Reports_and_Data/ Lab reports and data sheets
├── 05_AutoCAD_Drawings/     2D engineering drawings (PDF + .dwg)
└── 06_Photos_and_Video/     Build photos, car demo video and animated preview
```

---

## What's Next
- Add an ultrasonic sensor so the car avoids obstacles on its own
- Switch from IR to Bluetooth control from my phone
- 3D print a custom body and sensor mounts for the car
- Move on to FPGA / digital logic projects
