
/*
 * Experiment 9:
 * CAN Based Warning System using Infineon AURIX TC375
 *
 * CAN0:
 *   TX  : P20.8
 *   RX  : P20.7
 *   STB : P20.6 (LOW = normal operation)
 *   Baud rate: 500 kbps
 *
 * Incoming CAN:
 *   ID 0x401, DLC 8
 *   Byte 0-1: Vehicle speed (km/h), little-endian
 *   Byte 2-3: Engine RPM, little-endian
 *   Byte 4  : Fuel level (%)
 *   Byte 5  : Coolant temperature (deg C)
 *   Byte 6-7: Reserved
 *
 * Outgoing CAN:
 *   ID 0x402, DLC 8
 *   Byte 0  : Warning flags
 *   Byte 1  : Warning mode
 *   Byte 2  : Vehicle speed (saturated to 255)
 *   Byte 3-4: Engine RPM, little-endian
 *   Byte 5  : Fuel level (%)
 *   Byte 6  : Coolant temperature (deg C)
 *   Byte 7  : Transmission counter
 *
 * Warning thresholds:
 *   Vehicle speed >= 120 km/h
 *   Engine RPM >= 6000
 *   Fuel level <= 15%
 *   Coolant temperature >= 110 deg C
 *
 * LED1 P00.5: Fast flash for overspeed or engine overspeed.
 * LED2 P00.6: Coolant warning ON; otherwise slow flash for low fuel.
 *
 * Both LEDs are active-low.
 * No GTM peripheral is used.
 */

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxPort.h"
#include "IfxStm.h"
#include "Bsp.h"
#include "IfxCan_Can.h"
#include "IfxCan_PinMap.h"

/* CPU synchronization */
IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0U;

/* -------------------- Configuration -------------------- */

#define CAN_RX_ID                   0x401U
#define CAN_TX_ID                   0x402U

#define CAN_RX_BUFFER               0U
#define CAN_TX_BUFFER               0U

#define CAN_BITRATE                 500000U

#define LED1_PORT                   (&MODULE_P00)
#define LED1_PIN                    5U

#define LED2_PORT                   (&MODULE_P00)
#define LED2_PIN                    6U

#define OVERSPEED_LIMIT_KMH         120U
#define ENGINE_RPM_LIMIT            6000U
#define LOW_FUEL_LIMIT_PERCENT      15U
#define HIGH_COOLANT_LIMIT_C        110U

#define LED1_FLASH_INTERVAL_MS      100U
#define LED2_FLASH_INTERVAL_MS      500U

#define CAN_TX_INTERVAL_MS          100U

/* Warning flag bit definitions */
#define WARNING_FLAG_OVERSPEED      (1U << 0U)
#define WARNING_FLAG_ENGINE_RPM     (1U << 1U)
#define WARNING_FLAG_LOW_FUEL       (1U << 2U)
#define WARNING_FLAG_HIGH_COOLANT   (1U << 3U)
#define WARNING_FLAG_ANY            (1U << 4U)

/* Warning mode definitions */
#define WARNING_MODE_NONE           0U
#define WARNING_MODE_LOW_FUEL       1U
#define WARNING_MODE_OVERSPEED     2U
#define WARNING_MODE_ENGINE_RPM     3U
#define WARNING_MODE_HIGH_COOLANT   4U

/* -------------------- CAN structure -------------------- */

typedef struct
{
    IfxCan_Can_Config       canConfig;
    IfxCan_Can              canModule;
    IfxCan_Can_Node         canNode;
    IfxCan_Can_NodeConfig   canNodeConfig;
    IfxCan_Filter           canFilter;
} CanModule;

static CanModule g_can;

static const IfxCan_Can_Pins g_canPins =
{
    &IfxCan_TXD00_P20_8_OUT,
    IfxPort_OutputMode_pushPull,
    &IfxCan_RXD00B_P20_7_IN,
    IfxPort_InputMode_pullUp,
    IfxPort_PadDriver_cmosAutomotiveSpeed1
};

static IfxCan_Message g_rxMsg;
static IfxCan_Message g_txMsg;

