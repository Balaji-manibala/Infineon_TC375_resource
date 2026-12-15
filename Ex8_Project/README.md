# EXPERIMENT 8
# AUTOMOTIVE INSTRUMENT CLUSTER SIMULATION USING INFINEON AURIX TC375

## Experiment Details

| Item | Description |
|---|---|
| Experiment No. | 08 |
| Experiment Title | Automotive Instrument Cluster Simulation using AURIX TC375 |
| Microcontroller | Infineon AURIX TC375 |
| Development Board | AURIX TC375 Lite Kit V2.0 (LQFP176) |
| IDE | AURIX Development Studio 1.10.40 |
| Compiler | TASKING |
| Communication Protocol | CAN – 500 kbps |
| CAN Analysis Tool | TSMaster |
| Project Name | Ex8_Automotive Instrument Cluster Simulation using AURIX TC375 |
| Verification | Physically tested on the TC375 Lite Kit |

---

## 1. Aim

To design and implement an automotive instrument cluster simulation using the Infineon AURIX TC375 microcontroller by integrating ADC-based vehicle speed measurement, software PWM-based LED brightness control, CAN-based engine parameter reception, warning indication, and periodic CAN feedback transmission.

## 2. Objectives

1. Read an analog input from the onboard potentiometer using the EVADC module.
2. Convert the ADC value into vehicle speed in km/h.
3. Control LED1 brightness according to the calculated vehicle speed using software PWM.
4. Receive engine RPM, fuel level, and coolant temperature through CAN communication.
5. Implement automotive warning conditions for overspeed, low fuel, and high coolant temperature.
6. Indicate warning conditions using LED2 with priority-based operation.
7. Transmit vehicle speed information periodically through CAN ID `0x322`.
8. Transmit engine information periodically through CAN ID `0x323`.
9. Transmit indicator and warning information periodically through CAN ID `0x324`.
10. Monitor incoming and outgoing CAN data using TSMaster.

## 3. Automotive Relevance

An automotive instrument cluster provides important vehicle information to the driver, including:

- Vehicle speed
- Engine RPM
- Fuel level
- Engine coolant temperature
- Warning and indicator status

Modern instrument clusters receive information from different ECUs through the Controller Area Network (CAN).

This experiment demonstrates a simplified instrument cluster architecture using the AURIX TC375. The potentiometer represents a vehicle speed sensor input, while CAN messages represent information received from other vehicle ECUs.

The microcontroller processes these inputs, controls the indicator LEDs, detects abnormal operating conditions, and transmits the processed information back through CAN.

## 4. Hardware and Software Requirements

### 4.1 Hardware Requirements

| Sl. No. | Component | Purpose |
|---|---|---|
| 1 | Infineon AURIX TC375 Lite Kit V2.0 | Main microcontroller board |
| 2 | Onboard potentiometer R32 | Vehicle speed input |
| 3 | LED1 – P00.5 | Speed indication using brightness control |
| 4 | LED2 – P00.6 | Warning indication |
| 5 | USB-CAN adapter (Waveshare USB-CAN V2.12) | CAN communication |
| 6 | CAN bus connection | CAN data exchange |
| 7 | USB cable | Programming and debugging |
| 8 | PC | Development and monitoring |

### 4.2 Software Requirements

| Software | Purpose |
|---|---|
| AURIX Development Studio 1.10.40 | Embedded C development |
| TASKING Compiler | Compilation |
| AURIX Flasher Software Tool | Flash programming |
| TSMaster | CAN transmission and monitoring |
| Windows PowerShell | Project and file management |

## 5. Pin Configuration

| Peripheral | TC375 Pin | Function |
|---|---|---|
| Potentiometer R32 | AN0 – EVADC Group 0, Channel 0 | Analog speed input |
| LED1 | P00.5 | Speed indication |
| LED2 | P00.6 | Warning indication |
| CAN0 TX | P20.8 | CAN transmission |
| CAN0 RX | P20.7 | CAN reception |
| CAN Transceiver Standby | P20.6 | LOW enables normal operation |

## 6. Project Creation

In AURIX Development Studio:

1. Select **File → New → New AURIX Project**.
2. Project name: `Ex4_ADC Potentiometer Reading using AURIX TC375`.
3. Select board: `KIT_A2G_TC375_LITE`.
4. Select the TASKING compiler.
5. Use the full iLLD driver set if the project wizard offers that choice.
6. Keep the generated startup, linker and CPU1 files.
7. Open `Cpu0_Main.c`.

### Important Settings to Maintain for All Experiments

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

## 7. Theory

### 7.1 Analog-to-Digital Conversion (ADC)

The onboard potentiometer provides an analog voltage to the EVADC module.

The AURIX TC375 converts the analog input into a digital value.

For a 12-bit ADC:

$$
ADC_{max}=2^{12}-1=4095
$$

The potentiometer voltage is calculated as:

$$
V_{pot}=\frac{ADC_{value}\times 3.3}{4095}
$$

The vehicle speed is calculated using a range of 0–200 km/h:

$$
VehicleSpeed=\frac{ADC_{value}\times 200}{4095}
$$

The calculated speed is used for LED1 brightness control and CAN feedback transmission.

### 7.2 Software PWM

Pulse Width Modulation (PWM) controls the average power supplied to an LED by switching the output between ON and OFF states.

The duty cycle is:

$$
DutyCycle=\frac{T_{ON}}{T_{Period}}\times 100
$$

In this experiment, software PWM is implemented using the System Timer Module (STM).

The PWM frequency is 200 Hz.

$$
T_{Period}=\frac{1}{f_{PWM}}=\frac{1}{200}=5\ ms
$$

The LED1 brightness changes according to vehicle speed:

| Vehicle Speed | Approximate Duty Cycle |
|---|---|
| 0 km/h | 0% |
| 50 km/h | 25% |
| 100 km/h | 50% |
| 150 km/h | 75% |
| 200 km/h | 100% |

LED1 is active-low, so the software PWM logic accounts for the inverted electrical output.

### 7.3 CAN Communication

Controller Area Network (CAN) is a serial communication protocol widely used in automotive electronic control units.

In this experiment, CAN0 operates at 500 kbps using standard 11-bit identifiers.

The instrument cluster receives engine-related information through CAN ID `0x321`.

The received message contains:

- Engine RPM
- Fuel level
- Coolant temperature

The AURIX TC375 also transmits three feedback messages:

- `0x322` – Speed feedback
- `0x323` – Engine feedback
- `0x324` – Indicator and warning feedback

All feedback frames use DLC 8 and are transmitted periodically every 100 ms.

### 7.4 CAN Receive Message – ID 0x321

The external CAN device or TSMaster transmits the engine information.

| Byte | Parameter | Data Format |
|---|---|---|
| Byte 0 | Engine RPM – Low byte | 8-bit |
| Byte 1 | Engine RPM – High byte | 8-bit |
| Byte 2 | Fuel level | Percentage |
| Byte 3 | Coolant temperature | °C |
| Byte 4–7 | Reserved | 0 |

The engine RPM is decoded as a 16-bit little-endian value:

$$
RPM=Byte0+(Byte1\times256)
$$

**Example:**

