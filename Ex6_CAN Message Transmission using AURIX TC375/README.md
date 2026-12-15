
# Experiment 6 – CAN Message Transmission Using Infineon AURIX TC375

## 1. Experiment Information

| Parameter | Details |
|---|---|
| Experiment Number | 06 |
| Experiment Title | CAN Message Transmission |
| Microcontroller | Infineon AURIX TC375 |
| Development Board | AURIX TC375 Lite Kit V2.0 |
| Board Identifier | KIT_A2G_TC375_LITE |
| Device | TC37xTP_A-Step |
| IDE | AURIX Development Studio 1.10.40 |
| Compiler | TASKING TriCore |
| Programming Language | Embedded C |
| Driver Library | Infineon iLLD |
| CAN Peripheral | MultiCAN+ |
| CAN Node | CAN0 Node 0 |
| CAN Baud Rate | 500 kbps |
| Build Configuration | Debug |
| Main Application | CPU0 |
| CAN Monitoring Software | TSMaster |
| CAN Interface | Waveshare USB-CAN V2.12 |

## 2. Objective

The objective of this experiment is to configure the Controller Area Network (CAN) peripheral of the Infineon AURIX TC375 microcontroller and periodically transmit multiple CAN messages to an external CAN interface.

The transmitted messages are received and monitored using a Waveshare USB-CAN V2.12 interface and TSMaster software.

The application demonstrates:

- Fundamentals of CAN communication.
- CAN0 peripheral configuration.
- CAN communication at 500 kbps.
- Standard 11-bit CAN identifier configuration.
- Transmission of 8-byte CAN data frames.
- Configuration of multiple CAN message identifiers.
- CAN TX buffer configuration.
- Periodic CAN message transmission.
- Monitoring transmitted CAN messages using TSMaster.
- Basic embedded C programming using Infineon iLLD drivers.

## 3. Hardware Requirements

The following hardware and software components are required.

### Hardware

| No. | Component | Specification |
|---|---|---|
| 1 | Microcontroller Board | Infineon AURIX TC375 Lite Kit V2.0 |
| 2 | CAN Interface | Waveshare USB-CAN V2.12 |
| 3 | Computer | Windows PC |
| 4 | CAN Connection | CANH, CANL and common GND |
| 5 | USB Connection | USB cables for TC375 board and USB-CAN interface |

### Software

| No. | Software | Version / Specification |
|---|---|---|
| 1 | AURIX Development Studio | 1.10.40 |
| 2 | Compiler | TASKING TriCore |
| 3 | Driver Library | Infineon iLLD |
| 4 | CAN Monitoring Software | TSMaster |

No additional external sensors or actuators are required.

## 4. CAN Pin Configuration

The experiment uses CAN0 Node 0 of the AURIX TC375 microcontroller.

### Hardware Pin Configuration

| TC375 Pin | Function | Description |
|---|---|---|
| P20.8 | CAN TX | CAN transmission output |
| P20.7 | CAN RX | CAN reception input |
| P20.6 | Transceiver Enable | LOW enables normal operation |
| GND | Common Ground | Common electrical reference |

### CAN Connection

The AURIX TC375 communicates with the Waveshare USB-CAN V2.12 interface through the CAN bus.

| AURIX TC375 CAN Connection | Waveshare USB-CAN Connection |
|---|---|
| CANH from board transceiver | CANH |
| CANL from board transceiver | CANL |
| GND | GND |

### CAN Configuration

| Parameter | Configuration |
|---|---|
| CAN Peripheral | CAN0 |
| CAN Node | Node 0 |
| CAN TX Pin | P20.8 |
| CAN RX Pin | P20.7 |
| Transceiver Enable Pin | P20.6 |
| CAN Baud Rate | 500 kbps |
| Frame Type | Standard CAN |
| Identifier Length | 11-bit |
| Data Length Code | 8 bytes |
| Number of CAN Messages | 3 |
| TX Buffers | 3 Dedicated Buffers |

**Important:** The CAN transceiver must be enabled before transmission. In this experiment, P20.6 is driven LOW to enable normal transceiver operation.

The CANH, CANL and GND connections must be correctly connected between the development board and the USB-CAN interface. Appropriate CAN bus termination must also be ensured.

## 5. Software Implementation

The application uses the Infineon iLLD CAN driver functions to initialize CAN0 and periodically transmit multiple CAN messages.

### CAN Initialization

During initialization:

- CPU interrupts are enabled.
- CPU and Safety Watchdogs are disabled.
- CPU0 is synchronized with CPU1.
- P20.6 is configured as a digital output.
- P20.6 is driven LOW to enable the CAN transceiver.
- CAN0 module is initialized.
- CAN Node 0 is configured.
- CAN baud rate is configured to 500 kbps.
- Three dedicated TX buffers are configured.

### CAN Message Transmission

The application continuously transmits three CAN messages with different identifiers and data bytes.

The transmission sequence is:

1. Transmit CAN ID `0x123`.
2. Wait for 100 milliseconds.
3. Transmit CAN ID `0x456`.
4. Wait for 100 milliseconds.
5. Transmit CAN ID `0x789`.
6. Wait for 100 milliseconds.
7. Repeat the sequence continuously.