static uint32 g_rxData[2] = {0U, 0U};
static uint32 g_txData[2] = {0U, 0U};

/* -------------------- Vehicle data -------------------- */

/* Values received from CAN ID 0x401 */
volatile uint32 g_vehicleSpeedKmh = 0U;
volatile uint32 g_engineRPM = 0U;
volatile uint32 g_fuelLevelPercent = 100U;
volatile uint32 g_coolantTemperatureC = 0U;

volatile uint32 g_canDataReceived = 0U;
volatile uint32 g_canRxMessageCount = 0U;

/* -------------------- Warning status -------------------- */

volatile uint32 g_overspeedWarning = 0U;
volatile uint32 g_engineRPMWarning = 0U;
volatile uint32 g_lowFuelWarning = 0U;
volatile uint32 g_highCoolantWarning = 0U;
volatile uint32 g_anyWarning = 0U;

volatile uint32 g_warningFlags = 0U;
volatile uint32 g_warningMode = WARNING_MODE_NONE;

/* Logical LED status: 1 = ON, 0 = OFF */
volatile uint32 g_led1State = 0U;
volatile uint32 g_led2State = 0U;

/* -------------------- CAN transmission status -------------------- */

volatile uint32 g_canTxMessageCount = 0U;
volatile uint32 g_canTxBusyCount = 0U;
volatile uint32 g_canTxErrorCount = 0U;
volatile uint8  g_canTxCounter = 0U;

/* -------------------- Timer variables -------------------- */

static uint32 g_led1LastToggleTicks = 0U;
static uint32 g_led2LastToggleTicks = 0U;
static uint32 g_canTxLastTicks = 0U;

static uint32 g_led1IntervalTicks = 0U;
static uint32 g_led2IntervalTicks = 0U;
static uint32 g_canTxIntervalTicks = 0U;

/* =========================================================
 * GPIO INITIALIZATION
 * ========================================================= */

void GPIO_Init(void)
{
    IfxPort_setPinModeOutput(
        LED1_PORT,
        LED1_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_OutputIdx_general
    );

    IfxPort_setPinModeOutput(
        LED2_PORT,
        LED2_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_OutputIdx_general
    );

    /* Active-low LEDs: HIGH means OFF */
    IfxPort_setPinState(LED1_PORT, LED1_PIN, IfxPort_State_high);
    IfxPort_setPinState(LED2_PORT, LED2_PIN, IfxPort_State_high);
}

/* =========================================================
 * CAN INITIALIZATION
 * ========================================================= */

