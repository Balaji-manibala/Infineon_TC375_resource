Experiment 7 – CAN Message Reception and LED Control Using Infineon AURIX TC375
1. Experiment Information
Parameter	Details
Experiment Number	07
Experiment Title	CAN Message Reception and LED Control
Microcontroller	Infineon AURIX TC375
Development Board	AURIX TC375 Lite Kit V2.0
Board Identifier	KIT_A2G_TC375_LITE
Device	TC37xTP_A-Step
IDE	AURIX Development Studio 1.10.40
Compiler	TASKING TriCore
Programming Language	Embedded C
Driver Library	Infineon iLLD
CAN Peripheral	MultiCAN+
CAN Node	CAN0 Node 0
CAN Baud Rate	500 kbps
CAN Identifier	0x123
Build Configuration	Debug
Main Application	CPU0
CAN Monitoring Software	TSMaster
CAN Interface	Waveshare USB-CAN V2.12
2. Objective

The objective of this experiment is to configure the Controller Area Network (CAN) peripheral of the Infineon AURIX TC375 microcontroller to receive CAN messages and control two onboard LEDs based on the received CAN data.

The CAN messages are transmitted using TSMaster through a Waveshare USB-CAN V2.12 interface. The AURIX TC375 receives the messages, checks the CAN identifier, extracts the data bytes and controls the onboard LEDs accordingly.

The application demonstrates:

Fundamentals of CAN communication and message reception.
CAN0 peripheral configuration.
CAN communication at 500 kbps.
Standard 11-bit CAN identifier configuration.
CAN message reception using a receive buffer.
CAN acceptance filtering.
Reception of CAN messages with identifier 0x123.
Extraction and processing of received CAN data bytes.
GPIO output control based on CAN commands.
Active-LOW LED operation.
Monitoring CAN communication using TSMaster.
Basic embedded C programming using Infineon iLLD drivers.
3. Hardware Requirements

The following hardware and software components are required.

Hardware
No.	Component	Specification
1	Microcontroller Board	Infineon AURIX TC375 Lite Kit V2.0
2	CAN Interface	Waveshare USB-CAN V2.12
3	Computer	Windows PC
4	USB Connection	USB cables for TC375 board and USB-CAN interface
5	CAN Connection	CANH, CANL and common GND
6	Onboard LEDs	Two green LEDs
Software
No.	Software	Version / Specification
1	AURIX Development Studio	1.10.40
2	Compiler	TASKING TriCore
3	Driver Library	Infineon iLLD
4	CAN Monitoring Software	TSMaster

No additional external LEDs, push buttons or sensors are required.

4. CAN and GPIO Pin Configuration

The experiment uses CAN0 Node 0 of the AURIX TC375 microcontroller to receive CAN messages and control two onboard green LEDs.

Hardware Pin Configuration
TC375 Pin	Function	Description
P20.8	CAN TX	CAN transmission output
P20.7	CAN RX	CAN reception input
P20.6	Transceiver Enable	LOW enables normal operation
P00.5	LED1	Active-LOW GPIO output
P00.6	LED2	Active-LOW GPIO output
GND	Common Ground	Common electrical reference
CAN Connection

The AURIX TC375 communicates with the Waveshare USB-CAN V2.12 interface through the CAN bus.

AURIX TC375 CAN Connection	Waveshare USB-CAN Connection
CANH from board transceiver	CANH
CANL from board transceiver	CANL
GND	GND
GPIO LED Configuration

The experiment uses two onboard green LEDs.

LED	GPIO Port	Pin	Color	Active Logic
LED1	P00	P00.5	Green	Active LOW
LED2	P00	P00.6	Green	Active LOW
CAN Configuration
Parameter	Configuration
CAN Peripheral	CAN0
CAN Node	Node 0
CAN TX Pin	P20.8
CAN RX Pin	P20.7
Transceiver Enable Pin	P20.6
CAN Baud Rate	500 kbps
Frame Type	Standard CAN
Identifier Length	11-bit
Accepted CAN Identifier	0x123
Data Length Code	8 bytes
Receive Buffer	Configured CAN RX Buffer
LED Logic

Both onboard LEDs use active-LOW logic.

