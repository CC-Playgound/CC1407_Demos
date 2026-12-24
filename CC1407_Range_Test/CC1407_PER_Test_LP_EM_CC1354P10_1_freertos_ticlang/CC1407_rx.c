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

/* TI Drivers */
#include <ti/drivers/GPIO.h>
#include <ti/drivers/dpl/SemaphoreP.h>
#include <ti/drivers/Power.h>
#include <ti/drivers/power/PowerCC26XX.h>
#include <ti/drivers/dpl/ClockP.h>

/* Board Header files */
#include "ti_drivers_config.h"

/* TRX RF Header files */
#include <ti/trx/TRX.h>
#include <ti/trx/host/trx_host.h>
#include <ti/trx/host/hal/platform.h>

/* Application specific Header files */
#include "menu.h"
#include "config.h"

// LRF register configurations
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_hash.h"

#include "CC1407_common.h"

/***** Defines *****/

/* Maximum payload in a receive operation */
#define RX_PAYLOAD_LENGTH   (1500U)

/* The data received will contain both timestamp (4B) and RSSI (1B) information. */
#define RSSI_SIZE_BYTES         (1U)
#define TIMESTAMP_SIZE_BYTES    (4U)

/* Total size of data that can be received including HEADER + PAYLOAD + RSSI + TIMESTAMP */
#define RX_PACKET_LENGTH    (sizeof(TRX_PayloadHeader) + RX_PAYLOAD_LENGTH + RSSI_SIZE_BYTES + TIMESTAMP_SIZE_BYTES)

/* Slot for the RX cmd. Can be anything in the range 0, TRX_MAX_NUM_COMMANDS excluding TRX_MAX_NUM_COMMANDS */
#define RX_CMD_SLOT_WISUN     (1U)
#define RX_CMD_SLOT_OFDMLR    (2U)

/* ID of the packet data payload on the TRX. Can be anything in the range 0, TRX_MAX_STREAMS inclusive */
#define RX_STREAM_ID_WISUN    (1U)
#define RX_STREAM_ID_OFDMLR   (2U)

/* Specifies how many packet intervals constitute a Rx Timer timeout interval */
#define RX_TIMEOUT_NPKTS      (5U)

/* Specifies the tolerance, in percentage, of the permissible drift in packet interval */
#define PKT_INTERVAL_TOL      (2U)

#define NFRACBITS             (9U)   // 32 - ceil(log2(4000000)) - 1

#define LOG2_100MILLION       (27)  // ceil(log2(10^8)=26.575424759098897) = 27

/* Actual measured unit for time stamp */
#define TRX_ACTUAL_TICKS_PER_US    (4U)

#ifndef DEBUG_TRX_TIMING
#define DEBUG_TRX_TIMING 1
#endif

/***** Prototypes *****/

static void packetRxTimeoutClkCallback(uintptr_t arg);

static void rxCallback(TRX_Host_Handle handle, uintptr_t pCmdStoreOrData,
                             TRX_Request *request, uint64_t events, uintptr_t arg);

static void rx_resetVariables(void);

static void calculatePktInterval(uintptr_t pCmdStoreOrData);

static void processRxData(uintptr_t pCmdStoreOrData);

/***** Variable declarations *****/

/* Global RX command */
TRX_Request_CommandStore cmdRxWisun;
TRX_Request_CommandStore cmdRxOfdmlr;

/* Receive buffer */
uint8_t rxBufferWisun[RX_PACKET_LENGTH] = {0};
uint8_t rxBufferOfdmlr[RX_PACKET_LENGTH] = {0};

/* RX packet counter */
uint32_t cntRxPackets = 0;

/* Packet counter offset */
static uint16_t pktSeqNumOffset = 0;

static ApplicationConfig localConfig;

/* State of packet interval calculation */
typedef enum
{
    RxStatus_Not_Started = 0,
    RxStatus_PktIntCal_Ongoing,
    RxStatus_PktIntCal_Done,
    RxStatus_PER_Ongoing,
    RxStatus_PER_Finished
} RxStatus;

/* Use the first 2 received packets to calculate packet interval */
static RxStatus CurrRxStatus = RxStatus_Not_Started;

/* Rx statistics */
static int8_t* rssi;
static volatile bool bFirstPacket = true, bSecondPacket = true;
static volatile bool packetReceived = false, bPacketsLost = false;
static volatile uint16_t nRxPkts = 0, nMissPkts = 0, nExpPkts = 0;
static volatile uint32_t throughputI = 0, throughputQ = 0;
static volatile uint32_t timestampOffset = 0; //uint16_t timestampOffset = 0;
static uint16_t nRxTimeouts = 0;
static uint32_t startTime = 0, endTime = 0;
static uint32_t currTimerVal = 0, rxTimeoutVal = 0;
static uint32_t deltaTimeUs = 0;
static uint32_t deltaTimePacket = 0;
static uint32_t deltaTimePacketUs = 0;
static uint32_t pktIntervalUs = 0;
static uint32_t pktIntervalEstUs  = 0;
static uint32_t nBits = 0;

/* Rx metrics */
static rx_metrics rxMetrics = {
    .packetsReceived = 0,
    .packetsMissed   = 0,
    .packetsCrcErr   = 0,
    .packetsExpected = 0,
    .nRxTimeouts     = 0,
    .nPktsPerTimeout = 0,
    .rssi            = 0,
    .throughput      = 0
};

/* Clock for Rx timeout */
static ClockP_Struct packetRxTimeoutClkStruct;
static ClockP_Handle packetRxTimeoutClkHandle = NULL;

/******* Callbacks *******/

