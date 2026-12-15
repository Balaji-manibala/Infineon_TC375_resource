
/*******************************************************************************
 * Experiment : Ex8 - Automotive Instrument Cluster Simulation using AURIX TC375
 *
 * Part 1 : ADC Vehicle Speed Input
 * Part 2 : Software PWM Speed Indication
 * Part 3 : CAN Based Engine RPM, Fuel and Coolant Input
 * Part 4 : CAN/ADC Based Warning System
 *
 * Hardware:
 *   LED1             : P00.5 (Active LOW)
 *   LED2             : P00.6 (Active LOW)
 *   Potentiometer R32: EVADC Group 0, Channel 0
 *   CAN0 TX           : P20.8
 *   CAN0 RX           : P20.7
 *   CAN Transceiver   : P20.6 (LOW = Normal operation)
 *
 * CAN:
 *   Standard ID : 0x321
 *   Baud rate   : 500 kbps
 *   DLC         : 8 bytes
 *
 * CAN Data:
 *   Byte 0-1 : Engine RPM (Little Endian)
 *   Byte 2   : Fuel Level (%)
 *   Byte 3   : Coolant Temperature (degrees C)
 *
 * Warning conditions:
 *   Vehicle speed >= 120 km/h : Overspeed
 *   Fuel level <= 15%         : Low fuel
 *   Coolant temperature >=110 : High coolant
 *
 * LED2 priority:
 *   1. High coolant : Continuous ON
 *   2. Overspeed    : Fast flashing
 *   3. Low fuel     : Slow flashing
 ******************************************************************************/

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxEvadc_Adc.h"
#include "IfxPort.h"
#include "IfxStm.h"
#include "Bsp.h"
#include "IfxCan_Can.h"
#include "IfxCan_PinMap.h"


/*******************************************************************************
 * CPU SYNCHRONIZATION
 ******************************************************************************/

IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0U;


/*******************************************************************************
 * ADC CONFIGURATION
 ******************************************************************************/

#define ADC_GROUP                  IfxEvadc_GroupId_0
#define ADC_CHANNEL                IfxEvadc_ChannelId_0
#define ADC_RESULT                 IfxEvadc_ChannelResult_0

#define ADC_MAX_VALUE              4095U
#define ADC_REFERENCE              3.3f
#define MAX_VEHICLE_SPEED_KMH      200U


/*******************************************************************************
 * SOFTWARE PWM CONFIGURATION
 ******************************************************************************/

#define PWM_PERIOD_MS              5U
#define CONTROL_UPDATE_MS          10U

#define LED1_PORT                  &MODULE_P00
#define LED1_PIN                   5U


/*******************************************************************************
 * CAN CONFIGURATION
 ******************************************************************************/

#define CAN_RECEIVE_ID             0x321U
#define CAN_RX_BUFFER              0U
#define CAN_BAUDRATE               500000U


/*******************************************************************************
 * WARNING THRESHOLDS
 ******************************************************************************/

#define OVERSPEED_LIMIT_KMH        120U
#define LOW_FUEL_LIMIT_PERCENT     15U
#define HIGH_COOLANT_LIMIT_C       110U


/*******************************************************************************
 * LED2 CONFIGURATION
 ******************************************************************************/

#define LED2_PORT                  &MODULE_P00
#define LED2_PIN                   6U

#define FAST_FLASH_INTERVAL_MS     100U
#define SLOW_FLASH_INTERVAL_MS     500U


/*******************************************************************************
 * ADC DRIVER OBJECTS
 ******************************************************************************/

IfxEvadc_Adc         g_evadc;
IfxEvadc_Adc_Group   g_adcGroup;
IfxEvadc_Adc_Channel g_adcChannel;

volatile Ifx_EVADC_G_RES g_adcResult;


/*******************************************************************************
 * ADC MEASUREMENT VARIABLES
 ******************************************************************************/

