
# Experiment 5 – PWM-Based LED Brightness Control Using Infineon AURIX TC375

## 1. Experiment Information

| Parameter | Details |
|---|---|
| Experiment Number | 05 |
| Experiment Title | PWM-Based LED Brightness Control |
| Microcontroller | Infineon AURIX TC375 |
| Development Board | AURIX TC375 Lite Kit V2.0 |
| Board Identifier | KIT_A2G_TC375_LITE |
| Device | TC37xTP_A-Step |
| IDE | AURIX Development Studio 1.10.40 |
| Compiler | TASKING TriCore |
| Programming Language | Embedded C |
| Driver Library | Infineon iLLD |
| Build Configuration | Debug |
| Main Application | CPU0 |

## 2. Objective

The objective of this experiment is to generate a Pulse Width Modulation (PWM) signal using the Generic Timer Module (GTM) TOM peripheral of the Infineon AURIX TC375 microcontroller and control the brightness of an onboard LED by varying the PWM duty cycle.

The application generates a 20 kHz PWM signal and gradually increases and decreases the duty cycle to produce a continuous LED fading effect.

The application demonstrates:

- Pulse Width Modulation (PWM) working principle.
- Understanding PWM frequency and duty cycle.
- GTM TOM peripheral configuration.
- Generation of a 20 kHz PWM signal.
- Dynamic PWM duty-cycle adjustment.
- LED brightness control using PWM.
- Continuous LED fading operation.
- Basic embedded C programming using Infineon iLLD drivers.

## 3. Hardware Requirements

- Infineon AURIX TC375 Lite Kit V2.0.
- USB cable for power, programming and debugging.
- Computer with AURIX Development Studio installed.

No external LED or additional wiring is required.

## 4. PWM Pin Configuration

The experiment uses one onboard green LED controlled through the GTM TOM peripheral.

| Peripheral | Pin / Channel | Function |
|---|---|---|
| LED1 | P00.5 | PWM Output |
| GTM TOM | TOM1 Channel 4 | PWM Generation |
| GTM Output | TOUT14 | PWM Signal |

### PWM Configuration

The GTM TOM peripheral is configured to generate a PWM signal with the following parameters.

| Parameter | Configuration |
|---|---|
| PWM Peripheral | GTM |
| Timer Module | TOM |
| TOM Channel | TOM1 Channel 4 |
| PWM Output | TOUT14 |
| PWM Frequency | 20 kHz |
| PWM Period | 50 µs |
| Duty Cycle Range | 0–100% |
| Duty Cycle Step | 5% |
| Step Duration | Approximately 50 ms |

### LED Logic

The onboard LED uses active-LOW logic.

The PWM output is configured with low polarity so that increasing the duty cycle increases the LED brightness.

| PWM Duty Cycle | Expected LED Brightness |
|---|---|
| 0% | OFF |
| 25% | Low brightness |
| 50% | Medium brightness |
| 75% | High brightness |
| 100% | Maximum brightness |

**Important:** The PWM output polarity must account for the active-LOW LED connection. The duty-cycle interpretation in this experiment refers to the effective LED ON time.

## 5. Software Implementation

The application uses the Infineon iLLD GTM TOM driver functions to generate the PWM signal and dynamically control the brightness of the onboard LED.

### GTM TOM Configuration

The GTM TOM peripheral is configured to generate a PWM signal using TOM1 Channel 4.

The configuration includes:

- GTM module initialization.
- TOM1 Channel 4 configuration.
- PWM output configuration.
- 20 kHz PWM frequency selection.
- PWM output routing through TOUT14.
- Initial duty-cycle configuration.

### Initialization

During initialization:

- The GTM peripheral is initialized.
- TOM1 Channel 4 is configured.
- The PWM output is configured.
- The PWM frequency is set to 20 kHz.
- The initial duty cycle is set to 0%.

### PWM Operation

The application continuously changes the PWM duty cycle to control the LED brightness.

The operation follows these steps:

1. Initialize the GTM TOM peripheral.
2. Configure TOM1 Channel 4 for PWM generation.
3. Generate a PWM signal with a frequency of 20 kHz.
4. Start with a duty cycle of 0%.
5. Increase the duty cycle in 5% steps.
6. Continue until the duty cycle reaches 100%.
7. Decrease the duty cycle in 5% steps.
8. Repeat the process continuously.

Each duty-cycle step is maintained for approximately 50 milliseconds.

### Duty-Cycle Control

The duty cycle determines the percentage of time the PWM signal remains in its active state during one complete period.

The LED brightness changes according to the effective PWM duty cycle.

The application follows this sequence:

- 0% – LED OFF.
- 25% – Low brightness.
- 50% – Medium brightness.
- 75% – High brightness.
- 100% – Maximum brightness.

The brightness gradually increases and decreases, producing a continuous fading effect.

## 6. Expected LED Operation

The onboard LED automatically fades from minimum brightness to maximum brightness and then fades back to minimum brightness.

The expected duty-cycle progression is:

```text
0%, 5%, 10%, 15%, 20%, ... 95%, 100%
100%, 95%, 90%, ... 10%, 5%, 0%
```

| Step | PWM Duty Cycle | Expected LED Brightness |
|---|---|---|
| 1 | 0% | OFF |
| 2 | 25% | Low |
| 3 | 50% | Medium |
| 4 | 75% | High |
| 5 | 100% | Maximum |
| 6 | 75% | High |
| 7 | 50% | Medium |
| 8 | 25% | Low |
| 9 | 0% | OFF |

<details>
<summary>PWM frequency and duty-cycle calculations</summary>

