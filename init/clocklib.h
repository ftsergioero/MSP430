/*
 * clocklib.h
 *
 *  Created on: 7 sep. 2022
 *      Author: TPNX
 */

#ifndef CLOCKLIB_H_
#define CLOCKLIB_H_

#include "msp430.h"

unsigned short iDly;

#define F_CPU   16

#ifndef F_CPU
    #define F_CPU   1
#endif

void initSystemClocks();

#if F_CPU == 1 || F_CPU == 4 || F_CPU == 8 || F_CPU == 16
    #define DELAY_MS(n)    iDly = (F_CPU*1000);for(;iDly>0; iDly--){__delay_cycles(n);}  // Delay n microseconds
#else
    #define DELAY_MS(n)    iDly = 1000;for(;iDly>0; iDly--){__delay_cycles(n);}  // Delay n microseconds           // default F_CPU=1Mhz
#endif

#endif /* CLOCKLIB_H_ */