GPIO Output	LED Status
HIGH (1)	OFF
LOW (0)	ON

Important: The CAN transceiver must be enabled before communication. In this experiment, P20.6 is driven LOW to enable normal transceiver operation.

The CANH, CANL and GND connections must be correctly connected between the development board and USB-CAN interface. Appropriate CAN bus termination must also be ensured.

5. Software Implementation

The application uses the Infineon iLLD CAN and GPIO driver functions to initialize CAN0, receive CAN messages and control the onboard LEDs.

System Initialization

During initialization:

CPU interrupts are enabled.
CPU and Safety Watchdogs are disabled.
CPU0 is synchronized with CPU1.
LED1 and LED2 are configured as GPIO outputs.
Both LEDs are initialized to HIGH.
Both LEDs remain OFF initially.
P20.6 is configured as a digital output.
P20.6 is driven LOW to enable the CAN transceiver.
CAN0 module is initialized.
CAN Node 0 is configured.
CAN baud rate is configured to 500 kbps.
CAN receive buffer is configured.
Acceptance filtering is configured for CAN identifier 0x123.
CAN Message Reception

The application continuously monitors the CAN receive buffer for incoming messages.

The reception operation follows these steps:

TSMaster transmits a CAN message with identifier 0x123.
The Waveshare USB-CAN interface sends the message through the CAN bus.
The AURIX TC375 receives the CAN message.
The CAN acceptance filter checks the message identifier.
Messages with identifier 0x123 are accepted.
The received CAN data bytes are extracted.
Byte 0 is used to control LED1.
Byte 1 is used to control LED2.
The remaining six bytes are not used.
The application continues monitoring incoming CAN messages.
CAN Message Configuration

The experiment uses a single standard CAN identifier.

Parameter	Configuration
CAN Identifier	0x123
Frame Type	Standard Data Frame
Identifier Length	11-bit
DLC	8
Data Length	8 bytes
CAN Baud Rate	500 kbps
LED Control Using CAN Data

The first two bytes of the received CAN message control the onboard LEDs.

Received Data Byte	LED	Command
Byte 0 = 0x00	LED1	OFF
Byte 0 = 0x01	LED1	ON
Byte 1 = 0x00	LED2	OFF
Byte 1 = 0x01	LED2	ON

The remaining six data bytes are ignored.

Only the supported command values 0x00 and 0x01 are processed. Unsupported values do not cause a change to the corresponding LED state.

CAN Command Configuration

The following commands are transmitted from TSMaster to the AURIX TC375.

CAN Identifier: 0x123

Frame Type: Standard CAN

DLC: 8 bytes

Test	CAN ID	Data Bytes	LED1	LED2
1	0x123	01 00 00 00 00 00 00 00	ON	OFF
2	0x123	00 01 00 00 00 00 00 00	OFF	ON
3	0x123	01 01 00 00 00 00 00 00	ON	ON
4	0x123	00 00 00 00 00 00 00 00	OFF	OFF
CAN Message Filtering

The CAN controller is configured to accept messages with the standard CAN identifier 0x123.

Messages with other identifiers, such as 0x456, are rejected by the configured acceptance filter.

This reduces unnecessary message processing and allows the application to focus on the required CAN commands.

Note: The acceptance filter must be configured consistently with the standard CAN frame format and identifier.

LED Control Logic

The application processes the received CAN data according to the following logic:

text
       CAN Message Received
                |
         Check CAN ID
                |
           ID = 0x123?
                |
         Extract Data Bytes
                |
        +-------+-------+
        |               |
      Byte 0          Byte 1
        |               |
     Control LED1    Control LED2
        |               |
    0x01 = ON       0x01 = ON
    0x00 = OFF      0x00 = OFF
        |               |
        +-------+-------+
                |
       Continue Reception

6. CAN Communication and Reception Theory
6.1 Controller Area Network (CAN)

Controller Area Network (CAN) is a serial communication protocol developed for reliable communication between electronic control units.

Unlike point-to-point communication, CAN allows multiple ECUs to communicate over a common two-wire bus.

The two main signal lines are:

CANH – CAN High.
CANL – CAN Low.

CAN uses differential signalling to improve noise immunity in automotive environments.

6.2 CAN Data Frame

