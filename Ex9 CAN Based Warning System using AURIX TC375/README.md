
# Experiment 9 – CAN-Based Warning System Using Infineon AURIX TC375

**M.Tech Automotive Engineering – Embedded Systems and Automotive Electronics Practical Laboratory**

## 1. Aim

To design and implement a CAN-based automotive warning system using the Infineon AURIX TC375 microcontroller, where vehicle parameters are received through CAN communication, evaluated against predefined warning thresholds, and indicated using LEDs. The system also transmits the vehicle data and warning status back to a CAN monitoring tool.

## 2. Objectives

1. Configure CAN communication at 500 kbps using CAN0.
2. Receive simulated vehicle parameters from TSMaster through CAN ID `0x401`.
3. Decode vehicle speed, engine RPM, fuel level and coolant temperature.
4. Detect vehicle overspeed, engine overspeed, low fuel and high coolant temperature.
5. Implement warning priority and simultaneous warning detection.
6. Control two LEDs according to the warning conditions.
7. Transmit warning status and vehicle parameters through CAN ID `0x402`.
8. Verify all nine operating conditions using TSMaster.

## 3. Hardware and Software Requirements

| Item | Specification |
|---|---|
| Microcontroller board | Infineon AURIX TC375 Lite Kit V2.0 (LQFP176) |
| IDE | AURIX Development Studio 1.10.40 |
| Compiler | TASKING |
| CAN interface | Waveshare USB-CAN V2.12 |
| CAN monitoring software | TSMaster |
| CAN transceiver | Board CAN interface |
| LED1 | P00.5, active-low |
| LED2 | P00.6, active-low |
| CAN0 TX | P20.8 |
| CAN0 RX | P20.7 |
| CAN transceiver enable | P20.6, LOW for normal mode |

## 4. Pin Configuration

| TC375 Pin | Function | Description |
|---|---|---|
| P20.8 | CAN0 TX | CAN transmission |
| P20.7 | CAN0 RX | CAN reception |
| P20.6 | CAN transceiver control | LOW enables normal operation |
| P00.5 | LED1 | Vehicle/engine overspeed indication |
| P00.6 | LED2 | Fuel/coolant warning indication |

**LED Logic:** Both LEDs are active-low. Writing LOW turns the LED ON; writing HIGH turns it OFF.

## 5. Create the New Project

In AURIX Development Studio:

1. Select **File → New → New AURIX Project**.
2. Project name: `Ex4_ADC Potentiometer Reading using AURIX TC375`
3. Select board: `KIT_A2G_TC375_LITE`.
4. Select the TASKING compiler.
5. Use the full iLLD driver set if the project wizard offers that choice.
6. Keep the generated startup, linker and CPU1 files.
7. Open `Cpu0_Main.c`.

### 5.1 Important Settings to Maintain for All Experiments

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

### 5.2 CAN Communication Configuration

| Parameter | Input Message | Output Message |
|---|---|---|
| CAN ID | 0x401 | 0x402 |
| Direction | TSMaster → TC375 | TC375 → TSMaster |
| Frame format | Standard | Standard |
| Frame type | Data frame | Data frame |
| DLC | 8 bytes | 8 bytes |
| Baud rate | 500 kbps | 500 kbps |

## 6. Theory

In an automotive electronic control unit (ECU), vehicle parameters such as speed, engine RPM, fuel level and coolant temperature are monitored continuously. When any parameter crosses a predefined limit, the ECU generates a warning to alert the driver.

The Controller Area Network (CAN) protocol is widely used in automotive applications to exchange information between electronic control units. In this experiment, TSMaster acts as a vehicle-data simulator and CAN monitoring tool, while the AURIX TC375 acts as the warning-system ECU.

The TC375 receives the simulated vehicle parameters through CAN ID `0x401`, evaluates the values against predefined thresholds, controls the LEDs and transmits the processed information through CAN ID `0x402`.

### 6.1 Warning Thresholds

