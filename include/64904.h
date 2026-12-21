/* 64904: the objects of kind 0x57 (tACT records), each a pool of glowing
   pieces it lets out, moves, fades through three colours and draws
   (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_64904_H
#define OBJ_64904_H

#include "common.h"
#include "game/object.h"
#include "39C00.h"
#include "A16C.h"
#include "2B10C.h"
#include "psyq/libgte.h"

/* A record of kind 0x57 (2B10C's func_8003BFD0 passes it to
   func_800767E4, which copies it whole, 0x58 bytes). */
typedef struct UnkStruct_800767E4 {
    UnkStruct_8003C2A4 unk0;
    s16 unk34; /* a piece's size to start with (the object's unk12) */
    s16 unk36; /* how much it grows over its three phases (unk70) */
    u8 unk38[3][3]; /* the colour of each phase (red, green, blue) */
    s8 unk41; /* the object's unk72 */
    s16 unk42[3]; /* how long each phase lasts */
    s16 unk48; /* the object's unk90 */
    s16 unk4A; /* two angles (< 0: a random one below -it) */
    s16 unk4C;
    s16 unk4E; /* the pieces' speed */
    s16 unk50; /* the object's unk94 */
    s16 unk52; /* the object's unk96 */
    s16 unk54; /* the object's unk98 */
    u16 unk56; /* the object's unk8E */
} UnkStruct_800767E4;
SIZE_CHECK(UnkStruct_800767E4, 0x58);

/* A piece's frames (func_80075A84 steps them through a pointer). */
typedef struct UnkStruct_80075A84 {
    s8 unk0; /* the first of its frames */
    s8 unk1; /* how many */
    s8 unk2; /* the one shown */
    u8 unk3;
    u16 unk4; /* how long each is shown */
    s16 unk6; /* how long the one shown is left */
} UnkStruct_80075A84;
SIZE_CHECK(UnkStruct_80075A84, 8);

/* A piece: an element of its object's pool (0x28 of them). */
typedef struct UnkStruct_800754B8 {
    struct UnkStruct_800754B8 *unk0; /* the next in the pool's list */
    UnkStruct_80044610 unk4;         /* where it is */
    s16 unk10;                       /* its size */
    s8 unk12;
    u8 unk13;
    u8 unk14; /* its phase: 0 to 2, 3 once faded out */
    u8 unk15; /* its colour: red, green, blue */
    u8 unk16;
    u8 unk17;
    u16 unk18; /* flags: 1, gone */
    s16 unk1A; /* its turn (random) */
    SVECTOR unk1C; /* how it moves */
    UnkStruct_800498F0 *unk24; /* its light (39C00's), or NULL */
    UnkStruct_80075A84 unk28;
} UnkStruct_800754B8;
SIZE_CHECK(UnkStruct_800754B8, 0x30);

/* An object of kind 0x57 (func_800762B0 makes one, 0xA0 bytes). */
typedef struct UnkStruct_800762B0 {
    UnkStruct_8003C14C unk0;
    UnkStruct_8003BE2C unk64; /* its pieces (UnkStruct_800754B8s) */
    s16 unk70; /* how much a piece grows */
    s8 unk72;
    u8 unk73[3]; /* each phase's red */
    u8 unk76[3]; /* green */
    u8 unk79[3]; /* blue */
    s16 unk7C[3]; /* how fast each phase's red changes, 0x1000 = 1.0 */
    s16 unk82[3]; /* green */
    s16 unk88[3]; /* blue */
    u16 unk8E; /* flags: 1, 2 (lights), 4, 8, 0x10, 0x2000, 0x4000, 0x8000 (moving) */
    s16 unk90; /* how far apart new pieces are let out */
    u8 unk92[2];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A[3]; /* how its pieces move to start with (an SVECTOR's first three) */
} UnkStruct_800762B0;
SIZE_CHECK(UnkStruct_800762B0, 0xA0);

/* (A place: 2FD70's func_8003F6E4, a player's.) */
void func_80074104(UnkStruct_800762B0 *list, UnkStruct_80044610 *pos);
u8 func_800751A4(UnkStruct_800754B8 *p, s32 dr, s32 dg, s32 db, u8 r, u8 g, u8 b);
void func_800752E0(UnkStruct_800754B8 *p);
void func_800753D0(UnkStruct_800754B8 *p);
void func_80075478(UnkStruct_800754B8 *p);
void func_800754B8(UnkStruct_800762B0 *obj, UnkStruct_800754B8 *p, UnkStruct_80044610 *pos, UnkStruct_8009AA38 *m);
intptr_t func_80075698(s32 msg, UnkStruct_8003C14C *arg1, uintptr_t arg2, s32 arg3);
void func_80075A84(UnkStruct_8003C14C *list, s32 arg1);
UnkStruct_800762B0 *func_800762B0(UnkStruct_800767E4 *record);
void func_800767E4(UnkStruct_800767E4 *record);
void func_80076878(UnkStruct_80019C38 *entry);

#endif /* OBJ_64904_H */
