# DUOPONG

## ESP32 Robot Pong IoT Project

DUOPONG is an ESP32-based two-player robotic Pong game.

Each player controls a robot using a joystick. The robots use DC motors for movement and servo motors to operate the paddle/flap mechanism.

The ESP32 also manages ball detection, scoring, LEDs, LCD display, buzzer and a Wi-Fi admin scoreboard.

---

## Features

- Two robotic players
- Four DC motors
- Two L298N motor drivers
- Two analog joysticks
- Two servo paddle mechanisms
- Two flap buttons
- Two ultrasonic sensors
- Six score LEDs
- I2C LCD scoreboard
- Buzzer/audio feedback
- Automatic point detection
- Manual `+1` and `-1` score control
- Reset game
- Stop robots
- First player to 5 points wins
- Wi-Fi admin panel hosted directly by ESP32
- Serial Monitor admin commands

---

## Project Structure

```text
DUOPONG/
│
├── ESP32/
│   └── DUOPONG_ESP32.ino
│
├── Arduino_Test/
│   └── DUOPONG_HARDWARE_TEST.ino
│
├── Documentation/
│   ├── PINOUT.md
│   └── WIRING_SAFETY.md
│
└── README.md
```

---

## Required Libraries

Install these libraries from Arduino IDE Library Manager:

- ESP32Servo
- LiquidCrystal_I2C
- Adafruit MCP23017 Arduino Library
- Adafruit BusIO

Also install the ESP32 board package by Espressif Systems.

---

## Main Program

Open:

```text
ESP32/DUOPONG_ESP32.ino
```

Select your ESP32 board and upload it.

The `Arduino_Test` program is only a diagnostic sketch. It is not uploaded at the same time as the main program.

---

## Wi-Fi Admin Panel

The ESP32 creates its own Wi-Fi network.

```text
Wi-Fi name: DUOPONG
Password: 12345678
```

After connecting to the network, open:

```text
http://192.168.4.1
```

The admin panel provides:

- Robot 1 +1
- Robot 1 -1
- Robot 1 flap
- Robot 2 +1
- Robot 2 -1
- Robot 2 flap
- Reset Game
- Stop Robots
- Live scoreboard

---

## Serial Admin Commands

Open Arduino IDE Serial Monitor at:

```text
115200 baud
```

Commands:

```text
+1       Robot 1 +1 point
-1       Robot 1 -1 point

+2       Robot 2 +1 point
-2       Robot 2 -1 point

F1       Robot 1 flap
F2       Robot 2 flap

RESET    Reset game
SCORE    Display current score
STOP     Stop both robots
```

---

## I2C Devices

LCD:

```text
Address: 0x27
```

MCP23017:

```text
Address: 0x20
```

If your LCD has a different I2C address, scan the I2C bus and change:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
```

---

## Game Rules

The default winning score is:

```cpp
const int WINNING_SCORE = 5;
```

When one robot reaches 5 points:

1. Both robots stop.
2. LCD displays the winner.
3. Winner LEDs flash.
4. Buzzer plays the winning sound.
5. The game remains stopped until `RESET` is selected.

---

## Important Electrical Safety

### HC-SR04

The HC-SR04 ECHO output can be 5V.

ESP32 GPIO is 3.3V logic.

Use a voltage divider or appropriate level shifter between:

```text
HC-SR04 ECHO -> ESP32 GPIO
```

Do not feed 5V directly into an ESP32 GPIO.

### Motors

Do not power the four DC motors directly from the ESP32.

Use a suitable external motor power supply through the motor drivers.

Connect the grounds together:

```text
ESP32 GND
Motor Driver GND
Servo GND
Sensor GND
MCP23017 GND
LCD GND
```

### Servos

For two servos, an external 5V supply is recommended.

Do not expect the ESP32 3.3V rail to power the servos.

---

## Pin Configuration

See:

```text
Documentation/PINOUT.md
```

Before connecting the hardware, verify the GPIO mapping against your exact ESP32 board.

---

## Development Notes

The project is intentionally split into:

1. Main ESP32 game controller
2. Hardware diagnostic sketch
3. Documentation

Test individual components first with:

```text
Arduino_Test/DUOPONG_HARDWARE_TEST.ino
```

Then upload:

```text
ESP32/DUOPONG_ESP32.ino
```

---

## GitHub

Example commands:

```bash
git init
git add .
git commit -m "Initial DUOPONG ESP32 IoT project"
git branch -M main
git remote add origin YOUR_GITHUB_REPOSITORY_URL
git push -u origin main
```

Do not commit private passwords or secrets if you later replace the default Wi-Fi credentials with personal credentials.

---

## Project

**Project Name:** DUOPONG

**Platform:** ESP32 / Arduino IDE

**Type:** IoT / Robotics / Embedded Systems

**Main Controller:** ESP32

**Communication:** Wi-Fi + I2C

**Game:** Two-player robotic Pong
