
/*
 * Project : Ex5_PWM Based LED Brightness Control using AURIX TC375
 * Board   : AURIX TC375 Lite Kit V2.0
 *
 * PWM Peripheral : GTM TOM
 * GTM Module     : TOM1
 * TOM Channel    : Channel 4
 * PWM Output     : TOUT14
 *
 * LED1           : P00.5
 * PWM Frequency  : 20 kHz
 * Duty Cycle     : 0% to 100%
 *
 * LED1 is active-low.
 */

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxGtm_Pwm.h"
#include "IfxGtm_PinMap.h"
#include "IfxPort.h"
#include "IfxStm.h"
#include "Bsp.h"

/* =========================================================
 * CPU SYNCHRONIZATION
 * ========================================================= */

IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0;

/* =========================================================
 * PWM CONFIGURATION
 * ========================================================= */

#define PWM_FREQUENCY_HZ    20000U

#define PWM_INITIAL_DUTY    0.0f
#define PWM_MAX_DUTY        100.0f

#define PWM_FADE_STEP       5.0f
#define PWM_UPDATE_TIME_MS  50U

#define PWM_OUTPUT_PIN      \
    (&IfxGtm_TOM1_4_TOUT14_P00_5_OUT)

/* =========================================================
 * PWM DRIVER STRUCTURE
 * ========================================================= */

#define NUM_OF_PWM_CHANNELS  1

typedef struct
{
    IfxGtm_Pwm pwm;

    IfxGtm_Pwm_Channel channels[NUM_OF_PWM_CHANNELS];

    float32 dutyCycles[NUM_OF_PWM_CHANNELS];

} GtmTomPwm;

/* =========================================================
 * GLOBAL VARIABLES
 * ========================================================= */

GtmTomPwm g_gtmTomPwm;

volatile float32 g_pwmDutyCycle = 0.0f;

volatile sint8 g_pwmDirection = 1;

/* =========================================================
 * PWM INITIALIZATION
 * ========================================================= */

void PWM_Init(void)
{
    IfxGtm_Pwm_Config pwmConfig;

    IfxGtm_Pwm_ChannelConfig channelConfig[NUM_OF_PWM_CHANNELS];

    IfxGtm_Pwm_OutputConfig outputConfig[NUM_OF_PWM_CHANNELS];

    /* Initialize PWM configuration */

    IfxGtm_Pwm_initConfig(
        &pwmConfig,
        &MODULE_GTM
    );

    /* Configure PWM output pin */

    outputConfig[0].pin =
        (IfxGtm_Pwm_ToutMap *)PWM_OUTPUT_PIN;

    /*
     * LED1 is active-low.
     * Active-low PWM makes duty cycle
     * correspond directly to LED brightness.
     */

    outputConfig[0].polarity =
        Ifx_ActiveState_low;

    outputConfig[0].outputMode =
        IfxPort_OutputMode_pushPull;

    outputConfig[0].padDriver =
        IfxPort_PadDriver_cmosAutomotiveSpeed1;

    /* Configure TOM channel */

    channelConfig[0].timerCh =
        IfxGtm_Pwm_SubModule_Ch_4;

    channelConfig[0].phase = 0.0f;

    channelConfig[0].duty =
        PWM_INITIAL_DUTY;

    channelConfig[0].dtm = NULL_PTR;

    channelConfig[0].output =
        &outputConfig[0];

    channelConfig[0].mscOut = NULL_PTR;

    channelConfig[0].interrupt = NULL_PTR;

    /* Configure PWM module */

    pwmConfig.cluster =
        IfxGtm_Cluster_1;

    pwmConfig.subModule =
        IfxGtm_Pwm_SubModule_tom;

    pwmConfig.alignment =
        IfxGtm_Pwm_Alignment_edge;

    pwmConfig.syncStart = TRUE;

    pwmConfig.numChannels =
        NUM_OF_PWM_CHANNELS;

    pwmConfig.channels =
        channelConfig;

    pwmConfig.frequency =
        PWM_FREQUENCY_HZ;

    pwmConfig.clockSource.tom =
        IfxGtm_Cmu_Fxclk_0;

    pwmConfig.syncUpdateEnabled = TRUE;

    /* Enable GTM */

    IfxGtm_enable(&MODULE_GTM);

    /* Enable GTM FXU clocks */

    IfxGtm_Cmu_enableClocks(
        &MODULE_GTM,
        IFXGTM_CMU_CLKEN_FXCLK
    );

    /* Initialize GTM PWM */

    IfxGtm_Pwm_init(
        &g_gtmTomPwm.pwm,
        &g_gtmTomPwm.channels[0],
        &pwmConfig
    );

    /* Initialize duty cycle variable */

    g_gtmTomPwm.dutyCycles[0] =
        PWM_INITIAL_DUTY;

    g_pwmDutyCycle = PWM_INITIAL_DUTY;
}

/* =========================================================
 * SET PWM DUTY CYCLE
 * ========================================================= */

void PWM_SetDutyCycle(float32 dutyCycle)
{
    /* Limit duty cycle */

    if (dutyCycle > PWM_MAX_DUTY)
    {
        dutyCycle = PWM_MAX_DUTY;
    }

    if (dutyCycle < 0.0f)
    {
        dutyCycle = 0.0f;
    }

    /* Store new duty cycle */

    g_gtmTomPwm.dutyCycles[0] =
        dutyCycle;

    g_pwmDutyCycle = dutyCycle;

    /* Update PWM output */

    IfxGtm_Pwm_updateChannelsDutyImmediate(
        &g_gtmTomPwm.pwm,
        g_gtmTomPwm.dutyCycles
    );
}

/* =========================================================
 * LED BRIGHTNESS CONTROL
 * ========================================================= */

void PWM_FadeLED(void)
{
    /* Increase brightness */

    if (g_pwmDirection > 0)
    {
        g_pwmDutyCycle += PWM_FADE_STEP;

        if (g_pwmDutyCycle >= PWM_MAX_DUTY)
        {
            g_pwmDutyCycle = PWM_MAX_DUTY;

            g_pwmDirection = -1;
        }
    }

    /* Decrease brightness */

    else
    {
        g_pwmDutyCycle -= PWM_FADE_STEP;

        if (g_pwmDutyCycle <= 0.0f)
        {
            g_pwmDutyCycle = 0.0f;

            g_pwmDirection = 1;
        }
    }

    /* Apply new duty cycle */

    PWM_SetDutyCycle(g_pwmDutyCycle);
}

/* =========================================================
 * CPU0 MAIN
 * ========================================================= */

void core0_main(void)
{
    /* Enable CPU interrupts */

    IfxCpu_enableInterrupts();

    /* Disable CPU watchdog */

    IfxScuWdt_disableCpuWatchdog(
        IfxScuWdt_getCpuWatchdogPassword()
    );

    /* Disable Safety watchdog */

    IfxScuWdt_disableSafetyWatchdog(
        IfxScuWdt_getSafetyWatchdogPassword()
    );

    /* CPU synchronization */

    IfxCpu_emitEvent(&cpuSyncEvent);

    IfxCpu_waitEvent(&cpuSyncEvent, 1);

    /* Initialize PWM */

    PWM_Init();

    /* Continuously change LED brightness */

    while (1)
    {
        PWM_FadeLED();

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER,
                PWM_UPDATE_TIME_MS
            )
        );
    }
}
