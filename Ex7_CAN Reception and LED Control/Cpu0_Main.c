
/*
 * Project : Ex7_CAN Message Reception and LED Control using AURIX TC375
 * Board   : AURIX TC375 Lite Kit V2.0
 *
 * CAN Module       : CAN0
 * CAN Node         : Node 0
 * CAN TX           : P20.8
 * CAN RX           : P20.7
 * Transceiver EN   : P20.6 (LOW = Normal Mode)
 *
 * CAN Baud Rate    : 500 kbps
 * Frame Type       : Standard CAN
 * CAN ID           : 0x123
 * DLC              : 8 bytes
 *
 * LED1             : P00.5 (Active LOW)
 * LED2             : P00.6 (Active LOW)
 *
 * CAN Data:
 * Byte 0 controls LED1
 * Byte 1 controls LED2
 *
 * 01 = LED ON
 * 00 = LED OFF
 */

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxCan_Can.h"
#include "IfxCan_PinMap.h"
#include "IfxPort.h"
#include "IfxStm.h"
#include "Bsp.h"

/* CPU synchronization */
IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0;

/* CAN configuration */
#define CAN_BAUDRATE       500000U
#define CAN_RECEIVE_ID     0x123U

#define CAN_RX_BUFFER      0U

/* LED pin configuration */
#define LED1_PIN           5U
#define LED2_PIN           6U

/* CAN driver structure */
typedef struct
{
    IfxCan_Can_Config      canConfig;
    IfxCan_Can             canModule;
    IfxCan_Can_Node        canNode;
    IfxCan_Can_NodeConfig  canNodeConfig;
    IfxCan_Filter          canFilter;
} CanModule;

CanModule g_can;

/* CAN pin configuration */
const IfxCan_Can_Pins g_canPins =
{
    &IfxCan_TXD00_P20_8_OUT,
    IfxPort_OutputMode_pushPull,

    &IfxCan_RXD00B_P20_7_IN,
    IfxPort_InputMode_pullUp,

    IfxPort_PadDriver_cmosAutomotiveSpeed1
};

/* Receive message variables */
IfxCan_Message g_rxMsg;

uint32 g_rxData[2] = {0U, 0U};

/* Debug variables */
volatile uint32 g_receivedCanID = 0U;
volatile uint8 g_receivedLED1Command = 0U;
volatile uint8 g_receivedLED2Command = 0U;
volatile uint32 g_receivedMessageCount = 0U;

/* LED INITIALIZATION */
void LED_Init(void)
{
    /* Configure LED1 P00.5 */
    IfxPort_setPinModeOutput(
        &MODULE_P00,
        LED1_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    );

    /* Configure LED2 P00.6 */
    IfxPort_setPinModeOutput(
        &MODULE_P00,
        LED2_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    );

    /* Active-low LEDs: HIGH = OFF */
    IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
    IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
}

