/* A16C: what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_A16C_H
#define OBJ_A16C_H

#include "common.h"
#include "psyq/libgte.h"

/* A chunk of a mission file: a tag (as the file's bytes read big-endian:
   0x74414354 tACT, game/object.h), its size with this header (the next
   chunk is that far on), and a third word that func_80019C38 and
   func_80019CA0 compare as well; the chunk's data follows the header
   (most chunks), or the third word (PDAT and PIX4, func_8001996C). */
typedef struct UnkStruct_80019CA0 {
    u32 unk0;
    s32 unk4;
    s32 unk8;
} UnkStruct_80019CA0;
SIZE_CHECK(UnkStruct_80019CA0, 0xC);

/* The tags func_8001996C looks for (the four letters in the code; eu's
   and de's two more). */
#define TAG_CCB 0x43434220  /* "CCB " */
#define TAG_PDAT 0x50444154 /* "PDAT" */
#define TAG_PIX4 0x50495834 /* "PIX4" */
#define TAG_PLUT 0x504C5554 /* "PLUT" */
#if !VERSION_US
#define TAG_LKUP 0x4C6B5570 /* "LkUp" */
#define TAG_PX16 0x50583136 /* "PX16" */
#endif

/* The data of a CCB chunk: func_8001996C points it at the data of the
   PDAT or PIX4 chunk and of the PLUT chunk next to it. */
typedef struct UnkStruct_8001996C {
    u8 unk0[0x28];
    u8 *unk28; /* the PDAT or PIX4 chunk's data */
    u8 *unk2C; /* the PLUT chunk's data */
} UnkStruct_8001996C;
SIZE_CHECK(UnkStruct_8001996C, 0x30); /* (the part known) */

/* An entry of the list func_80019A74 appends to: func_80019AF8 calls its
   unk8 (if any), removes it and frees it; func_80019BF0 finds an entry by
   unk18 and unk1C.  An entry has chunks of a mission file, which the
   objects' loaders read (func_80019C38; 34DB0's func_8004488C).  The part
   known. */
struct UnkStruct_80060E74;

typedef struct UnkStruct_80019C38 {
    UnkStruct_80019CA0 *unk0; /* the chunks */
    /* what its loader makes of them (48F14's func_80060E74: the tSAC
       chunk's data) */
    union {
        u8 unk0[4];
        struct UnkStruct_80060E74 *unk1;
        s32 unk2; /* (3D084's func_8004D6D4: the actor it made's unk8) */
    } unk4;
    void (*unk8)(struct UnkStruct_80019C38 *);
    struct UnkStruct_80019C38 *unkC;  /* the next */
    struct UnkStruct_80019C38 *unk10; /* the previous */
    s32 unk14; /* what func_80017EBC is given for its block (190BC's func_80028BCC) */
    s32 unk18;
    s32 unk1C; /* the chunks' third word (func_80019C38) */
    u32 unk20; /* the chunks' size */
    u8 *unk24; /* three texts of the actor its record makes (1ADB4's
                  func_8002A5F4: the actor's unk94, unk98, unk9C), or NULL */
    u8 *unk28;
    u8 *unk2C;
    s32 unk30; /* its first text's length: where unk38's second starts */
    s32 unk34; /* the second's (190BC's func_80028BCC) */
#ifdef TARGET_PC
    void *host; /* the blocks of port_entry_block, freed with it */
#endif
    u8 unk38[4]; /* (48F14's func_80060E74: two texts) */
} UnkStruct_80019C38;
SIZE_CHECK(UnkStruct_80019C38, 0x3C); /* (the part known) */

#if VERSION_US
UnkStruct_8001996C *func_8001996C(UnkStruct_80019CA0 *chunks, s32 size);
#else
UnkStruct_8001996C *func_8001996C(UnkStruct_80019CA0 *chunks, s32 size, s32 *depth, u8 **lkup);
#endif
/* The data of the first chunk tagged `tag`, NULL if there is none. */
u8 *func_80019A20(u32 tag, UnkStruct_80019CA0 *chunks, s32 size);
#ifdef TARGET_PC
/* The port: `size` bytes, zeroed, that live as long as the entry: for what
   its loader makes of its file where the original puts pointers into the
   file's own 32-bit words. */
void *port_entry_block(UnkStruct_80019C38 *entry, u32 size);
void port_free_entry(UnkStruct_80019C38 *entry); /* the entry and those */
#define FREE_ENTRY(entry) port_free_entry(entry)
#else
#define FREE_ENTRY(entry) func_800181D4(entry)
#endif
void func_80019A64(void);
void func_80019A74(UnkStruct_80019C38 *entry);
u8 func_80019AA8(UnkStruct_80019C38 *entry);
void func_80019AF8(UnkStruct_80019C38 *entry);
void func_80019BA4(void);
UnkStruct_80019C38 *func_80019BF0(s32 arg0, s32 arg1);
/* The data of the chunk with the tag `tag` and the third word `arg3`
   (0x74414354: tACT, game/object.h); NULL if arg3 is 0. */
u8 *func_80019C38(UnkStruct_80019CA0 *chunks, u32 size, u32 tag, s32 arg3);
UnkStruct_80019CA0 *func_80019CA0(UnkStruct_80019CA0 *chunks, u32 size, u32 tag, s32 arg3);
void func_80019D00(UnkStruct_80019C38 *entry);
void func_80019D60(void);
void func_80019D88(void);
u8 func_80019D90(SVECTOR *arg0, s32 arg1);
s32 func_80019E70(SVECTOR *arg0, s32 arg1);
s32 func_80019F54(VECTOR *arg0);

#endif /* OBJ_A16C_H */