A standard CAN data frame contains the following fields.

Field	Description
SOF	Start of Frame
Identifier	Message identification and arbitration priority
Control Field	Control information and data length
Data Field	Actual message data
CRC	Error detection
ACK	Acknowledgement
EOF	End of Frame
6.3 CAN Message Identifier

A standard CAN frame uses an 11-bit identifier.

The identifier used in this experiment is:

0x123

The identifier identifies the message type and determines arbitration priority.

The CAN acceptance filter is configured to receive messages with identifier 0x123.

Messages with different identifiers are not processed by the application.

6.4 Data Length Code (DLC)

The Data Length Code indicates the number of data bytes contained in a CAN frame.

In this experiment:

Parameter	Value
DLC	8
Data Length	8 bytes
Frame Type	Standard Data Frame

Example CAN data:

text
01 00 00 00 00 00 00 00


In this example:

Byte 0 = 0x01 switches LED1 ON.
Byte 1 = 0x00 switches LED2 OFF.
6.5 CAN Baud Rate

The CAN baud rate represents the communication speed of the CAN bus.

The configured baud rate in this experiment is:

CAN Baud Rate
=
500
 kbps

The AURIX TC375 and Waveshare USB-CAN interface must use the same baud rate for successful communication.

6.6 CAN Message Reception Sequence

The application receives CAN messages from TSMaster through the Waveshare USB-CAN interface.

text
          TSMaster
              |
       Transmit CAN ID
           0x123
              |
              v
    Waveshare USB-CAN V2.12
              |
              |
          CAN Bus
              |
              v
       AURIX TC375 CAN0
              |
       Receive CAN Message
              |
       Check Acceptance Filter
              |
         CAN ID = 0x123?
              |
       Extract Data Bytes
              |
        +-----+-----+
        |           |
      Byte 0      Byte 1
        |           |
      LED1        LED2
        |           |
        +-----+-----+
              |
       Update LED Outputs
              |
       Continue Reception

6.7 Active-LOW LED Operation

The onboard LEDs are active-LOW devices.

GPIO Output	LED Condition
LOW (0)	ON
HIGH (1)	OFF

The application converts the received CAN command into the appropriate GPIO output level.

For example:

Received Command	GPIO Output	LED Status
0x00	HIGH	OFF
0x01	LOW	ON

This allows the received CAN data to control the physical LED outputs.

7. Execution Procedure
Part A – Creating the Project
Open AURIX Development Studio.
Select File → New → New AURIX Project.
Enter the project name:

Ex7_CAN Reception and LED Control using AURIX TC375

Select the target board KIT_A2G_TC375_LITE.
Select the TASKING compiler.
Include the full iLLD driver library.
Keep the generated startup, linker and CPU1 files.
Finish project creation.
Part B – Programming the Microcontroller
Open Cpu0_Main.c.
Add the CAN reception and LED control application source code.
Save the source file.
Select Project → Build Project.
Verify that the project builds successfully.
Connect the AURIX TC375 Lite Kit to the computer.
Flash the generated application onto the board.
Start the debugger and resume execution.
Part C – CAN Hardware Connection
Connect the CANH line from the board's CAN transceiver to the Waveshare USB-CAN V2.12 CANH terminal.
Connect the CANL line to the corresponding CANL terminal.
Connect the common GND.
Connect the Waveshare USB-CAN interface to the computer.
Ensure that the CAN transceiver is enabled by driving P20.6 LOW.
Verify that the CAN bus termination is appropriate.
Part D – TSMaster Configuration
Open TSMaster.
Select the Waveshare USB-CAN V2.12 device.
Configure the CAN baud rate to 500 kbps.
Select the CAN channel connected to the hardware.
Configure a standard CAN data frame.
Set the CAN identifier to 0x123.
Set the DLC to 8.
Enter the required eight data bytes.
Start CAN measurement.
Transmit the CAN message.
Observe the two onboard LEDs.
Repeat the test with different CAN data combinations.
Part E – LED Operation Verification

Transmit the following CAN commands using TSMaster.

