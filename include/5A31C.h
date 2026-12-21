/* 5A31C: what other objects use of it (docs/DECOMPILING.md, "Headers"),
   and what is its own: the texts of a mission's tEXT chunk
   (func_80069D68 runs them) and the player's three weapons. */
#ifndef OBJ_5A31C_H
#define OBJ_5A31C_H

#include "common.h"
#include "game/player.h"
#include "4214.h"
#include "48F14.h"
#include "A16C.h"

/* What a weapon does with each shot, two per weapon: with its own
   and with the stronger kind (a player's unk84). */
typedef struct UnkStruct_8006A898 {
    u8 unk0; /* its kind: 0xA to 0xC and 0xE by func_8006B23C, the others by func_8006ACB0 */
    u8 unk1; /* flags: 4 (func_8006BA50 sets off what it fired), 1, 2, 8 */
    s16 unk2; /* how many a player starts with (func_8006AB38) */
    s16 unk4; /* how many it can have (func_8006BD48) */
    u8 unk6; /* how many shots until unk8, not unkA */
    u8 unk7;
    s16 unk8; /* how long until the next shot (x 0x1000 / 218) */
    s16 unkA; /* a shield's unk10 (48F14's func_8005D690) */
    UnkStruct_800607B8 unkC;
} UnkStruct_8006A898;
SIZE_CHECK(UnkStruct_8006A898, 0x20);

/* A weapon as a mission's tACT chunk has it. */
typedef struct UnkStruct_8006A918 {
    u8 unk0; /* what a player's unk90 has */
    u8 unk1[3];
    UnkStruct_8006A898 unk4;
    UnkStruct_8006A898 unk24; /* the stronger kind */
} UnkStruct_8006A918;
SIZE_CHECK(UnkStruct_8006A918, 0x44);

/* An entry of D_800A3340 (func_8006A918 makes them). */
typedef struct UnkStruct_800A3340 {
    UnkStruct_8006A918 unk0;
    UnkStruct_80019C38 *unk44[4]; /* entries of A16C's list (func_80019BF0), or NULL; the first and the
                                     last change places with the kind (func_8006BA50) */
} UnkStruct_800A3340;
SIZE_CHECK(UnkStruct_800A3340, 0x54);

/* What a text reads and writes by number: D_8009FA94 as words, and the
   four counts elsewhere after them. */
typedef union UnkStruct_80069D68 {
    UnkStruct_8009FA94 unk0;
    s32 unk1[sizeof(UnkStruct_8009FA94) / sizeof(s32)];
    struct {
        u8 unk0[0xE4];
        s32 unkE4[4]; /* unk0.unkE4, as numbers (func_80069D68's 0x16, 0x1A, 0x31 and 0x35 change where they point) */
    } unk2;
} UnkStruct_80069D68;
SIZE_CHECK(UnkStruct_80069D68, 0xF4);

extern s8 D_800A8540[]; /* (libpad's .bss as the objects are cut; 14FA8's) */
extern u32 D_8009F380; /* its beams' colours (func_8006B23C) */
extern u32 D_8009F384;
extern u8 D_8009F840; /* 1: the texts don't run */
extern s32 D_8009F848; /* how many D_800A3340 has */
extern s32 D_800A3320[8];
extern UnkStruct_800A3340 D_800A3340[6];

void func_80069B1C(void);
void func_80069B58(void);
void func_80069D04(void);
void func_80069D0C(s32 dt);
void func_80069D58(void);
/* Given a text of a mission's tEXT chunk (39C00's func_80049564), and the
   actor it is about or NULL (3D084's func_8004D958): the last value on its
   stack. */
s32 func_80069D68(u8 *arg0, s32 arg1, s32 arg2, UnkStruct_8002AD58 *actor);
void func_8006A524(UnkStruct_80047088 *obj, UnkStruct_8002AD58 *from, UnkStruct_80044610 *pos,
                   UnkStruct_800607B8 *def, struct UnkStruct_80073F88 *arc);
void func_8006A880(void);
void func_8006A88C(void);
void func_8006A898(UnkStruct_8006A898 *def);
void func_8006A918(UnkStruct_80019C38 *entry);
UnkStruct_800A3340 *func_8006AAEC(u8 id);
void func_8006AB38(UnkStruct_80047088 *obj);
u8 func_8006ACB0(UnkStruct_80047088 *obj, s32 which);
void func_8006B23C(UnkStruct_80047088 *obj, s32 which, s32 arg2);
/* A player's weapon `which` (0 to 2) fires, if it can. */
void func_8006BA50(UnkStruct_80047088 *obj, s32 which);
s32 func_8006BD48(UnkStruct_80047088 *obj, UnkStruct_800A3340 *weapon, u8 strong);
void func_8006BDFC(UnkStruct_80047088 *obj, s32 which);
/* arg3: unused, though the callers pass one (48F14's 0, 1ADB4's 1). */
s32 func_8006BE90(UnkStruct_80047088 *obj, s32 which, s32 n, s32 arg3);
void func_8006BF44(s32 which, s32 bright, s32 x, s32 y);
void func_8006C080(UnkStruct_80047088 *obj);
UnkStruct_8002AD58 *func_8006C224(UnkStruct_8002AD58 *actor, UnkStruct_8002AD58 *not, s32 range, s32 cosmin);
void func_8006C34C(UnkStruct_80047088 *obj, u8 next);
void func_8006C3E0(UnkStruct_80047088 *obj, s32 dt);
void func_8006C488(UnkStruct_80047088 *obj);

#endif /* OBJ_5A31C_H */