/* Callback function executed when the clock expires */
static void packetRxTimeoutClkCallback(uintptr_t arg)
{
    nExpPkts  += RX_TIMEOUT_NPKTS;
    nMissPkts += RX_TIMEOUT_NPKTS;
    nRxTimeouts++;
    bPacketsLost = true;

    /* Update timeout metrics */
    if(nExpPkts < localConfig.packetCount)
    {
        /* The clock event is one-shot */
        if(ClockP_isActive(packetRxTimeoutClkHandle) == true)
        {
            ClockP_stop(packetRxTimeoutClkHandle);
        }
        /* ClockP timeout in 10us while rxTimeoutVal in 1/4us */
        ClockP_setTimeout(packetRxTimeoutClkHandle,
                          rxTimeoutVal / TRX_ACTUAL_TICKS_PER_US / ClockP_getSystemTickPeriod());
        ClockP_start(packetRxTimeoutClkHandle);
    }
    else // nExpPkts >= localConfig.packetCount
    {
        /* There should be no more packets beyond this point, these are
         * the final metrics
         */
        nMissPkts  = localConfig.packetCount - nRxPkts;
        nExpPkts   = localConfig.packetCount;
    }
}

/**
 * @brief Callback for handling various events generated due to the RX command
 *
 * This callback is registered when storing the command (TRX_Host_storeCmds) or when registering the RX stream.
 *
 * @note The infinite loops below are placeholders for error recovery logic.
 *       The error handling recommendations are provided in the comments.
 */
