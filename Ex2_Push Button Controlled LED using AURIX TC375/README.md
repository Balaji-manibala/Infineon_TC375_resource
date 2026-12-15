Experiment 2 – Push Button Controlled LED Using Infineon AURIX TC375
1. Experiment Information

Parameter	Details
Experiment Number	02
Experiment Title	Push Button Controlled LED
Microcontroller	Infineon AURIX TC375
Development Board	AURIX TC375 Lite Kit V2.0
Board Identifier	KIT_A2G_TC375_LITE
Device	TC37xTP A-Step
IDE	AURIX Development Studio 1.10.40
Compiler	TASKING TriCore
Programming Language	Embedded C
Driver Library	Infineon iLLD
2. Objective
The objective of this experiment is to configure an onboard push button as a digital input and control two onboard LEDs using GPIO programming on the Infineon AURIX TC375 microcontroller.

The application demonstrates:

GPIO input and output configuration.
Push-button input reading using Infineon iLLD.
Active-LOW input and output operation.
LED toggling based on button presses.
Software-based switch debouncing.
Reliable push-button press detection.
3. Hardware Requirements
Infineon AURIX TC375 Lite Kit V2.0.
USB cable for power, programming and debugging.
Computer with AURIX Development Studio installed.
No external components or additional wiring are required.

4. GPIO Pin Configuration
The experiment uses one onboard push button and two onboard green LEDs.


Component	GPIO Port	Pin	Configuration	Active Logic
Button1	P00	P00.7	Digital Input	Active LOW
LED1	P00	P00.5	Digital Output	Active LOW
LED2	P00	P00.6	Digital Output	Active LOW
GPIO Logic

Component	GPIO State	Operation
Button1	HIGH (1)	Released
Button1	LOW (0)	Pressed
LED1 / LED2	HIGH (1)	OFF
LED1 / LED2	LOW (0)	ON
Important: Both the push button and onboard LEDs use active-LOW logic.

5. Software Implementation
The application uses Infineon iLLD GPIO driver functions to read the push-button input and control the onboard LEDs.

GPIO Configuration
P00.7 is configured as a digital input.
P00.5 is configured as a push-pull output.
P00.6 is configured as a push-pull output.
Initialization
During initialization:

Button1 is configured as an input.
Both LED pins are configured as outputs.
Both LEDs are initialized to HIGH (OFF).
Push Button Operation
The program continuously monitors Button1.

When a valid button press is detected:

The button input is read as LOW.
The input stability is verified.
Both LED states are toggled.
The program waits for the button release before accepting another press.
Switch Debouncing
Mechanical push buttons can generate multiple electrical transitions during a single press due to contact bouncing.

Software debouncing is implemented to avoid unwanted multiple detections.


Parameter	Configuration
Sampling Interval	1 ms
Stable Samples Required	20
Debounce Duration	20 ms
Input Logic	Active LOW
The input must remain stable for 20 consecutive samples before a valid button press is detected.

Note: Holding the button does not cause repeated LED toggling.

6. Expected LED Operation
Both LEDs toggle together whenever Button1 is pressed.


Step	Button Action	LED1	LED2
1	Power ON	OFF	OFF
2	First press	ON	ON
3	Second press	OFF	OFF
4	Third press	ON	ON
5	Fourth press	OFF	OFF
6	Hold button for 3 seconds	No repeated toggle	No repeated toggle
7	Release and press again	State toggles	State toggles
<details>
<summary>GPIO State Verification</summary>


Operation	Button1 (P00.7)	LED1 (P00.5)	LED2 (P00.6)
Initial State	HIGH	HIGH	HIGH
Button Pressed	LOW	LOW	LOW
Button Released	HIGH	Retains previous state	Retains previous state
</details>

7. Execution Procedure
Step 1 – Connect the Board
Connect the AURIX TC375 Lite Kit to the computer using USB.
Ensure that the board is powered.
Open AURIX Development Studio.
Step 2 – Import the Project
Import Ex2_Push Button Controlled LED using AURIX TC375 into the ADS workspace.
Select the project.
Ensure the correct TC375 target and TASKING configuration are selected.
Step 3 – Build the Project
Right-click the project.
Select Build Project.
Verify that compilation completes successfully.
Step 4 – Flash the Application
Select the existing TC375 Lite Kit debug configuration.
Start the debug session.
Download the application to the microcontroller.
Resume execution.
Step 5 – Verify LED Operation
Observe the onboard push button and two green LEDs.

Verify that:

Both LEDs are initially OFF.
First button press switches both LEDs ON.
Second button press switches both LEDs OFF.
Each valid press toggles both LEDs.
Holding the button does not cause repeated toggling.
8. Test Results

Test	Expected Result	Status
Project compilation	Build successful	PASS
Flash programming	Application downloaded successfully	PASS
Button configuration	P00.7 operates as digital input	PASS
LED configuration	P00.5 and P00.6 operate as outputs	PASS
Initial LED state	Both LEDs OFF	PASS
First button press	Both LEDs ON	PASS
Second button press	Both LEDs OFF	PASS
Button hold	No repeated toggling	PASS
Switch debouncing	One toggle per valid press	PASS
Experiment Result: SUCCESSFULLY COMPLETED

The push-button-controlled LED application was implemented using GPIO programming on the Infineon AURIX TC375 microcontroller. Both onboard LEDs toggle together for every valid button press, with software-based debouncing to ensure reliable operation.

9. Learning Outcomes
After completing this experiment, the following concepts were understood:

GPIO input and output configuration.
Push-button interfacing with the AURIX TC375.
Digital input reading using Infineon iLLD.
Active-LOW GPIO operation.
Controlling multiple LEDs using a single push button.
Software-based switch debouncing.
Building, flashing and debugging an AURIX application using AURIX Development Studio.
10. References
Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio
Infineon AURIX Code Examples: https://github.com/Infineon/AURIX_code_examples
Infineon AURIX Documentation: https://www.infineon.com/
Experiment 2 – Push Button Controlled LED

Platform: Infineon AURIX TC375 Lite Kit V2.0

Status: Completed and Hardware Verified

Author: Balaji Manibala