volatile uint16 g_potValue = 0U;

volatile float32 g_potVoltage = 0.0f;

volatile uint32 g_potPercentage = 0U;

volatile float32 g_potPercentageFloat = 0.0f;

volatile uint32 g_vehicleSpeedKmh = 0U;

volatile float32 g_vehicleSpeedKmhFloat = 0.0f;


/*******************************************************************************
 * CAN MODULE OBJECTS
 ******************************************************************************/

typedef struct
{
    IfxCan_Can_Config       canConfig;
    IfxCan_Can              canModule;
    IfxCan_Can_Node         canNode;
    IfxCan_Can_NodeConfig   canNodeConfig;
    IfxCan_Filter           canFilter;

} CanModule;

CanModule g_can;


/*******************************************************************************
 * CAN RECEIVE MESSAGE AND DATA BUFFER
 ******************************************************************************/

IfxCan_Message g_rxMsg;

uint32 g_rxData[2] = {0U, 0U};


/*******************************************************************************
 * CAN PIN CONFIGURATION
 ******************************************************************************/

const IfxCan_Can_Pins g_canPins =
{
    &IfxCan_TXD00_P20_8_OUT,
    IfxPort_OutputMode_pushPull,

    &IfxCan_RXD00B_P20_7_IN,
    IfxPort_InputMode_pullUp,

    IfxPort_PadDriver_cmosAutomotiveSpeed1
};


/*******************************************************************************
 * CAN INSTRUMENT MEASUREMENT VARIABLES
 ******************************************************************************/

volatile uint32 g_engineRPM = 0U;

volatile uint32 g_fuelLevelPercent = 0U;

volatile uint32 g_coolantTemperatureC = 0U;

volatile uint32 g_canMessageCount = 0U;

volatile uint32 g_canDataReceived = 0U;


/*******************************************************************************
 * SOFTWARE PWM VARIABLES
 ******************************************************************************/

volatile float32 g_pwmDutyCycle = 0.0f;

volatile uint32 g_pwmPeriodTicks = 0U;

volatile uint32 g_pwmOnTicks = 0U;

volatile uint32 g_pwmStartTicks = 0U;


/*******************************************************************************
 * WARNING SYSTEM VARIABLES
 ******************************************************************************/

volatile uint32 g_overspeedWarning = 0U;

volatile uint32 g_lowFuelWarning = 0U;

volatile uint32 g_highCoolantWarning = 0U;

volatile uint32 g_anyWarning = 0U;

/*
 * Warning mode:
 *
 * 0 = No warning
 * 1 = Low fuel
 * 2 = Overspeed
 * 3 = High coolant
 */

volatile uint32 g_warningMode = 0U;

volatile uint32 g_led2State = 0U;


/*******************************************************************************
 * ADC MODULE INITIALIZATION
 ******************************************************************************/

void ADC_InitModule(void)
{
    IfxEvadc_Adc_Config adcConfig;

    IfxEvadc_Adc_initModuleConfig(
        &adcConfig,
        &MODULE_EVADC);

    IfxEvadc_Adc_initModule(
        &g_evadc,
        &adcConfig);
}


/*******************************************************************************
 * ADC GROUP INITIALIZATION
 ******************************************************************************/

void ADC_InitGroup(void)
{
    IfxEvadc_Adc_GroupConfig adcGroupConfig;

    IfxEvadc_Adc_initGroupConfig(
        &adcGroupConfig,
        &g_evadc);

    adcGroupConfig.groupId = ADC_GROUP;

    adcGroupConfig.master = ADC_GROUP;

    adcGroupConfig.arbiter.requestSlotQueue0Enabled = TRUE;

    adcGroupConfig.queueRequest[0].triggerConfig.gatingMode =
        IfxEvadc_GatingMode_always;

    IfxEvadc_Adc_initGroup(
        &g_adcGroup,
        &adcGroupConfig);
}