Transmit 01 00 00 00 00 00 00 00.
Verify that LED1 switches ON and LED2 remains OFF.
Transmit 00 01 00 00 00 00 00 00.
Verify that LED1 switches OFF and LED2 switches ON.
Transmit 01 01 00 00 00 00 00 00.
Verify that both LEDs switch ON.
Transmit 00 00 00 00 00 00 00 00.
Verify that both LEDs switch OFF.
8. Expected CAN Output and LED Operation

After successful programming, the AURIX TC375 continuously monitors incoming CAN messages.

When a valid CAN message with identifier 0x123 is received, the first two data bytes control the corresponding onboard LEDs.

Expected LED Operation
Test	CAN ID	Byte 0	Byte 1	LED1 (P00.5)	LED2 (P00.6)
1	0x123	0x01	0x00	ON	OFF
2	0x123	0x00	0x01	OFF	ON
3	0x123	0x01	0x01	ON	ON
4	0x123	0x00	0x00	OFF	OFF
TSMaster Verification

In TSMaster, configure and transmit the following CAN frame:

Parameter	Configuration
CAN Channel	Waveshare USB-CAN
CAN Baud Rate	500 kbps
CAN Identifier	0x123
Frame Type	Standard Data
DLC	8
Data	User-defined LED commands
CAN Acceptance Filter Verification

Transmit a CAN message using a different identifier, such as 0x456.

Expected response:

The CAN acceptance filter rejects the message.
The application does not process the message.
The LED states remain unchanged.
Observation Table

Students should transmit the commands and record the actual hardware response.

Test	CAN ID	Byte 0	Byte 1	LED1 Observed	LED2 Observed
1	0x123	01	00	ON	OFF
2	0x123	00	01	OFF	ON
3	0x123	01	01	ON	ON
4	0x123	00	00	OFF	OFF
Expected Result

The two onboard LEDs should respond according to the CAN data bytes transmitted from TSMaster.

LED1 and LED2 should operate independently based on Byte 0 and Byte 1 respectively.

Messages with identifiers other than 0x123 should not change the LED states.

Experiment Result: SUCCESSFULLY COMPLETED

The CAN0 peripheral of the AURIX TC375 microcontroller was configured to receive standard CAN messages at 500 kbps.

The CAN acceptance filter was configured for identifier 0x123. The received data bytes were extracted and used to control the two onboard LEDs independently.

The experiment demonstrates CAN message reception, identifier filtering, data extraction and GPIO-based output control using the Infineon AURIX TC375 microcontroller.

9. Learning Outcomes

After completing this experiment, the following concepts were understood:

Fundamentals of Controller Area Network (CAN) communication.
CAN peripheral configuration in the AURIX TC375 microcontroller.
CAN0 Node 0 configuration.
CAN communication at 500 kbps.
Standard 11-bit CAN identifier configuration.
CAN message reception using a receive buffer.
CAN acceptance filtering.
Extraction and processing of received CAN data bytes.
Controlling multiple GPIO outputs using CAN commands.
Active-LOW LED operation.
Monitoring CAN communication using TSMaster.
Hardware interfacing using the Waveshare USB-CAN V2.12 interface.
Building, flashing and debugging an AURIX application using AURIX Development Studio.
Automotive Relevance

CAN communication is widely used in automotive Electronic Control Units (ECUs) to exchange information between different vehicle systems.

Common applications include:

Engine Control Module (ECM).
Transmission Control Module (TCM).
Anti-lock Braking System (ABS).
Body Control Module (BCM).
Instrument cluster.
Electric power steering system.
Battery Management System (BMS).

In an actual vehicle, one ECU can transmit a command over the CAN network, and another ECU receives and processes that command.

For example, a Body Control Module can receive CAN commands and control lighting systems, warning indicators and other vehicle functions.

This experiment demonstrates the basic concept of receiving CAN commands and controlling physical outputs based on the received data.

10. References
Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio
Infineon AURIX Code Examples: https://github.com/Infineon/AURIX_code_examples
Infineon AURIX Documentation: https://www.infineon.com/
TSMaster: https://www.tosunai.com/

Experiment 7 – CAN Message Reception and LED Control

Platform: Infineon AURIX TC375 Lite Kit V2.0

CAN Interface: Waveshare USB-CAN V2.12

Monitoring Software: TSMaster

Status: Completed and Hardware Verified

Author: Balaji Manibala

Program Source Code

