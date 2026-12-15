EXPERIMENT 2: Push Button Controlled LED using AURIX TC375

1\. Aim



To configure an onboard push button as a digital input and control onboard LEDs using GPIO programming on the Infineon AURIX TC375 microcontroller.



2\. Objectives

Understand GPIO input and output configuration.

Configure the onboard push button as a digital input.

Read the push-button status using the AURIX iLLD.

Control onboard LEDs based on button presses.

Understand active-low input and output logic.

Implement software-based switch debouncing.

3\. Hardware and Software Requirements

Hardware

Infineon AURIX TC375 Lite Kit V2.0.

USB cable for programming and debugging.

Software

AURIX Development Studio (ADS) 1.10.40.

TASKING compiler.

Infineon iLLD driver library.

4\. Creating a New AURIX Project



For every experiment, follow these steps to create a new project.



Step 1 – Open the New Project Wizard



In AURIX Development Studio:



File → New → New AURIX Project



Important: Select New AURIX Project, not New AURIX Library Project.



Step 2 – Enter Project Name



For this experiment, enter:



Ex2\_Push Button Controlled LED using AURIX TC375



Keep the default workspace location unless you have a reason to use another directory.



Step 3 – Select the Correct Device and Board



Device:



AURIX TC37xx

TC37xTP\_A-Step



Board:



KIT\_A2G\_TC375\_LITE

AURIX TC375 Lite Kit



Select this exact board from the board list.



Note: Do not select TC275 Lite, TC375 ShieldBuddy, or a generic custom board.



Step 4 – Finish Project Creation



Click Next and then Finish.



Allow AURIX Development Studio to generate the project.



5\. Hardware Pin Configuration



The following GPIO pins are used in this experiment:



Component	TC375 Pin	Configuration

Button1	P00.7	Digital Input

LED1	P00.5	Digital Output

LED2	P00.6	Digital Output

Active-Low Operation



The push button and LEDs operate using active-low logic.



Component	Condition	GPIO State

Button1	Pressed	LOW

Button1	Released	HIGH

LED1 / LED2	ON	LOW

LED1 / LED2	OFF	HIGH

6\. Theory



GPIO stands for General Purpose Input/Output. It allows a microcontroller to interface with digital input and output devices.



In this experiment:



Button1 is configured as a digital input.

LED1 and LED2 are configured as digital outputs.

The microcontroller continuously monitors the push-button input.

When Button1 is pressed, the microcontroller detects the input and toggles the LED state.

Switch Debouncing



Mechanical push buttons may produce multiple rapid electrical transitions during a single press due to contact bouncing.



To prevent multiple detections, software-based debouncing is implemented.



The program checks whether the input remains stable for 20 consecutive samples. The input is sampled every 1 millisecond.



Therefore:



A valid press is detected only after the input remains stable.

Holding the button does not cause repeated toggling.

Each valid button press toggles the LED state only once.

7\. Build and Flash the Program



Follow these steps to program the AURIX TC375 board.



Save Cpu0\_Main.c.

Right-click the Ex2\_Push Button Controlled LED using AURIX TC375 project.

Select Build Project.

Check the console for build errors.

Connect your TC375 board through USB.

Use your existing working debug configuration.

Flash the program.

Run the application.

8\. Physical Testing Procedure



Perform the following tests on the AURIX TC375 Lite Kit.



Test	Action	Expected Result

1	Power up the board	Both LEDs OFF

2	Press Button1 once	Both LEDs ON

3	Press Button1 again	Both LEDs OFF

4	Press Button1 a third time	Both LEDs ON

5	Hold Button1 for 3 seconds	LEDs toggle only once

6	Release and press again	LEDs toggle once more

7	Press the button repeatedly	One toggle per valid press

9\. Expected Outcome



After successfully completing this experiment:



The onboard push button is configured as a digital input.

Both onboard LEDs are controlled through GPIO outputs.

The LED state changes with every valid button press.

Active-low GPIO operation is understood.

Software-based switch debouncing prevents multiple toggles caused by button bouncing.



Result: Successfully implemented push-button-controlled LED operation using GPIO programming on the Infineon AURIX TC375 microcontroller.



Project Folder: Ex2\_Push Button Controlled LED using AURIX TC375



Platform: Infineon AURIX TC375 Lite Kit V2.0