/*******************************************************************************
 * ADC CHANNEL INITIALIZATION
 ******************************************************************************/

void ADC_InitChannel(void)
{
    IfxEvadc_Adc_ChannelConfig adcChannelConfig;

    IfxEvadc_Adc_initChannelConfig(
        &adcChannelConfig,
        &g_adcGroup);

    adcChannelConfig.channelId = ADC_CHANNEL;

    adcChannelConfig.resultRegister = ADC_RESULT;

    IfxEvadc_Adc_initChannel(
        &g_adcChannel,
        &adcChannelConfig);
}


/*******************************************************************************
 * ADC CONVERSION START
 ******************************************************************************/

void ADC_StartConversion(void)
{
    IfxEvadc_Adc_startQueue(
        &g_adcGroup,
        IfxEvadc_RequestSource_queue0);

    IfxEvadc_Adc_addToQueue(
        &g_adcChannel,
        IfxEvadc_RequestSource_queue0,
        IFXEVADC_QUEUE_REFILL);
}


/*******************************************************************************
 * ADC INITIALIZATION
 ******************************************************************************/

void ADC_Init(void)
{
    ADC_InitModule();

    ADC_InitGroup();

    ADC_InitChannel();

    ADC_StartConversion();
}


/*******************************************************************************
 * CAN INITIALIZATION
 ******************************************************************************/

void CAN_Init(void)
{
    /* Configure P20.6 as CAN transceiver standby control */

    IfxPort_setPinMode(
        &MODULE_P20,
        6,
        IfxPort_OutputMode_pushPull);

    /* LOW enables normal CAN operation */

    IfxPort_setPinState(
        &MODULE_P20,
        6,
        IfxPort_State_low);

    /* Initialize CAN module configuration */

    IfxCan_Can_initModuleConfig(
        &g_can.canConfig,
        &MODULE_CAN0);

    /* Initialize CAN module */

    IfxCan_Can_initModule(
        &g_can.canModule,
        &g_can.canConfig);

    /* Initialize CAN Node configuration */

    IfxCan_Can_initNodeConfig(
        &g_can.canNodeConfig,
        &g_can.canModule);

    /* Configure CAN Node 0 */

    g_can.canNodeConfig.nodeId = IfxCan_NodeId_0;

    /* CAN baud rate: 500 kbps */

    g_can.canNodeConfig.baudRate.baudrate = CAN_BAUDRATE;

    /* Configure receiving standard CAN frames */

    g_can.canNodeConfig.frame.type =
        IfxCan_FrameType_receive;

    g_can.canNodeConfig.frame.mode =
        IfxCan_FrameMode_standard;

    /* Assign CAN pins */

    g_can.canNodeConfig.pins = &g_canPins;

    /* Configure dedicated receive buffer */

    g_can.canNodeConfig.rxConfig.rxMode =
        IfxCan_RxMode_dedicatedBuffers;

    g_can.canNodeConfig.rxConfig.rxBufferDataFieldSize =
        IfxCan_DataFieldSize_8;

    /* Configure standard CAN message filtering */

    g_can.canNodeConfig.filterConfig.messageIdLength =
        IfxCan_MessageIdLength_standard;

    g_can.canNodeConfig.filterConfig.standardListSize = 1U;

    /* Reject nonmatching CAN messages */

    g_can.canNodeConfig.filterConfig.standardFilterForNonMatchingFrames =
        IfxCan_NonMatchingFrame_reject;

    /* Initialize CAN Node */

    IfxCan_Can_initNode(
        &g_can.canNode,
        &g_can.canNodeConfig);

    /* Configure standard CAN filter */

    g_can.canFilter.number = 0U;

    g_can.canFilter.elementConfiguration =
        IfxCan_FilterElementConfiguration_storeInRxBuffer;

    g_can.canFilter.type =
        IfxCan_FilterType_range;

    /* Accept only CAN ID 0x321 */

    g_can.canFilter.id1 = CAN_RECEIVE_ID;

    g_can.canFilter.id2 = CAN_RECEIVE_ID;

    /* Store received message in RX buffer 0 */

    g_can.canFilter.rxBufferOffset =
        IfxCan_RxBufferId_0;

    /* Apply standard CAN filter */

    IfxCan_Can_setStandardFilter(
        &g_can.canNode,
        &g_can.canFilter);
}


