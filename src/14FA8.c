#include "common.h"
#include "psyq/libc.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "game/fixed.h"
#include "game/object.h"
#include "game/player.h"
#include "13B14.h"
#include "14FA8.h"
#include "190BC.h"
#include "1AD98.h"
#include "1ADB4.h"
#include "280BC.h"
#include "2B10C.h"
#include "2FD70.h"
#include "356F8.h"
#include "361C.h"
#include "3803C.h"
#include "39C00.h"
#include "3B290.h"
#include "3D084.h"
#include "3F8F0.h"
#include "41EA0.h"
#include "4214.h"
#include "48F14.h"
#include "51FD8.h"
#include "550BC.h"
#include "5A31C.h"
#include "5F2F0.h"
#include "67EB8.h"
#include "73BA8.h"
#include "74FE0.h"
#include "78EC8.h"
#include "A16C.h"
#include "A874.h"
#include "C948.h"
#include "CA7C.h"
#include "EB18.h"
#include "text0.h"
#ifdef TARGET_PC
#include "port_controls.h"
#include "port_game.h"
#include "port_match.h"
#include "wide.h"
#endif

#if VERSION_US
#define SCREEN_H 240
#define SCORES_Y 20 /* the results' first line */
#else
#define SCREEN_H 256
#if VERSION_EU
#define SCORES_Y 28
#else
#define SCORES_Y 22
#endif
#endif

/* What func_800287F4's mission is at (D_8009FA00). */
#define STATE_LOADING 1
#define STATE_PLAYING 4
#define STATE_SCORES 13 /* two players' results are shown (func_80028164) */
/* a player has lost: the mission starts again (a match online asks first) */
#ifdef TARGET_PC
#define STATE_LOST (port_match && D_8009FA0C == 2 ? STATE_SCORES : 6)
#else
#define STATE_LOST 6
#define port_match_quit(player)
#endif
#if VERSION_US
#define AGAIN_TEXT D_8009F2C0[23]
#else
#define AGAIN_TEXT D_8009F2C0[22]
#endif

/* The mission's files by kind: the four letters in the code. */
#define FILE_CACT 0x43616374 /* "Cact" */
#define FILE_CATL 0x4361746C /* "Catl" */
#define FILE_CBMP 0x43626D70 /* "Cbmp" */
#define FILE_CCTR 0x43637472 /* "Cctr" */
#define FILE_CDCS 0x43646373 /* "Cdcs" */
#define FILE_CFNT 0x43666E74 /* "Cfnt" */
#define FILE_CFUN 0x4366756E /* "Cfun" */
#define FILE_CMDC 0x436D6463 /* "Cmdc" */
#define FILE_CMIC 0x436D6963 /* "Cmic" */
#define FILE_CNET 0x436E6574 /* "Cnet" */
#define FILE_CNON 0x436E6F6E /* "Cnon" */
#define FILE_COBJ 0x436F626A /* "Cobj" */
#define FILE_CPTC 0x43707463 /* "Cptc" */
#define FILE_CPYR 0x43707972 /* "Cpyr" */
#define FILE_CSAC 0x43736163 /* "Csac" */
#define FILE_CSFX 0x43736678 /* "Csfx" */
#define FILE_CSHD 0x43736864 /* "Cshd" */
#define FILE_CTDT 0x43746474 /* "Ctdt" */
#define FILE_CTIL 0x4374696C /* "Ctil" */
#define FILE_CTIN 0x4374696E /* "Ctin" */
#define FILE_CTOS 0x43746F73 /* "Ctos" */
#define FILE_CTRS 0x43747273 /* "Ctrs" */
#define FILE_CVKB 0x43766B62 /* "Cvkb" */
#define FILE_CVKH 0x43766B68 /* "Cvkh" */
#define FILE_RPNS 0x52504E53 /* "RPNS" */

/* A slot of D_8009F9F0's, as 4214.h's NEW_PRIM. */
#define NEW_LARGE_PRIM() (D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0)

/* func_800271A4's and func_80027510's flags: whose menu is open, and
   whether the game is stopped. */
#define MENU_1 1
#define MENU_2 2
#define STOPPED 0x20

/* A file with two pictures (func_80025370). */
typedef struct UnkStruct_80025370 {
    s32 unk0; /* the second's place in unk8 */
    s32 unk4;
    u8 unk8[4]; /* (and on: each an UnkStruct_800861E4) */
} UnkStruct_80025370;
SIZE_CHECK(UnkStruct_80025370, 0xC);

/* .data and .sdata */
s32 D_8009F284 = 0; /* what func_800197A8 is given as a mission starts */

#if VERSION_EU
/* The results' texts, English and French (func_80027F80's layouts say where
   each goes), then the menu's; func_80024A24 chooses. */
static u8 *D_8009B844_eu[] = {
    "W I N N E R",
    "L O S E R",
    TEXT("LEVEL 10"),
    "Created",
    "Destroyed",
    "Claimed",
    "Deaths",
    "Kills",
    "Tanks",
    "Jets",
    "Dreadnoughts",
    "SuperFortresses",
    "Neutral Turrets",
    "Outposts Claimed",
    "Walkers",
    "Current Points",
    "Points Scored",
    "Total Time",
    "First Death",
    "First Outpost",
    "Time as Walker",
    "Time as Hovercraft",
    "press \x13START\x12 to play again or \x13SELECT\x12 to quit",
    "press \x13START\x12 to play the next level or \x13SELECT\x12 to quit",
};
static u8 *D_8009B8A4_eu[] = {
    "G A G N A N T",
    "P E R D A N T",
    TEXT("LEVEL 10"),
    "Cr\351ations",
    "Destructions",
    "Prises",
    "Morts",
    "Tu\351s",
    "Tanks",
    "Avions",
    "Cuirass\351s",
    "Super forteresses",
    "Tourelles neutres",
    "Avant-postes pris",
    "VAC",
    "Points restants",
    "Total points",
    "Temps total",
    "Premi\350re mort",
    "Premier avant-poste",
    "Temps de marche",
    "Temps de vol",
    "Appuyez sur\x13START\x12 pour rejouer ou sur \x13SELECT\x12 pour quitter",
    "Appuyez sur \x13START\x12 pour le niveau suivant ou sur \x13SELECT\x12 pour quitter",
};
static u8 *D_8009B904_eu[] = {
    "Continue",
    TEXT("Volume Sound FX:\x13 000"),
    TEXT("Volume Music:\x13 000"),
    TEXT("Volume Voices:\x13 000"),
    "Sound mode:\x13 Stereo",
    "Sound mode:\x13 Mono",
    "Quit",
    TEXT("Quit: \x13NO\x12/YES ?"),
    TEXT("Quit: NO/\x13YES\x12 ?"),
    "Valid Password",
};
static u8 *D_8009B92C_eu[] = {
    "Continuer",
    TEXT("Volume son :\x13 000"),
    TEXT("Volume musique :\x13 000"),
    TEXT("Volume voix :\x13 000"),
    "Mode : \x13 St\351r\351o",
    "Mode : \x13 Mono",
    "Quitter",
    TEXT("Quitter : \x13NON\x12/OUI ?"),
    TEXT("Quitter : NON/\x13OUI\x12 ?"),
    "Mot de passe correct",
};

#elif VERSION_DE
/* The results' texts (func_80027F80's layouts say where each goes). */
static u8 *D_8009AB5C[] = {
    "G E W I N N E R",
    "V E R L I E R E R",
    TEXT("LEVEL 10"),
    "Gebaut",
    "Zerst\366rt",
    "Erobert",
    "Verluste",
    "Vernichtet",
    "Panzer",
    "Jets",
    "Kampfkolosse",
    "Fliegende Festungen",
    "Neutrale T\374rme",
    "Eroberte Vorposten",
    "Walker",
    "Punktestand",
    "Gesamtpunktzahl",
    "Gesamtzeit",
    "Erster Verlust",
    "Erster Vorposten",
    "Zeit als Walker",
    "Zeit als Hovercraft",
    "Dr\374cken Sie \x13START\x12 f\374r ein neues Spiel",
    "Dr\374cken Sie \x13START\x12 f\374r den n\344chsten Level",
    "oder \x13SELECT\x12 um abzubrechen",
};
static u8 **D_8009F2C0 = D_8009AB5C;

/* The menu's. */
static u8 *D_8009ABC0[] = {
    "Weiter",
    TEXT("Lautst\344rke Effekte:\x13 000"),
    TEXT("Lautst\344rke Musik:\x13 000"),
    TEXT("Lautst\344rke Stimmen:\x13 000"),
    "Sound-Modus:\x13 Stereo",
    "Sound-Modus:\x13 Mono",
    "Beenden",
    TEXT("Beenden: \x13NEIN\x12/JA ?"),
    TEXT("Beenden: NEIN/\x13JA\x12 ?"),
    "G\374ltiges Pa\337wort",
};
static u8 **D_8009F2CC = D_8009ABC0;
static u8 *D_8009F2D0 = "Kein Controller";
static s8 D_8009F2D4 = 9; /* where the colour of the "Beenden" texts' answer is */
static s8 D_8009F2D5 = 14;
static u8 *D_8009F2D8 = "Spielpause";
static u8 *D_8009F2DC = "Editieren:  \x12^ $";
static u8 *D_8009F624_de = "Fortsetzen:  \x12START";
static u8 *D_8009F628_de = "Ausw\344hlen:  \x12*  ";
static u8 *D_8009F62C_de = "Optionen:  \x12SELECT";

#else
/* The results' texts (func_80027F80's layouts say where each goes). */
static u8 *D_8009AB5C[] = {
    "W I N N E R",
    "L O S E R",
    TEXT("LEVEL 10"),
    "Created",
    "Destroyed",
    "Destroyed",
    "Claimed",
    "Deaths",
    "Kills",
    "Tanks",
    "Jets",
    "Dreadnoughts",
    "SuperFortresses",
    "Neutral Turrets",
    "Outposts Claimed",
    "Walkers",
    "Current Points",
    "Points Scored",
    "Total Time",
    "First Death",
    "First Outpost",
    "Time as Walker",
    "Time as Hovercraft",
    "press \x13START\x12 to play again or \x13SELECT\x12 to quit",
    "press \x13START\x12 to play the next level or \x13SELECT\x12 to quit",
};
static u8 **D_8009F2C0 = D_8009AB5C;

