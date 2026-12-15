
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

/* LED pin definitions */
#define LED1_PIN    5
#define LED2_PIN    6

/* Timer interval: 500 milliseconds */
#define LED_INTERVAL_MS    500

/* STM timing variables */
uint32 g_timerStartTick = 0;
uint32 g_timerCurrentTick = 0;
uint32 g_timerIntervalTicks = 0;

/* LED pattern counter */
volatile uint8 g_patternStep = 0;


/* =====================================================
   LED INITIALIZATION
   ===================================================== */

void LED_Init(void)
{
    /* LED1 - P00.5 */
    IfxPort_setPinModeOutput(
        &MODULE_P00,
        LED1_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    );

    /* LED2 - P00.6 */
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
   LED PATTERN CONTROL
   ===================================================== */

void LED_ApplyPattern(uint8 pattern)
{
    switch (pattern)
    {
        case 0:
            /* Pattern 1: LED1 ON, LED2 OFF */
            IfxPort_setPinLow(&MODULE_P00, LED1_PIN);
            IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
            break;

        case 1:
            /* Pattern 2: LED1 OFF, LED2 ON */
            IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
            IfxPort_setPinLow(&MODULE_P00, LED2_PIN);
            break;

        case 2:
            /* Pattern 3: Both LEDs ON */
            IfxPort_setPinLow(&MODULE_P00, LED1_PIN);
            IfxPort_setPinLow(&MODULE_P00, LED2_PIN);
            break;

        case 3:
            /* Pattern 4: Both LEDs OFF */
            IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
            IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
            break;

        default:
            /* Safe state: Both LEDs OFF */
            IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
            IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
            break;
    }
}


/* =====================================================
   STM TIMER INITIALIZATION
   ===================================================== */

void STM_Timer_Init(void)
{
    /* Convert 500 ms into STM timer ticks */
    g_timerIntervalTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            LED_INTERVAL_MS
        );

    /* Capture initial STM counter value */
    g_timerStartTick =
        IfxStm_getLower(BSP_DEFAULT_TIMER);
}


/* =====================================================
   TIMER-BASED LED PATTERN PROCESSING
   ===================================================== */

void LED_Timer_Process(void)
{
    /* Read current hardware timer counter */
    g_timerCurrentTick =
        IfxStm_getLower(BSP_DEFAULT_TIMER);

    /*
     * Check elapsed timer ticks.
     * Unsigned subtraction also handles counter rollover.
     */

    if ((uint32)(g_timerCurrentTick - g_timerStartTick)
            >= g_timerIntervalTicks)
    {
        /* Maintain periodic timing */
        g_timerStartTick += g_timerIntervalTicks;

        /* Move to next pattern */
        g_patternStep++;

        if (g_patternStep >= 4)
        {
            g_patternStep = 0;
        }

        /* Apply the selected LED pattern */
        LED_ApplyPattern(g_patternStep);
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

    /* Initialize onboard LEDs */
    LED_Init();

    /* Initialize STM timing */
    STM_Timer_Init();

    /* Start with Pattern 1 */
    g_patternStep = 0;
    LED_ApplyPattern(g_patternStep);

    while (1)
    {
        /* Process timer and LED patterns */
        LED_Timer_Process();
    }
}
