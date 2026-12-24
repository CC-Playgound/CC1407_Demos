// SETTINGS FOR PHY BASED ON RADIO CONTROL LAYER (SOURCE FILE)
//
//
// CODE EXPORT INFORMATION
// This file is generated
//
// Tool name                          SmartRF Studio 8
// Tool version                       Use v1.5.0.XX to modify the settings
//
//
// WORKSPACE INFORMATION
//
// Workspace file                     tempws_cc1404p
// Device                             CC1404P
//     Package                        QFN40 5x5 RKP
//     Revision(s)                    A (1.0)
// SDK                                SimpleLink CC140X PHY Settings shipped with v1.5.0.XX
// Board                              BP-CC140XP-89-DF
// PHY                                779 - 930 MHz - IEEE 802.15.4 - SUN FSK - Wi-SUN, Japan
//     State                          Experimental
//
//
// PHY PROPERTIES
//
// Wi-SUN multi-PHY code export:
//     Enabled FSK FEC modes in TX    Off, On
//     Enabled FSK operating modes    1a, 1b, 2a, 2b FAN, 3, 4a, 4b, 5
// Run-time properties:
//     FEC mode in TX                 Off
//     FSK operating mode             2b FAN (100 kbps, MI=1.0), FAN mode compliant preamble
//     Frequency                      920.600 MHz
//     TX output power                16.0 dBm

#include "rcl_settings_sun_fsk.h"


// Configuration: FRONTEND
const uint32_t LRF_frontendRegConfig[] =
{
    0x00008025,    // 1 segment(s), total length = 37
    0x00000024,    // Segment length = 36
    0x00249020,    //     Data structure 32-bit no-copy region (pointer byte position = 36, count = 33)
    0x00000020,    //         TRX_paTable : numEntries
    0x101403E2,    //         TRX_paTable : powerTable
    0x101603E4,    //         TRX_paTable : -
    0x101803E6,    //         TRX_paTable : -
    0x101B03E8,    //         TRX_paTable : -
    0x101E03EA,    //         TRX_paTable : -
    0x105703EC,    //         TRX_paTable : -
    0x105903EE,    //         TRX_paTable : -
    0x105C03F0,    //         TRX_paTable : -
    0x105F03F2,    //         TRX_paTable : -
    0x106303F4,    //         TRX_paTable : -
    0x106703F6,    //         TRX_paTable : -
    0x106B03F8,    //         TRX_paTable : -
    0x12960BFA,    //         TRX_paTable : -
    0x12980BFC,    //         TRX_paTable : -
    0x142507FE,    //         TRX_paTable : -
    0x142A0700,    //         TRX_paTable : -
    0x142F0702,    //         TRX_paTable : -
    0x14360704,    //         TRX_paTable : -
    0x143C0706,    //         TRX_paTable : -
    0x16240B08,    //         TRX_paTable : -
    0x16290F0A,    //         TRX_paTable : -
    0x162E0F0C,    //         TRX_paTable : -
    0x165F130E,    //         TRX_paTable : -
    0x16631710,    //         TRX_paTable : -
    0x16691712,    //         TRX_paTable : -
    0x169A1F14,    //         TRX_paTable : -
    0x169F1F16,    //         TRX_paTable : -
    0x16A52318,    //         TRX_paTable : -
    0x16DB271A,    //         TRX_paTable : -
    0x16E32F1C,    //         TRX_paTable : -
    0x1750331E,    //         TRX_paTable : -
    0x17D24220,    //         TRX_paTable : -
    0x00289000,    //     Data structure 32-bit no-copy region (pointer byte position = 40, count = 1)
    0x00000000     //         TRX_paTableHigh : numEntries
};

// Configuration length: FRONTEND
const uint32_t LRF_frontendRegConfig_byteCount = sizeof(LRF_frontendRegConfig);


