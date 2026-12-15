
# EXPERIMENT 10 – UART Based ECU Diagnostic Interface

**Platform:** Infineon AURIX TC375 Lite Kit V2.0 (LQFP176)  
**IDE:** AURIX Development Studio 1.10.40  
**Compiler:** TASKING  
**Communication Interface:** ASCLIN0 UART  
**Terminal Software:** PuTTY  
**UART Configuration:** 115200 baud, 8 data bits, No parity, 1 stop bit

---

## 1. Aim

To design and implement an integrated ECU diagnostic interface using the Infineon AURIX TC375 microcontroller.

The application communicates with a PC through the ASCLIN0 UART peripheral, reads analogue input from a potentiometer using the EVADC module, monitors a push-button, controls two LEDs and accepts diagnostic commands from a PC terminal.

All functionalities are integrated into a single `Cpu0_Main.c` source file.

## 2. Objectives

1. Configure ASCLIN0 for UART communication between the AURIX TC375 and a PC.
2. Transmit an ECU welcome message and diagnostic information through PuTTY.
3. Read the potentiometer input using EVADC Group 0, Channel 0.
4. Convert ADC readings into voltage and percentage.
5. Monitor Button1 and display its pressed/released status.
6. Control LED1 and LED2 using PC commands.
7. Implement a UART command interface for remote LED control.
8. Display the current ECU status using the STATUS command.
9. Integrate all the functionalities into one continuously running application.

## 3. Automotive Relevance

Modern automotive electronic control units use communication interfaces and sensor inputs to monitor vehicle parameters and support diagnostics.

This experiment demonstrates fundamental ECU functionality:

- Serial communication between an ECU and diagnostic equipment.
- Analogue sensor acquisition.
- Sensor signal conversion into engineering values.
- Digital input monitoring.
- Output actuator control.
- PC-based diagnostic commands.
- Continuous ECU status monitoring.

The experiment represents a simplified ECU diagnostic interface and provides a foundation for more advanced automotive diagnostic systems.

## 4. Hardware and Software Requirements

### 4.1 Hardware

| Component | Quantity |
|---|---|
| Infineon AURIX TC375 Lite Kit V2.0 | 1 |
| USB cable | 1 |
| Onboard potentiometer R32 | 1 |
| Onboard push-button Button1 | 1 |
| Onboard LED1 | 1 |
| Onboard LED2 | 1 |
| PC or laptop | 1 |

### 4.2 Software

| Software | Purpose |
|---|---|
| AURIX Development Studio 1.10.40 | Project development |
| TASKING compiler | C compilation |
| AURIX Flasher | Program flashing |
| PuTTY | UART serial terminal |
| Windows Device Manager | COM-port verification |

## 5. Hardware Pin Configuration

| Peripheral | AURIX Pin | Description |
|---|---|---|
| ASCLIN0 TX | P14.0 | UART transmit |
| ASCLIN0 RX | P14.1 | UART receive |
| Potentiometer R32 | AN0 | Analogue input |
| EVADC | Group 0, Channel 0 | ADC conversion |
| Button1 | P00.7 | Active-LOW push-button |
| LED1 | P00.5 | Active-LOW output |
| LED2 | P00.6 | Active-LOW output |
| USB connector | X4 | Onboard DAS serial/debug connection |

**Important:** LED1 and LED2 are active LOW. Writing LOW turns an LED ON; writing HIGH turns it OFF. Button1 is also active LOW.

## 6. Create the New Project

In AURIX Development Studio:

1. Select **File → New → New AURIX Project**.
2. Project name: `Ex4_ADC Potentiometer Reading using AURIX TC375`
3. Select board: `KIT_A2G_TC375_LITE`.
4. Select the TASKING compiler.
5. Use the full iLLD driver set if the project wizard offers that choice.
6. Keep the generated startup, linker and CPU1 files.
7. Open `Cpu0_Main.c`.

### 6.1 Important Settings to Maintain for All Experiments

