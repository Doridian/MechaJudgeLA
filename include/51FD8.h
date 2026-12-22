/* 51FD8: what other objects use of it (docs/DECOMPILING.md, "Headers"):
   a mission's ground (a grid of sectors, D_8009F80C and D_8009F808), the
   actors near each player and the grid they are put in to find which
   touch (func_80062FB4). */
#ifndef OBJ_51FD8_H
#define OBJ_51FD8_H

#include "common.h"
#include "39C00.h"
#include "5491C.h"
#include "A16C.h"
#include "game/model.h"
#include "psyq/libgte.h"
#include "game/object.h"

/* The tags func_800639D4 and func_80063DC8 look for (the four letters in
   the code). */
#define TAG_GRDB 0x47524442 /* "GRDB" */
#define TAG_SLFX 0x534C4658 /* "SLFX" */
#define TAG_SCLA 0x53634C41 /* "ScLA" */
#define TAG_SCTA 0x53635441 /* "ScTA" */
#define TAG_SECT 0x53656374 /* "Sect" */

/* A set of animated texture coordinates (an entry of a ScTA chunk;
   func_80063568 steps it). */
typedef struct UnkStruct_80063568 {
    u8 unk0; /* how many frames */
    u8 unk1; /* the frame */
    u8 unk2; /* 0: up, 1: down, 2: up and down, 3: at random; 0x10 and 0x11: along a sine */
    u8 unk3; /* flags: 1: four corners, not three; 2: going down (unk2 2); 4: stopped */
    s16 unk4; /* a frame's time (unk2 0x10 and up: the angle's step) */
    s16 unk6; /* what is left of it (the angle) */
    UnkStruct_80016C88 *unk8; /* the frames' */
    UnkStruct_80016C88 *unkC; /* the sector's (its unk8) */
} UnkStruct_80063568;
SIZE_CHECK(UnkStruct_80063568, 0x10);

/* A ScTA chunk, once in the list D_8009FA04. */
typedef struct UnkStruct_8009FA04 {
    struct UnkStruct_8009FA04 *unk0; /* the next */
    s32 unk4;
    s32 unk8; /* how many */
    UnkStruct_80063568 unkC[1];
} UnkStruct_8009FA04;
SIZE_CHECK(UnkStruct_8009FA04, 0x1C); /* (the part known: unkC goes on) */

/* The lights' effects the sectors name (SLFX chunks; func_800654F8 does
   one): bits 28 to 31 its kind. */
typedef struct UnkStruct_800A6F38 {
    s8 unk0; /* how many */
    s8 unk1; /* the one done last, or -1 */
    u32 unk4[9];
} UnkStruct_800A6F38;
SIZE_CHECK(UnkStruct_800A6F38, 0x28);

/* The state of the effects of kind 1: 0x100 values that go down to their
   half (unk100) and up again, then start from a random one. */
typedef struct UnkStruct_800A2730 {
    u8 unk0[0x100];
    u8 unk100[0x100];
    u8 unk200; /* the time left over */
    u8 unk201; /* 1: there is one */
    u8 unk202[2];
} UnkStruct_800A2730;
SIZE_CHECK(UnkStruct_800A2730, 0x204);

/* The ground's highest points, a value for 0x4000 each way (550BC's
   func_800695A8 makes it, func_80069A38 reads it). */
typedef struct UnkStruct_800A2940 {
    s32 unk0; /* where it starts, z and x */
    s32 unk4; /* a row's length */
    s32 unk8; /* the last row it is read at */
    s8 *unkC;
} UnkStruct_800A2940;
SIZE_CHECK(UnkStruct_800A2940, 0x10);

/* The ends of the ground that is played in. */
typedef struct UnkStruct_800A2950 {
    s32 unk0; /* z */
    s32 unk4;
    s32 unk8; /* x */
    s32 unkC;
    u32 unk10; /* 0x36 / (unk4 - unk0), and 0x36 / (unkC - unk8) */
    u32 unk14;
} UnkStruct_800A2950;
SIZE_CHECK(UnkStruct_800A2950, 0x18);

/* Where a player looks (550BC's func_80066C9C). */
typedef struct UnkStruct_800A3190 {
    s32 unk0; /* z */
    s32 unk4; /* x */
} UnkStruct_800A3190;
SIZE_CHECK(UnkStruct_800A3190, 8);

/* The actors a player's comes near to (func_800620D8), a ring of 8. */
typedef struct UnkStruct_800A8DC0_4 {
    s32 unk0; /* its unk8 when it was listed */
    UnkStruct_8002AD58 *unk4;
} UnkStruct_800A8DC0_4;
SIZE_CHECK(UnkStruct_800A8DC0_4, 8);

typedef struct UnkStruct_800A8DC0 {
    u8 unk0; /* how many since the frame began: more than 8 overwrite the first
                (41EA0's func_8005220C takes 8 at most) */
    u8 unk1[3];
    UnkStruct_800A8DC0_4 unk4[8];
} UnkStruct_800A8DC0;
SIZE_CHECK(UnkStruct_800A8DC0, 0x44);

/* An actor in a cell of D_8009F820's grid, and the one below it. */
typedef struct UnkStruct_800A2990 {
    UnkStruct_8002AD58 *unk0;
    struct UnkStruct_800A2990 *unk4;
} UnkStruct_800A2990;
SIZE_CHECK(UnkStruct_800A2990, 8);