### CAN Message Configuration

The following three CAN messages are transmitted.

| Message | CAN Identifier | DLC | Data Bytes |
|---|---|---|---|
| 1 | `0x123` | 8 | `11 22 33 44 55 66 77 88` |
| 2 | `0x456` | 8 | `01 02 03 04 05 06 07 08` |
| 3 | `0x789` | 8 | `A1 B2 C3 D4 E5 F6 07 18` |

### CAN Transmission Timing

| Message | CAN ID | Delay After Transmission |
|---|---|---|
| 1 | `0x123` | 100 ms |
| 2 | `0x456` | 100 ms |
| 3 | `0x789` | 100 ms |

**Total sequence duration:** Approximately 300 milliseconds, excluding transmission and processing overhead.

The sequence repeats continuously.

### Modifying CAN Data

Students can modify the CAN message data by changing the corresponding data arrays in `Cpu0_Main.c`.

For example, the following array represents:

`11 22 33 44 55 66 77 88`

```c
uint32 g_canData1[2] =
{
    0x44332211U,
    0x88776655U
};
```

To transmit:

`AA BB CC DD 11 22 33 44`

Modify the array as follows:

```c
uint32 g_canData1[2] =
{
    0xDDCCBBAAU,
    0x44332211U
};
```

The byte order is little-endian within each 32-bit word.

| Required Data Bytes | First Word | Second Word |
|---|---|---|
| `11 22 33 44 55 66 77 88` | `0x44332211` | `0x88776655` |
| `01 02 03 04 05 06 07 08` | `0x04030201` | `0x08070605` |
| `AA BB CC DD 11 22 33 44` | `0xDDCCBBAA` | `0x44332211` |
| `00 00 00 00 00 00 00 00` | `0x00000000` | `0x00000000` |

### Modifying CAN Identifier

To change the first CAN identifier from `0x123` to `0x321`, modify the corresponding macro:

```c
#define CAN_ID_1  0x321U
```

The message data and TX buffer configuration do not need to change.

### Adding Multiple CAN Identifiers

The experiment demonstrates transmission using three different CAN identifiers.

To add a fourth CAN message, the application must:

1. Increase the number of dedicated TX buffers from 3 to 4.
2. Define a fourth CAN identifier.
3. Define its corresponding data array.
4. Configure the additional TX buffer.
5. Add another transmission call.
6. Add the required transmission delay.

Example configuration:

```c
#define NUMBER_OF_TX_BUFFERS  4U
#define CAN_ID_4              0x321U

uint32 g_canData4[2] =
{
    0x04030201U,
    0x08070605U
};
```

The additional transmission must use the corresponding configured TX buffer.

**Note:** The TX buffer configuration and message object allocation must also be updated consistently when adding another CAN identifier.

## 6. CAN Communication Theory

### 6.1 Controller Area Network (CAN)

Controller Area Network (CAN) is a serial communication protocol developed for reliable communication between electronic control units.

Unlike point-to-point communication, CAN allows multiple ECUs to communicate over a common two-wire bus.

The two main signal lines are:

- CANH – CAN High.
- CANL – CAN Low.

CAN uses differential signalling to improve noise immunity in automotive environments.

### 6.2 CAN Data Frame

A standard CAN data frame contains the following fields.

| Field | Description |
|---|---|
| SOF | Start of Frame |
| Identifier | Message identification and arbitration priority |
| Control Field | Control information and data length |
| Data Field | Actual message data |
| CRC | Error detection |
| ACK | Acknowledgement |
| EOF | End of Frame |

### 6.3 CAN Message Identifier

A standard CAN frame uses an 11-bit identifier.

The identifiers used in this experiment are:

- `0x123`
- `0x456`
- `0x789`

The identifier identifies the message type and determines arbitration priority.

A lower numerical CAN identifier has higher arbitration priority when multiple nodes attempt to transmit simultaneously.

### 6.4 Data Length Code (DLC)

The Data Length Code indicates the number of data bytes contained in a CAN frame.

In this experiment:

| Parameter | Value |
|---|---|
| DLC | 8 |
| Data Length | 8 bytes |
| Frame Type | Standard Data Frame |

Example CAN data:

```text
11 22 33 44 55 66 77 88
```

### 6.5 CAN Baud Rate

The CAN baud rate represents the communication speed of the CAN bus.

The configured baud rate in this experiment is:

\[
\text{CAN Baud Rate} = 500\text{ kbps}
\]

The AURIX TC375 and Waveshare USB-CAN interface must use the same baud rate for successful communication.

### 6.6 CAN Transmission Sequence

The application transmits three CAN messages continuously.

```text
       AURIX TC375 CAN0
              |
       Initialize CAN
          500 kbps
              |
       Transmit ID 0x123
       11 22 33 44 55 66 77 88
              |
          Delay 100 ms
              |
       Transmit ID 0x456
       01 02 03 04 05 06 07 08
              |
          Delay 100 ms
              |
       Transmit ID 0x789
       A1 B2 C3 D4 E5 F6 07 18
              |
          Delay 100 ms
              |
        Repeat Sequence
              |
              v
     Waveshare USB-CAN V2.12
              |
              v
          TSMaster
              |
       Monitor CAN Frames
```

