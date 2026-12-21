/* 5F2F0: what other objects use of it (docs/DECOMPILING.md, "Headers").
   Three kinds of object (2B10C's func_8003E984 makes them by their
   record's kind): 0x5C (func_8006EB80, its handler 5CCC4's
   func_8006E814), 0x59 (func_8007043C) and 0x58 (func_80074024); a pool
   of beams (D_800A3538, func_8006F0E8 starts one); and a list of
   emitters (D_8009F38C). */
#ifndef OBJ_5F2F0_H
#define OBJ_5F2F0_H

#include "common.h"
#include "game/object.h"
#include "game/model.h"
#include "2B10C.h"
#include "A16C.h"
#include "psyq/libgte.h"

/* A colour, a word with r, g, b in its upper three bytes. */
typedef union UnkStruct_8006F898 {
    u32 unk0;
    u8 unk1[4];
} UnkStruct_8006F898;
SIZE_CHECK(UnkStruct_8006F898, 4);

/* The object of kind 0x5C, 0xA0 bytes: func_8006EB80 makes it from its
   record (2B10C's UnkStruct_8003C590); its handler is 5CCC4's
   func_8006E814. */
typedef struct UnkStruct_8006EB80 {
    UnkStruct_8003C14C unk0;
    u16 unk64; /* the record's unk40: doubled with unk98 & 4, again with 0x10; the base's unk8 or unkA (unk98 & 1) */
    u8 unk66[2];
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 unk74; /* 5 */
    s16 unk76; /* 0x14 */
    s16 unk78;
    s16 unk7A; /* 0xE2 */
    s16 unk7C;
    s16 unk7E; /* 0xE2 */
    s16 unk80; /* 0x20 */
    s16 unk82; /* 0x19 */
    s16 unk84; /* 5 */
    s16 unk86;
    UnkStruct_8006F898 unk88; /* its inner edge's colour */
    UnkStruct_8006F898 unk8C; /* its outer edge's */
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    u16 unk98; /* flags: 1, 4, 0x10 */
    s16 unk9A; /* the base's unk12 when 5CCC4's func_8006D520 last ran */
    struct UnkStruct_8006C84C *unk9C; /* with unk98 & 0x40, a sphere (5CCC4's func_8006E814) */
} UnkStruct_8006EB80;
SIZE_CHECK(UnkStruct_8006EB80, 0xA0);

/* A beam, 0x48 bytes, in the pool D_800A3538 (ten of them): a segment of
   length unk34 that moves from unk4 by unk28 (a 16th per step, unk3C
   steps); func_8006F310 draws it. */
typedef struct UnkStruct_8006EEF8 {
    UnkStruct_8003BEF0 unk0;
    UnkStruct_80044610 unk4; /* where it starts */
    UnkStruct_80044610 unk10[2]; /* its back end and its front end */
    UnkStruct_80044610 unk28; /* how far it goes per step (x 16) */
    s16 unk34; /* its length (a 16th) */
    s16 unk36;
    s16 unk38;
    u16 unk3A; /* steps so far */
    u16 unk3C; /* how many steps */
    u16 unk3E; /* flags: 0x8000, the first step (not counted) */
    u32 unk40; /* its colour (<< 8) */
    s16 unk44; /* its width */
    u8 unk46[2];
} UnkStruct_8006EEF8;
SIZE_CHECK(UnkStruct_8006EEF8, 0x48);

extern UnkStruct_8003BE2C D_800A3538;

/* A tACT record of kind 0x59, 0x58 bytes (func_800703A8 keeps a copy,
   func_8007043C makes the object). */
