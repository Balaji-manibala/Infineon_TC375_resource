
/*******************************************************************************
 * Experiment : Ex8 - Automotive Instrument Cluster Simulation using AURIX TC375
 *
 * Part 1 : ADC Vehicle Speed Input
 * Part 2 : Software PWM Speed Indication
 * Part 3 : CAN Based Engine RPM, Fuel and Coolant Input
 * Part 4 : CAN/ADC Based Warning System
 * Part 5 : CAN Feedback Transmission and Instrument Cluster Monitoring
 *
 * Hardware:
 *   LED1              : P00.5 (Active LOW)
 *   LED2              : P00.6 (Active LOW)
 *   Potentiometer R32 : EVADC Group 0, Channel 0
 *   CAN0 TX           : P20.8
 *   CAN0 RX           : P20.7
 *   CAN Transceiver   : P20.6 (LOW = Normal operation)
 *
 * CAN:
 *   0x321 : Receive engine RPM, fuel and coolant
 *   0x322 : Transmit potentiometer voltage, speed and ADC raw value
 *   0x323 : Transmit engine RPM, fuel and coolant
 *   0x324 : Transmit LED and warning feedback
 *
 * CAN baud rate : 500 kbps
 * CAN frame     : Standard, DLC 8
 * Feedback rate : 100 ms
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

/* CPU synchronization */
IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0U;

/* ADC configuration */
#define ADC_GROUP                   IfxEvadc_GroupId_0
#define ADC_CHANNEL                 IfxEvadc_ChannelId_0
#define ADC_RESULT                  IfxEvadc_ChannelResult_0
#define ADC_MAX_VALUE               4095U
#define ADC_REFERENCE               3.3f
#define MAX_VEHICLE_SPEED_KMH       200U

/* Software PWM configuration */
#define PWM_PERIOD_MS               5U
#define CONTROL_UPDATE_MS           10U
#define LED1_PORT                   &MODULE_P00
#define LED1_PIN                    5U

/* CAN configuration */
#define CAN_RECEIVE_ID              0x321U
#define CAN_SPEED_TX_ID             0x322U
#define CAN_ENGINE_TX_ID            0x323U
#define CAN_WARNING_TX_ID           0x324U

#define CAN_RX_BUFFER               0U
#define CAN_BAUDRATE                500000U
#define CAN_TX_INTERVAL_MS          100U

#define CAN_TX_BUFFER_SPEED         0U
#define CAN_TX_BUFFER_ENGINE        1U
#define CAN_TX_BUFFER_WARNING       2U

#define CAN_TX_BUFFER_COUNT         3U

/* Warning thresholds */
#define OVERSPEED_LIMIT_KMH         120U
#define LOW_FUEL_LIMIT_PERCENT      15U
#define HIGH_COOLANT_LIMIT_C        110U

/* LED2 configuration */
#define LED2_PORT                   &MODULE_P00
#define LED2_PIN                    6U
#define FAST_FLASH_INTERVAL_MS      100U
#define SLOW_FLASH_INTERVAL_MS      500U

/* ADC driver objects */
IfxEvadc_Adc         g_evadc;
IfxEvadc_Adc_Group   g_adcGroup;
IfxEvadc_Adc_Channel g_adcChannel;
volatile Ifx_EVADC_G_RES g_adcResult;

/* ADC measurement variables */
volatile uint16  g_potValue = 0U;
volatile float32 g_potVoltage = 0.0f;
volatile uint32  g_potPercentage = 0U;
volatile float32 g_potPercentageFloat = 0.0f;
volatile uint32  g_vehicleSpeedKmh = 0U;
volatile float32 g_vehicleSpeedKmhFloat = 0.0f;

/* CAN module objects */
typedef struct
{
    IfxCan_Can_Config       canConfig;
    IfxCan_Can              canModule;
    IfxCan_Can_Node         canNode;
    IfxCan_Can_NodeConfig   canNodeConfig;
    IfxCan_Filter           canFilter;
} CanModule;

CanModule g_can;

/* CAN receive message */
IfxCan_Message g_rxMsg;
uint32 g_rxData[2] = {0U, 0U};

/* CAN transmit message and data */
IfxCan_Message g_txMsg;

