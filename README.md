# Dual-MCU Robotic Controller: Arduino Uno (Sensor) & ESP32 (Actuator)

This project implements a distributed system architecture to control **3 Stepper Motors (28BYJ-48 via ULN2003 drivers)** and **1 Servo Motor** directly using an ESP32, eliminating the need for shift registers.

---

## 📂 Project Structure

```text
my-robot-project/
├── uno-r3/         # Code for Arduino Uno R3 (Sensor Node)
│   └── uno-r3.ino
├── esp32/            # Code for ESP32 (Motor & Servo Controller)
│   └── esp32.ino
└── README.md                    # Documentation & Wiring Guide

```

---

## 🔌 Wiring & Pinout Guide

### 1. Serial Communication & Common Ground (Mandatory)

Both microcontrollers must share a common ground reference so that UART serial signals are read accurately.

| Arduino Uno R3 | Connect To | ESP32 | Notes |
| --- | --- | --- | --- |
| **TX (Pin 1)** | $\rightarrow$ | **RX2 (GPIO 16)** | Sends CSV data from Uno to ESP32 *(Use a 5V-to-3.3V logic level converter or voltage divider to protect the ESP32 pin)* |
| **GND** | $\rightarrow$ | **GND** | **Common Ground** (Must be connected together) |

---

### 2. Sensor Node: Arduino Uno R3 (Potentiometers)

The Arduino Uno continuously reads analog values from 3 potentiometers and transmits them over Serial.

| Component | Potentiometer Pin | Arduino Uno R3 Pin |
| --- | --- | --- |
| **Potentiometer 1** | Middle Pin (Wiper) | **Analog Pin A0** |
| **Potentiometer 2** | Middle Pin (Wiper) | **Analog Pin A1** |
| **Potentiometer 3** | Middle Pin (Wiper) | **Analog Pin A2** |
| **Potentiometer 4** | Middle Pin (Wiper) | **Analog Pin A3** |
| **Potentiometer 5** | Middle Pin (Wiper) | **Analog Pin A4** |
| *Power Rails* | Outer Pins $\rightarrow$ +5V & GND | 5V & GND from Arduino Uno |

---

### 3. Actuator Node: ESP32 (Steppers & Servo)

The ESP32 directly drives the 4 stepper motors via ULN2003 boards and 1 servo motor using its native GPIO pins.

#### **A. Stepper Motor 1 (ULN2003 Driver #1)**

| ULN2003 Driver Pin | Connect to ESP32 GPIO |
| --- | --- |
| **IN1** | **GPIO 12** |
| **IN2** | **GPIO 14** |
| **IN3** | **GPIO 27** |
| **IN4** | **GPIO 26** |

#### **B. Stepper Motor 2 (ULN2003 Driver #2)**

| ULN2003 Driver Pin | Connect to ESP32 GPIO |
| --- | --- |
| **IN1** | **GPIO 25** |
| **IN2** | **GPIO 33** |
| **IN3** | **GPIO 32** |
| **IN4** | **GPIO 4** |

#### **C. Stepper Motor 3 (ULN2003 Driver #3)**

| ULN2003 Driver Pin | Connect to ESP32 GPIO |
| --- | --- |
| **IN1** | **GPIO 18** |
| **IN2** | **GPIO 19** |
| **IN3** | **GPIO 21** |
| **IN4** | **GPIO 22** |

#### **D. Stepper Motor 4 (ULN2003 Driver #3)**


| ULN2003 Driver Pin | Connect to ESP32 GPIO |
| --- | --- |
| **IN1** | **GPIO 23** |
| **IN2** | **GPIO 5** |
| **IN3** | **GPIO 2** |
| **IN4** | **GPIO 15** |


#### **E. Servo Motor**

| Servo Wire | Connect to ESP32 / Power | Notes |
| --- | --- | --- |
| **Signal (PWM / Orange)** | **GPIO 13** | Servo angle control signal |
| **VCC (Red)** | **External +5V** | Do not power the servo directly from the ESP32 3.3V pin |
| **GND (Brown / Black)** | **GND** | Connect to Common Ground |

---

## ⚡ Power Supply Notes

1. **Motor & Servo Power:** Use an **External 5V Power Supply / Adapter (2A – 3A minimum)** to power the VCC pins on all ULN2003 driver boards and the servo motor. Never draw motor power directly from the Arduino or ESP32 onboard voltage regulators to prevent brown-outs and unexpected resets.
2. **Common Ground:** Ensure all **GND** lines (External PSU, ULN2003 drivers, Servo, Arduino Uno, and ESP32) are tied together into a single common ground rail.
