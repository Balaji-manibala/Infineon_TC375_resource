# Experiment 1 – GPIO and LED Control Using Infineon AURIX TC375

## 1. Experiment Information

| Parameter | Details |
|---|---|
| Experiment Number | 01 |
| Experiment Title | GPIO and LED Control |
| Microcontroller | Infineon AURIX TC375 |
| Development Board | AURIX TC375 Lite Kit V2.0 |
| Board Identifier | KIT_A2G_TC375_LITE |
| Microcontroller | TC37xTP A-Step |
| IDE | AURIX Development Studio 1.10.40 |
| Compiler | TASKING TriCore |
| Programming Language | Embedded C |
| Driver Library | Infineon iLLD |

## 2. Objective

The objective of this experiment is to understand General Purpose Input/Output (GPIO) configuration and digital output control using the Infineon AURIX TC375 microcontroller.

Two onboard green LEDs are controlled through GPIO output pins.

The application demonstrates:

- GPIO pin configuration.
- Push-pull output configuration.
- Digital HIGH and LOW control.
- LED ON and OFF operations.
- Time-based LED sequencing using the System Timer Module (STM).
- Basic embedded C programming using Infineon iLLD drivers.

## 3. Hardware Requirements

- Infineon AURIX TC375 Lite Kit V2.0.
- USB cable for power, programming and debugging.
- Computer with AURIX Development Studio installed.

No external LED or additional wiring is required.

## 4. GPIO Pin Configuration

The experiment uses two onboard green LEDs.

| LED | GPIO Port | Pin | Color | Active Logic |
|---|---|---|---|---|
| LED1 | P00 | P00.5 | Green | Active LOW |
| LED2 | P00 | P00.6 | Green | Active LOW |

### LED Logic

Both onboard LEDs use active-LOW logic.

| GPIO Output | LED Status |
|---|---|
| HIGH (1) | OFF |
| LOW (0) | ON |

**Important:** Since the LEDs are active LOW, setting the GPIO output to LOW switches the LED ON.

## 5. Software Implementation

The application uses the Infineon iLLD GPIO driver functions.

### GPIO Configuration

Both LED pins are configured as push-pull general-purpose outputs.

### Initialization

During initialization:

- LED1 is configured as an output.
- LED2 is configured as an output.
- Both LEDs are initialized to HIGH.
- Both LEDs remain OFF initially.

### LED Sequencing

The program continuously executes the following sequence:

1. LED1 ON, LED2 OFF.
2. LED1 OFF, LED2 ON.
3. LED1 ON, LED2 ON.
4. LED1 OFF, LED2 OFF.

Each state is maintained for 500 milliseconds.

The sequence then repeats continuously.

### Timing Implementation

The STM peripheral is used to generate the required delay.

The application uses:

`IfxStm_getTicksFromMilliseconds(BSP_DEFAULT_TIMER, 500)`

The delay is implemented using the `waitTime()` function.

## 6. Expected LED Operation

| Step | LED1 (P00.5) | LED2 (P00.6) | Duration |
|---|---|---|---|
| 1 | ON | OFF | 500 ms |
| 2 | OFF | ON | 500 ms |
| 3 | ON | ON | 500 ms |
| 4 | OFF | OFF | 500 ms |

<details>
<summary>GPIO output sequence</summary>

| Step | LED1 GPIO | LED2 GPIO |
|---|---|---|
| 1 | LOW (0) | HIGH (1) |
| 2 | HIGH (1) | LOW (0) |
| 3 | LOW (0) | LOW (0) |
| 4 | HIGH (1) | HIGH (1) |

</details>

**Total sequence duration:** 2 seconds.

The sequence repeats continuously.

## 7. Execution Procedure

### Step 1 – Connect the Board

1. Connect the AURIX TC375 Lite Kit to the computer using USB.
2. Ensure that the board is powered.
3. Open AURIX Development Studio.

### Step 2 – Import the Project

1. Import `Ex1_GPIO_LED_Control` into the ADS workspace.
2. Select the project.
3. Ensure the correct TC375 target and TASKING configuration are selected.

### Step 3 – Build the Project

1. Right-click the project.
2. Select **Build Project**.
3. Verify that compilation completes successfully.

### Step 4 – Flash the Application

1. Select the existing TC375 Lite Kit debug configuration.
2. Start the debug session.
3. Allow the application to download to the microcontroller.
4. Resume execution.

### Step 5 – Verify LED Operation

Observe the two onboard green LEDs.

Verify that:

- LED1 switches ON independently.
- LED2 switches ON independently.
- Both LEDs switch ON together.
- Both LEDs switch OFF together.
- The sequence repeats continuously.

## 8. Test Results

| Test | Expected Result | Status |
|---|---|---|
| Project compilation | Build successful | PASS |
| Flash programming | Application downloaded successfully | PASS |
| LED1 control | LED1 switches ON and OFF | PASS |
| LED2 control | LED2 switches ON and OFF | PASS |
| Both LEDs ON | Both green LEDs illuminate | PASS |
| Both LEDs OFF | Both LEDs turn OFF | PASS |
| Continuous sequence | Sequence repeats every 2 seconds | PASS |

**Experiment Result: SUCCESSFULLY COMPLETED**

The GPIO configuration and LED control operations were successfully implemented, programmed, and verified on the physical AURIX TC375 Lite Kit V2.0.

## 9. Learning Outcomes

After completing this experiment, the following concepts were understood:

1. GPIO configuration in the AURIX TC375 microcontroller.
2. Push-pull output configuration.
3. Active-LOW LED operation.
4. Digital HIGH and LOW output control.
5. GPIO control using Infineon iLLD functions.
6. STM-based timing and delay implementation.
7. Building, flashing, and debugging an AURIX application using AURIX Development Studio.

## 10. References

- Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio
- Infineon AURIX Code Examples: https://github.com/Infineon/AURIX_code_examples
- Infineon AURIX Documentation: https://www.infineon.com/

---

**Experiment 1 – GPIO and LED Control**

**Platform:** Infineon AURIX TC375 Lite Kit V2.0

**Status:** Completed and Hardware Verified

**Author:** Balaji Manibala