/* CAN pins */
const IfxCan_Can_Pins g_canPins =
{
    &IfxCan_TXD00_P20_8_OUT,
    IfxPort_OutputMode_pushPull,
    &IfxCan_RXD00B_P20_7_IN,
    IfxPort_InputMode_pullUp,
    IfxPort_PadDriver_cmosAutomotiveSpeed1
};

/* CAN received instrument values */
volatile uint32 g_engineRPM = 0U;
volatile uint32 g_fuelLevelPercent = 0U;
volatile uint32 g_coolantTemperatureC = 0U;
volatile uint32 g_canMessageCount = 0U;
volatile uint32 g_canDataReceived = 0U;

/* CAN transmission monitoring */
volatile uint32 g_canTx322Count = 0U;
volatile uint32 g_canTx323Count = 0U;
volatile uint32 g_canTx324Count = 0U;
volatile uint32 g_canTxBusyCount = 0U;

/* CAN feedback monitoring values */
volatile uint32 g_canPotVoltage_mV = 0U;
volatile uint32 g_canSpeedValue = 0U;
volatile uint32 g_canADCValue = 0U;
volatile uint32 g_canLED1Duty = 0U;
volatile uint32 g_canLED1Status = 0U;
volatile uint32 g_canLED2Status = 0U;
volatile uint32 g_canWarningFlags = 0U;

/* Software PWM variables */
volatile float32 g_pwmDutyCycle = 0.0f;
volatile uint32 g_pwmPeriodTicks = 0U;
volatile uint32 g_pwmOnTicks = 0U;
volatile uint32 g_pwmStartTicks = 0U;

/* Warning system variables */
volatile uint32 g_overspeedWarning = 0U;
volatile uint32 g_lowFuelWarning = 0U;
volatile uint32 g_highCoolantWarning = 0U;
volatile uint32 g_anyWarning = 0U;

/*
 * Warning mode:
 * 0 = No warning
 * 1 = Low fuel
 * 2 = Overspeed
 * 3 = High coolant
 */
volatile uint32 g_warningMode = 0U;
volatile uint32 g_led2State = 0U;


/*******************************************************************************
 * ADC INITIALIZATION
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

void ADC_Init(void)
{
    ADC_InitModule();
    ADC_InitGroup();
    ADC_InitChannel();
    ADC_StartConversion();
}


/*******************************************************************************
 * CAN INITIALIZATION
 *
 * CAN Node 0 is configured for both transmission and reception.
 * Three dedicated TX buffers are allocated:
 *   Buffer 0 -> CAN ID 0x322
 *   Buffer 1 -> CAN ID 0x323
 *   Buffer 2 -> CAN ID 0x324
 *
 * The existing RX buffer 0 and filter for CAN ID 0x321 are retained.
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

    /* Initialize CAN module */
    IfxCan_Can_initModuleConfig(
        &g_can.canConfig,
        &MODULE_CAN0);

    IfxCan_Can_initModule(
        &g_can.canModule,
        &g_can.canConfig);

    /* Initialize CAN Node configuration */
    IfxCan_Can_initNodeConfig(
        &g_can.canNodeConfig,
        &g_can.canModule);

    g_can.canNodeConfig.nodeId = IfxCan_NodeId_0;
    g_can.canNodeConfig.baudRate.baudrate = CAN_BAUDRATE;

    /* Enable both CAN transmission and reception */
    g_can.canNodeConfig.frame.type =
        IfxCan_FrameType_transmitAndReceive;

    g_can.canNodeConfig.frame.mode =
        IfxCan_FrameMode_standard;

    g_can.canNodeConfig.pins = &g_canPins;

    /* Configure dedicated TX buffers */
    g_can.canNodeConfig.txConfig.txMode =
        IfxCan_TxMode_dedicatedBuffers;

    g_can.canNodeConfig.txConfig.dedicatedTxBuffersNumber =
        CAN_TX_BUFFER_COUNT;

    g_can.canNodeConfig.txConfig.txBufferDataFieldSize =
        IfxCan_DataFieldSize_8;

    /* Configure dedicated RX buffer */
    g_can.canNodeConfig.rxConfig.rxMode =
        IfxCan_RxMode_dedicatedBuffers;

    g_can.canNodeConfig.rxConfig.rxBufferDataFieldSize =
        IfxCan_DataFieldSize_8;

    /* Configure standard CAN message filtering */
    g_can.canNodeConfig.filterConfig.messageIdLength =
        IfxCan_MessageIdLength_standard;

    g_can.canNodeConfig.filterConfig.standardListSize = 1U;

    /* Reject all nonmatching received frames */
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

    /* Accept only incoming CAN ID 0x321 */
    g_can.canFilter.id1 = CAN_RECEIVE_ID;
    g_can.canFilter.id2 = CAN_RECEIVE_ID;

    /* Store received message in RX buffer 0 */
    g_can.canFilter.rxBufferOffset =
        IfxCan_RxBufferId_0;

    IfxCan_Can_setStandardFilter(
        &g_can.canNode,
        &g_can.canFilter);
}


