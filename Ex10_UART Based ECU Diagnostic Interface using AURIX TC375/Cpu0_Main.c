
/*******************************************************************************
 * EXPERIMENT 10 - INTEGRATED ECU DIAGNOSTIC INTERFACE
 *
 * Board       : Infineon AURIX TC375 Lite Kit V2.0
 * Compiler    : TASKING
 *
 * PART 1 - UART COMMUNICATION
 * ASCLIN0 TX  : P14.0
 * ASCLIN0 RX  : P14.1
 * Baud rate   : 115200, 8-N-1
 *
 * PART 2 - ADC POTENTIOMETER DIAGNOSTICS
 * Potentiometer: R32
 * EVADC Group  : 0
 * Channel      : 0 (AN0)
 * Resolution   : 12-bit
 *
 * PART 3 - BUTTON AND LED MONITORING
 * Button1      : P00.7 (Active LOW)
 * LED1         : P00.5 (Active LOW)
 * LED2         : P00.6 (Active LOW)
 *
 * PART 4 - PC COMMAND INTERFACE
 * LED1 ON
 * LED1 OFF
 * LED2 ON
 * LED2 OFF
 * STATUS
 * HELP
 *
 * PART 5 - INTEGRATED OPERATION
 ******************************************************************************/

#include "Ifx_Types.h"
#include "IfxCpu.h"
#include "IfxScuWdt.h"
#include "IfxAsclin_Asc.h"
#include "IfxCpu_Irq.h"
#include "IfxAsclin_PinMap.h"
#include "IfxEvadc_Adc.h"
#include "IfxPort.h"
#include "IfxStm.h"
#include "Bsp.h"

#include <stdio.h>
#include <string.h>

/* ==========================================================================
 * 1. CONFIGURATION
 * ========================================================================== */

/* UART */

#define UART_BAUDRATE              115200
#define UART_TX_BUFFER_SIZE        256
#define UART_RX_BUFFER_SIZE        256

#define INTPRIO_ASCLIN0_TX         8
#define INTPRIO_ASCLIN0_RX         9

/* ADC */

#define ADC_GROUP                  IfxEvadc_GroupId_0
#define ADC_CHANNEL                0U

#define ADC_MAX_COUNT              4095U
#define ADC_REFERENCE_MV           3300U

/* LED and button pins */

#define LED1_PIN                   5U
#define LED2_PIN                   6U
#define BUTTON1_PIN                7U

/* Timing */

#define MAIN_LOOP_DELAY_MS         10U
#define ADC_UPDATE_INTERVAL_MS     1000U

#define BUTTON_DEBOUNCE_COUNT      3U

#define COMMAND_BUFFER_SIZE        32U


/* ==========================================================================
 * 2. CPU SYNCHRONIZATION
 * ========================================================================== */

IFX_ALIGN(4) IfxCpu_syncEvent cpuSyncEvent = 0;


/* ==========================================================================
 * 3. UART VARIABLES
 * ========================================================================== */

static IfxAsclin_Asc g_uartHandle;

IFX_ALIGN(4) static uint8 g_uartTxBuffer[
    UART_TX_BUFFER_SIZE + sizeof(Ifx_Fifo) + 8
];

IFX_ALIGN(4) static uint8 g_uartRxBuffer[
    UART_RX_BUFFER_SIZE + sizeof(Ifx_Fifo) + 8
];


/* ==========================================================================
 * 4. ADC VARIABLES
 * ========================================================================== */

static IfxEvadc_Adc g_adc;
static IfxEvadc_Adc_Group g_adcGroup;
static IfxEvadc_Adc_Channel g_adcChannel;

static Ifx_EVADC_G_RES g_adcResult;

volatile uint16 g_potValue = 0U;
volatile uint32 g_potVoltageMilliVolt = 0U;
volatile uint32 g_potPercentage = 0U;


