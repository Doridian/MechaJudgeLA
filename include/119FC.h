/* 119FC: what other objects use of it (docs/DECOMPILING.md, "Headers").
   It drives the sound hardware through LIBSPU: banks of instruments
   uploaded to the SPU (D_800A07A8), and a queue of SPU transfers
   (D_800A8EA8). */
#ifndef OBJ_119FC_H
#define OBJ_119FC_H

#include "common.h"
#include "psyq/libsnd.h"

/* A key and its value: the lists func_80021C20 and func_80022484 take as
   their arguments, ended by a key of 0 (func_80021740). */
typedef struct UnkStruct_80021740 {
    s32 unk0; /* the key */
    uintptr_t unk4; /* its value, a number or an address */
} UnkStruct_80021740;
SIZE_CHECK(UnkStruct_80021740, 0x8);

/* The list a function's arguments are, from the first on: on the
   PlayStation the words on the stack themselves, on the port (where the
   arguments needn't be on the stack, nor as wide as each other) collected
   into an array.  `addresses` has a bit for each key whose value is an
   address. */
#ifdef TARGET_PC
#include <stdarg.h>
#define KEY_LIST_MAX 16
#define KEY_LIST_DECL UnkStruct_80021740 key_list[KEY_LIST_MAX]; va_list key_args;
#define KEY_LIST_START(first, addresses) \
    va_start(key_args, first); \
    port_key_list(key_list, first, addresses, key_args); \
    va_end(key_args);
#define KEY_LIST(first) key_list
void port_key_list(UnkStruct_80021740 *list, s32 first, u32 addresses, va_list args);
#else
#define KEY_LIST_DECL
#define KEY_LIST_START(first, addresses)
#define KEY_LIST(first) ((UnkStruct_80021740 *) &first)
#endif

/* An instrument, 0x14 bytes: its sample in the SPU's memory and how it is
   played (func_80021AD0). */
typedef struct UnkStruct_80021AD0 {
    u8 unk0;
    u8 unk1; /* the left volume, 0 to 0x7F (func_800223B0) */
    u8 unk2; /* the right volume */
    u8 unk3[7];
    u16 unkA; /* LIBSPU's adsr1 */
    u16 unkC; /* LIBSPU's adsr2 */
    u16 unkE; /* the pitch played when none is asked for */
    u32 unk10; /* where the sample is in the SPU's memory */
} UnkStruct_80021AD0;
SIZE_CHECK(UnkStruct_80021AD0, 0x14);

/* A group of instruments in a bank (func_80021800). */
typedef struct UnkStruct_800219EC {
    u8 unk0; /* how many instruments */
    u8 unk1[3];
    UnkStruct_80021AD0 unk4[1]; /* unk0 of them */
} UnkStruct_800219EC;
SIZE_CHECK(UnkStruct_800219EC, 0x18); /* (the part known) */

/* A bank, as it is loaded: its groups, at the offsets unk10, and its
   samples, unkC bytes sent to the SPU (func_80021CB0). */
typedef struct UnkStruct_80021CB0 {
    s32 unk0;
    u8 unk4; /* how many groups */
    u8 unk5[3];
    u32 unk8; /* where the samples are in the SPU's memory, -1 once freed */
    s32 unkC; /* the samples' size */
    s32 unk10[1]; /* the groups' offsets from the bank, 0 for none */
} UnkStruct_80021CB0;
SIZE_CHECK(UnkStruct_80021CB0, 0x14); /* (the part known) */

/* A voice of the SPU as 119FC plays it, 0x1C bytes. */
typedef struct UnkStruct_800A07B4 {
    UnkStruct_80021AD0 *unk0; /* the instrument it plays */
    s32 unk4;
    s32 unk8; /* 2 once func_80021E1C has set it */
    s32 unkC; /* its index, the SPU's voice */
    s32 unk10; /* the pitch */
    s32 unk14; /* the left volume */
    s32 unk18; /* the right volume */
} UnkStruct_800A07B4;
SIZE_CHECK(UnkStruct_800A07B4, 0x1C);

