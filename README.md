<div align="center">

# ESP32 Bluetooth RC Car Firmware

**Arduino C++ firmware for an ESP32 wireless robotic car using classic Bluetooth Serial (`BluetoothSerial` SPP) and an L298N dual H-bridge motor driver with hardware LEDC PWM speed modulation.**

[![ESP32](https://img.shields.io/badge/MCU-ESP32%20Classic%20BT-E7352C?style=for-the-badge&logo=espressif&logoColor=white)](Car/Car.ino)
[![Driver](https://img.shields.io/badge/Motor%20Driver-L298N%20Dual%20H--Bridge-10b981?style=for-the-badge)](Car/Car.ino)
[![API](https://img.shields.io/badge/Arduino%20ESP32-Core%203.x%20LEDC-38bdf8?style=for-the-badge&logo=arduino&logoColor=white)](Car/Car.ino)

[View Firmware (`Car/Car.ino`)](Car/Car.ino)

</div>

---

## Overview

[`Car/Car.ino`](Car/Car.ino) advertises the ESP32 over classic Bluetooth Serial Profile (`SPP`) under the device name **`ESP32_Bluetooth_Car`**, receives single-character control commands from any standard Bluetooth RC controller app, and drives four DC motors wired across an **L298N** dual H-bridge at `5 kHz` 8-bit PWM (`0–255`).

### Control Flow

```mermaid
flowchart LR
  App["Mobile Bluetooth RC App<br/>Pair: ESP32_Bluetooth_Car"] -->|BT SPP Serial| ESP["ESP32 Firmware (Car.ino)<br/>Command & Speed Parser"]
  ESP -->|8-bit 5kHz LEDC PWM<br/>ENA=14 · ENB=32| L298N["L298N Dual H-Bridge<br/>IN1..IN4 (GPIO 27,26,25,33)"]
  L298N --> Motors["Left & Right Drive Motors"]
```

---

## Hardware Wiring (GPIO Pinout)

| L298N Pin | ESP32 GPIO | Direction Function | PWM Spec |
|---|---|---|---|
| **`ENA`** | `GPIO 14` | Left Motor Bank Speed | `5000 Hz`, 8-bit (`0–255`) via `ledcAttach` |
| **`IN1`** | `GPIO 27` | Left Motor Forward | Digital `OUTPUT` |
| **`IN2`** | `GPIO 26` | Left Motor Reverse | Digital `OUTPUT` |
| **`IN3`** | `GPIO 25` | Right Motor Forward | Digital `OUTPUT` |
| **`IN4`** | `GPIO 33` | Right Motor Reverse | Digital `OUTPUT` |
| **`ENB`** | `GPIO 32` | Right Motor Bank Speed | `5000 Hz`, 8-bit (`0–255`) via `ledcAttach` |

---

## Bluetooth Command Protocol

| Command Char | Action | Motor Pin States (`IN1, IN2, IN3, IN4`) |
|---|---|---|
| `'F'` | Move Forward | `HIGH, LOW, HIGH, LOW` (`ENA = ENB = motorSpeed`) |
| `'B'` | Move Backward | `LOW, HIGH, LOW, HIGH` (`ENA = ENB = motorSpeed`) |
| `'L'` | Turn / Pivot Left | `LOW, HIGH, HIGH, LOW` (`ENA = ENB = motorSpeed`) |
| `'R'` | Turn / Pivot Right | `HIGH, LOW, LOW, HIGH` (`ENA = ENB = motorSpeed`) |
| `'S'` | Stop All Motors | `LOW, LOW, LOW, LOW` (`ENA = ENB = 0`) |
| `'0' – '9'`, `'q'` | Set Speed Grade (Default `200`) | `'0'=0`, `'1'=80`, `'2'=100`, `'3'=120`, `'4'=140`, `'5'=160`, `'6'=180`, `'7'=200`, `'8'=220`, `'9'=240`, `'q'=255` |

> Note: Speed characters update `motorSpeed` for the next motion command; send `'F'/'B'/'L'/'R'` again to apply the updated duty cycle while already moving.

---

## Repository Structure

```text
Bluetooth-Car/
├── Car/
│   └── Car.ino    # ESP32 BluetoothSerial + L298N PWM firmware
└── README.md
```

---

## Getting Started

1. Open [`Car/Car.ino`](Car/Car.ino) in **Arduino IDE** with **ESP32 Arduino Core 3.x** installed *(uses Core 3.x `ledcAttach(pin, freq, res)` API rather than legacy `ledcSetup`/`ledcAttachPin`)*.
2. Select your ESP32 board (with Classic Bluetooth enabled, e.g., **ESP32 Dev Module**), upload, and open Serial Monitor at **`115200` baud** if debugging.
3. Pair your smartphone with **`ESP32_Bluetooth_Car`** and connect via any Bluetooth RC Controller / Serial Terminal app.

---

## Author

**Mohamed Emad Fawzy**  
GitHub: [@Mo-3mad](https://github.com/Mo-3mad) · LinkedIn: [moo-emad](https://linkedin.com/in/moo-emad)