typedef struct UnkStruct_800703A8 {
    UnkStruct_8003C2A4 unk0;
    s16 unk34; /* the object's unk12 */
    u8 unk36; /* the object's unk8E */
    u8 unk37;
    u16 unk38; /* the object's unk66 */
    s16 unk3A; /* the object's unk68 */
    s16 unk3C; /* the object's unk6A */
    u8 unk3E[3]; /* the object's unk6C to unk77 */
    u8 unk41[3];
    u8 unk44[3];
    u8 unk47[3];
    s16 unk4A; /* two angles (< 0: a random one up to minus it) */
    s16 unk4C;
    s16 unk4E; /* how fast it moves */
    s16 unk50; /* the object's unk9A */
    u8 unk52; /* the object's unk8F */
    u8 unk53;
    s16 unk54; /* the object's unk90 (< 0: a random one up to minus it) */
    u16 unk56; /* the object's unk8C */
} UnkStruct_800703A8;
SIZE_CHECK(UnkStruct_800703A8, 0x58);

/* The object of kind 0x59, 0x9C bytes: func_8007043C makes it from its
   record; its handler is func_8006FF44, func_80070048 moves them and
   func_80070158 draws them; two colours (unk78, unk7C) go back and forth
   between two values each (func_8006F898, func_8006FB7C). */
typedef struct UnkStruct_8007043C {
    UnkStruct_8003C14C unk0;
    u8 unk64[2];
    s16 unk66; /* how fast unk12 changes */
    s16 unk68; /* how many steps unk78 takes */
    s16 unk6A; /* how many steps unk7C takes */
    u8 unk6C[3]; /* unk78's ends */
    u8 unk6F[3];
    u8 unk72[3]; /* unk7C's ends */
    u8 unk75[3];
    UnkStruct_8006F898 unk78;
    UnkStruct_8006F898 unk7C;
    s16 unk80[3]; /* how fast unk78's r, g, b change (x 4096 / 300) */
    s16 unk86[3]; /* and unk7C's */
    u16 unk8C; /* flags: 1 (back and forth), 2, 4 */
    u8 unk8E;
    u8 unk8F;
    s16 unk90;
    u8 unk92[2];
    SVECTOR unk94; /* how fast it moves; pad: how fast vy changes */
} UnkStruct_8007043C;
SIZE_CHECK(UnkStruct_8007043C, 0x9C);

/* An end of an UnkStruct_8007377C, 0x20 bytes: a point of an actor's
   model (func_80073590), or a place (func_80073500). */
typedef struct UnkStruct_80073590 {
    UnkStruct_8003CF6C *unk0; /* the model, or NULL */
    UnkStruct_8002AD58 *unk4; /* the actor it is of, or NULL */
    s32 unk8; /* the actor's unk8 (it may go meanwhile: func_80071B40) */
    union {
        s8 unk0; /* with unk0: the model's point (2B10C's func_8003D0F0) */
        UnkStruct_80044610 unk1; /* else, or once the actor is gone: the place */
    } unkC;
    u16 unk18; /* flags: 1, 2, 8, 0x10 (func_80070730) */
    s16 unk1A; /* how far from the point (< 0: x the model's unk46 / -4096) */
    s16 unk1C;
    u8 unk1E[2];
} UnkStruct_80073590;
SIZE_CHECK(UnkStruct_80073590, 0x20);

/* A strand's points' velocities (func_80071B40). */
typedef struct UnkStruct_80071B40 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} UnkStruct_80071B40;
SIZE_CHECK(UnkStruct_80071B40, 6);

/* One of an UnkStruct_8007377C's strands, 0x10 bytes. */
typedef struct UnkStruct_80070E48 {
    UnkStruct_80044610 *unk0; /* unk8 + 1 points */
    UnkStruct_80071B40 *unk4; /* their velocities, with the arc's unk14 */
    s16 unk8; /* how many segments */
    u8 unkA[2];
    u8 unkC; /* three values counted down (func_800718B8) */
    u8 unkD;
    u8 unkE;
    u8 unkF;
} UnkStruct_80070E48;
SIZE_CHECK(UnkStruct_80070E48, 0x10);

/* A strand's points on their way onto the screen (func_80072F7C), in
   place: func_8001047C's in and out. */
