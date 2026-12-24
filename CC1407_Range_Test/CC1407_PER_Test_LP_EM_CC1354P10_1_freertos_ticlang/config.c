/*
 * Copyright (c) 2016-2018, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/***** Includes *****/

/* Application specific Header files */
#include "config.h"

/*
Data rate table for FSK
*/
DataRateTableEntry config_dataRateTable_fsk[] =
{
    { "50 kbps  ", 50000 },    // RfSetup_Fsk 50 Kbps
    { "300 kbps ", 300000 },   // RfSetup_Fsk 300 Kbps
    { "", 0xFFFFFFFF } // Freq of 0xFFFFFFFF indicates the end of the table
};

/*
Data rate table for OFDM
*/
DataRateTableEntry config_dataRateTable_ofdm[] =
{
    { "300 kbps ", 300000 },   // RfSetup_Ofdm 300 Kbps
    { "2400 kbps", 2400000 },  // RfSetup_Ofdm 2400 Kbps
    { "", 0xFFFFFFFF } // Freq of 0xFFFFFFFF indicates the end of the table
};

/*
Data rate table for OFDM-LR
*/
DataRateTableEntry config_dataRateTable_ofdmlr[] =
{
    { "0.69 kbps", 690 },   // RfSetup_Ofdmlr 8.33 Kbps, 1/2-rate FEC, (6,1)-DSSS
    { "", 0xFFFFFFFF } // Freq of 0xFFFFFFFF indicates the end of the table
};

/*
Data rate table look up. Maps data rate table to specific RF Mode
*/
DataRateTableEntry* config_dataRateTable_Lut[] =
{
    config_dataRateTable_ofdm,  // RfSetup_Ofdm
    config_dataRateTable_fsk,   // RfSetup_Fsk
    config_dataRateTable_ofdmlr // RfSetup_Ofdmlr
};

/*
Frequency table for sub1G
*/
FrequencyTableEntry config_frequencyTable_sub1[] =
{
    { "863.1  ", 863100 },
    { "902.2  ", 902200 },
    { "", 0xFFFFFFFF } // Freq of 0xFFFFFFFF indicates the end of the table
};

/*
Frequency table look up. Maps Frequency table to specific RF Mode
*/
FrequencyTableEntry* config_frequencyTable_Lut[] =
{
    config_frequencyTable_sub1,   // RfSetup_Ofdm
    config_frequencyTable_sub1    // RfSetup_Fsk
};

const char* const config_rfSetupLabels[] =
{
    "OFDM   ",
    "FSK    ",
    "OFDM-LR"
};

const char* const config_testmodeLabels[] =
{
    "Rx",
    "Tx"
};

const uint32_t config_packetCountTable[] =
{
    10,
    100,
    1000
};

/*
Payload length table for Wi-Sun OFDM/FSK
*/
PayloadLengthTableEntry config_payloadLengthTable_wisun[] =
{
    { "30  ", 30 },
    { "100 ", 100 },
    { "300 ", 300 },
    { "1500", 1500 },
    { "", 0xFFFFFFFF } // 0xFFFFFFFF indicates the end of the table
};

/*
Payload length table for OFDM-LR
*/
PayloadLengthTableEntry config_payloadLengthTable_ofdmlr[] =
{
    { "10  ", 10 },
    { "30  ", 30 },
    { "", 0xFFFFFFFF } // 0xFFFFFFFF indicates the end of the table
};

/*
Payload length table look up. Maps payload length table to specific RF Mode
*/
PayloadLengthTableEntry* config_payloadLengthTable_Lut[] =
{
    config_payloadLengthTable_wisun,  // RfSetup_Ofdm
    config_payloadLengthTable_wisun,  // RfSetup_Fsk
    config_payloadLengthTable_ofdmlr  // RfSetup_Ofdmlr
};


const uint8_t config_NrOfPacketCounts = (sizeof(config_packetCountTable)/sizeof(uint32_t));
