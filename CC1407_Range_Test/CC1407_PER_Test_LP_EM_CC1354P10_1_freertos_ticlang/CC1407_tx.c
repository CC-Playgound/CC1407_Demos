/******************************************************************************
 Group: CMCU LPRF
 Target Device: cc13xx_cc26xx

 ******************************************************************************
 
 Copyright (c) 2024-2026, Texas Instruments Incorporated
 All rights reserved.

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions
 are met:

 *  Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.

 *  Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.

 *  Neither the name of Texas Instruments Incorporated nor the names of
    its contributors may be used to endorse or promote products derived
    from this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 ******************************************************************************
 
 
 *****************************************************************************/

/***** Includes *****/

/* Standard C Libraries */
#include <unistd.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

/* TI Drivers */
#include <ti/drivers/GPIO.h>
#include <ti/drivers/dpl/SemaphoreP.h>
#include <ti/drivers/Power.h>
#include <ti/drivers/power/PowerCC26XX.h>
#include <ti/drivers/dpl/ClockP.h>

/* Board Header files */
#include "ti_drivers_config.h"

/* TRX Host Header files */
#include <ti/trx/TRX.h>
#include <ti/trx/host/trx_host.h>
#include <ti/trx/host/hal/platform.h>

/* Application specific Header files */
#include "menu.h"
#include "config.h"

// LRF register configurations
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_hash.h"
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_ofdmlr_8p33ksps_hash.h"

#include "CC1407_common.h"

/***** Defines *****/

/* Length of the payload to transmit */
#define MAX_PAYLOAD_LENGTH (1500U)

/* Total length of the HEADER + PAYLOAD to transmit */
#define TX_PACKET_LENGTH (sizeof(TRX_PayloadHeader) + MAX_PAYLOAD_LENGTH)

/* Set packet interval to 200 ms */
// Packet air time varies based on data rate and payload length, also notice
// menu_updateTxScreen() takes ~38ms
// 100ms interval works for most cases but not for 50kbps + 1500 payload length
#define PACKET_INTERVAL       200
#define PACKET_INTERVAL_SLOW  500 // A larger interval for longer air time

/* Slot for the TX cmd. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS */
#define TX_CMD_SLOT      (0U)

/* ID of the packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define TX_STREAM_ID     (0U)

#ifndef DEBUG_TRX_TIMING
#define DEBUG_TRX_TIMING 1
#endif

/***** Prototypes *****/

static void txCallback(TRX_Host_Handle handle, uintptr_t pCmdStore,
                             TRX_Request *request, uint64_t events, uintptr_t arg);

static void packetTxClkCallback(uintptr_t arg);

/***** Variable declarations *****/

/* Global TX command */
TRX_Request_CommandStore cmdTx;

/* Transmit packet buffer */
uint8_t txPacket[TX_PACKET_LENGTH];

static uint16_t seqNumber;

//static volatile uint32_t packetCount = 0;

/* Semaphore signaling to send a packet */
static SemaphoreP_Handle packetTxSem;

/* Clock to send packet periodically */
static ClockP_Struct packetTxClkStruct;
static ClockP_Handle packetTxClkHandle;

/******* Callbacks *******/

