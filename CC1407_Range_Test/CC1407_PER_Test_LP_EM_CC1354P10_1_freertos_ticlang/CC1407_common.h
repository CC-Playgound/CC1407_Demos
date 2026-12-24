/*
 * Copyright (c) 2016-2019, Texas Instruments Incorporated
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

#ifndef CC1407_COMMON_H
#define CC1407_COMMON_H

/***** Includes *****/

/* TI Drivers */
#include <ti/drivers/dpl/SemaphoreP.h>

/* TRX Host Header files */
#include <ti/trx/host/trx_host.h>

// LRF register configurations
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_wisun_hash.h"
#include "rfconfig/BP_CC140XP_X_FE/rcl_settings_ofdmlr_8p33ksps_hash.h"

#include "menu.h"

#include "config.h"

/***** Defines *****/

/* ID of the PHY configuration on the TRX. Can be anything in the range 1, TRX_MAX_CONFIGURATIONS inclusive */
#define RF_CONFIG_ID_WISUN     (1U)
#define RF_CONFIG_ID_OFDMLR    (2U)

/* Size of the PHY configuration structure (found in rcl_settings_wisun.h) */
#define RF_CONFIG_SIZE_WISUN (LRF_mainRegConfig_byteCount)
#define FE_CONFIG_SIZE_WISUN (LRF_frontendRegConfig_byteCount)

/* Pointer to the PHY configuration structure (found in rcl_settings_wisun.h) */
#define RF_CONFIG_PTR_WISUN  ((uint8_t *)LRF_mainRegConfig)
#define FE_CONFIG_PTR_WISUN  ((uint8_t *)LRF_frontendRegConfig)

/* Size of the PHY configuration structure (found in rcl_settings_ofdmlr_8p33ksps_hash.h) */
#define RF_CONFIG_SIZE_OFDMLR (LRF_mainRegConfig_ofdmlr8p33ksps_byteCount)
#define FE_CONFIG_SIZE_OFDMLR (LRF_frontendRegConfig_ofdmlr8p33ksps_byteCount)

/* Pointer to the PHY configuration structure (found in rcl_settings_ofdmlr_8p33ksps_hash.h) */
#define RF_CONFIG_PTR_OFDMLR  ((uint8_t *)LRF_mainRegConfig_ofdmlr8p33ksps)
#define FE_CONFIG_PTR_OFDMLR  ((uint8_t *)LRF_frontendRegConfig_ofdmlr8p33ksps)

/***** Variable declarations *****/

/* Semaphore signaling configurations were submitted to the TRX */
SemaphoreP_Handle configSem;

/* Semaphore signaling device configuration store was completed on the TRX */
SemaphoreP_Handle deviceConfigStoreCompleteSem;

/* Semaphore signaling a completed command store on the TRX */
SemaphoreP_Handle cmdStoreCompleteSem;

/* Semaphore signaling a completed stream store on the TRX */
/* There is a known issue with freeRTOS and TIClang compiler
 *
 * streamStoreCompleteSem needs to be removed with payload
 * length > 232, and the compiler optimization level needs to
 * be -Oz.
 *
 * Plan to fix in future SDK release
 */
//SemaphoreP_Handle streamStoreCompleteSem;

/* Handle to the RF driver object */
TRX_Host_Handle trxHostHandle;

/* Semaphore signaling TX command is done on the TRX and the status is available to read */
SemaphoreP_Handle txCmdStatusAvailableSem;

/***** Function declarations *****/

extern void trx_CC1407_init();

extern TestResult tx_CC1407_runTxTest(const ApplicationConfig* config);

extern TestResult rx_CC1407_runRxTest(const ApplicationConfig* config);

#endif
