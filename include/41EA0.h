/* 41EA0: the players' objects (game/player.h): what other objects use of
   it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_41EA0_H
#define OBJ_41EA0_H

#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "34DB0.h"
#include "3D084.h"

/* An actor of the player's (its unkB4), the player's unkDC: its handler,
   48F14's func_80059ABC, answers message 1 with 0xB8. */
typedef struct UnkStruct_80052D7C {
    UnkStruct_8002AD58 unk0;
    UnkStruct_800448D8 unkA0; /* its animation: unkC its model's frame */
    UnkStruct_80047088 *unkB4; /* the player */
} UnkStruct_80052D7C;
SIZE_CHECK(UnkStruct_80052D7C, 0xB8);

/* What it is made from (func_80057914; its message 2: 48F14's
   func_8005920C). */
typedef struct UnkStruct_80057914 {
    UnkStruct_8002A5F4 unk0;
    UnkStruct_80047088 *unk24; /* its unkB4 */
} UnkStruct_80057914;
SIZE_CHECK(UnkStruct_80057914, 0x28);

/* What 4214's D_8009F9A0 is when the views follow it: the part known. */
typedef struct UnkStruct_80056634 {
    UnkStruct_8002AD58 unk0;
    u8 unkA0[0x4E];
    s16 unkEE; /* its heading */
    u8 unkF0[0x2E];
    s8 unk11E; /* 1 and up: the entry of D_8009AD08 before it, or of D_8009AEC4 */
    u8 unk11F;
} UnkStruct_80056634;
SIZE_CHECK(UnkStruct_80056634, 0x120); /* (the part known) */

/* Field by field, not as a struct. */
#define COPY_ROTATION_FIELDS(dst, src)       \
    (dst).unk0[0].unk0 = (src).unk0[0].unk0; \
    (dst).unk0[0].unk4 = (src).unk0[0].unk4; \
    (dst).unk0[0].unk8 = (src).unk0[0].unk8; \
    (dst).unk0[1].unk0 = (src).unk0[1].unk0; \
    (dst).unk0[1].unk4 = (src).unk0[1].unk4; \
    (dst).unk0[1].unk8 = (src).unk0[1].unk8; \
    (dst).unk0[2].unk0 = (src).unk0[2].unk0; \
    (dst).unk0[2].unk4 = (src).unk0[2].unk4; \
    (dst).unk0[2].unk8 = (src).unk0[2].unk8
#define COPY_MATRIX_FIELDS(dst, src)             \
    COPY_ROTATION_FIELDS((dst).unk0, (src).unk0);    \
    (dst).unk24.unk0 = (src).unk24.unk0;     \
    (dst).unk24.unk4 = (src).unk24.unk4;     \
    (dst).unk24.unk8 = (src).unk24.unk8

/* An entry of D_8009AD08 (func_8005678C), 0x14 bytes. */
typedef struct UnkStruct_8009AD08 {
    s16 unk0; /* an angle, from the player's unkB0 */
    s16 unk2; /* another */
    s32 unk4; /* a distance */
    UnkStruct_80044610 unk8;
} UnkStruct_8009AD08;
SIZE_CHECK(UnkStruct_8009AD08, 0x14);

/* How a view follows a player (UnkStruct_800471C4's unkA4). */
typedef struct UnkStruct_8009AEC4 {
    s8 *unk0; /* its places: entries of D_8009AD08, -1 the end; [1] is the
                 one it takes, from [2] on the others it tries */
    s32 unk4; /* flags: 1, unkA8 goes up to 0x100; 2, a fixed heading; 4, it
                 looks for a place in sight; 8, unkA8 goes up to 300
                 (func_800569EC) */
} UnkStruct_8009AEC4;
SIZE_CHECK(UnkStruct_8009AEC4, 8);

extern UnkStruct_8009AEC4 D_8009AEC4[];
/* What standing on kinds 6 to 15 does to a player's health, for each unkAD
   (func_80053188); less than 0: 10000. */
extern s8 D_8009ACF4[2][10];
extern UnkStruct_8009AD08 D_8009AD08[];

/* (A common in 4214's .bss that only 41EA0 uses.) */
extern u8 D_800A2290[2][8]; /* per player, eight random values from 7 to 14 (func_80056924) */

void func_800516A0(UnkStruct_80047088 *obj);
void func_800518A8(UnkStruct_8003CF6C *model, UnkStruct_800518A8 *arg1, s32 arg2, UnkStruct_80047088 *obj);
void func_80051AC8(UnkStruct_80047088 *obj, s32 arg1);
void func_80051AF8(UnkStruct_80047088 *obj);
void func_80051C50(UnkStruct_80047088 *obj, s32 rx, UnkStruct_80044610 *pos, UnkStruct_800188D0 *m);
void func_80051CC4(UnkStruct_80047088 *obj, UnkStruct_80044610 *pos, s32 arg2, UnkStruct_800175F8 *box,
                   UnkStruct_8009AA38 *m, UnkStruct_800188D0 *inv, s32 flags);