```text
88 13 50 5A 00 00 00 00

## 7.4 CAN Receive Message – ID 0x321

The external CAN device or TSMaster transmits the engine information.

| Parameter | Value |
|---|---|
| Engine RPM | 5000 RPM |
| Fuel Level | 80% |
| Coolant Temperature | 90°C |

## 7.5 CAN Speed Feedback – ID 0x322

The AURIX transmits potentiometer and vehicle speed information.

| Byte | Parameter | Data Format |
|---|---|---|
| Byte 0–1 | Potentiometer voltage | mV, uint16 little-endian |
| Byte 2–3 | Vehicle speed | km/h, uint16 little-endian |
| Byte 4–5 | Raw ADC value | uint16 little-endian |
| Byte 6–7 | Reserved | 0 |

**Example:**

```text
8D 02 27 00 2A 03 00 00
```

**Decoded values:**

| Parameter | Value |
|---|---|
| Potentiometer voltage | 653 mV |
| Vehicle speed | 39 km/h |
| Raw ADC value | 810 |

The values change as the potentiometer is rotated.

## 7.6 CAN Engine Feedback – ID 0x323

This frame transmits the current engine parameters and CAN reception status.

| Byte | Parameter | Data Format |
|---|---|---|
| Byte 0–1 | Engine RPM | uint16 little-endian |
| Byte 2 | Fuel level | Percentage |
| Byte 3 | Coolant temperature | °C |
| Byte 4 | CAN data received flag | 0 or 1 |
| Byte 5 | Reserved | 0 |
| Byte 6–7 | CAN receive message count | uint16 little-endian |

**Example:**

```text
88 13 50 5A 01 00 03 00
```

**Decoded values:**

| Parameter | Value |
|---|---|
| Engine RPM | 5000 RPM |
| Fuel level | 80% |
| Coolant temperature | 90°C |
| CAN data received | 1 |
| CAN receive message count | 3 |

## 7.7 CAN Indicator and Warning Feedback – ID 0x324

This frame provides the current LED and warning status.

| Byte | Parameter | Data Format |
|---|---|---|
| Byte 0 | LED1 PWM duty cycle | 0–100% |
| Byte 1 | LED1 logical status | 0 or 1 |
| Byte 2 | LED2 logical status | 0 or 1 |
| Byte 3 | Warning flags | Bit field |
| Byte 4 | Warning mode | 0–3 |
| Byte 5–7 | Reserved | 0 |

**Warning flag definitions:**

| Bit | Meaning |
|---|---|
| Bit 0 | Overspeed warning |
| Bit 1 | Low fuel warning |
| Bit 2 | High coolant warning |
| Bit 3 | Any warning |
| Bit 4–7 | Reserved |

**Warning mode definitions:**

| Value | Warning Mode |
|---|---|
| 0 | No warning |
| 1 | Low fuel |
| 2 | Overspeed |
| 3 | High coolant |

**Example:**

```text
28 01 01 0B 02 00 00 00
```

This indicates:

- LED1 duty cycle: 40%
- LED1 logical status: ON
- LED2 logical status: ON
- Warning flags: overspeed, low fuel, and any warning
- Active priority warning mode: overspeed

## 7.8 Warning Detection

The experiment uses three warning conditions.

| Warning | Condition |
|---|---|
| Overspeed | Vehicle speed ≥ 120 km/h |
| Low fuel | Fuel level ≤ 15% |
| High coolant temperature | Coolant temperature ≥ 110°C |

The warning system updates LED2 according to priority.

| Priority | Warning | LED2 Behaviour |
|---|---|---|
| 1 | High coolant | Continuously ON |
| 2 | Overspeed | Fast flashing |
| 3 | Low fuel | Slow flashing |
| – | No warning | OFF |

When multiple warnings occur simultaneously, LED2 indicates the highest-priority warning. The CAN warning flags continue to represent all active warnings independently.

LED1 remains dedicated to vehicle speed indication and does not flash for warning conditions.

## 8. System Architecture

The instrument cluster simulation follows this functional flow:

1. Read the analog potentiometer input using EVADC.
2. Convert the ADC reading into voltage and vehicle speed.
3. Update LED1 brightness using software PWM.
4. Receive CAN ID 0x321.
5. Decode engine RPM, fuel level, and coolant temperature.
6. Evaluate overspeed, low-fuel, and high-coolant warning conditions.
7. Update LED2 according to warning priority.
8. Transmit speed feedback using CAN ID 0x322.
9. Transmit engine feedback using CAN ID 0x323.
10. Transmit indicator and warning feedback using CAN ID 0x324.

## 9. Algorithm

1. Start the program.
2. Disable CPU and safety watchdogs.
3. Synchronize CPU0 with CPU1.
4. Initialize EVADC.
5. Initialize GPIO pins for LED1 and LED2.
6. Initialize software PWM.
7. Initialize CAN0 at 500 kbps.
8. Configure CAN reception for ID 0x321.
9. Configure CAN transmission using dedicated transmit buffers.
10. Read the potentiometer ADC value.
11. Calculate potentiometer voltage and vehicle speed.
12. Update LED1 PWM duty cycle.
13. Check for a new CAN message.
14. Decode RPM, fuel level, and coolant temperature.
15. Evaluate warning conditions.
16. Update LED2 warning indication.
17. Every 100 ms, transmit CAN feedback frames 0x322, 0x323, and 0x324.
18. Repeat the process continuously.

## 9.2 Main Software Modules

| Function | Purpose |
|---|---|
| `ADC_Init()` | Initializes EVADC |
| `ADC_ReadPotentiometer()` | Reads potentiometer and calculates speed |
| `CAN_Init()` | Initializes CAN0 for reception and transmission |
| `CAN_ReadInstrumentData()` | Receives and decodes ID 0x321 |
| `SoftwarePWM_Init()` | Initializes software PWM timing |
| `SoftwarePWM_SetDutyCycle()` | Updates LED1 brightness |
| `SoftwarePWM_RunForWindow()` | Generates software PWM output |
| `Cluster_UpdateSpeedIndicator()` | Maps speed to LED1 duty cycle |
| `Cluster_UpdateWarnings()` | Evaluates warning conditions |
| `LED2_UpdateWarningIndicator()` | Controls LED2 warning patterns |
| `CAN_TransmitFeedback()` | Transmits feedback frames 0x322, 0x323 and 0x324 |

## 10. Procedure

### 10.1 Hardware Setup

1. Connect the AURIX TC375 Lite Kit to the PC using USB.
2. Connect the USB-CAN adapter to the PC.
3. Connect the CAN adapter to the CAN bus.
4. Ensure CAN-H and CAN-L are connected correctly.
5. Ensure the CAN transceiver is enabled through P20.6 LOW.
6. Connect the potentiometer input using the onboard R32.
7. Verify the onboard LED1 and LED2.

### 10.2 Build and Flash the Program

1. Open the Ex8 project in AURIX Development Studio.
2. Open `Cpu0_Main.c`.
3. Verify that the final Part 5 source is present.
4. Build the project.
5. Confirm that the build completes without errors.
6. Generate the HEX file.
7. Open AURIX Flasher Software Tool.
8. Connect to the TC375 device.
9. Select the generated HEX file.
10. Erase and program the flash.
11. Reset the board and start execution.

### 10.3 TSMaster Configuration

Configure TSMaster with the following settings:

| Parameter | Configuration |
|---|---|
| CAN channel | USB-CAN adapter channel |
| Bitrate | 500 kbps |
| Frame format | Standard CAN |
| Identifier length | 11-bit |
| DLC | 8 |
| CAN ID for transmission | 0x321 |
| CAN IDs for reception | 0x322, 0x323, 0x324 |

Configure TSMaster to transmit the incoming instrument data frame 0x321 periodically.

The three feedback IDs should be monitored in the CAN receive window.

### 10.4 Normal Operating Condition

Transmit the following frame from TSMaster:

| CAN ID | DLC | Data |
|---|---|---|
| 0x321 | 8 | `88 13 50 5A 00 00 00 00` |

**Expected decoded values:**

| Parameter | Expected Value |
|---|---|
| Engine RPM | 5000 |
| Fuel | 80% |
| Coolant | 90°C |

Observe the outgoing messages 0x322, 0x323, and 0x324.

Rotate the potentiometer and observe changes in speed feedback and LED1 brightness.

### 10.5 Low Fuel Warning Test

**Transmit:**

| CAN ID | DLC | Data |
|---|---|---|
| 0x321 | 8 | `B8 0B 0A 5A 00 00 00 00` |

**Expected values:**

- Engine RPM: 3000
- Fuel: 10%
- Coolant: 90°C

**Expected result:**

- Low-fuel warning becomes active.
- LED2 flashes slowly.
- CAN ID 0x324 reports the low-fuel warning flag.

### 10.6 High Coolant Temperature Warning Test

**Transmit:**

| CAN ID | DLC | Data |
|---|---|---|
| 0x321 | 8 | `88 13 50 78 00 00 00 00` |

**Expected values:**

- Engine RPM: 5000
- Fuel: 80%
- Coolant: 120°C

**Expected result:**

- High coolant warning becomes active.
- LED2 remains continuously ON.
- CAN ID 0x324 reports the high-coolant warning flag.

### 10.7 Overspeed Warning Test

1. Keep the incoming CAN frame at normal engine values.
2. Rotate the potentiometer until the calculated vehicle speed reaches 120 km/h or higher.
3. Observe LED1 brightness.
4. Observe LED2.

**Expected result:**

- LED1 brightness continues to represent vehicle speed.
- LED2 flashes rapidly for overspeed.
- CAN ID 0x322 reports the changing vehicle speed.
- CAN ID 0x324 reports the overspeed warning flag.

### 10.8 Multiple Warning Test

Activate multiple warning conditions, for example:

- Vehicle speed ≥ 120 km/h
- Fuel level ≤ 15%
- Coolant temperature ≥ 110°C

**Expected result:**

- All corresponding warning flags are set in CAN ID 0x324.
- High coolant has the highest LED2 priority and therefore keeps LED2 continuously ON.
- LED1 continues to indicate vehicle speed.

### 10.9 Normal Recovery Test

Transmit normal engine data:

| CAN ID | DLC | Data |
|---|---|---|
| 0x321 | 8 | `00 00 64 5A 00 00 00 00` |

Set the potentiometer to a speed below the overspeed threshold.

**Expected result:**

- Engine RPM: 0
- Fuel: 100%
- Coolant: 90°C
- All warnings clear.
- LED2 turns OFF.

## 11. Expected Output

### 11.1 Hardware Output

| Input Condition | LED1 | LED2 |
|---|---|---|
| Vehicle speed = 0 km/h | OFF | OFF |
| Vehicle speed increases | Brightness increases | OFF |
| Vehicle speed ≥ 120 km/h | Speed-dependent brightness | Fast flashing |
| Fuel ≤ 15% | Speed-dependent brightness | Slow flashing |
| Coolant ≥ 110°C | Speed-dependent brightness | Continuously ON |
| Multiple warnings | Speed-dependent brightness | Highest-priority warning |
| All parameters normal | Speed-dependent brightness | OFF |

### 11.2 CAN Output

| CAN ID | Direction | Description | Transmission |
|---|---|---|---|
| 0x321 | TSMaster → AURIX | Engine RPM, fuel, coolant | External input |
| 0x322 | AURIX → TSMaster | Pot voltage, speed, ADC | Every 100 ms |
| 0x323 | AURIX → TSMaster | RPM, fuel, coolant, receive status | Every 100 ms |
| 0x324 | AURIX → TSMaster | LED status, duty cycle, warnings | Every 100 ms |

## 12. Observation Table

Students should record their actual observations during the experiment.

| Test | Potentiometer / Speed | RPM | Fuel | Coolant | LED1 | LED2 | CAN Feedback |
|---|---|---|---|---|---|---|---|
| Normal | Variable | 5000 | 80% | 90°C | Variable brightness | OFF | 0x322, 0x323, 0x324 |
| Low fuel | Variable | 3000 | 10% | 90°C | Variable brightness | Slow flashing | All three |
| High coolant | Variable | 5000 | 80% | 120°C | Variable brightness | Continuous ON | All three |
| Overspeed | ≥120 km/h | 5000 | 80% | 90°C | High brightness | Fast flashing | All three |
| Multiple warnings | ≥120 km/h | 5000 | 10% | 120°C | High brightness | Continuous ON | All three |
| Normal recovery | Below 120 km/h | 0 | 100% | 90°C | Variable brightness | OFF | All three |

## 13. Result

The automotive instrument cluster simulation was successfully implemented and physically tested using the Infineon AURIX TC375 Lite Kit V2.0.

The potentiometer input was converted into vehicle speed using EVADC, and LED1 brightness was controlled using software PWM.

Engine RPM, fuel level, and coolant temperature were received through CAN ID 0x321. The warning system detected overspeed, low fuel, and high coolant temperature conditions and controlled LED2 according to the defined priority.

The microcontroller also transmitted the speed, engine, and indicator/warning feedback through CAN IDs 0x322, 0x323, and 0x324, respectively. All four CAN identifiers were verified using TSMaster.

## Program Source Code

[View Cpu0_Main.c](./Cpu0_Main.c)