/* ==========================================================================
 * 5. BUTTON AND LED VARIABLES
 * ========================================================================== */

volatile boolean g_buttonPressed = FALSE;

volatile boolean g_led1On = FALSE;
volatile boolean g_led2On = FALSE;


/* ==========================================================================
 * 6. UART COMMAND VARIABLES
 * ========================================================================== */

static char g_commandBuffer[COMMAND_BUFFER_SIZE];

static uint8 g_commandIndex = 0U;


/* ==========================================================================
 * 7. UART TRANSMIT INTERRUPT
 * ========================================================================== */

IFX_INTERRUPT(asclin0TxISR, 0, INTPRIO_ASCLIN0_TX);

void asclin0TxISR(void)
{
    IfxAsclin_Asc_isrTransmit(&g_uartHandle);
}


/* ==========================================================================
 * 8. UART RECEIVE INTERRUPT
 * ========================================================================== */

IFX_INTERRUPT(asclin0RxISR, 0, INTPRIO_ASCLIN0_RX);

void asclin0RxISR(void)
{
    IfxAsclin_Asc_isrReceive(&g_uartHandle);
}


/* ==========================================================================
 * 9. UART INITIALIZATION
 * ========================================================================== */

void UART_Init(void)
{
    IfxAsclin_Asc_Config uartConfig;

    IfxAsclin_Asc_initModuleConfig(
        &uartConfig,
        &MODULE_ASCLIN0
    );

    uartConfig.baudrate.baudrate = UART_BAUDRATE;

    uartConfig.interrupt.txPriority = INTPRIO_ASCLIN0_TX;
    uartConfig.interrupt.rxPriority = INTPRIO_ASCLIN0_RX;

    uartConfig.interrupt.typeOfService =
        IfxCpu_Irq_getTos(IfxCpu_getCoreIndex());

    uartConfig.txBuffer = g_uartTxBuffer;
    uartConfig.txBufferSize = UART_TX_BUFFER_SIZE;

    uartConfig.rxBuffer = g_uartRxBuffer;
    uartConfig.rxBufferSize = UART_RX_BUFFER_SIZE;

    const IfxAsclin_Asc_Pins uartPins =
    {
        NULL_PTR,
        IfxPort_InputMode_pullUp,

        &IfxAsclin0_RXA_P14_1_IN,
        IfxPort_InputMode_pullUp,

        NULL_PTR,
        IfxPort_OutputMode_pushPull,

        &IfxAsclin0_TX_P14_0_OUT,
        IfxPort_OutputMode_pushPull,

        IfxPort_PadDriver_cmosAutomotiveSpeed1
    };

    uartConfig.pins = &uartPins;

    IfxAsclin_Asc_initModule(
        &g_uartHandle,
        &uartConfig
    );
}


/* ==========================================================================
 * 10. UART TRANSMIT STRING
 * ========================================================================== */

void UART_SendString(const char *message)
{
    Ifx_SizeT length = 0U;

    while (message[length] != '\0')
    {
        length++;
    }

    IfxAsclin_Asc_write(
        &g_uartHandle,
        (void *)message,
        &length,
        TIME_INFINITE
    );
}


/* ==========================================================================
 * 11. ADC MODULE INITIALIZATION
 * ========================================================================== */

void ADC_InitModule(void)
{
    IfxEvadc_Adc_Config adcConfig;

    IfxEvadc_Adc_initModuleConfig(
        &adcConfig,
        &MODULE_EVADC
    );

    IfxEvadc_Adc_initModule(
        &g_adc,
        &adcConfig
    );
}


/* ==========================================================================
 * 12. ADC GROUP INITIALIZATION
 * ========================================================================== */

