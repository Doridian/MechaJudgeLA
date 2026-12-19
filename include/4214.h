/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"
#include "game/object.h"

/* A block of `size` bytes from the game's allocator (its second argument
   a kind of block: 1 for objects, 2 for records), NULL if there is none;
   func_800181D4 gives it back. */
void *func_80017EBC(s32 size, s32 arg1);
void func_800181D4(void *block);

/* A rotation (three rows of three words, 0x10000 = 1.0: D_8009AA38 is the
   identity; func_800188D0 makes it from three angles of 4096 to the turn)
   and a translation. */
typedef struct UnkStruct_800188D0 {
    UnkStruct_80044610 unk0[3];
    UnkStruct_80044610 unk24;
} UnkStruct_800188D0;
SIZE_CHECK(UnkStruct_800188D0, 0x30);

/* One of a list of 0x94 bytes that func_80017994 adds to (D_8009F588 the
   first), D_8009F9E4 the current one (func_80017B60): a position, three
   angles and two matrices made from them. */
typedef struct UnkStruct_80017994 {
    UnkStruct_80044610 unk0; /* func_800177AC's position */
    u8 unkC[0xC];
    s32 unk18; /* func_80017860's angles, last to first */
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    UnkStruct_800188D0 unk28; /* unk58's inverse (func_80018860) */
    UnkStruct_800188D0 unk58; /* from the angles (func_800188D0) */
    s32 unk88; /* its number, from 0 (func_80017B28 finds it) */
    struct UnkStruct_80017994 *unk8C; /* the next */
    struct UnkStruct_80017994 *unk90; /* the previous */
} UnkStruct_80017994;
SIZE_CHECK(UnkStruct_80017994, 0x94);

extern UnkStruct_80017994 *D_8009F9E4;

/* A part of a model, 0x14 bytes (func_80013F08 goes through them until one
   has 0x80 in unk7): its matrix (of D_800A0300; its parent's is the one
   before), and a translation (unk8-unkC, 16ths) and three angles
   (unkE-unk12), each the value itself when its bit of unk7 is set, else
   where it is in the animation's values. */
typedef struct UnkStruct_80013CB8 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7; /* 0x20, 0x10, 8: unk8, unkA, unkC are values; 4, 2, 1: unkE,
                unk10, unk12; 0x80: the last */
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} UnkStruct_80013CB8;
SIZE_CHECK(UnkStruct_80013CB8, 0x14);

/* Two values of the table at D_8009A234 for an angle (4096 to the turn):
   the angle's and a quarter turn less's, signed by the quadrant. */
void func_8001846C(s32 angle, s32 *arg1, s32 *arg2);
void func_800188D0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m);
/* out = m inverted (the rotation transposed, the translation turned back). */
void func_80018860(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out);
void func_80018DC0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m);
void func_80019470(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out);

/* A pool of `count` blocks of `size` bytes (rounded up to 4), after this
   header in one block of func_80017EBC's (its second argument `arg2`):
   func_800195A4 takes a block from it (NULL if none is left),
   func_800195D0 gives one back, func_80019584 frees the pool. */
typedef struct UnkStruct_800194DC {
    s32 unk0;   /* the blocks' size */
    u8 *unk4;   /* the end of the pool */
    s32 unk8;   /* how many blocks */
    s32 unkC;   /* how many are free */
    void *unk10; /* the first free one (each free one's first word: the next) */
} UnkStruct_800194DC;
SIZE_CHECK(UnkStruct_800194DC, 0x14);

UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2);
void func_80019584(UnkStruct_800194DC *pool);
void *func_800195A4(UnkStruct_800194DC *pool);
void func_800195D0(UnkStruct_800194DC *pool, void *block);
s32 func_80019668(void);

#endif /* OBJ_4214_H */