/* The menu's. */
static u8 *D_8009ABC0[] = {
    "Continue",
    TEXT("Volume Sound FX:\x13 000"),
    TEXT("Volume Music:\x13 000"),
    TEXT("Volume Voices:\x13 000"),
    "Sound mode:\x13 Stereo",
    "Sound mode:\x13 Mono",
    "Quit",
    TEXT("Quit: \x13NO\x12/YES ?"),
    TEXT("Quit: NO/\x13YES\x12 ?"),
    "Valid Password",
};
static u8 **D_8009F2CC = D_8009ABC0;
static u8 *D_8009F2D0 = "No Controller";
static s8 D_8009F2D4 = 6; /* where the colour of the "Quit" texts' answer is */
static s8 D_8009F2D5 = 9;
static u8 *D_8009F2D8 = "Game Paused";
static u8 *D_8009F2DC = "Edit: \x12^ $\x13     Select:\x12*";
static u8 *D_8009F2E0 = "Resume: \x12Start\x13   Options: \x12Select";
#endif

/* The results' columns, one line after the other: D_8009AB5C's texts and,
   from VALUE(0), the player's values (func_80059E9C). */
#if VERSION_EU
#define SKIP ARRAY_COUNT(D_8009B844_eu) /* an empty line */
#else
#define SKIP ARRAY_COUNT(D_8009AB5C) /* an empty line */
#endif
#define UP (SKIP + 1)                /* a little up */
#define END (SKIP + 2)
#define VALUE(n) (0x40 + (n))

/* The menu's lines and the first column: one object, as unk0, 8 bytes,
   isn't in .sdata. */
static struct {
    s8 unk0[8]; /* D_8009ABC0's texts by line, -1 ends it */
    u8 unk8[24];
} D_8009ABE8 = {
    { 0, 1, 2, 3, 4, 6, -1 },
#if VERSION_US
    { SKIP, 9, 10, 11, 12, UP, SKIP, 13, SKIP, UP, 15, UP, 14, 16, 17, UP, 18, 19, 20, 21, 22, END },
#else
    { SKIP, 8, 9, 10, 11, UP, SKIP, 12, SKIP, UP, 14, UP, 13, 15, 16, UP, 17, 18, 19, 20, 21, END },
#endif
};
#if VERSION_US
static u8 D_8009AC08[] = { 3, SKIP, SKIP, SKIP, SKIP, UP, 6, SKIP, UP, 8, END };
static u8 D_8009AC14[] = { 4, SKIP, SKIP, SKIP, SKIP, UP, 5, SKIP, UP, 7, END };
#else
static u8 D_8009AC08[] = { 3, SKIP, SKIP, SKIP, SKIP, UP, 5, SKIP, UP, 7, END };
static u8 D_8009AC14[] = { 4, SKIP, SKIP, SKIP, SKIP, UP, 4, SKIP, UP, 6, END };
#endif
static u8 D_8009AC20[] = { SKIP, VALUE(1), VALUE(3), VALUE(5), VALUE(7), UP, SKIP, VALUE(9), UP, SKIP, VALUE(10), END };
static u8 D_8009AC2C[] = {
    SKIP, SKIP, SKIP, SKIP, SKIP, UP, SKIP, SKIP, UP, SKIP, SKIP, UP,
    VALUE(12), VALUE(13), VALUE(14), UP, VALUE(19), VALUE(15), VALUE(16), VALUE(17), VALUE(18), END,
};
static u8 D_8009AC44[] = { SKIP, VALUE(0), VALUE(2), VALUE(4), VALUE(6), UP, SKIP, VALUE(8), UP, SKIP, VALUE(11), END };

/* .sbss */
static s32 D_8009F658;
static s16 D_8009F65C[2]; /* one per player: how long since it lost (func_80025CFC), 0: it hasn't */
#if VERSION_US
static s32 D_8009F660;
static s32 D_8009F664;
#endif
static UnkStruct_80019C38 *D_8009F668; /* the files to load (func_80024EC8): the first, */
static UnkStruct_80019C38 *D_8009F66C; /* and the last */
static u32 D_8009F670[2]; /* one per player: the password it types, two bits a button */
#if VERSION_EU
/* us's and de's D_8009F2CC to D_8009F2DC and D_8009F2E0's two halves, for
   the language. */
static u8 **D_800A0470_eu;
static u8 *D_800A0474_eu;
static s8 D_800A0478_eu;
static s8 D_800A0479_eu;
static u8 *D_800A047C_eu;
static u8 *D_800A0480_eu;
static u8 *D_800A0484_eu;
static u8 *D_800A0488_eu;
static u8 *D_800A048C_eu;
#define D_8009F2CC D_800A0470_eu
#define D_8009F2D0 D_800A0474_eu
#define D_8009F2D4 D_800A0478_eu
#define D_8009F2D5 D_800A0479_eu
#define D_8009F2D8 D_800A047C_eu
#endif
static UnkStruct_800AACC8 *D_8009F678[2]; /* one per player: what the menu plays to set a volume */
static u8 D_8009F680; /* 1: the game was stopped the last frame */
static char *D_8009F684; /* the mission's file */
static s32 D_8009F688; /* the demo's number */
/* What the results show (func_80028164): 0, not 0 once the values are
   kept; 1, the word of this one the next value is; 2, not 0 if the first
   player lost; the values from 3. */
static s32 *D_8009F68C;
static s8 D_8009F690; /* how long the last frames took, */
static s8 D_8009F691;
static s8 D_8009F692;
static s8 D_8009F693; /* and what the mean of the four left over */

/* .bss */
/* The menu's buttons, one per player each. */
static UnkStruct_8005780C D_800A0AA0[2]; /* start: opens it */
static UnkStruct_8005780C D_800A0AB0[2]; /* up */
static UnkStruct_8005780C D_800A0AC0[2]; /* down */
static UnkStruct_8005780C D_800A0AD0[2]; /* left */
static UnkStruct_8005780C D_800A0AE0[2]; /* right */
static UnkStruct_8005780C D_800A0AF0[2]; /* the password's, 0 to 3 */
static UnkStruct_8005780C D_800A0B00[2]; /* (1: does the item, too) */
static UnkStruct_8005780C D_800A0B10[2];
static UnkStruct_8005780C D_800A0B20[2]; /* closes it */
static char D_800A0B30[0x40]; /* the mission's file */

/* Commons */
#if VERSION_EU
u8 **D_800A07B4_eu; /* us's D_8009F2C0, for the language */
#define D_8009F2C0 D_800A07B4_eu
#endif
#ifdef TARGET_PC
/* (the clocks' definitions below, not their reads: include/common.h) */
#pragma push_macro("D_8009FA2C")
#pragma push_macro("D_8009FA60")
#undef D_8009FA2C
#undef D_8009FA60
#endif
s32 D_8009F9C4;
UnkStruct_80017994 *D_8009F9E4;
struct UnkStruct_800357C0 *D_8009F9EC;
UnkStruct_80019CA0 *D_8009F9F4;
s32 D_8009F9FC; /* how long the frame took */
s32 D_8009FA00;
s32 D_8009FA0C; /* how many players there are */
s32 D_8009FA24;
volatile s32 D_8009FA2C;
s32 D_8009FA30; /* D_8009FAA4 as the last frame began */
s32 D_8009FA38; /* D_8009FA60 as the game was stopped */
volatile u8 D_8009FA3C;
s16 D_8009FA44[2];
s32 D_8009FA50; /* how many frames the mission has had */
UnkStruct_80047088 *D_8009FA58[2];
volatile s32 D_8009FA60;
#ifdef TARGET_PC
#pragma pop_macro("D_8009FA2C")
#pragma pop_macro("D_8009FA60")
#endif
s32 D_8009FA6C; /* how many menus are open */
s32 D_8009FA70;
s32 D_8009FA78[2];
s32 D_8009FA84;
UnkStruct_8009FA94 *D_8009FA94;
s32 D_8009FAA4;
u8 D_8009FAA8;
s32 D_8009FAC0; /* the sound the menu sets the effects' volume with */
s8 D_800A8540[0x80];

/* The two lines under the map (us has them in one). */
#if VERSION_EU
#define MENU_EDIT D_800A0480_eu
#define MENU_RESUME D_800A0484_eu
#define MENU_SELECT D_800A0488_eu
#define MENU_OPTIONS D_800A048C_eu
#elif VERSION_DE
#define MENU_EDIT D_8009F2DC
#define MENU_RESUME D_8009F624_de
#define MENU_SELECT D_8009F628_de
#define MENU_OPTIONS D_8009F62C_de
#endif

/* Sets the menu's buttons, and clears what a mission starts with. */
void func_800247A8(void) {
    s32 i;

#if VERSION_US
    D_8009F660 = 0x40000;
#endif
    D_8009F9EC = NULL;
    D_8009FA30 = 0;
    D_8009F65C[1] = 0;
    D_8009F65C[0] = 0;
    D_8009FA44[1] = 0;
    D_8009FA44[0] = 0;
#if VERSION_US
    D_8009F664 = 2;
#endif
    for (i = 0; i < 2; i++) {
        D_800A0AA0[i].unk0 = 0x40000;
        D_800A0AA0[i].unk4 = 2;
        D_800A0AB0[i].unk0 = 0x40000000;
        D_800A0AB0[i].unk4 = 2;
        D_800A0AC0[i].unk0 = 0x80000000;
        D_800A0AC0[i].unk4 = 2;
        D_800A0AD0[i].unk0 = 0x10000000;
        D_800A0AD0[i].unk4 = 2;
        D_800A0AE0[i].unk0 = 0x20000000;
        D_800A0AE0[i].unk4 = 2;
        if (D_8009FA98[i] & 2) {
            D_800A0AF0[i].unk0 = 0x1000000;
            D_800A0B00[i].unk0 = 0x8000000;
            D_800A0B10[i].unk0 = 0x4000000;
            D_800A0B20[i].unk0 = 0x400000;
        } else {
            D_800A0AF0[i].unk0 = 0x4000000;
            D_800A0B00[i].unk0 = 0x400000;
            D_800A0B10[i].unk0 = 0x1000000;
            D_800A0B20[i].unk0 = 0x8000000;
        }
        D_800A0AF0[i].unk4 = 2;
        D_800A0B00[i].unk4 = 2;
        D_800A0B10[i].unk4 = 2;
        D_800A0B20[i].unk4 = 2;
    }
}