// Configuration: MAIN
const uint32_t LRF_mainRegConfig[] =
{
    0x00008125,    // 35 segment(s), total length = 293
    0x00000086,    // Segment length = 134
    0x003C9004,    //     Data structure 32-bit no-copy region (pointer byte position = 60, count = 5)
    0x005F0960,    //         LRF_highPaVoltageComp : entry
    0x00460AF0,    //         LRF_highPaVoltageComp : -
    0x00350C80,    //         LRF_highPaVoltageComp : -
    0x00240E10,    //         LRF_highPaVoltageComp : -
    0x0013FFFF,    //         LRF_highPaVoltageComp : -
    0x00349006,    //     Data structure 32-bit no-copy region (pointer byte position = 52, count = 7)
    0x002ECC15,    //         LRF_shapeBaseMce : scale, numCoeff
    0x07040201,    //         LRF_shapeBaseMce : coeff
    0x261C150F,    //         LRF_shapeBaseMce : -
    0x5D4D3E31,    //         LRF_shapeBaseMce : -
    0xAA96836F,    //         LRF_shapeBaseMce : -
    0xEADDCEBC,    //         LRF_shapeBaseMce : -
    0x00FFFBF4,    //         LRF_shapeBaseMce : -
    0x00088001,    //     Data structure zero region (start byte position = 8, count = 2)
    0x0014A002,    //     Data structure 32-bit region (start byte position = 20, count = 3)
    0x00000009,    //         TRX_swParam : radioRequirements.defaultModem, radioRequirements.supportedRfModes
    0x0A900300,    //         TRX_swParam : dcDcSelection.dcDcTx.dtime, dcDcSelection.dcDcTx.ipeak, dcDcSelection.dcDcTx.disableDcDc, dcDcSelection.dcDcRx.dtime, dcDcSelection.dcDcRx.ipeak, dcDcSelection.dcDcRx.disableDcDc, svtClockAdjustment.phaseMeasureVal.mantissa, svtClockAdjustment.phaseMeasureVal.exponent, svtClockAdjustment.svtClockStabilizeTime100Us
    0x00000000,    //         TRX_swParam : sniffmodeTimeout
    0x002C900A,    //     Data structure 32-bit no-copy region (pointer byte position = 44, count = 11)
    0x0000000A,    //         TRX_wisunMdrMappingTableInline : numEntries
    0x00021002,    //         TRX_wisunMdrMappingTableInline : mappingTable
    0x00021012,    //         TRX_wisunMdrMappingTableInline : -
    0x00081204,    //         TRX_wisunMdrMappingTableInline : -
    0x00081214,    //         TRX_wisunMdrMappingTableInline : -
    0x00101205,    //         TRX_wisunMdrMappingTableInline : -
    0x00101215,    //         TRX_wisunMdrMappingTableInline : -
    0x00401407,    //         TRX_wisunMdrMappingTableInline : -
    0x00401417,    //         TRX_wisunMdrMappingTableInline : -
    0x00801408,    //         TRX_wisunMdrMappingTableInline : -
    0x00801418,    //         TRX_wisunMdrMappingTableInline : -
    0x00003013,    //     HW sparse region (address/value pairs, count = 20)
    0x1090AAAA,    //         PBE_FW.MODPREAMBLESHD
    0x115C0607,    //         PBE_FW.PKTCFG
    0x116CA110,    //         PBE_FW.CSCTL4
    0x209C0000,    //         LRFDMCE.OCESEND
    0x20B4001F,    //         LRFDMCE.MODSYMMAP1
    0x20C4000F,    //         LRFDMCE.BAUDPRE
    0x21142D2D,    //         LRFDMCE.DEMC1BE1
    0x21800040,    //         LRFDMCE.DEMWMCFG
    0x21C81000,    //         LRFDMCE.MODCTRL
    0x30640000,    //         LRFDRFE.TXENABLE
    0x30748000,    //         LRFDRFE.TXDPD1
    0x30A40E00,    //         LRFDRFE.RX0CODC0
    0x31109EA3,    //         RFE_FW.AGCCFG0
    0x311C206A,    //         RFE_FW.AGCCFG3
    0x319C0012,    //         LRFDRFE.RFECTL0
    0x31EC0000,    //         LRFDRFE.IFADC2
    0x32600000,    //         LRFDRFE.TXOFDMLDO
    0x3288D820,    //         LRFDRFE.MISC0
    0x32980C07,    //         LRFDRFE.PHEDISC
    0x33C80055,    //         RFE_FW.AGCCFG8
    0x11841001,    //     HW 16-bit region (start address = 0x1184, count = 2)
    0x3118A110,    //         PBE_FW.CSCTL3            PBE_FW.CSCTL2
    0x20CC1003,    //     HW 16-bit region (start address = 0x20CC, count = 4)
    0x00010001,    //         LRFDMCE.BAUDCOMP         LRFDMCE.DEMMISC0
    0x000148C4,    //         LRFDMCE.DEMMISC2         LRFDMCE.DEMMISC1
    0x20E81005,    //     HW 16-bit region (start address = 0x20E8, count = 6)
    0x1F9D0001,    //         LRFDMCE.DEMENSHDW1       LRFDMCE.DEMENSHDW0
    0x01100000,    //         LRFDMCE.DEMDSXB0         < GAP >
    0x00070054,    //         LRFDMCE.DEMFIFE0         LRFDMCE.DEMD2XB0
    0x211C1006,    //     HW 16-bit region (start address = 0x211C, count = 7)
    0x7F0C00C3,    //         LRFDMCE.DEMC1BE11        LRFDMCE.DEMC1BE10
    0xAAAA7F00,    //         LRFDMCE.MDMSYNC0         LRFDMCE.DEMC1BE12
    0xAAAA7209,    //         LRFDMCE.MDMSYNC2         LRFDMCE.MDMSYNC1
    0x000072F6,    //         -                        LRFDMCE.MDMSYNC3
    0x21B01001,    //     HW 16-bit region (start address = 0x21B0, count = 2)
    0x00000001,    //         MCE_MAIN_FW.FWCFG2       MCE_SUNFSK_FW.FWCFG1
    0x30C81002,    //     HW 16-bit region (start address = 0x30C8, count = 3)
    0x163F140F,    //         LRFDRFE.RX0MAGNCTRL1     LRFDRFE.RX0MAGNCTRL0
    0x0000140F,    //         -                        LRFDRFE.RX0MAGNCTRL2
    0x30F41002,    //     HW 16-bit region (start address = 0x30F4, count = 3)
    0x163F140F,    //         LRFDRFE.RX1MAGNCTRL1     LRFDRFE.RX1MAGNCTRL0
    0x0000140F,    //         -                        LRFDRFE.RX1MAGNCTRL2
    0x31C81007,    //     HW 16-bit region (start address = 0x31C8, count = 8)
    0x02060080,    //         LRFDRFE.ULNA             LRFDRFE.PA
    0x00000000,    //         LRFDRFE.IFADC0           LRFDRFE.RFLDO
    0x00000000,    //         LRFDRFE.IFADCLF          LRFDRFE.IFADC1
    0x00004000,    //         LRFDRFE.IFADCALDO        LRFDRFE.IFADCQUANT
    0x31F40002,    //     HW zero region (start address = 0x31F4, count = 3)
    0x32001016,    //     HW 16-bit region (start address = 0x3200, count = 23)
    0x01040800,    //         LRFDRFE.DIV              LRFDRFE.DIVCTL
    0x00000000,    //         LRFDRFE.TDCLDO           LRFDRFE.DIVLDO
    0x00000002,    //         LRFDRFE.DCOLDO1          LRFDRFE.DCOLDO0
    0x00000003,    //         LRFDRFE.DIVPDET          LRFDRFE.DCO
    0x55504000,    //         LRFDRFE.TXOFDM1          LRFDRFE.TXOFDM0
    0x00100005,    //         LRFDRFE.TXOFDM3          LRFDRFE.TXOFDM2
    0x00000368,    //         LRFDRFE.TXOFDM5          LRFDRFE.TXOFDM4
    0x805448D8,    //         LRFDRFE.TXOFDM7          LRFDRFE.TXOFDM6
    0x00100002,    //         LRFDRFE.TXOFDM9          LRFDRFE.TXOFDM8
    0x0022A666,    //         LRFDRFE.TXOFDM11         LRFDRFE.TXOFDM10
    0x50420000,    //         LRFDRFE.TXOFDM13         LRFDRFE.TXOFDM12
    0x00000028,    //         -                        LRFDRFE.TXOFDM14
    0x32681005,    //     HW 16-bit region (start address = 0x3268, count = 6)
    0x00000807,    //         LRFDRFE.PRE1             LRFDRFE.PRE0
    0x06030605,    //         LRFDRFE.PRE3             LRFDRFE.PRE2
    0x7F004008,    //         LRFDRFE.CAL1             LRFDRFE.CAL0
    0x32A01001,    //     HW 16-bit region (start address = 0x32A0, count = 2)
    0x0410DF7F,    //         LRFDRFE.PLLMON1          LRFDRFE.PLLMON0
    0x3370100A,    //     HW 16-bit region (start address = 0x3370, count = 11)
    0x76543210,    //         LRFDRFE.DCOHFT1          LRFDRFE.DCOHFT0
    0xFEDCBA98,    //         LRFDRFE.DCOHFT3          LRFDRFE.DCOHFT2
    0x76543210,    //         LRFDRFE.DCOHFB1          LRFDRFE.DCOHFB0
    0xFEDCBA98,    //         LRFDRFE.DCOHFB3          LRFDRFE.DCOHFB2
    0x00475090,    //         RFE_FW.PHYRX0RSSI        LRFDRFE.SPARE0
    0x00000047,    //         -                        RFE_FW.PHYRX1RSSI
    0x33A01001,    //     HW 16-bit region (start address = 0x33A0, count = 2)
    0x00000090,    //         RFE_FW.RXFRONTEND        RFE_FW.RXCODCCFG2
    0x33AC1005,    //     HW 16-bit region (start address = 0x33AC, count = 6)
    0x00000008,    //         RFE_FW.TXFRONTEND        RFE_FW.IFADCPEAKTHR
    0xFFFE0000,    //         RFE_FW.FEDELTARSSI       < GAP >
    0x00000003,    //         RFE_FW.AGCCFG6           RFE_FW.FEDELTANOISEFIGURE
    0x00007000,    //     RAM sparse region (address/value pairs, count = 1)
    0x0804000F,    //         PBE_BANK1_RAM.CSCTL5
    0x68046004,    //     RAM 32-bit region (start address = 0x6804, count = 5)
    0x00000300,    //         RFE_RAM.TDCCAL1          RFE_RAM.TDCCAL0
    0x04000010,    //         RFE_RAM.TDCPLL           RFE_RAM.TDCCAL2
    0x010A569B,    //         RFE_RAM.K1MSB            RFE_RAM.K1LSB
    0x856B0383,    //         RFE_RAM.K2AL             RFE_RAM.K2BL
    0x02E02659,    //         RFE_RAM.K3AL             RFE_RAM.K3BL
    0x681E5019,    //     RAM 16-bit region (start address = 0x681E, count = 26)
    0x00000000,    //         RFE_RAM.RTRIMMIN         RFE_RAM.RTRIMOFF
    0x49040104,    //         RFE_RAM.DIVF             RFE_RAM.DIVI
    0x00000000,    //         RFE_RAM.DIVLDOF          RFE_RAM.DIVLDOI
    0x01380014,    //         RFE_RAM.LDOSETTLE        RFE_RAM.DIVLDOIOFF
    0x00180000,    //         RFE_RAM.DIVSETTLE        RFE_RAM.CHRGSETTLE
    0x00000000,    //         RFE_RAM.RFLDORX          RFE_RAM.RFLDOTX
    0x00000000,    //         RFE_RAM.RTRIMTX          RFE_RAM.RFLDOOFDMTX
    0x00480000,    //         RFE_RAM.DCOAMPSETTLE     RFE_RAM.RTRIMRX
    0x00FF0000,    //         RFE_RAM.DCOLDO0VMAX      RFE_RAM.DCOLDO0VTRIM
    0x0FFF3FF3,    //         RFE_RAM.CALTIMEOUT       RFE_RAM.DCOOVR0INIT
    0x001800F0,    //         RFE_RAM.FSBWSETTLE       RFE_RAM.FSTXTONE
    0x00000000,    //         RFE_RAM.IFADCDLDOTX      RFE_RAM.IFADCDLDORX
    0x00000014,    //         RFE_RAM.GPOEXTPADELAY    RFE_RAM.DACTRIMADD
    0x00804002,    // Segment length = 2 (FSK_MODE = 1A, 1B, 2A, 2B, 3, 4A, 4B)
    0x00003000,    //     HW sparse region (address/value pairs, count = 1)
    0x33A80001,    //         RFE_FW.AGCCFG5
    0x00024002,    // Segment length = 2 (FSK_MODE = 1A, 2A, 2B, 3, 4A, 4B, 5)
    0x00003000,    //     HW sparse region (address/value pairs, count = 1)
    0x317C0092,    //         LRFDRFE.IQIC
    0x00FC0003,    // Segment length = 3 (FSK_MODE = 2A, 2B, 3, 4A, 4B, 5)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x213C0000,    //         LRFDMCE.DEMCMIXFB2P
    0x21AC0000,    //         MCE_MAIN_FW.FWCFG0
    0x004A4003,    // Segment length = 3 (FSK_MODE = 1A, 2A, 3, 4A, 5)
    0x21001002,    //     HW 16-bit region (start address = 0x2100, count = 3)
    0x7C200400,    //         LRFDMCE.DEMMAFI1         LRFDMCE.DEMMAFI0
    0x000000C2,    //         -                        LRFDMCE.DEMMAFI2
    0x00EA0002,    // Segment length = 2 (FSK_MODE = 1B, 2B, 4A, 4B, 5)
    0x00003000,    //     HW sparse region (address/value pairs, count = 1)
    0x31186503,    //         RFE_FW.AGCCFG2
    0x00DC0002,    // Segment length = 2 (FSK_MODE = 2A, 2B, 3, 4B, 5)
    0x00003000,    //     HW sparse region (address/value pairs, count = 1)
    0x30E40040,    //         LRFDRFE.RX1BDEC
    0x00EC0003,    // Segment length = 3 (FSK_MODE = 2A, 2B, 4A, 4B, 5)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x20A40000,    //         LRFDMCE.CCESEND
    0x20BC0000,    //         LRFDMCE.BAUD0
    0x00F04004,    // Segment length = 4 (FSK_MODE = 1A, 1B, 2A, 2B)
    0x00003002,    //     HW sparse region (address/value pairs, count = 3)
    0x10881F2F,    //         PBE_FW.MCECMDPAR0
    0x23A00002,    //         LRFDMCE.FWPRECTRL
    0x31A00080,    //         LRFDRFE.RFECTL1
    0x00F00002,    // Segment length = 2 (FSK_MODE = 3, 4A, 4B, 5)
    0x00003000,    //     HW sparse region (address/value pairs, count = 1)
    0x31A00000,    //         LRFDRFE.RFECTL1
    0x00F84003,    // Segment length = 3 (FSK_MODE = 1A, 1B, 2A)
    0x31BCB001,    //     HW masked region (mask/value pairs, count = 2)
    0xFF0F4C0A,    //         LRFDRFE.LNA
    0x80FF00C6,    //         LRFDRFE.IFAMP
    0x00EC4004,    // Segment length = 4 (FSK_MODE = 1A, 1B, 3)
    0x00003002,    //     HW sparse region (address/value pairs, count = 3)
    0x20A40080,    //         LRFDMCE.CCESEND
    0x20BC8000,    //         LRFDMCE.BAUD0
    0x339C0527,    //         RFE_FW.PHYAGCCFG4
    0x004A0003,    // Segment length = 3 (FSK_MODE = 1B, 2B, 4B)
    0x21001002,    //     HW 16-bit region (start address = 0x2100, count = 3)
    0x3E100200,    //         LRFDMCE.DEMMAFI1         LRFDMCE.DEMMAFI0
    0x00000061,    //         -                        LRFDMCE.DEMMAFI2
    0x008A0003,    // Segment length = 3 (FSK_MODE = 1B, 2B, 5)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x30C00015,    //         LRFDRFE.RX0CICHF
    0x30EC0815,    //         LRFDRFE.RX1CICHF
    0x001C0003,    // Segment length = 3 (FSK_MODE = 2A, 2B, 3)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x20680001,    //         LRFDMCE.RFCHANNEL
    0x20C00001,    //         LRFDMCE.BAUD1
    0x00380003,    // Segment length = 3 (FSK_MODE = 2B, 3, 4A)
    0x0000A001,    //     Data structure 32-bit region (start byte position = 0, count = 2)
    0x000493E0,    //         TRX_swParam : rxIntFrequency0
    0xFFFB6C20,    //         TRX_swParam : rxIntFrequency1
    0x00700003,    // Segment length = 3 (FSK_MODE = 3, 4A, 4B)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x10881F4F,    //         PBE_FW.MCECMDPAR0
    0x23A00004,    //         LRFDMCE.FWPRECTRL
    0x00D00002,    // Segment length = 2 (FSK_MODE = 3, 4B, 5)
    0x00003000,    //     HW sparse region (address/value pairs, count = 1)
    0x30B80040,    //         LRFDRFE.RX0BDEC
    0x00FC4006,    // Segment length = 6 (FSK_MODE = 1A, 1B)
    0x00003004,    //     HW sparse region (address/value pairs, count = 5)
    0x20680000,    //         LRFDMCE.RFCHANNEL
    0x20C00000,    //         LRFDMCE.BAUD1
    0x213C0002,    //         LRFDMCE.DEMCMIXFB2P
    0x30B80082,    //         LRFDRFE.RX0BDEC
    0x30E40080,    //         LRFDRFE.RX1BDEC
    0x00FA4004,    // Segment length = 4 (FSK_MODE = 1A, 2A)
    0x00003002,    //     HW sparse region (address/value pairs, count = 3)
    0x30C0001D,    //         LRFDRFE.RX0CICHF
    0x30EC081D,    //         LRFDRFE.RX1CICHF
    0x31186403,    //         RFE_FW.AGCCFG2
    0x00060005,    // Segment length = 5 (FSK_MODE = 1B, 2A)
    0x0000A001,    //     Data structure 32-bit region (start byte position = 0, count = 2)
    0x000249F0,    //         TRX_swParam : rxIntFrequency0
    0xFFFDB610,    //         TRX_swParam : rxIntFrequency1
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x000061A8,    //         TRX_swParam : modFrequencyDeviation
    0x000C0003,    // Segment length = 3 (FSK_MODE = 2A, 2B)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x30B80041,    //         LRFDRFE.RX0BDEC
    0x339C0528,    //         RFE_FW.PHYAGCCFG4
    0x00280002,    // Segment length = 2 (FSK_MODE = 2B, 4A)
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x0000C350,    //         TRX_swParam : modFrequencyDeviation
    0x00300003,    // Segment length = 3 (FSK_MODE = 3, 4A)
    0x31BCB001,    //     HW masked region (mask/value pairs, count = 2)
    0xFF0F470A,    //         LRFDRFE.LNA
    0x80FF0076,    //         LRFDRFE.IFAMP
    0x00600004,    // Segment length = 4 (FSK_MODE = 4A, 4B)
    0x00003002,    //     HW sparse region (address/value pairs, count = 3)
    0x20680002,    //         LRFDMCE.RFCHANNEL
    0x20C00002,    //         LRFDMCE.BAUD1
    0x339C0529,    //         RFE_FW.PHYAGCCFG4
    0x00C00006,    // Segment length = 6 (FSK_MODE = 4B, 5)
    0x0000A001,    //     Data structure 32-bit region (start byte position = 0, count = 2)
    0x0006DDD0,    //         TRX_swParam : rxIntFrequency0
    0xFFF92230,    //         TRX_swParam : rxIntFrequency1
    0x31BCB001,    //     HW masked region (mask/value pairs, count = 2)
    0xFF0F450A,    //         LRFDRFE.LNA
    0x80FF0056,    //         LRFDRFE.IFAMP
    0x00014003,    // Segment length = 3 (FEC_MODE_IN_TX = OFF)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x118C01FF,    //         PBE_FW.TXPN9SEED
    0x21BC0000,    //         MCE_SUNFSK_FW.WISUNPHYMODE
    0x00010003,    // Segment length = 3 (FEC_MODE_IN_TX = ON)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x118C0000,    //         PBE_FW.TXPN9SEED
    0x21BC0010,    //         MCE_SUNFSK_FW.WISUNPHYMODE
    0x00FE4007,    // Segment length = 7 (FSK_MODE = 1A)
    0x0000A001,    //     Data structure 32-bit region (start byte position = 0, count = 2)
    0x0002AB98,    //         TRX_swParam : rxIntFrequency0
    0xFFFD5468,    //         TRX_swParam : rxIntFrequency1
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x000030D4,    //         TRX_swParam : modFrequencyDeviation
    0x00003000,    //     HW sparse region (address/value pairs, count = 1)
    0x21AC0618,    //         MCE_MAIN_FW.FWCFG0
    0x00020003,    // Segment length = 3 (FSK_MODE = 1B)
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x21AC2630,    //         MCE_MAIN_FW.FWCFG0
    0x317C005A,    //         LRFDRFE.IQIC
    0x00080003,    // Segment length = 3 (FSK_MODE = 2B)
    0x31BCB001,    //     HW masked region (mask/value pairs, count = 2)
    0xFF0F480A,    //         LRFDRFE.LNA
    0x80FF0086,    //         LRFDRFE.IFAMP
    0x00100006,    // Segment length = 6 (FSK_MODE = 3)
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x0000927C,    //         TRX_swParam : modFrequencyDeviation
    0x00003002,    //     HW sparse region (address/value pairs, count = 3)
    0x30C0001C,    //         LRFDRFE.RX0CICHF
    0x30EC081C,    //         LRFDRFE.RX1CICHF
    0x31186504,    //         RFE_FW.AGCCFG2
    0x00200005,    // Segment length = 5 (FSK_MODE = 4A)
    0x00003003,    //     HW sparse region (address/value pairs, count = 4)
    0x30B80044,    //         LRFDRFE.RX0BDEC
    0x30C00011,    //         LRFDRFE.RX0CICHF
    0x30E40044,    //         LRFDRFE.RX1BDEC
    0x30EC0811,    //         LRFDRFE.RX1CICHF
    0x00400005,    // Segment length = 5 (FSK_MODE = 4B)
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x000186A0,    //         TRX_swParam : modFrequencyDeviation
    0x00003001,    //     HW sparse region (address/value pairs, count = 2)
    0x30C00010,    //         LRFDRFE.RX0CICHF
    0x30EC0810,    //         LRFDRFE.RX1CICHF
    0x00800009,    // Segment length = 9 (FSK_MODE = 5)
    0x0010A000,    //     Data structure 32-bit region (start byte position = 16, count = 1)
    0x000124F8,    //         TRX_swParam : modFrequencyDeviation
    0x00003005,    //     HW sparse region (address/value pairs, count = 6)
    0x10881FAF,    //         PBE_FW.MCECMDPAR0
    0x20680003,    //         LRFDMCE.RFCHANNEL
    0x20C00003,    //         LRFDMCE.BAUD1
    0x23A0000A,    //         LRFDMCE.FWPRECTRL
    0x339C052A,    //         RFE_FW.PHYAGCCFG4
    0x33A80002     //         RFE_FW.AGCCFG5
};

