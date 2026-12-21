/* 119FC: what other objects use of it (docs/DECOMPILING.md, "Headers").
   It drives the sound hardware through LIBSPU: banks of instruments
   uploaded to the SPU (D_800A07A8), a queue of SPU transfers
   (D_800A8EA8), and a stream (D_800A0968). */
#ifndef OBJ_119FC_H
#define OBJ_119FC_H

#include "common.h"
#include "356F8.h"

/* A key and its value: the lists func_80021C20 and func_80022484 take as
   their arguments, ended by a key of 0 (func_80021740). */
typedef struct UnkStruct_80021740 {
    s32 unk0; /* the key */
    s32 unk4; /* its value */
} UnkStruct_80021740;
SIZE_CHECK(UnkStruct_80021740, 0x8);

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
} UnkStruct_800A07A8;
SIZE_CHECK(UnkStruct_800A07A8, 0x74);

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

/* A channel of the stream, 0x24 bytes (D_800A0968's unk24). */
typedef struct UnkStruct_800A098C {
    s32 unk0; /* its voice (func_800220C4), -1 for none */
    UnkStruct_800AACC8 *unk4; /* 356F8's voice for it */
    s32 unk8; /* the volume */
    s32 unkC; /* the side, 0x40 the middle */
    u8 *unk10; /* the data to send next (func_80022D84), NULL for none */
    u32 unk14; /* its size */
    u8 unk18; /* 1: the last (func_80022B28) */
    u8 unk19[3];
    u32 unk1C; /* where the last ends in the buffers, -1 at the start */
    s32 unk20; /* where its buffers are in the SPU's memory */
} UnkStruct_800A098C;
SIZE_CHECK(UnkStruct_800A098C, 0x24);

/* D_800A0968: the stream (func_80022484 sets it up), 0x98 bytes. */
typedef struct UnkStruct_800A0968 {
    u8 unk0; /* 1 once set up */
    u8 unk1[3];
    s32 unk4; /* 1 while it plays */
    s32 unk8; /* 1 once ready to play (func_80022710) */
    s32 unkC; /* 1: to stop (func_80022654) */
    u16 unk10; /* a serial (D_8009F268), 0 when stopped */
    u8 unk12[2];
    s32 unk14; /* how many channels (key 10) */
    s32 unk18; /* the pitch: the rate against 44100 Hz, 0x1000 the same */
    u32 unk1C; /* the rate (key 1), 44100 by default */
    u32 unk20; /* the channel to send to next */
    UnkStruct_800A098C unk24[2];
    u32 unk6C; /* a buffer's size (key 2), 0x400 by default */
    u32 unk70; /* how many buffers (key 3), 5 by default */
    u32 unk74; /* how many buffers are free */
    u32 unk78; /* where the next is sent, in the buffers */
    u32 unk7C; /* where the SPU plays, in the buffers (its interrupt's address) */
    volatile s32 unk80; /* set from the SPU's interrupt */
    s32 unk84;
    s32 unk88; /* when it times out (D_8009FA2C), -1 once it has */
    s32 unk8C; /* how long it waits for, in D_8009FA2C's steps: 3.5 buffers and 10 */
    s32 unk90;
    s32 unk94;
} UnkStruct_800A0968;
SIZE_CHECK(UnkStruct_800A0968, 0x98);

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

void func_80021B90(void);
void func_80021BD0(s32 arg0);
u8 func_8002385C(void);
void func_80023930(struct UnkStruct_80019C38 *entry);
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
struct UnkStruct_80029650 *func_800244A4(void);
void func_80024630(s32 arg0);
void func_80024730(s32 volume);

#endif /* OBJ_119FC_H */