/*******************************************************************************
 * CAN MESSAGE RECEPTION AND INSTRUMENT DATA DECODING
 *
 * CAN ID : 0x321
 * DLC    : 8
 *
 * Byte 0-1 : Engine RPM (Little Endian)
 * Byte 2   : Fuel level (%)
 * Byte 3   : Coolant temperature (degrees Celsius)
 ******************************************************************************/

void CAN_ReadInstrumentData(void)
{
    uint8 dataByte0;

    uint8 dataByte1;

    uint8 dataByte2;

    uint8 dataByte3;

    /* Check whether a new CAN message is available */

    if (IfxCan_Can_isNewDataReceived(
            &g_can.canNode,
            (IfxCan_RxBufferId)CAN_RX_BUFFER))
    {
        /* Read received CAN message */

        IfxCan_Can_readMessage(
            &g_can.canNode,
            &g_rxMsg,
            g_rxData);

        /* Extract individual bytes */

        dataByte0 = (uint8)(g_rxData[0] & 0xFFU);

        dataByte1 = (uint8)((g_rxData[0] >> 8U) & 0xFFU);

        dataByte2 = (uint8)((g_rxData[0] >> 16U) & 0xFFU);

        dataByte3 = (uint8)((g_rxData[0] >> 24U) & 0xFFU);

        /* Decode engine RPM */

        g_engineRPM =
            (uint32)dataByte0 |
            ((uint32)dataByte1 << 8U);

        /* Decode fuel level */

        g_fuelLevelPercent = (uint32)dataByte2;

        /* Decode coolant temperature */

        g_coolantTemperatureC = (uint32)dataByte3;

        /* Update CAN reception monitoring */

        g_canMessageCount++;

        g_canDataReceived = 1U;
    }
}


/*******************************************************************************
 * ADC READING AND VEHICLE SPEED CALCULATION
 ******************************************************************************/

void ADC_ReadPotentiometer(void)
{
    /*
     * Always fetch a fresh ADC result.
     */

    do
    {
        g_adcResult = IfxEvadc_Adc_getResult(&g_adcChannel);

    } while (g_adcResult.B.VF == 0U);

    /* Read raw ADC value */

    g_potValue = (uint16)g_adcResult.B.RESULT;

    /* Convert ADC value into voltage */

    g_potVoltage =
        ((float32)g_potValue * ADC_REFERENCE) /
        (float32)ADC_MAX_VALUE;

    /* Calculate integer percentage */

    g_potPercentage =
        ((uint32)g_potValue * 100U) /
        ADC_MAX_VALUE;

    /* Calculate floating-point percentage */

    g_potPercentageFloat =
        ((float32)g_potValue * 100.0f) /
        (float32)ADC_MAX_VALUE;

    /* Calculate integer vehicle speed */

    g_vehicleSpeedKmh =
        ((uint32)g_potValue * MAX_VEHICLE_SPEED_KMH) /
        ADC_MAX_VALUE;

    /* Calculate floating-point vehicle speed */

    g_vehicleSpeedKmhFloat =
        ((float32)g_potValue *
         (float32)MAX_VEHICLE_SPEED_KMH) /
        (float32)ADC_MAX_VALUE;
}


/*******************************************************************************
 * GPIO INITIALIZATION - LED1
 ******************************************************************************/

