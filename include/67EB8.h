/* 67EB8: the front end's menus, the memory card and the strings' drawing;
   what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_67EB8_H
#define OBJ_67EB8_H

#include "common.h"

/* What a menu lists, 0x1C bytes. */
typedef struct UnkStruct_8009B744 {
    char *unk0;                    /* its text, or NULL: unk16 is its number */
    void (*unk4)(s32 what, s32 x, s32 y, s32 arg3, s32 item); /* what: 3 chosen, 0 drawn, ... */
    char *unk8;                    /* a text or -1, or NULL */
    s16 unkC;
    u8 unkE;                       /* 0: it can't be chosen */
    s8 unkF;                       /* which of the menu's cursors is for it, 0 or 1 */
    s16 unk10;                     /* its place */
    s16 unk12;
    u8 unk14;
    u8 unk15;
    u16 unk16;                     /* its text's number */
    u8 unk18;
    u8 unk19[3];
} UnkStruct_8009B744;
SIZE_CHECK(UnkStruct_8009B744, 0x1C);

/* A menu, 0x30 bytes. */
typedef struct UnkStruct_800A35F8 {
    s8 unk0[2];                    /* the cursors: items' numbers */
    s8 unk2;                       /* how many items */
    s8 unk3;                       /* a picture's number, -1 for the one there is */
    u8 unk4;
    s8 unk5;                       /* 2 and 3: two cursors */
    s16 unk6;
    s8 unk8;                       /* the font */
    u8 unk9;
    u8 unkA;
    u8 unkB;
    s32 (*unkC)(s32 arg0, s32 arg1);
    void (*unk10)(void);           /* on opening it */
    void (*unk14)(struct UnkStruct_800A35F8 *menu); /* on leaving it */
    void (*unk18)(s32 what);
    s32 (*unk1C)(s32 arg0);
    void (*unk20)(void);
    struct UnkStruct_800A35F8 *unk24; /* the menu it was opened from, or NULL */
    UnkStruct_8009B744 *unk28;     /* the items */
    s32 unk2C;
} UnkStruct_800A35F8;
SIZE_CHECK(UnkStruct_800A35F8, 0x30);

/* A mission, 0x24 bytes. */
typedef struct UnkStruct_8009B4E4 {
    char *unk0;                    /* its name, without ".mis" */
    char *unk4;                    /* its movies, "brf..." and "po...", or NULL */
    char *unk8;
    s16 unkC;                      /* its loading picture, D_8009B42C's */
    s16 unkE;                      /* the one once it is finished, if not 0 */
    u16 unk10;                     /* texts' numbers */
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u16 unk1C;                     /* where its number is drawn, and unk1E */
    u8 unk1E;
    u8 unk1F;                      /* how far it was played, 0 to 10 */
    u8 unk20;                      /* and how far its movie was shown */
    u8 unk21[3];
} UnkStruct_8009B4E4;
SIZE_CHECK(UnkStruct_8009B4E4, 0x24);

/* The missions that run by themselves (func_80078C88). */
typedef struct UnkStruct_8009B734 {
    s8 unk0;                       /* the mission */
    s8 unk1;                       /* 4214's UnkStruct_8009FA94's unk5C */
    s8 unk2;                       /* and its unkC */
    s8 unk3;                       /* and its unk4C */
} UnkStruct_8009B734;
SIZE_CHECK(UnkStruct_8009B734, 4);

/* The two texts at the bottom of the screen, on each of two lines
   (func_80078B34 sets them, func_80078B98 draws them). */
typedef struct UnkStruct_800A3578 {
    struct {
        u16 unk0;                  /* a text's number, 0 for none */
        u16 unk2;                  /* its x */
    } unk0[2];
} UnkStruct_800A3578;
SIZE_CHECK(UnkStruct_800A3578, 8);

/* A button in the picture of the controller, and the line from it to what
   it does (from the picture's middle). */
typedef struct UnkStruct_8009BEF4 {
    s8 unk0;                       /* the text's end, x and y */
    s8 unk1;
    s8 unk2;                       /* the button, or the line's corner */
    s8 unk3;
    s8 unk4;                       /* the same for the other controller, or 0 */
    s8 unk5;
    s8 unk6;
    s32 unk8;                      /* its bit */
} UnkStruct_8009BEF4;
SIZE_CHECK(UnkStruct_8009BEF4, 0xC);

