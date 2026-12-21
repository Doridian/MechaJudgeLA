/* 67EB8: the front end's menus, the memory card and the strings' drawing;
   what other objects use of it (docs/DECOMPILING.md, "Headers"). */
#ifndef OBJ_67EB8_H
#define OBJ_67EB8_H

#include "common.h"
#include "psyq/libgpu.h"

/* What a menu lists, 0x1C bytes. */
typedef struct UnkStruct_8009B744 {
    char *unk0;                    /* its text, or NULL: unk16 is its number */
    void (*unk4)(s32 what, s32 x, s32 y, s32 arg3, s32 item); /* what: 3 chosen, 0 drawn, ... */
    struct UnkStruct_800A35F8 *unk8; /* the menu it opens, PREVIOUS_MENU, or NULL */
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

#define PREVIOUS_MENU ((struct UnkStruct_800A35F8 *) -1)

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
    u8 unk21;                      /* 1: with the credits (func_80083130) */
    u8 unk22[2];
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

/* The options, as they are saved (func_80080A5C). */
typedef struct UnkStruct_80080A5C {
    s32 unk0;                      /* 1: they are there */
    u8 unk4;                       /* 356F8's func_8004522C, */
    u8 unk5;                       /* func_80045288, */
    u8 unk6;                       /* func_800452C8 */
    u8 unk7;                       /* and func_800451E0 */
    s8 unk8[2];                    /* each player's D_8009FA98 */
    u8 unkA[2];                    /* and EB18's func_8001EB2C */
    u8 unkC[4];
} UnkStruct_80080A5C;
SIZE_CHECK(UnkStruct_80080A5C, 0x10);

/* A saved game, 0x70 bytes. */
typedef struct UnkStruct_80080B70 {
    struct {
        s32 unk0;
        char unk4[0x18];           /* its name, "" for an empty place */
        char unk1C[2][0xC];        /* the players' names (D_800A6FE0) */
        u8 unk34;                  /* D_8009F458[0] */
        u8 unk35;                  /* 4214's UnkStruct_8009FA94's unk8C, */
        u8 unk36;                  /* unk90, */
        u8 unk37;                  /* unk94, */
        u8 unk38;                  /* unk28, */
        u8 unk39;                  /* unk34, */
        u8 unk3A;                  /* unk2C, */
        u8 unk3B;                  /* unk38, */
        u8 unk3C;                  /* unk30, */
        u8 unk3D;                  /* unk3C, */
        u8 unk3E;                  /* unk8 */
        u8 unk3F;                  /* and unk98 */
        u8 unk40[4];               /* how far D_8009B72C's missions were played */
        u8 unk44;                  /* UnkStruct_8009FA94's unk5C */
        u8 unk45;                  /* D_8009F3C0 */
        u8 unk46;                  /* D_8009F3E6 */
        u8 unk47;                  /* D_8009F3E7 */
        u8 unk48;                  /* D_8009F3C1 */
        u8 unk49;                  /* D_8009F3C3 */
        u8 unk4A;                  /* D_8009B72C's fifth mission, as unk40 */
        u8 unk4B;                  /* D_8009F3C4 */
        u8 unk4C;                  /* UnkStruct_8009FA94's unkC */
        u8 unk4D[3];
        UnkStruct_80080A5C unk50;
        u8 unk60[8];
    } unk0;
    s32 unk68;                     /* unk0's sums (func_8007F688) */
    s32 unk6C;
} UnkStruct_80080B70;
SIZE_CHECK(UnkStruct_80080B70, 0x70);

/* A memory card's file's first blocks, as the PlayStation's own menu reads
   them. */
typedef struct UnkStruct_80082358 {
    u8 unk0[2];                    /* "SC" */
    u8 unk2;                       /* 0x13: three pictures */
    u8 unk3;                       /* how many blocks */
    u16 unk4[0x20];                /* its title, in Shift-JIS */
    u8 unk44[0x1C];
    u16 unk60[0x10];               /* the pictures' colours */
    u8 unk80[3][0x80];             /* and the pictures */
} UnkStruct_80082358;
SIZE_CHECK(UnkStruct_80082358, 0x200);

/* The memory card's screen (func_80080038), 0x948 bytes. */
typedef struct UnkStruct_8009F92C {
    UnkStruct_80082358 unk0;
    u8 unk200;                     /* how the card is: 0 none, 2 ready, ... */
    u8 unk201;                     /* what is done with it: 1 loading, 2 saving, 3 formatting */
    u8 unk202;
    u8 unk203;                     /* unk200 and unk201 as they were */
    u8 unk204;
    u8 unk205;
    u8 unk206;                     /* 1: no room for the file */
    u8 unk207;
    s32 unk208;                    /* EB18's func_800207B4 */
    struct {                       /* the file, 0x678 bytes */
        UnkStruct_80082358 unk0;
        UnkStruct_80080A5C unk200;
        s32 unk210;                /* unk200's sums */
        s32 unk214;
        UnkStruct_80080B70 unk218[10];
    } unk20C;
    u8 unk884[0x80];
    struct UnkStruct_8009AB08 *unk904; /* EB18's buffer */
    u8 unk908[0x18];
    u8 unk920;                     /* 1: unk0 has its pictures */
    u8 unk921;                     /* 1: to save, 0: to load */
    s8 unk922;                     /* how often to try again */
    u8 unk923;                     /* unk20C's options are right */
    u8 unk924;                     /* which of unk20C.unk218 */
    char unk925[0x18];             /* its name */
    s8 unk93D;
    u8 unk93E;
    s8 unk93F;
    s8 unk940;
    u16 unk942;                    /* a text's number, 0 for none */
    s8 unk944;
    s8 unk945;                     /* a font */
    u8 unk946[2];
} UnkStruct_8009F92C;
SIZE_CHECK(UnkStruct_8009F92C, 0x948);

/* What a loading picture is (D_8009B42C). */
typedef struct UnkStruct_8009B42C {
    char *unk0;                    /* its file */
    u8 unk4;                       /* 1: in "PA\\", else in "CW\\" */
    u8 unk5;
    u8 unk6[2];
} UnkStruct_8009B42C;
SIZE_CHECK(UnkStruct_8009B42C, 8);

/* A menu's background: one picture, or two side by side (D_8009F3F4's). */
typedef struct UnkStruct_8009B32C {
    u16 unk0;                      /* how many pictures */
    s8 unk2;                       /* 1: drawn over background 1 */
    s8 unk3;                       /* 1: darker */
    s32 unk4[2];                   /* the pictures' numbers */
} UnkStruct_8009B32C;
SIZE_CHECK(UnkStruct_8009B32C, 0xC);

/* A picture in the menus' texture pages (func_80082B0C). */
typedef struct UnkStruct_80082B0C {
    u16 unk0;                      /* its page */
    u16 unk2;                      /* u, v */
    u16 unk4;
    u16 unk6;                      /* w, h */
    u16 unk8;
    u16 unkA;                      /* its colours */
} UnkStruct_80082B0C;
SIZE_CHECK(UnkStruct_80082B0C, 0xC);

/* The list of them ("Cshp"'s chunk, func_800825AC). */
typedef struct UnkStruct_8009F45C {
    u16 unk0;                      /* 2 */
    u16 unk2;                      /* how many */
    s32 unk4;                      /* 0x35BFBC73 */
    UnkStruct_80082B0C unk8[1];
} UnkStruct_8009F45C;
SIZE_CHECK(UnkStruct_8009F45C, 0x14); /* (the part known) */

/* The texture pages themselves (func_800824CC): the first unk2 of unk8 are
   there, and the pixels follow the last of them. */
typedef struct UnkStruct_800824CC {
    u16 unk0;                      /* 2 */
    u16 unk2;                      /* how many */
    s32 unk4;                      /* 0x35BFBC73 */
    RECT unk8[100];
    u32 unk328[1];
} UnkStruct_800824CC;
SIZE_CHECK(UnkStruct_800824CC, 0x32C); /* (the part known) */

/* A part of the memory card's pictures' chunk (func_80082358). */
typedef struct UnkStruct_80082358_unk0 {
    u32 unk0;                      /* "PIX4" or "PL16" */
    s32 unk4;                      /* its size, with this */
    u8 unk8[1];
} UnkStruct_80082358_unk0;
SIZE_CHECK(UnkStruct_80082358_unk0, 0xC); /* (the part known) */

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
void func_8007F9CC(void);
void func_8007FA48(void);
void func_8007FA88(void);
void func_8007FACC(void);
void func_80080B08(void);
char *func_80083130(char **credits);
void func_80083280(s32 x, s32 y, s32 w, s32 h);

/* The missions in "PA\\": hk, joke, ovmp, slim, conft. */
extern char *D_8009C1CC[5];
extern UnkStruct_8009B42C D_8009B42C[23]; /* the loading pictures */
struct UnkStruct_80023930;
void func_80082358(struct UnkStruct_80023930 *chunk);
void func_800824CC(struct UnkStruct_80023930 *chunk);
void func_800825AC(struct UnkStruct_80023930 *chunk);
void func_8008263C(struct UnkStruct_80023930 *chunk);
/* The directory a mission's file is in: "PA\", or "CW\" for the five of
   D_8009C1CC. */
char *func_800833A8(char *name);

#endif /* OBJ_67EB8_H */
