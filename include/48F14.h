/* 48F14: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_48F14_H
#define OBJ_48F14_H

#include "common.h"
#include "39C00.h"
#include "game/object.h"
#include "game/player.h"

/* Makes a block of 39C00's (func_80049C38) from `record`, its unk15 the
   entry func_8005A654 finds for `arg0`, into *out (30BD0's
   func_80040734). */
s32 func_8005A6A4(s8 arg0, UnkStruct_80049C38 *record, UnkStruct_800498F0 **out);
void func_8005AB8C(UnkStruct_80047088 *obj, u8 *arg1, UnkStruct_80044610 *arg2);
/* (2FD70's func_8003F570, each frame.) */
void func_8005E0AC(s32 dt);
/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_8005E160(UnkStruct_80044610 *pos);
/* Sets up 48F14's pools (2FD70's func_8003F79C). */
void func_8005E1BC(void);
/* Frees them (2FD70's func_8003F854). */
void func_8005E22C(void);

#endif /* OBJ_48F14_H */
