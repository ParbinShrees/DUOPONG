# DUOPONG Pin Configuration

## ESP32

### Robot 1 Motor Driver

| Signal | GPIO |
|---|---:|
| IN1 | 16 |
| IN2 | 17 |
| IN3 | 18 |
| IN4 | 19 |
| ENA | 5 |
| ENB | 23 |

### Robot 2 Motor Driver

| Signal | GPIO |
|---|---:|
| IN1 | 25 |
| IN2 | 26 |
| IN3 | 27 |
| IN4 | 32 |
| ENA | 33 |
| ENB | 13 |

### Servos

| Component | GPIO |
|---|---:|
| Robot 1 servo | 4 |
| Robot 2 servo | 14 |

### Joysticks

| Component | GPIO |
|---|---:|
| Robot 1 X | 34 |
| Robot 1 Y | 35 |
| Robot 2 X | 36 |
| Robot 2 Y | 39 |

### Ultrasonic Sensors

| Component | GPIO |
|---|---:|
| Robot 1 TRIG | 2 |
| Robot 1 ECHO | 15 |
| Robot 2 TRIG | 12 |
| Robot 2 ECHO | 21 |

### Buzzer

```text
GPIO 22
```

## I2C

```text
SDA -> ESP32 default SDA
SCL -> ESP32 default SCL
```

LCD:

```text
0x27
```

MCP23017:

```text
0x20
```

## MCP23017

| MCP Pin | Function |
|---|---|
| GPA0 | Robot 1 LED 1 |
| GPA1 | Robot 1 LED 2 |
| GPA2 | Robot 1 LED 3 |
| GPA3 | Robot 2 LED 1 |
| GPA4 | Robot 2 LED 2 |
| GPA5 | Robot 2 LED 3 |
| GPA6 | Robot 1 button |
| GPA7 | Robot 2 button |

## Important

This is the software pin map used by the supplied code.

**Verify the GPIO availability and boot restrictions on your exact ESP32 board before wiring.**

Never connect a 5V HC-SR04 ECHO signal directly to an ESP32 GPIO. Use a voltage divider or level shifter.
