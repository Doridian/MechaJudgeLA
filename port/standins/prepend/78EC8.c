/* MechaJudgeLA: as CA7C.c here: the CD's DMA, never running */
#include "CA7C.h"
#undef DMA1_CHCR
#define DMA1_CHCR port_dma1_chcr
static volatile u32 port_dma1_chcr;