void GPIO_Init(void)
{
    /* Configure P00.5 as push-pull output */

    IfxPort_setPinModeOutput(
        LED1_PORT,
        LED1_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_OutputIdx_general);

    /* Active-low LED: HIGH means OFF */

    IfxPort_setPinState(
        LED1_PORT,
        LED1_PIN,
        IfxPort_State_high);
}


/*******************************************************************************
 * LED2 INITIALIZATION
 ******************************************************************************/

void LED2_Init(void)
{
    /* Configure P00.6 as push-pull output */

    IfxPort_setPinModeOutput(
        LED2_PORT,
        LED2_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_OutputIdx_general);

    /* Active-low LED: HIGH means OFF */

    IfxPort_setPinState(
        LED2_PORT,
        LED2_PIN,
        IfxPort_State_high);
}


/*******************************************************************************
 * SOFTWARE PWM INITIALIZATION
 ******************************************************************************/

void SoftwarePWM_Init(void)
{
    /* Calculate PWM period in STM ticks */

    g_pwmPeriodTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            PWM_PERIOD_MS);

    /* Initialize PWM timing reference */

    g_pwmStartTicks =
        IfxStm_getLower(BSP_DEFAULT_TIMER);

    g_pwmDutyCycle = 0.0f;

    g_pwmOnTicks = 0U;

    /* Initially switch LED1 OFF */

    IfxPort_setPinState(
        LED1_PORT,
        LED1_PIN,
        IfxPort_State_high);
}


/*******************************************************************************
 * SOFTWARE PWM DUTY-CYCLE UPDATE
 ******************************************************************************/

void SoftwarePWM_SetDutyCycle(float32 dutyCycle)
{
    /* Limit duty cycle to 0-100% */

    if (dutyCycle > 100.0f)
    {
        dutyCycle = 100.0f;
    }

    if (dutyCycle < 0.0f)
    {
        dutyCycle = 0.0f;
    }

    g_pwmDutyCycle = dutyCycle;

    /* Calculate ON duration in STM ticks */

    g_pwmOnTicks =
        (uint32)(
            ((float32)g_pwmPeriodTicks * dutyCycle) /
            100.0f);
}


/*******************************************************************************
 * SOFTWARE PWM EXECUTION
 *
 * Active-low LED:
 *   PWM ON  -> GPIO LOW
 *   PWM OFF -> GPIO HIGH
 ******************************************************************************/

void SoftwarePWM_RunForWindow(uint32 windowTicks)
{
    uint32 windowStart;

    uint32 currentTicks;

    uint32 elapsedTicks;

    uint32 pwmPhase;

    windowStart =
        IfxStm_getLower(BSP_DEFAULT_TIMER);

    while (1)
    {
        currentTicks =
            IfxStm_getLower(BSP_DEFAULT_TIMER);

        /* Check whether control window has elapsed */

        if ((uint32)(currentTicks - windowStart) >= windowTicks)
        {
            break;
        }

        /* Calculate position within PWM period */

        elapsedTicks =
            (uint32)(currentTicks - g_pwmStartTicks);

        pwmPhase =
            elapsedTicks % g_pwmPeriodTicks;

        /* Generate active-low PWM */

        if (g_pwmOnTicks == 0U)
        {
            /* 0% duty: LED OFF */

            IfxPort_setPinState(
                LED1_PORT,
                LED1_PIN,
                IfxPort_State_high);
        }
        else if (g_pwmOnTicks >= g_pwmPeriodTicks)
        {
            /* 100% duty: LED fully ON */

            IfxPort_setPinState(
                LED1_PORT,
                LED1_PIN,
                IfxPort_State_low);
        }
        else if (pwmPhase < g_pwmOnTicks)
        {
            /* PWM ON */

            IfxPort_setPinState(
                LED1_PORT,
                LED1_PIN,
                IfxPort_State_low);
        }
        else
        {
            /* PWM OFF */

            IfxPort_setPinState(
                LED1_PORT,
                LED1_PIN,
                IfxPort_State_high);
        }
    }
}