## 7. Execution Procedure

### Part A – Creating the Project

1. Open AURIX Development Studio.
2. Select **File → New → New AURIX Project**.
3. Enter the project name:

   `Ex6_CAN Message Transmission using AURIX TC375`

4. Select the target board `KIT_A2G_TC375_LITE`.
5. Select the TASKING compiler.
6. Include the full iLLD driver library.
7. Keep the generated startup, linker and CPU1 files.
8. Finish project creation.

### Part B – Programming the Microcontroller

1. Open `Cpu0_Main.c`.
2. Add the CAN transmission application source code.
3. Save the source file.
4. Select **Project → Build Project**.
5. Verify that the project builds successfully.
6. Connect the AURIX TC375 Lite Kit to the computer.
7. Flash the generated application onto the board.
8. Start the debugger and resume execution.

### Part C – CAN Hardware Connection

1. Connect the CANH line from the board's CAN transceiver to the Waveshare USB-CAN V2.12 CANH terminal.
2. Connect the CANL line to the corresponding CANL terminal.
3. Connect the common GND.
4. Connect the Waveshare USB-CAN interface to the computer.
5. Ensure that the CAN transceiver is enabled by driving P20.6 LOW.
6. Verify that the CAN bus termination is appropriate.

### Part D – TSMaster Configuration

1. Open TSMaster.
2. Select the Waveshare USB-CAN V2.12 device.
3. Configure the CAN baud rate to 500 kbps.
4. Select the CAN channel connected to the hardware.
5. Start CAN measurement.
6. Observe the received CAN messages.
7. Verify the CAN identifiers and corresponding data bytes.

## 8. Expected CAN Output

After successful programming, the AURIX TC375 continuously transmits three CAN messages.

| Message | CAN ID | Frame Type | DLC | Data (Hex) |
|---|---|---|---|---|
| 1 | `0x123` | Standard Data | 8 | `11 22 33 44 55 66 77 88` |
| 2 | `0x456` | Standard Data | 8 | `01 02 03 04 05 06 07 08` |
| 3 | `0x789` | Standard Data | 8 | `A1 B2 C3 D4 E5 F6 07 18` |

### TSMaster Verification

In TSMaster, the received CAN frames should display:

- Three different standard CAN identifiers.
- 8-byte data frames.
- CAN baud rate of 500 kbps.
- Periodic message transmission.
- Continuously repeating message sequence.

### Expected Result

The three CAN messages should be received repeatedly by the Waveshare USB-CAN V2.12 interface and displayed in TSMaster.

**Experiment Result: SUCCESSFULLY COMPLETED**

The CAN0 peripheral of the AURIX TC375 microcontroller was configured to communicate at 500 kbps.

Three standard CAN data frames with identifiers `0x123`, `0x456` and `0x789` were periodically transmitted with their corresponding 8-byte data payloads.

The transmitted messages were received and monitored using the Waveshare USB-CAN V2.12 interface and TSMaster software.

## 9. Learning Outcomes

After completing this experiment, the following concepts were understood:

1. Fundamentals of Controller Area Network (CAN) communication.
2. CAN peripheral configuration in the AURIX TC375 microcontroller.
3. CAN0 Node 0 configuration.
4. CAN communication at 500 kbps.
5. Standard 11-bit CAN identifier configuration.
6. Transmission of 8-byte CAN data frames.
7. CAN TX buffer configuration.
8. Periodic transmission of multiple CAN messages.
9. CAN message data formatting and byte ordering.
10. Monitoring CAN communication using TSMaster.
11. Hardware interfacing using the Waveshare USB-CAN V2.12 interface.
12. Building, flashing and debugging an AURIX application using AURIX Development Studio.

### Automotive Relevance

CAN is widely used in automotive Electronic Control Units (ECUs) to exchange information between different vehicle systems.

Common applications include:

- Engine Control Module (ECM).
- Transmission Control Module (TCM).
- Anti-lock Braking System (ABS).
- Body Control Module (BCM).
- Instrument cluster.
- Electric power steering system.
- Battery Management System (BMS).

In a vehicle, one ECU can periodically transmit engine speed, vehicle speed, temperature, battery voltage or warning information over the CAN bus. Other ECUs receive these messages and process the data according to their application requirements.

## 10. References

- Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio
- Infineon AURIX Code Examples: https://github.com/Infineon/AURIX_code_examples
- Infineon AURIX Documentation: https://www.infineon.com/
- TSMaster: https://www.tosunai.com/

---

**Experiment 6 – CAN Message Transmission**

**Platform:** Infineon AURIX TC375 Lite Kit V2.0

**CAN Interface:** Waveshare USB-CAN V2.12

**Monitoring Software:** TSMaster

**Status:** Completed and Hardware Verified

**Author:** Balaji Manibala

---

## Program Source Code

[View Cpu0_Main.c](./Cpu0_Main.c)