View Cpu0_Main.c

Experiment 7 – CAN Message Reception and LED Control Using Infineon AURIX TC375
1. Experiment Information
Parameter	Details
Experiment Number	07
Experiment Title	CAN Message Reception and LED Control
Microcontroller	Infineon AURIX TC375
Development Board	AURIX TC375 Lite Kit V2.0
Board Identifier	KIT_A2G_TC375_LITE
Device	TC37xTP_A-Step
IDE	AURIX Development Studio 1.10.40
Compiler	TASKING TriCore
Programming Language	Embedded C
Driver Library	Infineon iLLD
CAN Peripheral	MultiCAN+
CAN Node	CAN0 Node 0
CAN Baud Rate	500 kbps
CAN Identifier	0x123
Build Configuration	Debug
Main Application	CPU0
CAN Monitoring Software	TSMaster
CAN Interface	Waveshare USB-CAN V2.12
2. Objective

The objective of this experiment is to configure the Controller Area Network (CAN) peripheral of the Infineon AURIX TC375 microcontroller to receive CAN messages and control two onboard LEDs based on the received CAN data.

The CAN messages are transmitted using TSMaster through a Waveshare USB-CAN V2.12 interface. The AURIX TC375 receives the messages, checks the CAN identifier, extracts the data bytes and controls the onboard LEDs accordingly.

The application demonstrates:

Fundamentals of CAN communication and message reception.
CAN0 peripheral configuration.
CAN communication at 500 kbps.
Standard 11-bit CAN identifier configuration.
CAN message reception using a receive buffer.
CAN acceptance filtering.
Reception of CAN messages with identifier 0x123.
Extraction and processing of received CAN data bytes.
GPIO output control based on CAN commands.
Active-LOW LED operation.
Monitoring CAN communication using TSMaster.
Basic embedded C programming using Infineon iLLD drivers.
3. Hardware Requirements

The following hardware and software components are required.

Hardware
No.	Component	Specification
1	Microcontroller Board	Infineon AURIX TC375 Lite Kit V2.0
2	CAN Interface	Waveshare USB-CAN V2.12
3	Computer	Windows PC
4	USB Connection	USB cables for TC375 board and USB-CAN interface
5	CAN Connection	CANH, CANL and common GND
6	Onboard LEDs	Two green LEDs
Software
No.	Software	Version / Specification
1	AURIX Development Studio	1.10.40
2	Compiler	TASKING TriCore
3	Driver Library	Infineon iLLD
4	CAN Monitoring Software	TSMaster

No additional external LEDs, push buttons or sensors are required.

4. CAN and GPIO Pin Configuration

The experiment uses CAN0 Node 0 of the AURIX TC375 microcontroller to receive CAN messages and control two onboard green LEDs.

Hardware Pin Configuration
TC375 Pin	Function	Description
P20.8	CAN TX	CAN transmission output
P20.7	CAN RX	CAN reception input
P20.6	Transceiver Enable	LOW enables normal operation
P00.5	LED1	Active-LOW GPIO output
P00.6	LED2	Active-LOW GPIO output
GND	Common Ground	Common electrical reference
CAN Connection

The AURIX TC375 communicates with the Waveshare USB-CAN V2.12 interface through the CAN bus.

AURIX TC375 CAN Connection	Waveshare USB-CAN Connection
CANH from board transceiver	CANH
CANL from board transceiver	CANL
GND	GND
GPIO LED Configuration

The experiment uses two onboard green LEDs.

LED	GPIO Port	Pin	Color	Active Logic
LED1	P00	P00.5	Green	Active LOW
LED2	P00	P00.6	Green	Active LOW
CAN Configuration
Parameter	Configuration
CAN Peripheral	CAN0
CAN Node	Node 0
CAN TX Pin	P20.8
CAN RX Pin	P20.7
Transceiver Enable Pin	P20.6
CAN Baud Rate	500 kbps
Frame Type	Standard CAN
Identifier Length	11-bit
Accepted CAN Identifier	0x123
Data Length Code	8 bytes
Receive Buffer	Configured CAN RX Buffer
LED Logic

Both onboard LEDs use active-LOW logic.

GPIO Output	LED Status
HIGH (1)	OFF
LOW (0)	ON

