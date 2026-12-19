/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"
#include "game/object.h"
#include "game/model.h"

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

/* The identity matrix. */
extern UnkStruct_800188D0 D_8009AA38;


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

void func_80013A14(void);
void func_80013AA0(s32 arg0, s32 arg1);
void func_80013AB4(void);
/* Sets an instance of a model up (func_80013BD8: and its rotation to the
   identity). */
void func_80013AF0(UnkStruct_80013AF0 *inst, UnkStruct_80017668 *model, s32 flags);
void func_80013BD8(UnkStruct_80013AF0 *inst, UnkStruct_80017668 *model, s32 flags);
void func_80013C80(void);
/* A part's matrix (D_800A0300[i]) from its parent's and its animation. */
void func_80013CB8(s32 i, UnkStruct_80013CB8 *part, s16 *values, s32 frame);
/* v into the GTE (handwritten). */
void func_80013ECC(UnkStruct_80044610 *v);
/* An instance's vertices onto the screen: 1, or 0 when it doesn't show. */
s32 func_80013F08(UnkStruct_80013AF0 *inst);
void func_80014164(UnkStruct_80014164 *where, UnkStruct_800188D0 *in, UnkStruct_800188D0 *out,
                   UnkStruct_800188D0 *view);
void func_8001428C(UnkStruct_80013AF0 *inst, UnkStruct_80014164 *where);
/* A polygon onto the screen (into ctx): whether it shows. */
s32 func_80015B68(UnkStruct_80015B68 *poly, UnkStruct_80015830 *ctx, UnkStruct_8001484C *sizes, s32 depth);
/* A polygon's primitive. */
void func_80015F38(UnkStruct_80015B68 *poly, UnkStruct_80015830 *ctx, UnkStruct_800172A8 *colours,
                   SVECTOR *normals);
/* An instance's polygons of the groups that have a bit in groups. */
void func_80016A64(UnkStruct_80013AF0 *inst, s32 arg1, s32 groups);
/* The same, of the polygons that have a bit in mask too. */
void func_80017058(UnkStruct_80013AF0 *inst, u32 *mask, s32 groups);
/* Draws an instance unless it has none or flags has 0x20: whether it
   showed. */
u8 func_80017508(UnkStruct_80013AF0 *inst, u32 *flags, s32 arg2);
s32 func_800175A0(UnkStruct_80013AF0 *inst, s32 groups, UnkStruct_80014164 *where, u32 *mask);
/* An instance's frame (and its size). */
void func_800175F8(UnkStruct_80013AF0 *inst, s32 frame);
/* Where an instance's vertex i is. */
void func_80017668(UnkStruct_80013AF0 *inst, s32 i, UnkStruct_80044610 *out);
void func_8001774C(void);
void func_80017764(void);
void func_800177AC(UnkStruct_80044610 *pos);
void func_80017860(s32 rx, s32 ry, s32 rz);
/* m (its rows and translation) through the current view into out. */
void func_800178DC(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out);
/* Adds a view to the list: its number. */
s32 func_80017994(void);
UnkStruct_80017994 *func_80017B28(s32 id);
void func_80017B60(s32 id);
/* Whether the allocator's list of free ranges is full. */
s32 func_80017B88(void);
void func_80017BA0(void);
void func_80017BE8(void);
/* The allocator's three pools (count blocks of size each). */
void func_80017C68(s32 size0, s32 count0, s32 size1, s32 count1, s32 size2, s32 count2);
void func_80017D20(void);
s32 func_80017D5C(s32 size);
s32 func_80017E0C(s32 size);
/* A block of `size` bytes from the game's allocator, NULL if there is
   none; func_800181D4 gives it back.  The kind: 0 from Psy-Q's malloc3
   (CA7C's func_8001E240), 1 from the top of D_8009FA9C's block (objects),
   2 from its bottom (records), 3 from the pools if one has room. */
void *func_80017EBC(s32 size, s32 kind);
s32 func_8001814C(s32 addr);
void func_800181D4(void *block);
/* The size func_80017EBC wrote before a block. */
s32 func_80018460(s32 *block);
/* Two values of the table at D_8009A234 for an angle (4096 to the turn):
   the angle's and a quarter turn less's, signed by the quadrant
   (func_80018534: the first only). */
void func_8001846C(s32 angle, s32 *arg1, s32 *arg2);
s32 func_80018534(s32 angle);
/* The angle of (x, y), 256 to the turn (the octant, then a straight line
   through it). */
s32 func_80018580(s32 x, s32 y);
u32 func_800187C8(u32 value);
u32 func_80018818(u32 divisor);
/* out = m inverted (the rotation transposed, the translation turned back). */
void func_80018860(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out);
/* A rotation from three angles (4096 to the turn), in two orders. */
void func_800188D0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m);
void func_80018DC0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m);
/* A rotation with a (and b) as one of its rows. */
void func_800192AC(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m);
void func_80019310(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m);
void func_8001937C(UnkStruct_80044610 *a, UnkStruct_800188D0 *m);
void func_800193F8(UnkStruct_80044610 *a, UnkStruct_800188D0 *m);
/* out = m's rotation transposed. */
void func_80019470(UnkStruct_800188D0 *m, UnkStruct_80044610 *out);
UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2);
void func_80019584(UnkStruct_800194DC *pool);
void *func_800195A4(UnkStruct_800194DC *pool);
void func_800195D0(UnkStruct_800194DC *pool, void *block);
/* The leading zeros of value (32 for 0). */
s32 func_800195F0(u32 value);
/* The next of two lagged sums of D_800A0480 (func_800196C4: D_800A04D0),
   which func_800197A8 fills from func_80019720 (seed * 16807 mod
   0x7FFFFFFF, each call). */
s32 func_80019668(void);
s32 func_800196C4(void);
s32 func_80019720(void);
void func_800197A8(s32 seed);
void func_80019828(void);
void func_800198DC(void);

#endif /* OBJ_4214_H */
