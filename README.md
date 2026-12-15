# Rotary-Encoder-Based-Digital-Counter-with-MAX7219-LED-Matrix
## 📌 Project Overview

This project implements a two-digit digital counter using an Arduino Uno, KY-040 Rotary Encoder, and an 8×8 LED Dot Matrix Display with MAX7219 driver.

The rotary encoder is used to increment and decrement the counter:
- *Clockwise Rotation:* Increases the count.
- *Anticlockwise Rotation:* Decreases the count.
- *Push Button:* Pauses and resumes the counter operation.

The current count is displayed on the LED matrix using custom 3×5 digit patterns.

## ⚙️ Components Required

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| KY-040 Rotary Encoder | 1 |
| 8×8 LED Matrix with MAX7219 | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

## 🔌 Circuit Connections

### 1. MAX7219 LED Matrix to Arduino Uno

| MAX7219 Pin | Arduino Pin |
|---|---|
| DIN | D11 |
| CLK | D13 |
| CS | D10 |
| VCC | 5V |
| GND | GND |

### 2. KY-040 Rotary Encoder to Arduino Uno

| Rotary Encoder Pin | Arduino Pin |
|---|---|
| CLK | D2 |
| DT | D3 |
| SW | D4 |
| VCC (+) | 5V |
| GND (GND) | GND |

## 💻 Software Requirements

- Arduino IDE
- LedControl Library

### Library Installation

1. Open Arduino IDE.
2. Navigate to *Sketch → Include Library → Manage Libraries*.
3. Search for LedControl.
4. Install the LedControl library.
5. Upload the Arduino program.

## 🔄 Working Principle

### Rotary Encoder Operation

The KY-040 rotary encoder generates digital signals through two output pins: CLK and DT.

The Arduino monitors the CLK signal and checks the DT signal to determine the direction of rotation.

- When the encoder rotates clockwise, the counter increments.
- When the encoder rotates anticlockwise, the counter decrements.

### LED Matrix Display

The MAX7219 driver controls the 8×8 LED matrix and communicates with the Arduino through DIN, CLK, and CS pins.

Custom 3×5 pixel patterns are used to represent decimal digits. Two digits are displayed simultaneously on the matrix.

### Push Button Operation

The built-in push button of the rotary encoder is used to pause and resume counting.

A software debounce mechanism is implemented to avoid unwanted multiple button detections.

## ✨ Key Features

- Two-digit digital counting (00–99).
- Clockwise and anticlockwise counting.
- Real-time count display on an 8×8 LED matrix.
- Pause and resume functionality using the encoder push button.
- Custom 3×5 digit patterns.
- Software button debouncing.

## 📂 Project Structure

text
Rotary-Encoder-Based-Digital-Counter/
│
├── rotary_encoder/
│   └── rotary_encoder.ino
│
└── README.md


## 🎯 Applications

- Digital counting systems.
- User interface development.
- Rotary encoder interfacing experiments.
- Embedded systems learning.
- Microcontroller-based display applications.

## 🧠 Concepts Learned

- Rotary encoder interfacing.
- Quadrature signal detection.
- Digital input handling.
- Push-button debouncing.
- MAX7219 LED matrix interfacing.
- Arduino programming.

## 🚀 Future Improvements

- Add a reset-to-zero function.
- Implement automatic counting.
- Add adjustable counting limits.
- Improve encoder signal handling for smoother operation