void ADC_InitGroup(void)
{
    IfxEvadc_Adc_GroupConfig adcGroupConfig;

    IfxEvadc_Adc_initGroupConfig(
        &adcGroupConfig,
        &g_adc
    );

    adcGroupConfig.groupId = ADC_GROUP;
    adcGroupConfig.master = ADC_GROUP;

    adcGroupConfig.arbiter.requestSlotQueue0Enabled = TRUE;

    adcGroupConfig.queueRequest[0].triggerConfig.gatingMode =
        IfxEvadc_GatingMode_always;

    IfxEvadc_Adc_initGroup(
        &g_adcGroup,
        &adcGroupConfig
    );
}


/* ==========================================================================
 * 13. ADC CHANNEL INITIALIZATION
 * ========================================================================== */

void ADC_InitChannel(void)
{
    IfxEvadc_Adc_ChannelConfig adcChannelConfig;

    IfxEvadc_Adc_initChannelConfig(
        &adcChannelConfig,
        &g_adcGroup
    );

    adcChannelConfig.channelId =
        (IfxEvadc_ChannelId)ADC_CHANNEL;

    adcChannelConfig.resultRegister =
        (IfxEvadc_ChannelResult)ADC_CHANNEL;

    IfxEvadc_Adc_initChannel(
        &g_adcChannel,
        &adcChannelConfig
    );
}


/* ==========================================================================
 * 14. ADC QUEUE START
 * ========================================================================== */

void ADC_StartConversion(void)
{
    IfxEvadc_Adc_addToQueue(
        &g_adcChannel,
        IfxEvadc_RequestSource_queue0,
        IFXEVADC_QUEUE_REFILL
    );

    IfxEvadc_Adc_startQueue(
        &g_adcGroup,
        IfxEvadc_RequestSource_queue0
    );
}


/* ==========================================================================
 * 15. COMPLETE ADC INITIALIZATION
 * ========================================================================== */

void ADC_Init(void)
{
    ADC_InitModule();
    ADC_InitGroup();
    ADC_InitChannel();
    ADC_StartConversion();
}


/* ==========================================================================
 * 16. ADC POTENTIOMETER READING
 * ========================================================================== */

void ADC_ReadPotentiometer(void)
{
    do
    {
        g_adcResult = IfxEvadc_Adc_getResult(&g_adcChannel);

    } while (g_adcResult.B.VF == 0U);

    g_potValue = (uint16)g_adcResult.B.RESULT;

    g_potVoltageMilliVolt =
        ((uint32)g_potValue * ADC_REFERENCE_MV) / ADC_MAX_COUNT;

    g_potPercentage =
        ((uint32)g_potValue * 100U) / ADC_MAX_COUNT;
}


/* ==========================================================================
 * 17. LED INITIALIZATION
 * ========================================================================== */

void LED_Init(void)
{
    IfxPort_setPinModeOutput(
        &MODULE_P00,
        LED1_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_OutputIdx_general
    );

    IfxPort_setPinModeOutput(
        &MODULE_P00,
        LED2_PIN,
        IfxPort_OutputMode_pushPull,
        IfxPort_OutputIdx_general
    );

    /* Active LOW: HIGH means OFF */

    IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
    IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);

    g_led1On = FALSE;
    g_led2On = FALSE;
}


/* ==========================================================================
 * 18. BUTTON INITIALIZATION
 * ========================================================================== */

void BUTTON_Init(void)
{
    IfxPort_setPinModeInput(
        &MODULE_P00,
        BUTTON1_PIN,
        IfxPort_InputMode_pullUp
    );

    g_buttonPressed =
        (IfxPort_getPinState(&MODULE_P00, BUTTON1_PIN) == FALSE)
        ? TRUE : FALSE;
}


/* ==========================================================================
 * 19. LED CONTROL FUNCTIONS
 * ========================================================================== */

void LED1_Set(boolean turnOn)
{
    g_led1On = turnOn;

    if (turnOn == TRUE)
    {
        IfxPort_setPinLow(&MODULE_P00, LED1_PIN);
    }
    else
    {
        IfxPort_setPinHigh(&MODULE_P00, LED1_PIN);
    }
}