/*******************************************************************************
 * CAN MESSAGE RECEPTION
 *
 * CAN ID 0x321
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

    if (IfxCan_Can_isNewDataReceived(
            &g_can.canNode,
            (IfxCan_RxBufferId)CAN_RX_BUFFER))
    {
        IfxCan_Can_readMessage(
            &g_can.canNode,
            &g_rxMsg,
            g_rxData);

        dataByte0 = (uint8)(g_rxData[0] & 0xFFU);
        dataByte1 = (uint8)((g_rxData[0] >> 8U) & 0xFFU);
        dataByte2 = (uint8)((g_rxData[0] >> 16U) & 0xFFU);
        dataByte3 = (uint8)((g_rxData[0] >> 24U) & 0xFFU);

        g_engineRPM =
            (uint32)dataByte0 |
            ((uint32)dataByte1 << 8U);

        g_fuelLevelPercent = (uint32)dataByte2;
        g_coolantTemperatureC = (uint32)dataByte3;

        g_canMessageCount++;
        g_canDataReceived = 1U;
    }
}


/*******************************************************************************
 * ADC READING AND VEHICLE SPEED CALCULATION
 ******************************************************************************/

void ADC_ReadPotentiometer(void)
{
    /* Wait for a fresh ADC result */
    do
    {
        g_adcResult = IfxEvadc_Adc_getResult(&g_adcChannel);
    }
    while (g_adcResult.B.VF == 0U);

    /* Raw ADC value */
    g_potValue = (uint16)g_adcResult.B.RESULT;

    /* Convert ADC value into voltage */
    g_potVoltage =
        ((float32)g_potValue * ADC_REFERENCE) /
        (float32)ADC_MAX_VALUE;

    /* Integer percentage */
    g_potPercentage =
        ((uint32)g_potValue * 100U) /
        ADC_MAX_VALUE;

    /* Floating-point percentage */
    g_potPercentageFloat =
        ((float32)g_potValue * 100.0f) /
        (float32)ADC_MAX_VALUE;

    /* Integer vehicle speed */
    g_vehicleSpeedKmh =
        ((uint32)g_potValue * MAX_VEHICLE_SPEED_KMH) /
        ADC_MAX_VALUE;

    /* Floating-point vehicle speed */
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
    g_pwmPeriodTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            PWM_PERIOD_MS);

    g_pwmStartTicks =
        IfxStm_getLower(BSP_DEFAULT_TIMER);

    g_pwmDutyCycle = 0.0f;
    g_pwmOnTicks = 0U;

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
    if (dutyCycle > 100.0f)
    {
        dutyCycle = 100.0f;
    }

    if (dutyCycle < 0.0f)
    {
        dutyCycle = 0.0f;
    }

    g_pwmDutyCycle = dutyCycle;

    g_pwmOnTicks =
        (uint32)(
            ((float32)g_pwmPeriodTicks * dutyCycle) /
            100.0f);
}


/*******************************************************************************
 * SOFTWARE PWM EXECUTION
 *
 * Active-low LED:
 * PWM ON  -> GPIO LOW
 * PWM OFF -> GPIO HIGH
 ******************************************************************************/