/* CAN INITIALIZATION */
void CAN_Init(void)
{
    /* Initialize CAN module configuration */
    IfxCan_Can_initModuleConfig(
        &g_can.canConfig,
        &MODULE_CAN0
    );

    /* Initialize CAN module */
    IfxCan_Can_initModule(
        &g_can.canModule,
        &g_can.canConfig
    );

    /* Load default node configuration */
    IfxCan_Can_initNodeConfig(
        &g_can.canNodeConfig,
        &g_can.canModule
    );

    /* CAN Node 0 */
    g_can.canNodeConfig.nodeId =
        IfxCan_NodeId_0;

    /* CAN baud rate */
    g_can.canNodeConfig.baudRate.baudrate =
        CAN_BAUDRATE;

    /* Receive standard CAN frames */
    g_can.canNodeConfig.frame.type =
        IfxCan_FrameType_receive;

    g_can.canNodeConfig.frame.mode =
        IfxCan_FrameMode_standard;

    /* Configure CAN pins */
    g_can.canNodeConfig.pins =
        &g_canPins;

    /* Configure dedicated RX buffer */
    g_can.canNodeConfig.rxConfig.rxMode =
        IfxCan_RxMode_dedicatedBuffers;

    g_can.canNodeConfig.rxConfig.rxBufferDataFieldSize =
        IfxCan_DataFieldSize_8;

    /* Configure standard CAN ID filtering */
    g_can.canNodeConfig.filterConfig.messageIdLength =
        IfxCan_MessageIdLength_standard;

    g_can.canNodeConfig.filterConfig.standardListSize = 1U;

    /* Reject messages that do not match our filter */
    g_can.canNodeConfig.filterConfig.standardFilterForNonMatchingFrames =
        IfxCan_NonMatchingFrame_reject;

    /* Initialize CAN node */
    IfxCan_Can_initNode(
        &g_can.canNode,
        &g_can.canNodeConfig
    );

    /* Configure filter number 0 */
    g_can.canFilter.number = 0U;

    /* Store accepted message in dedicated RX buffer */
    g_can.canFilter.elementConfiguration =
        IfxCan_FilterElementConfiguration_storeInRxBuffer;

    /* Exact standard ID filter */
    g_can.canFilter.type =
        IfxCan_FilterType_range;

    g_can.canFilter.id1 = CAN_RECEIVE_ID;
    g_can.canFilter.id2 = CAN_RECEIVE_ID;

    /* Store message in RX buffer 0 */
    g_can.canFilter.rxBufferOffset =
        IfxCan_RxBufferId_0;

    /* Apply standard CAN filter */
    IfxCan_Can_setStandardFilter(
        &g_can.canNode,
        &g_can.canFilter
    );

    /* Initialize receive message structure */
    IfxCan_Can_initMessage(&g_rxMsg);

    g_rxMsg.bufferNumber = CAN_RX_BUFFER;
}

/* LED CONTROL BASED ON CAN DATA */
void LED_Control(uint8 led1Command, uint8 led2Command)
{
    /* LED1 control */
    if (led1Command == 1U)
    {
        IfxPort_setPinLow(&MODULE_P00, LED1_PIN);
    }
    else if (led1Command == 0U)
    {
        IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
    }

    /* LED2 control */
    if (led2Command == 1U)
    {
        IfxPort_setPinLow(&MODULE_P00, LED2_PIN);
    }
    else if (led2Command == 0U)
    {
        IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
    }
}

/* CAN MESSAGE RECEPTION */
void CAN_Receive(void)
{
    /* Check whether RX buffer 0 contains new data */
    if (IfxCan_Can_isNewDataReceived(
            &g_can.canNode,
            (IfxCan_RxBufferId)CAN_RX_BUFFER))
    {
        /* Read received CAN message */
        IfxCan_Can_readMessage(
            &g_can.canNode,
            &g_rxMsg,
            g_rxData
        );

        /* Store received CAN identifier */
        g_receivedCanID = g_rxMsg.messageId;

        /* Process only expected CAN ID and 8-byte frames */
        if ((g_receivedCanID == CAN_RECEIVE_ID) &&
            (g_rxMsg.dataLengthCode == IfxCan_DataLengthCode_8))
        {
            /* Extract first two bytes */
            g_receivedLED1Command =
                (uint8)(g_rxData[0] & 0xFFU);

            g_receivedLED2Command =
                (uint8)((g_rxData[0] >> 8U) & 0xFFU);

            /* Update LEDs only for valid commands */
            if ((g_receivedLED1Command <= 1U) &&
                (g_receivedLED2Command <= 1U))
            {
                LED_Control(
                    g_receivedLED1Command,
                    g_receivedLED2Command
                );

                g_receivedMessageCount++;
            }
        }
    }
}

/* CPU0 MAIN FUNCTION */
void core0_main(void)
{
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

    /* Initialize onboard LEDs */
    LED_Init();

    /* Configure CAN transceiver enable pin P20.6 */
    IfxPort_setPinModeOutput(
        &MODULE_P20,
        6,
        IfxPort_OutputMode_pushPull,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    );

    /* LOW enables normal CAN operation */
    IfxPort_setPinLow(&MODULE_P20, 6);

    /* Initialize CAN */
    CAN_Init();

    /* Continuously check for incoming CAN messages */
    while (1)
    {
        CAN_Receive();
    }
}
