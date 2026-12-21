/* 14FA8: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_14FA8_H
#define OBJ_14FA8_H

#include "common.h"
#include "12C84.h"
#include "game/object.h"

/* A block of what is read from the disc as it plays (13B14's func_800246A8
   takes its sound; A874's func_8001B4A8 its pictures): its unk0's unkC is
   a count func_80029650 takes one from: the part known. */
typedef struct UnkStruct_80029650 {
    struct UnkStruct_80029650 *unk0;
    volatile s32 unk4;
    u8 unk8[4];
    s32 unkC;
    u8 unk10[4];
    u16 unk14; /* how many blocks (func_8002A398) */
    u16 unk16; /* which this is, from 0 */
    u8 unk18[4];
    u8 unk1C[0x5F80]; /* a sound's: the right channel's half, then the left's */
} UnkStruct_80029650;
SIZE_CHECK(UnkStruct_80029650, 0x5F9C); /* (the part known) */
/* Loads what D_8009F3F0 says, unless D_8009F3E5 is set (670C4's main). */
void func_80025370(void);
void func_8002549C(s32 colour);
/* The player goes (48F14's func_80058D78): once each, a sound. */
void func_80025CFC(struct UnkStruct_80047088 *obj);
/* Plays a mission file's mission (670C4's main; the front end's own, "FE.mis",
   with frontEnd 1). */
void func_800287F4(char *name, u8 frontEnd);
void func_80029650(struct UnkStruct_80029650 *arg0);
void func_80029720(void);
s32 func_80029748(s32 *arg0);
/* (5A31C's func_80069D68: a sound by number.) */
void func_800298EC(s32 id);
void func_80029974(s32 id);
s32 func_80029A60(s32 id, struct UnkStruct_8002AD58 *actor, u8 now);
u8 func_80029BC0(void);
void func_8002A16C(u8 arg0);
void func_8002A23C(UnkStruct_800A0968 *stream);
void func_8002A26C(void);
/* Gives back what func_8002A398 returned (13B14's func_800246A8). */
void func_8002A31C(UnkStruct_80029650 *block, s32 arg1);
UnkStruct_80029650 *func_8002A398(void);
void func_8002A544(void);
u8 func_8002A58C(void);

#endif /* OBJ_14FA8_H */