void SoftwarePWM_RunForWindow(uint32 windowTicks)
{
    uint32 windowStart;
    uint32 currentTicks;
    uint32 elapsedTicks;
    uint32 pwmPhase;

    windowStart = IfxStm_getLower(BSP_DEFAULT_TIMER);

    while (1)
    {
        currentTicks = IfxStm_getLower(BSP_DEFAULT_TIMER);

        if ((uint32)(currentTicks - windowStart) >= windowTicks)
        {
            break;
        }

        elapsedTicks =
            (uint32)(currentTicks - g_pwmStartTicks);

        pwmPhase = elapsedTicks % g_pwmPeriodTicks;

        if (g_pwmOnTicks == 0U)
        {
            IfxPort_setPinState(
                LED1_PORT,
                LED1_PIN,
                IfxPort_State_high);
        }
        else if (g_pwmOnTicks >= g_pwmPeriodTicks)
        {
            IfxPort_setPinState(
                LED1_PORT,
                LED1_PIN,
                IfxPort_State_low);
        }
        else if (pwmPhase < g_pwmOnTicks)
        {
            IfxPort_setPinState(
                LED1_PORT,
                LED1_PIN,
                IfxPort_State_low);
        }
        else
        {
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
    /* Overspeed warning */
    if (g_vehicleSpeedKmh >= OVERSPEED_LIMIT_KMH)
    {
        g_overspeedWarning = 1U;
    }
    else
    {
        g_overspeedWarning = 0U;
    }

    /* Fuel and coolant warnings */
    if (g_canDataReceived == 1U)
    {
        if (g_fuelLevelPercent <= LOW_FUEL_LIMIT_PERCENT)
        {
            g_lowFuelWarning = 1U;
        }
        else
        {
            g_lowFuelWarning = 0U;
        }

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
        g_lowFuelWarning = 0U;
        g_highCoolantWarning = 0U;
    }

    /* Overall warning status */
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

    currentTicks = IfxStm_getLower(BSP_DEFAULT_TIMER);

    /* Select highest-priority warning */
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

    /* Reset timing when warning mode changes */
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

    /* No warning: LED OFF */
    if (g_warningMode == 0U)
    {
        g_led2State = 0U;

        IfxPort_setPinState(
            LED2_PORT,
            LED2_PIN,
            IfxPort_State_high);
    }
    /* High coolant: continuous ON */
    else if (g_warningMode == 3U)
    {
        g_led2State = 1U;

        IfxPort_setPinState(
            LED2_PORT,
            LED2_PIN,
            IfxPort_State_low);
    }
    /* Overspeed or low fuel: flashing */
    else
    {
        if (g_warningMode == 2U)
        {
            intervalTicks =
                IfxStm_getTicksFromMilliseconds(
                    BSP_DEFAULT_TIMER,
                    FAST_FLASH_INTERVAL_MS);
        }
        else
        {
            intervalTicks =
                IfxStm_getTicksFromMilliseconds(
                    BSP_DEFAULT_TIMER,
                    SLOW_FLASH_INTERVAL_MS);
        }

        if ((uint32)(currentTicks - lastToggleTicks) >= intervalTicks)
        {
            lastToggleTicks = currentTicks;
            g_led2State = !g_led2State;
        }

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
 * CAN TRANSMISSION HELPER
 *
 * Packs eight bytes into two 32-bit words.
 * The CAN controller transmits the data bytes in little-endian order.
 ******************************************************************************/

IfxCan_Status CAN_SendFeedbackFrame(
    uint32 messageId,
    uint8 bufferNumber,
    const uint8 payload[8])
{
    uint32 txData[2];
    IfxCan_Status txStatus;

    txData[0] =
        ((uint32)payload[0]) |
        ((uint32)payload[1] << 8U) |
        ((uint32)payload[2] << 16U) |
        ((uint32)payload[3] << 24U);

    txData[1] =
        ((uint32)payload[4]) |
        ((uint32)payload[5] << 8U) |
        ((uint32)payload[6] << 16U) |
        ((uint32)payload[7] << 24U);

    /* Initialize CAN transmit message */
    IfxCan_Can_initMessage(&g_txMsg);

    g_txMsg.messageId = messageId;
    g_txMsg.messageIdLength = IfxCan_MessageIdLength_standard;
    g_txMsg.dataLengthCode = IfxCan_DataLengthCode_8;
    g_txMsg.frameMode = IfxCan_FrameMode_standard;
    g_txMsg.bufferNumber = bufferNumber;

    /* Request transmission */
    txStatus = IfxCan_Can_sendMessage(
        &g_can.canNode,
        &g_txMsg,
        txData);

    if (txStatus == IfxCan_Status_notSentBusy)
    {
        g_canTxBusyCount++;
    }

    return txStatus;
}


/*******************************************************************************
 * CAN ID 0x322 - SPEED FEEDBACK
 *
 * Byte 0-1 : Potentiometer voltage in mV (Little Endian)
 * Byte 2-3 : Vehicle speed in km/h (Little Endian)
 * Byte 4-5 : Raw ADC value (Little Endian)
 * Byte 6-7 : Reserved
 ******************************************************************************/

void CAN_TransmitSpeedFeedback(void)
{
    uint8 payload[8] = {0U};
    uint16 voltageMilliVolts;
    uint16 vehicleSpeed;
    uint16 adcValue;
    IfxCan_Status txStatus;

    /* Convert potentiometer voltage to millivolts */
    voltageMilliVolts =
        (uint16)(
            (((uint32)g_potValue * 3300U) +
             (ADC_MAX_VALUE / 2U)) /
            ADC_MAX_VALUE);

    vehicleSpeed = (uint16)g_vehicleSpeedKmh;
    adcValue = (uint16)g_potValue;

    /* Prepare payload */
    payload[0] = (uint8)(voltageMilliVolts & 0xFFU);
    payload[1] = (uint8)((voltageMilliVolts >> 8U) & 0xFFU);

    payload[2] = (uint8)(vehicleSpeed & 0xFFU);
    payload[3] = (uint8)((vehicleSpeed >> 8U) & 0xFFU);

    payload[4] = (uint8)(adcValue & 0xFFU);
    payload[5] = (uint8)((adcValue >> 8U) & 0xFFU);

    /* Reserved bytes */
    payload[6] = 0U;
    payload[7] = 0U;

    /* Monitoring variables */
    g_canPotVoltage_mV = voltageMilliVolts;
    g_canSpeedValue = vehicleSpeed;
    g_canADCValue = adcValue;

    txStatus = CAN_SendFeedbackFrame(
        CAN_SPEED_TX_ID,
        CAN_TX_BUFFER_SPEED,
        payload);

    if (txStatus == IfxCan_Status_ok)
    {
        g_canTx322Count++;
    }
}


/*******************************************************************************
 * CAN ID 0x323 - ENGINE AND SENSOR FEEDBACK
 *
 * Byte 0-1 : Engine RPM (Little Endian)
 * Byte 2   : Fuel level (%)
 * Byte 3   : Coolant temperature (degrees Celsius)
 * Byte 4   : CAN data received status
 * Byte 5   : Reserved
 * Byte 6-7 : CAN received message count (Little Endian)
 ******************************************************************************/

void CAN_TransmitEngineFeedback(void)
{
    uint8 payload[8] = {0U};
    uint16 engineRPM;
    uint16 messageCount;
    IfxCan_Status txStatus;

    engineRPM = (uint16)g_engineRPM;
    messageCount = (uint16)g_canMessageCount;

    payload[0] = (uint8)(engineRPM & 0xFFU);
    payload[1] = (uint8)((engineRPM >> 8U) & 0xFFU);

    payload[2] = (uint8)g_fuelLevelPercent;
    payload[3] = (uint8)g_coolantTemperatureC;

    payload[4] = (uint8)g_canDataReceived;
    payload[5] = 0U;

    payload[6] = (uint8)(messageCount & 0xFFU);
    payload[7] = (uint8)((messageCount >> 8U) & 0xFFU);

    txStatus = CAN_SendFeedbackFrame(
        CAN_ENGINE_TX_ID,
        CAN_TX_BUFFER_ENGINE,
        payload);

    if (txStatus == IfxCan_Status_ok)
    {
        g_canTx323Count++;
    }
}


/*******************************************************************************
 * CAN ID 0x324 - INDICATOR AND WARNING FEEDBACK
 *
 * Byte 0 : LED1 PWM duty cycle (0-100%)
 * Byte 1 : LED1 logical status (0=Inactive, 1=Active)
 * Byte 2 : LED2 logical status (0=OFF, 1=ON)
 * Byte 3 : Warning flags
 *          Bit 0 = Overspeed
 *          Bit 1 = Low fuel
 *          Bit 2 = High coolant
 * Byte 4 : Warning priority mode
 *          0 = No warning
 *          1 = Low fuel
 *          2 = Overspeed
 *          3 = High coolant
 * Byte 5-7 : Reserved
 ******************************************************************************/

void CAN_TransmitWarningFeedback(void)
{
    uint8 payload[8] = {0U};
    uint8 dutyCycle;
    uint8 warningFlags = 0U;
    IfxCan_Status txStatus;

    /* Convert PWM duty cycle to integer percentage */
    dutyCycle = (uint8)(g_pwmDutyCycle + 0.5f);

    if (dutyCycle > 100U)
    {
        dutyCycle = 100U;
    }

    /* LED1 logical status */
    if (g_pwmDutyCycle > 0.0f)
    {
        payload[1] = 1U;
    }
    else
    {
        payload[1] = 0U;
    }

    /* LED2 logical status */
    payload[2] = (uint8)g_led2State;

    /* Warning flags */
    if (g_overspeedWarning == 1U)
    {
        warningFlags |= (1U << 0U);
    }

    if (g_lowFuelWarning == 1U)
    {
        warningFlags |= (1U << 1U);
    }

    if (g_highCoolantWarning == 1U)
    {
        warningFlags |= (1U << 2U);
    }

    payload[0] = dutyCycle;
    payload[3] = warningFlags;
    payload[4] = (uint8)g_warningMode;

    /* Reserved bytes */
    payload[5] = 0U;
    payload[6] = 0U;
    payload[7] = 0U;

    /* Monitoring variables */
    g_canLED1Duty = dutyCycle;
    g_canLED1Status = payload[1];
    g_canLED2Status = payload[2];
    g_canWarningFlags = warningFlags;

    txStatus = CAN_SendFeedbackFrame(
        CAN_WARNING_TX_ID,
        CAN_TX_BUFFER_WARNING,
        payload);

    if (txStatus == IfxCan_Status_ok)
    {
        g_canTx324Count++;
    }
}


/*******************************************************************************
 * PERIODIC CAN FEEDBACK TRANSMISSION
 *
 * All three feedback frames are transmitted every 100 ms.
 ******************************************************************************/

void CAN_TransmitFeedback(void)
{
    static uint32 lastTransmissionTicks = 0U;
    static uint8 timerInitialized = 0U;

    uint32 currentTicks;
    uint32 transmissionIntervalTicks;

    currentTicks = IfxStm_getLower(BSP_DEFAULT_TIMER);

    transmissionIntervalTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            CAN_TX_INTERVAL_MS);

    if (timerInitialized == 0U)
    {
        lastTransmissionTicks = currentTicks;
        timerInitialized = 1U;
    }

    if ((uint32)(currentTicks - lastTransmissionTicks) >=
        transmissionIntervalTicks)
    {
        lastTransmissionTicks = currentTicks;

        /* CAN ID 0x322 */
        CAN_TransmitSpeedFeedback();

        /* CAN ID 0x323 */
        CAN_TransmitEngineFeedback();

        /* CAN ID 0x324 */
        CAN_TransmitWarningFeedback();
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

    /* CPU0 and CPU1 synchronization */
    IfxCpu_emitEvent(&cpuSyncEvent);
    IfxCpu_waitEvent(&cpuSyncEvent, 1);

    /* Initialize ADC */
    ADC_Init();

    /* Initialize LED GPIO */
    GPIO_Init();
    LED2_Init();

    /* Initialize software PWM */
    SoftwarePWM_Init();

    /* Calculate control window */
    controlWindowTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            CONTROL_UPDATE_MS);

    /* Initialize CAN */
    CAN_Init();

    /* Continuous operation */
    while (1)
    {
        /* Read potentiometer and calculate speed */
        ADC_ReadPotentiometer();

        /* Update LED1 speed brightness */
        Cluster_UpdateSpeedIndicator();

        /* Read CAN engine RPM, fuel and coolant */
        CAN_ReadInstrumentData();

        /* Evaluate warning conditions */
        Cluster_UpdateWarnings();

        /* Update LED2 warning indication */
        LED2_UpdateWarningIndicator();

        /* Transmit periodic CAN feedback */
        CAN_TransmitFeedback();

        /* Generate LED1 software PWM */
        SoftwarePWM_RunForWindow(controlWindowTicks);
    }
}