| Parameter | Selection |
|---|---|
| IDE | AURIX Development Studio 1.10.40 |
| Device | AURIX TC37xx → TC37xTP_A-Step |
| Target board | KIT_A2G_TC375_LITE |
| Microcontroller | TC375 |
| Package | LQFP176 |
| Compiler | Existing TASKING toolchain |
| Driver library | Full iLLD |
| Build configuration | Debug |
| Main application | CPU0 |
| Programming interface | Onboard USB debugger |

## 7. System Architecture

The integrated application consists of five functional parts.

### Part 1 – UART Communication

ASCLIN0 is configured for serial communication.

- TX: P14.0
- RX: P14.1
- Baud rate: 115200
- Data bits: 8
- Parity: None
- Stop bits: 1
- Flow control: None

The application sends a welcome message after startup and displays ECU diagnostic information in PuTTY.

### Part 2 – ADC Potentiometer Diagnostics

The onboard potentiometer R32 is connected to the analogue input AN0.

The EVADC module is configured with:

- Group: 0
- Channel: 0
- Resolution: 12-bit
- ADC range: 0–4095

The ADC count is converted into voltage and percentage.

**Voltage Calculation:**

\[
Voltage = \frac{ADC\ Count \times 3.3}{4095}
\]

**Percentage Calculation:**

\[
Percentage = \frac{ADC\ Count \times 100}{4095}
\]

The application displays the measurements approximately once every second.

**Note:** The 3.3 V reference is the calculation assumption used in this experiment. Actual measured voltage depends on the board's analogue reference and input conditions.

### Part 3 – Button and LED Monitoring

Button1 is configured as a digital input on P00.7.

The program monitors the button state and applies software debouncing using consecutive samples.

**When Button1 is pressed:**

- The terminal displays `BUTTON1 : PRESSED`.
- LED1 changes its state.

**When Button1 is released:**

- The terminal displays `BUTTON1 : RELEASED`.

LED1 and LED2 can also be controlled through PC commands.

### Part 4 – PC Command Interface

The UART receive functionality accepts commands entered in PuTTY.

**Supported Commands:**

| Command | Function |
|---|---|
| LED1 ON | Turn ON LED1 |
| LED1 OFF | Turn OFF LED1 |
| LED2 ON | Turn ON LED2 |
| LED2 OFF | Turn OFF LED2 |
| STATUS | Display ECU status |
| HELP | Display available commands |

The command parser accepts uppercase and lowercase commands.

### Part 5 – Integrated Operation

All functionalities operate in one continuous main loop.

The main loop:

1. Checks for incoming UART data.
2. Processes PC commands.
3. Monitors Button1.
4. Updates the ADC measurement approximately every second.
5. Displays diagnostic information.
6. Continues running without requiring a restart for each operation.

## 8. Working Principle

### 8.1 UART Communication

ASCLIN0 provides asynchronous serial communication.

The AURIX TC375 transmits diagnostic messages to the PC through the onboard USB-to-serial connection.

The PC sends commands back through the same serial interface.

### 8.2 ADC Conversion

The EVADC module converts the analogue voltage from the potentiometer into a digital value.

For a 12-bit ADC:

- Minimum count = 0
- Maximum count = 4095

The converted count is used to calculate voltage and percentage.

### 8.3 Button Monitoring

The program reads P00.7 periodically.

Since the button is active LOW:

- LOW = Pressed
- HIGH = Released

A debounce mechanism avoids responding to short mechanical contact fluctuations.

### 8.4 LED Control

The LEDs are connected to digital output pins.

Since they are active LOW:

| Output Level | LED Condition |
|---|---|
| LOW | ON |
| HIGH | OFF |

### 8.5 UART Command Processing

The UART receive FIFO collects incoming characters.

The program assembles the characters into a command string. When Enter is pressed, the command is compared against the supported commands.

The appropriate LED control or status-reporting function is then executed.

## 9. Algorithm

