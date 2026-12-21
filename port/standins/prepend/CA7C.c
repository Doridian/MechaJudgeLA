/* MechaJudgeLA: the CD-ROM controller's and the DMA's registers as CA7C.h
   names them.  The game writes 0 to the controller's index and interrupt
   ports before a read, which the port's libcd (port/psyq/libcd.c) has no use
   for, and polls whether the CD's DMA is still running, which here is over
   as soon as CdGetSector returns. */
#include "CA7C.h"
#undef CD_REG0
#undef CD_REG3
#undef DMA1_CHCR
#define CD_REG0 port_cd_reg[0]
#define CD_REG3 port_cd_reg[3]
#define DMA1_CHCR port_dma1_chcr
static u8 port_cd_reg[4];
static volatile u32 port_dma1_chcr;