Important: The CAN transceiver must be enabled before communication. In this experiment, P20.6 is driven LOW to enable normal transceiver operation.

The CANH, CANL and GND connections must be correctly connected between the development board and USB-CAN interface. Appropriate CAN bus termination must also be ensured.

5. Software Implementation

The application uses the Infineon iLLD CAN and GPIO driver functions to initialize CAN0, receive CAN messages and control the onboard LEDs.

System Initialization

During initialization:

CPU interrupts are enabled.
CPU and Safety Watchdogs are disabled.
CPU0 is synchronized with CPU1.
LED1 and LED2 are configured as GPIO outputs.
Both LEDs are initialized to HIGH.
Both LEDs remain OFF initially.
P20.6 is configured as a digital output.
P20.6 is driven LOW to enable the CAN transceiver.
CAN0 module is initialized.
CAN Node 0 is configured.
CAN baud rate is configured to 500 kbps.
CAN receive buffer is configured.
Acceptance filtering is configured for CAN identifier 0x123.
CAN Message Reception

The application continuously monitors the CAN receive buffer for incoming messages.

The reception operation follows these steps:

TSMaster transmits a CAN message with identifier 0x123.
The Waveshare USB-CAN interface sends the message through the CAN bus.
The AURIX TC375 receives the CAN message.
The CAN acceptance filter checks the message identifier.
Messages with identifier 0x123 are accepted.
The received CAN data bytes are extracted.
Byte 0 is used to control LED1.
Byte 1 is used to control LED2.
The remaining six bytes are not used.
The application continues monitoring incoming CAN messages.
CAN Message Configuration

The experiment uses a single standard CAN identifier.

Parameter	Configuration
CAN Identifier	0x123
Frame Type	Standard Data Frame
Identifier Length	11-bit
DLC	8
Data Length	8 bytes
CAN Baud Rate	500 kbps
LED Control Using CAN Data

The first two bytes of the received CAN message control the onboard LEDs.

Received Data Byte	LED	Command
Byte 0 = 0x00	LED1	OFF
Byte 0 = 0x01	LED1	ON
Byte 1 = 0x00	LED2	OFF
Byte 1 = 0x01	LED2	ON

The remaining six data bytes are ignored.

Only the supported command values 0x00 and 0x01 are processed. Unsupported values do not cause a change to the corresponding LED state.

CAN Command Configuration

The following commands are transmitted from TSMaster to the AURIX TC375.

CAN Identifier: 0x123

Frame Type: Standard CAN

DLC: 8 bytes

Test	CAN ID	Data Bytes	LED1	LED2
1	0x123	01 00 00 00 00 00 00 00	ON	OFF
2	0x123	00 01 00 00 00 00 00 00	OFF	ON
3	0x123	01 01 00 00 00 00 00 00	ON	ON
4	0x123	00 00 00 00 00 00 00 00	OFF	OFF
CAN Message Filtering

The CAN controller is configured to accept messages with the standard CAN identifier 0x123.

Messages with other identifiers, such as 0x456, are rejected by the configured acceptance filter.

This reduces unnecessary message processing and allows the application to focus on the required CAN commands.

Note: The acceptance filter must be configured consistently with the standard CAN frame format and identifier.

LED Control Logic

The application processes the received CAN data according to the following logic:

text
       CAN Message Received
                |
         Check CAN ID
                |
           ID = 0x123?
                |
         Extract Data Bytes
                |
        +-------+-------+
        |               |
      Byte 0          Byte 1
        |               |
     Control LED1    Control LED2
        |               |
    0x01 = ON       0x01 = ON
    0x00 = OFF      0x00 = OFF
        |               |
        +-------+-------+
                |
       Continue Reception

6. CAN Communication and Reception Theory
6.1 Controller Area Network (CAN)

Controller Area Network (CAN) is a serial communication protocol developed for reliable communication between electronic control units.

Unlike point-to-point communication, CAN allows multiple ECUs to communicate over a common two-wire bus.

The two main signal lines are:

CANH – CAN High.
CANL – CAN Low.

CAN uses differential signalling to improve noise immunity in automotive environments.

6.2 CAN Data Frame

A standard CAN data frame contains the following fields.