/* Starts D_8009F9C4's game (670C4's) from the file `name`. */
void func_80024904(char *name) {
    s32 seed;

    D_8009F684 = name;
    func_80017C68(0x168, 0, 0x118, 0, 0xFC, 0);
    strcpy(D_800A0B30, name);
    D_8009F668 = NULL;
    D_8009F66C = NULL;
    func_80019A64();
    seed = D_8009F284;
    func_80019828();
    func_800197A8(seed);
    func_80069B58();
    func_8001B2C8(200, 0x200);
    func_8004783C();
    func_80029F50(D_800A0B30);
    D_8009FA70 = 0;
    func_800780DC();
}

/* Ends it. */
void func_800249BC(char *name) {
    func_8007852C();
    func_80029EB8();
    func_80069D58();
    func_8001B448();
    func_80047868();
    func_80019BA4();
    func_80023BF8();
    func_800198DC();
    func_80069D04();
    func_80017D20();
}

/* Starts a mission from the file `name`. */
void func_80024A24(char *name) {
    s32 seed;
    s32 i;
    s8 *bytes;

#if VERSION_EU
    if (D_800A0188_eu == 4) {
        D_800A07B4_eu = D_8009B844_eu;
        D_800A0470_eu = D_8009B904_eu;
        D_800A0474_eu = "No Controller";
        D_800A0478_eu = 6;
        D_800A0479_eu = 9;
        D_800A047C_eu = "Game Paused";
        D_800A0480_eu = "Edit:  \x12^ $";
        D_800A0484_eu = "Resume:  \x12START";
        D_800A0488_eu = "Select: \x12* ";
        D_800A048C_eu = "Options:  \x12SELECT";
    } else {
        D_800A07B4_eu = D_8009B8A4_eu;
        D_800A0470_eu = D_8009B92C_eu;
        D_800A0474_eu = "Pas de manette";
        D_800A0478_eu = 10;
        D_800A0479_eu = 14;
        D_800A047C_eu = "Pause";
        D_800A0480_eu = "Modifier :  \x12^ $";
        D_800A0484_eu = "Reprendre :  \x12START";
        D_800A0488_eu = "Choisir :  \x12*  ";
        D_800A048C_eu = "Options :  \x12SELECT";
    }
#endif
    D_8009F68C = NULL;
    D_8009F680 = 0;
    for (i = 0; i < 2; i++) {
        D_8009F678[i] = NULL;
        D_8009FA78[i] = 0;
    }
    {
        u8 sounds[10] = {0, 0x1A, 1, 0x1C, 2, 0x1D, 3, 0x1E, 5, 0x32};

        D_8009FAC0 = 0;
        i = 0;
        while (i < 10) {
            if (sounds[i] == D_8009FA94->unk28[0]) {
                D_8009FAC0 = sounds[i + 1];
                break;
            }
            i += 2;
        }
    }
    D_8009F9A0 = NULL;
    D_8009F684 = name;
    func_80017C68(0x168, 0x82, 0x118, 0x64, 0xFC, 0x145);
    D_8009FA24 = 0;
    D_8009FA6C = 0;
    func_800860CC();
    strcpy(D_800A0B30, name);
    i = 0x7F;
    bytes = D_800A8540;
    bytes += 0x7F;
    for (; i >= 0; i--) {
        *bytes-- = 0;
    }
    D_8009F668 = NULL;
    D_8009F66C = NULL;
    for (i = 1; i >= 0; i--) {
        D_8009FA58[i] = NULL;
    }
    func_80019D60();
    func_8006A880();
    func_80019A64();
#ifdef TARGET_PC
    /* a demo's cameras (func_80056924) go by the frames drawn so far, the
       menus' too: as many as the machine was fast enough for */
    D_8009F284 = port_unset("frames", D_8009F284);
#endif
    seed = D_8009F284;
    if (D_8009FA84 != 0) {
        if (D_8009FA84 > 0) {
            func_800197A8(seed);
            func_80056924();
        }
        D_8009F688 = seed = ABS_SHIFT(D_8009FA84);
    }
    func_80019828();
    func_800197A8(seed);
    func_8005A044();
    func_800609F4();
    func_80069B58();
    func_8001774C();
    func_8001B2C8(0x898, 0x400);
    func_8004CAE4();
    func_8002A598();
    func_80049400();
    func_80060E28();
    func_8005130C();
    func_80013A14();
    func_80012E1C(func_80063428());
    func_800617D8();
    func_8004783C();
    if (D_8009FA84 != 0) {
        func_80059BFC(D_8009FA94->unkC == 2 ? 2 : 1, D_8009F688, name);
    }
    func_80029F50(D_800A0B30);
    D_8009FA70 = 0;
    func_8005A738();
    func_80049690();
    func_8005A2B0();
    func_8008347C();
    func_80031984();
    func_8004AB4C();
    func_8003F79C(name);
    func_800734B0();
}

/* Ends it. */
void func_80024D14(char *name) {
    if (D_8009F68C != NULL) {
        func_800181D4(D_8009F68C);
    }
    func_800734BC();
    func_8003F854(2);
    func_8004ABBC();
    func_80029EB8();
    func_80059DB0(name);
    func_80069D58();
    func_80049410();
    func_8002A5AC();
    func_8005A290();
    func_8004963C();
    func_80083428();
    func_80031990();
    func_8001B448();
    func_80013AB4();
    func_800634F4();
    func_80061860();
    func_80047868();
    func_80017764();
    func_8004CCDC();
    func_8006A88C();
    func_80060E50();
    func_80060A00();
    func_8005A068();
    func_80019BA4();
    func_80023BF8();
    func_800198DC();
    func_80019D88();
    func_80069D04();
    func_80086164();
    func_80017D20();
}

/* Starts the mission `name`, or D_8009F9C4's game. */
u8 func_80024E3C(char *name) {
    char path[0x28];

    func_800247A8();
    D_8009FA00 = STATE_LOADING;
    D_8009F658 = 0;
    D_8009FA94->unk10 = 4;
    sprintf(path, "%s%s", func_800833A8(name), name);
    if (D_8009F9C4 != 0) {
        func_80024904(path);
    } else {
        func_80024A24(path);
    }
    return 1;
}

/* Gives the files that have come to their kinds' loaders, unless the game
   is on: then they wait. */
void func_80024EC8(void) {
    UnkStruct_80019C38 *entry;
    UnkStruct_80019C38 *next;

    for (entry = func_800295E8(1); entry != NULL; entry = func_800295E8(0)) {
        entry->unkC = NULL;
        entry->unk10 = NULL;
        if (D_8009F66C != NULL) {
            D_8009F66C->unkC = entry;
            entry->unk10 = D_8009F66C;
        } else {
            D_8009F668 = entry;
        }
        D_8009F66C = entry;
    }
    if (D_8009F668 != NULL) {
        entry = D_8009F668;
        do {
            next = entry->unkC;
            if (D_8009FA00 != STATE_PLAYING) {
                if (entry->unk10 != NULL) {
                    entry->unk10->unkC = next;
                } else {
                    D_8009F668 = next;
                    if (next != NULL) {
                        next->unk10 = NULL;
                    }
                }
                if (entry->unkC != NULL) {
                    entry->unkC->unk10 = entry->unk10;
                } else {
                    D_8009F66C = entry->unk10;
                    if (D_8009F66C != NULL) {
                        D_8009F66C->unkC = NULL;
                    }
                }
                entry->unk24 = (u8 *) ((uintptr_t) entry->unk24 + (uintptr_t) D_8009F9F4);
                entry->unk28 = (u8 *) ((uintptr_t) entry->unk28 + (uintptr_t) D_8009F9F4);
                entry->unk2C = (u8 *) ((uintptr_t) entry->unk2C + (uintptr_t) D_8009F9F4);
                switch ((u32) entry->unk18) {
                case FILE_CTRS:
                    func_800899A4(entry);
                    break;
                case FILE_CTIN:
                    func_800825AC(entry);
                    break;
                case FILE_CTDT:
                    func_800824CC(entry);
                    break;
                case FILE_CMDC:
                    func_8008263C(entry);
                    break;
                case FILE_CTIL:
                case FILE_CATL:
                    func_80063C20(entry);
                    break;
                case FILE_CBMP:
#if VERSION_US
                    func_80063C5C(entry);
#elif VERSION_EU
                    func_8006445C_eu(entry);
#else
                    func_80064098_de(entry);
#endif
                    break;
                case FILE_CPTC:
                    func_80063DC8(entry);
                    break;
                case FILE_CFNT:
                    func_80048E9C((UnkStruct_80048A14 *) entry);
                    break;
                case FILE_CCTR:
                    switch (entry->unk1C) {
                    case 0:
                        D_8009FA00 = 2;
                        break;
                    case 1:
                        D_8009FA00 = STATE_PLAYING;
                        break;
                    }
                    func_800181D4(entry);
                    break;
                case FILE_COBJ:
                    func_80013550(entry);
                    break;
                case FILE_CACT:
                    func_8004D6D4(entry);
                    break;
                case FILE_RPNS:
                    func_8004D924(entry);
                    break;
                case FILE_CSAC:
                    func_80060E74(entry);
                    break;
                case FILE_CFUN:
                    func_80049420(entry);
                    break;
                case FILE_CSHD:
                case FILE_CVKH:
                case FILE_CVKB:
                    func_80023930(entry);
                    break;
                case FILE_CMIC:
                    func_80082358(entry);
                    break;
                case FILE_CTOS:
                    func_80029E20(entry);
                    break;
                case FILE_CNET:
                    func_800511E4(entry);
                    break;
                case FILE_CDCS:
                    func_80049734(entry);
                    break;
                case FILE_CPYR:
                    func_8005A414(entry);
                    break;
                case FILE_CSFX:
                    func_8003C110(entry);
                    break;
                default:
                    func_800181D4(entry);
                    break;
                case FILE_CNON:
                    break;
                }
            }
            entry = next;
        } while (entry != NULL);
    }
}

void func_80025348(void) {
    func_8001B4A8(1);
    func_80024EC8();
}