1. Start the application.
2. Enable CPU interrupts.
3. Disable CPU and safety watchdogs.
4. Synchronize CPU cores.
5. Initialize ASCLIN0 UART.
6. Initialize EVADC module, Group 0 and Channel 0.
7. Start ADC queue conversion.
8. Configure LED1 and LED2 as outputs.
9. Configure Button1 as an input.
10. Read the initial ADC measurement.
11. Transmit the ECU welcome message.
12. Display the available PC commands.
13. Enter the continuous main loop:
    - Check UART receive FIFO.
    - Process received PC commands.
    - Monitor Button1.
    - Update ADC measurement every second.
    - Display ADC count, voltage and percentage.
    - Repeat continuously.
14. End.

## 10. Development Procedure

1. Open AURIX Development Studio.
2. Create the project named `Ex10_UART Based ECU Diagnostic Interface using AURIX TC375`.
3. Select the TC375 Lite Kit board configuration.
4. Select the TASKING compiler.
5. Preserve the generated startup, linker and CPU1 files.
6. Open `Cpu0_Main.c`.
7. Add the integrated application source code provided in Section 14.
8. Save the source file.
9. Build the project.
10. Check the compiler output for errors.
11. Generate the HEX file.
12. Connect the TC375 board through USB X4.
13. Verify the Infineon DAS JDS COM port in Windows Device Manager.
14. Flash the generated HEX file.
15. Open PuTTY using the detected COM port.
16. Configure PuTTY for 115200 baud, 8 data bits, no parity, 1 stop bit and no flow control.
17. Press the board RESET button.
18. Observe the welcome message and diagnostic information.
19. Rotate R32 and observe ADC changes.
20. Press and release Button1 and observe the terminal output and LED1.
21. Enter the LED control commands in PuTTY.
22. Enter STATUS and verify the ECU status report.

## 11. PuTTY Configuration

| Parameter | Setting |
|---|---|
| Connection type | Serial |
| Serial line | COM port detected in Device Manager |
| Speed | 115200 |
| Data bits | 8 |
| Stop bits | 1 |
| Parity | None |
| Flow control | None |

The COM-port number may differ between PCs or USB connections.

**Note:** The PuTTY terminal should be open before pressing RESET if the complete initial welcome message is to be observed.

## 12. Expected Output

### 12.1 Initial Welcome Message

```text
========================================
  AURIX TC375 ECU DIAGNOSTIC INTERFACE
========================================
Experiment 10 - Integrated Version
ASCLIN0 UART Communication
Baud Rate : 115200
UART Status : INITIALIZED
ADC Status  : INITIALIZED
BUTTON      : INITIALIZED
LED CONTROL : INITIALIZED
----------------------------------------
Hello from AURIX TC375!
----------------------------------------
```

The application also displays the available command list after the welcome message.

### 12.2 ADC Diagnostic Output

**Example:**

```text
ADC Count      : 2048
ADC Voltage    : 1.649 V
ADC Percentage : 50 %
Command>
```

The readings change as the potentiometer is rotated.

### 12.3 Button Monitoring Output

**When Button1 is pressed:**

```text
BUTTON1 : PRESSED
BUTTON1 ACTION: LED1 TOGGLED
```

**When Button1 is released:**

```text
BUTTON1 : RELEASED
```

### 12.4 LED1 Control

**PC Command:**

```text
LED1 ON
```

**Expected Response:**

```text
LED1 TURNED ON
```

**PC Command:**

```text
LED1 OFF
```

**Expected Response:**

```text
LED1 TURNED OFF
```

### 12.5 LED2 Control

**PC Command:**

```text
LED2 ON
```

**Expected Response:**

```text
LED2 TURNED ON
```

**PC Command:**

```text
LED2 OFF
```

**Expected Response:**

```text
LED2 TURNED OFF
```

### 12.6 ECU Status Command

**PC Command:**

```text
STATUS
```

**Example Response:**

