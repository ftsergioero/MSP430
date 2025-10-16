/*
 * UART.c
 *
 *  Created on: 7 sep. 2022
 *      Author: TPNX
 */
#include "init/clocklib.h"
#include <msp430.h>
void initSystemClocks(){

#if F_CPU == 1
   // Clock System Setup
   CSCTL0_H = CSKEY_H;                     // Unlock CS registers
   CSCTL1 = DCOFSEL_0;                     // Set DCO to 1MHz
   // Set SMCLK = MCLK = DCO, ACLK = LFXTCLK
   CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;
   CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1 for 16MHz operation

   CSCTL4 |= LFXTDRIVE_3;
   CSCTL4 &= ~(LFXTOFF);
   do
   {
       CSCTL5 &= ~LFXTOFFG;                // Clear XT1 fault flag
       SFRIFG1 &= ~OFIFG;
   } while (SFRIFG1 & OFIFG);              // Test oscillator fault flag
   CSCTL0_H = 0;                           // Lock CS registers                      // Lock CS registers
#elif F_CPU == 4
    CSCTL0_H = CSKEY_H;                     // Unlock CS registers
    CSCTL1 = DCOFSEL_3;                     // Set DCO to 8MHz
    CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;
    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1

    CSCTL4 |= LFXTDRIVE_3;
    CSCTL4 &= ~(LFXTOFF);
    do
    {
        CSCTL5 &= ~LFXTOFFG;                // Clear XT1 fault flag
        SFRIFG1 &= ~OFIFG;
    } while (SFRIFG1 & OFIFG);              // Test oscillator fault flag

   CSCTL0_H = 0;                           // Lock CS registers
#elif F_CPU == 8
    CSCTL0_H = CSKEY_H;                     // Unlock CS registers
    CSCTL1 = DCOFSEL_6;                     // Set DCO to 8MHz
    CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;
    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1
    CSCTL4 |= LFXTDRIVE_3;
    CSCTL4 &= ~(LFXTOFF);
    do
    {
        CSCTL5 &= ~LFXTOFFG;                // Clear XT1 fault flag
        SFRIFG1 &= ~OFIFG;
    } while (SFRIFG1 & OFIFG);              // Test oscillator fault flag

   CSCTL0_H = 0;                           // Lock CS registers
#elif F_CPU == 16
   // Configure one FRAM waitstate as required by the device datasheet for MCLK
   // operation beyond 8MHz _before_ configuring the clock system.
   FRCTL0 = FRCTLPW | NWAITS_1;

   // Clock System Setup
   CSCTL0_H = CSKEY_H;                     // Unlock CS registers
   CSCTL1 = DCOFSEL_0;                     // Set DCO to 1MHz
   // Set SMCLK = MCLK = DCO, ACLK = LFXTCLK
   CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;
   // Per Device Errata set divider to 4 before changing frequency to
   // prevent out of spec operation from overshoot transient
   CSCTL3 = DIVA__4 | DIVS__4 | DIVM__4;   // Set all corresponding clk sources to divide by 4 for errata
   CSCTL1 = DCOFSEL_4 | DCORSEL;           // Set DCO to 16MHz
   // Delay by ~10us to let DCO settle. 60 cycles = 20 cycles buffer + (10us / (1/4MHz))
   __delay_cycles(60);
   CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1 for 16MHz operation

   CSCTL4 |= LFXTDRIVE_3;
   CSCTL4 &= ~(LFXTOFF);

   do
   {
       CSCTL5 &= ~LFXTOFFG;                // Clear XT1 fault flag
       SFRIFG1 &= ~OFIFG;
   } while (SFRIFG1 & OFIFG);              // Test oscillator fault flag

   CSCTL0_H = 0;                           // Lock CS registers                      // Lock CS registers
#else   //Default 1MHz
   // Clock System Setup
   CSCTL0_H = CSKEY_H;                     // Unlock CS registers

   CSCTL1 = DCOFSEL_4 | DCORSEL;                     // Set DCO to 16MHz
   // Set SMCLK = MCLK = DCO, ACLK = LFXTCLK
   CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;
   CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1 for 16MHz operation

   CSCTL4 |= LFXTDRIVE_3;
   CSCTL4 &= ~(LFXTOFF);
   do
   {
       CSCTL5 &= ~LFXTOFFG;                // Clear XT1 fault flag
       SFRIFG1 &= ~OFIFG;
   } while (SFRIFG1 & OFIFG);              // Test oscillator fault flag
   CSCTL0_H = 0;                           // Lock CS registers                      // Lock CS registers
#endif
}
