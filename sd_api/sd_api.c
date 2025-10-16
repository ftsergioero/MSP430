/*
 * sd_api.c
 *
 *  Created on: Jan 4, 2023
 *      Author: root
 */
#include <init/init.h>
#include "sd_api.h"

DSTATUS InitSD(FFS_INST* ffs_inst){
    InitSPI_B();            //Init SPI
    ffs_inst->mount = 0;
    ffs_inst->sta = disk_initialize(0);     //Init disk
    return ffs_inst->sta;
}

void MountSD(FFS_INST* ffs_inst){
    if(ffs_inst->sta == 0){
        FRESULT fr = f_mount(&(ffs_inst->fs), "", 0);     /* Give a work area to the default drive */
        if(fr == FR_OK){
            ffs_inst->mount = 1;
            P1OUT |= BIT1;
        }else{
            ffs_inst->mount = 0;
            P1OUT &= ~BIT1;
        }
    }
}

void UmountSD(FFS_INST* ffs_inst){
    if(ffs_inst->mount == 1){
        FRESULT fr = f_unmount("");
        if(fr == FR_OK){
            P1OUT &= ~BIT1;
            ffs_inst->mount = 0;
        }
    }else{
        //Not disk mounted
    }
}

BYTE IsMounted(FFS_INST* ffs_inst){
    return ffs_inst->mount;
}

FRESULT CreateNewFile(FFS_INST* ffs_inst, const char* file_name){
    FRESULT fr;
    //if(fr == FR_OK){
        //fr = f_close(&(ffs_inst->fil));
        //P1OUT |= BIT0;
    //}
    return f_open(&(ffs_inst->fil), file_name, FA_WRITE | FA_CREATE_ALWAYS);        //the new empty file is created, if exist it is overwritten
}

WR_STA WriteToFile(FFS_INST* ffs_inst, char* file_name, char* data){
    FRESULT fr;
    UINT bw;
    unsigned int data_len = strlen(data);

    //==CreateNewFile first
    //fr = f_open(&(ffs_inst->fil), file_name, FA_WRITE | FA_OPEN_APPEND); //open file for write, if not exist is created, the pointer to the end
    //if(fr == FR_OK){
    fr = f_write(&(ffs_inst->fil), data, data_len, &bw);
    if(fr == FR_OK && bw == data_len){
        //f_close(&(ffs_inst->fil));
        return WR_OK;
    }else{
        return WR_ERR;
    }
    //}else{
    //    return WR_ERR;
    //}
}


FRESULT CloseFile(FFS_INST* ffs_inst){
    FRESULT fr;
    fr = f_close(&(ffs_inst->fil));                         // Close the file
    return fr;
}


FRESULT ReadFromFile(FFS_INST* ffs_inst, char* file_name, char* buff){
    FRESULT fr;
    UINT br;

    fr = f_open(&(ffs_inst->fil), file_name, FA_READ | FA_OPEN_EXISTING);
        if(fr == FR_OK){
            fr = f_read (&(ffs_inst->fil), buff, sizeof buff, &br);                  /* Read data from the file */
                if(fr == FR_OK && br == sizeof buff){
                    f_close(&(ffs_inst->fil));                                 // Close the file
                    return FR_OK;
                }else{
                    return FR_DISK_ERR;
                }
        }else{
            return FR_DISK_ERR;
        }
}

unsigned long GetFreeSpace(FFS_INST* ffs_inst){
    //unsigned int cap;
    //DWORD fclt = ffs_inst->fs.free_clst;        //free clusters
    //WORD nclt = ffs_inst->fs.csize;             //sectors per cluster

    //Work with MPY32 for (fclt*nclt)/2 --> free space in KB

    return ffs_inst->fs.free_clst;
}
