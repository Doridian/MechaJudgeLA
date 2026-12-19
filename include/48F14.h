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
/* (3D084's func_8004EDC8, first.) */
void func_8005A9C4(void);
void func_8005AB8C(UnkStruct_80047088 *obj, UnkStruct_80044610 *arg1, UnkStruct_80044610 *arg2);
/* (3D084's func_8004EDC8, for each actor it shows: its place, a colour of
   3D084's D_800A6F60, 0x5C or 0xC by the player, the top 3 bits of its
   unk23.) */
void func_8005B088(UnkStruct_80044610 *pos, s32 colour, s32 arg2, s32 arg3);
/* (2FD70's func_8003F570, each frame.) */
void func_8005E0AC(s32 dt);
/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_8005E160(UnkStruct_80044610 *pos);
/* Sets up 48F14's pools (2FD70's func_8003F79C). */
void func_8005E1BC(void);
/* Frees them (2FD70's func_8003F854). */
void func_8005E22C(void);
/* (3D084's func_8004D598, for an actor with 0x10000000 in its unk24.) */
void func_80061020(UnkStruct_8002AD58 *actor);

#endif /* OBJ_48F14_H */