/* Puts the picture shown while the mission loads in VRAM and on the
   screen: 1, or 0 if there is none. */
s32 func_80025370(void) {
    char path[0x28];
    UnkStruct_80025370 *file;
    s32 size;
    UnkStruct_8009B42C *picture;
    char *folder;
    s32 saved;

    file = NULL;
    if (D_8009F3E5 == 0 && D_8009F3F0 < 23) {
        picture = &D_8009B42C[D_8009F3F0];
        if (picture->unk4 == 1) {
            folder = D_8009F3E0;
        } else {
            folder = D_8009F3D8;
        }
        sprintf(path, "%s%s", folder, picture->unk0);
        func_8001E110(path, D_8009F238, (void **) &file, &size, 0);
        if (file != NULL) {
            saved = D_8009F9C4;
            D_8009F9C4 = 1;
            func_800861E4((UnkStruct_800861E4 *) file->unk8, picture->unk5, 320, 0);
            func_800861E4((UnkStruct_800861E4 *) &file->unk8[file->unk0], picture->unk5, 320, 256);
            D_8009F9C4 = saved;
            func_800181D4(file);
            func_8002549C(0);
            func_8001B4A8(1);
        }
    }
    D_8009F3E5 = 0;
    return file != NULL;
}

/* Draws that picture, at the depth `z`. */
void func_8002549C(s32 z) {
    UnkStruct_8009FA90 *p;

    TAKE_PRIM(p);
    setaddr(&p->tpage, z);
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE1000105;
    TAKE_PRIM(p);
    setcode(&p->sprt, 0x64);
    setRGB0(&p->sprt, 0x80, 0x80, 0x80);
    p->sprt.w = 160;
    p->sprt.h = SCREEN_H;
    p->sprt.u0 = 0;
    p->sprt.v0 = 0;
    p->sprt.x0 = 0;
    p->sprt.y0 = 0;
    setaddr(&p->sprt, z);
    setlen(&p->sprt, 4);
    TAKE_PRIM(p);
    setaddr(&p->tpage, z);
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE1000115;
    TAKE_PRIM(p);
    setcode(&p->sprt, 0x64);
    setRGB0(&p->sprt, 0x80, 0x80, 0x80);
    p->sprt.w = 160;
    p->sprt.h = SCREEN_H;
    p->sprt.u0 = 0;
    p->sprt.v0 = 0;
    p->sprt.x0 = 160;
    p->sprt.y0 = 0;
    setaddr(&p->sprt, z);
    setlen(&p->sprt, 4);
}

/* Draws how much of the mission has come, as a bar, and loads some more. */
void func_80025690(void) {
    UnkStruct_8009F9F0 *p;
    s32 done;
    s32 level;

    done = func_80028FD4();
    p = NEW_LARGE_PRIM();
    setcode(&p->rect, 0x60);
    setRGB0(&p->rect, 0x60, 0x40, 0x40);
    p->rect.x0 = 31;
    p->rect.y0 = 149;
    p->rect.w = 258;
    p->rect.h = 10;
    setaddr(&p->rect, 3);
    setlen(&p->rect, 3);
    p = NEW_LARGE_PRIM();
    setcode(&p->rect, 0x60);
    setRGB0(&p->rect, 0, 0, 0);
    p->rect.x0 = 32;
    p->rect.y0 = 150;
    p->rect.w = 256;
    p->rect.h = 8;
    setaddr(&p->rect, 2);
    setlen(&p->rect, 3);
    p = NEW_LARGE_PRIM();
    setcode(&p->g4, 0x38);
    setaddr(&p->g4, 1);
    setlen(&p->g4, 8);
    level = done / 8;
    setRGB0(&p->g4, 16, 0, 0);
    setRGB1(&p->g4, (128 - level) / 8, level / 8, 0);
    setRGB2(&p->g4, 128, 0, 0);
    setRGB3(&p->g4, 128 - level, level, 0);
    setXY4(&p->g4, 32, 150, done / 4 + 32, 150, 32, 154, done / 4 + 32, 154);
    p = NEW_LARGE_PRIM();
    setcode(&p->g4, 0x38);
    setaddr(&p->g4, 1);
    setlen(&p->g4, 8);
    level = done / 8;
    setRGB0(&p->g4, 128, 0, 0);
    setRGB1(&p->g4, 128 - level, level, 0);
    setRGB2(&p->g4, 16, 0, 0);
    setRGB3(&p->g4, (128 - level) / 8, level / 8, 0);
    setXY4(&p->g4, 32, 154, done / 4 + 32, 154, 32, 158, done / 4 + 32, 158);
    func_8002385C();
    func_80024EC8();
    func_8001B4A8(1);
}

#ifdef TARGET_PC
/* (port_fast_loads) The same without its picture and its bar, which would be
   there for a frame or two: what is shown stays until the mission's first
   frame. */
static void load_at_once(void) {
    D_8009F3E5 = 0;
    if (D_8009F9C4 == 0) {
        func_80086134();
    }
    while (D_8009FA3C != 0) {
        port_idle();
    }
    while (D_8009FA00 != STATE_PLAYING) {
        port_stream_fill();
        func_80024EC8();
        port_load_images();
        /* (its sounds' way to the SPU, which gives their memory back) */
        while (!func_8002385C()) {
            port_idle();
        }
    }
    port_load_held();
}
#endif

/* Loads the mission. */
s32 func_800259D8(void) {
    UnkStruct_8009F9F0 *p;
    RECT rect;
    s32 i;

    D_8009FA30 = 0;
    D_8009FAA4 = 0;
    D_8009F9FC = 5;
    func_8001BFD8(0);
#ifdef TARGET_PC
    if (port_fast_loads) {
        load_at_once();
        goto loaded;
    }
#endif
    func_80025370();
    if (D_8009F9C4 == 0) {
        func_80086134();
    }
    while (D_8009FA3C != 0) {
        port_idle();
    }
    p = NEW_LARGE_PRIM();
    setaddr(&p->move, 0);
    rect.x = 0;
    rect.y = 256 - D_8009F9D4;
    rect.w = 320;
    rect.h = SCREEN_H;
    SetDrawMove(&p->move, &rect, 0, D_8009F9D4);
    func_8001B4A8(1);
    while (D_8009FA00 != STATE_PLAYING || !func_8002385C()) {
        func_80025690();
        func_80024EC8();
    }
#ifdef TARGET_PC
loaded:
#endif
    func_8001BFD8(1);
    func_80047690(1);
    for (i = 0; i < 2; i++) {
        if (D_8009FA58[i] != NULL) {
            func_8006AB38(D_8009FA58[i]);
        }
    }
    if (D_8009F9A0 != NULL) {
        func_80056634();
    }
    D_8009FAA4 = 0;
    D_8009FA30 = 0;
    D_8009FA94->unk10 = 1;
    return 1;
}

/* Says how the mission ended (D_8009FA94's unk10) and ends it. */
void func_80025B7C(char *name) {
    DrawSync(0);
    func_8001EB6C();
    switch (D_8009FA00) {
    case 6:
        D_8009FA94->unk10 = 2;
        break;
    case 14:
        D_8009FA94->unk10 = 2;
        break;
    case 5:
        D_8009FA94->unk10 = 3;
        break;
    case 7:
        if (D_8009FA70 == 0) {
            D_8009FA00 = 10;
            while (D_8009FA00 == 10 || func_80024170()) {
                D_8009F9FC = D_8009FAA4 - D_8009FA30;
                D_8009FA30 = D_8009FAA4;
                func_80025348();
            }
        }
        D_8009FA94->unk10 = 0;
        break;
    case 11:
    case 12:
        if (D_8009FA94->unk40 == D_8009FA94->unk44) {
            D_8009FA94->unk10 = 0;
        } else {
            D_8009FA94->unk10 = 1;
        }
        break;
    default:
        D_8009FA94->unk10 = 4;
        break;
    }
    func_80047690(0);
    func_80029DD8();
    func_80023BF8();
    D_8009FA94->unk60 = 0;
    if (D_8009F9C4 != 0) {
        func_800249BC(name);
    } else {
        func_80024D14(name);
    }
}

/* The player has lost: func_80026F68 ends the mission a while later. */
void func_80025CFC(UnkStruct_80047088 *actor) {
    s16 *time;

    time = &D_8009F65C[actor->unkAC->unkC1];
    if (*time == 0) {
        *time = 1;
        if (actor->unkAC->unkDE == 0) {
            func_80047284(0x18, 0, 0, -1);
        }
    }
}

/* A flash at `pos`: each player's screen is white, the less the farther
   away it is. */
void func_80025D6C(UnkStruct_80044610 *pos) {
    s32 i;
    s32 dist;
    s32 level;

    for (i = 0; i < D_8009FA0C; i++) {
        dist = func_8001A4E8(pos, &D_8009FA58[i]->unk0.unk28.unk4.unk24);
        if (dist >= 0x6000) {
            dist -= 0x6000;
            level = 360 - (dist >> 8);
            if (level < 0) {
                level = 0;
            }
        } else {
            level = 360;
        }
        D_8009FA44[i] = level;
    }
}

/* Plays the sound `id` for the menu at the volume `volume`, 0: none. */
void func_80025E18(s32 id, s32 volume, s32 player) {
    if (D_8009F678[player] != NULL && (id != D_8009FA78[player] || volume == 0)) {
        func_80046A34(D_8009F678[player]);
        D_8009F678[player] = NULL;
        D_8009FA78[player] = 0;
    }
    if (volume > 0) {
        if (D_8009F678[player] != NULL) {
            func_80047800(D_8009F678[player], D_8009F678[player]->unk6, volume, -1);
        } else {
            D_8009F678[player] = func_80046A58(volume, 10, 0, id);
            if (D_8009F678[player] != NULL) {
                func_80046E88(id, 0, 0, -1, D_8009F678[player], D_8009FA58[player]);
                D_8009FA78[player] = id;
            } else {
                D_8009FA78[player] = 0;
            }
        }
    }
}