| Vehicle Parameter | Warning Condition | Description |
|---|---|---|
| Vehicle speed | ≥ 120 km/h | Vehicle overspeed |
| Engine RPM | ≥ 6000 RPM | Engine overspeed |
| Fuel level | ≤ 15% | Low fuel |
| Coolant temperature | ≥ 110°C | High coolant temperature |

**Note:** These are demonstration thresholds selected for this experiment, not universal automotive safety limits.

### 6.2 Warning Indication Logic

- **LED1:** Indicates vehicle overspeed or engine overspeed. It flashes rapidly when either condition is active.
- **LED2:** Indicates low fuel or high coolant temperature.
- **Low fuel:** LED2 flashes slowly.
- **High coolant temperature:** LED2 remains continuously ON.
- **Simultaneous low fuel and high coolant temperature:** High coolant takes priority and LED2 remains continuously ON.

### 6.3 Warning Priority

When multiple warnings occur simultaneously, the warning mode is selected using this priority:

| Priority | Warning Condition | Mode |
|---|---|---|
| 1 | High coolant temperature | 04 |
| 2 | Engine overspeed | 03 |
| 3 | Vehicle overspeed | 02 |
| 4 | Low fuel | 01 |
| 5 | Normal operation | 00 |

The individual warning flags remain active even when another warning has higher priority. Thus, the system does not lose information about simultaneous warning conditions.

## 7. CAN Message Definitions

### 7.1 Incoming Message – CAN ID 0x401

The eight-byte CAN message sent from TSMaster to the TC375 has the following structure.

| Byte | Signal | Description |
|---|---|---|
| 0 | Speed LSB | Lower byte of vehicle speed |
| 1 | Speed MSB | Upper byte of vehicle speed |
| 2 | RPM LSB | Lower byte of engine RPM |
| 3 | RPM MSB | Upper byte of engine RPM |
| 4 | Fuel level | Fuel percentage |
| 5 | Coolant temperature | Temperature in °C |
| 6 | Reserved | Set to 00 |
| 7 | Reserved | Set to 00 |

Speed and RPM are transmitted as unsigned 16-bit little-endian values.

**Examples:**

```text
Speed = 0x003C = 60 km/h
RPM   = 0x0BB8 = 3000 RPM
```

### 7.2 Outgoing Message – CAN ID 0x402

The TC375 transmits the processed vehicle information and warning status to TSMaster.

| Byte | Signal | Description |
|---|---|---|
| 0 | Warning flags | Active warning bits |
| 1 | Warning mode | Highest-priority warning |
| 2 | Vehicle speed | Speed in km/h, limited to one byte |
| 3 | RPM LSB | Lower byte of engine RPM |
| 4 | RPM MSB | Upper byte of engine RPM |
| 5 | Fuel level | Fuel percentage |
| 6 | Coolant temperature | Temperature in °C |
| 7 | TX counter | Transmission counter |

### 7.3 Warning Flag Definition

Byte 0 of CAN ID `0x402` contains the warning flags.

| Bit | Mask | Meaning |
|---|---|---|
| Bit 0 | 0x01 | Vehicle overspeed |
| Bit 1 | 0x02 | Engine overspeed |
| Bit 2 | 0x04 | Low fuel |
| Bit 3 | 0x08 | High coolant temperature |
| Bit 4 | 0x10 | At least one warning is active |

For example, when all four individual warnings are active:

```text
0x01 + 0x02 + 0x04 + 0x08 + 0x10 = 0x1F
```

Therefore, Byte 0 becomes `1F`.

## 8. Algorithm

