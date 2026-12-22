/* 4214: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_4214_H
#define OBJ_4214_H

#include "common.h"
#include "game/object.h"
#include "game/model.h"
#include "psyq/libgpu.h"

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
    UnkStruct_8009AA38 unk28; /* unk58's inverse (func_80018860) */
    UnkStruct_8009AA38 unk58; /* from the angles (func_800188D0) */
    s32 unk88; /* its number, from 0 (func_80017B28 finds it) */
    struct UnkStruct_80017994 *unk8C; /* the next */
    struct UnkStruct_80017994 *unk90; /* the previous */
} UnkStruct_80017994;
SIZE_CHECK(UnkStruct_80017994, 0x94);


extern UnkStruct_80017994 *D_8009F9E4;

/* The matrix a new object starts with (2B10C's func_8003C14C). */
extern UnkStruct_8009AA38 D_8009AA38;

/* Commons (14FA8's). */
extern volatile s32 D_8009FA2C; /* a count of frames, read twice in a row (356F8's func_800462D0) */
#ifdef TARGET_PC
#define D_8009FA2C PORT_CLOCK(D_8009FA2C, 0)
#endif
extern s16 D_8009FA44[2]; /* one per player: 300 as 1ADB4's func_80030C60 moves it */
extern struct UnkStruct_80047088 *D_8009FA58[2]; /* one per player (356F8's func_80047554) */

/* Two buffers of 0x34-byte and 0x1C-byte slots for the GPU's primitives,
   each with how far it is filled (D_8009F9F0, D_8009FA90: a slot is taken
   by stepping it on while it is below the end) and its end (D_8009FA28,
   D_8009F9C0): 3803C's func_80047BE8 and func_80049100; 4214 steps the
   second by 0x1C, 2B10C's func_8003C7B8 counts what is left. */
/* libgpu's POLY_G4 with each corner's colour (and the code) as one word
   (5F2F0's func_8006F21C). */
typedef struct UnkStruct_8006F21C {
    OTTag tag;
    u32 unk4; /* r0, g0, b0, code */
    s16 unk8; /* x0, y0 */
    s16 unkA;
    u32 unkC; /* r1, g1, b1 */
    s16 unk10;
    s16 unk12;
    u32 unk14;
    s16 unk18;
    s16 unk1A;
    u32 unk1C;
    s16 unk20;
    s16 unk22;
} UnkStruct_8006F21C;
SIZE_CHECK(UnkStruct_8006F21C, 0x24);

/* libgpu's POLY_GT4 (and POLY_GT3) with each corner's colour, place and
   first two texture coordinates as words (5CCC4's func_8006CB58). */
typedef struct UnkStruct_8006CB58 {
    OTTag tag;
    u32 unk4; /* r0, g0, b0, code */
    s32 unk8; /* x0, y0 */
    u32 unkC; /* u0, v0, clut */
    u32 unk10;
    s32 unk14;
    u32 unk18; /* u1, v1, tpage */
    u32 unk1C;
    s32 unk20;
    u16 unk24; /* u2, v2 */
    u16 unk26;
    u32 unk28;
    s32 unk2C;
    u16 unk30; /* u3, v3 */
    u16 unk32;
} UnkStruct_8006CB58;
SIZE_CHECK(UnkStruct_8006CB58, 0x34);

/* libgpu's POLY_FT4 (and POLY_FT3) the same way (550BC's func_800648E8). */
typedef struct UnkStruct_800648E8_FT {
    OTTag tag;
    u32 unk4; /* r0, g0, b0, code */
    s32 unk8; /* x0, y0 */
    u32 unkC; /* u0, v0, clut */
    s32 unk10;
    u32 unk14; /* u1, v1, tpage */
    s32 unk18;
    u16 unk1C; /* u2, v2 */
    u16 unk1E;
    s32 unk20;
    u16 unk24; /* u3, v3 */
    u16 unk26;
} UnkStruct_800648E8_FT;
SIZE_CHECK(UnkStruct_800648E8_FT, 0x28);

