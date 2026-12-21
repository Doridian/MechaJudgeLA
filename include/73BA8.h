/* 73BA8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_73BA8_H
#define OBJ_73BA8_H

#include "common.h"

/* Given a point and a rectangle around it (39C00's func_80049980). */
s16 func_80083764(s32 z, s32 x, s32 z0, s32 z1, s32 x0, s32 x1);
/* The ground's size, in sectors (51FD8's func_80063DC8). */
void func_800834C4(s32 width, s32 height);

#endif /* OBJ_73BA8_H */