/* An instrument made for a sample of its own (func_800220C4), 0x1C bytes. */
typedef struct UnkStruct_800A07C4 {
    s32 unk0; /* 1: in use */
    UnkStruct_80021AD0 unk4;
    s32 unk18; /* the voice playing it, -1 for none */
} UnkStruct_800A07C4;
SIZE_CHECK(UnkStruct_800A07C4, 0x1C);

/* How many blocks of the SPU's memory SpuMalloc can give. */
#define SPU_BLOCKS 0x20

/* D_800A07A8: the banks and the voices. */
typedef struct UnkStruct_800A07A8 {
    s32 unk0; /* the banks' last index (key 4), 1 by default */
    UnkStruct_80021CB0 **unk4; /* the banks (key 8) */
    s32 unk8; /* how many voices (key 5), 24 by default */
    UnkStruct_800A07B4 *unkC; /* the voices (key 9) */
    s32 unk10; /* 1 while func_80021E1C runs */
    u32 unk14; /* the voices to set and key on, a bit each */
    u32 unk18; /* the voices to key off */
    UnkStruct_800A07C4 unk1C[3];
    s32 unk70; /* the volume, 0x7F */
    u8 unk74[0x40]; /* (no code uses it) */
    char unkB4[SPU_MALLOC_RECSIZ * (SPU_BLOCKS + 1)]; /* SpuInitMalloc's table */
} UnkStruct_800A07A8;
SIZE_CHECK(UnkStruct_800A07A8, 0x1BC);

/* What is asked of a voice (func_80021F98, func_800220C4, func_800222CC). */
typedef struct UnkStruct_80021F98 {
    s32 unk0; /* the pitch, -1: the instrument's */
    s32 unk4; /* the volume */
    s32 unk8; /* the side: bits 0-6, 0x40 the middle; bit 7 inverts the left */
} UnkStruct_80021F98;
SIZE_CHECK(UnkStruct_80021F98, 0xC);

/* A transfer to or from the SPU, 0x18 bytes: D_800A8EA8 has 9, a queue
   (func_800212F8) that the transfers' callback (func_8002139C) works off. */
typedef struct UnkStruct_800A8EA8 {
    u32 unk0; /* where in the SPU's memory */
    s32 unk4; /* how many bytes */
    u8 *unk8; /* where in main memory */
    void (*unkC)(s32); /* called with unk10 once it is done */
    s32 unk10;
    s32 unk14; /* 1: to the SPU, else from it */
} UnkStruct_800A8EA8;
SIZE_CHECK(UnkStruct_800A8EA8, 0x18);

void func_800211FC(void);
void func_80021250(void);
void func_8002129C(void);
void func_800212F8(UnkStruct_800A8EA8 *transfer);
s32 func_80021740(UnkStruct_80021740 *list, s32 key, intptr_t *value, s32 *index);
void func_80021B50(void);
void func_80021B90(void);
void func_80021BD0(s32 arg0);
s32 func_80021C20(s32 first, ...);
void func_80021C80(void);
s32 func_80021CB0(UnkStruct_80021CB0 *bank, u8 *data, s32 index, void (*callback)(s32), s32 arg);
void func_80021DAC(s32 index);
void func_80021E1C(void);
s32 func_80021F98(s32 bank, s32 group, s32 inst, s32 arg3, s32 index, UnkStruct_80021F98 *req);
s32 func_800220C4(s32 arg0, s32 index, UnkStruct_80021F98 *req, u32 addr);
void func_800221E4(s32 count, s32 *voices);
void func_80022240(s32 index);
void func_800222CC(s32 index, UnkStruct_80021F98 *req);
void func_8002238C(s32 index);

#endif /* OBJ_119FC_H */
