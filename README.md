# 🤖 3-DOF Robot Arm — STM32 Firmware

> **Embedded firmware for a 3-DOF articulated robot arm built on the STM32U385RG (Nucleo-U385RG-Q), featuring PWM servo control, forward/inverse kinematics, and ultrasonic sensing.**

---

## 📐 Architecture

```
┌─────────────────────────────────────────────────┐
│                   main.c                        │
│         System init · HAL · Main loop           │
├──────────┬──────────┬───────────┬───────────────┤
│  Servo   │Kinematics│  Motion   │  Ultrasonic   │
│  Driver  │  Engine  │ Planner   │   Sensor      │
├──────────┴──────────┴───────────┴───────────────┤
│       STM32 HAL  —  TIM / GPIO / UART           │
├─────────────────────────────────────────────────┤
│              STM32U385RG Hardware                │
└─────────────────────────────────────────────────┘
```

## 🔩 Hardware

| Component | Detail |
|---|---|
| **MCU** | STM32U385RG (Nucleo-U385RG-Q) |
| **Servos** | Up to 6× PWM hobby servos (500–2500 µs) |
| **Timers** | TIM2 (Base + Shoulder), TIM3 (Elbow + Scanner), TIM4 (Wrist + Gripper) |
| **UART** | COM1 @ 115200 baud (debug/control) |

### Pin Mapping

| Function | Pin | Timer Channel |
|---|---|---|
| Base Servo | PA0 | TIM2_CH1 |
| Shoulder Servo | PA1 | TIM2_CH2 |
| Elbow Servo | PA6 | TIM3_CH1 |
| Scanner Servo | PA7 | TIM3_CH2 |
| Wrist Servo | PB6 | TIM4_CH1 |
| Gripper Servo | PB7 | TIM4_CH2 |

## 🧮 Kinematics

The firmware implements both **Forward Kinematics (FK)** and **Inverse Kinematics (IK)** for the 3-DOF arm:

- **Link lengths:** L1 = L2 = L3 = 140 mm
- **Base height:** 50 mm

```c
// Move to Cartesian position (x, y, z)
RobotAngles angles = IK(x, y, z);
Servo_SetAngle(SERVO_BASE, angles.base);
Servo_SetAngle(SERVO_SHOULDER, angles.shoulder);
Servo_SetAngle(SERVO_ELBOW, angles.elbow);
```

## 📁 Project Structure

```
RobotArm3DOF/
├── Core/
│   ├── Inc/                    # Header files
│   │   ├── robot_types.h       # Servo ID enum
│   │   ├── robot_servo.h       # Servo control API
│   │   ├── robot_kinematics.h  # FK/IK structs & functions
│   │   ├── robot_motion.h      # Motion planning (WIP)
│   │   ├── ultrasonic.h        # Ultrasonic sensor (WIP)
│   │   ├── tim.h               # Timer handles
│   │   ├── gpio.h              # GPIO config
│   │   └── main.h              # Pin defs & HAL includes
│   ├── Src/                    # Source files
│   │   ├── main.c              # Entry point & system init
│   │   ├── robot_servo.c       # PWM servo driver
│   │   ├── robot_kinematics.c  # FK & IK implementation
│   │   ├── robot_motion.c      # Motion planning (WIP)
│   │   ├── ultrasonic.c        # Ultrasonic driver (WIP)
│   │   ├── tim.c               # TIM2/3/4 PWM config
│   │   └── gpio.c              # GPIO initialization
│   └── Startup/                # Startup assembly
├── Drivers/                    # STM32 HAL & BSP drivers
├── RobotArm3DOF.ioc            # STM32CubeMX project file
├── STM32U385RGTXQ_FLASH.ld    # Linker script (flash)
└── STM32U385RGTXQ_RAM.ld      # Linker script (RAM)
```

## 🚀 Getting Started

### Prerequisites

- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html) (v1.14+)
- [Nucleo-U385RG-Q](https://www.st.com/en/evaluation-tools/nucleo-u385rg-q.html) development board
- USB cable (Micro-B or Type-C depending on board revision)

### Build & Flash

1. **Clone the repository**
   ```bash
   git clone https://github.com/beingaeditor/ROBOT-ARM.git
   cd ROBOT-ARM
   ```

2. **Open in STM32CubeIDE**
   - File → Import → Existing Projects into Workspace
   - Select the cloned directory

3. **Build** — `Ctrl+B` or Project → Build All

4. **Flash** — `Ctrl+F11` or Run → Debug

### Hardware Configuration

If you need to modify pin assignments or peripheral settings, open `RobotArm3DOF.ioc` in STM32CubeMX and regenerate code.

## 🛠 API Reference

### Servo Control

```c
void Servo_Init(void);                          // Start all PWM channels
void Servo_SetAngle(ServoId_t servo, float angle); // Set servo to 0°–180°
```

### Kinematics

```c
RobotPosition FK(RobotAngles angles);   // Joint angles → XYZ position
RobotAngles   IK(float x, float y, float z); // XYZ position → joint angles
```

### Servo IDs

```c
typedef enum {
    SERVO_BASE,      // Base rotation
    SERVO_SHOULDER,  // Shoulder joint
    SERVO_ELBOW,     // Elbow joint
    SERVO_SCANNER,   // Scanner/sensor mount
    SERVO_WRIST,     // Wrist rotation
    SERVO_GRIPPER    // Gripper open/close
} ServoId_t;
```

## 📝 Roadmap

- [x] PWM servo driver (6 channels)
- [x] Forward kinematics
- [x] Inverse kinematics
- [ ] Smooth motion interpolation
- [ ] Ultrasonic obstacle detection
- [ ] UART command protocol
- [ ] Gripper force feedback

## 📄 License

This project uses STMicroelectronics HAL drivers licensed under their respective terms. See the `LICENSE` file in the Drivers directory for details.

---

<p align="center">
  Built with ❤️ on <b>STM32</b>
</p>
