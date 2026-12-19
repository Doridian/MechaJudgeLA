/* 3803C: text drawn on the screen, in up to 4 fonts (D_800A19A0) whose
   images func_80048BF8 loads into VRAM, and up to 0x14 palettes of 16
   colours (D_800A1E10); func_80049100 draws a string with them. */
#ifndef OBJ_3803C_H
#define OBJ_3803C_H

#include "common.h"
#include "game/player.h"

/* A character of a font, 11 bytes: where it is in the font's image and
   how it is placed (func_80048F98). */
typedef struct UnkStruct_800489C8 {
    u8 unk0;
    u8 unk1;
    u8 unk2; /* its width */
    u8 unk3; /* its height */
    u8 unk4; /* its x in the image */
    u8 unk5;
    u8 unk6; /* its y in the image */
    u8 unk7;
    s8 unk8; /* how far the next character goes on */
    s8 unk9; /* its x from where it is drawn */
    s8 unkA; /* its y from where it is drawn */
} UnkStruct_800489C8;
SIZE_CHECK(UnkStruct_800489C8, 0xB);

/* A font's image: 4 bits a pixel (func_80048BF8 swaps each byte's
   halves before and after loading it). */
typedef struct UnkStruct_80048BF8 {
    u8 unk0; /* 0x40 or 0x44 (func_800489EC) */
    u8 unk1[3];
    s16 unk4; /* its width */
    s16 unk6; /* its height */
    u8 unk8[8];
    u8 unk10[0]; /* the pixels */
} UnkStruct_80048BF8;
SIZE_CHECK(UnkStruct_80048BF8, 0x10);

/* A font as loaded (func_80048A14 reads it): offsets from its start to
   its characters and its image. */
typedef struct UnkStruct_80048A14 {
    u8 unk0[0xA];
    u16 unkA; /* how many characters */
    u8 unkC[6];
    s8 unk12;
    s8 unk13;
    s32 unk14; /* where its characters are */
    u8 unk18[4];
    s32 unk1C; /* where its image is */
} UnkStruct_80048A14;
SIZE_CHECK(UnkStruct_80048A14, 0x20);

/* A font, 0x11C bytes; D_800A19A0 has 4 (func_80048A14 fills them in
   turn, D_8009F364 of them). */
typedef struct UnkStruct_800A19A0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6; /* the tallest character's height */
    s16 unk8; /* the widest character's width */
    s16 unkA; /* the characters' mean width */
    s16 unkC; /* how many characters */
    s16 unkE;
    UnkStruct_800489C8 *unk10; /* the characters */
    UnkStruct_80048BF8 *unk14; /* the image */
    UnkStruct_80048A14 *unk18; /* the font as loaded (func_800181D4 frees it) */
    u8 unk1C[0x100]; /* each character code's index in unk10 */
} UnkStruct_800A19A0;
SIZE_CHECK(UnkStruct_800A19A0, 0x11C);

#if VERSION_EU
extern char *D_8009B9C4_eu[7]; /* the cameras' names in English */
extern char *D_8009B9E0_eu[7]; /* in French */
extern char **D_800A057C_eu; /* one of them (func_8004783C) */
extern s8 D_800A0188_eu; /* 4: D_8009B9C4_eu, else D_8009B9E0_eu (its owner not known) */
#else
extern char *D_8009AC58[7]; /* the cameras' names */
extern char **D_8009F348; /* D_8009AC58 */
#endif
extern UnkStruct_800A19A0 *D_8009F35C; /* the font drawn with */
extern s32 D_8009F360; /* how many of D_800A1E10 are filled */
extern s32 D_8009F364; /* how many of D_800A19A0 are loaded */

/* In 4214's pieces, but only 3803C uses them. */
extern u16 D_8009AAE0[0x14]; /* colours, 5 bits each of blue, green, red */
extern u16 D_800A1940[0x14]; /* each font's texture page */
extern u16 D_800A1970[0x14]; /* each font's y in VRAM, from 0x100 */
extern UnkStruct_800A19A0 D_800A19A0[4];
extern u16 D_800A1E10[0x14][0x10]; /* palettes: 16 shades of a colour */

void func_8004783C(void);
void func_80047868(void);
void func_80047888(UnkStruct_80047088 *obj);
void func_80047BE8(s32 x, s32 y, s32 len, s32 r, s32 g, s32 b, s32 blink);
void func_80047F30(UnkStruct_80047088 *obj);
void func_800485AC(s32 arg0);
void func_800486FC(u8 arg0);
u8 func_80048790(void);
void func_800487CC(u8 arg0);
void func_800488A4(s32 index, s32 blue, s32 green, s32 red);
void func_80048978(u8 blue, u8 green, u8 red);
UnkStruct_800489C8 *func_800489C8(UnkStruct_800A19A0 *font, s32 c);
s32 func_800489EC(UnkStruct_80048BF8 *image);
void func_80048A14(UnkStruct_80048A14 *font, UnkStruct_80048A14 *block);
void func_80048BF8(s32 index);
void func_80048DEC(void);
s32 func_80048E28(s32 index);
UnkStruct_800A19A0 *func_80048E88(void);
s32 func_80048E94(void);
void func_80048E9C(UnkStruct_80048A14 *font);
void func_80048EC4(void);
void func_80048F3C(void);
s32 func_80048F98(u8 c, s32 x, s32 y, u16 colour);
void func_80049100(u8 *text, s32 x, s32 y, u16 colour);
void func_800491F8(s32 value, s32 x, s32 y, u16 colour);
void func_80049260(void);
void func_800492A0(u8 *text, s32 *width, s32 *height);
s32 func_80049340(u8 *text);
void func_800493C0(u32 index, u8 blue, u8 green, u8 red);

/* What 14FA8's func_80029748 gives (func_800486FC): 30BD0's func_80042128
   draws only while it isn't 0. */
extern s32 D_8009FAC8;

#endif /* OBJ_3803C_H */
