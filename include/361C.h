/* 361C: what other objects use of it (docs/DECOMPILING.md, "Headers"):
   the models' files, whose chunks it puts together into models
   (game/object.h's UnkStruct_8003CDAC), and the models' animated textures
   and colours. */
#ifndef OBJ_361C_H
#define OBJ_361C_H

#include "common.h"
#include "34DB0.h"
#include "48F14.h"
#include "A16C.h"
#include "game/model.h"
#include "game/object.h"

/* The tags of a model file's chunks (the four letters in the code). */
#define TAG_3DAL 0x3344414C /* "3DAL" */
#define TAG_3DBB 0x33444242 /* "3DBB" */
#define TAG_3DHS 0x33444853 /* "3DHS" */
#define TAG_3DHY 0x33444859 /* "3DHY" */
#define TAG_3DMI 0x33444D49 /* "3DMI" */
#define TAG_3DQL 0x3344514C /* "3DQL" */
#define TAG_3DRF 0x33445246 /* "3DRF" */
#define TAG_3DRL 0x3344524C /* "3DRL" */
#define TAG_3DTA 0x33445441 /* "3DTA" */
#define TAG_3DTL 0x3344544C /* "3DTL" */
#define TAG_4DGI 0x34444749 /* "4DGI" */
#define TAG_4DNL 0x34444E4C /* "4DNL" */
#define TAG_4DVL 0x3444564C /* "4DVL" */
#define TAG_ANMD 0x416E6D44 /* "AnmD" */

/* A 3DRF chunk's data: the tag of the chunks it lists (4DVL, 4DNL or
   3DRL), then a model's unk1C, unk20 or unk2C: a count and the chunks'
   numbers, which func_8001306C makes pointers to their data. */
typedef struct UnkStruct_8001306C {
    u32 unk0;
    union {
        struct {
            u32 unk0;
            s32 unk4[1];
        } unk0;
        UnkStruct_8003CEA4 unk1; /* 4DVL, 4DNL */
        UnkStruct_80017058 unk2; /* 3DRL */
    } unk4;
} UnkStruct_8001306C;
SIZE_CHECK(UnkStruct_8001306C, 0xC); /* (unk4 goes on) */

/* The chunks a model has several of, by their number, while its file is
   put together: func_80012E1C gets four of these, 4DVL's (the points of a
   frame), 4DNL's (its normals), 3DRL's (its sizes) and 3DRF's (550BC's
   func_80063428 allocates them). */
typedef union UnkStruct_80012E1C {
    UnkStruct_8003CE88 *unk0[0x100];
    UnkStruct_8001484C *unk1[0x100];
    UnkStruct_8001306C *unk2[0x100];
} UnkStruct_80012E1C;
SIZE_CHECK(UnkStruct_80012E1C, 0x400);

/* A colour that goes from one to another and back (a 3DAL chunk's). */
typedef struct UnkStruct_800135DC {
    u8 unk0; /* which face's (its unk4[1] to unk4[3]) */
    u8 unk1; /* how fast */
    u8 unk2[3]; /* from */
    u8 unk5[3]; /* to */
} UnkStruct_800135DC;
SIZE_CHECK(UnkStruct_800135DC, 8);

/* A 3DAL chunk: func_800131A0 makes its tag the next one in func_800136C8's
   list and its size the model's faces. */
typedef struct UnkStruct_800135C0 {
    struct UnkStruct_800135C0 *unk0;
    UnkStruct_8003A9A0 *unk4;
    s32 unk8; /* how many */
    UnkStruct_800135DC unkC[1];
} UnkStruct_800135C0;
SIZE_CHECK(UnkStruct_800135C0, 0x14); /* (unkC goes on) */

void func_80012E1C(UnkStruct_80012E1C *tables);
void func_80012E48(UnkStruct_80019CA0 *chunks, u32 size, s32 arg2);
s32 func_8001306C(UnkStruct_8001306C *list);
void func_800131A0(UnkStruct_8003CDAC **out, UnkStruct_80019CA0 *chunks, u32 size, s32 arg3);
void func_80013550(UnkStruct_80019C38 *entry);
void func_800135C0(UnkStruct_800135C0 *list, s32 time);
/* The animated textures and colours, `steps` frames on. */
void func_800136C8(s32 steps);

#endif /* OBJ_361C_H */