1. Start the application on CPU0.
2. Disable the CPU and safety watchdogs.
3. Initialize the GPIO pins for LED1 and LED2.
4. Configure P20.6 to enable the CAN transceiver.
5. Initialize CAN0 Node0 at 500 kbps.
6. Configure the CAN receiver to accept the incoming standard CAN message with ID `0x401`.
7. Configure the CAN transmitter to send warning feedback using ID `0x402`.
8. Continuously check for incoming CAN messages.
9. Read the vehicle speed, engine RPM, fuel level and coolant temperature.
10. Evaluate each parameter against its warning threshold.
11. Generate the individual warning flags and the combined warning flag.
12. Determine the highest-priority warning mode.
13. Update LED1 and LED2 according to the warning conditions.
14. Transmit the processed vehicle data and warning status through CAN ID `0x402`.
15. Repeat the process continuously.

## 9. Experimental Procedure

### 9.1 Hardware Setup

1. Connect the AURIX TC375 Lite Kit to the computer.
2. Connect the Waveshare USB-CAN interface to the CAN network.
3. Ensure the CAN connections are correctly wired and the network is properly terminated.
4. Connect the board and CAN interface to their required power sources.
5. Verify that the CAN transceiver is enabled.

### 9.2 Software Setup

1. Open AURIX Development Studio 1.10.40.
2. Create a new AURIX project named:

   `Ex9_CAN Based Warning System using AURIX TC375`

3. Select the `KIT_A2G_TC375_LITE` board configuration.
4. Select the TASKING compiler.
5. Retain the generated startup and linker configuration files.
6. Use the completed `Cpu0_Main.c` source code for this experiment.
7. Build the project and check that there are no compiler errors.
8. Flash the generated program into the TC375 board.

### 9.3 TSMaster Configuration

1. Open TSMaster.
2. Select the connected Waveshare USB-CAN interface.
3. Configure the CAN baud rate to 500 kbps.
4. Select Standard CAN frame format.
5. Configure a transmit message with CAN ID `0x401`.
6. Set the DLC to 8.
7. Configure the receive monitor to observe CAN ID `0x402`.
8. Start the CAN communication.

### 9.4 Test Execution

Transmit the following nine test messages individually through CAN ID `0x401`.

## 10. Test Cases and Expected Results

The following are the final test cases for the experiment.

### Test 1 – Normal Operating Condition

**TSMaster Input – CAN ID 0x401**

```text
3C 00 B8 0B 50 5A 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
00 00 3C B8 0B 50 5A XX
```

**Expected Results:**

- Speed: 60 km/h; RPM: 3000
- Fuel: 80%; Coolant: 90°C
- Warning flags: `00`; Mode: `00`
- LED1 OFF; LED2 OFF.

### Test 2 – Vehicle Overspeed

**TSMaster Input – CAN ID 0x401**

```text
82 00 A0 0F 50 5A 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
11 02 82 A0 0F 50 5A XX
```

**Expected Results:**

- Speed: 130 km/h; RPM: 4000
- Fuel: 80%; Coolant: 90°C
- Warning flags: `11`; Mode: `02`
- LED1 fast flashing; LED2 OFF.

### Test 3 – Engine Overspeed

**TSMaster Input – CAN ID 0x401**

```text
3C 00 64 19 50 5A 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
12 03 3C 64 19 50 5A XX
```

**Expected Results:**

- Speed: 60 km/h; RPM: 6500
- Fuel: 80%; Coolant: 90°C
- Warning flags: `12`; Mode: `03`
- LED1 fast flashing; LED2 OFF.

### Test 4 – Low Fuel Warning

**TSMaster Input – CAN ID 0x401**

```text
3C 00 B8 0B 0A 5A 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
14 01 3C B8 0B 0A 5A XX
```

**Expected Results:**

- Speed: 60 km/h; RPM: 3000
- Fuel: 10%; Coolant: 90°C
- Warning flags: `14`; Mode: `01`
- LED1 OFF; LED2 slow flashing.

### Test 5 – High Coolant Temperature

**TSMaster Input – CAN ID 0x401**

```text
3C 00 B8 0B 50 78 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
18 04 3C B8 0B 50 78 XX
```

**Expected Results:**

- Speed: 60 km/h; RPM: 3000
- Fuel: 80%; Coolant: 120°C
- Warning flags: `18`; Mode: `04`
- LED1 OFF; LED2 continuously ON.

