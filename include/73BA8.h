/* 73BA8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_73BA8_H
#define OBJ_73BA8_H

#include "common.h"

/* Given a point and a rectangle around it (39C00's func_80049980). */
s16 func_80083764(s32 z, s32 x, s32 z0, s32 z1, s32 x0, s32 x1);
/* The ground's size, in sectors (51FD8's func_80063DC8). */
void func_800834C4(s32 width, s32 height);

/* (5A31C's func_80069D68, 0x3E: message `msg` to what `key` names.) */
void func_800841C4(s32 key, s32 msg, s32 arg);

/* (550BC's func_80066E98: with a player's 5 by 5 tiles from (z, x).) */
void func_80084398(s32 z, s32 x, struct UnkStruct_80064460 *tiles);

#endif /* OBJ_73BA8_H */
