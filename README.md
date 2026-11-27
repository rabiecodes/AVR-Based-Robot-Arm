# 🦾 AVR-Based Robot Arm

A 6-DOF robotic arm controlled by an AVR microcontroller, driven through a 4x4 matrix keypad with live feedback on a 16x2 character LCD. Servo motion is handled by a PCA9685 16-channel PWM driver over I2C, and the firmware is organized in a clean layered architecture (LIB → MCAL → HAL → APP).

Graduation project of the Embedded Systems Diploma at IMT School.

## 🎬 Demo

### Robot arm in motion

https://github.com/user-attachments/assets/367eed75-848e-44b2-94ff-3c75c793a161

### Keypad control



https://github.com/user-attachments/assets/4f488553-999f-4920-b33a-2fb14c0edd6e



### Hardware

| Robot arm | Wiring / connections |
| :---: | :---: |
|  <img width="960" height="1280" alt="Smart_Arm_2" src="https://github.com/user-attachments/assets/d8d5feae-a85c-467c-8768-e25a1b0e2b98" /> |<img width="1523" height="1078" alt="Screenshot 2025-11-27 224310" src="https://github.com/user-attachments/assets/ef2592c7-e77d-4ccc-8f7f-7cbfb7e6765c" />

 |

## ✨ Features

- **6 independently controlled servo joints**: Waist, Shoulder, Elbow, Wrist Roll, Wrist Pitch, and Gripper
- **Keypad-driven control**: each key adjusts a specific joint by a fixed angle step
- **Real-time LCD feedback**: shows the joint name, action (Up/Down/Left/Right/Open/Close), and current angle
- **One-key full reset**: instantly returns all joints to the neutral (90°) position
- **PCA9685 PWM driver over I2C (TWI)** for smooth, precise servo control across all 6 channels
- **Layered, portable firmware architecture** separating hardware registers, microcontroller drivers, hardware abstraction, and application logic

## 🕹️ Controls

| Key       | Joint       | Action                 |
| --------- | ----------- | ---------------------- |
| `4` / `6` | Waist       | Left / Right           |
| `2` / `8` | Shoulder    | Up / Down              |
| `1` / `7` | Elbow       | Up / Down              |
| `3` / `9` | Wrist Roll  | Right / Left           |
| `+` / `-` | Wrist Pitch | Up / Down              |
| `0`       | Gripper     | Toggle Open / Close    |
| `C`       | All joints  | Reset to 90° (neutral) |

On boot, the LCD cycles through this key map for a few seconds before showing "Robot Arm Ready".

## 🗂️ Project Structure (Layered Architecture)

```
.
├── APP/
│   └── main.c                          # Application logic: init, keypad loop, joint control
├── HAL/                                 # Hardware Abstraction Layer
│   ├── PCA9685/                         # 16-channel PWM servo driver (I2C)
│   │   ├── PCA9685_Interface.h
│   │   ├── PCA9685_Cfg.h
│   │   ├── PCA9685_Reg.h
│   │   └── PCA9685_Prog.c
│   ├── 4_BIT_MODE_LCD/                  # 16x2 character LCD driver (4-bit mode)
│   │   ├── CLCD_4_Bit_Mode_Interface.h
│   │   ├── CLCD_4_Bit_Mode_Cfg.h
│   │   ├── CLCD_4_Bit_Mode_Prv.h
│   │   └── CLCD_4_Bit_Mode_Prog.c
│   └── KPD/                              # 4x4 matrix keypad driver
│       ├── KEYPAD_interface.h
│       ├── KEYPAD_cfg.h
│       ├── KEYPAD_prv.h
│       └── KEYPAD_prog.c
├── MCAL/                                 # Microcontroller Abstraction Layer
│   ├── DIO/                              # Digital I/O driver
│   └── TWI/                              # I2C (Two-Wire Interface) driver
├── LIB/                                  # Shared types & utilities
│   ├── STD_TYPES.h
│   ├── BIT_MATH.h
│   └── ErrType.h
└── CONFIG/
    └── CONFIG_DIO_Config.h               # Central pin-mapping configuration
```

This follows a common embedded-systems layering pattern:

- **LIB**: generic types and bit-manipulation macros, no hardware dependency
- **MCAL** (Microcontroller Abstraction Layer): direct register-level drivers for the AVR peripherals (DIO, TWI/I2C)
- **HAL** (Hardware Abstraction Layer): drivers for external components built on top of MCAL (LCD, keypad, PCA9685 servo controller)
- **CONFIG**: a single place to remap pins/ports without touching driver code
- **APP**: the actual robot arm control logic

## 🔌 Hardware Requirements

- AVR microcontroller (e.g., ATmega32/ATmega16 family)
- PCA9685 16-channel PWM/servo driver board (I2C address `0x40` by default)
- 6x hobby servo motors (one per joint: waist, shoulder, elbow, wrist roll, wrist pitch, gripper)
- 16x2 character LCD (HD44780-compatible, 4-bit mode)
- 4x4 matrix keypad
- Appropriate servo power supply (servos should be powered separately from the MCU, sharing a common ground)

## ⚙️ Pin Configuration

All pin mappings live in `CONFIG/CONFIG_DIO_Config.h`:

| Peripheral    | Port    | Pins                                                        |
| ------------- | ------- | ----------------------------------------------------------- |
| PCA9685 (I2C) | `PORTC` | SDA → `PIN1`, SCL → `PIN0`                                  |
| LCD           | `PORTD` | RS → `PIN0`, RW → `PIN1`, E → `PIN2`, D4–D7 → `PIN4`–`PIN7` |
| Keypad        | `PORTA` | Columns → `PIN0`–`PIN3`, Rows → `PIN4`–`PIN7`               |

Servo pulse range is configured in `HAL/PCA9685/PCA9685_Cfg.h` (`SERVO_MIN_PULSE` = 900 µs, `SERVO_MAX_PULSE` = 2100 µs, PWM frequency = 50 Hz).

## 🚀 Getting Started

1. **Open the project** in your AVR toolchain of choice (e.g., Atmel Studio / Microchip Studio, or a Makefile-based AVR-GCC setup).
2. **Wire the hardware** according to the pin configuration above.
3. **Adjust `CONFIG/CONFIG_DIO_Config.h`** if your wiring differs from the defaults.
4. **Build the firmware**: compile all `.c` files under `APP/`, `HAL/`, and `MCAL/`.
5. **Flash the microcontroller** using your programmer of choice (e.g., USBasp, AVRISP).
6. **Power on**: the LCD will show the key map, then "Robot Arm Ready". Use the keypad to control each joint.

## 🛠️ Tech Stack

- **Language:** C (AVR-GCC / avr-libc style, `<util/delay.h>`)
- **Communication:** I2C (TWI) for the PCA9685
- **Architecture:** Layered MCAL/HAL/APP embedded driver design

## 👤 Author

**Mohamed Rabie**: [GitHub](https://github.com/rabiecodes)

## 📄 License

This project is licensed under the MIT License.