typedef union UnkStruct_8009F9F0 {
    POLY_F4 f4; /* 4214's func_80015F38, and its f3, g3 and ft3 as these */
    POLY_FT4 ft4;
    POLY_GT3 gt3; /* 4214's func_800164F4 */
    POLY_G4 g4;
    POLY_GT4 gt4; /* 4214's func_80014C64 (its colours: a POLY_FT3's, POLY_FT4's and POLY_GT3's too) */
    UnkStruct_80016E6C ft; /* 4214's textured ones (func_80016E6C) */
    DR_TPAGE tpage; /* 5F2F0's func_8006F310 */
    UnkStruct_8006F21C g4w;
    UnkStruct_8006CB58 gt4w;
    UnkStruct_800648E8_FT ftw;
    LINE_F2 f2; /* 5F2F0's func_80072F7C */
    TILE rect; /* 14FA8's func_80025690 */
    DR_MOVE move; /* 14FA8's func_800259D8 */
    u8 unk0[0x34];
} UnkStruct_8009F9F0;
SIZE_CHECK(UnkStruct_8009F9F0, 0x34);

/* A rectangle as C948's func_8001C214 builds it, and as func_8001C148
   copies it, a word at a time. */
typedef union UnkStruct_8001C214 {
    RECT rect;
    u32 unk0[2];
} UnkStruct_8001C214;
SIZE_CHECK(UnkStruct_8001C214, 0x8);

/* A TILE (GPU code 0x60, 0x62 semi-transparent) as C948's func_8001C148
   fills it. */
typedef struct UnkStruct_8001C148 {
    P_TAG tag;
    UnkStruct_8001C214 unk8; /* where and how large */
} UnkStruct_8001C148;
SIZE_CHECK(UnkStruct_8001C148, 0x10);
#ifdef TARGET_PC
_Static_assert(__builtin_offsetof(UnkStruct_8001C148, unk8) == __builtin_offsetof(TILE, x0), "a TILE");
#endif

/* A primitive's tag (no next one, or its depth, which A874's
   func_8001B4A8 sorts it by; its length) and its first colour and code,
   each as one word (48F14's primitives; through u32 pointers, which the
   order of its loads and stores shows). */
#ifdef TARGET_PC
#define SET_TAG_Z(p, _len, _z) (setaddr(p, _z), setlen(p, _len))
#else
#define SET_TAG_Z(p, _len, _z) (*(u32 *) (p) = (_z) | ((_len) << 24))
#endif
#define SET_TAG(p, _len) SET_TAG_Z(p, _len, 0)
/* A corner (n: 0 to 3) as one word, as func_8001047C puts it on the screen. */
#define SET_XY(p, n, _xy) (*(s32 *) &(p)->x##n = (_xy))
/* A corner's texture coordinates, and the clut or the page after them. */
#define SET_UV(p, n, _uv) (*(u32 *) &(p)->u##n = (_uv))
#define SET_COLOUR(p, _colour) (*(u32 *) &(p)->r0 = (_colour))
/* The same, of a corner (n: 0 to 3) of a Gouraud primitive. */
#define SET_COLOUR_N(p, n, _colour) (*(u32 *) &(p)->r##n = (_colour))

typedef union UnkStruct_8009FA90 {
    DR_TPAGE tpage;
    SPRT sprt;
    LINE_F2 f2;
    POLY_F3 f3; /* 48F14's func_8005A828 */
    POLY_F4 f4; /* 48F14's func_8005B088 */
    TILE rect;  /* 48F14's func_8005AB8C */
    POLY_G3 g3; /* 4214's func_80014490, func_8001484C */
    UnkStruct_8001C148 tile; /* C948's func_8001C148 */
    DR_AREA area;     /* A874's D_800A63E0 */
    DR_OFFSET offset;
    u8 unk0[0x1C];
} UnkStruct_8009FA90;
SIZE_CHECK(UnkStruct_8009FA90, 0x1C);

extern UnkStruct_8009FA90 *D_8009F9C0;
extern UnkStruct_8009F9F0 *D_8009F9F0;
extern UnkStruct_8009F9F0 *D_8009FA28;
extern u8 *D_8009FA1C; /* a flag per vertex on the screen, 0x400 of them (func_80013A14; text0's func_8001047C) */
/* A frame count (30BD0's func_800437E8 steps a quarter of its particles'
   colours each frame by it). */
extern s32 D_8009FA50;
/* An actor whose place 2FD70's func_8003F6E4 takes before the player's;
   if set, 3D084's func_8004DF28 measures from it, not from the first
   player. */