void LED2_Set(boolean turnOn)
{
    g_led2On = turnOn;

    if (turnOn == TRUE)
    {
        IfxPort_setPinLow(&MODULE_P00, LED2_PIN);
    }
    else
    {
        IfxPort_setPinHigh(&MODULE_P00, LED2_PIN);
    }
}


/* ==========================================================================
 * 20. ADC INFORMATION DISPLAY
 * ========================================================================== */

void UART_DisplayADC(void)
{
    char message[100];

    sprintf(
        message,
        "ADC Count      : %u\r\n",
        (unsigned int)g_potValue
    );

    UART_SendString(message);

    sprintf(
        message,
        "ADC Voltage    : %lu.%03lu V\r\n",
        (unsigned long)(g_potVoltageMilliVolt / 1000U),
        (unsigned long)(g_potVoltageMilliVolt % 1000U)
    );

    UART_SendString(message);

    sprintf(
        message,
        "ADC Percentage : %lu %%\r\n",
        (unsigned long)g_potPercentage
    );

    UART_SendString(message);
}


/* ==========================================================================
 * 21. BUTTON STATE DISPLAY
 * ========================================================================== */

void UART_DisplayButtonState(void)
{
    if (g_buttonPressed == TRUE)
    {
        UART_SendString("\r\nBUTTON1 : PRESSED\r\n");
    }
    else
    {
        UART_SendString("\r\nBUTTON1 : RELEASED\r\n");
    }
}


/* ==========================================================================
 * 22. ECU STATUS COMMAND
 * ========================================================================== */

void UART_DisplayStatus(void)
{
    char message[100];

    UART_SendString("\r\n");
    UART_SendString("========== ECU LIVE STATUS ==========\r\n");

    sprintf(
        message,
        "ADC Count      : %u\r\n",
        (unsigned int)g_potValue
    );
    UART_SendString(message);

    sprintf(
        message,
        "ADC Voltage    : %lu.%03lu V\r\n",
        (unsigned long)(g_potVoltageMilliVolt / 1000U),
        (unsigned long)(g_potVoltageMilliVolt % 1000U)
    );
    UART_SendString(message);

    sprintf(
        message,
        "ADC Percentage : %lu %%\r\n",
        (unsigned long)g_potPercentage
    );
    UART_SendString(message);

    UART_SendString(
        g_buttonPressed ? "BUTTON1        : PRESSED\r\n"
                        : "BUTTON1        : RELEASED\r\n"
    );

    UART_SendString(
        g_led1On ? "LED1           : ON\r\n"
                 : "LED1           : OFF\r\n"
    );

    UART_SendString(
        g_led2On ? "LED2           : ON\r\n"
                 : "LED2           : OFF\r\n"
    );

    UART_SendString("=====================================\r\n");
}


/* ==========================================================================
 * 23. HELP COMMAND
 * ========================================================================== */

void UART_DisplayHelp(void)
{
    UART_SendString("\r\n");
    UART_SendString("========== AVAILABLE COMMANDS ==========\r\n");
    UART_SendString("LED1 ON  - Turn ON LED1\r\n");
    UART_SendString("LED1 OFF - Turn OFF LED1\r\n");
    UART_SendString("LED2 ON  - Turn ON LED2\r\n");
    UART_SendString("LED2 OFF - Turn OFF LED2\r\n");
    UART_SendString("STATUS   - Display ECU status\r\n");
    UART_SendString("HELP     - Display commands\r\n");
    UART_SendString("========================================\r\n");
}


/* ==========================================================================
 * 24. COMMAND PROCESSING
 * ========================================================================== */

