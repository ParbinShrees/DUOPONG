# DUOPONG Wiring and Safety Notes

## Power

Do not power the four DC motors from the ESP32.

Use an appropriate external motor supply connected to the L298N motor drivers.

For two servos, use a suitable external 5V supply if required by the servo current.

All system grounds must share a common ground.

## Ultrasonic ECHO

HC-SR04 ECHO may output 5V.

ESP32 GPIO uses 3.3V logic.

Use a voltage divider or level shifter.

Example:

```text
HC-SR04 ECHO
     |
    1k
     |
     +------ ESP32 GPIO
     |
    2k
     |
    GND
```

The exact resistor values can be changed as long as the resulting GPIO voltage remains within the ESP32's safe input range.

## L298N

For each L298N:

- Motor supply goes to the motor power input.
- Motors connect to OUT1/OUT2 and OUT3/OUT4.
- IN pins connect to ESP32 GPIOs.
- ENA/ENB are controlled for speed.
- Grounds must be common with the ESP32.

## First Test

Do not connect everything at once.

Recommended order:

1. ESP32
2. I2C LCD
3. MCP23017
4. LEDs
5. Buttons
6. Servos
7. Ultrasonic sensors
8. Motor drivers
9. Motors
10. Full game

Use the hardware test sketch before the full game.
