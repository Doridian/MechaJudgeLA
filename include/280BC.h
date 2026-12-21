/* 280BC: actor kinds that follow a path (3F8F0), with a turret or up to
   four, or none; one the view goes with (D_8009F9A0); one that pushes the
   players (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_280BC_H
#define OBJ_280BC_H

#include "common.h"
#include "game/object.h"
#include "34DB0.h"
#include "3D084.h"
#include "3F8F0.h"
#include "48F14.h"
#include "A16C.h"

struct UnkStruct_80039298;

/* An actor kind on a path (its handler is func_800382B4, 0x15C bytes; set
   up from an UnkStruct_800378BC); kind 0x14 (func_800395A8) has a turret,
   kind 0x1C (func_800398EC, 0x168 bytes) up to four. */
typedef struct UnkStruct_800382B4 {
    UnkStruct_8002AD58 unk0; /* unk28.unk4B: how many turrets (kind 0x1C) */
    /* what it looks for; while it falls (unkDC's unk3C >> 30 is 1:
       func_800381D4, func_8003802C), with its unk4 & 0x100: unkA how fast it
       rolls, unkC how fast it falls, unk10 and unk14 its two tilts */
    UnkStruct_800600E8 unkA0;
    UnkStruct_800448D8 unkC8; /* its model's frames */
    /* its path; more flags in its unk3C: 4 and 1 (func_800381D4 clears
       them), 8 (it doesn't mind what is in its way), 0x80, 0x100 (upright),
       0x200 (on the ground), 0x2000 (it falls when its unk1C is below 0),
       0x4000 (in 51FD8's table: func_8006314C); bits 30 and 31: 1 it falls,
       3 it is down */
    UnkStruct_8005027C unkDC;
    union {
        struct {
            u8 unk0; /* the frame it goes to when it is hit, 0xFF: none */
            u8 unk1; /* what 1ADB4's func_8002ACB4 draws it with, | 1 */
            u8 unk2; /* 0; 1, unk0 plays; 2, it has played */
            u8 unk3;
        } unk0; /* kind 5 */
        struct UnkStruct_80039298 *unk1[1]; /* its turrets (kind 0x1C: four), or NULL */
    } unk158;
} UnkStruct_800382B4;
SIZE_CHECK(UnkStruct_800382B4, 0x15C);

/* What an UnkStruct_800382B4 is made from (func_800378BC); the kinds with
   turrets go on another way from unk48. */
typedef struct UnkStruct_800378BC {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80060668 unk24; /* its unkA0 */
    UnkStruct_80050E0C unk34; /* its unkDC */
    u8 unk48; /* kind 5: the frame it starts at */
    u8 unk49; /* its unk158.unk0.unk1 */
    u8 unk4A; /* its unk158.unk0.unk0 */
    u8 unk4B;
} UnkStruct_800378BC;
SIZE_CHECK(UnkStruct_800378BC, 0x4C);

/* What a kind 0x14 actor is made from (func_80039504). */
typedef struct UnkStruct_80039504 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80060668 unk24;
    UnkStruct_80050E0C unk34;
    s16 unk48; /* its turret's: how fast it turns (x 0x100) */
    s16 unk4A; /* its angle */
    u8 unk4C;  /* its flags */
    u8 unk4D;  /* its unk20 */
    u8 unk4E[2];
} UnkStruct_80039504;
SIZE_CHECK(UnkStruct_80039504, 0x50);

/* What a kind 0x1C actor is made from (func_800397AC). */
typedef struct UnkStruct_800397AC {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80060668 unk24; /* the first turret's too */
    UnkStruct_80050E0C unk34;
    s16 unk48; /* its turrets': as an UnkStruct_80039504's, for all four */
    s16 unk4A;
    u8 unk4C[4]; /* each one's flags */
    u8 unk50[4]; /* each one's unk20 */
    UnkStruct_80060668 unk54[3]; /* what the second to the fourth look for */
} UnkStruct_800397AC;
SIZE_CHECK(UnkStruct_800397AC, 0x84);