extern UnkStruct_8002AD58 *D_8009F9A0;
extern UnkStruct_8009FA90 *D_8009FA90;
/* A slot of D_8009FA90's: the last again when they are full. */
#define NEW_PRIM() (D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)
/* The same, into p (an if: a do ... while (0) round it makes other code). */
#define TAKE_PRIM(p)              \
    if (D_8009FA90 >= D_8009F9C0) \
        p = D_8009FA90;           \
    else                          \
        p = D_8009FA90++

extern s32 D_8009F9B0; /* 0: 3803C's func_800485AC draws */
extern s32 D_8009F9B8; /* the texture page 5CCC4's spheres and rings are drawn with (2FD70's func_8003F854: 0x13E) */
extern s32 D_8009F9B4; /* 14FA8's func_80029748 fills it (3803C's func_800486FC) */
extern s32 D_8009F9FC; /* how long the frame took (228E4's func_800357C0 counts down by it) */
extern s32 D_8009FA00; /* 4 or 5 (3803C's func_800486FC, func_800487CC); 4 and 0xD: what
                         2FD70's func_8003FA34 does at once, not later */
/* 0 when the frame A874's func_8001B4A8 last drew is shown: it waits for
   it before the next (set by func_8001B4A8, cleared elsewhere). */
extern volatile u8 D_8009FA3C;
/* Commons of several objects: where each is declared without `extern`
   (docs/DECOMPILING.md, "Data"). */
extern s32 D_8009FA0C; /* 1: the screen is 640 wide (A16C's func_80019D90); 2 or more:
                         the second player's place counts too (2FD70's
                         func_8003FF7C) */
extern u8 D_8009FA8C[2]; /* (48F14's func_8005A044 clears them) */
extern s32 D_8009FAA4; /* a count of frames: what 39C00's UnkStruct_800498F0's unk4 is
                         compared with */
extern s32 D_8009FA70;
extern s32 D_8009FAA0; /* the texture page of the shadows (func_800164F4) */
extern UnkStruct_8002AD58 *D_8009FA40; /* 3D084's list of the actors */
extern s32 D_8009FAB4;
/* What the texts 5A31C's func_80069D68 runs read and write: 32 counts
   down (x 5), 32 numbers from 0 to 999 and 100 of the mission's own.
   (Commons, and no C defines them: the two objects that use them, 5A31C
   and 670C4, both reach them by lui, so a third's.) */
extern s32 *D_8009F9A4;
extern s32 *D_8009F9F8;
extern s32 *D_8009FAD4;
extern s32 D_8009FACC; /* below 0x82: 356F8's func_80046C84's id (3803C's func_80049260) */

/* What 3803C's func_80047F30 shows (228E4 changes it): the part known. */
typedef struct UnkStruct_8009FA94 {
    u8 unk0[8];
    s32 unk8; /* (48F14's func_80059BFC: the demo's unk1) */
    s32 unkC; /* 2: 3D084's func_8004CAE4 allows 300 actors */
    s32 unk10; /* how the mission ended, 0 to 4 (14FA8's func_80025B7C; 670C4's main plays on by it) */
    u8 unk14[4];
    s32 unk18[4]; /* 0 to 999, at random (5A31C's func_80069B58) */
    s32 unk28[6]; /* (48F14's func_80059BFC: the demo's unk2 to unk7) */
    s32 unk40; /* (48F14's func_80060A0C sets it, from unk44) */
    s32 unk44;
    u8 unk48[4];
    s32 unk4C; /* shown from 1 ("L%02d") */
    u8 unk50[0xC];
    s32 unk5C; /* 1: func_80047F30 shows the numbers (and 3D084's func_8004CAE4 allows 254 actors) */
    s32 unk60; /* (14FA8's func_80025B7C clears it) */
    s32 unk64[2]; /* one per player ("%03ld") */
    s32 unk6C[2][2]; /* two per player ("%02ld/%02ld") */
    s32 unk7C[2]; /* one per player (48F14's func_80059E9C) */
    s32 unk84[2]; /* one per player: their sum below 4, the first number blinks */
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s32 unk98; /* (48F14's func_80059BFC: the demo's unk1) */
    s32 unk9C; /* the opponent's unk134's unk1A (228E4) */
    s32 unkA0[4]; /* whose each of four places is: an actor's unk18, 0 nobody's (228E4's func_800336DC) */
    /* what is ordered, two sorts: of the players' (228E4's
       func_800331CC), and at each of the four places */
    s32 unkB0[2][2];
    s32 unkC0[8];
    s32 unkE0; /* what the player or the opponent (228E4) did last, 0 to 9: 6 and 7,
                  it took and destroyed an actor of kind 0x24's; 8, another
                  did (1ADB4's func_8002D1A0, func_8002D664) */
    s32 *unkE4[4]; /* counts elsewhere (5A31C's func_80069B1C) */
} UnkStruct_8009FA94;
SIZE_CHECK(UnkStruct_8009FA94, 0xF4); /* (the part known) */

