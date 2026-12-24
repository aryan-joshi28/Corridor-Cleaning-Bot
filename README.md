# Corridor-Cleaning-Bot
A remote controlled arduino based rover bot which has a provision to clean corridors and surfaces
# 🧹 Corridor Cleaning Bot

A Bluetooth-controlled Arduino robot that cleans corridor floors with a trailing scrub pad and stops when it detects an obstacle.

## ✨ Features
- Phone control over Bluetooth (HC-05)
- Automatic stop when an object is ahead
- Servo-mounted ultrasonic sensor that looks right and left
- Scrub pad with an absorbent cloth underneath

## ⚙️ How It Works
1. On power-up, the bot starts moving forward.
2. The ultrasonic sensor keeps measuring the distance ahead.
3. If an object is closer than 25 cm, the bot stops, looks both ways and waits.
4. You steer it away using the phone.
5. The pad drags along the floor and cleans as the bot moves.

| Command | Action |
|---|---|
| F | Forward |
| B | Backward |
| L | Left |
| R | Right |
| S | Stop |

## 🧠 Code Explained
| Part | What it does |
|---|---|
| `setup()` | Sets up the pins, Bluetooth and servo |
| `loop()` | Reads commands, checks for obstacles, drives the motors |
| `distanceCm()` | Times the ultrasonic echo and converts it to cm |
| `drive()` | Sets the four L298N inputs to choose a direction |
| `stopBot()` | Turns all motor inputs off |

The code is in [`cleaning_bot.ino`](cleaning_bot.ino).

## 🧩 Components
| Component | Quantity |
|---|---|
| Arduino Uno | 1 |
| L298N motor driver | 1 |
| BO motors | 4 |
| Wheels | 4 |
| Acrylic chassis | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| Servo motor | 1 |
| HC-05 Bluetooth module | 1 |
| 3.7 V Li-ion cells | 3 |
| Battery holder | 1 |
| Scrub pad | 1 |
| Absorbent cloth | 1 |
| Ice-cream sticks and jumper wires | As needed |

## 🔌 Connections
| Module pin | Connects to |
|---|---|
| L298N IN1, IN2, IN3, IN4 | D5, D6, D9, D10 |
| HC-SR04 TRIG, ECHO | D11, D12 |
| Servo signal | D3 |
| HC-05 TXD | D2 |
| Battery +, − | L298N 12V, GND |
| Arduino GND | L298N GND |

Keep the ENA and ENB jumpers on.

## 🔋 Energy Consumption (Estimated)
Assumes 2200 mAh cells in series (11.1 V) and about 0.74 A while moving.

| Quantity | Value |
|---|---|
| Power | 8.2 W |
| 10-minute run | 1.4 Wh (0.0049 MJ) |
| 1-hour run | 8.2 Wh (0.030 MJ) |
| Battery capacity | 24 Wh (0.088 MJ) |
| Runtime | 2 to 2.5 hours |

**Approximate weight:** 665 g  
**Estimated running torque:** 0.026 N·m per motor (at 150 RPM)

These are calculated estimates, not measurements.

## 🚀 Getting Started
1. Wire the components as shown above.
2. Open `cleaning_bot.ino` in the Arduino IDE.
3. Select **Arduino Uno** and upload.
4. Pair the HC-05 (PIN 1234 or 0000).
5. Connect with an Android Bluetooth terminal app and send commands.

## 🔮 Future Improvements
- Automatic obstacle avoidance
- Water spray for wet cleaning
- Battery level indicator
