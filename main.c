
#include <init/init.h>
#include "sd_api/sd_api.h"
#include <msp430.h>

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;

    __bis_SR_register(GIE);
/*
    //---Crear Fichero
    //---Escribir
    //---Cerrar Fichero

    //Si todo va bien led rojo encendido y verde parpadeando
    //Si algo falla led verde apagado y rojo parpadeando
*/
    FRESULT fr;

    //Init SD
    FFS_INST ffs_inst;                      //Crear instancia para las variables del fs

    InitSD(&ffs_inst);          //Inicializa la sd

    if(ffs_inst.sta == FR_OK){              //Comprueba si fue correcta la inicializacion

        //Mount SD
        MountSD(&ffs_inst);                 //Montar la sd

        //Create Files
        fr = CreateNewFile(&ffs_inst, "20230120_100523.csv");
        if(fr == FR_OK){
            P1OUT |= BIT0;
        }else{
            P1OUT &= ~BIT0;
            goto bad;
        }

        //Write to File
        char* data = "hello world hola mundo\n";
        WR_STA wr_s = WriteToFile(&ffs_inst, "20230120_100523.csv", data);
        if(wr_s == WR_OK){
            P1OUT |= BIT0;
        }else{
            P1OUT &= ~BIT0;
            goto bad;
        }

        data = "123456\n";
        wr_s = WriteToFile(&ffs_inst, "20230120_100523.csv", data);
        if(wr_s == WR_OK){
            P1OUT |= BIT0;
        }else{
            P1OUT &= ~BIT0;
            goto bad;
        }

        fr = CloseFile(&ffs_inst);
        if(fr == FR_OK){
            P1OUT |= BIT0;
        }else{
            P1OUT &= ~BIT0;
            goto bad;
        }

        char data_r[16];                                    //This form, not char* data_r
        ReadFromFile(&ffs_inst, "test.txt", data_r);
        data_r[1] = 'X';

        //Blink green Led OK
        TA3CCTL0 = CCIE;                                    // TACCR0 interrupt enabled
        TA3CCR0 = 32000;                                    // Count
        TA3CTL = TASSEL__ACLK | MC__UP;                     // ACLK, up mode

        while(1){
            __bis_SR_register(LPM3_bits);                   // Enter LPM3 w/interrupt
            P1OUT ^= BIT1;
        }
    }else{
bad:
        //Blink red Led BAD
        TA3CCTL0 = CCIE;                                    // TACCR0 interrupt enabled
        TA3CCR0 = 32000;                                    // Count
        TA3CTL = TASSEL__ACLK | MC__UP;                     // ACLK, up mode

        while(1){
            __bis_SR_register(LPM3_bits);                   // Enter LPM3 w/interrupt
            P1OUT ^= BIT0;
        }
    }

}