void UART_ProcessCommand(void)
{
    /* Convert command to uppercase */

    uint8 i;

    for (i = 0U; i < g_commandIndex; i++)
    {
        if ((g_commandBuffer[i] >= 'a') &&
            (g_commandBuffer[i] <= 'z'))
        {
            g_commandBuffer[i] =
                (char)(g_commandBuffer[i] - 'a' + 'A');
        }
    }

    g_commandBuffer[g_commandIndex] = '\0';

    UART_SendString("\r\n");

    if (strcmp(g_commandBuffer, "LED1 ON") == 0)
    {
        LED1_Set(TRUE);
        UART_SendString("LED1 TURNED ON\r\n");
    }
    else if (strcmp(g_commandBuffer, "LED1 OFF") == 0)
    {
        LED1_Set(FALSE);
        UART_SendString("LED1 TURNED OFF\r\n");
    }
    else if (strcmp(g_commandBuffer, "LED2 ON") == 0)
    {
        LED2_Set(TRUE);
        UART_SendString("LED2 TURNED ON\r\n");
    }
    else if (strcmp(g_commandBuffer, "LED2 OFF") == 0)
    {
        LED2_Set(FALSE);
        UART_SendString("LED2 TURNED OFF\r\n");
    }
    else if (strcmp(g_commandBuffer, "STATUS") == 0)
    {
        UART_DisplayStatus();
    }
    else if (strcmp(g_commandBuffer, "HELP") == 0)
    {
        UART_DisplayHelp();
    }
    else if (g_commandIndex == 0U)
    {
        /* Ignore an empty line */
    }
    else
    {
        UART_SendString("INVALID COMMAND\r\n");
        UART_SendString("Type HELP for available commands.\r\n");
    }

    g_commandIndex = 0U;

    UART_SendString("\r\nCommand> ");
}


/* ==========================================================================
 * 25. UART RECEIVE AND COMMAND HANDLING
 * ========================================================================== */

void UART_ProcessReceivedData(void)
{
    uint8 receivedByte;
    Ifx_SizeT available;
    Ifx_SizeT count;

    /* Check whether any received data is available */

    available = IfxAsclin_Asc_getReadCount(&g_uartHandle);

    while (available > 0U)
    {
        receivedByte = 0U;
        count = 1U;

        if (IfxAsclin_Asc_read(
                &g_uartHandle,
                &receivedByte,
                &count,
                TIME_NULL) == TRUE)
        {
            if ((receivedByte == '\r') ||
                (receivedByte == '\n'))
            {
                if (g_commandIndex > 0U)
                {
                    UART_ProcessCommand();
                }
            }
            else if ((receivedByte == 8U) ||
                     (receivedByte == 127U))
            {
                /* Backspace */

                if (g_commandIndex > 0U)
                {
                    g_commandIndex--;
                    UART_SendString("\b \b");
                }
            }
            else if ((receivedByte >= 32U) &&
                     (receivedByte <= 126U))
            {
                if (g_commandIndex < (COMMAND_BUFFER_SIZE - 1U))
                {
                    g_commandBuffer[g_commandIndex++] =
                        (char)receivedByte;

                    /* Echo character in PuTTY */

                    char echoCharacter[2];

                    echoCharacter[0] = (char)receivedByte;
                    echoCharacter[1] = '\0';

                    UART_SendString(echoCharacter);
                }
                else
                {
                    UART_SendString("\r\nCOMMAND TOO LONG\r\n");
                    g_commandIndex = 0U;
                    UART_SendString("Command> ");
                }
            }
        }
        else
        {
            break;
        }

        available =
            IfxAsclin_Asc_getReadCount(&g_uartHandle);
    }
}


/* ==========================================================================
 * 26. BUTTON MONITORING AND DEBOUNCING
 * ========================================================================== */

