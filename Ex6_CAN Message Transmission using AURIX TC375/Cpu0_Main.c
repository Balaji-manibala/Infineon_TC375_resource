
/*
 * Project : Ex6_CAN Message Transmission using AURIX TC375
 * Board   : AURIX TC375 Lite Kit V2.0
 *
 * CAN Module       : CAN0
 * CAN Node         : Node 0
 * CAN TX           : P20.8
 * CAN RX           : P20.7
 * Transceiver EN   : P20.6 (LOW = Normal Mode)
 *
 * CAN Baud Rate    : 500 kbps
 * Frame Type       : Standard CAN (11-bit ID)
 * DLC              : 8 bytes
 *
 * Transmission:
 * ID 0x123
 * ID 0x456
 * ID 0x789
 *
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
#define CAN_BAUDRATE          500000U
#define CAN_TX_INTERVAL_MS    100U

#define NUMBER_OF_TX_BUFFERS  3U

/* CAN TX and RX pins */
#define CAN_TX_PIN  IfxCan_TXD00_P20_8_OUT
#define CAN_RX_PIN  IfxCan_RXD00B_P20_7_IN

/* CAN message IDs */
#define CAN_ID_1    0x123U
#define CAN_ID_2    0x456U
#define CAN_ID_3    0x789U

/* CAN data: two 32-bit words represent 8 data bytes */

/* ID 0x123: 11 22 33 44 55 66 77 88 */
uint32 g_canData1[2] =
{
    0x44332211U,
    0x88776655U
};

/* ID 0x456: 01 02 03 04 05 06 07 08 */
uint32 g_canData2[2] =
{
    0x04030201U,
    0x08070605U
};

/* ID 0x789: A1 B2 C3 D4 E5 F6 07 18 */
uint32 g_canData3[2] =
{
    0xD4C3B2A1U,
    0x1807F6E5U
};

/* CAN driver structures */
typedef struct
{
    IfxCan_Can_Config      canConfig;
    IfxCan_Can             canModule;
    IfxCan_Can_Node        canNode;
    IfxCan_Can_NodeConfig  canNodeConfig;
    IfxCan_Message         txMsg;
} CanModule;

/* Global CAN instance */
CanModule g_can;

/* CAN pin configuration */
const IfxCan_Can_Pins g_canPins =
{
    &CAN_TX_PIN,
    IfxPort_OutputMode_pushPull,

    &CAN_RX_PIN,
    IfxPort_InputMode_pullUp,

    IfxPort_PadDriver_cmosAutomotiveSpeed1
};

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

    /* Load default CAN node configuration */
    IfxCan_Can_initNodeConfig(
        &g_can.canNodeConfig,
        &g_can.canModule
    );

    /* Configure CAN node */
    g_can.canNodeConfig.nodeId =
        IfxCan_NodeId_0;

    g_can.canNodeConfig.baudRate.baudrate =
        CAN_BAUDRATE;

    g_can.canNodeConfig.pins =
        &g_canPins;

    /* Transmit mode */
    g_can.canNodeConfig.frame.type =
        IfxCan_FrameType_transmit;

    g_can.canNodeConfig.frame.mode =
        IfxCan_FrameMode_standard;

    /* Use three dedicated TX buffers */
    g_can.canNodeConfig.txConfig.txMode =
        IfxCan_TxMode_dedicatedBuffers;

    g_can.canNodeConfig.txConfig.dedicatedTxBuffersNumber =
        NUMBER_OF_TX_BUFFERS;

    g_can.canNodeConfig.txConfig.txBufferDataFieldSize =
        IfxCan_DataFieldSize_8;

    /* Initialize CAN node */
    IfxCan_Can_initNode(
        &g_can.canNode,
        &g_can.canNodeConfig
    );
}

/* CAN MESSAGE TRANSMISSION */
void CAN_Transmit(
    uint32 messageID,
    uint8 bufferNumber,
    uint32 *data
)
{
    /* Initialize CAN message */
    IfxCan_Can_initMessage(&g_can.txMsg);

    /* Configure message */
    g_can.txMsg.messageId = messageID;

    g_can.txMsg.bufferNumber = bufferNumber;

    g_can.txMsg.dataLengthCode =
        IfxCan_DataLengthCode_8;

    g_can.txMsg.frameMode =
        IfxCan_FrameMode_standard;

    /* Transmit message */
    while (
        IfxCan_Status_notSentBusy ==
        IfxCan_Can_sendMessage(
            &g_can.canNode,
            &g_can.txMsg,
            data
        )
    )
    {
        /* Wait until the TX buffer is available */
    }
}

/* MAIN CPU0 FUNCTION */
void core0_main(void)
{
    IfxCpu_enableInterrupts();

    /* Disable CPU and Safety Watchdogs */
    IfxScuWdt_disableCpuWatchdog(
        IfxScuWdt_getCpuWatchdogPassword()
    );

    IfxScuWdt_disableSafetyWatchdog(
        IfxScuWdt_getSafetyWatchdogPassword()
    );

    /* CPU synchronization */
    IfxCpu_emitEvent(&cpuSyncEvent);
    IfxCpu_waitEvent(&cpuSyncEvent, 1);

    /* Configure transceiver standby pin P20.6 */
    IfxPort_setPinModeOutput(
        &MODULE_P20,
        6,
        IfxPort_OutputMode_pushPull,
        IfxPort_PadDriver_cmosAutomotiveSpeed1
    );

    /* LOW enables normal CAN transceiver operation */
    IfxPort_setPinLow(&MODULE_P20, 6);

    /* Initialize CAN */
    CAN_Init();

    while (1)
    {
        /* Transmit CAN ID 0x123 */
        CAN_Transmit(
            CAN_ID_1,
            0,
            g_canData1
        );

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER,
                CAN_TX_INTERVAL_MS
            )
        );

        /* Transmit CAN ID 0x456 */
        CAN_Transmit(
            CAN_ID_2,
            1,
            g_canData2
        );

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER,
                CAN_TX_INTERVAL_MS
            )
        );

        /* Transmit CAN ID 0x789 */
        CAN_Transmit(
            CAN_ID_3,
            2,
            g_canData3
        );

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER,
                CAN_TX_INTERVAL_MS
            )
        );
    }
}
