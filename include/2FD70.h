/* 2FD70: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_2FD70_H
#define OBJ_2FD70_H

#include "common.h"
#include "game/object.h"
#include "2B10C.h"

/* (3D084's func_8004DC64, for message 0x69.) */
void func_8003FD6C(s32 key, s32 what, s32 arg);

/* What func_8003FD74 lists in 2B10C's D_8009F30C, 0x20 bytes: what to make
   an UnkStruct_8003C980 from. */
typedef struct UnkStruct_8003FD74 {
    struct UnkStruct_8003FD74 *unk0;
    u8 unk4; /* a record's index */
    u8 unk5[3];
    s32 unk8; /* its table */
    u8 unkC[4];
    UnkStruct_8003BA50 *unk10;
    s32 unk14; /* unk10's unk8 */
    UnkStruct_8003D680 *unk18;
    u8 unk1C; /* flags: 1 */
    u8 unk1D[3];
} UnkStruct_8003FD74;
SIZE_CHECK(UnkStruct_8003FD74, 0x20);

void func_8003FD74(u8 index, s32 table, UnkStruct_8003BA50 *arg2, UnkStruct_8003D680 *arg3);

void func_800402DC(UnkStruct_8003BA50 *arg0, u8 kind, s32 arg2, s32 arg3, s32 arg4);

#endif /* OBJ_2FD70_H */
