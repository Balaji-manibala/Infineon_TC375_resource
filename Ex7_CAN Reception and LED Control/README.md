
# Ex7 – CAN Message Reception and LED Control Using AURIX TC375

## 1. Aim

To develop and implement a CAN message reception application using the Infineon AURIX TC375 microcontroller and control onboard LEDs based on the received CAN data.

## 2. Objectives

1. Understand CAN bus communication and message reception.
2. Configure the AURIX TC375 CAN controller.
3. Configure CAN communication at 500 kbps.
4. Receive CAN messages with a specific identifier (`0x123`).
5. Extract the received CAN data bytes.
6. Control two onboard LEDs based on received CAN commands.
7. Monitor and transmit CAN messages using TSMaster and a USB-CAN interface.

## 3. Automotive Relevance

CAN communication is widely used in automotive Electronic Control Units (ECUs) to exchange information between different vehicle systems.

Examples include:

- Engine Control Module (ECM).
- Body Control Module (BCM).
- Instrument Cluster.
- Anti-lock Braking System (ABS).
- Transmission Control Module (TCM).
- Battery Management System (BMS).

In an actual vehicle, one ECU may transmit a command over the CAN network, and another ECU receives and processes that command.

**In this experiment:**

- TSMaster acts as the transmitting ECU.
- Waveshare USB-CAN acts as the CAN interface.
- AURIX TC375 acts as the receiving ECU.
- Onboard LEDs represent controlled automotive outputs.

## 4. Hardware and Software Requirements

### 4.1 Hardware Requirements

| Sl. No. | Component | Quantity |
|---|---|---|
| 1 | Infineon AURIX TC375 Lite Kit V2.0 | 1 |
| 2 | Waveshare USB-CAN V2.12 | 1 |
| 3 | USB cable for AURIX board | 1 |
| 4 | USB cable for USB-CAN interface | 1 |
| 5 | PC/Laptop | 1 |

### 4.2 Software Requirements

- AURIX Development Studio 1.10.40.
- TASKING VX-toolset.
- TSMaster CAN monitoring software.
- Infineon iLLD libraries.

## 5. Create the New Project

In AURIX Development Studio:

1. Select **File → New → New AURIX Project**.
2. Project name: `Ex7_CAN Message Reception and LED Control using AURIX TC375`.
3. Select board: `KIT_A2G_TC375_LITE`.
4. Select the TASKING compiler.
5. Use the full iLLD driver set if the project wizard offers that choice.
6. Keep the generated startup, linker, and CPU1 files.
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

## 6. Pin Configuration

### 6.1 AURIX TC375 Pin Configuration

| Function | TC375 Pin | Description |
|---|---|---|
| CAN TX | P20.8 | CAN transmit |
| CAN RX | P20.7 | CAN receive |
| CAN Standby | P20.6 | LOW enables normal transceiver operation |
| LED1 | P00.5 | Active-low output |
| LED2 | P00.6 | Active-low output |

**Important:** The onboard LEDs are active-low. Therefore:

- Logic LOW = LED ON.
- Logic HIGH = LED OFF.

### 6.2 CAN Communication Connections

The CAN communication connection is established between the TC375 CAN transceiver and the Waveshare USB-CAN interface.

| AURIX CAN Interface | USB-CAN Interface |
|---|---|
| CAN High | CANH |
| CAN Low | CANL |
| Ground | Ground |

**Note:**

- Ensure that both CAN nodes use the same bitrate (500 kbps).
- A suitable CAN bus termination arrangement is also required.
- Use a common ground between the interfaces.

### 6.3 CAN Message Filtering

The TC375 CAN controller is configured to accept only messages with identifier `0x123`.

Messages with other identifiers are rejected by the configured standard acceptance filter.

This reduces unnecessary message processing.

### 6.4 CAN Data Processing

The first two bytes of the received CAN message control the LEDs.

- Byte 0 controls LED1.
- Byte 1 controls LED2.

The received data is interpreted as follows:

| Received Value | Meaning |
|---|---|
| `0x00` | LED OFF |
| `0x01` | LED ON |

The remaining six bytes are not used in this experiment.

### 6.5 Active-Low LED Operation

The onboard LEDs are active-low devices.

| GPIO Output | LED Condition |
|---|---|
| LOW (0) | ON |
| HIGH (1) | OFF |

The program converts the received CAN command into the appropriate GPIO output level.

