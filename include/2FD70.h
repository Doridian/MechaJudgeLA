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
    UnkStruct_8002AD58 *unk10; /* what it is attached to */
    s32 unk14; /* unk10's unk8 */
    UnkStruct_8003D680 *unk18;
    u8 unk1C; /* flags: 1, made (func_8003FE0C) */
    u8 unk1D[3];
} UnkStruct_8003FD74;
SIZE_CHECK(UnkStruct_8003FD74, 0x20);


/* An entry of D_8009F708's list (from D_8009F70C's pool): an actor
   func_8003FAD4 passes to 2B10C's func_8003BC0C. */
typedef struct UnkStruct_8003FA34 {
    struct UnkStruct_8003FA34 *unk0; /* the next */
    UnkStruct_8002AD58 *unk4;
} UnkStruct_8003FA34;
SIZE_CHECK(UnkStruct_8003FA34, 8);

void func_8003F570(s32 dt);
void func_8003F6E4(s32 player);
/* (Given the mission's file's name, which it doesn't use: 14FA8's
   func_80024A24.) */
void func_8003F79C(char *name);
void func_8003F854(s32 table);
void func_8003FA34(UnkStruct_8002AD58 *arg0);
void func_8003FAD4(void);
void func_8003FB90(UnkStruct_8002AD58 *arg0, s32 index);
void func_8003FD10(s32 msg, UnkStruct_8002AD58 *arg1, s32 index);
UnkStruct_8003FD74 *func_8003FD74(u8 index, s32 table, UnkStruct_8002AD58 *arg2, UnkStruct_8003D680 *arg3);
void func_8003FE0C(UnkStruct_8003FD74 *p);
void func_8003FE90(UnkStruct_8003FD74 *p);
void func_8003FF7C(void);
UnkStruct_8003C14C *func_800402DC(UnkStruct_8002AD58 *arg0, u8 index, UnkStruct_8003D680 *arg2, s32 table, UnkStruct_8003F428 *arg4);

#endif /* OBJ_2FD70_H */
