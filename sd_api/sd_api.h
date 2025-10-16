/*
 * sd_api.h
 *
 *  Created on: Jan 4, 2023
 *      Author: root
 */

#ifndef SD_API_SD_API_H_
#define SD_API_SD_API_H_

#include "fs/diskio.h"
#include "msp430.h"
#include "fs/ff.h"
#include <string.h>

typedef struct{
    FATFS fs;                   /* FatFs work area needed for each volume */
    FIL fil;                    /* File object needed for each open file */
    BYTE mount;               // 1 mounted, 0 not mounted
    DSTATUS sta;                // Disk status from init disk. 0 everything OK
}FFS_INST;

typedef enum{
   WR_OK = 0,
   WR_ERR
}WR_STA;

DSTATUS InitSD(FFS_INST* ffs_inst);           //Init SPI and disk

void MountSD(FFS_INST* ffs_inst); //Mount SD
void UmountSD(FFS_INST* ffs_inst); //Unmount SD
BYTE IsMounted(FFS_INST* ffs_inst);

FRESULT CreateNewFile(FFS_INST* ffs_inst,const char* file_name);
FRESULT CloseFile(FFS_INST* ffs_inst);
WR_STA WriteToFile(FFS_INST* ffs_inst, char* file_name, char* data);
FRESULT  ReadFromFile(FFS_INST* ffs_inst, char* file_name, char* buff);

unsigned long GetFreeSpace(FFS_INST* ffs_inst);

#endif /* SD_API_SD_API_H_ */
