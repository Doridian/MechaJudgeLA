/* 13B14: what other objects use of it (docs/DECOMPILING.md, "Headers").
   The game's sound over 119FC and 12C84: its banks, loaded and by id
   (D_800A0A00), and what streams. */
#ifndef OBJ_13B14_H
#define OBJ_13B14_H

#include "common.h"
#include "356F8.h"

/* The entries func_80023930 takes (their unk18; the file's bytes read
   big-endian: 14FA8 swaps them). */
#define TAG_CVKH 0x43766B68 /* "Cvkh": a bank (UnkStruct_80021CB0) */
#define TAG_CVKB 0x43766B62 /* "Cvkb": its samples */
#define TAG_CSHD 0x43736864 /* "Cshd": a table of ids (UnkStruct_80023528) */

/* D_800A0A00: 8 of them, 0x10 bytes (func_8002333C). */
typedef struct UnkStruct_800A0A00 {
    s8 unk0; /* its index in D_800A07A8's banks, -1 for none */
    s8 unk1; /* its id (func_80023528), -1 for none */
    s8 unk2; /* 1: on its way to the SPU, 2: there (func_80023500), 0 once
                func_8002385C has added its sounds */
    u8 unk3;
    struct UnkStruct_80019C38 *unk4; /* the entries it came from (A16C.h): its header ... */
    struct UnkStruct_80019C38 *unk8; /* and its samples, freed once sent */
    s32 unkC; /* when loading it times out (D_8009FA2C) */
} UnkStruct_800A0A00;
SIZE_CHECK(UnkStruct_800A0A00, 0x10);

/* An entry of a UnkStruct_80023528, 6 bytes. */
typedef struct UnkStruct_80023528_4 {
    u16 unk0; /* the id func_80023528 looks for */
    u16 unk2; /* how many sounds (356F8's UnkStruct_80047344) */
    u16 unk4; /* where, from the table */
} UnkStruct_80023528_4;
SIZE_CHECK(UnkStruct_80023528_4, 0x6);

/* A table of ids, the data of an entry tagged TAG_CSHD (D_8009F640's, two
   of them). */
typedef struct UnkStruct_80023528 {
    u16 unk0; /* 4 (func_80023930) */
    u16 unk2; /* how many entries */
    UnkStruct_80023528_4 unk4[1]; /* unk2 of them */
} UnkStruct_80023528;
SIZE_CHECK(UnkStruct_80023528, 0xA); /* (the part known) */

/* D_800A0A80, 0x20 bytes. */
typedef struct UnkStruct_800A0A80 {
    UnkStruct_8004749C unk0; /* its voice (356F8's func_8004749C) */
    s32 unk8; /* 1 while it plays */
    s32 unkC; /* where it comes from (356F8's func_800450A4), -1 */
    s32 unk10; /* when it ends (D_8009FA2C) */
    s32 unk14; /* how long it is */
    u8 unk18; /* 1: it has a place (unkC) */
    u8 unk19[3];
    s32 unk1C;
} UnkStruct_800A0A80;
SIZE_CHECK(UnkStruct_800A0A80, 0x20);

extern s32 D_8009F27C; /* where the stream's buffers are in the SPU's memory (12C84's func_80022BEC) */

u8 func_8002333C(void);
void func_80023478(void);
u8 func_8002385C(void);
void func_80023930(struct UnkStruct_80019C38 *entry);
void func_80023BF8(void);
u8 func_80023CA4(u8 *data, u32 size, s32 first);
void func_80023D78(void);
void func_80023E84(void);
u8 func_80023F08(void);
u8 func_80024064(s32 arg0, s32 size, s32 arg2);
u8 func_80024170(void);
UnkStruct_800AACC8 *func_80024188(void);
u8 func_80024358(UnkStruct_800A7938 *bank, UnkStruct_800AACC8 *voice, s32 arg2, s32 arg3, s32 arg4);
void func_800243C4(UnkStruct_800AACC8 *voice, s32 arg1, s32 arg2, s32 arg3);
void func_800243F8(UnkStruct_800AACC8 *voice);
void func_8002441C(void);
s32 func_8002443C(void);
struct UnkStruct_80029650 *func_800244A4(void);
void func_80024630(s32 arg0);
void func_80024730(s32 volume);
/* (14FA8's, as a mission ends.) */
void func_80023BF8(void);

#endif /* OBJ_13B14_H */
