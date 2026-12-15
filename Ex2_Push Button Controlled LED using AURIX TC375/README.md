Experiment 2 – Push Button Controlled LED Using Infineon AURIX TC375

1\. Experiment Information

Parameter	Details

Experiment Number	02

Experiment Title	Push Button Controlled LED

Microcontroller	Infineon AURIX TC375

Development Board	AURIX TC375 Lite Kit V2.0

Board Identifier	KIT\_A2G\_TC375\_LITE

Microcontroller	TC37xTP A-Step

IDE	AURIX Development Studio 1.10.40

Compiler	TASKING TriCore

Programming Language	Embedded C

Driver Library	Infineon iLLD

2\. Objective



The objective of this experiment is to understand GPIO input and output configuration and implement push-button-controlled LED operation using the Infineon AURIX TC375 microcontroller.



An onboard push button is configured as a digital input to control two onboard green LEDs through GPIO output pins.



The application demonstrates:



GPIO input and output configuration.

Push-button configuration as a digital input.

Reading digital input status using Infineon iLLD.

Active-LOW input and output logic.

LED ON and OFF control based on button presses.

Software-based switch debouncing.

Edge-based button press detection.

Basic embedded C programming using Infineon iLLD drivers.

3\. Hardware Requirements

Infineon AURIX TC375 Lite Kit V2.0.

USB cable for power, programming and debugging.

Computer with AURIX Development Studio installed.



No external push button, LED or additional wiring is required.



4\. GPIO Pin Configuration



The experiment uses one onboard push button and two onboard green LEDs.



Component	GPIO Port	Pin	Configuration	Active Logic

Button1	P00	P00.7	Digital Input	Active LOW

LED1	P00	P00.5	Digital Output	Active LOW

LED2	P00	P00.6	Digital Output	Active LOW

Push Button Logic



The onboard push button uses active-LOW logic.



Button Condition	GPIO Input

Pressed	LOW (0)

Released	HIGH (1)

LED Logic



Both onboard LEDs use active-LOW logic.



GPIO Output	LED Status

HIGH (1)	OFF

LOW (0)	ON



Important: When Button1 is pressed, the input pin reads LOW. Similarly, setting the LED output GPIO to LOW switches the LED ON.



5\. Software Implementation



The application uses Infineon iLLD GPIO driver functions to configure and access the push button and onboard LEDs.



GPIO Configuration



The GPIO pins are configured as follows:



P00.7 is configured as a digital input for Button1.

P00.5 is configured as a push-pull output for LED1.

P00.6 is configured as a push-pull output for LED2.

Initialization



During initialization:



Button1 is configured as a digital input.

LED1 is configured as an output.

LED2 is configured as an output.

Both LEDs are initialized to HIGH.

Both LEDs remain OFF initially.

Push Button Operation



The program continuously monitors the status of Button1.



The operation is as follows:



Initially, both LEDs remain OFF.

The microcontroller continuously reads the Button1 input.

When Button1 is pressed, the input becomes LOW.

The program verifies the button press using software debouncing.

Once a valid press is detected, the state of both LEDs is toggled.

Releasing the button prepares the application for the next press.



Each valid button press changes the state of both LEDs.



LED State Control



The LED operation follows this sequence:



Initial state: LED1 OFF, LED2 OFF.

First valid press: LED1 ON, LED2 ON.

Second valid press: LED1 OFF, LED2 OFF.

Third valid press: LED1 ON, LED2 ON.

Fourth valid press: LED1 OFF, LED2 OFF.



The sequence continues with every valid button press.



Switch Debouncing



Mechanical push buttons may generate multiple rapid electrical transitions during a single press due to contact bouncing.



To prevent unwanted multiple toggles, software-based debouncing is implemented.



The application uses the following debounce configuration:



Parameter	Value

Sampling Interval	1 millisecond

Required Stable Samples	20

Debounce Duration	20 milliseconds

Input Logic	Active LOW

Detection Method	Stable button press detection



The program checks whether the button input remains stable for 20 consecutive samples.



A valid press is detected only after the input remains stable for the required duration.



Important: Holding the button does not cause repeated LED toggling. Only one toggle occurs per valid press.



6\. Expected LED Operation