/*******************************************************************************
 * VEHICLE SPEED TO PWM CONVERSION
 ******************************************************************************/

void Cluster_UpdateSpeedIndicator(void)
{
    float32 dutyCycle;

    /* Convert 0-200 km/h into 0-100% duty cycle */

    dutyCycle =
        (g_vehicleSpeedKmhFloat * 100.0f) /
        (float32)MAX_VEHICLE_SPEED_KMH;

    SoftwarePWM_SetDutyCycle(dutyCycle);
}


/*******************************************************************************
 * WARNING CONDITION DETECTION
 ******************************************************************************/

void Cluster_UpdateWarnings(void)
{
    /*------------------------------------------------
     * 1. OVERSPEED WARNING
     *------------------------------------------------*/

    if (g_vehicleSpeedKmh >= OVERSPEED_LIMIT_KMH)
    {
        g_overspeedWarning = 1U;
    }
    else
    {
        g_overspeedWarning = 0U;
    }


    /*------------------------------------------------
     * 2. LOW FUEL AND HIGH COOLANT WARNINGS
     *------------------------------------------------*/

    if (g_canDataReceived == 1U)
    {
        /* Low fuel warning */

        if (g_fuelLevelPercent <= LOW_FUEL_LIMIT_PERCENT)
        {
            g_lowFuelWarning = 1U;
        }
        else
        {
            g_lowFuelWarning = 0U;
        }

        /* High coolant temperature warning */

        if (g_coolantTemperatureC >= HIGH_COOLANT_LIMIT_C)
        {
            g_highCoolantWarning = 1U;
        }
        else
        {
            g_highCoolantWarning = 0U;
        }
    }
    else
    {
        /* No CAN data received yet */

        g_lowFuelWarning = 0U;

        g_highCoolantWarning = 0U;
    }


    /*------------------------------------------------
     * 3. OVERALL WARNING STATUS
     *------------------------------------------------*/

    if ((g_overspeedWarning == 1U) ||
        (g_lowFuelWarning == 1U) ||
        (g_highCoolantWarning == 1U))
    {
        g_anyWarning = 1U;
    }
    else
    {
        g_anyWarning = 0U;
    }
}


/*******************************************************************************
 * LED2 PRIORITY-BASED WARNING INDICATOR
 *
 * Priority:
 *
 * 1. High coolant : Continuous ON
 * 2. Overspeed    : Fast flashing
 * 3. Low fuel     : Slow flashing
 * 4. Normal       : OFF
 ******************************************************************************/