/* The four places of UnkStruct_8009FA94's unkA0, in the order the opponent
   takes them: one order or the other (228E4's func_800336DC). */
/* The opponent there is one of (228E4's kind 0x25), or NULL. */
extern struct UnkStruct_800357C0 *D_8009F9EC;
extern UnkStruct_8009FA94 *D_8009FA94;
extern s32 D_8009FA70; /* (48F14's func_80060A0C sets it to 120) */
/* Above 0: the number of the demo 48F14's func_80059BFC loads
   ("%s_%c%d.dem"); it clears it if there is none. */
extern s32 D_8009FA84;
extern s32 D_8009FA18; /* (1AD98's func_8002A598 clears it, by lui: another object's common) */
extern s32 D_8009FA78[2]; /* one per player: the sound its menu plays (14FA8's func_80025E18) */
extern u8 D_8009FA98[2]; /* one per player: & 2, other buttons (14FA8's func_800247A8) */
extern s32 D_8009FA24; /* 1: the game is stopped (14FA8's func_800271A4): 190BC starts no music */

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

/* Two corners of a texture, u and v each (func_80014C64), or all as one
   (48F14's func_800596C4 copies it whole). */
typedef union UnkStruct_8009AF94 {
    u8 unk0[4]; /* u0, v0, u1, v1 */
    u32 unk1;
} UnkStruct_8009AF94;
SIZE_CHECK(UnkStruct_8009AF94, 4);

/* How func_80014C64 draws a streak from one place to another. */
typedef struct UnkStruct_80014C64 {
    u32 unk0; /* two colours */
    u32 unk4;
    s32 unk8; /* two sizes, one per end */
    s32 unkC;
    UnkStruct_8009AF94 unk10;
    u8 unk14; /* its texture's */
    u8 unk15[3];
    s32 unk18; /* flags: 1, 2, 4 */
} UnkStruct_80014C64;
SIZE_CHECK(UnkStruct_80014C64, 0x1C);
/* A matrix copied a word at a time from an array of words (func_80013BD8,
   func_80017994; 5CCC4's
   func_8006CB58; a struct copy is a loop here, and reading the source as
   words, not fields, keeps its first word in a register for the next
   copy as the original does). */
#define COPY_ROTATION(dst, src)                                                \
    {                                                                          \
        (dst)[0].unk0 = (src)[0];                                              \
        (dst)[0].unk4 = (src)[1];                                              \
        (dst)[0].unk8 = (src)[2];                                              \
        (dst)[1].unk0 = (src)[3];                                              \
        (dst)[1].unk4 = (src)[4];                                              \
        (dst)[1].unk8 = (src)[5];                                              \
        (dst)[2].unk0 = (src)[6];                                              \
        (dst)[2].unk4 = (src)[7];                                              \
        (dst)[2].unk8 = (src)[8];                                              \
    }
/* A vector's word i, as an s32[3]'s (func_80016A64, func_80017058): the
   loads and stores of their eye are ordered so, not as a struct's. */
#define AXIS(v, i) (((s32 *) &(v))[i])
/* A matrix and its place copied, both as s32[12]s, as the original's
   vectors (s32[3]) and matrices were: word 0 is a plain word to the
   compiler, not a struct's, and is scheduled so. */
