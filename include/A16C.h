/* A16C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_A16C_H
#define OBJ_A16C_H

#include "common.h"

/* What the objects' loaders (34DB0's func_8004488C and the like) pass to
   func_80019C38: the part known. */
typedef struct UnkStruct_80019C38 {
    s32 unk0;
    u8 unk4[0x18];
    s32 unk1C;
    s32 unk20;
} UnkStruct_80019C38;
SIZE_CHECK(UnkStruct_80019C38, 0x24); /* (the part known) */

/* The data of a mission file's chunk with the tag `tag` (0x74414354: tACT,
   game/object.h). */
u8 *func_80019C38(s32 arg0, s32 arg1, u32 tag, s32 arg3);

#endif /* OBJ_A16C_H */