## 7. Algorithm

1. Start the program.
2. Disable CPU and safety watchdogs.
3. Initialize the onboard LEDs.
4. Configure the CAN transceiver standby pin P20.6 as LOW.
5. Initialize the CAN0 module.
6. Configure CAN Node0 for 500 kbps.
7. Configure CAN TX and RX pins.
8. Configure the receive buffer.
9. Configure the acceptance filter for CAN ID `0x123`.
10. Continuously check for new CAN messages.
11. When a message is received, read the CAN data.
12. Extract Byte 0 and Byte 1.
13. If Byte 0 is `0x01`, turn ON LED1; if `0x00`, turn OFF LED1.
14. If Byte 1 is `0x01`, turn ON LED2; if `0x00`, turn OFF LED2.
15. Ignore unsupported LED command values.
16. Repeat the reception process continuously.

## 8. CAN Command Configuration

The following commands are transmitted from TSMaster to the TC375.

| Parameter | Value |
|---|---|
| CAN Identifier | `0x123` |
| Frame Type | Standard CAN |
| DLC | 8 |
| Bitrate | 500 kbps |

### 8.1 CAN Test Commands

| Test | CAN ID | Data Bytes | LED1 | LED2 |
|---|---|---|---|---|
| 1 | `0x123` | `01 00 00 00 00 00 00 00` | ON | OFF |
| 2 | `0x123` | `00 01 00 00 00 00 00 00` | OFF | ON |
| 3 | `0x123` | `01 01 00 00 00 00 00 00` | ON | ON |
| 4 | `0x123` | `00 00 00 00 00 00 00 00` | OFF | OFF |

## 9. Implementation Procedure

### Step 1 – Configure the Project

Create the new AURIX TC375 project using the settings mentioned in Section 5.

### Step 2 – Configure the Source Code

1. Open `Cpu0_Main.c`.
2. Replace the existing application code with the complete program provided in Section 10.
3. Keep the existing `Cpu1_Main.c` and generated startup files unchanged.
4. Save the source code.

### Step 3 – Build the Project

1. Right-click the project.
2. Select **Build Project**.
3. Check the console output.
4. Confirm that the ELF file is generated successfully.

### Step 4 – Flash and Run the Program

1. Connect the AURIX TC375 board to the PC using the USB cable.
2. Select the onboard USB debugger.
3. Flash the generated program into the microcontroller.
4. Run the application.

## 10. Expected Output

After the program is flashed and running, transmit the following commands using TSMaster.

### Test 1 – LED1 ON, LED2 OFF

**CAN Data:**

```text
01 00 00 00 00 00 00 00
```

**Expected Output:**

- LED1: ON
- LED2: OFF

### Test 2 – LED1 OFF, LED2 ON

**CAN Data:**

```text
00 01 00 00 00 00 00 00
```

**Expected Output:**

- LED1: OFF
- LED2: ON

### Test 3 – Both LEDs ON

**CAN Data:**

```text
01 01 00 00 00 00 00 00
```

**Expected Output:**

- LED1: ON
- LED2: ON

### Test 4 – Both LEDs OFF

**CAN Data:**

```text
00 00 00 00 00 00 00 00
```

**Expected Output:**

- LED1: OFF
- LED2: OFF

## 11. Observation Table

Students should transmit the commands and record the actual hardware response.

| Test | CAN ID | Byte 0 | Byte 1 | LED1 Observed | LED2 Observed |
|---|---|---|---|---|---|
| 1 | `0x123` | `01` | `00` | ON | OFF |
| 2 | `0x123` | `00` | `01` | OFF | ON |
| 3 | `0x123` | `01` | `01` | ON | ON |
| 4 | `0x123` | `00` | `00` | OFF | OFF |

### 11.1 Additional Observation

Transmit a message using a different CAN identifier, such as `0x456`.

**Expected Response:**

The TC375 should reject this message through the configured acceptance filter, and the LED states should remain unchanged.

## 12. Result

The CAN message reception and LED control experiment was successfully implemented using the Infineon AURIX TC375 Lite Kit V2.0.

The microcontroller received CAN messages with identifier `0x123` at 500 kbps and controlled the two onboard LEDs according to the received data bytes.

The experiment demonstrates CAN communication, message filtering, data extraction, and GPIO-based output control.

## Program Source Code

[View Cpu0_Main.c](./Cpu0_Main.c)