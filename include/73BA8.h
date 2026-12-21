/* 73BA8: a mission's still models (its aRSL chunks' and 1ADB4's
   func_80031690's) in a grid of cells, their animations, turns and sounds;
   what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_73BA8_H
#define OBJ_73BA8_H

#include "common.h"
#include "39C00.h"
#include "A16C.h"
#include "game/object.h"

/* What func_80083A10 makes a model from: a tACT record, its data less 4
   bytes (func_80084110), or 1ADB4's own (func_80031690). */
typedef struct UnkStruct_80083A10 {
    union {
        u16 unk0; /* the model's unk54 */
        s32 unk1; /* (1ADB4's func_80031690 writes the word) */
    } unk0;
    u8 unk4[4];
    UnkStruct_80044610 unk8; /* where it is */
    s16 unk14; /* an angle; negative: at random (a turning one's: the model's unk50) */
    union {
        s16 unk0; /* another */
        u8 unk1; /* with unk1D's 0x40: the model's unk57 */
    } unk16;
    s16 unk18; /* another */
    s16 unk1A; /* how far above the ground */
    s8 unk1C; /* which ground (550BC's func_80067684): 0, 1, 2 more than a floor; -99: unk8's height */
    u8 unk1D; /* the model's unk4C */
    u8 unk1E; /* how many of its frames in 300 */
    s8 unk1F[3]; /* each row's scale, 0x40 = 1; negative: at random */
    s8 unk22; /* the model's unk56 */
    u8 unk23; /* degrees: the model's unk52 */
} UnkStruct_80083A10;
SIZE_CHECK(UnkStruct_80083A10, 0x24);

/* A still model, in the list of a cell of D_8009F938's grid. */
typedef struct UnkStruct_8008363C {
    union {
        UnkStruct_8003CF6C unk0; /* (its unk4B, signed: its sound's slot of D_8009F930, -1 for none) */
        struct {
            UnkStruct_8003CDAC *unk0;
            s32 unk4[3][3]; /* its matrix's words (func_80083A10 scales them) */
        } unk1;
    } unk0;
    /* flags: 1 and 2 (the model's unk4A's 8 and 4), 4 (its frames there
       and back), 8 (it stands), 0x10 (not drawn), 0x20 (its frame flickers
       between 0 and 1), 0x40 (it has a sound: unk57), 0x80 (it stays) */
    u8 unk4C;
    u8 unk4D; /* how long a frame is; 0: it stands */
    u16 unk4E; /* the sixteenths of its cell it is in (func_80083764) */
    union {
        s32 unk0; /* when it goes (D_8009FAA4's), negative: never */
        struct {
            s16 unk0; /* 0x80: the middle of its turning */
            s16 unk2; /* and how far; 0: all round */
        } unk1;
    } unk50;
    u16 unk54; /* what func_800841C4 finds it by */
    s8 unk56; /* how fast it turns, negative: the other way */
    u8 unk57; /* its sound (356F8's func_80045678), 0 for none */
    struct UnkStruct_8008363C *unk58; /* the next in the cell */
} UnkStruct_8008363C;
SIZE_CHECK(UnkStruct_8008363C, 0x5C);

/* A sound of a model's: a slot. */
typedef struct UnkStruct_8008352C {
    UnkStruct_8008363C *unk0;
    s16 unk4; /* how long until func_8008352C looks at it */
    s8 unk6; /* 356F8's index of it */
    u8 unk7;
} UnkStruct_8008352C;
SIZE_CHECK(UnkStruct_8008352C, 8);

/* The slots and which are free. */
typedef struct UnkStruct_8009F930 {
    s32 unk0; /* a bit each, 1: free */
    UnkStruct_8008352C unk4[32];
} UnkStruct_8009F930;
SIZE_CHECK(UnkStruct_8009F930, 0x104);

/* A cell of the grid. */
typedef struct UnkStruct_8009F938 {
    UnkStruct_8008363C *unk0; /* its models */
    s32 unk4; /* when one was last drawn (D_8009FAA4's) */
} UnkStruct_8009F938;
SIZE_CHECK(UnkStruct_8009F938, 8);

/* The directory a mission's file is in: "PA\", or "CW\" for the five of
   D_8009C1CC. */
char *func_800833A8(char *name);
void func_80083428(void);
void func_8008347C(void);
void func_800834C4(s32 width, s32 height);
void func_8008352C(s32 dt);
void func_8008363C(UnkStruct_8008363C *model);
/* Given a point and a rectangle around it (39C00's func_80049980): which
   of the sixteenths of the point's cell the rectangle is in. */
u16 func_80083764(s32 z, s32 x, s32 z0, s32 z1, s32 x0, s32 x1);
void func_80083834(s32 before, u8 one);
s32 func_80083A10(UnkStruct_80083A10 *record, UnkStruct_8003CDAC *mesh, s32 time, UnkStruct_8009AA38 *m);
void func_80084110(UnkStruct_80019C38 *entry);
/* Message `msg` to each model `key` names (5A31C's func_80069D68, 0x3E). */
void func_800841C4(s32 key, s32 msg, s32 arg);
/* (550BC's func_80066E98: with a player's 5 by 5 tiles from (z, x).) */
void func_80084398(s32 z, s32 x, struct UnkStruct_80064460 *tiles);

#endif /* OBJ_73BA8_H */
