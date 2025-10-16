/*
 * hal.c
 *
 *  Created on: Nov 8, 2022
 *      Author: root
 */

#include "hal.h"
#include <msp430.h>
volatile BYTE RXData;
volatile BYTE TXData;


void wait_10ms(void){
    //Init TimerA3
    TA3CCTL0 = CCIE;                        // TACCR0 interrupt enabled
    TA3CCR0 = 320;                          // Count for wait 10ms
    TA3CTL = TASSEL__ACLK | MC__UP;                    // ACLK, up mode
    __bis_SR_register(LPM3_bits);                   // Enter LPM3 w/interrupt
    TA3CTL = MC__STOP;                    // Stop timer
}

unsigned char xchg_spi(unsigned char dat){
    //-----
    TXData = dat;
    UCB0IE |=  UCRXIE | UCTXIE;                      //Enable SPI RX Interrupt
    __bis_SR_register(LPM3_bits);                    // Enter LPM3 w/interrupt
    //-----
    return UCB0RXBUF;
}

/* Receive a data block fast */
void rcvr_spi_multi (
    BYTE *p,    /* Data read buffer */
    UINT cnt    /* Size of data block */
)
{
    UCB0IFG &= ~UCRXIFG;                                    //Clear RX Flag

    do {
        //-------
        TXData = 0xFF;
        UCB0IE |= UCTXIE | UCRXIE;
        __bis_SR_register(LPM3_bits);                   // Enter LPM3 w/interrupt
        *p++ = UCB0RXBUF;
        //-------
    } while (--cnt);
}

void xmit_spi_multi (const BYTE *p, UINT cnt){
    do {
        //------
        TXData = *p++;
        UCB0IE |=  UCTXIE;                                  //Enable SPI TX Interrupt
        __bis_SR_register(LPM3_bits);                       // Enter LPM3 w/interrupt
        //------
    } while (--cnt);
}


//ISR

// Timer0_A0 interrupt service routine
#pragma vector = TIMER3_A0_VECTOR
__interrupt void Timer3_A0_ISR (void)
{
    __bic_SR_register_on_exit(LPM3_bits);               // Weak up from LPM3
    //P1OUT ^= BIT0;
}


// USCI_B0 ISR (SPI mode)
#pragma vector=USCI_B0_VECTOR
__interrupt void USCI_B0_ISR(void){

  switch(__even_in_range(UCB0IV, USCI_SPI_UCTXIFG))
  {
    case USCI_NONE: break;
    case USCI_SPI_UCRXIFG:
      RXData = UCB0RXBUF;
      UCB0IE &=  ~UCRXIE;
      //UCB0IFG &= ~UCRXIFG;
      __bic_SR_register_on_exit(LPM3_bits);               // Weak up from LPM3
      break;
    case USCI_SPI_UCTXIFG:
      UCB0TXBUF = TXData;                                 // Transmit characters
      UCB0IE &=  ~UCTXIE;                                  //Disable SPI TX Interrupt
      //UCB0IFG &= ~UCTXIFG0;
      __bic_SR_register_on_exit(LPM3_bits);               // Weak up from LPM3
      break;
    default: break;
  }
}