#define COPY_MATRIX(dst, src)                                                  \
    {                                                                          \
        (dst)[0] = (src)[0];                                                   \
        (dst)[1] = (src)[1];                                                   \
        (dst)[2] = (src)[2];                                                   \
        (dst)[3] = (src)[3];                                                   \
        (dst)[4] = (src)[4];                                                   \
        (dst)[5] = (src)[5];                                                   \
        (dst)[6] = (src)[6];                                                   \
        (dst)[7] = (src)[7];                                                   \
        (dst)[8] = (src)[8];                                                   \
        (dst)[9] = (src)[9];                                                   \
        (dst)[10] = (src)[10];                                                 \
        (dst)[11] = (src)[11];                                                 \
    }
/* A vector the sum of two, all three as s32[3]s. */
#define ADD_VECTORS(dst, a, b)                                                 \
    {                                                                          \
        (dst)[0] = (a)[0] + (b)[0];                                            \
        (dst)[1] = (a)[1] + (b)[1];                                            \
        (dst)[2] = (a)[2] + (b)[2];                                            \
    }

void func_80013A14(void);
void func_80013AA0(s32 arg0, s32 arg1);
void func_80013AB4(void);
/* Sets an instance of a model up (func_80013BD8: and its rotation to the
   identity). */
void func_80013AF0(UnkStruct_8003CF6C *inst, UnkStruct_8003CDAC *model, s32 flags);
void func_80013BD8(UnkStruct_8003CF6C *inst, UnkStruct_8003CDAC *model, s32 flags);
void func_80013C80(void);
/* A part's matrix (D_800A0300[i]) from its parent's and its animation. */
void func_80013CB8(s32 i, UnkStruct_8003A90C *part, s16 *values, s32 frame);
/* v into the GTE (handwritten). */
void func_80013ECC(UnkStruct_80044610 *v);
/* An instance's vertices onto the screen: 1, or 0 when it doesn't show. */
s32 func_80013F08(UnkStruct_8003CF6C *inst);
void func_80014164(UnkStruct_8003B144 *where, UnkStruct_8009AA38 *in, UnkStruct_8009AA38 *out,
                   UnkStruct_8009AA38 *view);
void func_8001428C(UnkStruct_8003CF6C *inst, UnkStruct_8003B144 *where);
/* A star and a disc round a point on the screen (5F2F0's func_80070158),
   of n triangles, near closer than the point's depth. */
void func_80014490(SVECTOR *pos, u32 c1, u32 c2, s32 n, s32 size, s32 near, s32 angle);
void func_8001484C(SVECTOR *pos, u32 c1, u32 c2, s32 n, s32 size, s32 near, s32 angle);
/* A streak between two places (48F14's func_800596C4: arg3 a random
   number). */
void func_80014C64(UnkStruct_80044610 *from, UnkStruct_80044610 *to, UnkStruct_80014C64 *def, s32 arg3);
/* A polygon onto the screen (into ctx): whether it shows. */
s32 func_80015B68(UnkStruct_8003A9A0 *poly, UnkStruct_80015830 *ctx, UnkStruct_8001484C *sizes, s32 depth);
/* A polygon's primitive. */
void func_80015F38(UnkStruct_8003A9A0 *poly, UnkStruct_80015830 *ctx, UnkStruct_800172A8 *colours,
                   SVECTOR *normals);
/* An instance's polygons of the groups that have a bit in groups. */
void func_80016A64(UnkStruct_8003CF6C *inst, s32 arg1, s32 groups);
void func_800164F4(UnkStruct_8003CF6C *inst);
/* A corner's texture coordinates for a reflection (an environment map). */
void func_80016C88(SVECTOR *v, SVECTOR *n, UnkStruct_80044610 *eye, u8 *uv);
/* A reflecting polygon's reflection. */
void func_80016E6C(UnkStruct_8003A9A0 *poly, UnkStruct_80015830 *ctx, SVECTOR *normals, SVECTOR *verts);
/* The same, of the polygons that have a bit in mask too. */
void func_80017058(UnkStruct_8003CF6C *inst, u32 *mask, s32 groups);
/* A polygon on its own (3B290's func_8004C5C8). */
s32 func_800172A8(s32 arg0, u8 kind, UnkStruct_800172A8 *tex, UnkStruct_800172A8_Points *at);
/* Draws an instance unless it has none or flags has 0x20: whether it
   showed. */
