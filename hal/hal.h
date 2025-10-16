/*
 * hal.h
 *
 *  Created on: Nov 8, 2022
 *      Author: root
 */

#ifndef HAL_HAL_H_
#define HAL_HAL_H_

#include <msp430.h>
#include "fs/ff.h"

#define CS_H() P4OUT |= BIT0;
#define CS_L() P4OUT &= ~BIT0;

void wait_10ms(void);
BYTE xchg_spi(BYTE dat);
void rcvr_spi_multi (BYTE *p, UINT cnt);
void xmit_spi_multi (const BYTE *p, UINT cnt);

#endif /* HAL_HAL_H_ */