/* Writes the volumes in the menu's texts, 0 to 100. */
void func_80025F58(void) {
    s32 volume;
    s32 i;
    s8 *menu;
    u8 *text;

    volume = (func_8004522C() + 1) * 100 / 128;
    text = D_8009F2CC[1];
    sprintf(text + strlen(text) - 3, "%03ld", volume);
    volume = (func_80045288() + 1) * 100 / 128;
    text = D_8009F2CC[2];
    sprintf(text + strlen(text) - 3, "%03ld", volume);
    volume = (func_800452C8() + 1) * 100 / 128;
    text = D_8009F2CC[3];
    sprintf(text + strlen(text) - 3, "%03ld", volume);
    i = func_800451E0();
    menu = D_8009ABE8.unk0;
    if (i) {
        menu[4] = 4;
    } else {
        menu[4] = 5;
    }
}

#ifdef TARGET_PC
s32 port_quit_asked(s32 *part) {
    s8 line = D_8009ABE8.unk0[5];
    char text[64];
    char *slash;

    if (line != 7 && line != 8) {
        return 0;
    }
    snprintf(text, sizeof(text), "%s", (char *) D_8009F2CC[line]);
    slash = strchr(text, '/');
    if (slash != NULL) {
        *slash = 0;
    }
    /* (the text begins at 6 in a box 110 wide) */
    *part = 6 - 55 + func_80049340((u8 *) text) / 2;
    return line - 6;
}

void port_quit_answer(s32 answer) {
    D_8009ABE8.unk0[5] = 6 + answer;
}
#endif

/* The menu of player `player`, in a view `w` wide: `accept` as its button
   is pressed. */
void func_800260B8(UnkStruct_80047088 *actor, s32 player, s32 arg2, s32 w, s32 accept) {
    UnkStruct_800471C4 *own;
    s32 wrong;
    UnkStruct_8005780C *up;
    UnkStruct_8005780C *down;
    UnkStruct_8005780C *left;
    UnkStruct_8005780C *right;
    s32 item;
    s32 step;
    s32 sound;
    s32 line;
    s8 *menu;
    s32 x;
    s32 y;
    s32 i;

    wrong = 0;
    D_8009F2CC[7][D_8009F2D4] = D_8009F2CC[8][D_8009F2D5] = D_8009FA2C & 0x40 ? 19 : 15;
    own = actor->unkAC;
    left = &D_800A0AD0[player];
    func_8005780C(own->unk30, left);
    right = &D_800A0AE0[player];
    func_8005780C(own->unk30, right);
    up = &D_800A0AB0[player];
    func_8005780C(own->unk30, up);
    down = &D_800A0AC0[player];
    func_8005780C(own->unk30, down);
    x = (w - 220) / 2;
    menu = D_8009ABE8.unk0;
    func_8001C214(0x5294, x - 2, 158, 224, 182, 1);
    func_8001C214(0, x, 160, 220, 178, 1);
    item = own->unk312;
    if (up->unk4 == 0) {
        menu[5] = 6;
        func_80046C84(0x3F, D_8009FA58[player]);
        item--;
        if (item < 0) {
            item = 5;
        }
    } else if (down->unk4 == 0) {
        menu[5] = 6;
        func_80046C84(0x3F, D_8009FA58[player]);
        item++;
        if (item >= 6) {
            item = 0;
        }
    } else if (accept) {
        switch (sound = menu[item]) {
        case 0:
            func_80046C84(0x3E, D_8009FA58[player]);
            item = -1;
            own->unk312 = -1;
            D_8009FA6C--;
            break;
        case 7:
            func_80046C84(0x3E, D_8009FA58[player]);
            menu[5] = 6;
            break;
        case 8:
            func_80046C84(0x3E, D_8009FA58[player]);
            if (func_80060A0C(D_8009F670[player], player)) {
                port_match_quit(player);
                D_8009FA00 = 5;
            } else {
                wrong = 1;
            }
            D_8009ABE8.unk0[5] = 6;
            D_8009F670[player] = 0;
            break;
        case 6:
            func_80046C84(0x3E, D_8009FA58[player]);
            menu[5] = 7;
            break;
        }
    } else if (D_800A0B20[player].unk4 == 0) {
        func_80046C84(0x3E, D_8009FA58[player]);
        item = -1;
        menu[5] = 6;
        own->unk312 = -1;
        D_8009FA6C--;
        if (D_8009F678[player] != NULL) {
            func_80046A34(D_8009F678[player]);
            D_8009F678[player] = NULL;
        }
    } else if (right->unk4 == 3 || left->unk4 == 3) {
        step = -1;
        if (right->unk4 == 3) {
            step = 1;
        }
        switch (sound = menu[item]) {
        case 1:
            func_800451F8(func_8004522C() + step);
            func_80025E18(D_8009FAC0, port_match_shared(func_8004522C()), player);
            break;
        case 2:
            func_80045238(func_80045288() + step);
            func_80025E18(0x2F, port_match_shared(func_80045288()), player);
            break;
        case 3:
            func_80045294(func_800452C8() + step);
            func_80025E18(0x30, port_match_shared(func_800452C8()), player);
            break;
        }
        func_80025F58();
    } else if (right->unk4 == 0 || left->unk4 == 0) {
        switch (sound = menu[item]) {
        case 4:
            func_800451B4(0);
            func_80046C84(0x3F, D_8009FA58[player]);
            D_8009ABE8.unk0[4] = 5;
            break;
        case 5:
            func_800451B4(1);
            func_80046C84(0x3F, D_8009FA58[player]);
            menu[4] = 4;
            break;
        case 7:
            func_80046C84(0x3F, D_8009FA58[player]);
            D_8009ABE8.unk0[5] = 8;
            break;
        case 8:
            func_80046C84(0x3F, D_8009FA58[player]);
            D_8009ABE8.unk0[5] = 7;
            break;
        }
    }
    own->unk312 = item;
    if (item != -1 && D_8009F678[player] != NULL) {
        switch (sound = menu[item]) {
        case 1:
            sound = D_8009FAC0;
            break;
        case 2:
            sound = 0x2F;
            break;
        case 3:
            sound = 0x30;
            break;
        default:
            sound = 0;
            break;
        }
        if (D_8009FA78[player] != sound) {
            func_80046A34(D_8009F678[player]);
            D_8009F678[player] = NULL;
        }
    }
    x = x / 2 + 6;
    y = 83;
    for (i = 0; (sound = menu[i]) >= 0; i++) {
        func_80049100(wrong ? D_8009F2CC[9] : D_8009F2CC[sound], x, y, i == item ? 8 : wrong ? 11 : 16);
        y += 14;
    }
}

/* What player `player` sees while it has the game stopped: the map, which
   its buttons move, and the menu. `stopped`: the game doesn't go on for
   the other either. */
void func_800267C8(UnkStruct_80047088 *actor, s32 player, s32 stopped, s32 arg3) {
    UnkStruct_800471C4 *own;
    UnkStruct_8005780C *b0;
    UnkStruct_8005780C *b1;
    UnkStruct_8005780C *b2;
    UnkStruct_8005780C *open;
    s32 button;
    s32 start;
    s32 w;
    s32 size;
    s32 x;
    u8 *text;
#if !VERSION_US
    u8 *text2;
#endif
    u32 buttons;

    own = actor->unkAC;
    b0 = &D_800A0AF0[player];
    func_8005780C(own->unk30, b0);
    b1 = &D_800A0B00[player];
    func_8005780C(own->unk30, b1);
    b2 = &D_800A0B10[player];
    func_8005780C(own->unk30, b2);
    func_8005780C(own->unk30, &D_800A0B20[player]);
    open = &D_800A0AA0[player];
    func_8005780C(own->unk30, open);
    button = start = 0;
    if (open->unk4 == 0) {
        button = start = 1;
    }
    if (b0->unk4 == 0) {
        button = 2;
    }
    if (b1->unk4 == 0) {
        button = 3;
    }
    if (b2->unk4 == 0) {
        button = 4;
    }
    if (actor->unkAC->unk312 == 1 && button != 0) {
        D_8009F670[player] = (D_8009F670[player] << 2) - 1;
        D_8009F670[player] += button;
    }
    if (start && actor->unkAC->unk312 == -1) {
        if (D_8009FA94->unk5C == 0
            || (D_8009FA94->unk5C == 1 && (D_8009FA94->unkC == 1 || (D_8009FA94->unkC == 2 && D_8009FA6C == 1)))) {
            func_80046C84(0x3E, D_8009FA58[player]);
        }
        D_8009FA6C++;
        actor->unkAC->unk312 = 0;
        func_80025F58();
        D_8009F670[player] = 0;
    }
    w = 640;
    if (D_8009FA0C == 2 && !port_full) {
        w = 320;
    }
    if (stopped && (D_8009FA2C & 0x100)) {
        s32 left = 20;

        text = D_8009F2D8;
        if (player != 1 || port_full) {
            left = (w - func_80049340(text)) / 2 - 20;
        }
        func_80049100(text, left, 16, 9);
    }
    if (actor->unkAC->unk312 >= 0) {
        func_800260B8(actor, player, arg3, w, D_800A0B00[player].unk4 == 0);
#if VERSION_US
        text = D_8009F2DC;
    } else {
        text = D_8009F2E0;
    }
#ifdef TARGET_PC
    text = port_controls_text(player, text, PORT_TEXT_MAP);
#endif
    size = func_80049340(text);
    x = (w - func_80049340(text)) / 2;
    func_8001C214(1, x - 6, 430, size + 12, 26, 1);
    func_80049100(text, x / 2, 216, 9);
#else
        text = MENU_EDIT;
        text2 = MENU_SELECT;
    } else {
        text = MENU_RESUME;
        text2 = MENU_OPTIONS;
    }
#ifdef TARGET_PC
    text = port_controls_text(player, text, PORT_TEXT_MAP);
#endif
    size = func_80049340(text);
    x = (w - size) / 2;
    func_8001C214(1, x - 10, 454, size + 20, 50, 1);
    func_80049100(text, x / 2, 229, 9);
#ifdef TARGET_PC
    text2 = port_controls_text(player, text2, PORT_TEXT_MAP);
#endif
    x = (w - func_80049340(text2)) / 2;
    func_80049100(text2, x / 2, 240, 9);
