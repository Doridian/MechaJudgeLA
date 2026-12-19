/* 48F14: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_48F14_H
#define OBJ_48F14_H

#include "common.h"
#include "39C00.h"
#include "game/object.h"
#include "game/player.h"

/* A strip of a texture's (func_8005A414 loads them from a chunk and puts
   their pixels in VRAM from (0x140, 0x1E0)): its header, then unk2
   entries of 8 bytes. */
typedef struct UnkStruct_8005A654 {
    s16 unk0; /* what func_8005A654 finds it by */
    u8 unk2; /* how many entries */
    u8 unk3;
    u8 unk4; /* where in VRAM: x from 0x140 */
    u8 unk5; /* y from 0x1E0 */
    u8 unk6[2];
} UnkStruct_8005A654;
SIZE_CHECK(UnkStruct_8005A654, 8); /* (the part known) */

struct UnkStruct_800614BC;

/* D_8009F800: a count and up to 0x80 of them (func_80060E28). */
typedef struct UnkStruct_80060E28 {
    s32 unk0;
    struct UnkStruct_800614BC *unk4[0x80];
} UnkStruct_80060E28;
SIZE_CHECK(UnkStruct_80060E28, 0x204);

void func_80059DB0(void);
void func_8005A044(void);
void func_8005A068(void);
void func_8005A070(UnkStruct_800471C4 *player);
void func_8005A09C(UnkStruct_8005A0C4 *bar);
void func_8005A0C4(UnkStruct_8005A0C4 *bar, s32 value, s32 max);
/* (`up`: 1, unk10 went from 2 to 1; 0, to 0) */
void func_8005A154(UnkStruct_800471C4 *player, UnkStruct_8005A0C4 *bar, s32 up);
void func_8005A190(UnkStruct_800471C4 *player, s32 index, s32 value);
void func_8005A220(void);
void func_8005A290(void);
void func_8005A2B0(void);
s32 func_8005A654(s32 id);

/* Makes a block of 39C00's (func_80049C38) from `record`, its unk15 the
   entry func_8005A654 finds for `arg0`, into *out (30BD0's
   func_80040734). */
s32 func_8005A6A4(s32 arg0, UnkStruct_80049C38 *record, UnkStruct_800498F0 **out);
/* (3D084's func_8004EDC8, first.) */
void func_8005A738(void);
void func_8005A9C4(void);
void func_8005AB8C(UnkStruct_80047088 *obj, u8 *arg1, UnkStruct_80044610 *arg2);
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
void func_800609F4(void);
void func_80060A00(void);
u32 func_80060DD8(u32 state);
void func_80060E28(void);
void func_80060E50(void);
void func_80061020(UnkStruct_8002AD58 *actor);

#endif /* OBJ_48F14_H */