static void rxCallback(TRX_Host_Handle handle, uintptr_t pCmdStoreOrData,
                       TRX_Request *request, uint64_t events, uintptr_t arg)
{
    /* Handle status error event - occurs when an operation fails */
    if(TRX_EventLastStatusError & events)
    {
        /* An error occurred during command or stream operation. */
        TRX_Request_LastStatus *pLastStatus = (TRX_Request_LastStatus *)request;

        if (pLastStatus->status == TRX_STATUS_INVALID_PARAM)
        {
           /* Causes for the error:
            *   Invalid slot provided. The slot might be out of range.
            *   Invalid RX parameters.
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

    /* Handle command status event - occurs when RX command finishes */
    if(TRX_EventCmdStatus & events)
    {
        TRX_Request_CommandStatus *pCmdStatusRequest = (TRX_Request_CommandStatus *)request;
        TRX_CommandStatus cmdStatus = pCmdStatusRequest->status;

        /* Check if the command finished successfully or with an error */
        /* RxErr means the received packet failed e.g. the CRC check. This is expected
         * (bit errors, collisions, stray packets from other systems) and must not halt RX.
         * If no further command is chained, the RX command has ended: wake up the main
         * thread so it can submit RX again. */
        if(TRX_CommandStatus_RxErr == cmdStatus)
        {
            if(TRX_EventFinalCmdStatus & events)
            {
//                rxMetrics.packetsCrcErr++;
            }
        }
        else if(TRX_CommandStatus_Finished != cmdStatus)
        {
            /* RX command exited unexpectedly. Possible reasons:
             * - TRX_CommandStatus_GracefulStopTimeout: RX timeout occurred
             * - TRX_CommandStatus_GracefulStopApi: Stopped via API call
             * - TRX_CommandStatus_HardStopApi: Hard stopped via API
             * - TRX_CommandStatus_RxErr: RX error occurred
             * - TRX_CommandStatus_Error_RxBufferCorruption: Buffer corruption
             * - TRX_CommandStatus_Error_RxFifo: FIFO error
             *
             * In a typical application, you would handle these errors appropriately,
             * such as restarting the RX operation or logging the error.
             */
            TRX_Request_CommandStatus_Params_Rx *pRxParams;

            if(TRX_CommandStatus_GracefulStopApi == cmdStatus)
            {
                /* If PER is ongoing collect the metrics */
                if(CurrRxStatus == RxStatus_PER_Ongoing)
                {
                    // Use the pRxParams to check status of the data (e.g. crc ok, header ok, etc)
                    pRxParams = (TRX_Request_CommandStatus_Params_Rx *)&(pCmdStatusRequest->params);
                    rxMetrics.packetsCrcErr = pRxParams->num_header_ok - pRxParams->num_crc_ok;
                }
                /* Signal that storing the command is complete */
                SemaphoreP_post(cmdStoreCompleteSem);
            }
            /* Stop due to Rx timeout */
            else if(TRX_CommandStatus_GracefulStopTimeout == cmdStatus)
            {
                // Use the pRxParams to check status of the data (e.g. crc ok, header ok, etc)
                pRxParams = (TRX_Request_CommandStatus_Params_Rx *)&(pCmdStatusRequest->params);
                rxMetrics.packetsCrcErr = pRxParams->num_header_ok - pRxParams->num_crc_ok;
                CurrRxStatus = RxStatus_PER_Finished;
            }
            else
            {
                while(1);
            }
        }
    }

    /* Handle command store complete event - occurs when command is stored on TRX (TRX_Host_storeCmds)*/
    if(TRX_EventCmdStoreComplete & events)
    {
        /* Signal that storing the command is complete */
        SemaphoreP_post(cmdStoreCompleteSem);
    }

    /* Handle buffer overflow event - occurs when received data exceeds buffer size */
    if(TRX_EventStreamStoreOverflow & events)
    {
        /* RX buffer wasn't big enough to hold the received packet.
         * This should not happen in normal operation.
         *
         * To fix: Increase RX_PACKET_LENGTH to accommodate larger packets.
         * In a typical application, you would log this error and potentially
         * discard the packet or resize the buffer dynamically.
         */
        while(1);
    }

    /* Handle data received event - occurs when a packet is successfully received */
    if(TRX_EventFinalStreamStoreReceived & events)
    {
        /* Packet data structure:
         * +----------+---------+----------+----------------+
         * | hdr (4B) | payload | rssi(1B) | timestamp (4B) |
         * +----------+---------+----------+----------------+
         */
        if((uintptr_t)NULL != pCmdStoreOrData)
        {
            /* Parse the received packet to extract header, payload, RSSI, and timestamp.
             * The packet data is located at pCmdStoreOrData:
             * - Header: First 4 bytes (TRX_PayloadHeader)
             * - Payload: Next N bytes (length specified in header)
             * - RSSI: 1 byte after payload (signed int8_t value in dBm)
             * - Timestamp: 4 bytes after RSSI (uint32_t value)
             *
             * Example of how to access the data:
             *   TRX_PayloadHeader *header = (TRX_PayloadHeader *)pCmdStoreOrData;
             *   uint8_t *payload = (uint8_t *)header + sizeof(TRX_PayloadHeader);
             *   int8_t *rssi = (int8_t *)(payload + header->length);
             *   uint32_t *timestamp = (uint32_t *)(rssi + RSSI_SIZE_BYTES);
             */

            /* Toggle LED to indicate packet received */
            GPIO_toggle(CONFIG_GPIO_GLED);

#ifdef DEBUG_TRX_TIMING
//            GPIO_write(CONFIG_GPIO_RLED, 1);
#endif // DEBUG_TRX_TIMING

            if(CurrRxStatus == RxStatus_PktIntCal_Ongoing)
            {
                /* Use the first 2 received packets to calculate packet interval */
                calculatePktInterval(pCmdStoreOrData);
            }
            else
            {
                /* Calculate PER from received data */
                processRxData(pCmdStoreOrData);
            }

#ifdef DEBUG_TRX_TIMING
//            GPIO_toggle(CONFIG_GPIO_RLED);
#endif // DEBUG_TRX_TIMING
        }
    }
}

/***** Function declarations *****/

/* Reset all the volatile variables */
static void rx_resetVariables(void)
{
    packetReceived = false;
    bFirstPacket = bSecondPacket =  true;
    bPacketsLost = false;
    nBits = nRxPkts = nMissPkts = nExpPkts = 0;
    nRxTimeouts = 0;
    startTime = endTime = 0;
    deltaTimeUs = deltaTimePacket = deltaTimePacketUs = 0;
    pktIntervalUs = 0;
    throughputI = throughputQ = 0;
    pktSeqNumOffset = 0;

    if(CurrRxStatus == RxStatus_PER_Finished)
    {
        pktIntervalEstUs = 0;
    }
}

/* Process Rx data and calculate packet interval */
static void calculatePktInterval(uintptr_t pCmdStoreOrData)
{
    uint16_t payloadLength    = 0;
    uint16_t pktSeqNum        = 0;
    uint16_t secondPktSeqNum  = 0;
    static uint16_t firstPktSeqNum = 0;

    /* Packet data structure:
     * +----------+---------+----------+----------------+
     * | hdr (4B) | payload | rssi(1B) | timestamp (4B) |
     * +----------+---------+----------+----------------+
     */

    /* Parse the received packet to extract header, payload, RSSI, and timestamp.
     * The packet data is located at pCmdStoreOrData:
     * - Header: First 4 bytes (TRX_PayloadHeader)
     * - Payload: Next N bytes (length specified in header)
     * - RSSI: 1 byte after payload (signed int8_t value in dBm)
     * - Timestamp: 4 bytes after RSSI (uint32_t value)
     *
     * Example of how to access the data:
     *   TRX_PayloadHeader *header = (TRX_PayloadHeader *)pCmdStoreOrData;
     *   uint8_t *payload = (uint8_t *)header + sizeof(TRX_PayloadHeader);
     *   int8_t *rssi = (int8_t *)(payload + header->length);
     *   uint32_t *timestamp = (uint32_t *)(rssi + RSSI_SIZE_BYTES);
     */

    /* Extract data */
    TRX_PayloadHeader *header = (TRX_PayloadHeader *)pCmdStoreOrData;
    uint8_t *payload = (uint8_t *)header + sizeof(TRX_PayloadHeader);
    payloadLength = header->length;
    rssi = (int8_t *)(payload + payloadLength);
    uint16_t TxPktSeqNum = ((uint16_t)payload[0] << 8) | payload[1];
    uint32_t *timestamp = (uint32_t *)(rssi + RSSI_SIZE_BYTES);

    /* Tx side sends infinitely with seq number 1 to 65535 */
    if(bFirstPacket)
    {
        /* Record the seq number from the first packet as pktSeqNumOffset */
        pktSeqNumOffset = TxPktSeqNum;
    }

    pktSeqNum = TxPktSeqNum - pktSeqNumOffset;
    if(pktSeqNum >= localConfig.packetCount)
    {
        /* TX off, Spurious packets received greater than the configured
         * packet count
         * _          _            _
         * V  OFF     V  ON <----  V  ON
         * |          |            |
         * TX         RX (PC=10)   Rogue TX
         *            ^
         *            +---+---+---+---+---+
         *            | 11| 12| 13| 14| 15| <---RX should ignore these
         *            +---+---+---+---+---+     packets
         */
        return;
    }

    if(bFirstPacket)
    {
        firstPktSeqNum = pktSeqNum;
        startTime = *timestamp;
        /* Lock out this read after the first packet */
        bFirstPacket = false;
    }
    else
    {
        endTime = *timestamp;
        /* Calculate the delta between two consecutive packets */
        deltaTimePacket   = endTime - startTime;
        deltaTimePacketUs = deltaTimePacket/TRX_ACTUAL_TICKS_PER_US;

        if(bSecondPacket)
        {
            /* the division by (secondPktSeqNum - firstPktSeqNum) ensures
             * that we get the delta time for one packet, even if we miss
             * any of the starting packets
             *
             * +---+---+---+      +---+---+---+---+    +---+---+---+
             * | 0 |   | 2 |   OR | 0 |   |   | 3 | OR |   | 1 | 2 |
             * +---+---+---+      +---+---+---+---+    +---+---+---+
             * <--delT->   ^      <--delT----->   ^        <dT>    ^
             *             |                      |                |
             *       packet interval = delT/2     |                |
             *                    packet interval = delT/3         |
             *                                     packet interval = delT/1
             */
            secondPktSeqNum = pktSeqNum;
            pktIntervalUs = deltaTimePacketUs/(secondPktSeqNum - firstPktSeqNum);
            rxTimeoutVal = RX_TIMEOUT_NPKTS * deltaTimePacket/(secondPktSeqNum - firstPktSeqNum);
            pktIntervalEstUs  = (uint32_t)((float)(1 + PKT_INTERVAL_TOL/100.0) * (float)pktIntervalUs);
            /* Lock out this calculation after the second packet */
            bSecondPacket = false;

            /* Notify the main loop */
            CurrRxStatus = RxStatus_PktIntCal_Done;
        }
    }
}

/* Process Rx data and calculate the metrics */
static void processRxData(uintptr_t pCmdStoreOrData)
{
    uint16_t payloadLength    = 0;
    uint16_t pktSeqNum        = 0;
    uint16_t secondPktSeqNum  = 0;
    uint16_t nExpPktsLocal    = nExpPkts;
    uint32_t nFracBits        = 0;
    uint32_t nBitsDeltaTimeUs = 0;
    static uint16_t firstPktSeqNum = 0;

    /* Packet data structure:
     * +----------+---------+----------+----------------+
     * | hdr (4B) | payload | rssi(1B) | timestamp (4B) |
     * +----------+---------+----------+----------------+
     */

    /* Parse the received packet to extract header, payload, RSSI, and timestamp.
     * The packet data is located at pCmdStoreOrData:
     * - Header: First 4 bytes (TRX_PayloadHeader)
     * - Payload: Next N bytes (length specified in header)
     * - RSSI: 1 byte after payload (signed int8_t value in dBm)
     * - Timestamp: 4 bytes after RSSI (uint32_t value)
     *
     * Example of how to access the data:
     *   TRX_PayloadHeader *header = (TRX_PayloadHeader *)pCmdStoreOrData;
     *   uint8_t *payload = (uint8_t *)header + sizeof(TRX_PayloadHeader);
     *   int8_t *rssi = (int8_t *)(payload + header->length);
     *   uint32_t *timestamp = (uint32_t *)(rssi + RSSI_SIZE_BYTES);
     */

    /* Extract data */
    TRX_PayloadHeader *header = (TRX_PayloadHeader *)pCmdStoreOrData;
    uint8_t *payload = (uint8_t *)header + sizeof(TRX_PayloadHeader);
    payloadLength = header->length;
    rssi = (int8_t *)(payload + payloadLength);
    uint16_t TxPktSeqNum = ((uint16_t)payload[0] << 8) | payload[1];
    uint32_t *timestamp = (uint32_t *)(rssi + RSSI_SIZE_BYTES);

    /* Tx side sends infinitely with seq number 1 to 65535 */
    if(bFirstPacket)
    {
        /* Record the seq number from the first packet as pktSeqNumOffset */
        pktSeqNumOffset = TxPktSeqNum;
    }

    pktSeqNum = TxPktSeqNum - pktSeqNumOffset;
    if(pktSeqNum >= localConfig.packetCount)
    {
        /* TX off, Spurious packets received greater than the configured
         * packet count
         * _          _            _
         * V  OFF     V  ON <----  V  ON
         * |          |            |
         * TX         RX (PC=10)   Rogue TX
         *            ^
         *            +---+---+---+---+---+
         *            | 11| 12| 13| 14| 15| <---RX should ignore these
         *            +---+---+---+---+---+     packets
         */
        return;
    }
    if(pktSeqNum <= (nExpPktsLocal + RX_TIMEOUT_NPKTS))
    {
        /* No missing packets (pktSeqNum == nExpPkts)
         * +---+---+---+---+---+
         * | 0 | 1 | 2 | 3 | 4 |
         * +---+---+---+---+---+
         *          ^
         *          |
         *          pktSeqNum = nExpPkts = 2
         *          nExpPkts   = pktSeqNum + 1  = 3
         *
         * Missing packets
         * ((pktSeqNum < (nExpPkts + RX_TIMEOUT_NPKTS (5))) &&
         *  (pktSeqNum > nExpPkts))
         *
         * +---+---+                     +---+---+---+
         * | 0 | 1 |<---miss #2 to 4 --> | 5 | 6 | 7 |
         * +---+---+                     +---+---+---+
         *                               ^
         *                               |
         *                               pktSeqNum = 5
         *                               nExpPkts = 2
         *                               pktSeqNum < (nExpPkts + 5)
         *                               { nMissPkts += pktSeqNum - nExpPkts
         *                                  nExpPkts   = pktSeqNum + 1 }
         *
         * Catch duplicate packets interferer
         * ((pktSeqNum < (nExpPkts + RX_TIMEOUT_NPKTS (5))) &&
         *  (pktSeqNum < nExpPkts))
         * +---+---+---+---+---+---+---+---+---+
         * | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 6 | 8 |
         * +---+---+---+---+---+---+---+---+---+
         *                              ^
         *                              |
         *                              pktSeqNum = 6
         *                              nExpPkts  = 7
         *                              pktSeqNum < (nExpPkts + 5)
         *                              { nMissPkts  = nMissPkts + 1
         *                                nExpPkts   = nExpPkts + 1 }
         */
        if(pktSeqNum >= nExpPktsLocal)
        {
            nMissPkts += (pktSeqNum - nExpPktsLocal);
            nExpPktsLocal = pktSeqNum + 1;
        }
        else // pktSeqNum < nExpPkts
        {
            nMissPkts = nMissPkts + 1;
            nExpPktsLocal = nExpPktsLocal + 1;
        }
    }
    else if (pktSeqNum > (nExpPktsLocal + RX_TIMEOUT_NPKTS))
    {
        /* Catch spurious packets
         * (pktSeqNum > nExpPkts + RX_TIMEOUT_NPKTS(5))
         * +---+---+                      +----+---+---+
         * | 0 | 1 | <---miss #2 to 5 --> | 255| 7 | 8 |
         * +---+---+                      +----+---+---+
         *                                ^     ^
         *                                |     |
         *                                pktSeqNum = 255
         *                                nExpPkts  = 2
         *                                pktSeqNum > (nExpPkts + RX_TIMEOUT_NPKTS(5))
         *                                { nMissPkts++ (1)
         *                                  nExpPkts++  (3) }
         *                                      |
         *                                      |
         *                                      pktSeqNum = 7
         *                                      nExpPkts  = 3
         *                                      pktSeqNum < (nExpPkts + RX_TIMEOUT_NPKTS(5))
         *                                      { nMissPkts += (pktSeqNum - nExpPkts) (5)
         *                                        nExpPkts   = pktSeqNum +  1 (8) }
         *
         * In this case a spurious packet #255 replaced packet #6, this
         * packet was discarded and the number of missing packets
         * incremented by 1. However, the packets #2 to 5 that were lost to
         * interference were not counted. When the next legitimate packet
         * in sequence, #7, arrives the packets missing due to interference
         * will be accounted for
         *
         * Look for Drift in expected Sequence Number
         * If the total accumulated time (for N-1 packets up to this point)
         * divided by the packet sequence number (N-1) is less than 1
         * packet interval (+PKT_INTERVAL_TOL%) then the packet is not
         * spurious
         *
         */
        if((deltaTimeUs / pktSeqNum) > pktIntervalEstUs)
        {
            nExpPktsLocal++;
            nMissPkts++;
            bPacketsLost = true;

            /* Set the clock timeout value if all packets have not been
             * received. Only do this after two packets were received, and
             * the packet interval is determined; additionally if the clock
             * timer were already started it must be disabled before
             * starting a new clock
             */
            if((nExpPktsLocal < localConfig.packetCount) && (bSecondPacket == false))
            {
                if(ClockP_isActive(packetRxTimeoutClkHandle) == true)
                {
                    ClockP_stop(packetRxTimeoutClkHandle);
                }
                /* ClockP timeout in 10us while rxTimeoutVal in 1/4us */
                ClockP_setTimeout(packetRxTimeoutClkHandle,
                                  rxTimeoutVal / TRX_ACTUAL_TICKS_PER_US / ClockP_getSystemTickPeriod());
                ClockP_start(packetRxTimeoutClkHandle);
            }
            nExpPkts = nExpPktsLocal;
            return;
        }
        else
        {
            nExpPktsLocal   = pktSeqNum + 1;
        }
    }

    /* Stop the clock only if a legitimate packet is received */
    if(ClockP_isActive(packetRxTimeoutClkHandle) == true)
    {
        ClockP_stop(packetRxTimeoutClkHandle);
    }

    if(bFirstPacket)
    {
        firstPktSeqNum = pktSeqNum;
        startTime = *timestamp;
        /* Lock out this read after the first packet */
        bFirstPacket = false;
    }
    else
    {
        endTime = *timestamp;
        /* Calculate the delta between two consecutive packets */
        deltaTimePacket   = endTime - startTime;
        deltaTimePacketUs = deltaTimePacket/TRX_ACTUAL_TICKS_PER_US;
        /* Set current packet time stamp as the start time for the next
         * delta calculation
         */
        startTime    = endTime;
        deltaTimeUs += deltaTimePacketUs;
#if defined(__TI_COMPILER_VERSION__)
        nFracBits   = _norm(deltaTimeUs);
#elif defined(__IAR_SYSTEMS_ICC__)
        nFracBits   = __CLZ(deltaTimeUs);
#elif defined(__ti_version__)
        nFracBits   = __builtin_clz(deltaTimeUs);
#elif defined(__GNUC__)
        nFracBits   = __builtin_clz(deltaTimeUs);
#else
#error This compiler is not supported.
#endif
        nBitsDeltaTimeUs = 32UL - nFracBits;

        if(nBitsDeltaTimeUs >= LOG2_100MILLION)
        {
            // deltaTimeUs is two orders of magnitude larger that 10^6
            // Throughput_I = (N_bits * 2^nFracBits)/(delT_us/10^6))
            //              = Throughput_I / 2^nFracBits
            // Shift N_bits up to occupy the MSbs and then divide by
            // (delT_us/10^6) which is at least 6 bits wide
            //   log2(1e8)-log2(1e6) = 6.643856189774724
            throughputI = (nBits << nFracBits)/ (deltaTimeUs / 1000000UL);
            throughputQ = throughputI & ((1 << nFracBits) - 1);
            throughputI = throughputI >> nFracBits;
        }
        else
        {
            // deltaTimeUs is smaller or comparable to 10^8
            // Throughput_I = (N_bits * 2^NFRAC)/(delT_us/10^6)
            //              = (N_bits)* (round(10^6*2^NFRAC)/delT_us)
            //              = (N_bits)* ((10^6*2^NFRAC + delT_us/2)/delT_us)
            //              = Throughput_I / 2^nFracBits
            throughputI = nBits * (((1000000UL << NFRACBITS) + (deltaTimeUs >> 1))/deltaTimeUs);
            throughputQ = throughputI & ((1 << NFRACBITS) - 1);
            throughputI = throughputI >> NFRACBITS;
        }

        /* Start the clock to timeout after NPKTS_TIMEOUT packet
         * intervals
         */
        if(bSecondPacket)
        {
            /* the division by (secondPktSeqNum - firstPktSeqNum) ensures
             * that we get the delta time for one packet, even if we miss
             * any of the starting packets
             *
             * +---+---+---+      +---+---+---+---+    +---+---+---+
             * | 0 |   | 2 |   OR | 0 |   |   | 3 | OR |   | 1 | 2 |
             * +---+---+---+      +---+---+---+---+    +---+---+---+
             * <--delT->   ^      <--delT----->   ^        <dT>    ^
             *             |                      |                |
             *       packet interval = delT/2     |                |
             *                    packet interval = delT/3         |
             *                                     packet interval = delT/1
             */
            secondPktSeqNum = pktSeqNum;
            /* Lock out this calculation after the second packet */
            bSecondPacket = false;
        }

        /* Set the clock timeout value if all packets have not been received*/
        if(nExpPktsLocal < localConfig.packetCount)
        {
            if(ClockP_isActive(packetRxTimeoutClkHandle) == true)
            {
                ClockP_stop(packetRxTimeoutClkHandle);
            }
            /* ClockP timeout in 10us while rxTimeoutVal in 1/4us */
            ClockP_setTimeout(packetRxTimeoutClkHandle,
                              rxTimeoutVal / TRX_ACTUAL_TICKS_PER_US / ClockP_getSystemTickPeriod());
            ClockP_start(packetRxTimeoutClkHandle);
        }
    }
    nBits        += (payloadLength << 3);

    /* Update packet metrics each time a good packet is received */
    nRxPkts++;
    nMissPkts = (nExpPktsLocal - nRxPkts);
    nExpPkts = nExpPktsLocal;
    packetReceived = true;
}

/* Runs the receiving part of the test application and returns a result. */
TestResult rx_CC1407_runRxTest(const ApplicationConfig* config)
{
    TRX_Host_Status status;
    TestResult testResult;

    rxMetrics.packetsCrcErr = 0;
    rxMetrics.nPktsPerTimeout = 0;
    rxMetrics.nRxTimeouts = 0;
    rxMetrics.packetsExpected = 0;
    rxMetrics.packetsMissed = 0;
    rxMetrics.packetsReceived = 0;
    rxMetrics.rssi = 0;
    rxMetrics.throughput = 0;

    if (config == NULL)
    {
        while(1);
    }
    memcpy((void *)&localConfig, config, sizeof(ApplicationConfig));

    /* Avoid duplicated call for ClockP_construct */
    if(packetRxTimeoutClkHandle == NULL)
    {
        /* Initialize Rx timeout clock */
        ClockP_Params packetRxTimeoutClkParams;
        ClockP_Params_init(&packetRxTimeoutClkParams);

        packetRxTimeoutClkParams.period = 0;        // One-shot clock
        packetRxTimeoutClkParams.startFlag = false; // Start later
        packetRxTimeoutClkParams.arg = 0;           // Optional argument passed to callback

        packetRxTimeoutClkHandle = ClockP_construct(&packetRxTimeoutClkStruct,
                                                    packetRxTimeoutClkCallback,
                                                    rxTimeoutVal / TRX_ACTUAL_TICKS_PER_US / ClockP_getSystemTickPeriod(),
                                                    &packetRxTimeoutClkParams);
        if (packetRxTimeoutClkHandle == NULL)
        {
            /* Handle error */
            while(1);
        }
    }

    if(config->rfSetup == RfSetup_Trx_Ofdm)
    {
        cmdRxWisun.slot = RX_CMD_SLOT_WISUN;
        cmdRxWisun.params.rx.modem = TRX_RadioCommand_Modem_OFDM;
        cmdRxWisun.params.rx.phy0.config_id = RF_CONFIG_ID_WISUN;
        cmdRxWisun.params.rx.stream_id = RX_STREAM_ID_WISUN;
        // Hard coded, need to change if data rate table is modified
        if(config->dataRateTable[config->dataRateIdx].dataRate == 300000)
        {
            // Option 3, MCS 4
            cmdRxWisun.params.rx.phy0.option_mask = TRX_PHY_FEATURE_OFDM_OPTION_3MCS16;
        }
        else if(config->dataRateTable[config->dataRateIdx].dataRate == 2400000)
        {
            // Option 1, MCS 6
            cmdRxWisun.params.rx.phy0.option_mask = TRX_PHY_FEATURE_OFDM_OPTION_1;
        }
        else
        {
            return TestResult_InvalidParam; // PHY not supported
        }

        /* Create an RX command */
        cmdRxWisun.cmd_id = TRX_RadioCommand_Receive;
        cmdRxWisun.enable_on_true = false;
        cmdRxWisun.enable_on_false = false;
        cmdRxWisun.enable_on_compare = false;
        cmdRxWisun.trigger = Command_Trigger_Immediate;
        cmdRxWisun.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
        cmdRxWisun.allow_delay = false;
        cmdRxWisun.params.rx.frequency = config->frequencyTable[config->frequencyIdx].frequency;
        cmdRxWisun.params.rx.enable_mdr = false;
        cmdRxWisun.params.rx.stream_early = true;
        cmdRxWisun.params.rx.timeout = 0;
        cmdRxWisun.params.rx.repeat = true;
        cmdRxWisun.params.rx.search_strategy = TRX_Rx_SearchStrategy_Sync;

        /* Register the RX buffer for received data for Wi-Sun PHY*/
        status = TRX_Host_registerRxStream(trxHostHandle,
                                           RX_STREAM_ID_WISUN,
                                           rxBufferWisun,
                                           sizeof(rxBufferWisun),
                                           rxCallback,
                                           TRX_EventFinalStreamStoreReceived);
        while(TRX_Host_Success != status);

        /* Store the RX command to the TRX */
        status = TRX_Host_storeCmds(trxHostHandle,
                                    &cmdRxWisun,
                                    1U,
                                    &cmdRxWisun,
                                    rxCallback,
                                    TRX_EventCmdStatus | TRX_EventFinalCmdStatus | TRX_EventCmdStoreComplete | TRX_EventCmdSubmitComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);
    }
    else if(config->rfSetup == RfSetup_Trx_Fsk)
    {
        cmdRxWisun.slot = RX_CMD_SLOT_WISUN;
        cmdRxWisun.params.rx.modem = TRX_RadioCommand_Modem_FSK;
        cmdRxWisun.params.rx.phy0.config_id = RF_CONFIG_ID_WISUN;
        cmdRxWisun.params.rx.stream_id = RX_STREAM_ID_WISUN;
        // Hard coded, need to change if data rate table is modified
        if(config->dataRateTable[config->dataRateIdx].dataRate == 50000)
        {
            // Mode 1b
            cmdRxWisun.params.rx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_1B;
        }
        else if(config->dataRateTable[config->dataRateIdx].dataRate == 300000)
        {
            // Mode 5
            cmdRxWisun.params.rx.phy0.option_mask = TRX_PHY_FEATURE_FSK_MODE_5;
        }
        else // 2400 kbps not supported by FSK PHY
        {
            return TestResult_InvalidParam; // PHY not supported
        }

        /* Create an RX command */
        cmdRxWisun.cmd_id = TRX_RadioCommand_Receive;
        cmdRxWisun.enable_on_true = false;
        cmdRxWisun.enable_on_false = false;
        cmdRxWisun.enable_on_compare = false;
        cmdRxWisun.trigger = Command_Trigger_Immediate;
        cmdRxWisun.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
        cmdRxWisun.allow_delay = false;
        cmdRxWisun.params.rx.frequency = config->frequencyTable[config->frequencyIdx].frequency;
        cmdRxWisun.params.rx.enable_mdr = false;
        cmdRxWisun.params.rx.stream_early = true;
        cmdRxWisun.params.rx.timeout = 0;
        cmdRxWisun.params.rx.repeat = true;
        cmdRxWisun.params.rx.search_strategy = TRX_Rx_SearchStrategy_Sync;

        /* Register the RX buffer for received data for Wi-Sun PHY*/
        status = TRX_Host_registerRxStream(trxHostHandle,
                                           RX_STREAM_ID_WISUN,
                                           rxBufferWisun,
                                           sizeof(rxBufferWisun),
                                           rxCallback,
                                           TRX_EventFinalStreamStoreReceived);
        while(TRX_Host_Success != status);

        /* Store the RX command to the TRX */
        status = TRX_Host_storeCmds(trxHostHandle,
                                    &cmdRxWisun,
                                    1U,
                                    &cmdRxWisun,
                                    rxCallback,
                                    TRX_EventCmdStatus | TRX_EventFinalCmdStatus | TRX_EventCmdStoreComplete | TRX_EventCmdSubmitComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);
    }
    else if(config->rfSetup == RfSetup_Trx_Ofdmlr)
    {
        cmdRxOfdmlr.slot = RX_CMD_SLOT_OFDMLR;
        cmdRxOfdmlr.params.rx.modem = TRX_RadioCommand_Modem_OFDM;
        cmdRxOfdmlr.params.rx.phy0.config_id = RF_CONFIG_ID_OFDMLR;
        cmdRxOfdmlr.params.rx.phy0.option_mask = 0;
        cmdRxOfdmlr.params.rx.stream_id = RX_STREAM_ID_OFDMLR;

        /* Create an RX command */
        cmdRxOfdmlr.cmd_id = TRX_RadioCommand_Receive;
        cmdRxOfdmlr.enable_on_true = false;
        cmdRxOfdmlr.enable_on_false = false;
        cmdRxOfdmlr.enable_on_compare = false;
        cmdRxOfdmlr.trigger = Command_Trigger_Immediate;
        cmdRxOfdmlr.conflict_policy = TRX_ConflictPolicy_AlwaysInterrupt;
        cmdRxOfdmlr.allow_delay = false;
        cmdRxOfdmlr.params.rx.frequency = config->frequencyTable[config->frequencyIdx].frequency;
        cmdRxOfdmlr.params.rx.enable_mdr = false;
        cmdRxOfdmlr.params.rx.stream_early = true;
        cmdRxOfdmlr.params.rx.timeout = 0;
        cmdRxOfdmlr.params.rx.repeat = true;
        cmdRxOfdmlr.params.rx.search_strategy = TRX_Rx_SearchStrategy_Sync;

        /* Register the RX buffer for received data for OFDM-LR PHY */
        status = TRX_Host_registerRxStream(trxHostHandle,
                                           RX_STREAM_ID_OFDMLR,
                                           rxBufferOfdmlr,
                                           sizeof(rxBufferOfdmlr),
                                           rxCallback,
                                           TRX_EventFinalStreamStoreReceived);
        while(TRX_Host_Success != status);

        /* Store the RX command to the TRX */
        status = TRX_Host_storeCmds(trxHostHandle,
                                    &cmdRxOfdmlr,
                                    1U,
                                    &cmdRxOfdmlr,
                                    rxCallback,
                                    TRX_EventCmdStatus | TRX_EventFinalCmdStatus | TRX_EventCmdStoreComplete | TRX_EventCmdSubmitComplete);
        while(TRX_Host_Success != status);
        SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);
    }
    else
    {
        return TestResult_InvalidParam; // PHY not supported
    }

    /* RX will repeat forever */
    while (1)
    {
        /* Packet interval calculation done */
        if(CurrRxStatus == RxStatus_PktIntCal_Done)
        {
            /* Stop current Rx command and start over with a timeout */
            if((config->rfSetup == RfSetup_Trx_Ofdm) || (config->rfSetup == RfSetup_Trx_Fsk))
            {
                status = TRX_Host_stopCmd(trxHostHandle, cmdRxWisun.slot, TRX_Command_StopType_Graceful);
            }
            else if(config->rfSetup == RfSetup_Trx_Ofdmlr)
            {
                status = TRX_Host_stopCmd(trxHostHandle, cmdRxOfdmlr.slot, TRX_Command_StopType_Graceful);
            }
            while(TRX_Host_Success != status);
            SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

            /* Set timeout value based on packet interval */
            if((config->rfSetup == RfSetup_Trx_Ofdm) || (config->rfSetup == RfSetup_Trx_Fsk))
            {
                cmdRxWisun.params.rx.timeout = pktIntervalUs * config->packetCount;
            }
            else if(config->rfSetup == RfSetup_Trx_Ofdmlr)
            {
                cmdRxOfdmlr.params.rx.timeout = pktIntervalUs * config->packetCount;
            }

            /* Reset all variables */
            rx_resetVariables();

            /* Start a new Rx with timeout calculated from packet interval */
            if((config->rfSetup == RfSetup_Trx_Ofdm) || (config->rfSetup == RfSetup_Trx_Fsk))
            {
                status = TRX_Host_storeCmds(trxHostHandle,
                                            &cmdRxWisun,
                                            1U,
                                            &cmdRxWisun,
                                            rxCallback,
                                            TRX_EventCmdStatus | TRX_EventFinalCmdStatus | TRX_EventCmdStoreComplete | TRX_EventCmdSubmitComplete);
            }
            else if(config->rfSetup == RfSetup_Trx_Ofdmlr)
            {
                status = TRX_Host_storeCmds(trxHostHandle,
                                            &cmdRxOfdmlr,
                                            1U,
                                            &cmdRxOfdmlr,
                                            rxCallback,
                                            TRX_EventCmdStatus | TRX_EventFinalCmdStatus | TRX_EventCmdStoreComplete | TRX_EventCmdSubmitComplete);
            }
            while(TRX_Host_Success != status);
            SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);

            CurrRxStatus = RxStatus_PER_Ongoing;

            /* Start the Rx timeout clock to refresh missing packets */
            /* ClockP timeout in 10us while rxTimeoutVal in 1/4us */
            ClockP_setTimeout(packetRxTimeoutClkHandle,
                              rxTimeoutVal / TRX_ACTUAL_TICKS_PER_US / ClockP_getSystemTickPeriod());
            ClockP_start(packetRxTimeoutClkHandle);
        }

        if(packetReceived || bPacketsLost)
        {
#ifdef DEBUG_TRX_TIMING
            GPIO_write(CONFIG_GPIO_RLED, 1);
#endif // DEBUG_TRX_TIMING

            bPacketsLost   = false;
            packetReceived = false;

            rxMetrics.packetsReceived = nRxPkts;
            rxMetrics.packetsMissed   = nMissPkts;
            rxMetrics.packetsExpected = nExpPkts;
            rxMetrics.nRxTimeouts     = nRxTimeouts;
            rxMetrics.rssi            = *rssi;
            rxMetrics.throughput      = throughputI;
        }

        if (menu_isButtonPressed() || (CurrRxStatus == RxStatus_PER_Finished))
        {
            /* If Rx is ongoing stop the radio */
            if(CurrRxStatus != RxStatus_PER_Finished)
            {
                if((config->rfSetup == RfSetup_Trx_Ofdm) || (config->rfSetup == RfSetup_Trx_Fsk))
                {
                    TRX_Host_stopCmd(trxHostHandle, cmdRxWisun.slot, TRX_Command_StopType_Graceful);
                }
                else if(config->rfSetup == RfSetup_Trx_Ofdmlr)
                {
                    TRX_Host_stopCmd(trxHostHandle, cmdRxOfdmlr.slot, TRX_Command_StopType_Graceful);
                }
                while(TRX_Host_Success != status);
                SemaphoreP_pend(cmdStoreCompleteSem, SemaphoreP_WAIT_FOREVER);
            }

            /* Stop the clock */
            if(ClockP_isActive(packetRxTimeoutClkHandle) == true)
            {
                ClockP_stop(packetRxTimeoutClkHandle);
            }

            if((nExpPkts >= config->packetCount))
            {
                testResult = TestResult_Finished;
            }
            else
            {
                testResult = TestResult_Aborted;
            }

            /* Calculate the final result
             * During Rx there is no way to tell CRC error from missing packets
             * Only after Rx is finished the actual missing packets can be calculated
             */
            rxMetrics.packetsMissed = rxMetrics.packetsMissed - rxMetrics.packetsCrcErr;

            /* Update screen including PER */
            menu_updateRxScreenWithPER(&rxMetrics);

            /* Reset all variables */
            rx_resetVariables();
            CurrRxStatus = RxStatus_PktIntCal_Ongoing;

            return(testResult);
        }

        /* Update the menu at last since it is time consuming */
        menu_updateRxScreen(&rxMetrics);

#ifdef DEBUG_TRX_TIMING
        GPIO_write(CONFIG_GPIO_RLED, 0);
#endif // DEBUG_TRX_TIMING
    };

    return TestResult_Finished;
}