/* A kind 0x1C actor's list (its UnkStruct_8004D444's unk4: 48F14's
   UnkStruct_80060F34). */
typedef struct UnkStruct_800397AC_2 {
    u32 unk0;
    UnkStruct_80060FAC unk4[2];
    UnkStruct_80060FAC unk14; /* its path's entry */
    UnkStruct_80060FAC unk1C[4]; /* its turrets' models' */
} UnkStruct_800397AC_2;
SIZE_CHECK(UnkStruct_800397AC_2, 0x3C);

/* A turret: an actor of kind 0x15 on another (func_80039418 makes it, its
   handler is func_80039298, func_80038A00 moves it). */
typedef struct UnkStruct_80039298 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800600E8 unkA0; /* what it aims at (the owner's at first) */
    UnkStruct_800448D8 unkC8; /* its model's frames */
    s16 unkDC; /* its heading (from the owner's, unless that has flag 0x1000) */
    s16 unkDE; /* how high it points */
    s32 unkE0; /* how fast it turns */
    s16 unkE4; /* the heading it rests at; negative: it turns round and round */
    u8 unkE6; /* the owner's vertex it sits on */
    u8 unkE7; /* 1, it fires when its frames get there; 2, now */
    /* flags: 1, it isn't hit (the owner is); 2, it points up as the owner
       goes slower; 4, it doesn't look for anything; 8, the owner does; 0x10,
       it points up and down; 0x20, it stays at unkE4; 0x40; 0x80, it fires
       when its frames say; 0x4000, it stays within 0x300 of unkE4; 0x8000,
       it keeps still */
    u16 unkE8;
    u8 unkEA[2];
    UnkStruct_800382B4 *unkEC; /* what it is on */
} UnkStruct_80039298;
SIZE_CHECK(UnkStruct_80039298, 0xF0);

/* What a turret is made from (func_80039418). */
typedef struct UnkStruct_80038754 {
    UnkStruct_8002A5F4 unk0;
    s32 unk24; /* its unkE0 (x 218 x 16) */
    s16 unk28; /* its unkE4; below -2: made positive, flag 0x4000 */
    u8 unk2A; /* its unkE6 */
    u8 unk2B; /* its unkE8 */
    UnkStruct_80019C38 *unk2C; /* its model's entry of A16C's list, or NULL */
    UnkStruct_800382B4 *unk30; /* its unkEC */
} UnkStruct_80038754;
SIZE_CHECK(UnkStruct_80038754, 0x34);

/* An actor kind the view goes with (4214's D_8009F9A0): its handler is
   func_80039C58. */
typedef struct UnkStruct_80039C58 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_8005027C unkA0; /* its path */
    u8 unk11C;
    u8 unk11D;
    u8 unk11E; /* command 0x73 sets it (func_80039BD0) */
    u8 unk11F;
} UnkStruct_80039C58;
SIZE_CHECK(UnkStruct_80039C58, 0x120);

/* What an UnkStruct_80039C58 is made from. */
typedef struct UnkStruct_80039CA4 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80050E0C unk24; /* its unkA0 */
    u8 unk38; /* its unk11C to unk11F */
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
} UnkStruct_80039CA4;
SIZE_CHECK(UnkStruct_80039CA4, 0x3C);

/* An actor kind that pushes the players near it (or pulls them): its
   handler is func_8003A844, func_8003A160 moves it. */