#endif
    if (own->unk30 & 0x2000000) {
        own->unk304 = actor->unk0.unk28.unk4.unk24;
    }
    func_800576A8(&own->unk30, player);
    if (actor->unkAC->unk312 < 0) {
        buttons = own->unk30;
        if (buttons & 0x20000000) {
            if (own->unk314 < 0) {
                own->unk314 = 0;
            }
            own->unk314 += D_8009F9FC;
            if (own->unk314 > 0x200) {
                own->unk314 = 0x200;
            }
        } else if (buttons & 0x10000000) {
            if (own->unk314 > 0) {
                own->unk314 = 0;
            }
            own->unk314 -= D_8009F9FC;
            if (own->unk314 < -0x200) {
                own->unk314 = -0x200;
            }
        } else {
            own->unk314 = 0;
        }
        if (buttons & 0x80000000) {
            if (own->unk316 < 0) {
                own->unk316 = 0;
            }
            own->unk316 += D_8009F9FC;
            if (own->unk316 > 0x200) {
                own->unk316 = 0x200;
            }
        } else if (buttons & 0x40000000) {
            if (own->unk316 > 0) {
                own->unk316 = 0;
            }
            own->unk316 -= D_8009F9FC;
            if (own->unk316 < -0x200) {
                own->unk316 = -0x200;
            }
        } else {
            own->unk316 = 0;
        }
        own->unk304.unk8 += own->unk314 * D_8009F9FC * 4;
        own->unk304.unk0 += own->unk316 * D_8009F9FC * 4;
    }
    func_8005AB8C(actor, &actor->unk0.unk28.unk4.unk24, &actor->unkA0);
    func_8006680C(actor, &own->unk304);
}

/* These six call a function with the stack in the scratchpad (its top, or
   less), $sp kept in D_8009FAD8: in assembly, by hand (they move $sp by 4
   for $ra, as the compiler never does). */
#ifdef TARGET_PC
void func_80026D1C(void) {
    func_8004EC74();
}

void func_80026D5C(void) {
    func_80062FB4();
}

void func_80026D9C(s32 elapsed) {
    func_80049564(elapsed);
}

void func_80026DDC(UnkStruct_80047088 *actor, s32 player, s32 stopped, s32 arg3) {
    port_match_menu = player;
    func_800267C8(actor, player, stopped, arg3);
    port_match_menu = -1;
}

void func_80026E1C(s32 player, UnkStruct_80047088 *actor) {
    func_80066E98(player, actor);
}

void func_80026E5C(s32 player, UnkStruct_80047088 *actor) {
    func_80066C9C(player, actor);
}
#else
INCLUDE_ASM("asm/nonmatchings/14FA8", func_80026D1C);

INCLUDE_ASM("asm/nonmatchings/14FA8", func_80026D5C);

INCLUDE_ASM("asm/nonmatchings/14FA8", func_80026D9C);

INCLUDE_ASM("asm/nonmatchings/14FA8", func_80026DDC);

INCLUDE_ASM("asm/nonmatchings/14FA8", func_80026E1C);

INCLUDE_ASM("asm/nonmatchings/14FA8", func_80026E5C);
#endif

/* Makes the view `w` wide lighter, by (r, g, b). */
void func_80026E9C(s32 r, s32 g, s32 b, s32 w) {
    UnkStruct_8009FA90 *p;

    TAKE_PRIM(p);
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE10006A0;
    setaddr(&p->tpage, 0);
    TAKE_PRIM(p);
    setlen(&p->tile, 3);
    p->rect.code = 0x62;
    p->rect.r0 = r;
    p->rect.g0 = g;
    p->rect.b0 = b;
    p->tile.unk8.unk0[0] = 0;
    p->rect.w = w;
    p->rect.h = SCREEN_H;
    setaddr(&p->tile, 0);
}

/* Each player's view after it is drawn: func_80025D6C's flash, unless it
   has lost; `wide`: 320, not 160. */
void func_80026F68(s32 player, u8 wide) {
    s32 level;

    if (D_8009F65C[player] != 0) {
        if (D_8009F65C[player] >= 900) {
            D_8009FA00 = STATE_LOST;
        } else {
            D_8009F65C[player] += D_8009F9FC;
        }
    } else if (D_8009FA44[player] != 0) {
        level = D_8009FA44[player] - (D_8009F9FC + D_8009F9FC / 2);
        if (level <= 0) {
            level = 0;
        }
        D_8009FA44[player] = level;
        if (level > 0) {
            if (level >= 0x100) {
                level = 0xFF;
            }
            func_80026E9C(level, level, level, wide ? 320 : 160);
        }
    }
}

