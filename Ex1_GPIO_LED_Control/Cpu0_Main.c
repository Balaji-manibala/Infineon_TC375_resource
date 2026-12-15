#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxPort.h"
#include "IfxStm.h"
#include "Bsp.h"

/* CPU synchronization variable */
IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0;


/* LED pin definitions */
#define LED1_PIN    5
#define LED2_PIN    6


/* LED initialization */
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


/* LED control functions */
void LED1_ON(void)
{
    IfxPort_setPinLow(&MODULE_P00, LED1_PIN);
}

void LED1_OFF(void)
{
    IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
}

void LED2_ON(void)
{
    IfxPort_setPinLow(&MODULE_P00, LED2_PIN);
}

void LED2_OFF(void)
{
    IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
}


/* Main application */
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

    /* Initialize LEDs */
    LED_Init();

    while (1)
    {
        /* STEP 1: LED1 ON, LED2 OFF */
        LED1_ON();
        LED2_OFF();

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER, 500
            )
        );

        /* STEP 2: LED1 OFF, LED2 ON */
        LED1_OFF();
        LED2_ON();

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER, 500
            )
        );

        /* STEP 3: Both LEDs ON */
        LED1_ON();
        LED2_ON();

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER, 500
            )
        );

        /* STEP 4: Both LEDs OFF */
        LED1_OFF();
        LED2_OFF();

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER, 500
            )
        );
    }
}