### Test 6 – Vehicle Overspeed and Low Fuel

**TSMaster Input – CAN ID 0x401**

```text
82 00 A0 0F 0A 5A 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
15 02 82 A0 0F 0A 5A XX
```

**Expected Results:**

- Speed: 130 km/h; RPM: 4000
- Fuel: 10%; Coolant: 90°C
- Warning flags: `15`; Mode: `02`
- LED1 fast flashing; LED2 slow flashing.

### Test 7 – Engine Overspeed and Low Fuel

**TSMaster Input – CAN ID 0x401**

```text
3C 00 64 19 0A 5A 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
16 03 3C 64 19 0A 5A XX
```

**Expected Results:**

- Speed: 60 km/h; RPM: 6500
- Fuel: 10%; Coolant: 90°C
- Warning flags: `16`; Mode: `03`
- LED1 fast flashing; LED2 slow flashing.

### Test 8 – High Coolant and Low Fuel

**TSMaster Input – CAN ID 0x401**

```text
3C 00 B8 0B 0A 78 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
1C 04 3C B8 0B 0A 78 XX
```

**Expected Results:**

- Speed: 60 km/h; RPM: 3000
- Fuel: 10%; Coolant: 120°C
- Warning flags: `1C`; Mode: `04`
- LED1 OFF; LED2 continuously ON.

### Test 9 – All Four Warnings Simultaneously

**TSMaster Input – CAN ID 0x401**

```text
82 00 64 19 0A 78 00 00
```

**Expected TC375 Output – CAN ID 0x402**

```text
1F 04 82 64 19 0A 78 XX
```

**Expected Results:**

- Speed: 130 km/h; RPM: 6500
- Fuel: 10%; Coolant: 120°C
- Warning flags: `1F`; Mode: `04`
- LED1 fast flashing; LED2 continuously ON.

**Note:** `XX` represents the changing transmission counter in Byte 7. The first seven bytes are the expected warning and vehicle-data values.

## 11. How to Calculate Warning Flags

This is useful for explaining the CAN data to students.

For Test 9, all four warnings are active:

| Warning | Bit | Hex Value |
|---|---|---|
| Vehicle overspeed | Bit 0 | 01 |
| Engine overspeed | Bit 1 | 02 |
| Low fuel | Bit 2 | 04 |
| High coolant | Bit 3 | 08 |
| Any warning | Bit 4 | 10 |
| **Combined result** | | **1F** |

The combined warning flag is calculated as:

\[
01+02+04+08+10=1F
\]

Thus, Byte 0 becomes `1F`.

## 12. Observation Table

You can record the physical test results in this table.

| Test | Warning Condition | Expected Flags | Expected Mode | LED1 | LED2 |
|---|---|---|---|---|---|
| 1 | Normal | 00 | 00 | OFF | OFF |
| 2 | Vehicle overspeed | 11 | 02 | Fast flash | OFF |
| 3 | Engine overspeed | 12 | 03 | Fast flash | OFF |
| 4 | Low fuel | 14 | 01 | OFF | Slow flash |
| 5 | High coolant | 18 | 04 | OFF | ON |
| 6 | Overspeed + low fuel | 15 | 02 | Fast flash | Slow flash |
| 7 | Engine overspeed + low fuel | 16 | 03 | Fast flash | Slow flash |
| 8 | High coolant + low fuel | 1C | 04 | OFF | ON |
| 9 | All warnings | 1F | 04 | Fast flash | ON |

## 13. Result

The CAN-based automotive warning system was implemented using the Infineon AURIX TC375 microcontroller. Vehicle parameters were received through CAN ID `0x401`, evaluated against predefined warning thresholds, and indicated using LEDs. The warning status and vehicle information were transmitted through CAN ID `0x402`.

The system demonstrated normal operation, individual warning conditions and multiple simultaneous warning conditions using CAN communication.

## Program Source Code

[View Cpu0_Main.c](./Cpu0_Main.c)