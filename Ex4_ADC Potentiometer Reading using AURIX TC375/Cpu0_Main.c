
/*
 * Project : Ex4_ADC Potentiometer Reading using AURIX TC375
 * Board   : AURIX TC375 Lite Kit V2.0
 *
 * Potentiometer : R32
 * Analog Input   : AN0
 * EVADC Group    : Group 0
 * EVADC Channel  : Channel 0
 * Resolution     : 12-bit
 *
 * ADC Range      : 0 - 4095
 * Reference      : Assumed 3.3 V
 *
 * Output variables:
 * g_potValue      = Raw ADC value
 * g_potVoltage    = Calculated voltage
 * g_potPercentage = Potentiometer percentage
 */

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxEvadc_Adc.h"
#include "IfxStm.h"
#include "Bsp.h"

/* =========================================================
 * CPU SYNCHRONIZATION
 * ========================================================= */

IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0;

/* =========================================================
 * ADC CONFIGURATION
 * ========================================================= */

#define ADC_GROUP       IfxEvadc_GroupId_0
#define ADC_CHANNEL     0

#define ADC_MAX_VALUE   4095.0f
#define ADC_REFERENCE   3.3f

/* =========================================================
 * EVADC HANDLES
 * ========================================================= */

IfxEvadc_Adc        g_evadc;
IfxEvadc_Adc_Group  g_adcGroup;
IfxEvadc_Adc_Channel g_adcChannel;

/* =========================================================
 * ADC RESULT VARIABLES
 * ========================================================= */

/* Raw ADC value: 0 to 4095 */

volatile uint16 g_potValue = 0;

/* Calculated voltage */

volatile float32 g_potVoltage = 0.0f;

/* Potentiometer position: 0 to 100 percent */

volatile uint32 g_potPercentage = 0;

/* ADC conversion result */

Ifx_EVADC_G_RES g_adcResult;

/* =========================================================
 * EVADC MODULE INITIALIZATION
 * ========================================================= */

void ADC_InitModule(void)
{
    IfxEvadc_Adc_Config adcConfig;

    /* Load default EVADC configuration */

    IfxEvadc_Adc_initModuleConfig(
        &adcConfig,
        &MODULE_EVADC
    );

    /* Initialize EVADC module */

    IfxEvadc_Adc_initModule(
        &g_evadc,
        &adcConfig
    );
}

/* =========================================================
 * EVADC GROUP INITIALIZATION
 * ========================================================= */

void ADC_InitGroup(void)
{
    IfxEvadc_Adc_GroupConfig adcGroupConfig;

    /* Load default group configuration */

    IfxEvadc_Adc_initGroupConfig(
        &adcGroupConfig,
        &g_evadc
    );

    /* Select Group 0 */

    adcGroupConfig.groupId = ADC_GROUP;

    /* Group 0 acts as master */

    adcGroupConfig.master = ADC_GROUP;

    /* Enable Queue 0 */

    adcGroupConfig.arbiter.requestSlotQueue0Enabled = TRUE;

    /* Allow conversions without an external trigger */

    adcGroupConfig.queueRequest[0].triggerConfig.gatingMode =
        IfxEvadc_GatingMode_always;

    /* Initialize EVADC Group */

    IfxEvadc_Adc_initGroup(
        &g_adcGroup,
        &adcGroupConfig
    );
}

/* =========================================================
 * EVADC CHANNEL INITIALIZATION
 * ========================================================= */

void ADC_InitChannel(void)
{
    IfxEvadc_Adc_ChannelConfig adcChannelConfig;

    /* Load default channel configuration */

    IfxEvadc_Adc_initChannelConfig(
        &adcChannelConfig,
        &g_adcGroup
    );

    /* Select Channel 0 */

    adcChannelConfig.channelId =
        (IfxEvadc_ChannelId)ADC_CHANNEL;

    /* Select result register 0 */

    adcChannelConfig.resultRegister =
        (IfxEvadc_ChannelResult)ADC_CHANNEL;

    /* Initialize ADC channel */

    IfxEvadc_Adc_initChannel(
        &g_adcChannel,
        &adcChannelConfig
    );
}

/* =========================================================
 * ADD CHANNEL TO QUEUE AND START CONVERSION
 * ========================================================= */

void ADC_StartConversion(void)
{
    /* Add Channel 0 to Queue 0.
       REFILL keeps the queue supplied for continuous sampling. */

    IfxEvadc_Adc_addToQueue(
        &g_adcChannel,
        IfxEvadc_RequestSource_queue0,
        IFXEVADC_QUEUE_REFILL
    );

    /* Start Queue 0 */

    IfxEvadc_Adc_startQueue(
        &g_adcGroup,
        IfxEvadc_RequestSource_queue0
    );
}

/* =========================================================
 * COMPLETE ADC INITIALIZATION
 * ========================================================= */

void ADC_Init(void)
{
    ADC_InitModule();

    ADC_InitGroup();

    ADC_InitChannel();

    ADC_StartConversion();
}

/* =========================================================
 * READ POTENTIOMETER ADC VALUE
 * ========================================================= */

void ADC_ReadPotentiometer(void)
{
    /* Read conversion result */

    do
    {
        g_adcResult = IfxEvadc_Adc_getResult(
            &g_adcChannel
        );

    } while (g_adcResult.B.VF == 0);

    /* Store raw ADC value */

    g_potValue = (uint16)g_adcResult.B.RESULT;

    /* Calculate voltage */

    g_potVoltage =
        ((float32)g_potValue * ADC_REFERENCE) /
        ADC_MAX_VALUE;

    /* Calculate percentage */

    g_potPercentage =
        ((uint32)g_potValue * 100U) / 4095U;
}

/* =========================================================
 * CPU0 MAIN
 * ========================================================= */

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

    /* CPU synchronization */

    IfxCpu_emitEvent(&cpuSyncEvent);

    IfxCpu_waitEvent(&cpuSyncEvent, 1);

    /* Initialize ADC */

    ADC_Init();

    /* Continuously read potentiometer */

    while (1)
    {
        ADC_ReadPotentiometer();

        /* Sampling/display update interval: 10 ms */

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER,
                10
            )
        );
    }
}
