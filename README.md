# Infineon AURIX TC375 – Embedded Systems Learning Repository

A practical, experiment-oriented learning repository for the **Infineon AURIX TC375 TriCore Microcontroller**.

This repository contains hands-on embedded C programming experiments developed and tested using the AURIX TC375 Lite Kit. Each experiment focuses on understanding microcontroller peripherals, hardware interfacing, software implementation, and real-time embedded system behavior.

## 🎯 Repository Objectives

The objectives of this repository are to:

- Learn Infineon AURIX TC375 microcontroller architecture.
- Understand GPIO, timers, interrupts, ADC, PWM, UART, SPI, and CAN peripherals.
- Develop embedded C applications using Infineon iLLD drivers.
- Understand CPU cores and multicore programming.
- Implement practical automotive embedded systems concepts.
- Verify software functionality on actual TC375 hardware.
- Maintain practical documentation and working source code for every experiment.

## 🛠️ Hardware and Software

### Hardware

| Component | Details |
|---|---|
| Microcontroller | Infineon AURIX TC375 |
| Development Board | AURIX TC375 Lite Kit V2.0 |
| Board Identifier | KIT_A2G_TC375_LITE |
| Microcontroller Family | AURIX TC3xx |
| Debug Interface | Onboard USB debugger |

### Software

| Software | Configuration |
|---|---|
| IDE | AURIX Development Studio |
| IDE Version | 1.10.40 |
| Programming Language | Embedded C |
| Compiler | TASKING TriCore |
| Driver Library | Infineon iLLD |
| Version Control | Git |
| Repository Hosting | GitHub |

## 📚 Experiment Index

| Experiment | Title | Description | Status |
|---|---|---|---|
| 01 | GPIO and LED Control | Digital GPIO configuration and onboard LED control | Completed |

More experiments will be added progressively.

## 📁 Repository Structure

```text
Infineon_TC375_resource/
│
├── README.md
│
├── Ex1_GPIO_LED_Control/
│   ├── README.md
│   └── [AURIX Development Studio project files]
│
└── .gitignore
```

Each experiment contains its own source code and practical documentation.

## 🚀 Getting Started

### 1. Install AURIX Development Studio

Download and install AURIX Development Studio:

https://softwaretools.infineon.com/assets/com.ifx.tb.tool.aurixide

### 2. Clone the Repository

Open Git Bash or Command Prompt:

```bash
git clone https://github.com/Balaji-manibala/Infineon_TC375_resource.git
```

### 3. Import the Project

1. Open AURIX Development Studio.
2. Import the required AURIX project into the workspace.
3. Select the corresponding experiment folder.
4. Set the imported project as the active project.

### 4. Build and Flash

1. Connect the TC375 Lite Kit to the computer using USB.
2. Build the project.
3. Select the appropriate debug configuration.
4. Flash the application to the microcontroller.
5. Run the application and verify the hardware behavior.

Refer to the individual experiment README files for detailed instructions.

## 🧪 Practical Learning Approach

Each experiment is documented using the following structure:

1. Experiment objective
2. Hardware requirements
3. GPIO/peripheral configuration
4. Software implementation
5. Step-by-step execution procedure
6. Expected output
7. Hardware verification
8. Learning outcomes

## 📌 Learning Platform

**Microcontroller:** Infineon AURIX TC375  
**Development Board:** AURIX TC375 Lite Kit V2.0  
**IDE:** AURIX Development Studio 1.10.40  
**Programming Language:** Embedded C

## 👨‍💻 Author

**Balaji Manibala**

GitHub: https://github.com/Balaji-manibala

---

*This repository is maintained as a practical learning and reference resource for AURIX TC375 embedded systems development.*