void BUTTON_Process(void)
{
    static boolean stableButtonState = FALSE;
    static uint8 debounceCounter = 0U;

    boolean currentButtonState;

    currentButtonState =
        (IfxPort_getPinState(&MODULE_P00, BUTTON1_PIN) == FALSE)
        ? TRUE : FALSE;

    if (currentButtonState == stableButtonState)
    {
        debounceCounter = 0U;
    }
    else
    {
        debounceCounter++;

        if (debounceCounter >= BUTTON_DEBOUNCE_COUNT)
        {
            debounceCounter = 0U;

            stableButtonState = currentButtonState;

            g_buttonPressed = stableButtonState;

            UART_DisplayButtonState();

            /* Button press toggles LED1 */

            if (g_buttonPressed == TRUE)
            {
                LED1_Set(!g_led1On);

                UART_SendString("BUTTON1 ACTION: LED1 TOGGLED\r\n");
            }
        }
    }
}


/* ==========================================================================
 * 27. INITIAL ECU WELCOME MESSAGE
 * ========================================================================== */

void UART_DisplayWelcomeMessage(void)
{
    UART_SendString("\r\n");
    UART_SendString("========================================\r\n");
    UART_SendString("  AURIX TC375 ECU DIAGNOSTIC INTERFACE\r\n");
    UART_SendString("========================================\r\n");

    UART_SendString("Experiment 10 - Integrated Version\r\n");
    UART_SendString("ASCLIN0 UART Communication\r\n");
    UART_SendString("Baud Rate : 115200\r\n");
    UART_SendString("UART Status : INITIALIZED\r\n");
    UART_SendString("ADC Status  : INITIALIZED\r\n");
    UART_SendString("BUTTON      : INITIALIZED\r\n");
    UART_SendString("LED CONTROL : INITIALIZED\r\n");

    UART_SendString("----------------------------------------\r\n");
    UART_SendString("Hello from AURIX TC375!\r\n");
    UART_SendString("----------------------------------------\r\n");

    UART_DisplayHelp();

    UART_SendString("\r\nCommand> ");
}


/* ==========================================================================
 * 28. CPU0 MAIN FUNCTION
 * ========================================================================== */

void core0_main(void)
{
    uint16 adcTimer = 0U;

    IfxCpu_enableInterrupts();

    /* Disable CPU and safety watchdogs */

    IfxScuWdt_disableCpuWatchdog(
        IfxScuWdt_getCpuWatchdogPassword()
    );

    IfxScuWdt_disableSafetyWatchdog(
        IfxScuWdt_getSafetyWatchdogPassword()
    );

    /* CPU synchronization */

    IfxCpu_emitEvent(&cpuSyncEvent);
    IfxCpu_waitEvent(&cpuSyncEvent, 1);

    /* Initialize UART */

    UART_Init();

    waitTime(
        IfxStm_getTicksFromMilliseconds(
            BSP_DEFAULT_TIMER,
            100
        )
    );

    /* Initialize ADC */

    ADC_Init();

    /* Initialize LEDs */

    LED_Init();

    /* Initialize Button1 */

    BUTTON_Init();

    /* Initial ADC measurement */

    ADC_ReadPotentiometer();

    /* Display welcome message */

    UART_DisplayWelcomeMessage();

    /* ==============================================================
     * INTEGRATED ECU MAIN LOOP
     * ============================================================== */

    while (1)
    {
        /* Process incoming PC commands */

        UART_ProcessReceivedData();

        /* Monitor Button1 */

        BUTTON_Process();

        /* ADC update timer */

        adcTimer += MAIN_LOOP_DELAY_MS;

        if (adcTimer >= ADC_UPDATE_INTERVAL_MS)
        {
            adcTimer = 0U;

            /* Read ADC */

            ADC_ReadPotentiometer();

            /* Display periodic ADC readings */

            if (g_commandIndex == 0U)
            {
                UART_SendString("\r\n");
                UART_DisplayADC();
                UART_SendString("Command> ");
            }
        }

        /* Main loop delay */

        waitTime(
            IfxStm_getTicksFromMilliseconds(
                BSP_DEFAULT_TIMER,
                MAIN_LOOP_DELAY_MS
            )
        );
    }
}