void LED2_UpdateWarningIndicator(void)
{
    static uint32 previousMode = 0xFFFFFFFFU;

    static uint32 lastToggleTicks = 0U;

    uint32 currentTicks;

    uint32 intervalTicks;

    currentTicks =
        IfxStm_getLower(BSP_DEFAULT_TIMER);


    /*------------------------------------------------
     * SELECT HIGHEST-PRIORITY WARNING
     *------------------------------------------------*/

    if (g_highCoolantWarning == 1U)
    {
        g_warningMode = 3U;
    }
    else if (g_overspeedWarning == 1U)
    {
        g_warningMode = 2U;
    }
    else if (g_lowFuelWarning == 1U)
    {
        g_warningMode = 1U;
    }
    else
    {
        g_warningMode = 0U;
    }


    /*------------------------------------------------
     * RESET TIMING WHEN WARNING MODE CHANGES
     *------------------------------------------------*/

    if (g_warningMode != previousMode)
    {
        previousMode = g_warningMode;

        lastToggleTicks = currentTicks;

        if (g_warningMode == 0U)
        {
            g_led2State = 0U;
        }
        else
        {
            g_led2State = 1U;
        }
    }


    /*------------------------------------------------
     * NORMAL CONDITION: LED OFF
     *------------------------------------------------*/

    if (g_warningMode == 0U)
    {
        IfxPort_setPinState(
            LED2_PORT,
            LED2_PIN,
            IfxPort_State_high);
    }


    /*------------------------------------------------
     * HIGH COOLANT: CONTINUOUS LED ON
     *------------------------------------------------*/

    else if (g_warningMode == 3U)
    {
        g_led2State = 1U;

        IfxPort_setPinState(
            LED2_PORT,
            LED2_PIN,
            IfxPort_State_low);
    }


    /*------------------------------------------------
     * OVERSPEED OR LOW FUEL: FLASHING
     *------------------------------------------------*/

    else
    {
        /* Select flashing interval */

        if (g_warningMode == 2U)
        {
            /* Overspeed: 100 ms per half-cycle */

            intervalTicks =
                IfxStm_getTicksFromMilliseconds(
                    BSP_DEFAULT_TIMER,
                    FAST_FLASH_INTERVAL_MS);
        }
        else
        {
            /* Low fuel: 500 ms per half-cycle */

            intervalTicks =
                IfxStm_getTicksFromMilliseconds(
                    BSP_DEFAULT_TIMER,
                    SLOW_FLASH_INTERVAL_MS);
        }

        /* Check whether toggle interval has elapsed */

        if ((uint32)(currentTicks - lastToggleTicks) >= intervalTicks)
        {
            lastToggleTicks = currentTicks;

            g_led2State = !g_led2State;
        }

        /* Apply active-low LED output */

        if (g_led2State == 1U)
        {
            IfxPort_setPinState(
                LED2_PORT,
                LED2_PIN,
                IfxPort_State_low);
        }
        else
        {
            IfxPort_setPinState(
                LED2_PORT,
                LED2_PIN,
                IfxPort_State_high);
        }
    }
}


/*******************************************************************************
 * CPU0 MAIN
 ******************************************************************************/

void core0_main(void)
{
    uint32 controlWindowTicks;

    /* Enable interrupts */

    IfxCpu_enableInterrupts();

    /* Disable CPU watchdog */

    IfxScuWdt_disableCpuWatchdog(
        IfxScuWdt_getCpuWatchdogPassword());

    /* Disable safety watchdog */

    IfxScuWdt_disableSafetyWatchdog(
        IfxScuWdt_getSafetyWatchdogPassword());


    /*------------------------------------------------
     * CPU0 AND CPU1 SYNCHRONIZATION
     *------------------------------------------------*/

    IfxCpu_emitEvent(&cpuSyncEvent);

    IfxCpu_waitEvent(&cpuSyncEvent, 1);


    /*------------------------------------------------
     * INITIALIZE ADC
     *------------------------------------------------*/

    ADC_Init();


    /*------------------------------------------------
     * INITIALIZE LED GPIO
     *------------------------------------------------*/

    GPIO_Init();

    LED2_Init();


    /*------------------------------------------------
     * INITIALIZE SOFTWARE PWM
     *------------------------------------------------*/

    SoftwarePWM_Init();


    /*------------------------------------------------
     * CALCULATE CONTROL WINDOW
     *------------------------------------------------*/

    controlWindowTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            CONTROL_UPDATE_MS);


    /*------------------------------------------------
     * INITIALIZE CAN
     *------------------------------------------------*/

    CAN_Init();


    /*------------------------------------------------
     * CONTINUOUS OPERATION
     *------------------------------------------------*/

    while (1)
    {
        /* Read potentiometer and calculate speed */

        ADC_ReadPotentiometer();


        /* Update LED1 speed brightness */

        Cluster_UpdateSpeedIndicator();


        /* Read CAN engine RPM, fuel and coolant */

        CAN_ReadInstrumentData();


        /* Evaluate all warning conditions */

        Cluster_UpdateWarnings();


        /* Update LED2 warning indication */

        LED2_UpdateWarningIndicator();


        /* Generate LED1 software PWM */

        SoftwarePWM_RunForWindow(controlWindowTicks);
    }
}