void CAN_Init(void)
{
    /* Enable normal operation of the CAN transceiver */
    IfxPort_setPinMode(
        &MODULE_P20,
        6,
        IfxPort_OutputMode_pushPull
    );

    IfxPort_setPinState(
        &MODULE_P20,
        6,
        IfxPort_State_low
    );

    /* Initialize CAN module */
    IfxCan_Can_initModuleConfig(
        &g_can.canConfig,
        &MODULE_CAN0
    );

    IfxCan_Can_initModule(
        &g_can.canModule,
        &g_can.canConfig
    );

    /* Load default node configuration */
    IfxCan_Can_initNodeConfig(
        &g_can.canNodeConfig,
        &g_can.canModule
    );

    g_can.canNodeConfig.nodeId = IfxCan_NodeId_0;

    /* Same CAN node handles reception and transmission */
    g_can.canNodeConfig.frame.type =
        IfxCan_FrameType_transmitAndReceive;

    g_can.canNodeConfig.frame.mode =
        IfxCan_FrameMode_standard;

    g_can.canNodeConfig.baudRate.baudrate = CAN_BITRATE;

    g_can.canNodeConfig.pins = &g_canPins;

    /* One dedicated TX buffer */
    g_can.canNodeConfig.txConfig.txMode =
        IfxCan_TxMode_dedicatedBuffers;

    g_can.canNodeConfig.txConfig.dedicatedTxBuffersNumber = 1U;

    g_can.canNodeConfig.txConfig.txBufferDataFieldSize =
        IfxCan_DataFieldSize_8;

    /* Dedicated RX buffer configuration */
    g_can.canNodeConfig.rxConfig.rxMode =
        IfxCan_RxMode_dedicatedBuffers;

    g_can.canNodeConfig.rxConfig.rxBufferDataFieldSize =
        IfxCan_DataFieldSize_8;

    /* One standard CAN filter */
    g_can.canNodeConfig.filterConfig.messageIdLength =
        IfxCan_MessageIdLength_standard;

    g_can.canNodeConfig.filterConfig.standardListSize = 1U;

    g_can.canNodeConfig.filterConfig.standardFilterForNonMatchingFrames =
        IfxCan_NonMatchingFrame_reject;

    /* Initialize CAN node */
    IfxCan_Can_initNode(
        &g_can.canNode,
        &g_can.canNodeConfig
    );

    /* Configure standard filter for CAN ID 0x401 */
    g_can.canFilter.number = 0U;

    g_can.canFilter.elementConfiguration =
        IfxCan_FilterElementConfiguration_storeInRxBuffer;

    g_can.canFilter.type = IfxCan_FilterType_range;

    g_can.canFilter.id1 = CAN_RX_ID;
    g_can.canFilter.id2 = CAN_RX_ID;

    g_can.canFilter.rxBufferOffset =
        (IfxCan_RxBufferId)CAN_RX_BUFFER;

    //g_can.canFilter.txTimeStampEnabled = FALSE;

    IfxCan_Can_setStandardFilter(
        &g_can.canNode,
        &g_can.canFilter
    );

    /* Prepare message structures */
    IfxCan_Can_initMessage(&g_rxMsg);
    IfxCan_Can_initMessage(&g_txMsg);
}

/* =========================================================
 * CAN RECEPTION
 * ========================================================= */

void CAN_ReadVehicleData(void)
{
    uint8 byte0;
    uint8 byte1;
    uint8 byte2;
    uint8 byte3;
    uint8 byte4;
    uint8 byte5;

    if (IfxCan_Can_isNewDataReceived(
            &g_can.canNode,
            (IfxCan_RxBufferId)CAN_RX_BUFFER))
    {
        IfxCan_Can_readMessage(
            &g_can.canNode,
            &g_rxMsg,
            g_rxData
        );

        if (g_rxMsg.messageId == CAN_RX_ID)
        {
            byte0 = (uint8)(g_rxData[0] & 0xFFU);
            byte1 = (uint8)((g_rxData[0] >> 8U) & 0xFFU);

            byte2 = (uint8)((g_rxData[0] >> 16U) & 0xFFU);
            byte3 = (uint8)((g_rxData[0] >> 24U) & 0xFFU);

            byte4 = (uint8)(g_rxData[1] & 0xFFU);
            byte5 = (uint8)((g_rxData[1] >> 8U) & 0xFFU);

            g_vehicleSpeedKmh =
                (uint32)byte0 | ((uint32)byte1 << 8U);

            g_engineRPM =
                (uint32)byte2 | ((uint32)byte3 << 8U);

            g_fuelLevelPercent = (uint32)byte4;
            g_coolantTemperatureC = (uint32)byte5;

            g_canRxMessageCount++;
            g_canDataReceived = 1U;
        }
    }
}

/* =========================================================
 * WARNING DETECTION
 * ========================================================= */

