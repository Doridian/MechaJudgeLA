/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"
#include "game/object.h"

void func_80013AA0(u8 arg0, u8 arg1);
void func_800164F4(UnkStruct_8003CF6C *arg0);
void func_80017508(UnkStruct_8003CF6C *arg0, s32 *arg1, u8 arg2);
void func_800175A0(UnkStruct_8003CF6C *arg0, u8 arg1, UnkStruct_8003B144 *arg2, u32 *arg3);
/* 1 when D_8009F594 has reached D_8009F5A0 (30BD0's func_80043430 halves
   its particles then). */
s32 func_80017B88(void);
/* A block of `size` bytes from the game's allocator (its second argument
   a kind of block: 1 for objects, 2 for records), NULL if there is none;
   func_800181D4 gives it back. */
void *func_80017EBC(s32 size, s32 arg1);
void func_800181D4(void *block);

/* Two values of the table at D_8009A234 for an angle (4096 to the turn):
   the angle's and a quarter turn less's, signed by the quadrant. */
void func_8001846C(s32 angle, s32 *arg1, s32 *arg2);
/* A rotation from three angles of 4096 to the turn (2B10C's
   func_8003C2A4, 39C00's func_80049980). */
void func_800188D0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *out);
/* A rotation from three angles (2B10C's func_8003AA94). */
UnkStruct_800188D0 *func_80018DC0(s32 arg0, s32 arg1, s32 arg2, UnkStruct_800188D0 *out);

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
s32 func_800196C4(void);

/* The matrix a new object starts with (2B10C's func_8003C14C). */
extern UnkStruct_8009AA38 D_8009AA38;

/* Two buffers of 0x34-byte and 0x1C-byte slots, each with how far it is
   filled (D_8009F9F0, D_8009FA90: 4214 steps the second by 0x1C) and its
   end (D_8009FA28, D_8009F9C0): 2B10C's func_8003C7B8 counts what is
   left. */
typedef struct UnkStruct_8009F9F0 {
    u8 unk0[0x34];
} UnkStruct_8009F9F0;
SIZE_CHECK(UnkStruct_8009F9F0, 0x34);

typedef struct UnkStruct_8009FA90 {
    u8 unk0[0x1C];
} UnkStruct_8009FA90;
SIZE_CHECK(UnkStruct_8009FA90, 0x1C);

extern UnkStruct_8009FA90 *D_8009F9C0;
extern UnkStruct_8009F9F0 *D_8009F9F0;
extern UnkStruct_8009F9F0 *D_8009FA28;
/* A frame count (30BD0's func_800437E8 steps a quarter of its particles'
   colours each frame by it). */
extern s32 D_8009FA50;
/* (2FD70's func_8003FF7C: 2 or more, the second player's place counts
   too) */
extern s32 D_8009FA0C;
/* An actor whose place 2FD70's func_8003F6E4 takes before the player's */
extern UnkStruct_8003BA50 *D_8009F9A0;
/* 4 and 0xD: what 2FD70's func_8003FA34 does at once, not later */
extern s32 D_8009FA00;
extern UnkStruct_8009FA90 *D_8009FA90;

#endif /* OBJ_4214_H */
