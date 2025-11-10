# 3D Scanning Turntable

[🇷🇺 Русская версия](README.RU.md)

A simple motorized turntable for 3D scanning using Raspberry Pi Pico and a 28BYJ-48 stepper motor.

![Assembled device - top view](images/1.jpg)

## Features

- 4 rotation modes: clockwise/counterclockwise at 2°/s or 4°/s
- One-button control
- Smooth half-step rotation
- Minimal components

## Components

- Raspberry Pi Pico
- 28BYJ-48 stepper motor with ULN2003 driver
- Push button (optional)
- USB cable

## Wiring

### Stepper Motor (ULN2003 Driver)

| ULN2003 Pin | Raspberry Pi Pico |
|-------------|-------------------|
| IN1         | GP9               |
| IN2         | GP10              |
| IN3         | GP11              |
| IN4         | GP12              |
| +           | 5V (VBUS)         |
| -           | GND               |

**Important**: Bend the 5V pin on the driver board to solder it directly into the Pico's VBUS pin.

![Driver power pin modification](images/2.jpg)

### Button (Optional)

| Button Pin | Raspberry Pi Pico |
|------------|-------------------|
| Pin 1      | GP14 (pin 19)     |
| Pin 2      | GND (pin 18)      |

**Note**: The button is optional. Without it, the turntable works in default mode (clockwise, slow).

## Rotation Modes

Press the button to cycle through modes:

1. Clockwise, slow (2°/s)
2. Clockwise, fast (4°/s)
3. Counter-clockwise, slow (2°/s)
4. Counter-clockwise, fast (4°/s)

## Firmware Upload

### Quick Method (Precompiled)

1. Download the `.uf2` file from [Releases](../../releases)
2. Hold the **BOOTSEL** button on Pico
3. Connect USB cable to computer
4. Release BOOTSEL (RPI-RP2 drive appears)
5. Copy the `.uf2` file to the RPI-RP2 drive
6. Done! The Pico will reboot automatically

### Build from Source

Requires [PlatformIO](https://platformio.org/):

1. Clone this repository
2. Open in VS Code with PlatformIO
3. Hold **BOOTSEL** and connect Pico
4. Run **PlatformIO: Upload** (Ctrl+Alt+U)

### Configuration

Edit speeds in [src/main.cpp](src/main.cpp):

```cpp
#define SPEED_SLOW_DEG 2.0   // Slow speed: 2°/sec
#define SPEED_FAST_DEG 4.0   // Fast speed: 4°/sec
```

## Credits

Built with [Arduino framework for Pico](https://github.com/earlephilhower/arduino-pico) and [AccelStepper library](http://www.airspayce.com/mikem/arduino/AccelStepper/)