/* That grid: a cell is 0x8000 of the ground's each way. */
typedef struct UnkStruct_800A2970 {
    s32 unk0; /* its first cell, z and x */
    s32 unk4;
    s32 unk8; /* its size */
    s32 unkC;
    s32 unk10; /* the whole ground's */
    s32 unk14;
} UnkStruct_800A2970;
SIZE_CHECK(UnkStruct_800A2970, 0x18);

/* An actor that can be stood on (func_8006314C). */
typedef struct UnkStruct_800A31A0 {
    UnkStruct_8002AD58 *unk0;
    u8 unk4;
} UnkStruct_800A31A0;
SIZE_CHECK(UnkStruct_800A31A0, 8);

/* A place over the ground's map: z, x, the height. */
typedef struct UnkStruct_800A2600 {
    s32 unk0; /* z */
    s32 unk4; /* x */
    s32 unk8; /* the height */
} UnkStruct_800A2600;
SIZE_CHECK(UnkStruct_800A2600, 0xC);

/* The .bss, in address order (GCC puts it in the order it is declared). */
/* 550BC's func_80067914's: the line's ends and where it meets a wall, from
   the cell's corner (each wall it meets: D_800A3260 on). */
extern UnkStruct_800A2600 D_800A2600;
extern UnkStruct_800A2600 D_800A2610;
extern UnkStruct_800A2600 D_800A2620;
extern u8 D_800A2630[0x100]; /* the lights' texture, 16 by 16 (550BC) */
extern UnkStruct_800A2730 D_800A2730;
extern UnkStruct_800A2940 D_800A2940;
extern UnkStruct_800A2950 D_800A2950;
extern UnkStruct_800A2970 D_800A2970;
extern UnkStruct_800A2990 D_800A2990[0x100];
extern UnkStruct_800A3190 D_800A3190[2]; /* one per player */
extern UnkStruct_800A31A0 D_800A31A0[0x18];
/* The walls 550BC's func_80067914 meets: where, which side and how high. */
extern u32 D_800A3260[8];
extern s32 D_800A3280[8];
extern UnkStruct_800A2600 D_800A32A0[8];
extern s32 D_800A3300[8];

/* Commons */
extern UnkStruct_800A6F38 D_800A6F38;
extern UnkStruct_800A8DC0 D_800A8DC0[2]; /* one per player */
/* The ground's textures by number, CLUT << 16 | page (func_80063C5C);
   the last the reflections' (4214). */
extern u32 D_800A8E80[10];
/* Per player, the 5 by 5 sectors around where it looks: a mask of their 4
   by 4 parts that show each. */
extern UnkStruct_80064460 D_800AB3B8[2][5 * 5];

void func_800617D8(void);
void func_80061860(void);
s32 func_800618CC(UnkStruct_800175F8 *box, UnkStruct_80044610 *pos, s32 radius, s32 count, s32 stride);
s32 func_800619C0(UnkStruct_8009AA38 *m, UnkStruct_800175F8 *box, UnkStruct_800175F8 *boxes, s32 count, s32 stride);
/* Which of two models' boxes touch: a bit from bit 31 down for each of
   a's, one from bit 15 down for each of b's; 0: none. */
s32 func_80061CAC(UnkStruct_8003CF6C *a, UnkStruct_8003CF6C *b);
void func_80062EB8(s32 player);
void func_80062FB4(void);
void func_80063134(void);
/* Adds an actor and a byte to a table of 0x18 (D_800A31A0, D_8009F838 of
   them): 0 when it is full (30BD0's func_80041488, func_80041C6C). */
s32 func_8006314C(UnkStruct_8002AD58 *obj, u8 arg1);
/* Takes the actor out of that table (message 5 of 30BD0's kinds). */
void func_80063194(UnkStruct_8002AD58 *obj);
/* The actor of that table that is under a position, with its height, the
   direction up on it and its byte; or NULL. */
UnkStruct_8002AD58 *func_8006320C(UnkStruct_80044610 *pos, UnkStruct_80044610 *up, s32 *height, u8 *value);
union UnkStruct_80012E1C; /* 361C.h's */
/* (Returns 5CCC4's D_8009FA08, which 361C's func_80012E1C uses while the
   models are read: 14FA8's func_80024A24.) */
union UnkStruct_80012E1C *func_80063428(void);
void func_800634F4(void);
void func_80063568(s32 elapsed);
void func_800639D4(UnkStruct_80019CA0 *chunks, s32 size, s32 index);
void func_80063C20(UnkStruct_80019C38 *entry);
#if VERSION_US
void func_80063C5C(UnkStruct_80019C38 *entry);
#else
void func_80063C5C(UnkStruct_80019CA0 *chunks, s32 size, s32 index);
#endif
/* us's func_80063C5C: what the loader (14FA8's func_80024EC8) calls in eu
   and de. */
#if VERSION_EU
void func_8006445C_eu(UnkStruct_80019C38 *entry);
#elif VERSION_DE
void func_80064098_de(UnkStruct_80019C38 *entry);
#endif
void func_80063DC8(UnkStruct_80019C38 *entry);
/* Whether a ball at v (in the view, 16ths), radius around, may show on the
   screen. */
s32 func_80063FF8(SVECTOR *v, s32 radius);
#ifdef TARGET_PC
void port_wide_actors(s32 player);
#endif

#endif /* OBJ_51FD8_H */