Step	Button Action	LED1 (P00.5)	LED2 (P00.6)

1	Power ON	OFF	OFF

2	Press Button1 once	ON	ON

3	Press Button1 again	OFF	OFF

4	Press Button1 third time	ON	ON

5	Press Button1 fourth time	OFF	OFF

6	Hold Button1 for 3 seconds	No repeated toggling	No repeated toggling

7	Release and press again	State toggles once	State toggles once



<details>

<summary>GPIO input and output sequence</summary>



Button Input

Button Condition	GPIO Input (P00.7)

Released	HIGH (1)

Pressed	LOW (0)

LED Output

LED State	LED1 GPIO (P00.5)	LED2 GPIO (P00.6)

Both LEDs OFF	HIGH (1)	HIGH (1)

Both LEDs ON	LOW (0)	LOW (0)



</details>



LED Control: Both LEDs toggle together for every valid button press.



7\. Execution Procedure

Step 1 – Connect the Board

Connect the AURIX TC375 Lite Kit to the computer using USB.

Ensure that the board is powered.

Open AURIX Development Studio.

Step 2 – Create or Import the Project

Create a new project using File → New → New AURIX Project.

Enter the project name:



Ex2\_Push Button Controlled LED using AURIX TC375



Select the correct device: TC37xTP\_A-Step.

Select the board: KIT\_A2G\_TC375\_LITE.

Finish the project creation.



Alternatively, import the existing Ex2\_Push Button Controlled LED using AURIX TC375 project into the ADS workspace.



Step 3 – Build the Project

Save Cpu0\_Main.c.

Right-click the project.

Select Build Project.

Verify that compilation completes successfully.

Check the console for any build errors.

Step 4 – Flash the Application

Connect the TC375 Lite Kit through USB.

Select the existing working TC375 Lite Kit debug configuration.

Start the debug session.

Allow the application to download to the microcontroller.

Resume execution.

Step 5 – Verify Push Button and LED Operation



Perform the following operations:



Observe that both LEDs are initially OFF.

Press Button1 once and verify that both LEDs turn ON.

Press Button1 again and verify that both LEDs turn OFF.

Continue pressing the button and verify that both LEDs toggle together.

Hold Button1 for 3 seconds and verify that the LEDs toggle only once.

Release and press the button again to verify the next toggle.

8\. Test Results

Test	Expected Result	Status

Project compilation	Build successful	PASS

Flash programming	Application downloaded successfully	PASS

Button GPIO configuration	P00.7 configured as digital input	PASS

LED GPIO configuration	P00.5 and P00.6 configured as outputs	PASS

Initial LED condition	Both LEDs remain OFF	PASS

First button press	Both LEDs turn ON	PASS

Second button press	Both LEDs turn OFF	PASS

Button hold test	No repeated toggling while holding	PASS

Debouncing operation	One toggle per valid button press	PASS

Repeated button presses	LEDs toggle correctly on each valid press	PASS



Experiment Result: SUCCESSFULLY COMPLETED



The push-button-controlled LED application was successfully implemented using GPIO programming on the Infineon AURIX TC375 microcontroller.



The onboard push button was configured as a digital input, and both onboard LEDs were controlled through GPIO output pins. Software-based debouncing ensured reliable button press detection without unwanted repeated toggling.



9\. Learning Outcomes



After completing this experiment, the following concepts were understood:



GPIO input and output configuration in the AURIX TC375 microcontroller.

Configuring an onboard push button as a digital input.

Reading GPIO input status using Infineon iLLD functions.

Active-LOW push-button operation.

Active-LOW LED control.

Controlling multiple LEDs using a single push button.

Software-based switch debouncing.

Stable input detection and edge-based button press handling.

Building, flashing, and debugging an AURIX application using AURIX Development Studio.

10\. References

Infineon AURIX Development Studio: https://www.infineon.com/aurixdevelopmentstudio

Infineon AURIX Code Examples: https://github.com/Infineon/AURIX\_code\_examples

Infineon AURIX Documentation: https://www.infineon.com/



Experiment 2 – Push Button Controlled LED



Platform: Infineon AURIX TC375 Lite Kit V2.0



Status: Completed and Hardware Verified



Author: Balaji Manibala