### PWM Frequency

PWM frequency is the number of complete PWM cycles generated per second.

The relationship between frequency and period is:

\[
T_{Period} = \frac{1}{f}
\]

For this experiment:

- PWM frequency = 20 kHz
- 1 kHz = 1000 Hz

Therefore:

\[
T_{Period} = \frac{1}{20 \times 1000}
\]

\[
T_{Period} = 0.00005 \text{ s}
\]

\[
T_{Period} = 50 \,\mu s
\]

**Result:** A PWM frequency of 20 kHz corresponds to a period of 50 microseconds.

### PWM Duty Cycle

The duty cycle is calculated using:

\[
Duty\ Cycle(\%) =
\frac{T_{ON}}{T_{Period}} \times 100
\]

Where:

- \(T_{ON}\) = Active time of the PWM signal.
- \(T_{Period}\) = Total PWM period.

Example:

If:

- \(T_{ON} = 4\text{ ms}\)
- \(T_{Period} = 10\text{ ms}\)

Then:

\[
Duty\ Cycle = \frac{4}{10} \times 100
\]

\[
Duty\ Cycle = 40\%
\]

The PWM signal remains active for 40% of the total period.

### LED Fading Duration

Each duty-cycle step is maintained for approximately 50 ms.

There are 20 increments from 0% to 100%, followed by 20 decrements from 100% to 0%.

The approximate full fading cycle duration is:

\[
40 \times 50\text{ ms} = 2000\text{ ms}
\]

**Total fading cycle duration:** Approximately 2 seconds.

</details>

**Expected Result:** LED1 continuously fades from OFF to maximum brightness and back to OFF without pressing any button.

## 7. Execution Procedure

### Step 1 – Connect the Board

1. Connect the AURIX TC375 Lite Kit to the computer using USB.
2. Ensure that the board is powered.
3. Open AURIX Development Studio.

### Step 2 – Create or Import the Project

1. Create a new AURIX project or import the existing project.
2. Use the project name `Ex5_PWM Based LED Brightness Control using AURIX TC375`.
3. Select the target board `KIT_A2G_TC375_LITE`.
4. Select the TASKING compiler.
5. Ensure the Infineon iLLD drivers are available.
6. Keep the generated startup, linker and CPU files.
7. Open `Cpu0_Main.c`.

### Step 3 – Build the Project

1. Save `Cpu0_Main.c`.
2. Select the Ex5 project.
3. Click **Project → Build Project**.
4. Check the build console for errors.
5. Verify that compilation completes successfully.

### Step 4 – Flash the Application

1. Connect the TC375 Lite Kit through USB.
2. Select the existing working TC375 debug configuration.
3. Start the debug session.
4. Allow the application to download to the microcontroller.
5. Resume execution.

### Step 5 – Verify LED Brightness

Observe the onboard green LED.

Verify that:

- LED1 initially starts at minimum brightness.
- LED1 gradually increases in brightness.
- LED1 reaches maximum brightness.
- LED1 gradually decreases in brightness.
- The fading sequence repeats continuously.
- No button press is required to control the brightness.

## 8. Test Results

| Test | Expected Result | Status |
|---|---|---|
| Project compilation | Build successful | PASS |
| Flash programming | Application downloaded successfully | PASS |
| GTM initialization | GTM peripheral initialized | PASS |
| TOM configuration | TOM1 Channel 4 configured | PASS |
| PWM frequency | 20 kHz PWM signal generated | PASS |
| 0% duty cycle | LED OFF | PASS |
| 25% duty cycle | Low brightness | PASS |
| 50% duty cycle | Medium brightness | PASS |
| 75% duty cycle | High brightness | PASS |
| 100% duty cycle | Maximum brightness | PASS |
| Duty-cycle variation | Brightness increases and decreases | PASS |
| Continuous fading | LED fading sequence repeats continuously | PASS |

**Experiment Result: SUCCESSFULLY COMPLETED**

PWM-based LED brightness control was successfully implemented using the GTM TOM peripheral of the Infineon AURIX TC375 microcontroller.

The experiment demonstrated how varying the PWM duty cycle controls the average power delivered to an LED and produces a smooth brightness variation.

A 20 kHz PWM signal was used to control the onboard LED, with the duty cycle gradually increasing from 0% to 100% and decreasing back to 0%.

## 9. Learning Outcomes

After completing this experiment, the following concepts were understood:

1. Pulse Width Modulation (PWM) working principle.
2. PWM frequency and period calculations.
3. PWM duty-cycle calculations.
4. GTM peripheral architecture.
5. Timer Output Module (TOM) configuration.
6. PWM signal generation using TOM1 Channel 4.
7. Dynamic duty-cycle adjustment.
8. LED brightness control using PWM.
9. Active-LOW LED operation with PWM.
10. Building, flashing and debugging an AURIX application using AURIX Development Studio.

### Automotive Relevance

PWM is widely used in automotive electronic control systems for:

- LED headlamp and tail-lamp brightness control.
- Dashboard and instrument-cluster illumination.
- Interior ambient lighting.
- DC motor speed control.
- Cooling fan speed control.
- Actuator control.

## 10. References

- Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio
- Infineon AURIX Code Examples: https://github.com/Infineon/AURIX_code_examples
- Infineon AURIX Documentation: https://www.infineon.com/

---

**Experiment 5 – PWM-Based LED Brightness Control**

**Platform:** Infineon AURIX TC375 Lite Kit V2.0

**Status:** Completed and Hardware Verified

**Author:** Balaji Manibala

---

## Program Source Code

[View Cpu0_Main.c](./Cpu0_Main.c)