void Warning_Update(void)
{
    uint32 flags = 0U;
    uint32 mode = WARNING_MODE_NONE;

    /* Overspeed detection */
    if (g_vehicleSpeedKmh >= OVERSPEED_LIMIT_KMH)
    {
        g_overspeedWarning = 1U;
        flags |= WARNING_FLAG_OVERSPEED;
    }
    else
    {
        g_overspeedWarning = 0U;
    }

    /* Engine RPM detection */
    if (g_engineRPM >= ENGINE_RPM_LIMIT)
    {
        g_engineRPMWarning = 1U;
        flags |= WARNING_FLAG_ENGINE_RPM;
    }
    else
    {
        g_engineRPMWarning = 0U;
    }

    /* Low fuel detection */
    if (g_fuelLevelPercent <= LOW_FUEL_LIMIT_PERCENT)
    {
        g_lowFuelWarning = 1U;
        flags |= WARNING_FLAG_LOW_FUEL;
    }
    else
    {
        g_lowFuelWarning = 0U;
    }

    /* High coolant temperature detection */
    if (g_coolantTemperatureC >= HIGH_COOLANT_LIMIT_C)
    {
        g_highCoolantWarning = 1U;
        flags |= WARNING_FLAG_HIGH_COOLANT;
    }
    else
    {
        g_highCoolantWarning = 0U;
    }

    /* Determine highest-priority warning */
    if (g_highCoolantWarning != 0U)
    {
        mode = WARNING_MODE_HIGH_COOLANT;
    }
    else if (g_engineRPMWarning != 0U)
    {
        mode = WARNING_MODE_ENGINE_RPM;
    }
    else if (g_overspeedWarning != 0U)
    {
        mode = WARNING_MODE_OVERSPEED;
    }
    else if (g_lowFuelWarning != 0U)
    {
        mode = WARNING_MODE_LOW_FUEL;
    }

    if (flags != 0U)
    {
        flags |= WARNING_FLAG_ANY;
        g_anyWarning = 1U;
    }
    else
    {
        g_anyWarning = 0U;
    }

    g_warningFlags = flags;
    g_warningMode = mode;
}

/* =========================================================
 * LED CONTROL
 * ========================================================= */

void LED1_Update(void)
{
    uint32 currentTicks;

    currentTicks = IfxStm_getLower(BSP_DEFAULT_TIMER);

    /*
     * LED1 indicates either vehicle overspeed or
     * engine overspeed.
     */
    if ((g_overspeedWarning != 0U) ||
        (g_engineRPMWarning != 0U))
    {
        if ((uint32)(currentTicks - g_led1LastToggleTicks)
                >= g_led1IntervalTicks)
        {
            g_led1LastToggleTicks = currentTicks;

            if (g_led1State == 0U)
            {
                g_led1State = 1U;

                /* Active-low LED ON */
                IfxPort_setPinState(
                    LED1_PORT,
                    LED1_PIN,
                    IfxPort_State_low
                );
            }
            else
            {
                g_led1State = 0U;

                /* Active-low LED OFF */
                IfxPort_setPinState(
                    LED1_PORT,
                    LED1_PIN,
                    IfxPort_State_high
                );
            }
        }
    }
    else
    {
        g_led1State = 0U;

        IfxPort_setPinState(
            LED1_PORT,
            LED1_PIN,
            IfxPort_State_high
        );
    }
}

void LED2_Update(void)
{
    uint32 currentTicks;

    currentTicks = IfxStm_getLower(BSP_DEFAULT_TIMER);

    /* High coolant has highest LED2 priority */
    if (g_highCoolantWarning != 0U)
    {
        g_led2State = 1U;

        /* Active-low LED ON */
        IfxPort_setPinState(
            LED2_PORT,
            LED2_PIN,
            IfxPort_State_low
        );
    }
    /* Low fuel indication */
    else if (g_lowFuelWarning != 0U)
    {
        if ((uint32)(currentTicks - g_led2LastToggleTicks)
                >= g_led2IntervalTicks)
        {
            g_led2LastToggleTicks = currentTicks;

            if (g_led2State == 0U)
            {
                g_led2State = 1U;

                IfxPort_setPinState(
                    LED2_PORT,
                    LED2_PIN,
                    IfxPort_State_low
                );
            }
            else
            {
                g_led2State = 0U;

                IfxPort_setPinState(
                    LED2_PORT,
                    LED2_PIN,
                    IfxPort_State_high
                );
            }
        }
    }
    else
    {
        g_led2State = 0U;

        IfxPort_setPinState(
            LED2_PORT,
            LED2_PIN,
            IfxPort_State_high
        );
    }
}

/* =========================================================
 * CAN WARNING STATUS TRANSMISSION
 * ========================================================= */