/**
 * @brief Callback for handling various events generated due to the TX command
 *
 * This callback is registered when storing the command (TRX_Host_storeCmds) or submitting the command (TRX_Host_submitCmd) to the TRX.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void txCallback(TRX_Host_Handle handle, uintptr_t pCmdStore,
                       TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* Handle status error event - occurs when an operation fails */
    if(TRX_EventLastStatusError & events)
    {
        /* An error occurred during command or stream store operation. */
        TRX_Request_LastStatus *pLastStatus = (TRX_Request_LastStatus *)request;

        if (pLastStatus->status == TRX_STATUS_INVALID_PARAM)
        {
           /* Causes for the error:
            *   Invalid slot provided. The slot might be out of range.
            *   Using TRX_TxPa_Low for an OFDM phy.
            *   Invalid Tx power setting. 
            * Recovery: Check the slot and command parameters being used are valid.
            */
            while(1);
        }
        else if (pLastStatus->status == TRX_STATUS_INVALID_STATE)
        {
            /* Causes for the error:
             * Another command is running in the slot.
             * Recovery: Stop the running command or use another slot.
             */
            while(1);
        }
    }

    /* Handle command status event - occurs when TX command finishes */
    if(TRX_EventCmdStatus & events)
    {
        TRX_Request_CommandStatus *pCmdStatusRequest = (TRX_Request_CommandStatus *)request;
        TRX_CommandStatus cmdStatus = pCmdStatusRequest->status;

        /* Check if the command finished successfully or with an error */
        if(TRX_CommandStatus_Finished != cmdStatus)
        {
            /* TX command exited unexpectedly. Possible reasons:
             * - TRX_CommandStatus_GracefulStopApi: Stopped via API call
             * - TRX_CommandStatus_HardStopApi: Hard stopped via API
             * - TRX_CommandStatus_TxErr: TX error occurred
             * - TRX_CommandStatus_Error_TxFifo: FIFO error
             *
             * In a typical application, you would handle these errors appropriately,
             * such as retrying the transmission or logging the error.
             */
            while(1);
        }

        /* TX completed successfully - signal completion and update statistics */
        SemaphoreP_post(txCmdStatusAvailableSem);
        GPIO_toggle(CONFIG_GPIO_GLED);
//        packetCount++;
    }

    /* Handle command store complete event - occurs when command is stored on TRX (TRX_Host_storeCmds)*/
    if(TRX_EventCmdStoreComplete & events)
    {
        /* Signal that storing the command is complete */
        SemaphoreP_post(cmdStoreCompleteSem);
    }

    /* Handle stream store complete event - occurs when packet data is stored on TRX (TRX_Host_storeStream) */
    if(TRX_EventStreamStoreComplete & events)
    {
        /* Signal that the stream (packet data) store is complete */
        /* There is a known issue with freeRTOS and TIClang compiler
         *
         * streamStoreCompleteSem needs to be removed with payload
         * length > 232, and the compiler optimization level needs to
         * be -Oz.
         *
         * Plan to fix in future SDK release
         */
//        SemaphoreP_post(streamStoreCompleteSem);
    }
}

/* Callback function executed when the clock expires */
static void packetTxClkCallback(uintptr_t arg)
{
    /* Restart the clock */
    ClockP_start(packetTxClkHandle);

    /* Signal to send a packet */
    SemaphoreP_post(packetTxSem);
}

/***** Function declarations *****/