Field	Description
SOF	Start of Frame
Identifier	Message identification and arbitration priority
Control Field	Control information and data length
Data Field	Actual message data
CRC	Error detection
ACK	Acknowledgement
EOF	End of Frame
6.3 CAN Message Identifier

A standard CAN frame uses an 11-bit identifier.

The identifier used in this experiment is:

0x123

The identifier identifies the message type and determines arbitration priority.

The CAN acceptance filter is configured to receive messages with identifier 0x123.

Messages with different identifiers are not processed by the application.

6.4 Data Length Code (DLC)

The Data Length Code indicates the number of data bytes contained in a CAN frame.

In this experiment:

Parameter	Value
DLC	8
Data Length	8 bytes
Frame Type	Standard Data Frame

Example CAN data:

text
01 00 00 00 00 00 00 00


In this example:

Byte 0 = 0x01 switches LED1 ON.
Byte 1 = 0x00 switches LED2 OFF.
6.5 CAN Baud Rate

The CAN baud rate represents the communication speed of the CAN bus.

The configured baud rate in this experiment is:

CAN Baud Rate
=
500
 kbps

The AURIX TC375 and Waveshare USB-CAN interface must use the same baud rate for successful communication.

6.6 CAN Message Reception Sequence

The application receives CAN messages from TSMaster through the Waveshare USB-CAN interface.

text
          TSMaster
              |
       Transmit CAN ID
           0x123
              |
              v
    Waveshare USB-CAN V2.12
              |
              |
          CAN Bus
              |
              v
       AURIX TC375 CAN0
              |
       Receive CAN Message
              |
       Check Acceptance Filter
              |
         CAN ID = 0x123?
              |
       Extract Data Bytes
              |
        +-----+-----+
        |           |
      Byte 0      Byte 1
        |           |
      LED1        LED2
        |           |
        +-----+-----+
              |
       Update LED Outputs
              |
       Continue Reception

6.7 Active-LOW LED Operation

The onboard LEDs are active-LOW devices.

GPIO Output	LED Condition
LOW (0)	ON
HIGH (1)	OFF

The application converts the received CAN command into the appropriate GPIO output level.

For example:

Received Command	GPIO Output	LED Status
0x00	HIGH	OFF
0x01	LOW	ON

This allows the received CAN data to control the physical LED outputs.

7. Execution Procedure
Part A – Creating the Project
Open AURIX Development Studio.
Select File → New → New AURIX Project.
Enter the project name:

Ex7_CAN Reception and LED Control using AURIX TC375

Select the target board KIT_A2G_TC375_LITE.
Select the TASKING compiler.
Include the full iLLD driver library.
Keep the generated startup, linker and CPU1 files.
Finish project creation.
Part B – Programming the Microcontroller
Open Cpu0_Main.c.
Add the CAN reception and LED control application source code.
Save the source file.
Select Project → Build Project.
Verify that the project builds successfully.
Connect the AURIX TC375 Lite Kit to the computer.
Flash the generated application onto the board.
Start the debugger and resume execution.
Part C – CAN Hardware Connection
Connect the CANH line from the board's CAN transceiver to the Waveshare USB-CAN V2.12 CANH terminal.
Connect the CANL line to the corresponding CANL terminal.
Connect the common GND.
Connect the Waveshare USB-CAN interface to the computer.
Ensure that the CAN transceiver is enabled by driving P20.6 LOW.
Verify that the CAN bus termination is appropriate.
Part D – TSMaster Configuration
Open TSMaster.
Select the Waveshare USB-CAN V2.12 device.
Configure the CAN baud rate to 500 kbps.
Select the CAN channel connected to the hardware.
Configure a standard CAN data frame.
Set the CAN identifier to 0x123.
Set the DLC to 8.
Enter the required eight data bytes.
Start CAN measurement.
Transmit the CAN message.
Observe the two onboard LEDs.
Repeat the test with different CAN data combinations.
Part E – LED Operation Verification

Transmit the following CAN commands using TSMaster.