/* A frame's start: how long the last ones took. */
void func_8002703C(void) {
    s32 now;
    s32 elapsed;

again:
    D_8009FAA4 = now = D_8009FA60;
    elapsed = now - D_8009FA30;
#ifdef TARGET_PC
    /* (a demo's frame takes the time its recording gives it) */
    if (elapsed < port_frame_least()) {
#else
    if (elapsed < 5) {
#endif
        port_idle();
        goto again;
    }
    D_8009F9FC = elapsed;
    D_8009F9FC = elapsed + D_8009F690 + D_8009F691 + D_8009F692 + D_8009F693;
    D_8009F693 = D_8009F9FC & 3;
    D_8009F9FC /= 4;
    D_8009F692 = D_8009F691;
    D_8009F691 = D_8009F690;
    D_8009F690 = elapsed;
#ifdef TARGET_PC
    port_frame_begin(elapsed, D_8009F9FC);
#endif
    if (D_8009F9A0 != NULL) {
        UnkStruct_80039C58 *actor = (UnkStruct_80039C58 *) D_8009F9A0;

        if (actor->unk11C != 0 && actor->unk11D != 0) {
#ifdef TARGET_PC
            D_8009F9FC = port_frame_fixed(actor->unk11D * 5);
#else
            D_8009F9FC = actor->unk11D * 5;
#endif
        }
    }
    if (D_8009F9FC >= 60) {
        D_8009F9FC = 60;
    }
    func_80057864();
    if (D_8009FA84 > 0) {
        D_8009F9FC = func_80059DB8();
        if (D_8009F9FC < 0) {
            D_8009FA00 = 5;
            D_8009F9FC = 5;
        }
        D_8009FA60 = D_8009FAA4 = D_8009FA30 + D_8009F9FC;
#ifdef TARGET_PC
        port_demo_frame(elapsed, D_8009F9FC);
#endif
    }
    D_8009FA30 = D_8009FAA4;
    func_8004DB74(D_8009F9FC);
    func_80063568(D_8009F9FC);
    func_800136C8(D_8009F9FC);
    func_8004CC68();
}

#ifdef TARGET_PC
/* What func_800271A4 draws of a player's view, for the port's wide picture:
   the tiles and the actors that show in it found anew. */
static void draw_wide(void) {
    if (!port_wide_begin()) {
        return;
    }
    func_80066C9C(0, D_8009FA58[0]);
    port_wide_actors(0);
    func_80066E98(0, D_8009FA58[0]);
    func_80026F68(0, 1);
    if (D_8009F9A0 == NULL || ((UnkStruct_80039C58 *) D_8009F9A0)->unk11F == 0) {
        func_80047F30(D_8009FA58[0]);
    }
    if (D_8009FA84 > 0 && (D_8009FAA4 & 0x100)) {
        func_80049100("D E M O", 145, 20, 1);
    }
    port_wide_end();
}
#endif

/* A frame with one player. */
void func_800271A4(void) {
    UnkStruct_800471C4 *own;
    s32 flags;
    u8 *text;
    s32 x;
    s32 colour;

    own = D_8009FA58[0]->unkAC;
    func_8005780C(own->unk30, &own->unk31C);
    flags = 0;
    if (own->unk31C.unk4 == 0 && D_8009FA00 == STATE_PLAYING && own->unk312 == -1) {
        func_80046C84(0x3E, D_8009FA58[0]);
        own->unk314 = own->unk316 = 0;
        own->unk304 = D_8009FA58[0]->unk0.unk28.unk4.unk24;
        own->unk310 = own->unk310 == 0;
        if (own->unk310 == 0 && D_8009F678[0] != NULL) {
            func_80046A34(D_8009F678[0]);
            D_8009F678[0] = NULL;
        }
    }
    if (!(D_8009FA58[0]->unk0.unk24 & 0x1000000) && own->unk310 != 0) {
        flags |= MENU_1 | STOPPED;
    }
    if ((u32) D_8009FA50 >= 2 && !func_8001EF34(0) && D_8009FA84 == 0) {
        text = D_8009F2D0;
        x = (640 - func_80049340(text)) / 4;
        colour = 1;
        if (D_8009FA2C & 0x80) {
            colour = 9;
        }
        func_80049100(text, x, 180, colour);
        flags |= STOPPED;
    }
    if (!(flags & STOPPED)) {
        if (D_8009F680) {
            D_8009FA60 = D_8009FA38;
            D_8009FA30 = D_8009FAA4 = D_8009FA60;
            func_80047690(1);
        }
        D_8009F680 = 0;
        func_80069D0C(D_8009F9FC);
        func_8004DF28();
        func_8004CECC();
        func_8004CD6C(6, D_8009F9FC, 0);
        func_80031DE8(D_8009F9FC);
        func_8004CE04();
        func_8003F570(D_8009F9FC);
    }
    if (flags & MENU_1) {
        func_80026DDC(D_8009FA58[0], 0, flags & STOPPED, 0);
    } else {
        func_80013C80();
        func_80026E5C(0, D_8009FA58[0]);
        if (!(flags & STOPPED)) {
            func_80026D5C();
        }
#ifdef TARGET_PC
        draw_wide();
#endif
        func_80026E1C(0, D_8009FA58[0]);
        func_80026F68(0, 1);
        if (D_8009F9A0 == NULL || ((UnkStruct_80039C58 *) D_8009F9A0)->unk11F == 0) {
            func_80047F30(D_8009FA58[0]);
        }
    }
    if (D_8009FA84 > 0 && (D_8009FAA4 & 0x100)) {
        func_80049100("D E M O", 145, 20, 1);
    }
    END_VIEW(0);
    if (!(flags & STOPPED)) {
        func_80026D1C();
        func_800616A0(D_8009F9FC);
        func_80026D9C(D_8009F9FC);
        func_8004D598();
        D_8009FA24 = 0;
    } else {
        if (!D_8009F680) {
            D_8009FA38 = D_8009FA60;
            func_8001EB6C();
            func_800476D0();
            func_80046C84(0x3E, D_8009FA58[0]);
        }
        D_8009F680 = 1;
        D_8009FA24 = 1;
    }
}

#ifdef TARGET_PC
/* What func_80027510 draws of a player's half (its map and menu too),
   over the whole screen for the port's --view, as a game of one has it. */
static void draw_view(s32 player, s32 flags) {
    UnkStruct_80047088 *actor = D_8009FA58[player];
    s32 menu = flags & (player == 0 ? MENU_1 : MENU_2);

    if (!port_view_begin(player, menu == 0)) {
        return;
    }
    func_80010030(160, SCREEN_H / 2, 0x200);
    if (menu) {
        func_80026DDC(actor, player, flags & STOPPED, D_8009FA94->unk5C == 1);
    } else {
        func_80066C9C(player, actor);
        port_wide_actors(player);
        func_80066E98(player, actor);
        func_80047F30(actor);
    }
    func_80026F68(player, 1);
    if (D_8009FA84 > 0 && (D_8009FAA4 & 0x100)) {
        func_80049100("D E M O", 145, 20, 1);
    }
    if ((u32) D_8009FA50 >= 2 && !func_8001EF34(player) && D_8009FA84 == 0) {
        func_80049100(D_8009F2D0, (640 - func_80049340(D_8009F2D0)) / 4, 180, D_8009FA2C & 0x80 ? 9 : 1);
    }
    port_wide_hud(1);
    func_800485AC(player);
    port_wide_hud(0);
    port_wide_end();
}
#endif

/* A frame with two, each with half the screen. */
void func_80027510(void) {
    UnkStruct_80047088 *actor;
    s32 flags;
    s32 i;

    flags = 0;
    for (i = 0; i < 2; i++) {
        actor = D_8009FA58[i];
        func_8005780C(actor->unkAC->unk30, &actor->unkAC->unk31C);
        if (actor->unkAC->unk31C.unk4 == 0 && D_8009FA00 == STATE_PLAYING && actor->unkAC->unk312 == -1) {
            actor->unkAC->unk316 = 0;
            actor->unkAC->unk314 = 0;
            actor->unkAC->unk304 = actor->unk0.unk28.unk4.unk24;
            actor->unkAC->unk310 = actor->unkAC->unk310 == 0;
            if (actor->unkAC->unk310 == 0) {
                if (D_8009F678[i] != NULL) {
                    func_80046A34(D_8009F678[i]);
                    D_8009F678[i] = NULL;
                }
                func_80046C84(0x3E, actor);
            } else if (D_8009FA94->unk5C == 1 && D_8009FA94->unkC == 2) {
                func_80046C84(0x3E, actor);
            }
        }
    }
    if (!(D_8009FA58[0]->unk0.unk24 & 0x1000000) && D_8009FA58[0]->unkAC->unk310 != 0) {
        flags |= MENU_1;
        if (D_8009FA94->unk5C == 0 || D_8009FA6C != 0) {
            flags |= STOPPED;
        }
    }
    if (!(D_8009FA58[1]->unk0.unk24 & 0x1000000) && D_8009FA58[1]->unkAC->unk310 != 0) {
        flags |= MENU_2;
        if (D_8009FA94->unk5C == 0 || D_8009FA6C != 0) {
            flags |= STOPPED;
        }
    }
    if ((u32) D_8009FA50 >= 2 && (!func_8001EF34(0) || !func_8001EF34(1)) && D_8009FA84 == 0) {
        flags |= STOPPED;
    }
    if (!(flags & STOPPED)) {
        if (D_8009F680) {
            D_8009FA60 = D_8009FA38;
            D_8009FA30 = D_8009FAA4 = D_8009FA60;
            func_80047690(1);
        }
        D_8009F680 = 0;
        func_80069D0C(D_8009F9FC);
        func_8004E248();
        func_8004CECC();
        func_8004CD6C(6, D_8009F9FC, 0);
        func_80031DE8(D_8009F9FC);
        func_8004CE04();
        func_8003F570(D_8009F9FC);
    }
    if (D_8009FA58[0] != NULL && !(flags & MENU_1)) {
        func_80026E5C(0, D_8009FA58[0]);
    }
    if (D_8009FA58[1] != NULL && !(flags & MENU_2)) {
        func_80026E5C(1, D_8009FA58[1]);
    }
    if (!(flags & STOPPED)) {
        func_80026D5C();
    }
    if (D_8009FA58[0] != NULL) {
        s32 hidden = 1;
        s32 hidden0;

        if (D_8009FA58[1] != NULL && D_8009FA58[1]->unkAC->unk324 > 0) {
            hidden = D_8009FA58[1]->unk0.unk24 & 0x20;
            D_8009FA58[1]->unk0.unk24 |= 0x20;
            D_8009FA58[1]->unkDC->unk0.unk24 |= 0x20;
        }
        func_80017B60(D_8009FA58[0]->unkAC->unkAC);
        func_80013C80();
#ifdef TARGET_PC
        draw_view(0, flags);
#endif
        if (flags & MENU_1) {
            func_80026DDC(D_8009FA58[0], 0, flags & STOPPED, D_8009FA94->unk5C == 1);
            func_8001C214(1, 318, 0, 2, 2 * SCREEN_H, 0);
        } else {
            func_80026E1C(0, D_8009FA58[0]);
            func_80047F30(D_8009FA58[0]);
        }
        func_80026F68(0, 0);
        if (D_8009FA84 > 0 && (D_8009FAA4 & 0x100)) {
            func_80049100("D E M O", 65, 20, 1);
        }
        if (!hidden) {
            D_8009FA58[1]->unk0.unk24 &= ~0x20;
            D_8009FA58[1]->unkDC->unk0.unk24 &= ~0x20;
        }
        if ((u32) D_8009FA50 >= 2 && !func_8001EF34(0) && D_8009FA84 == 0) {
            u8 *text = D_8009F2D0;
            s32 x = (320 - func_80049340(text)) / 4;
            s32 colour = 1;

            if (D_8009FA2C & 0x80) {
                colour = 9;
            }
            func_80049100(text, x, 180, colour);
        }
        func_800485AC(0);
        END_VIEW(0);
        hidden0 = 1;
        if (D_8009FA58[1] != NULL) {
            if (D_8009FA58[0]->unkAC->unk324 > 0) {
                hidden0 = D_8009FA58[0]->unk0.unk24 & 0x20;
                D_8009FA58[0]->unk0.unk24 |= 0x20;
                D_8009FA58[0]->unkDC->unk0.unk24 |= 0x20;
            }
            func_80017B60(D_8009FA58[1]->unkAC->unkAC);
            func_80013C80();
#ifdef TARGET_PC
            draw_view(1, flags);
#endif
            if (flags & MENU_2) {
                func_80026DDC(D_8009FA58[1], 1, flags & STOPPED, D_8009FA94->unk5C == 1);
            } else {
                func_80026E1C(1, D_8009FA58[1]);
                func_80047F30(D_8009FA58[1]);
            }
        }
        func_80026F68(1, 0);
        if (D_8009FA84 > 0 && (D_8009FAA4 & 0x100)) {
            func_80049100("D E M O", 65, 20, 1);
        }
        if ((u32) D_8009FA50 >= 2 && !func_8001EF34(1) && D_8009FA84 == 0) {
            u8 *text = D_8009F2D0;
            s32 x = (320 - func_80049340(text)) / 4;
            s32 colour = 1;

            if (D_8009FA2C & 0x80) {
                colour = 9;
            }
            func_80049100(text, x, 180, colour);
        }
        func_800485AC(1);
        func_800486FC(1);
        if (!hidden0) {
            D_8009FA58[0]->unk0.unk24 &= ~0x20;
            D_8009FA58[0]->unkDC->unk0.unk24 &= ~0x20;
        }
        END_VIEW(1);
    }
    func_80017B60(D_8009FA58[0]->unkAC->unkAC);
    if (!(flags & STOPPED)) {
        func_80026D1C();
        func_800616A0(D_8009F9FC);
        func_80026D9C(D_8009F9FC);
        func_8004D598();
        D_8009FA24 = 0;
    } else {
        if (!D_8009F680) {
            D_8009FA38 = D_8009FA60;
            func_8001EB6C();
            func_800476D0();
            {
                s32 other;

                if (D_8009FA94->unk5C == 0) {
                    u8 menu = flags & MENU_1;

                    other = !menu;
                } else {
                    other = D_8009FA58[0]->unkAC->unk312 != 0;
                }
                func_80046C84(0x3E, D_8009FA58[other]);
            }
        }
        D_8009F680 = 1;
        D_8009FA24 = 1;
    }
}

void func_80027D70(void) {
    if (D_8009FA0C == 1) {
        func_800486FC(1);
    }
}

/* What comes after a frame: the speech, the end D_8009FA70 frames after
   the last word was typed, the files that have come. */
void func_80027D9C(void) {
    s32 i;

    if (!D_8009F680 && D_8009FA00 == STATE_PLAYING) {
        func_80029C34();
        if (D_8009FA70 > 0) {
            D_8009FA70 -= D_8009F9FC;
            if (D_8009FA70 <= 0) {
                D_8009FA70 = -1;
                if (D_8009FA94->unk5C == 1) {
                    for (i = 0; i < 2; i++) {
                        if (D_8009FA58[i] != NULL) {
                            func_80047088(0x27, D_8009FA58[i]);
                        }
                    }
                    D_8009FA00 = STATE_SCORES;
                } else {
                    D_8009FA00 = 11;
                }
            }
        }
    }
    func_80024EC8();
}

/* func_8002703C for D_8009F9C4's game. */
void func_80027E68(void) {
    s32 now;
    s32 elapsed;

    do {
        func_80057864();
        D_8009FAA4 = now = D_8009FA60;
        elapsed = now - D_8009FA30;
#ifdef TARGET_PC
        if (elapsed < 5) {
            port_idle();
        }
#endif
    } while (elapsed < 5);
    if (elapsed > 300) {
        elapsed = 300;
    }
    D_8009F9FC = elapsed;
    D_8009FA30 = now;
}

void func_80027EBC(void) {
    func_80024EC8();
    func_8001B4A8(1);
}

/* D_8009F9C4's game, until it ends. */
void func_80027EE4(void) {
    D_8009FA60 = 0;
    D_8009F9FC = 8;
    D_8009FA30 = D_8009FAA4 = D_8009FA60;
    D_8009FA50 = 0;
    while (D_8009FA00 == STATE_PLAYING) {
        D_8009FA50++;
        D_8009F284++;
        func_80027E68();
        func_800451EC(0);
        func_800462D0();
#ifdef TARGET_PC
        port_match_menu = 0; /* (the host's) */
        func_80078DD0();
        port_match_menu = -1;
#else
        func_80078DD0();
#endif
        func_80027EBC();
    }
}

/* Draws a column of the results, around `x`: `layout`'s texts and the
   values of `own`'s it names (D_8009ABF0). */
void func_80027F80(UnkStruct_800471C4 *own, u8 *layout, s32 x, s32 colour) {
    u8 number[0x10];
    u8 *text;
    s32 i;
    s32 y;
    s32 c;
    s32 value;

    y = SCORES_Y + 13;
    for (i = 0; (c = layout[i]) != END; i++, y += 9) {
        if (c == UP) {
            y -= 4;
        } else if (c != SKIP) {
            if (c >= VALUE(0)) {
                c -= VALUE(0);
                if (D_8009F68C[0] == 0) {
                    value = func_80059E9C(own, c);
                    D_8009F68C[D_8009F68C[1]] = value;
                } else {
                    value = D_8009F68C[D_8009F68C[1]];
                }
                D_8009F68C[1]++;
                if (c >= 15) {
                    value += 150;
                    value /= 300;
                    sprintf(number, "%02ld:%02ld", value / 60, value % 60);
                } else {
                    sprintf(number, "%ld", value);
                }
                text = number;
            } else {
                text = D_8009F2C0[c];
            }
            func_80049100(text, x - func_80049340(text) / 4, y, colour);
        }
    }
}

#ifdef TARGET_PC
/* A match online that was lost: whether they play again, asked as the
   results of Precinct Assault do (port_match.h). */
static void ask_again(void) {
    u8 *text = port_controls_text(0, AGAIN_TEXT, PORT_TEXT_RESULTS);
    s32 i;

    for (i = 0; i < 2; i++) {
        func_800576A8(&D_8009FA58[i]->unkAC->unk30, i);
    }
    func_8001C214(1, 20, SCREEN_H - 24, 600, 48, 1);
    func_80049100(text, (640 - func_80049340(text)) / 4, SCREEN_H / 2 - 4, 8);
#if VERSION_DE
    text = port_controls_text(0, D_8009F2C0[24], PORT_TEXT_RESULTS);
    func_80049100(text, (640 - func_80049340(text)) / 4, SCREEN_H / 2 + 8, 8);
#endif
    port_match_ask(D_8009FA58[0]->unkAC, D_8009FA58[1]->unkAC);
}
#endif

/* The results of a game of two, until one goes on or ends it. */
void func_80028164(void) {
    UnkStruct_800471C4 *own0;
    UnkStruct_800471C4 *own1;
    u8 lost;
    s32 x;
    s32 colour;
    u8 *text;

    if (D_8009F68C == NULL) {
        D_8009F68C = func_80017EBC(50 * sizeof(s32), 3);
        D_8009F68C[0] = 0;
        D_8009F68C[2] = D_8009FA94->unk40 == D_8009FA94->unk44;
        if (D_8009FA0C == 1) {
            sprintf(D_8009F2C0[2] + 6, "%02d", D_8009FA94->unk4C + 1);
            if (D_8009F68C[2] == 0) {
                D_8009FA94->unk4C++;
            }
        }
    }
    D_8009F68C[1] = 3;
    own0 = D_8009FA58[0]->unkAC;
    if (D_8009F9EC == NULL) {
        own1 = D_8009FA58[1]->unkAC;
    } else {
        own1 = NULL;
    }
    func_800576A8(&own0->unk30, 0);
    if (own1 != NULL) {
        func_800576A8(&own1->unk30, 1);
    }
    func_8001C214(1, 20, 2 * SCORES_Y + 22, 600, 356, 1);
    func_8001C214(0x6000, 20, 2 * SCORES_Y - 2, 300, 24, 1);
    func_8001C214(0x18, 320, 2 * SCORES_Y - 2, 300, 24, 1);
    lost = D_8009F68C[2];
    text = *(lost ? &D_8009F2C0[1] : &D_8009F2C0[0]);
    func_80049100(text, (300 - func_80049340(text)) / 4 + 10, SCORES_Y, 8);
    text = *(lost ? &D_8009F2C0[0] : &D_8009F2C0[1]);
    func_80049100(text, (300 - func_80049340(text)) / 4 + 160, SCORES_Y, 8);
    if (D_8009FA0C == 1) {
        text = D_8009F2C0[2];
        x = (600 - func_80049340(text)) / 4 + 10;
        colour = 2;
        if (D_8009FAA4 & 0x20) {
            colour = 8;
        }
        func_80049100(text, x, SCORES_Y, colour);
    }
    func_80027F80(NULL, D_8009ABE8.unk8, 160, 9);
    func_80027F80(NULL, D_8009AC08, 40, 2);
    func_80027F80(NULL, D_8009AC08, 280, 2);
    func_80027F80(NULL, D_8009AC14, 100, 2);
    func_80027F80(NULL, D_8009AC14, 220, 2);
    func_80027F80(own0, D_8009AC20, 40, 8);
    func_80027F80(own0, D_8009AC2C, 70, 8);
    func_80027F80(own0, D_8009AC44, 100, 8);
    func_80027F80(own1, D_8009AC20, 280, 8);
    func_80027F80(own1, D_8009AC2C, 250, 8);
    func_80027F80(own1, D_8009AC44, 220, 8);
#if VERSION_DE
    func_8001C214(0x300, 20, 2 * SCORES_Y + 378, 600, 48, 1);
#else
    func_8001C214(0x300, 20, 2 * SCORES_Y + 378, 600, 24, 1);
#endif
#if VERSION_US
    text = *(D_8009F68C[2] == 0 && D_8009FA0C == 1 ? &D_8009F2C0[24] : &D_8009F2C0[23]);
#else
    text = *(D_8009F68C[2] == 0 && D_8009FA0C == 1 ? &D_8009F2C0[23] : &D_8009F2C0[22]);
#endif
#ifdef TARGET_PC
    text = port_controls_text(0, text, PORT_TEXT_RESULTS);
#endif
    func_80049100(text, (600 - func_80049340(text)) / 4 + 10, SCORES_Y + 190, 8);
#if VERSION_DE
    text = D_8009F2C0[24];
#ifdef TARGET_PC
    text = port_controls_text(0, text, PORT_TEXT_RESULTS);
#endif
    func_80049100(text, (600 - func_80049340(text)) / 4 + 10, SCORES_Y + 200, 8);
#endif
#ifdef TARGET_PC
    if (port_match && D_8009FA0C == 2) {
        port_match_ask(own0, own1);
        D_8009F68C[0] = 1;
        return;
    }
#endif
    if (own0->unk44.unk4 == 0 || (own1 != NULL && own1->unk44.unk4 == 0) || own0->unk31C.unk4 == 0
        || (own1 != NULL && own1->unk31C.unk4 == 0)) {
        D_8009FA00 = own0->unk31C.unk4 == 0 || (own1 != NULL && own1->unk31C.unk4 == 0) ? 14 : 5;
    }
    D_8009F68C[0] = 1;
}

/* The mission, until it ends. */
void func_80028618(char *name) {
    s32 i;

    D_8009FA60 = 0;
    D_8009F9FC = 8;
    D_8009FA50 = 0;
    D_8009F693 = 0;
    D_8009FAA4 = D_8009FA60;
    D_8009FA30 = D_8009FAA4 - 8;
    D_8009F692 = D_8009F691 = D_8009F690 = D_8009F9FC;
    func_8001BFD8(0);
    while (D_8009FA00 == STATE_PLAYING || D_8009FA00 == STATE_SCORES || D_8009FA00 == 8) {
        D_8009FA50++;
        func_8002703C();
        if (D_8009FA0C == 1) {
            func_800271A4();
        } else {
            func_80027510();
        }
        func_8008352C(D_8009F9FC);
        for (i = 0; i < 2 && D_8009FA58[i] != NULL; i++) {
            func_80017B60(D_8009FA58[i]->unkAC->unkAC);
            if (D_8009F9A0 != NULL) {
                func_80045884(&D_8009F9A0->unk28.unk4.unk24.unk0, &D_8009F9E4->unk58.unk24, D_8009F9E4->unk20, i);
            } else {
                func_80045884(&D_8009FA58[i]->unk0.unk28.unk4.unk24.unk0, &D_8009F9E4->unk58.unk24, D_8009F9E4->unk20,
                              i);
            }
        }
        func_800451EC(i);
        func_800462D0();
        if (D_8009FA00 == STATE_SCORES) {
#ifdef TARGET_PC
            if (port_match && D_8009FA94->unk5C == 0) {
                ask_again();
            } else {
                func_80028164();
            }
#else
            func_80028164();
#endif
            func_8001B4A8(1);
        }
        func_80027D70();
        if (D_8009FA00 == STATE_PLAYING || D_8009FA00 == STATE_SCORES) {
            func_80027D9C();
        }
        if (D_8009FA00 != STATE_SCORES) {
#ifdef TARGET_PC
            port_demo_hold();
#endif
            port_step();
            D_8009FA3C = 1;
        }
    }
    func_8001BFD8(1);
}

/* A mission, or D_8009F9C4's game (`other`), from its start to its end. */
s32 func_800287F4(char *name, u8 other) {
    D_8009FA0C = 0;
    D_8009F9C4 = other;
    D_8009FAA4 = 0;
    D_8009FAA8 = 0;
    port_frame_reset();
#ifdef TARGET_PC
    port_load_stats(NULL);
#endif
    if (func_80024E3C(name)) {
        port_step();
        D_8009FA3C = 0;
        func_800259D8();
#ifdef TARGET_PC
        port_load_stats(name);
#endif
        func_80029E64();
        func_80010030(D_8009FA0C == 1 ? 160 : 80, SCREEN_H / 2, 0x200);
        func_80048E28(func_80048E94());
        func_8003FAD4();
        if (D_8009F9C4 != 0) {
            func_80027EE4();
        } else {
            func_80028618(name);
        }
        func_80025B7C(name);
    }
    return 0;
}
