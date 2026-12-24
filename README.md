# Gyroscope-Based Real-Time Air Mouse Using ESP32

A touch-free, wireless human-computer interaction (HCI) device built with an **ESP32 microcontroller** and an **MPU-6050 gyroscope/accelerometer sensor**. This project enables real-time cursor movement, clicking, and scrolling via **Bluetooth Low Energy (BLE) HID**, operating seamlessly across Windows, macOS, and Linux without requiring a physical surface.

---

## Table of Contents
- [Overview and Objectives](#overview-and-objectives)
- [Features](#features)
- [System Architecture and Working Principle](#system-architecture-and-working-principle)
- [Hardware Components](#hardware-components)
- [Software Implementation](#software-implementation)
- [Applications](#applications)
- [Future Improvements](#future-improvements)
- [Project Team](#project-team)

---

## Overview and Objectives

Traditional mice require a flat surface to operate. This **Air Mouse** tracks hand orientation in 3D space (yaw and pitch) using the MPU-6050 sensor, processes the motion data on the ESP32, and transmits standard HID mouse commands wirelessly via Bluetooth Low Energy (BLE) for low power consumption and high portability.

**Key Objectives:**
- Develop a touch-free cursor control system.
- Implement real-time motion tracking using a gyroscope and accelerometer.
- Create a low-cost and portable alternative to traditional mouse devices.
- Explore modern HCI technologies using embedded systems.

---

## Features

- **Real-Time Cursor Movement:** Smooth X and Y cursor tracking driven by hand pitch and yaw/roll movements.
- **Wireless Operation (BLE HID):** Connects directly to Bluetooth-enabled devices without a USB dongle.
- **Cross-Platform Compatibility:** Supports **Windows, macOS, and Linux**.
- **Full Mouse Controls:** Dedicated tactile pushbuttons for Left Click, Right Click, Scroll Up, and Scroll Down.
- **Portable and Low-Cost:** Powered by a generic 5V power bank and built on a compact breadboard setup.

---

## System Architecture and Working Principle

1. **Motion Detection:** The **MPU-6050** sensor reads both linear acceleration and angular velocity (yaw and pitch).
2. **Data Acquisition:** The **ESP32** reads raw sensor data over the **I2C** communication bus.
3. **Data Processing and Filtering:** Raw values are converted and stabilized using filtering (Complementary/Kalman filter) before being mapped to cursor coordinates.
4. **Wireless Transmission:** Acting as a **BLE HID** device, the ESP32 sends cursor movement, click, and scroll events to the host computer.

*(Note: Place your breadboard top-view and circuit diagram images in an `assets/` directory in your repository and link them using `![Top View](assets/top_view.png)` and `![Circuit Diagram](assets/circuit_diagram.png)`.)*

---

## Hardware Components

- **ESP32 DevKit V1 (CP2102)** × 1
- **MPU-6050 Gyro/Accelerometer Module** × 1
- **Breadboard (830 Points)** × 1
- **Pushbuttons (Tactile Switch)** × 4
- **Jumper Wires (60 pcs Bundle)** × 1
- **Power Bank (Basic 5000mAh – 10000mAh)** × 1
- **Data Cable** × 1

---

## Software Implementation

The firmware is developed using the **Arduino IDE**.

### Key Firmware Features
- **Deadzone:** Filters out minor hand tremors to prevent unwanted cursor drift.
- **Speed Factor:** Adjusts cursor sensitivity.
- **Scroll Interval:** Throttles scroll inputs to prevent excessive scrolling.
- **Connection Guard:** Ensures mouse commands are only transmitted when a BLE host is actively connected.

### Core Functions Used
- `Wire.begin()` — Initializes I2C communication with the MPU-6050.
- `bleMouse.begin()` — Starts the Bluetooth Low Energy HID Mouse service.
- `bleMouse.move()` — Sends relative X/Y cursor movement coordinates to the computer.

### Getting Started
1. Install the **Arduino IDE** and add ESP32 board support.
2. Install the required libraries (e.g., `ESP32 BLE Mouse`, `Wire`).
3. Wire the MPU-6050 (VCC, GND, SDA, SCL) and the 4 tactile pushbuttons to the ESP32 according to the circuit diagram.
4. Upload the `.ino` sketch to the ESP32 DevKit V1.
5. Pair your computer with the ESP32 via Bluetooth to begin operation.

---

## Applications

- Presentation control
- Smart classrooms
- Media and Smart TV navigation
- Accessibility for physically challenged users
- Gaming and AR/VR systems

---

## Future Improvements

- Add a magnetometer for improved absolute accuracy and yaw drift reduction.
- Implement haptic feedback.
- Improve gesture recognition.
- Integrate a dedicated rechargeable battery system.
- Enhance Bluetooth security.

---

## Project Team

- **Rafayet Ahammad**
- **Tasnimul Hasan** 
- **Mohammad Mohibbul Hasan**
- **Zilani Atikur Rahman Mondol**
- **Muhammad Abir Mahmud**
