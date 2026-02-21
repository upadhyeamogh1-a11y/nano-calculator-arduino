# 🧮 Nano Calculator (Arduino Nano Based)

## 📌 Project Overview

The Nano Calculator is a compact, rechargeable digital calculator built using an Arduino Nano, 4x4 matrix keypad, and 16x2 I2C LCD display. 

The entire circuit is soldered onto a 14 × 10 cm dot PCB board, making it a stable and portable hardware device. The system is powered using a 2000mAh lithium-ion battery and charged using a TP4056 charging module.

This project was completed in 7 hours 24 minutes over 2 days, including circuit design, soldering, programming, debugging, and testing.

---

## ✨ Features

- Addition (+)
- Subtraction (-)
- Multiplication (*)
- Division (/)
- Decimal number support (* then -)
- Square root function (* then /)
- Error handling for:
  - Division by zero
  - Invalid square root
- Rechargeable battery powered
- On/Off hardware switch
- Compact PCB design

---

## 🧰 Components Used

- Arduino Nano
- 16x2 I2C LCD Display (Address: 0x27)
- 4x4 Matrix Keypad
- TP4056 Lithium Battery Charging Module
- 2000mAh Lithium-ion Battery
- 14 × 10 cm Dot PCB (Perfboard)
- ON/OFF Switch
- Connecting wires

---

## 🔌 Pin Connections

### 📟 LCD (I2C) Connections

| LCD Pin | Arduino Nano Pin |
|----------|------------------|
| VCC      | 5V               |
| GND      | GND              |
| SDA      | A4               |
| SCL      | A5               |

---

### 🔢 Keypad Connections

| Keypad Pin | Arduino Nano Pin |
|------------|------------------|
| Row 1      | D2               |
| Row 2      | D3               |
| Row 3      | D4               |
| Row 4      | D5               |
| Col 1      | D6               |
| Col 2      | D7               |
| Col 3      | D8               |
| Col 4      | D9               |

---

## 🔋 Power System

- The device is powered using a 2000mAh lithium-ion battery.
- The TP4056 charging module is used to safely charge the battery via micro USB.
- An ON/OFF switch is connected to control the power supply to the Arduino Nano.
- This makes the calculator portable and rechargeable.

---

## ⚙️ Working Principle

1. When powered ON, the LCD displays a ready message.
2. The keypad is used to input numbers.
3. The first number is stored internally.
4. When an operator is pressed, it stores the selected operation.
5. The second number is entered.
6. When "=" is pressed, the Arduino performs the calculation.
7. The result is displayed on the LCD.
8. Special combinations:
   - * followed by - → Adds decimal point
   - * followed by / → Calculates square root

The program uses internal variables to store numbers and operators. Mathematical operations are performed using a switch-case structure.

---

## 🧠 Programming Concepts Used

- Keypad matrix scanning
- I2C communication
- String to double conversion
- Switch-case logic
- State-based input handling
- Error management
- Mathematical functions (sqrt)

---

## 📈 Advantages

- Portable and rechargeable
- Compact hardware design
- User-friendly interface
- Supports decimal and square root operations
- Efficient memory usage

---

## ⏳ Development Time

Total time spent on this project:

7 hours 24 minutes over 2 days

---

## 📜 License

This project is released under the MIT License.

---

## 🚀 Author
Amogh upadhye
Developed as a self-built embedded systems project using Arduino Nano.
