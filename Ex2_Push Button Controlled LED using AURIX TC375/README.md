
# Experiment 2 – Push Button Controlled LED Using Infineon AURIX TC375

## 1. Experiment Information

| Parameter | Details |
|---|---|
| Experiment Number | 02 |
| Experiment Title | Push Button Controlled LED |
| Microcontroller | Infineon AURIX TC375 |
| Development Board | AURIX TC375 Lite Kit V2.0 |
| Board Identifier | KIT_A2G_TC375_LITE |
| Device | TC37xTP A-Step |
| IDE | AURIX Development Studio 1.10.40 |
| Compiler | TASKING TriCore |
| Programming Language | Embedded C |
| Driver Library | Infineon iLLD |

## 2. Objective

The objective of this experiment is to configure an onboard push button as a digital input and control two onboard green LEDs using GPIO programming on the Infineon AURIX TC375 microcontroller.

The application demonstrates:

- GPIO input and output configuration.
- Push-button configuration as a digital input.
- Digital input reading using Infineon iLLD.
- Active-LOW input and output logic.
- LED ON and OFF control based on button presses.
- Software-based switch debouncing.
- Reliable button press detection.

## 3. Hardware Requirements

- Infineon AURIX TC375 Lite Kit V2.0.
- USB cable for power, programming and debugging.
- Computer with AURIX Development Studio installed.

No external push button, LED or additional wiring is required.

## 4. GPIO Pin Configuration

The experiment uses one onboard push button and two onboard green LEDs.

| Component | GPIO Port | Pin | Configuration | Active Logic |
|---|---|---|---|---|
| Button1 | P00 | P00.7 | Digital Input | Active LOW |
| LED1 | P00 | P00.5 | Digital Output | Active LOW |
| LED2 | P00 | P00.6 | Digital Output | Active LOW |

### Push Button Logic

The onboard push button uses active-LOW logic.

| GPIO Input | Button Status |
|---|---|
| HIGH (1) | Released |
| LOW (0) | Pressed |

### LED Logic

Both onboard LEDs use active-LOW logic.

| GPIO Output | LED Status |
|---|---|
| HIGH (1) | OFF |
| LOW (0) | ON |

**Important:** When Button1 is pressed, the GPIO input reads LOW. Similarly, setting the LED output GPIO to LOW switches the LED ON.

## 5. Software Implementation

The application uses the Infineon iLLD GPIO driver functions to read the push-button input and control the onboard LEDs.

### GPIO Configuration

- Button1 (P00.7) is configured as a digital input.
- LED1 (P00.5) is configured as a push-pull general-purpose output.
- LED2 (P00.6) is configured as a push-pull general-purpose output.

### Initialization

During initialization:

- Button1 is configured as an input.
- LED1 is configured as an output.
- LED2 is configured as an output.
- Both LEDs are initialized to HIGH.
- Both LEDs remain OFF initially.

### Push Button Operation

The program continuously monitors the status of Button1.

When a valid button press is detected, the program toggles the state of both LEDs.

The operation follows these steps:

1. Initially, both LEDs remain OFF.
2. The microcontroller reads the Button1 input.
3. When Button1 is pressed, the input becomes LOW.
4. The program verifies the button press using software debouncing.
5. Both LED states are toggled.
6. The program waits for the button to be released before detecting the next press.

Each valid button press toggles both LEDs once.

### Switch Debouncing

Mechanical push buttons may produce multiple rapid electrical transitions during a single press due to contact bouncing.

To prevent unwanted multiple detections, software-based debouncing is implemented.

The program checks whether the input remains stable for 20 consecutive samples. The input is sampled every 1 millisecond.

| Parameter | Value |
|---|---|
| Sampling Interval | 1 ms |
| Stable Samples Required | 20 |
| Debounce Duration | 20 ms |

A valid button press is detected only after the input remains stable for the required duration.