typedef union UnkStruct_80072F7C {
    SVECTOR in[100];
    UnkStruct_8001047C out[100];
} UnkStruct_80072F7C;

/* An arc, 0x2C bytes, between two ends (func_8007377C makes it, in the
   list D_8009F38C): unkC strands of points between them. */
typedef struct UnkStruct_8007377C {
    struct UnkStruct_8007377C *unk0; /* the next in D_8009F38C */
    UnkStruct_80073590 *unk4; /* its ends */
    UnkStruct_80073590 *unk8;
    s16 unkC; /* how many strands */
    /* flags: 1 (and 0x2000), 2, 8, 0x20, 0x800 (it has had a step),
       0x1000 (it goes: func_80073BA8), 0x4000, 0x8000 */
    u16 unkE;
    UnkStruct_80070E48 *unk10; /* the strands */
    s16 unk14; /* not 0: the points move (UnkStruct_80070E48's unk4) */
    s16 unk16; /* how far the strands stray from the line (>> 7: func_80070E48) */
    s16 unk18; /* counted down from unk28 (with flags 2) */
    u8 unk1A; /* a colour, r, g, b */
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u16 unk1E; /* how fast each fades (x 4096) */
    u16 unk20;
    u16 unk22;
    s16 unk24; /* above 0: what message 0xE carries to the actors its ends are of (1000 to kinds 2, 7, 0xF) and to a player (func_80070E48) */
    s8 unk26; /* how many times more a strand is made again (func_800718B8), 0: for ever */
    u8 unk27;
    u16 unk28;
    u8 unk2A[2];
} UnkStruct_8007377C;
SIZE_CHECK(UnkStruct_8007377C, 0x2C);

/* A tACT record of kind 0x58, 0x4C bytes (func_80073F88 keeps a copy,
   func_80074024 makes the object): an arc from the object (func_80073BBC). */
typedef struct UnkStruct_80073F88 {
    UnkStruct_8003C2A4 unk0;
    s16 unk34; /* (x 16) how far from its target it ends; negative: by the target's size (48F14's func_8005F018, 5A31C's func_8006B23C) */
    u16 unk36; /* the arc's segments (48F14's func_8005F018 reads it and unk38 signed) */
    u16 unk38; /* its strands */
    u8 unk3A;
    u8 unk3B; /* its colour */
    u8 unk3C;
    u8 unk3D;
    s16 unk3E; /* how many steps it fades in */
    s16 unk40; /* the arc's unk16 */
    s16 unk42; /* the arc's unk14 */
    s16 unk44; /* the arc's unk28 */
    u8 unk46[2];
    s16 unk48; /* its ends' unk1C */
    u16 unk4A; /* flags: 1, 2, 4, 8, 0x10, 0x20, 0x40 */
} UnkStruct_80073F88;
SIZE_CHECK(UnkStruct_80073F88, 0x4C);

/* The object of kind 0x58, 0x68 bytes: func_80074024 makes it; its
   handler func_80073BBC makes its arc. */
typedef struct UnkStruct_80074024 {
    UnkStruct_8003C14C unk0;
    UnkStruct_8007377C *unk64; /* its arc */
} UnkStruct_80074024;
SIZE_CHECK(UnkStruct_80074024, 0x68);

extern UnkStruct_8007377C *D_8009F38C;
/* A strand's points on the screen (func_80071FA4; 64904's func_80074104
   its pieces'), 42 of them at most: the points, in place as in
   UnkStruct_80072F7C, half the strand's width across at each, and their
   flags from func_8001047C. */
extern union UnkStruct_800A6418 {
    SVECTOR in[42];
    UnkStruct_8001047C out[42];
} D_800A6418;
extern s16 D_800A7840[42];
extern s16 D_800A7898[42];
extern u8 D_800AB388[42];