u8 func_80017508(UnkStruct_8003CF6C *inst, u32 *flags, s32 arg2);
s32 func_800175A0(UnkStruct_8003CF6C *inst, s32 groups, UnkStruct_8003B144 *where, u32 *mask);
/* An instance's frame (and its size). */
void func_800175F8(UnkStruct_8003CF6C *inst, s32 frame);
/* Where an instance's vertex i is. */
void func_80017668(UnkStruct_8003CF6C *inst, s32 i, UnkStruct_80044610 *out);
void func_8001774C(void);
void func_80017764(void);
void func_800177AC(UnkStruct_80044610 *pos);
void func_80017860(s32 rx, s32 ry, s32 rz);
/* m (its rows and translation) through the current view into out. */
void func_800178DC(UnkStruct_8009AA38 *m, UnkStruct_8009AA38 *out);
/* Adds a view to the list: its number. */
s32 func_80017994(void);
UnkStruct_80017994 *func_80017B28(s32 id);
void func_80017B60(s32 id);
/* Whether the allocator's list of free ranges is full (D_8009F594 has
   reached D_8009F5A0: 30BD0's func_80043430 halves its particles then). */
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
s32 func_8001814C(intptr_t addr);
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
void func_80018860(UnkStruct_8009AA38 *m, UnkStruct_8009AA38 *out);
/* A rotation from three angles (4096 to the turn), in two orders. */
void func_800188D0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m);
void func_80018DC0(s32 rx, s32 ry, s32 rz, UnkStruct_800188D0 *m);
/* A rotation with a (and b) as one of its rows. */
void func_800192AC(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m);
void func_80019310(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_800188D0 *m);
void func_8001937C(UnkStruct_80044610 *a, UnkStruct_800188D0 *m);
void func_800193F8(UnkStruct_80044610 *a, UnkStruct_800188D0 *m);
/* out = m's rotation transposed. */
void func_80019470(UnkStruct_800188D0 *m, UnkStruct_800188D0 *out);
UnkStruct_800194DC *func_800194DC(s32 count, s32 size, s32 arg2);

/* Blocks for a type's objects, `count` of them, or pointers to them; a pool
   of them.  The port needs both sizes, the PlayStation's and its own
   (port/include/game_heap.h): ALLOC_SIZES is for what isn't one type, its
   size and the PlayStation's; SIZES_OF is what stands for a type's size
   until ALLOC_BOTH (an actor's answer to message 1, func_8003BE2C's). */
#ifdef TARGET_PC
#include "game_heap.h"
#define ALLOC(type, kind) port_alloc(sizeof(type), PSX_SIZEOF(type), kind)
#define ALLOC_ARRAY(count, type, kind) port_alloc((count) * sizeof(type), (count) * PSX_SIZEOF(type), kind)
#define ALLOC_POINTERS(count, type, kind) port_alloc((count) * sizeof(type *), (count) * 4, kind)
#define ALLOC_SIZES(size, psx, kind) port_alloc(size, psx, kind)
#define ALLOC_POOL(count, type, kind) port_pool(count, sizeof(type), PSX_SIZEOF(type), kind)
#define ALLOC_MALLOC(type, kind) port_malloc(sizeof(type), PSX_SIZEOF(type))
#define ALLOC_BOTH(sizes, kind) port_alloc_sizes(sizes, kind)
#define SIZES_OF(type) PORT_SIZES(sizeof(type), PSX_SIZEOF(type))
#define SIZES_OF_POINTER PORT_SIZES(sizeof(void *), 4)
#else
#define ALLOC(type, kind) func_80017EBC(sizeof(type), kind)
#define ALLOC_ARRAY(count, type, kind) func_80017EBC((count) * sizeof(type), kind)
#define ALLOC_POINTERS(count, type, kind) func_80017EBC((count) * sizeof(type *), kind)
#define ALLOC_SIZES(size, psx, kind) func_80017EBC(size, kind)
#define ALLOC_POOL(count, type, kind) func_800194DC(count, sizeof(type), kind)
#define ALLOC_MALLOC(type, kind) func_8001E240(sizeof(type), kind)
#define ALLOC_BOTH(sizes, kind) func_80017EBC(sizes, kind)
#define SIZES_OF(type) sizeof(type)
#define SIZES_OF_POINTER sizeof(void *)
#endif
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