**Important:** Holding the button does not cause repeated LED toggling. Only one toggle occurs per valid button press.

### Program Source Code

[View Cpu0_Main.c](./Cpu0_Main.c)

## 6. Expected LED Operation

Both onboard LEDs toggle together whenever Button1 is pressed.

| Step | Button Action | LED1 (P00.5) | LED2 (P00.6) |
|---|---|---|---|
| 1 | Power ON | OFF | OFF |
| 2 | Press Button1 once | ON | ON |
| 3 | Press Button1 again | OFF | OFF |
| 4 | Press Button1 third time | ON | ON |
| 5 | Press Button1 fourth time | OFF | OFF |
| 6 | Hold Button1 for 3 seconds | No repeated toggle | No repeated toggle |
| 7 | Release and press again | State toggles | State toggles |

<details>
<summary>GPIO input and output sequence</summary>

### Button Input

| Button Condition | Button1 GPIO (P00.7) |
|---|---|
| Released | HIGH (1) |
| Pressed | LOW (0) |

### LED Output

| LED State | LED1 GPIO (P00.5) | LED2 GPIO (P00.6) |
|---|---|---|
| Both LEDs OFF | HIGH (1) | HIGH (1) |
| Both LEDs ON | LOW (0) | LOW (0) |

</details>

**LED Control:** Both LEDs toggle together for every valid button press.

## 7. Execution Procedure

### Step 1 – Connect the Board

1. Connect the AURIX TC375 Lite Kit to the computer using USB.
2. Ensure that the board is powered.
3. Open AURIX Development Studio.

### Step 2 – Import the Project

1. Import `Ex2_Push Button Controlled LED using AURIX TC375` into the ADS workspace.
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

Observe the onboard push button and two green LEDs.

Verify that:

- Both LEDs remain OFF initially.
- Pressing Button1 once switches both LEDs ON.
- Pressing Button1 again switches both LEDs OFF.
- Both LEDs toggle together on every valid button press.
- Holding Button1 does not cause repeated toggling.
- Releasing and pressing the button again produces another toggle.

## 8. Test Results

| Test | Expected Result | Status |
|---|---|---|
| Project compilation | Build successful | PASS |
| Flash programming | Application downloaded successfully | PASS |
| Button configuration | P00.7 operates as digital input | PASS |
| LED1 control | LED1 switches ON and OFF | PASS |
| LED2 control | LED2 switches ON and OFF | PASS |
| Both LEDs ON | Both green LEDs illuminate | PASS |
| Both LEDs OFF | Both LEDs turn OFF | PASS |
| Button hold test | No repeated toggling | PASS |
| Switch debouncing | One toggle per valid button press | PASS |

**Experiment Result: SUCCESSFULLY COMPLETED**

The push-button-controlled LED application was successfully implemented using GPIO programming on the Infineon AURIX TC375 microcontroller.

The onboard push button was configured as a digital input, and both onboard LEDs were controlled through GPIO output pins. Software-based debouncing ensures reliable button press detection and prevents unwanted multiple toggling.

## 9. Learning Outcomes

After completing this experiment, the following concepts were understood:

1. GPIO input and output configuration in the AURIX TC375 microcontroller.
2. Configuring an onboard push button as a digital input.
3. Reading GPIO input status using Infineon iLLD functions.
4. Active-LOW push-button operation.
5. Active-LOW LED control.
6. Controlling multiple LEDs using a single push button.
7. Software-based switch debouncing.
8. Stable button press detection.
9. Building, flashing and debugging an AURIX application using AURIX Development Studio.

## 10. References

- Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio
- Infineon AURIX Code Examples: https://github.com/Infineon/AURIX_code_examples
- Infineon AURIX Documentation: https://www.infineon.com/

---

**Experiment 2 – Push Button Controlled LED**

**Platform:** Infineon AURIX TC375 Lite Kit V2.0

**Status:** Completed and Hardware Verified

**Author:** Balaji Manibala