```text
========== ECU LIVE STATUS ==========
ADC Count      : 2048
ADC Voltage    : 1.649 V
ADC Percentage : 50 %
BUTTON1        : RELEASED
LED1           : ON
LED2           : OFF
=====================================
```

The values depend on the current potentiometer, button and LED states.

## 13. Test Cases

| Test No. | Test Condition | Expected Result |
|---|---|---|
| 1 | Reset the TC375 with PuTTY open | Welcome message appears |
| 2 | Rotate R32 anticlockwise | ADC count approaches minimum |
| 3 | Rotate R32 to the middle | ADC count is approximately half-scale |
| 4 | Rotate R32 clockwise | ADC count approaches maximum |
| 5 | Monitor ADC voltage | Voltage follows ADC count |
| 6 | Monitor ADC percentage | Percentage follows potentiometer position |
| 7 | Press Button1 | Pressed message appears and LED1 toggles |
| 8 | Release Button1 | Released message appears |
| 9 | Enter LED1 ON | LED1 turns ON |
| 10 | Enter LED1 OFF | LED1 turns OFF |
| 11 | Enter LED2 ON | LED2 turns ON |
| 12 | Enter LED2 OFF | LED2 turns OFF |
| 13 | Enter STATUS | Current ECU status is displayed |
| 14 | Enter HELP | Command list is displayed |
| 15 | Continue using the terminal | ADC monitoring continues |

## 14. Observation Tables

### 14.1 ADC Observation Table

| Sl. No. | Potentiometer Position | ADC Count | Voltage (V) | Percentage (%) |
|---|---|---|---|---|
| 1 | Fully anticlockwise | | | |
| 2 | 25% approximately | | | |
| 3 | Middle position | | | |
| 4 | 75% approximately | | | |
| 5 | Fully clockwise | | | |

### 14.2 Button Observation Table

| Sl. No. | Button Condition | Terminal Indication | LED1 Condition |
|---|---|---|---|
| 1 | Released | | |
| 2 | Pressed | | |
| 3 | Released again | | |
| 4 | Pressed again | | |

### 14.3 LED Command Observation Table

| Sl. No. | PC Command | Expected LED Condition | Observed Result |
|---|---|---|---|
| 1 | LED1 ON | LED1 ON | |
| 2 | LED1 OFF | LED1 OFF | |
| 3 | LED2 ON | LED2 ON | |
| 4 | LED2 OFF | LED2 OFF | |

### 14.4 ECU Status Observation Table

| Parameter | Expected Observation | Actual Observation |
|---|---|---|
| ADC count | Changes with R32 | |
| ADC voltage | Changes with R32 | |
| ADC percentage | Changes with R32 | |
| Button1 | Pressed/Released | |
| LED1 | ON/OFF | |
| LED2 | ON/OFF | |

## 15. Complete Source Code – Cpu0_Main.c

The complete integrated source used for this experiment is the final working Experiment 10 implementation.

It contains all the following functions:

| Function | Description |
|---|---|
| `UART_Init()` | ASCLIN0 initialization |
| `UART_SendString()` | UART transmission |
| `ADC_Init()` | EVADC initialization |
| `ADC_ReadPotentiometer()` | ADC measurement and conversion |
| `LED_Init()` | LED initialization |
| `BUTTON_Init()` | Button initialization |
| `LED1_Set()` and `LED2_Set()` | LED control |
| `UART_DisplayADC()` | ADC diagnostic output |
| `UART_DisplayStatus()` | ECU status reporting |
| `UART_DisplayHelp()` | Available command display |
| `UART_ProcessCommand()` | Command interpretation |
| `UART_ProcessReceivedData()` | UART reception and command collection |
| `BUTTON_Process()` | Button monitoring and debouncing |
| `UART_DisplayWelcomeMessage()` | Initial welcome message |
| `core0_main()` | Integrated application main loop |

## Program Source Code

[View Cpu0_Main.c](./Cpu0_Main.c)

