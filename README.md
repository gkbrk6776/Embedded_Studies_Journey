# Embedded Systems Bootcamp: Hardware-less Firmware Development

This repository contains a series of embedded software projects developed with a **Hardware Abstraction Layer (HAL)** approach. The goal is to develop and verify complex firmware logic using simulations and unit tests without requiring physical hardware.

## 🚀 Key Features
- **HAL-Based Architecture**: Separation of high-level logic from low-level hardware drivers.
- **Unit Testing**: Automated logic verification using Mocks.
- **Interactive Simulations**: Real-time interaction using Windows Console/API (Keyboard & Serial simulation).
- **Educational Comments**: Detailed "Why/How/What" documentation in English/Turkish.

## 🛠 Technology Stack
- **Language**: C (C11)
- **Toolchain**: GCC (MinGW-w64) / GDB
- **IDE**: VS Code (Tasks & Launch configurations included)

## 📂 Project List

### [01_TrafficLight](./01_TrafficLight)
- **Focus**: Finite State Machines (FSM), Time-based events.
- **Goal**: Manage a 3-way traffic light with a pedestrian interrupt.

### [02_ButtonLED](./02_ButtonLED)
- **Focus**: Input Debouncing, Edge Detection.
- **Simulation**: Hold 'B' to simulate button pressure.

### [04_SimpleTimer](./04_SimpleTimer)
- **Focus**: Callbacks, Function Pointers, Hardware Timer simulation.
- **Goal**: Periodic event handling (1s LED Blink).

### [05_PWMControl](./05_PWMControl)
- **Focus**: PWM Duty Cycle, ADC Mapping.
- **Simulation**: Use **Arrow Keys** to move a virtual potentiometer.

### [06_UARTCommand](./06_UARTCommand)
- **Focus**: Serial Communication (UART), String Parsing, Buffering.
- **Simulation**: Interactive Command Line Interface (CLI) to control "Hardware".

## 🛠 How to Run
1. Ensure you have **MinGW-w64** (gcc) installed and in your PATH.
2. Open this folder in **VS Code**.
3. Install the **C/C++ Extension Pack** (recommended extensions pop-up will appear).
4. Go to the **Run and Debug** tab (Ctrl+Shift+D).
5. Select a project (e.g., `Debug 06: UART Command (Interactive)`).
6. Press **F5** to build and launch.

---
*Created as a part of a specialized Embedded Systems learning path.*