void CAN_TransmitWarningStatus(void)
{
    uint8 payload[8];
    uint32 speedValue;
    IfxCan_Status status;

    payload[0] = (uint8)(g_warningFlags & 0xFFU);
    payload[1] = (uint8)g_warningMode;

    speedValue = g_vehicleSpeedKmh;

    if (speedValue > 255U)
    {
        speedValue = 255U;
    }

    payload[2] = (uint8)speedValue;

    payload[3] = (uint8)(g_engineRPM & 0xFFU);
    payload[4] = (uint8)((g_engineRPM >> 8U) & 0xFFU);

    payload[5] = (uint8)g_fuelLevelPercent;
    payload[6] = (uint8)g_coolantTemperatureC;

    payload[7] = g_canTxCounter;

    /* Pack eight bytes into two 32-bit words */
    g_txData[0] =
        (uint32)payload[0] |
        ((uint32)payload[1] << 8U) |
        ((uint32)payload[2] << 16U) |
        ((uint32)payload[3] << 24U);

    g_txData[1] =
        (uint32)payload[4] |
        ((uint32)payload[5] << 8U) |
        ((uint32)payload[6] << 16U) |
        ((uint32)payload[7] << 24U);

    IfxCan_Can_initMessage(&g_txMsg);

    g_txMsg.bufferNumber = CAN_TX_BUFFER;
    g_txMsg.messageId = CAN_TX_ID;
    g_txMsg.messageIdLength = IfxCan_MessageIdLength_standard;
    g_txMsg.dataLengthCode = IfxCan_DataLengthCode_8;
    g_txMsg.frameMode = IfxCan_FrameMode_standard;

    status = IfxCan_Can_sendMessage(
        &g_can.canNode,
        &g_txMsg,
        g_txData
    );

    if (status == IfxCan_Status_ok)
    {
        g_canTxMessageCount++;
        g_canTxCounter++;
    }
    else if (status == IfxCan_Status_notSentBusy)
    {
        g_canTxBusyCount++;
    }
    else
    {
        g_canTxErrorCount++;
    }
}

/* =========================================================
 * PERIODIC CAN TRANSMISSION
 * ========================================================= */

void CAN_PeriodicTask(void)
{
    uint32 currentTicks;

    currentTicks = IfxStm_getLower(BSP_DEFAULT_TIMER);

    if ((uint32)(currentTicks - g_canTxLastTicks)
            >= g_canTxIntervalTicks)
    {
        g_canTxLastTicks = currentTicks;

        CAN_TransmitWarningStatus();
    }
}

/* =========================================================
 * MAIN CPU0 APPLICATION
 * ========================================================= */

void core0_main(void)
{
    uint32 initialTicks;

    IfxCpu_enableInterrupts();

    /* Disable CPU and safety watchdogs */
    IfxScuWdt_disableCpuWatchdog(
        IfxScuWdt_getCpuWatchdogPassword()
    );

    IfxScuWdt_disableSafetyWatchdog(
        IfxScuWdt_getSafetyWatchdogPassword()
    );

    /* Synchronize CPU0 and CPU1 */
    IfxCpu_emitEvent(&cpuSyncEvent);
    IfxCpu_waitEvent(&cpuSyncEvent, 1);

    /* Initialize GPIO */
    GPIO_Init();

    /* Initialize CAN0 */
    CAN_Init();

    /* Convert timing intervals into STM ticks */
    g_led1IntervalTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            LED1_FLASH_INTERVAL_MS
        );

    g_led2IntervalTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            LED2_FLASH_INTERVAL_MS
        );

    g_canTxIntervalTicks =
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            CAN_TX_INTERVAL_MS
        );

    initialTicks = IfxStm_getLower(BSP_DEFAULT_TIMER);

    g_led1LastToggleTicks = initialTicks;
    g_led2LastToggleTicks = initialTicks;
    g_canTxLastTicks = initialTicks;

    /* Main application loop */
    while (1)
    {
        /* Receive vehicle parameters from CAN ID 0x401 */
        CAN_ReadVehicleData();

        /* Evaluate all warning conditions */
        Warning_Update();

        /* Update warning LEDs */
        LED1_Update();
        LED2_Update();

        /* Transmit warning status periodically */
        CAN_PeriodicTask();
    }
}
