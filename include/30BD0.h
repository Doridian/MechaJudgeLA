/* 30BD0: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_30BD0_H
#define OBJ_30BD0_H

#include "common.h"
#include "game/object.h"

/* A kind of object, 0xAC bytes: func_80043430 sets it from its record
   (34DB0's func_800447F0 allocates it). */
typedef struct UnkStruct_80043430 {
    UnkStruct_8003C14C unk0;
    u8 unk64[8];
    /* 39C00's, given back when the object stops (2B10C's func_8003F2AC:
       the kind whose record's unk4 is 0x5D) */
    struct UnkStruct_800498F0 *unk6C;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u16 unk8A;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F[6];
    u8 unk95[7];
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    u8 unkA2;
    u8 unkA3;
    s16 unkA4;
    s16 unkA6;
    s32 unkA8;
} UnkStruct_80043430;
SIZE_CHECK(UnkStruct_80043430, 0xAC);

void func_80040A00(UnkStruct_8003C14C *list, s32 arg1);
void func_80040DCC(UnkStruct_8003C2A4 *record);
void func_800427E8(UnkStruct_80043430 *obj);
void func_80042AF4(UnkStruct_80043430 *obj, s32 arg1, s32 arg2);
u8 func_80043430(UnkStruct_80043430 *obj, UnkStruct_8003C2A4 *record);
void func_800441DC(UnkStruct_8003C14C *list, s32 arg1);

#endif /* OBJ_30BD0_H */
