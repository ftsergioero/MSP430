/*
 * init.c
 *
 *  Created on: Nov 7, 2022
 *      Author: root
 */
#include <init/clocklib.h>
#include <init/init.h>
#include <msp430.h>
void InitSPI_B(void)
{

    //blink red led and turn on green led
    P1OUT &= ~(BIT0 | BIT1);
    P1DIR |= BIT0 | BIT1;

    P2OUT = 0;
    P2DIR = 0xFF;

    P3OUT = 0;
    P3DIR = 0xFF;

    P4OUT = 0;
    P4DIR = 0xFF;

    P5OUT = 0;
    P5DIR = 0xFF;

    P6OUT = 0;
    P6DIR = 0xFF;

    P7OUT = 0;
    P7DIR = 0xFF;

    P8DIR = 0xFF;
    P8OUT = 0;



    //
    PM5CTL0 &= ~LOCKLPM5;
    //

    //
    P4DIR |= BIT0;                  //CS
    P4OUT |= BIT0;                  //CS -> HIGH;

    P1SEL1 |= BIT6 | BIT7;          //MOSI MISO
    P1SEL0 &= ~(BIT6|BIT7);

    P2SEL1 |= BIT2;                 //SCLK
    P2SEL0 &= ~BIT2;
    //

    //
    PJSEL0 |= BIT4 | BIT5;          // For XT1
    //

    //
    // XT1 Setup
    initSystemClocks();
    //

    //Init SPI for SD
    UCB0CTLW0 = UCSWRST;                    // **Put state machine in reset**
    UCB0CTLW0 |= UCMST | UCSYNC | UCCKPL | UCMSB; // 3-pin, 8-bit SPI master
                                            // Clock polarity high, MSB
    UCB0CTLW0 |= UCSSEL__SMCLK;             // SMCLK
    UCB0BRW = 32;                           //16MHz/32=500KHz
    //UCB0BRW = UCBR4;                        //8MHz/16=500KHz (no funciona)
    UCB0CTLW0 &= ~UCSWRST;
}