void func_8006EAF0(UnkStruct_8003C590 *record);
UnkStruct_8006EB80 *func_8006EB80(UnkStruct_8003C590 *record);
void func_8006ED78(UnkStruct_80019C38 *arg0);
/* Sets up 5F2F0's pool (2FD70's func_8003F79C). */
void func_8006EDC4(void);
/* Frees 5F2F0's pool (2FD70's func_8003F854). */
void func_8006EDF0(void);
u8 func_8006EE14(UnkStruct_8006EEF8 *beam, s32 dt);
void func_8006EEF8(UnkStruct_8006EEF8 *beam, s32 length, s16 width, s32 speed, u32 colour, UnkStruct_80044610 *from,
                   UnkStruct_80044610 *to);
u8 func_8006F0E8(s32 length, s16 width, s32 speed, u32 colour, UnkStruct_80044610 *from, UnkStruct_80044610 *to);
void func_8006F170(s32 dt);
void func_8006F21C(SVECTOR a, SVECTOR b, s32 dx, s32 dy, u32 c0, u32 c3, s16 z);
void func_8006F310(UnkStruct_8006EEF8 *beam, UnkStruct_80044610 *pos);
/* (These with a place: 2FD70's func_8003F6E4, a player's.) */
void func_8006F844(UnkStruct_80044610 *pos);
void func_8006F898(UnkStruct_8007043C *obj);
void func_8006FB7C(UnkStruct_8007043C *obj, s32 dt);
intptr_t func_8006FF44(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3);
void func_80070048(UnkStruct_8003C14C *list, s32 arg1);
void func_80070158(UnkStruct_8003C14C *list, UnkStruct_80044610 *pos);
void func_800703A8(UnkStruct_800703A8 *record);
UnkStruct_8007043C *func_8007043C(UnkStruct_800703A8 *record);
void func_800706C4(UnkStruct_80019C38 *arg0);
void func_80070710(UnkStruct_80073590 *end);
s16 func_80070730(UnkStruct_8007377C *arc, UnkStruct_80073590 *end, UnkStruct_80044610 *out, UnkStruct_80044610 *arg3);
void func_80070E48(UnkStruct_8007377C *arc, UnkStruct_80070E48 *strand, u8 arg2);
u8 func_800718B8(UnkStruct_8007377C *arc, s32 index, s32 d0, s32 d1, s32 d2);
void func_80071A68(UnkStruct_8007377C *arc);
void func_80071B40(UnkStruct_8007377C *arc, s32 dt);
void func_80071FA4(UnkStruct_8007377C *arc, UnkStruct_80044610 *pos);
void func_80072F7C(UnkStruct_8007377C *arc, UnkStruct_80044610 *pos);
void func_800734B0(void);
void func_800734BC(void);
UnkStruct_80073590 *func_80073500(UnkStruct_80044610 *pos, s16 arg1, s16 arg2, u16 flags);
UnkStruct_80073590 *func_80073590(UnkStruct_8002AD58 *actor, UnkStruct_8003CF6C *model, s32 index, s16 arg3, s16 arg4,
                                  u16 flags);
void func_8007364C(s32 dt);
void func_80073700(UnkStruct_80044610 *pos);
UnkStruct_8007377C *func_8007377C(UnkStruct_80073590 *a, UnkStruct_80073590 *b, s32 segments, s32 count, u8 r, u8 g,
                                  u8 b2, s16 fade, s16 arg8, s16 arg9, s16 arg10, u8 arg11, s16 arg12, u16 flags);
void func_80073BA8(UnkStruct_8007377C *arc);
intptr_t func_80073BBC(s32 msg, UnkStruct_8003C14C *obj, uintptr_t arg2, s32 arg3);
void func_80073F88(UnkStruct_80073F88 *record);
UnkStruct_80074024 *func_80074024(UnkStruct_80073F88 *record);
void func_800740B8(UnkStruct_80019C38 *arg0);

#endif /* OBJ_5F2F0_H */