typedef struct UnkStruct_8003A844 {
    UnkStruct_8002AD58 unk0;
    UnkStruct_8005027C unkA0; /* its path */
    UnkStruct_80044610 unk11C[2]; /* each player's push */
    s16 unk134; /* how far it reaches (x 16) */
    s16 unk136; /* how strong it is; below 0: it pulls */
    s16 unk138; /* how long it is on, and off (0: always on) */
    s16 unk13A;
    /* its strength from the middle to unk134: 0, the same; 1, less; 2, less
       (squared); 3, more; 4, more (squared) */
    u8 unk13C;
    u8 unk13D; /* 1, from its middle; 2, along z; 3, along x */
    s16 unk13E; /* how long until it goes on or off */
    /* flags: 1, on (command 0x6E); 2, up and down too; 4, only the players
       whose unkAC's unkBC is 1.0; 0x40, unk138 and unk13A count; 0x80, on
       now */
    u8 unk140;
    u8 unk141; /* its unk21 while it is on */
    u8 unk142[2];
    s32 unk144; /* 1 / unk134 */
} UnkStruct_8003A844;
SIZE_CHECK(UnkStruct_8003A844, 0x148);

/* What an UnkStruct_8003A844 is made from (func_80039E8C). */
typedef struct UnkStruct_80039E8C {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80050E0C unk24; /* its unkA0 */
    u16 unk38; /* its unk134 */
    s16 unk3A; /* its unk136 (x 0x100 / 300) */
    s16 unk3C; /* its unk138 (x 300 / 0x100) */
    s16 unk3E; /* its unk13A (the same) */
    u8 unk40; /* its unk13C */
    u8 unk41; /* its unk13D */
    u8 unk42; /* its unk140 */
    u8 unk43;
} UnkStruct_80039E8C;
SIZE_CHECK(UnkStruct_80039E8C, 0x44);

void func_800378BC(s32 msg, UnkStruct_800382B4 *obj, UnkStruct_8004D444 *def, s32 arg3);
void func_800379D4(s32 msg, UnkStruct_800382B4 *obj, UnkStruct_800382B4 *other, s32 arg3);
void func_80037B28(s32 msg, UnkStruct_800382B4 *obj, s32 dt);
/* Its model's matrix from its path's angles, and its point. */
void func_80037EB4(UnkStruct_800382B4 *obj);
void func_8003802C(s32 msg, UnkStruct_800382B4 *obj, s32 dt);
void func_800381D4(UnkStruct_800382B4 *obj);
s32 func_800382B4(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3);
void func_80038754(UnkStruct_80039298 *obj, UnkStruct_8004D444 *def, s32 arg3);
void func_80038A00(UnkStruct_80039298 *obj, s32 dt);
s32 func_80039298(s32 msg, UnkStruct_80039298 *obj, uintptr_t arg2, s32 arg3);
/* Puts a turret on an actor: speed, angle, its vertex, flags, unk20, model. */
UnkStruct_80039298 *func_80039418(UnkStruct_800382B4 *owner, s32 speed, s32 angle, s32 vertex, s32 flags, s32 arg5,
                                  UnkStruct_80019C38 *model);
void func_80039504(s32 msg, UnkStruct_800382B4 *obj, UnkStruct_8004D444 *def, s32 arg3);
s32 func_800395A8(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3);
s32 func_800397AC(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3);
s32 func_800398EC(s32 msg, UnkStruct_800382B4 *obj, uintptr_t arg2, s32 arg3);
void func_80039BD0(UnkStruct_80039C58 *obj);
s32 func_80039C58(s32 msg, UnkStruct_80039C58 *obj, uintptr_t arg2, s32 arg3);
void func_80039E8C(s32 msg, UnkStruct_8003A844 *obj, UnkStruct_8004D444 *def, s32 arg3);
void func_8003A09C(UnkStruct_8003A844 *obj);
void func_8003A160(UnkStruct_8003A844 *obj, s32 dt);
s32 func_8003A844(s32 msg, UnkStruct_8003A844 *obj, uintptr_t arg2, s32 arg3);
/* Breaks an actor's model up (2B10C's kind 4). */
void func_8003A8C0(UnkStruct_8002AD58 *actor, s8 arg1, struct UnkStruct_8004C324 *arg2,
                   struct UnkStruct_8003D680 *arg3);

#endif /* OBJ_280BC_H */