/* What the controller's picture is titled, one of two. */
typedef struct UnkStruct_8009C018 {
    u16 unk0;                      /* a text's number */
    u16 *unk4;                     /* texts below the picture */
    u16 unk8;                      /* how many */
} UnkStruct_8009C018;
SIZE_CHECK(UnkStruct_8009C018, 0xC);

typedef struct UnkStruct_8009C030 {
    u8 unk0;                       /* 4214's UnkStruct_8009FA94's unk28 */
    u8 unk1;                       /* its picture, large and small */
    u8 unk2;
    u16 unk4;                      /* a text's number */
} UnkStruct_8009C030;
SIZE_CHECK(UnkStruct_8009C030, 6);

/* What each player chooses one of (func_8007D7CC). */
typedef struct UnkStruct_8009C0A8 {
    UnkStruct_8009C030 *unk0;      /* what there is */
    u8 *unk4;                      /* what each player has chosen */
    u8 unk8;                       /* how many there are */
    u8 unk9;
    u8 unkA;
    u16 unkC;                      /* a text's number */
    u8 unkE;                       /* pictures: beside the choice, */
    u8 unkF;                       /* and of its place on the machine, */
    u8 unk10;                      /* one or two of them: x */
    u8 unk11;
    u16 unk12;                     /* and y */
} UnkStruct_8009C0A8;
SIZE_CHECK(UnkStruct_8009C0A8, 0x14);

/* A text at a place (func_8007E67C). */
typedef struct UnkStruct_8009C0E4 {
    u16 unk0;                      /* its number */
    u16 unk2;                      /* x */
    u8 unk4;                       /* y */
    u8 unk5;                       /* how it is aligned */
} UnkStruct_8009C0E4;
SIZE_CHECK(UnkStruct_8009C0E4, 6);

/* A picture at a place. */
typedef struct UnkStruct_8009C18C {
    u16 unk0;
    u16 unk2;
    u8 unk4;
} UnkStruct_8009C18C;
SIZE_CHECK(UnkStruct_8009C18C, 6);

/* What is saved on a memory card, and the state of it. */
typedef struct UnkStruct_8009F92C {
    u8 unk0[0x40C];
    struct {
        u8 unk0[0x10];
    } unk40C;
    s32 unk41C;                    /* unk40C's sums (func_8007F688) */
    s32 unk420;
    struct {
        struct {
            u8 unk0[0x68];
        } unk0;
        s32 unk68;                 /* unk0's sums */
        s32 unk6C;
    } unk424[10];
    u8 unk884[0x9F];
    u8 unk923;                     /* unk40C's sums are right */
    u8 unk924;
} UnkStruct_8009F92C;

/* A button of a player's (func_800780DC sets their bits). */
typedef struct UnkStruct_800A3588 {
    s32 unk0;                      /* its bit */
    s32 unk4;                      /* 0 when it was just pressed */
} UnkStruct_800A3588;
SIZE_CHECK(UnkStruct_800A3588, 8);

extern char *D_8009F3D0; /* the movies' directory, "Movies\" */
extern char *D_8009F3D8; /* 14FA8's func_80025370's directories: "CW\\" */
extern char *D_8009F3E0; /* and "PA\\" */
extern u8 D_8009F3E5; /* not 0: 14FA8's func_80025370 loads nothing */
extern char *D_8009F3EC; /* the next mission's name, without its ".mis", or NULL */
extern s8 D_8009F3F0; /* 14FA8's func_80025370's entry of D_8009B42C */

#if VERSION_EU
void func_80078C3C_eu(s32 language);
#else
void func_800780C0(s32 language);
#endif
void func_8007BFCC(s32 player, s32 arg1);
void func_8007F8BC(void);
s32 func_8007F8CC(void);
void func_8007F8E0(void);
s32 func_8007F9CC(void);
void func_8007FA48(void);
void func_8007FA88(void);
void func_8007FACC(void);
void func_80080B08(void);
char *func_80083130(char **credits);
void func_80083280(u8 x, u8 y, u8 w, u8 h);

/* The missions in "PA\\": hk, joke, ovmp, slim, conft. */
extern char *D_8009C1CC[5];
/* The directory a mission's file is in: "PA\", or "CW\" for the five of
   D_8009C1CC. */
char *func_800833A8(char *name);

#endif /* OBJ_67EB8_H */