/* Runs the transmitting part of the test application and returns a result. */
TestResult tx_CC1407_runTxTest(const ApplicationConfig* config)
{
    TRX_Host_Status status;

    SemaphoreP_Params semParamsPacketTx;
    SemaphoreP_Params_init(&semParamsPacketTx);
    packetTxSem = SemaphoreP_create(0, &semParamsPacketTx);

    ClockP_Params packetTxClkParams;
    ClockP_Params_init(&packetTxClkParams);

    packetTxClkParams.period = 0;        // One-shot clock
    packetTxClkParams.startFlag = false; // Start later
    packetTxClkParams.arg = 0;           // Optional argument passed to callback

    /* Air time = payload length * 8 / data rate
     * menu_updateTxScreen() takes ~38ms
     * so set packet interval to 100ms for air time < 50ms
     * 500ms for longer air time
     */
    uint32_t packetTxClkTimeout;
    if(config->payloadLengthTable[config->payloadLengthIdx].payloadLength * 8 * 1000 / config->dataRateTable[config->dataRateIdx].dataRate > 50)
    {
        packetTxClkTimeout = PACKET_INTERVAL_SLOW * (1000 / ClockP_getSystemTickPeriod()); // 500 ms
    }
    else
    {
        packetTxClkTimeout = PACKET_INTERVAL * (1000 / ClockP_getSystemTickPeriod()); // 100 ms
    }

    packetTxClkHandle = ClockP_construct(&packetTxClkStruct,
                                         packetTxClkCallback,
                                         packetTxClkTimeout,
                                         &packetTxClkParams);
    if (packetTxClkHandle == NULL)
    {
        /* Handle error */
        while(1);
    }

    if(config->rfSetup == RfSetup_Trx_Ofdm)
    {
        cmdTx.params.tx.modem = TRX_RadioCommand_Modem_OFDM;
        cmdTx.params.tx.phy0.config_id = RF_CONFIG_ID_WISUN;
        // Maximum allowed Tx power for Wi-Sun OFDM is 16 dBm
        cmdTx.params.tx.power.dBm = 16;
        cmdTx.params.tx.power.fraction = 0;
        // Hard coded, need to change if data rate table is modified
        if(config->dataRateTable[config->dataRateIdx].dataRate == 300000)
        {
            /* Option 3, MCS 4 */
            cmdTx.params.tx.phy0.option_mask = TRX_PHY_FEATURE_OFDM_OPTION_3MCS16;
        }
        else if(config->dataRateTable[config->dataRateIdx].dataRate == 2400000)
        {
            /* Option 1, MCS 6 */
            cmdTx.params.tx.phy0.option_mask = TRX_PHY_FEATURE_OFDM_OPTION_1;
        }
        else
        {
            return TestResult_InvalidParam; // PHY not supported
        }
    }
    else if(config->rfSetup == RfSetup_Trx_Fsk)
    {
        cmdTx.params.tx.modem = TRX_RadioCommand_Modem_FSK;
        cmdTx.params.tx.phy0.config_id = RF_CONFIG_ID_WISUN;
        // Maximum allowed Tx power for Wi-Sun FSK is 22 dBm
        cmdTx.params.tx.power.dBm = 21; // 21 dBm
        cmdTx.params.tx.power.fraction = 1; // +0.5 dBm. Total power = 21.5dBm
        /* Hard coded, need to change if data rate table is modified */
        if(config->dataRateTable[config->dataRateIdx].dataRate == 50000)
        {
            // Mode 1b
            cmdTx.params.tx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_1B;
        }
        else if(config->dataRateTable[config->dataRateIdx].dataRate == 300000)
        {
            // Mode 5
            cmdTx.params.tx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_5;
        }
        else // 2400 kbps not supported by FSK PHY
        {
            return TestResult_InvalidParam; // PHY not supported
        }
    }
    else if(config->rfSetup == RfSetup_Trx_Ofdmlr)
    {
        cmdTx.params.tx.modem = TRX_RadioCommand_Modem_OFDM;
        cmdTx.params.tx.phy0.config_id = RF_CONFIG_ID_OFDMLR;
        cmdTx.params.tx.phy0.option_mask = 0;
        // Maximum allowed Tx power for OFDM-LR is 16 dBm
        cmdTx.params.tx.power.dBm = 16; // 16 dBm
        cmdTx.params.tx.power.fraction = 0; // +0.0 dBm. Total power = 16.0dBm
    }
    else
    {
        return TestResult_InvalidParam; // PHY not supported
    }

    /* Create a TX command */
    cmdTx.slot = TX_CMD_SLOT;
    cmdTx.cmd_id = TRX_RadioCommand_Transmit;
    cmdTx.enable_on_true = false;
    cmdTx.enable_on_false = false;
    cmdTx.enable_on_compare = false;
    cmdTx.trigger = Command_Trigger_Immediate;
    cmdTx.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
    cmdTx.allow_delay = false;
    cmdTx.params.tx.pa = TRX_TxPa_High; //see also TRX_TxPa in TRX.h
    cmdTx.params.tx.stream_id = TX_STREAM_ID;
    cmdTx.params.tx.frequency = config->frequencyTable[config->frequencyIdx].frequency;
    // cmdTx.params.tx.power.rawValue = TRX_MAX_POWER;

    /* Store the TX command to the TRX */
    status = TRX_Host_storeCmds(trxHostHandle,
                                &cmdTx,
                                1U,
                                NULL,
                                txCallback,
                                TRX_EventCmdStatus|TRX_EventCmdStoreComplete|TRX_EventCmdSubmitComplete);
    while(TRX_Host_Success != status);
    SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

    /* The transmitted packet consists of PHY header + payload.
     * Update the PHY header based on the selected PHY
     */
    if((config->rfSetup == RfSetup_Trx_Fsk) && (TRX_RadioCommand_Modem_FSK == cmdTx.params.tx.modem))
    {
        ((TRX_PayloadHeader_SunFSK *)txPacket)->length = config->payloadLengthTable[config->payloadLengthIdx].payloadLength; // This length excludes the header
        ((TRX_PayloadHeader_SunFSK *)txPacket)->modulation = TRX_PayloadHeader_Modulation_FSK;
        ((TRX_PayloadHeader_SunFSK *)txPacket)->mode_switch = 0U; // 0U = No mode switch
        ((TRX_PayloadHeader_SunFSK *)txPacket)->fcs_mode = 0U; // 0U = CRC32; 1U = CRC16
        ((TRX_PayloadHeader_SunFSK *)txPacket)->whitening = 1U; // 1U = Whitening enabled
    }
    else if((config->rfSetup == RfSetup_Trx_Ofdm) && (TRX_RadioCommand_Modem_OFDM == cmdTx.params.tx.modem))
    {
        ((TRX_PayloadHeader_SunOFDM *)txPacket)->length = config->payloadLengthTable[config->payloadLengthIdx].payloadLength; // This length excludes the header
        ((TRX_PayloadHeader_SunOFDM *)txPacket)->modulation = TRX_PayloadHeader_Modulation_OFDM;
        // Hard coded, need to change if data rate table is modified
        if(config->dataRateTable[config->dataRateIdx].dataRate == 300000)
        {
            /* Option 3, MCS 4 */
            ((TRX_PayloadHeader_SunOFDM *)txPacket)->rate = TRX_PayloadHeader_SunOFDM_Rate_MCS4;
        }
        else if(config->dataRateTable[config->dataRateIdx].dataRate == 2400000)
        {
            /* Option 1, MCS 6 */
            ((TRX_PayloadHeader_SunOFDM *)txPacket)->rate = TRX_PayloadHeader_SunOFDM_Rate_MCS6;
        }
        else
        {
            return TestResult_InvalidParam; // PHY not supported
        }
        ((TRX_PayloadHeader_SunOFDM *)txPacket)->scrambler = 0U;
        ((TRX_PayloadHeader_SunOFDM *)txPacket)->newPhyId = 0U;
    }
    else if((config->rfSetup == RfSetup_Trx_Ofdmlr) && (TRX_RadioCommand_Modem_OFDM == cmdTx.params.tx.modem))
    {
        ((TRX_PayloadHeader_OFDMLR *)txPacket)->length = config->payloadLengthTable[config->payloadLengthIdx].payloadLength; // This length excludes the header
        ((TRX_PayloadHeader_OFDMLR *)txPacket)->modulation = TRX_PayloadHeader_Modulation_OFDM;
        ((TRX_PayloadHeader_OFDMLR *)txPacket)->rate = TRX_PayloadHeader_LrOFDM_Rate_DSSS6;
    }
    else
    {
        /* If using another modem, populate the PHY header in this section accordingly */
        while(1);
    }

    /* Create packet with incrementing sequence number and random payload
     * Payload starts after 4 bytes of header and 2 bytes of sequence number
     */
    uint16_t i;
    for (i = 6; i < config->payloadLengthTable[config->payloadLengthIdx].payloadLength; i++)
    {
        txPacket[i] = rand();
    }

    /* Reset seqNumber */
    seqNumber = 0;

    /* Start the packet Tx clock */
    ClockP_start(packetTxClkHandle);

    while (1)
    {
        /* Wait for the periodic clock to post the semaphore */
        SemaphoreP_pend(packetTxSem, SemaphoreP_WAIT_FOREVER);

#ifdef DEBUG_TRX_TIMING
        GPIO_write(CONFIG_GPIO_RLED, 1);
#endif // DEBUG_TRX_TIMING

        /* Create incrementing sequence number after 4 bytes of header */
        txPacket[4] = (uint8_t)(seqNumber >> 8);
        txPacket[5] = (uint8_t)(seqNumber);

        /* Load the stream of data to transmit */
        status = TRX_Host_storeStream(trxHostHandle,
                                      TX_STREAM_ID,
                                      txPacket,
                                      config->payloadLengthTable[config->payloadLengthIdx].payloadLength + sizeof(TRX_PayloadHeader), // payload + header
                                      Stream_Retention_Flush_Streaming,
                                      txCallback,
                                      TRX_EventStreamStoreComplete);
        while(TRX_Host_Success != status);
        /* There is a known issue with freeRTOS and TIClang compiler
         *
         * streamStoreCompleteSem needs to be removed with payload
         * length > 232, and the compiler optimization level needs to
         * be -Oz.
         *
         * Plan to fix in future SDK release
         */
        // SemaphoreP_pend(streamStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

#ifdef DEBUG_TRX_TIMING
        GPIO_toggle(CONFIG_GPIO_RLED);
#endif // DEBUG_TRX_TIMING

        /* Submit the TX command to the TRX */
        status = TRX_Host_submitCmd(trxHostHandle, TX_CMD_SLOT);
        while(TRX_Host_Success != status);

        /* Wait for TX to complete and status to be available */
        SemaphoreP_pend(txCmdStatusAvailableSem, SemaphoreP_WAIT_FOREVER);

#ifdef DEBUG_TRX_TIMING
        GPIO_toggle(CONFIG_GPIO_RLED);
#endif // DEBUG_TRX_TIMING

        /* Update #packets sent*/
        menu_updateTxScreen((uint32_t)(seqNumber++));

        /* Reset seqNumber */
//        if(seqNumber >= 100)
//        {
//            seqNumber = 0;
//        }

#ifdef DEBUG_TRX_TIMING
        GPIO_toggle(CONFIG_GPIO_RLED);
#endif // DEBUG_TRX_TIMING
    }

//    packetCount = 0;
    return TestResult_Finished;
}
