# CC1407_PER_Test

---

Example Summary
-------------------------
The Packet Error Rate (PER) example showcases different RF transfer modes of CC1407. 
It runs on a CC1354P10 as host MCU.

Default running on LP-EM-CC1354P10-1 and BP-CC1407-P-9-FE, default frequency = 902.2MHz.
Please switch to BP-CC1407-P-8-FE if 868MHz is needed.

Test cases are provided for the following RF modes:

- `OFDM` : SUN OFDM, support 300kbps(OFDM option 3, MCS4) and 2.4Mbps(OFDM option 1, MCS6)
- `FSK` : SUN FSK, support 50kbps(mode 1b) and 300kbps(mode 5)
- `OFDM-LR` : 8.33ksps, 156kHz BW, 1/2-rate FEC, (6,1)-DSSS, Data rate 0.69kbps

Peripherals Exercised
---------------------
This example uses the following CC13xx peripherals:

- 2 x GPIOs for buttons and 2 x GPIO for LEDs
- 1 x SPI and 1 x timer for CC1407 control
- 1 x SPI to drive the LCD displays on the boards
- 1 x UART (115200 Baud) as an alternative display on VT100-compatible
  terminal emulators

Example Usage
-------------

This example requires two boards, each running the PER Test application.
However, the packet format is identical to the default one in SmartRF Studio, so
that any compatible hardware can be used as well.

1. Connect a display to the board or alternatively, use the UART and hook it to
   a VT100-compatible terminal emulator at 115200 Baud. Use PuTTY or
   TeraTerm on Microsoft Windows. On Linux, use the terminal emulator that is
   shipped with your distribution. After a splash screen, you will see the
   main menu:


        Main Menu
        >Test: Tx
         Mode: OFDM
         Freq: 902.2
         Pkts: --
         Length: 30
         Start...


2. Navigate through the rows with BTN-2/DOWN, modify a value or start the
   selected test with BTN-1/UP. 

3. Use a second board with the PER test application as test companion for
   transmissions. Once started, the current progress is shown with these menus
   (TX mode on the left side, RX on the right):

        Sending...      |  Receiving...
        OFDM    902.2   |  OFDM    902.2
                        |  Pkts ok   : 39
        Pkts sent: 47   |  Pkts nok  : 12
                        |  CRC error : n/a
                        |  RSSI [dBm]: -54
                        |  PER  [%]  : n/a
                        |
                        |  Push a button
                        |  to abort.

   The receiver prints the amount of successfully received packets (Pkts ok),
   the Signal strength of current packet (RSSI), and packets not OK (Pkts nok).
   Pkts nok includes the missing packets and packets with CRC error. Observed 
   packet error rate (PER) and CRC error packet number are available only after
   Rx is finished, so these 2 lines will be refreshed after all packets have 
   been received or user aborts the Rx.

5. You can always abort a running test case by pushing any button and go back
   to the main menu.


Application Design Details
--------------------------

The Tx side sends packets infinitely with specified PHY setting. The payload of
the packet includes a 16-bit sequence number which increments in each packet.
The Rx side automatically calculate the packet interval from the first 2 received
packets, and use it to decide the expected packet number to receive. This enables
the Rx side to know if a packet is never received. The Rx side stops receiving
after a window decided by the packet interval and user-specified packet number, 
and calculate the PER from the following catogories: packets received without error,
packets with CRC error, and packets missing.

Dependencies
--------------------------
- simplelink_trx_plugin_1_00_00_67
- simplelink_cc13xx_cc26xx_sdk_8_33_00_16
- Code Composer Studio 12.8.1
- TI Clang v3.2.2LTS
- SysConfig 1.21.1

Changelog
---------

### Version 1.0

- First release
- Support automatic packet interval detection to enable one-person operation
- Support SUN OFDM/SUN FSK/OFDM-LR
