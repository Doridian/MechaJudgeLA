/* 3D084: what other objects use of it (docs/DECOMPILING.md, "Headers").
   The actors (UnkStruct_8002AD58): a list of them (D_8009FA40,
   func_8004D3D4 appends), each with a handler that answers messages (1:
   its size, func_8004D444; 2: set it up; 4, 5: it goes, func_8004D598;
   0xC, 0xD), and a queue of messages that wait for an actor (D_800A2090,
   func_8004D9EC); and the loader of 3B290's kind (func_8004C920, from its
   tACT record, kind 0x5A). */
#ifndef OBJ_3D084_H
#define OBJ_3D084_H

#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "A16C.h"

/* A tACT record of kind 0x5A (2B10C's func_8003C2A4 reads its start;
   func_8004C884 keeps a copy, func_8004C920 makes 3B290's kind from it). */
typedef struct UnkStruct_8004C920 {
    UnkStruct_8003C2A4 unk0;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u16 unk38;
    u16 unk3A;
    u16 unk3C;
    u16 unk3E;
    s16 unk40; /* two angles for 4214's func_800188D0 */
    s16 unk42;
    u16 unk44;
    u16 unk46;
    u8 unk48;
    u8 unk49; /* at most 0x32 */
    u8 unk4A; /* flags: 8 */
    u8 unk4B;
} UnkStruct_8004C920;
SIZE_CHECK(UnkStruct_8004C920, 0x4C);

/* What makes an actor (func_8004D444): its handler, which gets it with
   message 2 (as an UnkStruct_8003AA94), and what the actor is made from
   (48F14's makers, func_8005E47C to func_8005EE04). */
struct UnkStruct_80060F34;

typedef struct UnkStruct_8004D444 {
    s32 (*unk0)(s32, UnkStruct_8002AD58 *, uintptr_t, s32);
    struct UnkStruct_80060F34 *unk4; /* (48F14's func_80060E74: a list of a chunk's) */
    UnkStruct_8002A5F4 *unk8;
    UnkStruct_80019C38 *unkC; /* (48F14's func_80060E74: the entry of A16C's list) */
} UnkStruct_8004D444;
SIZE_CHECK(UnkStruct_8004D444, 0x10);

/* A message waiting for an actor (D_800A2090: 16 of them, a bit of
   D_8009F7A8 each; func_8004DB74 tries them again). */
typedef struct UnkStruct_8004D9EC {
    u8 unk0; /* what */
    u8 unk1;
    s16 unk2; /* how long it has left (600 each time) */
    UnkStruct_8002AD58 *unk4;
    s32 unk8; /* the actor's unk8 (it may go meanwhile) */
} UnkStruct_8004D9EC;
SIZE_CHECK(UnkStruct_8004D9EC, 0xC);

/* The actors func_8004CD6C sends messages to (D_800A8F90): a count, the
   most there may be (func_8004CAE4), then them. */
typedef struct UnkStruct_8004CD6C {
    s32 unk0;
    s32 unk4;
    UnkStruct_8002AD58 *unk8[0x12C]; /* (unk4 is at most that) */
} UnkStruct_8004CD6C;
SIZE_CHECK(UnkStruct_8004CD6C, 0x4B8);

/* What D_8009F7B0 points to (func_8004F09C): an origin, then a grid. */
typedef struct UnkStruct_8004F09C {
    s32 unk0;
    s32 unk4;
    u8 unk8[4];
} UnkStruct_8004F09C;
SIZE_CHECK(UnkStruct_8004F09C, 0xC); /* (the part known) */

extern UnkStruct_80019CA0 *D_8009F9F4; /* func_8004D924's entry's */
extern UnkStruct_8004D9EC D_800A2090[16];
extern s32 D_800A6F60[32]; /* colours (func_8004CAE4, func_8004CC68) */
extern UnkStruct_8004CD6C D_800A8F90;
#ifdef TARGET_PC
#define NEAR_MORE 0x1000
extern UnkStruct_8002AD58 *port_near_actors[NEAR_MORE];
#define NEAR_ACTORS LIMIT(D_800A8F90.unk8, port_near_actors)
#else
#define NEAR_ACTORS D_800A8F90.unk8
#endif

void func_8004C884(UnkStruct_8004C920 *record);
UnkStruct_8003C14C *func_8004C920(UnkStruct_8004C920 *record);
void func_8004CA98(UnkStruct_80019C38 *entry);
void func_8004CAE4(void);
void func_8004CC68(void);
void func_8004CCDC(void);
void func_8004CD6C(s32 msg, uintptr_t arg2, s32 arg3);
void func_8004CE04(void);
void func_8004CECC(void);
void func_8004D3D4(UnkStruct_8002AD58 *actor);
UnkStruct_8002AD58 *func_8004D3FC(s32 size);
UnkStruct_8002AD58 *func_8004D444(UnkStruct_8004D444 *def);
s32 func_8004D4D4(UnkStruct_8004D444 *def);
s32 func_8004D4F8(UnkStruct_8004D444 *def);
void func_8004D598(void);
UnkStruct_8002AD58 *func_8004D664(s32 id);
UnkStruct_8002AD58 *func_8004D69C(s32 key);
void func_8004D6D4(UnkStruct_80019C38 *entry);
void func_8004D924(UnkStruct_80019C38 *entry);
/* (2B10C's func_8003B144, when the actor has no pieces left.) */
void func_8004D958(UnkStruct_8002AD58 *arg0);
s32 func_8004D9EC(UnkStruct_8002AD58 *actor, s32 what, s32 arg);
u8 func_8004DA58(u32 what);
u8 func_8004DA84(UnkStruct_8002AD58 *actor, s32 what, s32 arg, s32 queue);
void func_8004DB74(s32 elapsed);
void func_8004DC64(s32 key, s32 what, s32 arg);
void func_8004DD68(s32 key, s32 what, s32 arg);
void func_8004DDF4(s32 key, s32 what, s32 arg);
s32 func_8004DE80(s32 key, uintptr_t arg);
void func_8004DEE0(UnkStruct_8002AD58 *actor);
void func_8004DF28(void);
void func_8004E248(void);
s32 func_8004E5F0(UnkStruct_8002AD58 *actor, UnkStruct_8002AD58 *other, s32 range, s32 cosmin);
/* An actor, or NULL (48F14's func_800600E8 keeps it); arg3 6: the actor
   itself. */
UnkStruct_8002AD58 *func_8004E80C(UnkStruct_8002AD58 *actor, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6);
void func_8004EC74(void);
struct UnkStruct_800A3190; /* (51FD8.h) */
void func_8004ED18(struct UnkStruct_800A3190 *from, struct UnkStruct_800A3190 *to, s32 player);
void func_8004EDC8(UnkStruct_80047088 *obj);
void func_8004EFD4(void);
void func_8004EFE0(void);
void func_8004F00C(u32 a, u32 b, u32 c, u32 d, u32 *out);
void func_8004F08C(void);
u8 *func_8004F09C(UnkStruct_80044610 *pos);

#endif /* OBJ_3D084_H */