void func_80051EB8(UnkStruct_80047088 *obj, UnkStruct_8003CF6C *other, s32 hits, s32 flags);
s32 func_80052098(UnkStruct_80047088 *obj, UnkStruct_8003CF6C *model, UnkStruct_8003CF6C *other,
                  UnkStruct_8002AD58 *actor);
s32 func_8005220C(UnkStruct_80047088 *obj);
s32 func_80052410(UnkStruct_80047088 *obj, UnkStruct_80044610 *corners, UnkStruct_80044610 *out);
s32 func_80052550(UnkStruct_80047088 *obj, UnkStruct_80044610 *move);
void func_80052708(UnkStruct_80047088 *obj, s32 twice);
void func_80052960(UnkStruct_8003CF6C *model, UnkStruct_8009AA38 *a, UnkStruct_8009AA38 *b);
void func_80052D7C(UnkStruct_80052D7C *obj, s32 dt);
void func_80052E28(UnkStruct_80047088 *obj);
s32 func_80052F54(UnkStruct_80047088 *obj, s32 speed);
void func_80053188(UnkStruct_80047088 *obj, s32 kind);
void func_80053514(UnkStruct_80047088 *obj, UnkStruct_8002AD58 *on);
void func_800536B4(s32 *arg0, s32 *arg1);
void func_80053730(UnkStruct_80047088 *obj, UnkStruct_80044610 *arg1);
void func_800537D0(UnkStruct_80047088 *obj, s32 speed, s32 side, UnkStruct_80044610 *out, s32 diag);
u8 func_800538C8(UnkStruct_800471C4 *p, u32 *buttons, s32 *y, s32 *x);
s32 func_80053A74(UnkStruct_80047088 *obj, s32 dt, s32 steps, u32 buttons);
void func_80054590(UnkStruct_80047088 *obj, s32 speed, s32 side, UnkStruct_80044610 *out, s32 diag);
s32 func_800549F0(UnkStruct_80047088 *obj, s32 dt, s32 steps, u32 buttons);
void func_80055988(UnkStruct_80047088 *obj, s32 dt, s32 arg2, s32 *flags);
void func_80055E10(UnkStruct_80047088 *obj, s32 dt); /* (dt unused; 48F14's func_800588D4 passes it) */
s32 func_80055EE8(UnkStruct_80044610 *from, UnkStruct_80044610 *to);
s32 func_8005605C(s32 from, s32 to, s32 n);
void func_8005612C(UnkStruct_80044610 *pos, s32 heading, s32 angle, s32 arg3, s32 arg4, UnkStruct_80044610 *arg5,
                   UnkStruct_80044610 *out, s32 arg7, s32 arg8);
s32 func_800564A8(s32 angle);
s32 func_80056530(UnkStruct_80047088 *obj, s32 dt, s32 n);
void func_80056634(void);
void func_8005678C(UnkStruct_80047088 *obj, s32 index, UnkStruct_80044610 *out, s32 arg3);
s32 func_80056870(UnkStruct_80047088 *obj);
void func_80056924(void);
u8 func_80056994(UnkStruct_800471C4 *arg0, s32 dt);
void func_80057358(UnkStruct_80047088 *obj, s32 arg1);
void func_800569EC(UnkStruct_80047088 *obj, s32 dt, s32 n);
void func_800573A4(UnkStruct_800573A4 *def, UnkStruct_80047088 *obj);
/* The player's buttons into *buttons. */
void func_800576A8(u32 *buttons, s32 port);
void func_8005780C(u32 buttons, UnkStruct_8005780C *action);
void func_80057864(void);
/* The handlers of the player's two actors once it has gone (48F14's
   func_80058D78): message 5 only. */
s32 func_800578B4(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);
s32 func_800578E4(s32 msg, UnkStruct_8002AD58 *actor, uintptr_t arg2, s32 arg3);
UnkStruct_80052D7C *func_80057914(UnkStruct_80047088 *obj);
/* Message 2 of the player's (48F14's func_8005908C). */
void func_800579D4(UnkStruct_80047088 *obj, UnkStruct_8004D444 *def, s32 arg2);
void func_80057E40(UnkStruct_80052D7C *obj, s32 dt);
void func_80058210(UnkStruct_80047088 *obj, s32 damage);
/* Takes `damage` from the player's health; `from`, the unk8 of what did it
   (func_800584BC, 48F14's func_8005908C). */
void func_80058378(UnkStruct_80047088 *obj, s32 damage, s32 from);
/* Messages 0xB and 0xE of the player's two actors (arg3 and arg4 unused:
   48F14's handlers pass them, 1 for the second actor's). */
s32 func_800584BC(s32 msg, UnkStruct_80047088 *obj, uintptr_t arg2, s32 arg3, s32 arg4);
/* The player's commands (its unkC). */
void func_800585B8(UnkStruct_80047088 *obj);

#endif /* OBJ_41EA0_H */
