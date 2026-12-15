
#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxPort.h"
#include "IfxStm.h"
#include "Bsp.h"

/* =====================================================
   GLOBAL VARIABLES
   ===================================================== */

/* CPU synchronization */
IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0;

/* Hardware pin definitions */
#define BUTTON_PIN       7
#define LED1_PIN         5
#define LED2_PIN         6

/* Button debounce variables */
boolean g_rawButtonState = TRUE;
boolean g_lastRawState = TRUE;
boolean g_stableButtonState = TRUE;

uint8 g_debounceCounter = 0;

/* LED status */
boolean g_ledState = FALSE;


/* =====================================================
   LED INITIALIZATION
   ===================================================== */

void LED_Init(void)
{
    /* Configure LED1 - P00.5 */
    IfxPort_setPinModeOutput(
        &MODULE_P00,
        LED1_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    );

    /* Configure LED2 - P00.6 */
    IfxPort_setPinModeOutput(
        &MODULE_P00,
        LED2_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    );

    /* Both LEDs OFF (active-low) */
    IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
    IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
}


/* =====================================================
   BUTTON INITIALIZATION
   ===================================================== */

void Button_Init(void)
{
    /* Configure Button1 - P00.7 as input with pull-up */
    IfxPort_setPinModeInput(
        &MODULE_P00,
        BUTTON_PIN,
        IfxPort_InputMode_pullUp
    );
}


/* =====================================================
   LED CONTROL
   ===================================================== */

void LED_Control(boolean state)
{
    if (state == TRUE)
    {
        /* Both LEDs ON */
        IfxPort_setPinLow(&MODULE_P00, LED1_PIN);
        IfxPort_setPinLow(&MODULE_P00, LED2_PIN);
    }
    else
    {
        /* Both LEDs OFF */
        IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
        IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
    }
}


/* =====================================================
   BUTTON DEBOUNCING AND STATE DETECTION
   ===================================================== */

void Button_Process(void)
{
    /* Read Button1 */
    g_rawButtonState =
        IfxPort_getPinState(&MODULE_P00, BUTTON_PIN);

    /* Check whether the raw input has changed */
    if (g_rawButtonState == g_lastRawState)
    {
        if (g_debounceCounter < 20)
        {
            g_debounceCounter++;
        }
    }
    else
    {
        g_lastRawState = g_rawButtonState;
        g_debounceCounter = 0;
    }

    /* Accept the input after 20 stable samples */
    if (g_debounceCounter >= 20)
    {
        if (g_stableButtonState != g_rawButtonState)
        {
            g_stableButtonState = g_rawButtonState;

            /* Button is active-low */
            if (g_stableButtonState == FALSE)
            {
                /* Toggle LED state once per valid press */
                g_ledState = !g_ledState;

                LED_Control(g_ledState);
            }
        }
    }
}


/* =====================================================
   MAIN APPLICATION
   ===================================================== */

void core0_main(void)
{
    /* Enable interrupts */
    IfxCpu_enableInterrupts();

    /* Disable CPU watchdog */
    IfxScuWdt_disableCpuWatchdog(
        IfxScuWdt_getCpuWatchdogPassword()
    );

    /* Disable Safety watchdog */
    IfxScuWdt_disableSafetyWatchdog(
        IfxScuWdt_getSafetyWatchdogPassword()
    );

    /* Synchronize CPU cores */
    IfxCpu_emitEvent(&cpuSyncEvent);
    IfxCpu_waitEvent(&cpuSyncEvent, 1);

    /* Initialize peripherals */
    LED_Init();
    Button_Init();

    /* Initial state: LEDs OFF */
    g_ledState = FALSE;
    LED_Control(g_ledState);

    while (1)
    {
        /* Process button input */
        Button_Process();

        /* Sample every 1 millisecond */
        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER, 1
            )
        );
    }
}