// Configuration length: MAIN
const uint32_t LRF_mainRegConfig_byteCount = sizeof(LRF_mainRegConfig);

// TRX_TxPowerLevels data structure
const TRX_TxPowerLevels TRX_txPowerLevels = {
    .numEntries   = 0x20,
    .powerLevels  = {
        { .fraction = 0, .dBm = -15 },
        { .fraction = 0, .dBm = -14 },
        { .fraction = 0, .dBm = -13 },
        { .fraction = 0, .dBm = -12 },
        { .fraction = 0, .dBm = -11 },
        { .fraction = 0, .dBm = -10 },
        { .fraction = 0, .dBm =  -9 },
        { .fraction = 0, .dBm =  -8 },
        { .fraction = 0, .dBm =  -7 },
        { .fraction = 0, .dBm =  -6 },
        { .fraction = 0, .dBm =  -5 },
        { .fraction = 0, .dBm =  -4 },
        { .fraction = 0, .dBm =  -3 },
        { .fraction = 0, .dBm =  -2 },
        { .fraction = 0, .dBm =  -1 },
        { .fraction = 0, .dBm =   0 },
        { .fraction = 0, .dBm =   1 },
        { .fraction = 0, .dBm =   2 },
        { .fraction = 0, .dBm =   3 },
        { .fraction = 0, .dBm =   4 },
        { .fraction = 0, .dBm =   5 },
        { .fraction = 0, .dBm =   6 },
        { .fraction = 0, .dBm =   7 },
        { .fraction = 0, .dBm =   8 },
        { .fraction = 0, .dBm =   9 },
        { .fraction = 0, .dBm =  10 },
        { .fraction = 0, .dBm =  11 },
        { .fraction = 0, .dBm =  12 },
        { .fraction = 0, .dBm =  13 },
        { .fraction = 0, .dBm =  14 },
        { .fraction = 0, .dBm =  15 },
        { .fraction = 0, .dBm =  16 } 
    }
};

// TRX_WisunMdrMappingTable data structure
const TRX_WisunMdrMappingTable TRX_wisunMdrMappingTable = {
    .numEntries   = 0x0000000A,
    .mappingTable = { 0x00021002, 0x00021012, 0x00081204, 0x00081214, 0x00101205, 0x00101215, 0x00401407, 0x00401417, 0x00801408, 0x00801418 } 
};