Transmit 01 00 00 00 00 00 00 00.
Verify that LED1 switches ON and LED2 remains OFF.
Transmit 00 01 00 00 00 00 00 00.
Verify that LED1 switches OFF and LED2 switches ON.
Transmit 01 01 00 00 00 00 00 00.
Verify that both LEDs switch ON.
Transmit 00 00 00 00 00 00 00 00.
Verify that both LEDs switch OFF.
8. Expected CAN Output and LED Operation

After successful programming, the AURIX TC375 continuously monitors incoming CAN messages.

When a valid CAN message with identifier 0x123 is received, the first two data bytes control the corresponding onboard LEDs.

Expected LED Operation
Test	CAN ID	Byte 0	Byte 1	LED1 (P00.5)	LED2 (P00.6)
1	0x123	0x01	0x00	ON	OFF
2	0x123	0x00	0x01	OFF	ON
3	0x123	0x01	0x01	ON	ON
4	0x123	0x00	0x00	OFF	OFF
TSMaster Verification

In TSMaster, configure and transmit the following CAN frame:

Parameter	Configuration
CAN Channel	Waveshare USB-CAN
CAN Baud Rate	500 kbps
CAN Identifier	0x123
Frame Type	Standard Data
DLC	8
Data	User-defined LED commands
CAN Acceptance Filter Verification

Transmit a CAN message using a different identifier, such as 0x456.

Expected response:

The CAN acceptance filter rejects the message.
The application does not process the message.
The LED states remain unchanged.
Observation Table

Students should transmit the commands and record the actual hardware response.

Test	CAN ID	Byte 0	Byte 1	LED1 Observed	LED2 Observed
1	0x123	01	00	ON	OFF
2	0x123	00	01	OFF	ON
3	0x123	01	01	ON	ON
4	0x123	00	00	OFF	OFF
Expected Result

The two onboard LEDs should respond according to the CAN data bytes transmitted from TSMaster.

LED1 and LED2 should operate independently based on Byte 0 and Byte 1 respectively.

Messages with identifiers other than 0x123 should not change the LED states.

Experiment Result: SUCCESSFULLY COMPLETED

The CAN0 peripheral of the AURIX TC375 microcontroller was configured to receive standard CAN messages at 500 kbps.

The CAN acceptance filter was configured for identifier 0x123. The received data bytes were extracted and used to control the two onboard LEDs independently.

The experiment demonstrates CAN message reception, identifier filtering, data extraction and GPIO-based output control using the Infineon AURIX TC375 microcontroller.

9. Learning Outcomes

After completing this experiment, the following concepts were understood:

Fundamentals of Controller Area Network (CAN) communication.
CAN peripheral configuration in the AURIX TC375 microcontroller.
CAN0 Node 0 configuration.
CAN communication at 500 kbps.
Standard 11-bit CAN identifier configuration.
CAN message reception using a receive buffer.
CAN acceptance filtering.
Extraction and processing of received CAN data bytes.
Controlling multiple GPIO outputs using CAN commands.
Active-LOW LED operation.
Monitoring CAN communication using TSMaster.
Hardware interfacing using the Waveshare USB-CAN V2.12 interface.
Building, flashing and debugging an AURIX application using AURIX Development Studio.
Automotive Relevance

CAN communication is widely used in automotive Electronic Control Units (ECUs) to exchange information between different vehicle systems.

Common applications include:

Engine Control Module (ECM).
Transmission Control Module (TCM).
Anti-lock Braking System (ABS).
Body Control Module (BCM).
Instrument cluster.
Electric power steering system.
Battery Management System (BMS).

In an actual vehicle, one ECU can transmit a command over the CAN network, and another ECU receives and processes that command.

For example, a Body Control Module can receive CAN commands and control lighting systems, warning indicators and other vehicle functions.

This experiment demonstrates the basic concept of receiving CAN commands and controlling physical outputs based on the received data.

10. References
Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio
Infineon AURIX Code Examples: https://github.com/Infineon/AURIX_code_examples
Infineon AURIX Documentation: https://www.infineon.com/
TSMaster: https://www.tosunai.com/

Experiment 7 – CAN Message Reception and LED Control

Platform: Infineon AURIX TC375 Lite Kit V2.0

CAN Interface: Waveshare USB-CAN V2.12

Monitoring Software: TSMaster

Status: Completed and Hardware Verified

Author: Balaji Manibala

Program Source Code

View Cpu0_Main.c