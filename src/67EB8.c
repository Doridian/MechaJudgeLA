/* 67EB8 (0x800776B8): the front end's menus, the memory card's screens, and
   the movies between missions. */
#include "67EB8.h"
#include "13B14.h"
#include "game/player.h"
#include "A16C.h"
#include "14FA8.h"
#include "190BC.h"
#include "356F8.h"
#include "41EA0.h"
#include "3803C.h"
#include "4214.h"
#include "670C4.h"
#include "74FE0.h"
#include "78EC8.h"
#include "A874.h"
#include "C948.h"
#include "CA7C.h"
#include "EB18.h"
#include "psyq/libc.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#ifdef TARGET_PC
#include "port_controls.h"
#endif

u8 D_8009FA10;
u8 D_8009FAC4;

/* A picture's height behind the menus. */
#if VERSION_US
#define HEIGHT 240
#else
#define HEIGHT 256
#endif

/* Without branches. */
#define MIN(a, b) (((((a) - (b)) >> 31) & ((a) - (b))) + (b))
#define MAX(a, b) ((a) - ((((a) - (b)) >> 31) & ((a) - (b))))
#define ABS(a) (((((a) >> 31) + (a)) ^ ((a) >> 31)))
#define CLAMP(x, low, high) ((x) < (low) ? (low) : (x) > (high) ? (high) : (x))

extern u8 D_8009F4E0; /* 74FE0's */
extern s32 D_8009F9A8; /* 670C4's */

/* Commons */
char D_800A6FE0[2][9];
u8 D_8009FA98[2];

/* The memory card's file's name: the game's number, and "FCOPLAPD". */
#if VERSION_US
#define SAVE_NAME "BASLUS-00739FCOPLAPD"
#elif VERSION_EU
#define SAVE_NAME "BESLES-01449FCOPLAPD"
#elif VERSION_DE
#define SAVE_NAME "BESLES-01482FCOPLAPD"
#endif
/* The game saved in the place that is chosen. */
#define SAVE D_8009F92C->unk20C.unk218[D_8009F92C->unk924].unk0

void func_800776B8(void);
void func_80077708(void);
void func_80077884(UnkStruct_800A35F8 *menu, UnkStruct_8009B744 *items, s8 count);
void func_800778E4(s32 what);
void func_80077944(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_80077990(void);
void func_80077AD4(s32 language);
void func_80077FFC(void);
void func_80078210(void);
void func_800782EC(void);
void func_800785F8(void);
void func_80078650(UnkStruct_800A35F8 *menu, s32 from);
s32 func_80078740(void);
void func_800787D8(s8 item, s8 step, s8 cursor);
void func_800788B4(void);
void func_800788F0(char *text, s32 x, s32 y, s32 colour, s32 id, s32 alignX, s32 alignY, s32 font);
void func_80078B34(u16 id, s32 line, s32 place);
void func_80078B98(void);
s32 func_80078C88(void);
void func_80079F54(void);
void func_80079FE0(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A0A4(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A168(void);
s32 func_8007A2C4(s32 arg0, s32 arg1);
void func_8007A3AC(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A450(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A4CC(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A56C(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A5F0(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A7A0(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007A9D0(u8 *text, u8 *numbers, s32 count, u8 *letters, s32 letterCount);
void func_8007AA9C(char *text, u8 *numbers, s32 count, char *letters);
s32 func_8007AB0C(s32 arg0, s32 arg1);
void func_8007ABBC(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007B004(void);
s32 func_8007B0D4(s32 arg0);
void func_8007B17C(s32 what);
void func_8007B3F4(void);
void func_8007B460(s32 player);
void func_8007B854(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007BCF4(s32 what);
void func_8007BF88(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007BFAC(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007C088(void);
void func_8007C0F8(s32 player);
void func_8007C6EC(s32 what);
void func_8007C80C(s32 what, s32 x, s32 y, s32 arg3, s32 item);
s32 func_8007C93C(s32 arg0, s32 arg1);
void func_8007CA30(UnkStruct_800A35F8 *menu);
s32 func_8007CACC(s32 arg0, s32 arg1);
void func_8007CE04(s32 picture, s32 y, s32 value, s32 max);
void func_8007CFA0(s32 what);
void func_8007D138(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007D150(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007D18C(void);
void func_8007D27C(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007D2DC(s32 all);
u8 func_8007D39C(UnkStruct_8009C0A8 *choice, u8 id);
void func_8007D408(void);
void func_8007D7CC(UnkStruct_8009C030 *entry, s32 x, s32 y, s32 current, s32 row, s32 large);
void func_8007DD08(s32 what);
void func_8007E1A4(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007E3EC(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007E67C(s32 what);
void func_8007E7A8(void);
void func_8007E8D8(u8 *numbers, u8 unk8C, u8 unk90, u8 unk94, u8 arg4, u8 level, u8 played0, u8 played1, u8 played2, u8 played3,
                   u8 arg10, u8 arg11, u8 played4, u8 arg13);
u8 func_8007EA78(void);
void func_8007F02C(void);
void func_8007F128(s32 x, s32 y, s32 colour, s32 font, s32 alignX, s32 alignY);
void func_8007F1F8(s32 what, s32 x, s32 y, s32 arg3, s32 item);
s32 func_8007F5C8(s32 arg0);
void func_8007F5D0(void);
void func_8007F618(void);
void func_8007F648(s32 what, s32 x, s32 y, s32 arg3, s32 item);
void func_8007F678(void);
void func_8007F688(u8 *data, u32 size, s32 *sum, s32 *hash);
void func_8007F6E0(void);
s32 func_8007F750(void);
s32 func_8007F824(u8 *data, u32 size, s32 sum, s32 hash, s32 clear);
void func_8007F8FC(void);
void func_8007F93C(void);
s32 func_8007FB04(void);
void func_80080010(void);
void func_80080038(s32 what);
void func_80080984(UnkStruct_80080A5C *options, u8 arg1);
void func_80080A5C(UnkStruct_80080A5C *options);
void func_80080AD4(void);
void func_80080B70(void);
void func_80081204(void);
void func_8008125C(s32 what, s32 x, s32 y, s32 colour, s32 item);
void func_80082020(void);
void func_8008204C(void);
void func_80082154(s32 what, s32 x, s32 y, s32 colour, s32 item);
void func_800821EC(UnkStruct_800A35F8 *menu);
void func_8008227C(void);
s32 func_8008228C(s32 player);
void func_800822CC(char *title);
void func_800826A0(void);
POLY_FT4 *func_80082AB0(s32 id, s32 x, s32 y, s32 w, s32 h, s32 depth, s32 shade, s8 alignX, s8 alignY);
POLY_FT4 *func_80082B0C(s32 id, s32 x, s32 y, s32 w, s32 h, s32 depth, s32 r, s32 g, s32 b, s8 alignX, s8 alignY);
s32 func_80082D30(s32 *time, s32 mask);
void func_80082DDC(char *movie, s32 size);
void func_80082EF0(s32 x, s32 y, s32 w, s32 h, s32 depth, s32 r, s32 g, s32 b);
void func_80082FA4(s32 x, s32 y, s32 w, s32 h, s32 depth, s32 r, s32 g, s32 b, s32 code);
void func_80083060(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s32 depth, s32 r, s32 g, s32 b, s32 code);

/* .sbss and .bss */

static s32 D_8009F870;
static s8 D_8009F874;
static s8 D_8009F875;
static u8 D_8009F876;
static char *D_8009F878;
static s16 D_8009F87C;
static s8 D_8009F87E;
static s8 D_8009F87F;
static s8 D_8009F880;
static s8 D_8009F881;
static s8 D_8009F882;
static s8 *D_8009F884;
static s8 D_8009F888;
static s8 D_8009F889;
static s32 D_8009F890[2];
static s32 D_8009F898[2];
static s32 D_8009F8A0[2];
static s32 D_8009F8A8[2];
static s32 D_8009F8B0[2];
static s32 D_8009F8B8;
static s8 D_8009F8BC;
static u8 D_8009F8BD;
static u8 D_8009F8BE;
static s8 D_8009F8C0[2];
static char *D_8009F8C4;
static s32 D_8009F8C8;
static u8 D_8009F8CC;
static s32 D_8009F8D0[2];
static u8 D_8009F8D8[2];
static s32 D_8009F8E0[2];
static s32 D_8009F8E8;
static s32 D_8009F8F0[2];
static s32 D_8009F8F8[2];
static s8 D_8009F900[2];
static u8 D_8009F902[2];
static s8 D_8009F904;
static s32 D_8009F908;
static s32 D_8009F90C;
static s32 D_8009F910;
static s32 D_8009F914;
static s32 D_8009F918;
static UnkStruct_800AACC8 *D_8009F91C;
static s32 D_8009F920;
static s8 D_8009F924[2];
static s8 D_8009F926[2];
static s8 D_8009F928[2];
static u16 D_8009F92A;
static UnkStruct_8009F92C *D_8009F92C;
static UnkStruct_800A3578 D_800A3578[2];
/* the players' buttons (func_800780DC sets their bits) */
static UnkStruct_8005780C D_800A3588[2];
static UnkStruct_8005780C D_800A3598[2];
static UnkStruct_8005780C D_800A35A8[2];
static UnkStruct_8005780C D_800A35B8[2];
static UnkStruct_8005780C D_800A35C8[2];
static UnkStruct_8005780C D_800A35D8[2];
static UnkStruct_8005780C D_800A35E8[2];
static UnkStruct_800A35F8 D_800A35F8;
static UnkStruct_800A35F8 D_800A3628;
static UnkStruct_800A35F8 D_800A3658;
static UnkStruct_800A35F8 D_800A3688;
static UnkStruct_800A35F8 D_800A36B8;
static UnkStruct_800A35F8 D_800A36E8;
static UnkStruct_800A35F8 D_800A3718;
static UnkStruct_800A35F8 D_800A3748;
static UnkStruct_800A35F8 D_800A3778;
static UnkStruct_800A35F8 D_800A37A8;
static UnkStruct_800A35F8 D_800A37D8;
static UnkStruct_800A35F8 D_800A3808;
static UnkStruct_800A35F8 D_800A3838;
static UnkStruct_800A35F8 D_800A3868;
static UnkStruct_800A35F8 D_800A3898;
static UnkStruct_800A35F8 D_800A38C8;
static UnkStruct_800A35F8 D_800A38F8;
static u8 D_800A3928[2][8];
static u8 D_800A3938[16];
static u8 D_800A3948[10];

/* .sdata, and .data */

static u8 D_8009F3C0 = 0;
static u8 D_8009F3C1 = 0;
static u8 D_8009F3C2 = 0;
static u8 D_8009F3C3 = 0;
static u8 D_8009F3C4 = 0;
char *D_8009F3D0 = "Movies\\";
char *D_8009F3D8 = "CW\\";
char *D_8009F3E0 = "PA\\";
static u8 D_8009F3E4 = 0;
u8 D_8009F3E5 = 0;
static u8 D_8009F3E6 = 0;
static u8 D_8009F3E7 = 0;
static u8 D_8009F3E8 = 0;
char *D_8009F3EC = NULL;
s8 D_8009F3F0 = 1;
static s8 D_8009F3F1 = 0;
static u8 D_8009F3F2 = 0;
u8 D_8009F3F3 = 1;
static UnkStruct_80019C38 **D_8009F3F4 = NULL;
static u8 D_8009F3F8[8] = {0, 32, 64, 96, 127, 96, 64, 32}; /* a pulse */
#if VERSION_EU
static s8 D_800A0204_eu = 0; /* the language func_800780C0 was given: 4 English, 3 French */
#endif
static char *D_8009B324[] = {
    "credits.wve",
    "intro.wve",
};
UnkStruct_8009B32C D_8009B32C[14] = {
    {2, 0, 0, {1, 2}},
    {2, 0, 1, {3, 4}},
    {2, 1, 0, {7, 8}},
    {1, 1, 1, {9, 0}},
    {2, 1, 0, {12, 8}},
    {1, 1, 1, {9, 0}},
    {2, 0, 0, {10, 11}},
    {2, 1, 1, {13, 8}},
    {2, 1, 1, {15, 16}},
    {1, 1, 1, {0, 14}},
    {2, 0, 0, {17, 18}},
    {2, 0, 0, {21, 22}},
    {2, 0, 0, {19, 20}},
#if VERSION_US
    {2, 0, 0, {19, 20}},
#else
    {2, 0, 0, {23, 24}},
#endif
};
/* A colour that pulses. */
u8 D_8009B3D4[8][3] = {
    {20, 20, 31},
    {24, 24, 31},
    {28, 28, 31},
    {31, 31, 31},
    {28, 28, 31},
    {24, 24, 31},
    {20, 20, 31},
    {16, 16, 31},
};
/* What names are made of. */
#if VERSION_EU
static u8 D_8009C180_eu[0x48] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz\xE0\xE2\xE9\xE8\xEA\xEF\xF4\xE7" "0123456789_ ";
#endif
#if VERSION_DE
static u8 D_8009B3EC[0x47] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\xC4\xD6\xDC" "abcdefghijklmnopqrstuvwxyz\xE4\xF6\xFC\xDF" "0123456789_ ";
#else
static u8 D_8009B3EC[0x40] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_ ";
#endif
UnkStruct_8009B42C D_8009B42C[23] = {
    {"feld.lsc", 0, 1},
    {"feld.lsc", 0, 1},
    {"m4a1ld.lsc", 0, 0},
    {"ovld.lsc", 0, 0},
    {"lax1ld.lsc", 0, 0},
    {"lax2ld.lsc", 0, 0},
    {"conftld.lsc", 1, 0},
    {"unld.lsc", 0, 0},
    {"m3bld.lsc", 0, 0},
    {"slimld.lsc", 1, 0},
    {"m2cld.lsc", 0, 0},
    {"hkld.lsc", 1, 0},
    {"m3ald.lsc", 0, 0},
    {"m1a1ld.lsc", 0, 0},
    {"ovmpld.lsc", 1, 0},
    {"slimpo.lsc", 1, 0},
    {"hkpo.lsc", 1, 1},
    {"ovmppo.lsc", 1, 1},
    {"conftpo.lsc", 1, 1},
    {"alang.lsc", 0, 0},
    {"alegal.lsc", 0, 0},
    {"jokeld.lsc", 1, 0},
    {"jokepo.lsc", 1, 0},
};
UnkStruct_8009B4E4 D_8009B4E4[16] = {
    {"m4a1", "brfm4a1.wve", "pom4a1.wve", 2, 0, 3360, 47, 48, 256, 148, 4, 4, 4, 0, 0, 0, 0, 1, 0},
    {"ov", "brfov.wve", "poov.wve", 3, 0, 3320, 49, 50, 223, 148, 2, 3, 3, 0, 0, 0, 0, 0, 0},
    {"lax1", "brflax.wve", "polax.wve", 4, 0, 3340, 51, 52, 189, 132, 3, 4, 4, 0, 0, 0, 0, 0, 0},
    {"conft", NULL, "poconft.wve", 6, 18, 3400, 53, 54, 257, 107, 4, 3, 3, 271, 126, 0, 0, 0, 0},
    {"un", "brfun.wve", "poun.wve", 7, 0, 3350, 55, 56, 244, 125, 3, 3, 4, 0, 0, 0, 0, 0, 0},
    {"m3b", "brfm3b.wve", "pom3b.wve", 8, 0, 3330, 57, 58, 210, 114, 2, 2, 2, 0, 0, 0, 0, 0, 0},
    {"joke", NULL, "pojoke.wve", 21, 22, 21000, 59, 60, 167, 102, 4, 3, 3, 178, 109, 0, 0, 1, 0},
    {"slim", NULL, "poslim.wve", 9, 15, 3410, 61, 62, 153, 88, 4, 3, 3, 162, 120, 0, 0, 0, 0},
    {"e3", "brfe3.wve", "poe3.wve", 10, 0, 3380, 63, 64, 252, 53, 1, 1, 1, 0, 0, 0, 0, 0, 0},
    {"m2c", "brfm2c.wve", "pom2c.wve", 10, 0, 3300, 35, 36, 233, 89, 1, 1, 1, 0, 0, 0, 0, 0, 0},
    {"hk", NULL, "pohk.wve", 11, 16, 3420, 37, 38, 207, 82, 4, 3, 3, 225, 97, 0, 0, 0, 0},
    {"m3a", "brfm3a.wve", "pom3a.wve", 12, 0, 3310, 39, 40, 175, 58, 2, 2, 1, 0, 0, 0, 0, 0, 0},
    {"", NULL, NULL, 0, 0, 0, 41, 42, 253, 53, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {"m1a1", "brfm1a1.wve", "pom1a1.wve", 13, 0, 3370, 43, 44, 222, 53, 3, 3, 3, 0, 0, 0, 0, 0, 0},
    {"", NULL, NULL, 0, 0, 0, 45, 46, 180, 53, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {"ovmp", NULL, "poovmp.wve", 14, 17, 3320, 49, 50, 223, 148, 4, 3, 3, 245, 155, 0, 0, 0, 0},
};
s8 D_8009B724[] = {9, 11, 5, 1, 13, 4, 2, 0};
s8 D_8009B72C[] = {3, 7, 10, 15, 6};
UnkStruct_8009B734 D_8009B734[4] = {
    {9, 0, 1, 0},
    {3, 1, 1, 0},
    {5, 0, 2, 0},
    {7, 1, 2, 0},
};
static s8 D_8009F458[2] = {0, 0};
static s8 D_8009F45A = 0;
static UnkStruct_8009F45C *D_8009F45C = NULL;
static UnkStruct_80019C38 *D_8009F460 = NULL;
static s32 D_8009F464 = 0;
static UnkStruct_800A35F8 *D_8009F468 = NULL;
static u8 D_8009F46C = 1;

/* The menus. */
UnkStruct_8009B744 D_8009B744[1] = {
    {NULL, func_8007F1F8, NULL, -1, 1, 0, 122, 204, 9, 2, 0, 255},
};
UnkStruct_8009B744 D_8009B760[4] = {
    {NULL, func_8007E3EC, NULL, -1, 1, 0, 158, 178, 12, 1, 100, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 0, 205, 54, 9, 2, 10010, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 0, 205, 96, 9, 2, 10020, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 0, 205, 138, 9, 2, 10030, 255},
};
UnkStruct_8009B744 D_8009B7D0[8] = {
    {NULL, func_8007E3EC, NULL, -1, 1, 0, 35, 177, 9, 1, 100, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 0, 84, 78, 9, 2, 10010, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 0, 84, 112, 9, 2, 10020, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 0, 84, 146, 9, 2, 10030, 255},
    {NULL, func_8007E3EC, NULL, -1, 1, 1, 162, 177, 9, 1, 100, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 1, 211, 78, 9, 2, 10010, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 1, 211, 112, 9, 2, 10020, 255},
    {NULL, func_8007E1A4, NULL, -1, 1, 1, 211, 146, 9, 2, 10030, 255},
};
UnkStruct_8009B744 D_8009B8B0[1] = {
    {NULL, NULL, &D_800A3658, -1, 1, 0, 122, 204, 9, 2, 0, 255},
};
UnkStruct_8009B744 D_8009B8CC[10] = {
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
    {" ", func_8008125C, NULL, -1, 1, 0, 0, 0, 12, 0, 0, 255},
};
UnkStruct_8009B744 D_8009B9E4[2] = {
    {NULL, func_80082154, NULL, -1, 1, 0, 87, 112, 12, 2, 14400, 255},
    {NULL, NULL, PREVIOUS_MENU, -1, 1, 0, 87, 122, 12, 2, 14410, 255},
};
UnkStruct_8009B744 D_8009BA1C[1] = {
    {NULL, func_8007C80C, PREVIOUS_MENU, -1, 0, 0, 160, 210, 12, 2, 0, 255},
};
UnkStruct_8009B744 D_8009BA38[6] = {
    {NULL, func_8007D138, PREVIOUS_MENU, -1, 1, 0, 160, 179, 12, 2, 4250, 255},
    {NULL, NULL, NULL, -1, 1, 0, 70, 74, 9, 2, 4010, 255},
    {NULL, NULL, NULL, -1, 1, 0, 70, 85, 9, 2, 4020, 255},
    {NULL, NULL, NULL, -1, 1, 0, 70, 97, 9, 2, 4030, 255},
    {NULL, func_8007D27C, NULL, -1, 1, 0, 160, 125, 12, 2, 4110, 255},
    {NULL, func_8007D150, &D_800A3748, -1, 1, 0, 160, 155, 12, 2, 4210, 255},
};
UnkStruct_8009B744 D_8009BAE0[3] = {
    {NULL, func_8007A5F0, NULL, -1, 1, 0, 160, 158, 12, 1, 100, 255},
    {NULL, func_8007ABBC, NULL, -1, 1, 0, 160, 88, 12, 2, 1500, 16},
    {NULL, func_8007A7A0, NULL, -1, 1, 0, 160, 115, 12, 2, 1510, 16},
};
UnkStruct_8009B744 D_8009BB34[7] = {
    {NULL, NULL, NULL, -1, 0, 0, 160, 55, 12, 2, 0, 16},
    {NULL, func_8007A5F0, NULL, -1, 1, 0, 100, 158, 12, 1, 100, 255},
    {NULL, func_8007ABBC, NULL, -1, 1, 0, 100, 81, 12, 2, 1500, 16},
    {NULL, func_8007A7A0, NULL, -1, 1, 0, 100, 115, 12, 2, 1510, 16},
    {NULL, func_8007A5F0, NULL, -1, 1, 1, 220, 158, 12, 1, 100, 255},
    {NULL, func_8007ABBC, NULL, -1, 1, 1, 220, 81, 12, 2, 1500, 16},
    {NULL, func_8007A7A0, NULL, -1, 1, 1, 220, 115, 12, 2, 1510, 16},
};
UnkStruct_8009B744 D_8009BBF8[7] = {
    {NULL, func_8007A3AC, NULL, -1, 1, 0, 160, 72, 12, 2, 1000, 255},
    {NULL, func_8007A450, NULL, -1, 1, 0, 160, 83, 12, 2, 1040, 255},
    {NULL, func_80079FE0, NULL, -1, 0, 0, 160, 94, 12, 2, 0, 255},
    {NULL, func_8007A4CC, NULL, -1, 1, 0, 160, 124, 12, 2, 1000, 255},
    {NULL, func_8007A56C, NULL, -1, 1, 0, 160, 135, 12, 2, 1050, 255},
    {NULL, func_8007A0A4, NULL, -1, 0, 0, 160, 146, 12, 2, 0, 255},
    {NULL, NULL, &D_800A36E8, -1, 1, 0, 160, 176, 12, 2, 1030, 255},
};
UnkStruct_8009B744 D_8009BCBC[3] = {
    {NULL, func_8007B854, NULL, -1, 0, 0, 87, 60, 12, 2, 16000, 16},
    {NULL, NULL, &D_800A3808, -1, 1, 0, 87, 122, 12, 2, 14400, 255},
    {NULL, NULL, PREVIOUS_MENU, -1, 1, 0, 87, 132, 12, 2, 14410, 255},
};
/* de's texts of the missions' menus are 2 lower, and their unk15 is 2;
   eu's func_80078B78_eu does the same to them for French. */
#if VERSION_DE
#define TEXT_DROP 2
#define TEXT_UNK15 2
#else
#define TEXT_DROP 0
#define TEXT_UNK15 1
#endif
UnkStruct_8009B744 D_8009BD10[6] = {
    {NULL, func_8007B854, NULL, -1, 1, 0, 87, 60 + TEXT_DROP, 12, TEXT_UNK15, 3000, 255},
    {NULL, NULL, &D_800A3778, -1, 1, 0, 87, 86 + TEXT_DROP, 12, TEXT_UNK15, 3010, 255},
    {NULL, func_8007BFAC, NULL, -1, 1, 0, 87, 102 + TEXT_DROP, 12, TEXT_UNK15, 3430, 255},
    {NULL, NULL, &D_800A36B8, -1, 1, 0, 87, 128 + TEXT_DROP, 12, TEXT_UNK15, 3020, 255},
    {NULL, NULL, &D_800A35F8, -1, 1, 0, 87, 144 + TEXT_DROP, 12, TEXT_UNK15, 3025, 255},
    {NULL, func_8007F648, NULL, -1, 1, 0, 87, 160 + TEXT_DROP, 12, TEXT_UNK15, 3030, 255},
};
UnkStruct_8009B744 D_8009BDB8[4] = {
    {NULL, func_8007B854, NULL, -1, 1, 0, 87, 63 + TEXT_DROP, 12, TEXT_UNK15, 3000, 255},
    {NULL, NULL, &D_800A3778, -1, 1, 0, 87, 98 + TEXT_DROP, 12, TEXT_UNK15, 3010, 255},
    {NULL, func_8007BF88, NULL, -1, 1, 0, 87, 123 + TEXT_DROP, 12, TEXT_UNK15, 3430, 255},
    {NULL, func_8007F648, NULL, -1, 1, 0, 87, 158 + TEXT_DROP, 12, TEXT_UNK15, 3030, 255},
};
UnkStruct_8009B744 D_8009BE28[6] = {
    {NULL, func_8007B854, NULL, -1, 1, 0, 87, 60 + TEXT_DROP, 12, TEXT_UNK15, 3000, 255},
    {NULL, NULL, &D_800A3778, -1, 1, 0, 87, 86 + TEXT_DROP, 12, TEXT_UNK15, 3010, 255},
    {NULL, func_8007BF88, NULL, -1, 1, 0, 87, 102 + TEXT_DROP, 12, TEXT_UNK15, 3430, 255},
    {NULL, NULL, &D_800A36B8, -1, 1, 0, 87, 128 + TEXT_DROP, 12, TEXT_UNK15, 3020, 255},
    {NULL, NULL, &D_800A35F8, -1, 1, 0, 87, 144 + TEXT_DROP, 12, TEXT_UNK15, 3025, 255},
    {NULL, func_8007F648, NULL, -1, 1, 0, 87, 160 + TEXT_DROP, 12, TEXT_UNK15, 3030, 255},
};
UnkStruct_8009B744 D_8009BED0[1] = {
    {NULL, func_80077944, NULL, -1, 0, 0, 0, 0, 0, 0, 0, 255},
};
u16 D_8009BEEC[] = {1600, 1610, 1620, 1630};
UnkStruct_8009BEF4 D_8009BEF4[14] = {
    {-37, -30, -21, -18, 0, 0, 0, 0x1000000},
    {-37, -20, -25, -14, 0, 0, 0, 0x4000000},
    {-37, -10, -24, -2, -12, 11, 0, 0x100000},
    {-37, 0, -30, 3, -15, 14, 0, 0x800000},
    {-37, 10, -24, 6, -12, 17, 0, 0x400000},
    {-37, 20, -19, 3, -8, 14, 0, 0x200000},
    {-37, 30, -6, 7, -4, 2, 1, 0x10000},
    {36, -30, 21, -18, 0, 0, 0, 0x2000000},
    {36, -20, 25, -14, 0, 0, 0, 0x8000000},
    {36, -10, 23, -3, 0, 0, 0, 0x10000000},
    {36, 0, 30, 2, 0, 0, 0, 0x20000000},
    {36, 10, 24, 7, 0, 0, 0, 0x40000000},
    {36, 20, 16, 2, 0, 0, 0, -0x80000000},
    {36, 30, 5, 7, 5, 2, 1, 0x80000},
};
u16 D_8009BF9C[14][2] = {
    {4600, 4800},
    {4620, 4810},
    {4610, 4610},
    {4630, 4630},
    {4670, 4670},
    {4660, 4660},
    {4650, 4650},
    {4640, 4820},
    {4690, 4690},
    {4680, 4680},
    {4700, 4700},
    {4710, 4710},
    {4720, 4720},
    {4730, 4730},
};
u8 D_8009BFD4[4][14] = {
    {10, 9, 0, 2, 1, 3, 12, 11, 8, 7, 6, 5, 4, 13},
    {9, 10, 0, 2, 1, 3, 12, 8, 11, 7, 6, 5, 4, 13},
    {10, 9, 0, 2, 1, 3, 12, 11, 8, 5, 4, 7, 6, 13},
    {9, 10, 0, 2, 1, 3, 12, 8, 11, 5, 4, 7, 6, 13},
};
u16 D_8009C00C[] = {4760, 4740, 4755, 4770};
u16 D_8009C014[] = {4760};
UnkStruct_8009C018 D_8009C018[2] = {
    {4840, D_8009C00C, 4},
    {4830, D_8009C014, 1},
};
UnkStruct_8009C030 D_8009C030[5] = {
    {5, 77, 76, 10220},
    {0, 66, 65, 10100},
    {2, 5, 4, 10130},
    {1, 34, 33, 10200},
    {3, 3, 2, 10210},
};
UnkStruct_8009C030 D_8009C050[5] = {
    {21, 32, 31, 10320},
    {16, 17, 16, 10110},
    {18, 1, 0, 10120},
    {19, 19, 18, 10300},
    {20, 7, 6, 10310},
};
UnkStruct_8009C030 D_8009C070[5] = {
    {36, 13, 12, 10420},
    {32, 68, 67, 10140},
    {34, 82, 81, 10400},
    {33, 71, 70, 10410},
    {35, 80, 79, 10150},
};
UnkStruct_8009C030 D_8009C090[4] = {
    {36, 13, 12, 10420},
    {32, 68, 67, 10140},
    {34, 82, 81, 10400},
    {35, 80, 79, 10150},
};
UnkStruct_8009C0A8 D_8009C0A8[3] = {
    {D_8009C030, D_8009F924, 5, 0, 0, 10010, 14, 28, 87, 0, 111},
    {D_8009C050, D_8009F926, 5, 0, 0, 10020, 15, 29, 103, 57, 95},
    {D_8009C070, D_8009F928, 5, 0, 0, 10030, 78, 30, 93, 68, 93},
};
UnkStruct_8009C0E4 D_8009C0E4[28] = {
    {11000, 35, 52, 1},
    {11010, 119, 52, 1},
    {11020, 283, 52, 2},
    {11030, 35, 60, 1},
    {11030, 283, 60, 2},
    {11040, 35, 73, 1},
    {11070, 140, 73, 1},
    {11050, 283, 73, 2},
    {11060, 35, 81, 1},
    {11040, 35, 94, 1},
    {11080, 140, 94, 1},
    {11050, 283, 94, 2},
    {11060, 35, 102, 1},
    {11062, 35, 115, 1},
    {11090, 140, 115, 1},
    {11064, 283, 115, 2},
    {11062, 35, 127, 1},
    {11100, 140, 127, 1},
    {11064, 283, 127, 2},
    {11066, 35, 140, 1},
    {11110, 140, 140, 1},
    {11066, 283, 140, 2},
    {11120, 140, 153, 1},
    {11050, 283, 153, 2},
    {11130, 140, 166, 1},
    {11050, 283, 166, 2},
    {11068, 35, 179, 1},
    {11140, 140, 179, 1},
};
UnkStruct_8009C18C D_8009C18C[5] = {
    {27, 121, 74},
    {26, 121, 92},
    {24, 121, 112},
    {25, 121, 125},
    {69, 122, 177},
};
u8 D_8009C1AC[] = {'S', 'T', 'C', 'F', 'G', 'M', 'B', 'H', 'R', 'J', 'D', 'K', 'L', 'N', 'Q', 'P'};
u8 D_8009C1BC[] = {'E', 'I', 'A', 'R', 'U', 'Y', 'O', 'L'};
u16 D_8009C1C4[] = {14500, 14510, 14520, 14530};
/* end of declarations */

void func_800776B8(void) {
    D_8009F880 = 0;
    D_8009F881 = 0;
    D_8009F889 = 0;
    if (D_8009F3C0 != 0) {
        D_8009F882 = 7;
        D_8009F458[0] = 8;
        D_8009F3F1 = 8;
    } else {
        D_8009F882 = 0;
    }
    D_8009F884 = D_8009B724;
    D_8009F888 = 8;
}

void func_80077708(void) {
    D_8009F880 = 0;
    D_8009F881 = 0;
    D_8009F889 = 1;
    if (D_8009F3C0 != 0) {
        D_8009B4E4[D_8009B72C[0]].unk1F = 10;
        D_8009B4E4[D_8009B72C[1]].unk1F = 10;
        D_8009B4E4[D_8009B72C[2]].unk1F = 10;
        D_8009B4E4[D_8009B72C[3]].unk1F = 10;
        D_8009B4E4[D_8009B72C[0]].unk20 = 10;
        D_8009B4E4[D_8009B72C[1]].unk20 = 10;
        D_8009B4E4[D_8009B72C[2]].unk20 = 10;
        D_8009B4E4[D_8009B72C[3]].unk20 = 10;
        D_8009B4E4[D_8009B72C[4]].unk1F = 10;
        D_8009B4E4[D_8009B72C[4]].unk20 = 10;
        func_80077FFC();
    }
    D_8009F884 = D_8009B72C;
    D_8009F882 = D_8009F3C2 + 3;
    D_8009F888 = D_8009F3C2 + 4;
}

void func_80077884(UnkStruct_800A35F8 *menu, UnkStruct_8009B744 *items, s8 count) {
    menu->unk3 = -1;
    menu->unk6 = 100;
    menu->unkA = 160;
    menu->unk2 = count;
    menu->unk0[0] = 0;
    menu->unk0[1] = 0;
    menu->unkC = NULL;
    menu->unk10 = NULL;
    menu->unk14 = NULL;
    menu->unk1C = NULL;
    menu->unk5 = 0;
    menu->unk4 = 0;
    menu->unk24 = NULL;
    menu->unk18 = NULL;
    menu->unk20 = NULL;
    menu->unk28 = items;
    menu->unk8 = 0;
    menu->unk9 = 0;
    menu->unkB = 110;
}

void func_800778E4(s32 what) {
    if (what == 0) {
        D_8009F870 = D_8009FA2C + 9000;
        if (D_8009F8E8 < D_8009FA2C) {
            func_80078650(&D_800A3808, 0);
            D_8009F46C = 1;
            func_800788B4();
        }
    }
}

void func_80077944(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3 && D_8009F46C != 0) {
        D_8009F8E8 = D_8009FA2C + 1;
        func_800778E4(0);
    }
}

void func_80077990(void) {
    char *text;
    u8 failed;

    D_8009F8E8 = D_8009FA2C + 1500;
    if (D_8009F3E4 == 0) {
        failed = 0;
        text = func_80089914(200);
        if (text != NULL && strlen(text) < 9) {
            strcpy(D_800A6FE0[0], text);
        } else {
            strcpy(D_800A6FE0[0], "Play 1");
            failed = 1;
        }
        text = func_80089914(210);
        if (text != NULL && strlen(text) < 9) {
            strcpy(D_800A6FE0[1], text);
        } else {
            strcpy(D_800A6FE0[1], "Play 2");
            failed = 1;
        }
        if (failed == 0) {
            D_8009F3E4 = 1;
        }
    }
}

/* func_8007FACC as a menu's function: it takes no argument, and WebAssembly
   traps on a call with another number of them. */
#ifdef TARGET_PC
static void func_8007FACC_menu(UnkStruct_800A35F8 *menu) {
    func_8007FACC();
}
#define FUNC_8007FACC func_8007FACC_menu
#else
#define FUNC_8007FACC (void (*)(UnkStruct_800A35F8 *)) func_8007FACC
#endif

void func_80077AD4(s32 language) {
    func_80077884(&D_800A38F8, D_8009BED0, 1);
    D_800A38F8.unk6 = 0;
#if VERSION_US
    D_800A38F8.unk3 = 0;
#elif VERSION_EU
    if (D_800A0188_eu == 4) {
        D_800A38F8.unk3 = 0;
    } else {
        D_800A38F8.unk3 = 12;
    }
#else
    D_800A38F8.unk3 = 10;
#endif
    D_800A38F8.unk9 = 1;
    D_800A38F8.unk18 = func_800778E4;
    D_800A38F8.unk10 = func_80077990;
    D_800A38F8.unk4 = 1;
    D_8009F874 = -1;
    D_8009F875 = D_800A38F8.unk3;
    D_8009F876 = 1;

    func_80077884(&D_800A3808, D_8009BBF8, 7);
    D_800A3808.unkC = func_8007A2C4;
    D_800A3808.unk6 = 0;
    D_800A3808.unk3 = 1;
    D_800A3808.unk8 = 1;
    D_800A3808.unk10 = func_80079F54;

    func_80077884(&D_800A37A8, D_8009BAE0, 3);
    D_800A37A8.unk6 = 0;
    D_800A37A8.unk3 = 1;
    D_800A37A8.unk8 = 1;
    D_800A37A8.unk18 = func_8007B17C;
    D_800A37A8.unk5 = 1;
    D_800A37A8.unk1C = func_8007B0D4;
    D_800A37A8.unk10 = func_8007B004;
    D_800A37A8.unkC = func_8007AB0C;

    func_80077884(&D_800A37D8, D_8009BB34, 7);
    D_800A37D8.unk6 = 0;
    D_800A37D8.unk3 = 3;
    D_800A37D8.unk8 = 1;
    D_800A37D8.unk18 = func_8007B17C;
    D_800A37D8.unk5 = 2;
    D_800A37D8.unk1C = func_8007B0D4;
    D_800A37D8.unk10 = func_8007B004;
    D_800A37D8.unkC = func_8007AB0C;

    func_80077884(&D_800A3868, D_8009BD10, 6);
    D_800A3868.unk6 = 0;
    D_800A3868.unk3 = 1;
    D_800A3868.unk8 = 1;
    D_800A3868.unk18 = func_8007BCF4;
    D_800A3868.unk10 = func_8007B3F4;
    D_800A3868.unk5 = 1;
    D_800A3868.unk20 = func_8007F618;

    func_80077884(&D_800A3898, D_8009BDB8, 4);
    D_800A3898.unk6 = 0;
    D_800A3898.unk3 = 1;
    D_800A3898.unk8 = 1;
    D_800A3898.unk18 = func_8007BCF4;
    D_800A3898.unk10 = func_8007B3F4;
    D_800A3898.unk20 = func_8007F618;

    func_80077884(&D_800A38C8, D_8009BE28, 6);
    D_800A38C8.unk6 = 0;
    D_800A38C8.unk3 = 1;
    D_800A38C8.unk8 = 1;
    D_800A38C8.unk18 = func_8007BCF4;
    D_800A38C8.unk10 = func_8007B3F4;
    D_800A38C8.unk20 = func_8007F618;
    D_800A38C8.unk5 = 1;

    func_80077884(&D_800A3748, D_8009BA1C, 1);
    D_800A3748.unk10 = func_8007C088;
    D_800A3748.unk18 = func_8007C6EC;
    D_800A3748.unk6 = 0;
    D_800A3748.unk3 = 1;
    D_800A3748.unk8 = 1;
    D_800A3748.unkC = func_8007C93C;

    func_80077884(&D_800A3778, D_8009BA38, 6);
    D_800A3778.unk10 = func_8007D18C;
    D_800A3778.unk18 = func_8007CFA0;
    D_800A3778.unkC = func_8007CACC;
    D_800A3778.unk6 = 0;
    D_800A3778.unk3 = 1;
    D_800A3778.unk8 = 2;
    D_800A3778.unk14 = func_8007CA30;

    func_80077884(&D_800A3628, D_8009B760, 4);
    D_800A3628.unk6 = 0;
    D_800A3628.unk3 = 2;
    D_800A3628.unk8 = 1;
    D_800A3628.unk18 = func_8007DD08;
    D_800A3628.unk10 = func_8007D408;
    D_800A3628.unk5 = 1;

    func_80077884(&D_800A3658, D_8009B7D0, 8);
    D_800A3658.unk6 = 0;
    D_800A3658.unk3 = 4;
    D_800A3658.unk8 = 2;
    D_800A3658.unk18 = func_8007DD08;
    D_800A3658.unk10 = func_8007D408;
    D_800A3658.unk5 = 2;

    func_80077884(&D_800A3688, D_8009B8B0, 1);
    D_800A3688.unk3 = 5;
    D_800A3688.unk6 = 0;
    D_800A3688.unk8 = 1;
    D_800A3688.unk18 = func_8007E67C;

    func_80077884(&D_800A35F8, D_8009B744, 1);
    D_800A35F8.unk10 = func_8007E7A8;
    D_800A35F8.unk6 = 0;
    D_800A35F8.unk3 = 1;
    D_800A35F8.unk8 = 1;
    D_800A35F8.unk1C = func_8007F5C8;

    func_80077884(&D_800A3838, D_8009BCBC, 3);
    D_800A3838.unk6 = 0;
    D_800A3838.unk3 = 1;
    D_800A3838.unk8 = 1;
    D_800A3838.unk10 = func_8007F678;

    func_80077884(&D_800A36E8, D_8009B8CC, 10);
    D_800A36E8.unk10 = func_8007F8FC;
    D_800A36E8.unk14 = FUNC_8007FACC;
    D_800A36E8.unk18 = func_80080038;
    D_800A36E8.unk6 = 0;
    D_800A36E8.unkA = 87;
    D_800A36E8.unkB = 53;

    func_80077884(&D_800A36B8, D_8009B8CC, 10);
    D_800A36B8.unk10 = func_8007F93C;
    D_800A36B8.unk14 = FUNC_8007FACC;
    D_800A36B8.unk18 = func_80080038;
    D_800A36B8.unk6 = 0;
    D_800A36B8.unkA = 87;
    D_800A36B8.unkB = 53;
    D_800A36B8.unk1C = func_8008228C;
    D_800A36B8.unkC = func_8007AB0C;

    func_80077884(&D_800A3718, D_8009B9E4, 2);
    D_800A3718.unk14 = func_800821EC;
    D_800A3718.unk18 = func_80080038;
    D_800A3718.unk6 = 0;

    D_8009F468 = NULL;
    D_8009F8BD = 1;
    D_8009F8BE = 1;
    D_8009F8C0[0] = 0;
    D_8009F8C0[1] = 0;
    D_8009F8C4 = NULL;
    D_8009F8C8 = -1;
    D_8009F8BC = -1;
    func_800782EC();
    D_8009F870 = D_8009FA2C + 9000;
}

void func_80077FFC(void) {
    if (D_8009B4E4[D_8009B72C[0]].unk1F == 10 && D_8009B4E4[D_8009B72C[1]].unk1F == D_8009B4E4[D_8009B72C[0]].unk1F &&
        D_8009B4E4[D_8009B72C[2]].unk1F == D_8009B4E4[D_8009B72C[1]].unk1F &&
        D_8009B4E4[D_8009B72C[3]].unk1F == D_8009B4E4[D_8009B72C[2]].unk1F) {
        D_8009F3C2 = 1;
    } else {
        D_8009F3C2 = 0;
    }
}

#if VERSION_EU
static u8 D_800A028B_eu = 0; /* 1 once func_80078B78_eu has moved the texts */

/* Moves the missions' menus' texts 2 down for the smaller letters French
   has them in, as de's tables have them. */
void func_80078B78_eu(void) {
    u32 i;

    if (D_800A028B_eu == 0) {
        if (D_800A0188_eu == 3) {
            for (i = 0; i < 6; i++) {
                D_8009BD10[i].unk12 += 2;
                D_8009BD10[i].unk15 = 2;
            }
            for (i = 0; i < 4; i++) {
                D_8009BDB8[i].unk12 += 2;
                D_8009BDB8[i].unk15 = 2;
            }
            for (i = 0; i < 6; i++) {
                D_8009BE28[i].unk12 += 2;
                D_8009BE28[i].unk15 = 2;
            }
        }
        D_800A028B_eu = 1;
    }
}
#endif

/* The letters names are made of: eu's are the language's. */
void func_800780C0(s32 language) {
#if VERSION_EU
    if (language == 4) {
        D_8009F878 = D_8009B3EC;
        D_800A0204_eu = 4;
        D_8009F87C = sizeof(D_8009B3EC);
    } else {
        D_800A0204_eu = 3;
        D_8009F878 = D_8009C180_eu;
        D_8009F87C = sizeof(D_8009C180_eu);
    }
#else
    D_8009F878 = D_8009B3EC;
    D_8009F87C = sizeof(D_8009B3EC);
#endif
}

void func_800780DC(void) {
    u32 i;

    D_8009FAC4 = 0;
    D_8009F3F0 = 1;
    D_8009F3EC = NULL;
#if VERSION_EU
    func_80078B78_eu();
#endif
    func_80077FFC();
    D_8009F3F4 = ALLOC_POINTERS(30, UnkStruct_80019C38, 2);
    func_8001E4C0(D_8009F3F4, 0, 30 * sizeof(*D_8009F3F4));
    func_800898C8();
    for (i = 0; i < 2; i++) {
        D_800A35E8[i].unk4 = D_800A3588[i].unk4 = D_800A3598[i].unk4 = D_800A35A8[i].unk4 = D_800A35B8[i].unk4 =
            D_800A35C8[i].unk4 = D_800A35D8[i].unk4 = 2;
        D_800A35E8[i].unk0 = 0x80000;
        D_800A3588[i].unk0 = 0x100000;
        D_800A3598[i].unk0 = 0x400000;
        D_800A35A8[i].unk0 = 0x800000;
        D_800A35B8[i].unk0 = 0x200000;
        D_800A35C8[i].unk0 = 0x40000000;
        D_800A35D8[i].unk0 = 0x10000000;
    }
    func_8007F9CC();
    func_80077AD4(1);
    D_8009F8B0[0] = 0;
    D_8009F8B0[1] = 0;
    D_8009FA84 = 0;
}

void func_80078210(void) {
    func_8007A168();
    if (D_8009FA94->unkC == 1) {
        if (D_8009FA94->unk5C == 1) {
            func_80078650(&D_800A38C8, 0);
        } else {
            func_80078650(&D_800A3868, 0);
            D_800A3868.unk5 = 1;
        }
        D_800A3778.unk5 = 1;
    } else {
        D_8009F8E0[0] = 0;
        D_8009F8E0[1] = 0;
        D_800A3778.unk5 = 0;
        if (D_8009FA94->unk5C == 1) {
            func_80078650(&D_800A3898, 0);
        } else {
            func_80078650(&D_800A3868, 0);
            D_800A3868.unk5 = 0;
        }
    }
}

void func_800782EC(void) {
    u32 i;
    s8 played;

    D_8009F464 = 4;
    D_8009F870 = D_8009FA2C + 9000;
    switch (D_8009F45A) {
    case 1:
        if (D_8009F9A8 == 0 && D_8009F880 == D_8009F458[D_8009F889] && D_8009F880 < D_8009F888) {
            D_8009F458[D_8009F889]++;
            if (D_8009F458[D_8009F889] < D_8009F888) {
                D_8009F880++;
                D_8009F882++;
            }
        }
        if (D_8009F3F1 != D_8009F458[0]) {
            D_8009FA10 = 1;
        }
        func_80078210();
        break;
    case 2:
        if (D_8009FA94->unkC == 1) {
            played = D_8009FA94->unk4C;
            played = played < 0 ? 0 : played > 10 ? 10 : played;
            if (played > D_8009B4E4[D_8009F884[D_8009F880]].unk1F) {
                D_8009B4E4[D_8009F884[D_8009F880]].unk1F = played;
            }
        }
        for (i = 0; i < D_8009F3C2 + 4; i++) {
            if (D_8009B4E4[D_8009F884[i]].unk1F > D_8009B4E4[D_8009F884[i]].unk20) {
                D_8009FA10 = 1;
                break;
            }
        }
        func_80078210();
        break;
    case 3:
        func_8001EC04(0, D_8009F8D8[0]);
        func_8001EC04(1, D_8009F8D8[1]);
    default:
        func_80078650(&D_800A38F8, 0);
        break;
    }
}

void func_8007852C(void) {
    u32 i;

    if (D_8009F464 != 0) {
        func_800898E8();
        func_8007FACC();
        func_8007FA48();
        if (D_8009F460 != NULL) {
            func_800181D4(D_8009F460);
            D_8009F460 = NULL;
            D_8009F45C = NULL;
        }
        D_8009F464 = 0;
        if (D_8009F3F4 != NULL) {
            for (i = 0; i < 30; i++) {
                if (D_8009F3F4[i] != NULL) {
                    func_800181D4(D_8009F3F4[i]);
                    D_8009F3F4[i] = NULL;
                }
            }
            func_800181D4(D_8009F3F4);
            D_8009F3F4 = NULL;
        }
    }
}

void func_800785F8(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        D_8009F890[i] = 0;
        D_8009F898[i] = 0;
        D_8009F8A0[i] = 0;
        D_8009F8A8[i] = 0;
    }
}

void func_80078650(UnkStruct_800A35F8 *menu, s32 from) {
    if (from != 0) {
        menu->unk24 = D_8009F468;
    }
    D_8009F468 = menu;
    if (from != 0) {
        func_800788B4();
    }
    D_8009F8C0[0] = 0;
    D_8009F8C0[1] = 0;
    func_800785F8();
    D_8009F8CC = 0;
    if (D_8009F468->unk10 != NULL) {
        D_8009F468->unk10();
    }
    func_800787D8(0, 1, 0);
    if (D_8009F468->unk5 == 2 || D_8009F468->unk5 == 3) {
        func_800787D8(0, 1, 1);
    }
    if (D_8009F468->unk10 == func_8007B3F4) {
        D_8009F468->unk10();
    }
    if (D_8009F468->unk3 != -1) {
        D_8009F875 = D_8009F468->unk3;
        D_8009F876 = D_8009F468->unk4;
    }
}

s32 func_80078740(void) {
    s32 left;

    left = 0;
    if (D_8009F468->unk24 != NULL) {
        if (D_8009F468->unk14 != NULL) {
            D_8009F468->unk14(D_8009F468);
        }
        D_8009F468 = D_8009F468->unk24;
        D_8009F8C0[0] = 0;
        D_8009F8C0[1] = 0;
        func_800785F8();
        D_8009F8CC = 0;
        func_800788B4();
        if (D_8009F468->unk3 != -1) {
            D_8009F875 = D_8009F468->unk3;
            D_8009F876 = D_8009F468->unk4;
        }
        left = 1;
    }
    return left;
}

void func_800787D8(s8 item, s8 step, s8 cursor) {
    s8 tries;

#ifdef TARGET_PC
    /* (a card to format found before the menus are set up (func_80080B08),
       which opens D_800A3718 without its items: the original reads the first
       at address 0, and sets the cursor to 0, which it is) */
    if (D_8009F468 != NULL && D_8009F468->unk28 == NULL) {
        return;
    }
#endif
    tries = 0;
    if (D_8009F468 != NULL) {
        for (;;) {
            if (item >= D_8009F468->unk2) {
                item = 0;
            }
            if (item < 0) {
                item = D_8009F468->unk2 - 1;
            }
            if (D_8009F468->unk28[item].unkF == cursor && D_8009F468->unk28[item].unkE != 0) {
                D_8009F468->unk0[D_8009F468->unk28[item].unkF] = item;
                break;
            }
            if (step == 0 || tries > D_8009F468->unk2) {
                break;
            }
            tries++;
            if (step > 0) {
                item++;
            } else {
                item--;
            }
        }
    }
}

void func_800788B4(void) {
    if (D_8009F8BC != D_8009F468->unk8) {
        func_80048E28(D_8009F8BC = D_8009F468->unk8);
    }
}

/* Draws a text, or the one of a number: each line of it from x (alignX 1),
   up to it (2) or around it (4), and the lines from y (alignY 8), up to it
   (0x10) or each around its own (0x20). */
void func_800788F0(char *text, s32 x, s32 y, s32 colour, s32 id, s32 alignX, s32 alignY, s32 font) {
    s32 width;
    s32 height;
    s32 lineCount;
    s32 line;
    s32 lineX;
    s32 lineY;
    s32 oldFont;
    char *end;

    lineCount = 0;
    line = 1;
    oldFont = -1;
    if (text == NULL && id != 0) {
        text = func_80089914(id);
    }
    if (text != NULL) {
        if (D_8009F8BC != font) {
            oldFont = D_8009F8BC;
            func_80048E28(font);
        }
        if (alignY == 0x10) {
            end = text;
            while (end != NULL) {
                lineCount++;
                end = strchr(end + 1, '\n');
            }
        }
        while (*text != 0) {
            end = strchr(text, '\n');
            if (end != NULL) {
                *end = 0;
            }
            lineX = x;
            lineY = y;
            if (alignY == 0x10) {
                lineY = y - (lineCount - line) * func_80048E88()->unk6;
            }
            if (alignX != 1 || alignY != 8) {
                func_800492A0(text, &width, &height);
                if (alignX == 2) {
                    lineX -= width;
                } else if (alignX == 4) {
                    lineX -= width / 2;
                }
                if (alignY == 0x10) {
                    lineY -= height;
                } else if (alignY == 0x20) {
                    lineY -= height / 2;
                }
            }
            func_80049100(text, lineX, lineY, colour);
            if (end != NULL) {
                *end = '\n';
                text = end + 1;
                line++;
                y += func_80048E88()->unk6;
            } else {
                text += strlen(text);
            }
        }
        if (oldFont != -1) {
            func_80048E28(oldFont);
        }
    }
}

void func_80078B34(u16 id, s32 line, s32 place) {
    UnkStruct_800A3578 *texts;

    if (line < 2) {
        texts = &D_800A3578[line];
        switch (place) {
        case 1:
            texts->unk0[0].unk2 = 85;
            texts->unk0[0].unk0 = id;
            break;
        case 2:
            texts->unk0[1].unk2 = 235;
            texts->unk0[1].unk0 = id;
            break;
        default:
            texts->unk0[0].unk2 = 160;
            texts->unk0[0].unk0 = id;
            break;
        }
    }
}

#ifdef TARGET_PC
/* (the keys' names, for who has them: the text on the right is the second
   player's) */
#define PROMPT(side, id) prompt(side, id)
static PORT_UNCOUNTED char *prompt(s32 side, u16 id) {
    s32 player = side == 1 || (D_8009F468 != NULL && D_8009F468->unk5 == 3) ? 1 : 0;

    if (!port_controls_on(player)) {
        return NULL; /* (func_800788F0 finds it) */
    }
    return (char *) port_controls_text(player, (u8 *) func_80089914(id), PORT_TEXT_MENU);
}
#else
#define PROMPT(side, id) NULL
#endif

void func_80078B98(void) {
    s32 y;
    u32 line;
    u32 i;
    s32 font;

#if VERSION_US
    font = 2;
    y = 199;
#elif VERSION_EU
    font = D_800A0188_eu == 4 ? 2 : 0;
    y = 203;
#else
    font = 0;
    y = 203;
#endif
    for (line = 0; line < 2; line++) {
        for (i = 0; i < 2; i++) {
            if (D_800A3578[line].unk0[i].unk0 != 0) {
                if (D_800A3578[line].unk0[i].unk0 == 0x521C) {
                    func_800788F0(PROMPT(i, D_800A3578[line].unk0[i].unk0), D_800A3578[line].unk0[i].unk2, y, 12,
                                  D_800A3578[line].unk0[i].unk0, 4, 8, font);
                } else {
                    func_800788F0(PROMPT(i, D_800A3578[line].unk0[i].unk0), D_800A3578[line].unk0[i].unk2, y, 16,
                                  D_800A3578[line].unk0[i].unk0, 4, 8, font);
                }
            }
        }
        y += 11;
    }
}

s32 func_80078C88(void) {
    UnkStruct_8009B734 *demo;
    s8 picture;

    demo = NULL;
    if (D_8009F3F2 != 0) {
        demo = &D_8009B734[D_8009F3F2 - 1];
        if (D_8009F3F2 != 0) {
            D_8009F3F2++;
            if (D_8009F3F2 > 4) {
                D_8009F3F2 = 0;
            }
        }
    }
    if (demo != NULL) {
        D_8009FA94->unkC = demo->unk2;
        D_8009FA94->unk5C = demo->unk1;
        if (demo->unk1 != 0) {
            D_8009FA94->unk4C = demo->unk3;
        }
        strcpy(D_8009B300, D_8009B4E4[demo->unk0].unk0);
        picture = D_8009B4E4[demo->unk0].unkC;
        D_8009FA84 = 1;
        D_8009FA00 = 5;
        D_8009F45A = 3;
        D_8009F3F0 = picture;
        D_8009F8D8[0] = func_8001EB2C(0);
        D_8009F8D8[1] = func_8001EB2C(1);
        func_8001EC04(0, 0);
        func_8001EC04(1, 0);
        return 1;
    }
    return 0;
}

#ifdef TARGET_PC
/* Who the menu that is shown listens to (unk5), for a match online: 0
   either, 1 the first player, 2 each for their own, 3 the second; -1: none
   is shown. */
s32 port_menu_of(void) {
    return D_8009F464 == 0 || D_8009F468 == NULL ? -1 : D_8009F468->unk5;
}

/* ---- the menus with a keyboard and a mouse (port_controls.h) ----
   Where each item of the menu was drawn, for the mouse to find it; the
   zones and the levels to choose from as well. */
typedef struct MenuPlace {
    s16 x0, y0, x1, y1; /* (x1 0: not drawn) */
} MenuPlace;

#define MENU_ITEMS 16
static MenuPlace menu_places[MENU_ITEMS];
static MenuPlace menu_zones[MENU_ITEMS]; /* by D_8009F884's index */
static UnkStruct_800A35F8 *menu_placed; /* whose they are */
static s8 menu_typed[2]; /* one per player: it has typed letters since the name was opened */

static PORT_UNCOUNTED void menu_place(MenuPlace *place, s32 x0, s32 y0, s32 x1, s32 y1) {
    place->x0 = x0;
    place->y0 = y0;
    place->x1 = x1;
    place->y1 = y1;
}

/* An item with a value of its own, which left and right change. */
static s32 menu_value(UnkStruct_8009B744 *item) {
    return item->unk4 == func_8007A7A0 || item->unk4 == func_8007D27C || item->unk4 == func_8007E1A4;
}

/* the volumes: bars from x 160 */
static s32 menu_volume(UnkStruct_8009B744 *item) {
    return D_8009F468 == &D_800A3778 && item >= &D_8009BA38[1] && item <= &D_8009BA38[3];
}

static PORT_UNCOUNTED void menu_item_drawn(s32 index, UnkStruct_8009B744 *item, s32 x, s32 y) {
    char *text;
    s32 width = 0;
    s32 height = 10;
    s32 w, h;
    s32 font = D_8009F8BC;
    s32 left = x;
    char line[64];
    s32 n = 0;

    if (index >= MENU_ITEMS || (!port_controls_on(0) && !port_controls_on(1))) {
        return;
    }
    text = item->unk0 != NULL ? item->unk0 : func_80089914(item->unk16);
    menu_placed = D_8009F468;
    func_80048E28(item->unk15);
    for (; text != NULL; text++) {
        if (*text == '\n' || *text == 0) {
            line[n] = 0;
            func_800492A0((u8 *) line, &w, &h);
            width = w > width ? w : width;
            n = 0;
            if (*text == 0) {
                break;
            }
            height += func_80048E88()->unk6;
        } else if (n < (s32) sizeof(line) - 1) {
            line[n++] = *text;
        }
    }
    func_80048E28(font);
    if (item->unk4 == func_8007ABBC || item->unk4 == func_8007A7A0) {
        height = 22; /* (the name or the skill below) */
        width = width < 80 ? 80 : width;
    } else if (item->unk4 == func_8008125C) {
        width = 80;
    }
    if ((item->unk14 & 7) == 4) {
        left -= width / 2;
    } else if ((item->unk14 & 7) == 2) {
        left -= width;
    }
    if (item->unk4 == func_8007E1A4) {
        /* (func_8007DD08's boxes: the picture and its name) */
        left = D_8009F468->unk5 != 2 ? 130 : item->unkF != 0 ? 160 : 33;
        width = D_8009F468->unk5 != 2 ? 160 : 124;
        height = D_8009F468->unk5 != 2 ? 38 : 32;
    }
    if (menu_volume(item)) {
        width = 254 - left;
    }
    menu_place(&menu_places[index], left - 4, y - 1, left + width + 4, y + height);
}

static s32 menu_over(const MenuPlace *place, s32 x, s32 y) {
    return place->x1 != 0 && x >= place->x0 && x < place->x1 && y >= place->y0 && y < place->y1;
}

/* A letter into a name (`at` its place, `letters` the ones there are). */
static void menu_type(s32 player, u8 *numbers, s32 count, s32 first, s32 letter, s32 blank) {
    s32 *at = &D_8009F8F8[first];
    s32 i;

    if (letter == KEYS_ERASE) {
        if (menu_typed[player] && *at > 0 && !(*at == count - 1 && numbers[*at] != blank)) {
            --*at;
        }
        numbers[*at] = blank;
    } else {
        if (!menu_typed[player] && *at == 0) { /* (it takes the place of what was there) */
            for (i = 0; i < count; i++) {
                numbers[i] = blank;
            }
        }
        numbers[*at] = letter;
        if (*at < count - 1) {
            ++*at;
        }
    }
    menu_typed[player] = 1;
    func_80046C84(0x47, NULL);
}

static s32 menu_naming(s32 k) {
    void (*of)(s32 what, s32 x, s32 y, s32 arg3, s32 item) = D_8009F468->unk28[D_8009F468->unk0[k]].unk4;

    return D_8009F8C0[k] != 0 && (of == func_8007ABBC || of == func_8008125C);
}

static s32 menu_password(void) {
    return D_8009F468 == &D_800A35F8;
}

int port_controls_typing(int player) {
    if (D_8009F464 == 0 || D_8009F468 == NULL || D_8009F468->unk28 == NULL) {
        return 0;
    }
    return menu_password() || menu_naming(D_8009F468->unk5 >= 2 ? player : 0);
}

static void menu_keys_type(s32 player, s32 k) {
    s32 letter;
    s32 i;

    if (!menu_naming(k) && !menu_password()) {
        menu_typed[player] = 0;
    }
    while ((letter = port_controls_typed(player)) != 0) {
        if (menu_password()) {
            if (letter == KEYS_ERASE || (letter >= 'A' && letter <= 'Z')) {
                D_8009F92A = 0;
                menu_type(player, D_800A3948, 10, 0, letter == KEYS_ERASE ? letter : letter - 'A', 0);
            }
        } else if (menu_naming(k)) {
            u8 blank[1];

            func_8007A9D0((u8 *) " ", blank, 1, (u8 *) D_8009F878, D_8009F87C);
            if (letter == KEYS_ERASE) {
                menu_type(player, D_800A3928[k], 8, k, letter, blank[0]);
                continue;
            }
            for (i = 0; i < D_8009F87C; i++) {
                if ((u8) D_8009F878[i] == letter) {
                    menu_type(player, D_800A3928[k], 8, k, i, blank[0]);
                    break;
                }
            }
        }
    }
}

/* What the mouse does: the item it is over is the one, and a click chooses
   it.  The buttons it stands for. */
static u32 menu_keys_mouse(s32 player, s32 k) {
    UnkStruct_800A35F8 *menu = D_8009F468;
    UnkStruct_8009B744 *item;
    MenuPlace *place;
    s32 clicked = (port_controls_pressed(player) & KEYS_CLICK) != 0;
    s32 x, y, moved;
    s32 i;
    s32 many;

    if (!port_controls_pointer(player, &x, &y, &moved) || menu_placed != menu) {
        return 0;
    }
    if (moved) {
        D_8009F870 = D_8009FA2C + 9000; /* (no demonstration while someone is there) */
    }
    if (D_8009F8C0[k] != 0) {
        if (menu_naming(k)) {
            return clicked ? 0x40000000 : 0;
        }
        /* a zone is chosen, or a level */
        if (D_8009F8C0[k] == 2) {
            i = (y - 82) / 10;
            if ((moved || clicked) && x >= 77 && x < 97 && y >= 82 && i <= D_8009F87F && i != D_8009F87E) {
                D_8009F87E = i;
                func_80046C84(0x46, NULL);
            }
            return clicked ? 0x40000000 : 0;
        }
        for (i = D_8009F881; (moved || clicked) && i <= D_8009F882 && i < MENU_ITEMS; i++) {
            if (menu_over(&menu_zones[i], x, y)) {
                if (i != D_8009F880) {
                    D_8009F880 = i;
                    func_80046C84(0x46, NULL);
                }
                break;
            }
        }
        return clicked ? 0x40000000 : 0;
    }
    if (menu_password()) {
        return 0;
    }
    many = 0;
    for (i = 0; i < menu->unk2 && i < MENU_ITEMS; i++) {
        many += menu->unk28[i].unkF == k && menu->unk28[i].unkE != 0;
    }
    if (many <= 1) { /* (a page to read) */
        return clicked ? 0x40000000 : 0;
    }
    for (i = 0; i < menu->unk2 && i < MENU_ITEMS; i++) {
        item = &menu->unk28[i];
        place = &menu_places[i];
        if (item->unkF != k || item->unkE == 0 || !menu_over(place, x, y)) {
            continue;
        }
        if ((moved || clicked) && i != menu->unk0[k]) {
            func_800787D8(i, 0, k);
            func_80046C84(0x46, NULL);
        }
        if (i != menu->unk0[k]) {
            return 0;
        }
        if (menu_volume(item)) {
            if ((port_controls_held(player) & KEYS_CLICK) && x >= 156) {
                s32 volume = (x - 160) * 127 / 90;

                volume = volume < 0 ? 0 : volume > 127 ? 127 : volume;
                if (item == &D_8009BA38[1]) {
                    func_800451F8(volume);
                } else if (item == &D_8009BA38[2]) {
                    func_80045238(volume);
                } else {
                    func_80045294(volume);
                }
            }
            return 0;
        }
        if (!clicked) {
            return 0;
        }
        if (menu_value(item)) {
            return x < place->x0 + (place->x1 - place->x0) / 3 ? 0x800000 : 0x200000;
        }
        return 0x40000000;
    }
    /* (the zones can be clicked at once) */
    if (clicked && menu->unk28[0].unk4 == func_8007B854 && menu->unk28[0].unkE != 0) {
        for (i = D_8009F881; i <= D_8009F882 && i < MENU_ITEMS; i++) {
            if (menu_over(&menu_zones[i], x, y)) {
                func_800787D8(0, 0, k);
                D_8009F880 = i;
                return 0x40000000;
            }
        }
    }
    return 0;
}

/* A frame of the menus begins: both players' keys, into the buttons `held`. */
static PORT_UNCOUNTED void menu_keys(s32 *held) {
    s32 player;
    s32 of;

    port_controls_frame(1);
    if (D_8009F464 == 1 || D_8009F468 == NULL || D_8009F468->unk28 == NULL) {
        return;
    }
    of = D_8009F468->unk5;
    for (player = 0; player < 2; player++) {
        if (!port_controls_on(player) || (of == 1 && player != 0) || (of == 3 && player != 1)) {
            continue;
        }
        menu_keys_type(player, of >= 2 ? player : 0);
        held[player] |= menu_keys_mouse(player, of >= 2 ? player : 0);
    }
}

#endif

/* A frame of the menus: the buttons of both players, the demonstrations
   when nothing is pressed, what is chosen and what is drawn. */
void func_80078DD0(void) {
    u32 held[2];
    s8 up[2];
    s8 down[2];
    s8 left[2];
    s8 right[2];
    s8 chosen[2];
    s8 back[2];
    s32 count;
    s32 first;
    s32 step;
    s32 moved;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 height;
    s32 colour;
    s32 textX;
    s32 textY;
    s32 cursor;
    s32 x;
    s32 y;
    s32 bottom;
    s32 line;
    u8 demo;
    u8 *pulse;
    UnkStruct_800A35F8 *menu;
    UnkStruct_8009B744 *item;
    UnkStruct_8009B744 *shown;

    if (D_8009F464 == 0) {
        return;
    }
    D_8009F8B0[0] = D_8009F8D0[0];
    held[0] = D_8009F8D0[0] = func_8001EF8C(0);
    D_8009F8B0[1] = D_8009F8D0[1];
    held[1] = D_8009F8D0[1] = func_8001EF8C(1);
#ifdef TARGET_PC
    menu_keys(D_8009F8D0);
    held[0] = D_8009F8D0[0];
    held[1] = D_8009F8D0[1];
#endif
    for (i = 0; i < 2; i++) {
        if (held[i] & 0x100000) {
            if (D_8009F890[i] == 0) {
                D_8009F890[i] = D_8009FA2C;
            }
        } else {
            D_8009F890[i] = 0;
        }
        if (held[i] & 0x400000) {
            if (D_8009F898[i] == 0) {
                D_8009F898[i] = D_8009FA2C;
            }
        } else {
            D_8009F898[i] = 0;
        }
        if (held[i] & 0x800000) {
            if (D_8009F8A0[i] == 0) {
                D_8009F8A0[i] = D_8009FA2C;
            }
        } else {
            D_8009F8A0[i] = 0;
        }
        if (held[i] & 0x200000) {
            if (D_8009F8A8[i] == 0) {
                D_8009F8A8[i] = D_8009FA2C;
            }
        } else {
            D_8009F8A8[i] = 0;
        }
    }
    if (D_8009F464 != 1) {
        first = 0;
        step = 0;
        moved = 0;
        count = 0;
        if (D_8009F8CC == 0) {
            func_80077990();
            D_8009F8CC = 1;
        }
        if (D_8009F468 == &D_800A3808) {
            for (i = 0; i < 2; i++) {
                if (held[i] != D_8009F8B0[i]) {
                    D_8009F870 = D_8009FA2C + 9000;
                    break;
                }
            }
        } else {
            D_8009F870 = D_8009FA2C + 9000;
        }
        if (D_8009FA2C > D_8009F870) {
            demo = 0;
            if (D_8009F3F2 != 0) {
                demo = func_80078C88();
            }
            if (demo == 0) {
                D_8009F45A = 5;
                func_80082DDC(D_8009B324[D_8009F3F3], 0);
                func_80077AD4(0);
                D_8009F3F3++;
                if (D_8009F3F3 >= 2) {
                    D_8009F3F3 = 0;
                    D_8009F3F2 = 1;
                }
            }
        }
        for (k = 0; k < 2; k++) {
            for (i = 0; i < 2; i++) {
                D_800A3578[k].unk0[i].unk0 = 0;
            }
        }
        func_800788B4();
        if (D_8009F468->unkC != NULL) {
            D_8009F8D0[0] = D_8009F468->unkC(D_8009F8D0[0], 0);
            D_8009F8D0[1] = D_8009F468->unkC(D_8009F8D0[1], 1);
        }
        for (i = 0; i < 2; i++) {
            func_8005780C(D_8009F8D0[i], &D_800A3588[i]);
            func_8005780C(D_8009F8D0[i], &D_800A3598[i]);
            func_8005780C(D_8009F8D0[i], &D_800A35A8[i]);
            func_8005780C(D_8009F8D0[i], &D_800A35B8[i]);
            func_8005780C(D_8009F8D0[i], &D_800A35C8[i]);
            func_8005780C(D_8009F8D0[i], &D_800A35D8[i]);
            func_8005780C(D_8009F8D0[i], &D_800A35E8[i]);
            up[i] = 0;
            down[i] = 0;
            left[i] = 0;
            right[i] = 0;
            chosen[i] = 0;
            back[i] = 0;
        }
        switch (D_8009F468->unk5) {
        case 0:
            first = 0;
            count = 2;
            step = 0;
            break;
        case 1:
            first = 0;
            count = 1;
            step = 0;
            break;
        case 2:
            first = 0;
            count = 2;
            step = 1;
            break;
        case 3:
            first = 1;
            count = 2;
            step = 1;
            break;
        }
        for (i = first, j = first; i < count; i++, j += step) {
            D_8009F8B8 = i;
            if (D_800A35C8[i].unk4 == 0) {
                chosen[j] = 1;
            }
            if (D_8009F468->unk9 != 0 && D_800A35E8[i].unk4 == 0) {
                chosen[j] = 1;
            }
            if (D_800A35D8[i].unk4 == 0) {
                back[j] = 1;
            }
            if (D_800A3588[i].unk4 == 0 || (u8) func_80082D30(&D_8009F890[i], 2) != 0) {
                up[j] = 1;
            }
            if (D_800A3598[i].unk4 == 0 || (u8) func_80082D30(&D_8009F898[i], 2) != 0) {
                down[j] = 1;
            }
            if (D_800A35A8[i].unk4 == 0 || (u8) func_80082D30(&D_8009F8A0[i], 1) != 0) {
                left[j] = 1;
            }
            if (D_800A35B8[i].unk4 == 0 || (u8) func_80082D30(&D_8009F8A8[i], 1) != 0) {
                right[j] = 1;
            }
        }
        if (step == 0) {
            count = 1;
        }
        if (D_8009F8BE != 0) {
            for (k = 0; k < count && moved == 0; k++) {
                D_8009F8B8 = k;
                if (chosen[k]) {
                    item = &D_8009F468->unk28[D_8009F468->unk0[k]];
                    if (D_8009F468 != &D_800A38F8 || D_8009F46C != 0) {
                        func_80046C84(0x48, NULL);
                    }
                    if (item->unk4 != NULL) {
                        menu = D_8009F468;
                        item->unk4(3, 0, 0, 0, menu->unk0[k]);
                        if (D_8009F468 != menu) {
                            moved = 1;
                            continue;
                        }
                    }
                    if (item->unk8 != NULL) {
                        if (item->unk8 == PREVIOUS_MENU) {
                            if (func_80078740() != 0) {
                                moved = 1;
                                continue;
                            }
                        } else {
                            func_80078650(item->unk8, 1);
                            moved = 1;
                            continue;
                        }
                    }
                }
                if (back[k]) {
                    if (D_8009F8C0[k] != 0) {
                        D_8009F8C0[k]--;
                        if (D_8009F8C0[k] < 0) {
                            D_8009F8C0[k] = 0;
                        } else if (D_8009F8C0[k] == 1) {
                            D_8009F8BD = 1;
                        }
                        func_80046C84(0x49, NULL);
                        moved = 1;
                        if (D_8009F468 == &D_800A36B8) {
                            func_8008227C();
                        }
                        continue;
                    }
                    menu = D_8009F468;
                    if (menu->unk20 != NULL) {
                        menu->unk20();
                        if (D_8009F468 != menu) {
                            moved = 1;
                            continue;
                        }
                    } else if (func_80078740() != 0) {
                        func_80046C84(0x49, NULL);
                        moved = 1;
                        continue;
                    }
                }
                if (up[k]) {
                    if (D_8009F8C0[k] == 0) {
                        cursor = D_8009F468->unk0[k];
                        func_800787D8(D_8009F468->unk0[k] - 1, -1, k);
                        if (cursor != D_8009F468->unk0[k]) {
                            func_80046C84(0x46, NULL);
                        }
                    }
                    if (D_8009F468->unk28[D_8009F468->unk0[k]].unk4 != NULL) {
                        D_8009F468->unk28[D_8009F468->unk0[k]].unk4(4, 0, 0, 0, D_8009F468->unk0[k]);
                    }
                }
                if (down[k]) {
                    if (D_8009F8C0[k] == 0) {
                        cursor = D_8009F468->unk0[k];
                        func_800787D8(D_8009F468->unk0[k] + 1, 1, k);
                        if (cursor != D_8009F468->unk0[k]) {
                            func_80046C84(0x46, NULL);
                        }
                    }
                    if (D_8009F468->unk28[D_8009F468->unk0[k]].unk4 != NULL) {
                        D_8009F468->unk28[D_8009F468->unk0[k]].unk4(5, 0, 0, 0, D_8009F468->unk0[k]);
                    }
                }
                if (left[k]) {
                    if (D_8009F468->unk28[D_8009F468->unk0[k]].unk4 != NULL) {
                        D_8009F468->unk28[D_8009F468->unk0[k]].unk4(2, 0, 0, 0, D_8009F468->unk0[k]);
                    }
                }
                if (right[k]) {
                    if (D_8009F468->unk28[D_8009F468->unk0[k]].unk4 != NULL) {
                        D_8009F468->unk28[D_8009F468->unk0[k]].unk4(1, 0, 0, 0, D_8009F468->unk0[k]);
                    }
                }
            }
        }
        if (D_8009F8BD != 0) {
            for (k = 0; k < count; k++) {
                D_8009F8B8 = k;
                n = 0;
                for (i = 0; i < D_8009F468->unk2; i++) {
                    if (D_8009F468->unk28[i].unkF == k && D_8009F468->unk28[i].unkE != 0) {
                        n++;
                    }
                }
                height = n *= 10;
                x = D_8009F468->unkA;
                y = D_8009F468->unkB;
                if (y + height >= 210) {
                    bottom = y + 210;
                    y = bottom - (y + height);
                }
                if (k == 0 && D_8009F468->unk6 != 0) {
                    func_8001C214(0, (x - 6) * 2, (y - 5) * 2, D_8009F468->unk6 * 2, (height + 10) * 2, 1);
                }
                line = y;
                for (i = 0; i < D_8009F468->unk2; i++) {
                    if (D_8009F468->unk28[i].unkF == k) {
                        shown = &D_8009F468->unk28[i];
                        if (shown->unkC != -1) {
                            colour = 0x80;
                            if (i == D_8009F468->unk0[k] && shown->unkE != 0) {
                                if (D_8009F8C0[k] != 0) {
                                    colour = D_8009F3F8[3] + 0x80;
                                } else {
                                    colour = D_8009F3F8[(D_8009FA60 >> 4) & 7] + 0x80;
                                }
                            }
                            textX = shown->unk10;
                            textY = shown->unk12;
                            func_80082AB0(shown->unkC, textX, textY, -1, -1, 10, colour, shown->unk14 & 7, shown->unk14 & 0x38);
                        } else if (shown->unk0 != NULL || shown->unk16 != 0) {
                            if (i == D_8009F468->unk0[k] && shown->unkE != 0) {
                                colour = 17;
                                if (D_8009F8C0[k] != 0) {
                                    pulse = D_8009B3D4[4];
                                } else {
                                    pulse = D_8009B3D4[(D_8009FA60 >> 4) & 7];
                                }
                                func_800493C0(colour, pulse[0], pulse[1], pulse[2]);
                            } else {
                                colour = 15;
                                if (shown->unk18 != -1) {
                                    colour = shown->unk18;
                                }
                            }
                            textX = x;
                            if (shown->unk10 != 0) {
                                textX = shown->unk10;
                            }
                            textY = line;
                            if (shown->unk12 != 0) {
                                textY = shown->unk12;
                            }
                            func_800788F0(shown->unk0, textX, textY, colour, shown->unk16, shown->unk14 & 7, shown->unk14 & 0x38, shown->unk15);
                            line += 10;
                        } else {
                            colour = 2;
                            textX = x;
                            textY = line;
                        }
#ifdef TARGET_PC
                        menu_item_drawn(i, shown, textX, textY);
#endif
                        if (shown->unk4 != NULL) {
                            shown->unk4(0, textX, textY, colour, i);
                        }
                    }
                }
            }
        }
        for (k = 0; k < count; k++) {
            D_8009F8B8 = k;
            if (D_8009F468->unk18 != NULL) {
                D_8009F468->unk18(k);
            }
        }
        func_800826A0();
        if (D_8009F8C8 == -1) {
            func_80078B98();
        } else {
            func_80078B34(0, 0, 0);
            func_80078B34(0, 1, 0);
        }
        if (D_8009F8C8 != -1) {
            D_8009F8BD = 1;
            if (D_8009F8C4 != NULL) {
                func_80078B34(500, 0, 0);
                func_80078B98();
                func_8001B4A8(1);
                while (D_8009FA3C != 0) {
                    port_idle();
                }
                func_80082DDC(D_8009F8C4, 1);
            }
            switch (D_8009F8C8) {
            case 1:
                if (D_8009FA94->unkC == 2) {
                    if (D_8009FA94->unk5C == 1) {
                        if (D_8009F8C4 != NULL) {
                            D_8009B8B0[0].unk8 = &D_800A3658;
                            func_80078650(&D_800A3688, 1);
                        } else {
                            func_80078650(&D_800A3658, 1);
                        }
                    } else {
                        func_80078650(&D_800A3658, 1);
                    }
                } else {
                    if (D_8009FA94->unk5C == 1) {
                        if (D_8009F8C4 != NULL) {
                            D_8009B8B0[0].unk8 = &D_800A3628;
                            func_80078650(&D_800A3688, 1);
                        } else {
                            func_80078650(&D_800A3628, 1);
                        }
                    } else {
                        func_80078650(&D_800A3628, 1);
                    }
                }
                break;
            case 4:
                if (D_8009FA94->unkC == 2) {
                    func_80078650(&D_800A37D8, 1);
                } else {
                    func_80078650(&D_800A37A8, 1);
                }
                break;
            case 5:
                if (D_8009F468 == &D_800A3808) {
                    if (D_8009F8C4 != NULL) {
                        if (D_8009FA94->unkC == 2) {
                            D_8009B8B0[0].unk8 = &D_800A37D8;
                        } else {
                            D_8009B8B0[0].unk8 = &D_800A37A8;
                        }
                        func_80078650(&D_800A3688, 1);
                    } else {
                        if (D_8009FA94->unkC == 2) {
                            func_80078650(&D_800A37D8, 1);
                        } else {
                            func_80078650(&D_800A37A8, 1);
                        }
                    }
                } else {
                    D_8009B8B0[0].unk8 = PREVIOUS_MENU;
                    func_80078650(&D_800A3688, 1);
                }
                break;
            }
            D_8009F8C8 = -1;
            D_8009F8C4 = NULL;
        }
    }
    D_8009F8D0[0] = held[0];
    D_8009F8D0[1] = held[1];
}

void func_80079F54(void) {
    u32 i;

    if (D_800A3808.unk24 != NULL) {
        if (D_8009F3E8 != 0) {
            func_80082DDC("credits.wve", 0);
            D_8009F3E8 = 0;
        }
        D_800A3808.unk24 = NULL;
    }
    D_8009FA10 = 0;
    for (i = 0; i < 16; i++) {
        D_8009B4E4[i].unk1F = 0;
        D_8009B4E4[i].unk20 = 0;
    }
    func_8007A168();
}

void func_80079FE0(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    u32 i;

    if (what == 3) {
        for (i = 0; i < 8; i++) {
            if (D_8009B4E4[D_8009B724[i]].unk8 != NULL) {
                func_80082DDC(D_8009B4E4[D_8009B724[i]].unk8, 2);
                if (D_8009F4E0 != 0) {
                    return;
                }
            }
        }
        if (D_8009F4E0 == 0) {
            func_80082DDC("credits.wve", 0);
        }
    }
}

void func_8007A0A4(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    u32 i;

    if (what == 3) {
        for (i = 0; i < 5; i++) {
            if (D_8009B4E4[D_8009B72C[i]].unk8 != NULL) {
                func_80082DDC(D_8009B4E4[D_8009B72C[i]].unk8, 2);
                if (D_8009F4E0 != 0) {
                    return;
                }
            }
        }
        if (D_8009F4E0 == 0) {
            func_80082DDC("credits.wve", 0);
        }
    }
}

void func_8007A168(void) {
    if (D_8009F3C0 != 0 || D_8009F3C3 != 0 || (u8) D_8009F458[0] == 8) {
        D_8009BBF8[2].unkE = 1;
        D_8009BBF8[2].unk16 = 0x526C;
        D_8009F3C3 = 1;
    }
    if (D_8009F3C0 != 0 || D_8009F3C4 != 0 ||
        (D_8009B4E4[D_8009B72C[0]].unk1F == 10 && D_8009B4E4[D_8009B72C[1]].unk1F == D_8009B4E4[D_8009B72C[0]].unk1F &&
         D_8009B4E4[D_8009B72C[2]].unk1F == D_8009B4E4[D_8009B72C[1]].unk1F &&
         D_8009B4E4[D_8009B72C[3]].unk1F == D_8009B4E4[D_8009B72C[2]].unk1F &&
         D_8009B4E4[D_8009B72C[4]].unk1F == D_8009B4E4[D_8009B72C[3]].unk1F)) {
        D_8009BBF8[5].unkE = 1;
        D_8009BBF8[5].unk16 = 0x5276;
        D_8009F3C4 = 1;
    }
}

s32 func_8007A2C4(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        func_800788F0(NULL, 160, 56, 16, 0x42E, 4, 8, 1);
        func_800788F0(NULL, 160, 108, 16, 0x438, 4, 8, 1);
        func_800788F0(NULL, 160, 160, 16, 0x442, 4, 8, 1);
        func_80078B34(0x456, 0, 0);
        func_80078B34(0x44C, 1, 0);
    }
    return arg0;
}

void func_8007A3AC(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        if (D_800A35C8[0].unk4 == 0) {
            D_8009F3F1 = 0;
            D_8009FA94->unkC = 1;
            D_8009FA94->unk5C = 0;
            D_800A3778.unk5 = 1;
            D_800A3868.unk5 = 1;
            D_8009F458[0] = 0;
            func_800776B8();
            D_8009F8C8 = 4;
            D_8009F8C4 = NULL;
            if (D_8009F3E7 == 0) {
                D_8009F3E7 = 1;
                D_8009F8C4 = "cwrules.wve";
            }
        } else {
            func_80046C84(0x4C, NULL);
        }
    }
}

void func_8007A450(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        D_8009F3F1 = 0;
        D_8009FA94->unkC = 2;
        D_8009FA94->unk5C = 0;
        D_800A3778.unk5 = 0;
        D_800A3868.unk5 = 0;
        D_8009F458[0] = 0;
        func_800776B8();
        D_8009F8C8 = 4;
        D_8009F8C4 = NULL;
        if (D_8009F3E7 == 0) {
            D_8009F3E7 = 1;
            D_8009F8C4 = "cwrules.wve";
        }
    }
}

void func_8007A4CC(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        if (D_800A35C8[0].unk4 == 0) {
            D_8009FA94->unkC = 1;
            D_8009FA94->unk5C = 1;
            D_800A3778.unk5 = 1;
            D_8009F458[1] = 0;
            func_80077708();
            D_8009F8C8 = 5;
            D_8009F8C4 = NULL;
            if (D_8009F3E6 == 0) {
                D_8009F3E6 = 1;
                D_8009F8C4 = "MultiBrf.wve";
            }
            D_800A3688.unk3 = 9;
        } else {
            func_80046C84(0x4C, NULL);
        }
    }
}

void func_8007A56C(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        D_8009FA94->unkC = 2;
        D_8009FA94->unk5C = 1;
        D_800A3778.unk5 = 0;
        D_8009F458[1] = 0;
        func_80077708();
        D_8009F8C8 = 5;
        D_8009F8C4 = NULL;
        if (D_8009F3E6 == 0) {
            D_8009F3E6 = 1;
            D_8009F8C4 = "MultiBrf.wve";
        }
        D_800A3688.unk3 = 5;
    }
}

void func_8007A5F0(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    switch (what) {
    case 3:
        D_8009FA94->unk8 = D_8009F8F0[0];
        D_8009FA94->unk98 = D_8009F8F0[1];
        if (D_8009F468->unk5 == 2) {
            D_8009F8E0[D_8009F8B8] = 1;
            if (D_8009F8E0[0] != 0 && D_8009F8E0[1] != 0) {
                D_8009F8E0[0] = 0;
                D_8009F8E0[1] = 0;
                D_8009BB34[1].unk16 = 100;
                D_8009BB34[4].unk16 = 100;
                if (D_8009FA94->unk5C == 0) {
                    D_8009FA94->unk98 = D_8009F8F0[0];
                    func_80078650(&D_800A3868, 1);
                } else {
                    func_80078650(&D_800A3898, 1);
                }
            }
        } else if (D_8009FA94->unk5C == 0) {
            func_80078650(&D_800A3868, 1);
        } else {
            func_80078650(&D_800A38C8, 1);
        }
        break;
    case 0:
        if (D_8009F468->unk0[D_8009F8B8] != item) {
            D_8009F8E0[D_8009F8B8] = 0;
            if (D_8009F8B8 == 1) {
                D_8009BB34[4].unk16 = 100;
            } else {
                D_8009BB34[1].unk16 = 100;
            }
        }
        if (D_8009F8E0[D_8009F8B8] != 0) {
            if (D_8009F8B8 == 1) {
                D_8009BB34[4].unk16 = 110;
            } else {
                D_8009BB34[1].unk16 = 110;
            }
        }
        break;
    }
}

void func_8007A7A0(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    s32 player;
    s32 entry;

    switch (what) {
    case 1:
        player = 0;
        if (D_8009FA94->unk5C != 0) {
            player = D_8009F8B8;
        }
        func_80046C84(0x47, NULL);
        if (--D_8009F8F0[player] < 0) {
            if (D_8009F3C1 != 0) {
                D_8009F8F0[player] = 3;
            } else {
                D_8009F8F0[player] = 2;
            }
        }
        break;
    case 2:
        player = 0;
        if (D_8009FA94->unk5C != 0) {
            player = D_8009F8B8;
        }
        func_80046C84(0x47, NULL);
        D_8009F8F0[player]++;
        if (D_8009F3C1 != 0) {
            if (D_8009F8F0[player] > 3) {
                D_8009F8F0[player] = 0;
            }
        } else {
            if (D_8009F8F0[player] > 2) {
                D_8009F8F0[player] = 0;
            }
        }
        break;
    case 0:
        switch (D_8009F8F0[D_8009F8B8]) {
        case 2:
            entry = 0;
            break;
        case 1:
            entry = 1;
            break;
        case 0:
            entry = 2;
            break;
        case 3:
            entry = 3;
            break;
        default:
            entry = -1;
            break;
        }
        if (D_8009FA94->unk5C != 1 || D_8009FA94->unkC != 2) {
            x = 160;
            if (D_8009F8B8 != 0) {
                entry = -1;
            }
        }
        if (entry != -1) {
            func_800788F0(NULL, x, y + 12, 15, D_8009BEEC[entry], 4, 8, 1);
        }
        break;
    }
}

/* The letters of a text as numbers in `letters`, spaces after its end; one
   that isn't there as 0. */
void func_8007A9D0(u8 *text, u8 *numbers, s32 count, u8 *letters, s32 letterCount) {
    s32 i;
    s32 length;
    s32 j;
    s32 c;

    length = strlen(text);
    for (i = 0; i < count; i++) {
        if (i < length) {
            c = text[i];
        } else {
            c = ' ';
        }
        for (j = 0; j < letterCount; j++) {
            if (c == letters[j]) {
                break;
            }
        }
        if (j == letterCount) {
            j = 0;
        }
        numbers[i] = j;
    }
}

/* The other way round: the text, without the spaces at its end. */
void func_8007AA9C(char *text, u8 *numbers, s32 count, char *letters) {
    s32 i;
    s32 found;
    char c;

    found = 0;
    text[count] = 0;
    for (i = count - 1; i >= 0; i--) {
        c = letters[numbers[i]];
        if (c != ' ') {
            found = 1;
        }
        if (found == 0) {
            c = 0;
        }
        text[i] = c;
    }
    if (text[0] == 0) {
        text[0] = ' ';
    }
}

s32 func_8007AB0C(s32 arg0, s32 arg1) {
    if (D_8009F8C0[arg1] != 0 && (arg0 & ~D_8009F8B0[arg1]) < 0) {
        D_8009F8F8[arg1] = 0;
        func_8007A9D0(" ", D_800A3928[arg1], 8, D_8009F878, D_8009F87C);
        func_80046C84(0x48, NULL);
    }
    return arg0;
}

void func_8007ABBC(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    char text[2];
    s32 width;
    s32 height;
    s32 cell;
    s32 cellHeight;
    s32 player;
    s32 i;
    s32 step;
    s32 top;
    u8 *numbers;
    s32 shade;
    u16 colour;

    player = D_8009F8B8;
    switch (what) {
    case 3:
        if (D_8009F8C0[player] != 0) {
            func_8007AA9C(D_800A6FE0[player], D_800A3928[player], 8, D_8009F878);
            D_8009F8C0[player] = 0;
        } else {
            D_8009F8C0[player] = 1;
            D_8009F8F8[player] = 0;
            func_8007A9D0(D_800A6FE0[player], D_800A3928[player], 8, D_8009F878, D_8009F87C);
        }
        break;
    case 4:
        if (D_8009F8C0[player] != 0) {
            func_80046C84(0x46, NULL);
            i = D_8009F8F8[player];
            numbers = D_800A3928[player];
            if (numbers[i] == 0) {
                numbers[i] = D_8009F87C - 1;
            } else {
                numbers[i]--;
            }
        }
        break;
    case 5:
        if (D_8009F8C0[player] != 0) {
            func_80046C84(0x46, NULL);
            i = D_8009F8F8[player];
            numbers = D_800A3928[player];
            numbers[i]++;
            if (numbers[i] >= D_8009F87C) {
                numbers[i] = 0;
            }
        }
        break;
    case 1:
        if (D_8009F8C0[player] != 0) {
            if (++D_8009F8F8[player] > 7) {
                D_8009F8F8[player] = 0;
            }
            func_80046C84(0x47, NULL);
        }
        break;
    case 2:
        if (D_8009F8C0[player] != 0) {
            if (--D_8009F8F8[player] < 0) {
                D_8009F8F8[player] = 7;
            }
            func_80046C84(0x47, NULL);
        }
        break;
    case 0:
        top = y + 10;
        if (D_8009F8C0[player] != 0) {
            step = cell = func_80048E88()->unk8;
            if (D_8009F468->unk5 == 1) {
                step++;
            }
            cellHeight = func_80048E88()->unk6;
            numbers = D_800A3928[player];
            x -= step * 4;
            text[1] = 0;
            for (i = 0; i < 8; i++) {
                text[0] = D_8009F878[numbers[i]];
                func_800492A0(text, &width, &height);
                if (i == D_8009F8F8[player]) {
                    shade = D_8009F3F8[(D_8009FA60 >> 4) & 7] + 0x80;
                    func_80082EF0(x, top + cellHeight + 2, cell, 2, 10, shade, shade, shade);
                    colour = 8;
                } else {
                    colour = 15;
                }
                func_80049100(text, x + (cell - width) / 2, top, colour);
                x += step;
            }
        } else {
            func_800492A0(D_800A6FE0[player], &cell, &cellHeight);
            func_80049100(D_800A6FE0[player], x - cell / 2, top, 15);
        }
        break;
    }
}

void func_8007B004(void) {
    D_8009F8F0[0] = D_8009FA94->unk8;
    D_8009F8F0[1] = D_8009FA94->unk98;
    D_8009F8E0[0] = 0;
    D_8009F8E0[1] = 0;
    D_8009BB34[1].unk16 = 100;
    D_8009BB34[4].unk16 = 100;
    if (D_8009F468->unk24 == &D_800A3688) {
        D_8009F468->unk24 = D_8009F468->unk24->unk24;
    }
    if (D_8009FA94->unk5C == 1) {
        if (D_8009FA94->unkC == 1) {
            D_800A37A8.unk3 = 9;
        } else {
            D_800A37D8.unk3 = 3;
        }
    } else {
        if (D_8009FA94->unkC == 1) {
            D_800A37A8.unk3 = 1;
        } else {
            D_800A37D8.unk3 = 8;
        }
    }
}

s32 func_8007B0D4(s32 arg0) {
    s32 result;

    result = 0;
    if (D_8009F468->unk5 == 2) {
        if (D_8009F8C0[D_8009F8B8] != 0) {
            if ((D_8009F8B8 == 0 && D_8009F468->unk0[0] == 2) || (D_8009F8B8 == 1 && D_8009F468->unk0[1] == 5)) {
                result = 2;
            }
        }
    } else if (D_8009F8C0[D_8009F8B8] != 0) {
        if (D_8009F468->unk0[D_8009F8B8] == 1) {
            result = 2;
        }
    }
    return result;
}

void func_8007B17C(s32 what) {
    s32 place;
    s32 kind;
    s32 y;
    s32 id;

    place = 0;
    kind = 0;
    if (what == 0) {
        y = 65;
        if (D_8009FA94->unkC == 2) {
            y = 55;
        }
        id = 0x42E;
        if (D_8009FA94->unk5C == 1) {
            id = 0x438;
        }
        func_800788F0(NULL, 160, y, 16, id, 4, 8, 1);
    }
    if (D_8009F468->unk5 == 2) {
        if (what == 1) {
            place = 2;
            switch (D_8009F468->unk0[1]) {
            case 5:
                kind = 1;
                break;
            case 6:
                kind = 2;
                break;
            case 4:
                kind = 3;
                break;
            }
        } else {
            place = 1;
            switch (D_8009F468->unk0[0]) {
            case 2:
                kind = 1;
                break;
            case 3:
                kind = 2;
                break;
            case 1:
                kind = 3;
                break;
            }
        }
    } else {
        switch (D_8009F468->unk0[0]) {
        case 1:
            kind = 1;
            break;
        case 2:
            kind = 2;
            break;
        case 0:
            kind = 3;
            break;
        }
    }
    switch (kind) {
    case 1:
        if (D_8009F8C0[what] != 0) {
            if ((D_8009FA60 >> 9) & 1) {
                func_80078B34(0x6C2, 0, place);
            } else if ((D_8009FA60 >> 10) & 1) {
                func_80078B34(0x6E5, 0, place);
            } else {
                func_80078B34(0x6D6, 0, place);
            }
            func_80078B34(0x6E0, 1, place);
        } else {
            func_80078B34(0x6EA, 0, place);
            func_80078B34(0x44C, 1, place);
        }
        break;
    case 2:
        func_80078B34(0x6B8, 0, place);
        func_80078B34(0x44C, 1, place);
        break;
    case 3:
        func_80078B34(0x6AE, 0, place);
        func_80078B34(0x44C, 1, place);
        break;
    }
    if ((D_8009FA60 >> 9) & 1) {
        func_80078B34(0x10CC, 1, place);
    }
}

void func_8007B3F4(void) {
    D_8009F468->unk24 = &D_800A3808;
    if (D_8009FA10 != 0 && (D_8009FA94->unk5C == 0 || D_8009FA94->unkC == 1)) {
        func_800787D8(3, 1, 0);
    }
}

void func_8007B460(s32 player) {
    char text[8];
    s32 end;
    u8 shown;
    s32 r;
    s32 g;
    s32 b;
    s32 i;
    u16 id;
    UnkStruct_8009B4E4 *mission;

    if (player == 0) {
        func_80082AB0(9, 36, 52, -1, -1, 500, 0x80, 1, 8);
        func_80082AB0(8, 147, 52, -1, -1, 500, 0x80, 1, 8);
        end = D_8009F882 - D_8009F881 + 1;
        for (i = D_8009F881; i < end; i++) {
            mission = &D_8009B4E4[D_8009F884[i]];
            if (D_8009F468->unk0[player] == 0 && D_8009F8C0[0] != 0 && i == D_8009F880) {
                shown = 0;
                r = g = b = D_8009F3F8[(D_8009FA60 >> 4) & 7] + 0x80;
                func_800788F0(NULL, 151, 177, 16, mission->unk10, 1, 8, 2);
                if (i < D_8009F458[D_8009F889]) {
                    shown = 1;
                } else if (i == 0) {
                    if (D_8009FA94->unk5C == 1 && mission->unk1F != 10) {
                        func_800788F0(NULL, 151, 169, 12, 0x5226, 1, 8, 2);
                    }
                }
                if (D_8009FA94->unk5C == 1 && D_8009FA94->unkC == 1) {
                    if (D_8009F8C0[0] == 2) {
                        r = g = b = 0xFF;
                    }
                    if (mission->unk1F == 10) {
                        shown = 1;
                    }
                }
                if (shown) {
                    func_800788F0(NULL, 151, 169, 16, 0xC8A, 1, 8, 2);
                }
            } else {
                r = g = b = 0x80;
            }
            if (i < D_8009F458[D_8009F889]) {
                id = mission->unk12;
            } else {
                id = mission->unk14;
            }
            if (D_8009FA94->unk5C == 1 && D_8009FA94->unkC == 1) {
                sprintf(text, "%d", mission->unk1F + 1 < 1 ? 1 : mission->unk1F + 1 > 10 ? 10 : mission->unk1F + 1);
                func_800788F0(text, mission->unk1C, mission->unk1E, 16, 0, 4, 0x20, 0);
                if (mission->unk1F == 10) {
                    id = mission->unk12;
                }
            }
#ifdef TARGET_PC
            {
                POLY_FT4 *zone = func_80082B0C(id, mission->unk16, mission->unk18, -1, -1, 15, r, g, b, 1, 8);

                if (i < MENU_ITEMS) {
                    menu_place(&menu_zones[i], zone != NULL ? zone->x0 : 0, zone != NULL ? zone->y0 : 0,
                               zone != NULL ? zone->x3 : 0, zone != NULL ? zone->y3 : 0);
                }
            }
#else
            func_80082B0C(id, mission->unk16, mission->unk18, -1, -1, 15, r, g, b, 1, 8);
#endif
        }
    }
}

void func_8007B854(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    u8 picture;
    u8 go;

    switch (what) {
    case 3:
        picture = 0;
        if (D_8009F8C0[D_8009F8B8] != 0) {
            go = 0;
            if (D_8009FA94->unk5C == 1) {
                if (D_8009FA94->unkC == 1) {
                    if (D_8009F8C0[D_8009F8B8] == 1) {
                        if (D_8009B4E4[D_8009F884[D_8009F880]].unk1F == 0) {
                            D_8009FA94->unk4C = D_8009B4E4[D_8009F884[D_8009F880]].unk1F;
                            go = 1;
                        } else {
                            D_8009F8C0[D_8009F8B8] = 2;
                            D_8009F87F = D_8009B4E4[D_8009F884[D_8009F880]].unk1F;
                            D_8009F87F = D_8009F87F < 0 ? 0 : D_8009F87F > 9 ? 9 : D_8009F87F;
                            D_8009F87E = D_8009F87F;
                            D_8009F8BD = 0;
                        }
                    } else {
                        D_8009FA94->unk4C = D_8009F87E;
                        go = 1;
                    }
                } else {
                    go = 1;
                }
                if (go) {
                    if (D_8009FA94->unkC == 1) {
                        func_80078650(&D_800A3628, 1);
                    } else {
                        func_80078650(&D_800A3658, 1);
                    }
                    D_8009F8C8 = 2;
                    D_8009F8C4 = NULL;
                    if (D_8009B4E4[D_8009F884[D_8009F880]].unk1F == 10) {
                        picture = D_8009B4E4[D_8009F884[D_8009F880]].unkE;
                    }
                }
            } else {
                D_8009F8C8 = 1;
                D_8009F8C4 = D_8009B4E4[D_8009F884[D_8009F880]].unk4;
            }
            if (D_8009F8C8 != 0) {
                strcpy(D_8009B300, D_8009B4E4[D_8009F884[D_8009F880]].unk0);
                if (strcmp(D_8009B300, "lax1") == 0) {
                    D_8009F3EC = "lax2";
                } else {
                    D_8009F3EC = NULL;
                }
                if (picture != 0) {
                    D_8009F3F0 = picture;
                } else if (D_8009B4E4[D_8009F884[D_8009F880]].unkC != 0) {
                    D_8009F3F0 = D_8009B4E4[D_8009F884[D_8009F880]].unkC;
                }
            }
        } else {
            D_8009F8C0[D_8009F8B8] = 1;
        }
        break;
    case 2:
    case 4:
        if (D_8009F8C0[D_8009F8B8] != 0) {
            func_80046C84(0x46, NULL);
            if (D_8009F8C0[D_8009F8B8] == 2) {
                if (--D_8009F87E < 0) {
                    D_8009F87E = D_8009F87F;
                }
            } else {
                if (--D_8009F880 < D_8009F881) {
                    D_8009F880 = D_8009F882;
                }
            }
        }
        break;
    case 1:
    case 5:
        if (D_8009F8C0[D_8009F8B8] != 0) {
            func_80046C84(0x46, NULL);
            if (D_8009F8C0[D_8009F8B8] == 2) {
                if (++D_8009F87E > D_8009F87F) {
                    D_8009F87E = 0;
                }
            } else {
                if (++D_8009F880 > D_8009F882) {
                    D_8009F880 = D_8009F881;
                }
            }
        }
        break;
    case 0:
        if (D_8009F468 == &D_800A3838) {
            func_80078B34(0x44C, 0, 0);
            func_80078B34(0x10CC, 1, 0);
            func_8007B460(D_8009F8B8);
        }
        break;
    }
}

void func_8007BCF4(s32 what) {
    char text[4];
    s32 y;
    s32 i;
    s32 colour;
    u8 *rgb;
    s32 id0;
    s32 id1;

    if (what == 0) {
        if (D_8009F468 != &D_800A3838) {
            func_8007B460(D_8009F8B8);
        }
        if (D_8009F8C0[D_8009F8B8] == 2) {
            y = 82;
            func_800788F0(NULL, 87, 59, 16, 0xC80, 4, 8, 2);
            for (i = 0; i < D_8009F87F + 1; i++) {
                if (i == D_8009F87E) {
                    colour = 17;
                    rgb = D_8009B3D4[(D_8009FA60 >> 4) & 7];
                    func_800493C0(17, rgb[0], rgb[1], rgb[2]);
                } else {
                    colour = 15;
                }
                sprintf(text, "%d", i + 1);
                func_800788F0(text, 87, y, colour, 0, 4, 8, 2);
                y += 10;
            }
        }
        if (D_8009F8C8 == -1) {
            id0 = 0;
            if (D_8009F8C0[D_8009F8B8] == 2) {
                id0 = 0xC6C;
                id1 = 0xC62;
            } else {
                id1 = 0x44C;
                switch (D_8009F468->unk0[0]) {
                case 0:
                    if (D_8009F8C0[0] != 0) {
                        id0 = 0xC26;
                        id1 = 0xC1C;
                    } else {
                        id0 = 0xC4E;
                    }
                    break;
                case 1:
                    id0 = 0xC44;
                    break;
                case 2:
                    id0 = 0xC56;
                    break;
                case 3:
                    if (D_8009FA94->unk5C == 1) {
                        if (D_8009FA94->unkC == 1) {
                            id0 = 0xC3A;
                        } else {
                            id0 = 0xC30;
                        }
                    } else {
                        id0 = 0xC3A;
                    }
                    break;
                case 4:
                    id0 = 0xC53;
                    break;
                case 5:
                    id0 = 0xC30;
                    break;
                }
            }
            if ((D_8009FA60 >> 9) & 1) {
                id1 = 0x10CC;
            }
            func_80078B34(id0, 0, 0);
            func_80078B34(id1, 1, 0);
        }
    }
}

void func_8007BF88(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        D_8009F8C8 = 5;
        D_8009F8C4 = "MultiBrf.wve";
    }
}

void func_8007BFAC(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        D_8009F8C8 = 3;
        D_8009F8C4 = "cwrules.wve";
    }
}

void func_8007BFCC(s32 player, s32 set) {
    u8 *buttons;
    s32 i;

    player = player < 0 ? 0 : player > 1 ? 1 : player;
    set = set < 0 ? 0 : set > 3 ? 3 : set;
    D_8009FA98[player] = set;
    buttons = D_8009BFD4[set];
    for (i = 0; i < 14; i++) {
        D_800AAC50[player].unk0[buttons[i]] = D_8009BEF4[i].unk8;
    }
}

void func_8007C088(void) {
    D_8009F900[0] = D_8009FA98[0];
    D_8009F900[1] = D_8009FA98[1];
    D_8009F8D8[0] = func_8001EB2C(0);
    D_8009F8D8[1] = func_8001EB2C(1);
    D_8009F902[0] = 0;
    D_8009F902[1] = 0;
    if (D_8009F904 == 1) {
        D_800A3748.unk5 = 3;
    } else {
        D_800A3748.unk5 = 1;
    }
}

#ifdef TARGET_PC
/* The same screen for a player with a keyboard and a mouse: the actions and
   what is on them, in two pages, which the walker's and the hovercraft's
   titles take turns by (D_8009F902).  Where an action has more keys than fit,
   some are shown at a time, as the menus' last lines take turns. */
static PORT_UNCOUNTED s32 keys_width(char *text, s32 font) {
    s32 width, height;

    func_80048E28(font);
    func_800492A0((u8 *) text, &width, &height);
    func_80048E28(D_8009F8BC);
    return width;
}

/* From line->key[from] on, as many as fit into `most` (one at least); which
   one is next. */
static PORT_UNCOUNTED s32 keys_join(char *text, PortKeysLine *line, s32 from, s32 font, s32 most) {
    s32 length = 0;
    s32 i;

    for (i = from; i < line->count; i++) {
        sprintf(text + length, i > from ? ", %s" : "%s", line->key[i]);
        if (i > from && keys_width(text, font) > most) {
            strcpy(text + length, ",");
            break;
        }
        length = strlen(text);
    }
    return i;
}

static PORT_UNCOUNTED s32 keys_screen(s32 player) {
    PortKeysLine lines[PORT_KEYS_LINES];
    char text[PORT_KEYS_EACH * (sizeof(lines[0].key[0]) + 2)];
    s32 count = port_controls_keys(player, lines);
    s32 font = 2;
    s32 left = 40; /* the keys' column */
    s32 y = 68;
    s32 i, part, parts, from;

    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        left = MAX(left, 40 + 10 + keys_width(lines[i].action, 2));
    }
    /* (the smaller letters, which French and German have on the controller's picture) */
    for (i = 0; i < count; i++) {
        if (keys_join(text, &lines[i], 0, 2, 284 - left) < lines[i].count || keys_width(text, 2) > 284 - left) {
            font = 0;
        }
    }
    func_800788F0(D_800A6FE0[player], 40, 52, 15, 0, 1, 8, 2);
    i = keys_width(func_80089914(4200), 2) / 2; /* ("Controller Options", in the middle if the name leaves it that) */
    func_800788F0(NULL, MAX(160, 40 + 8 + keys_width(D_800A6FE0[player], 2) + i), 52, 15, 4200, 4, 8, 2);
    sprintf(text, "%d / 2", D_8009F902[player] + 1);
    func_800788F0(text, 284, 52, 15, 0, 2, 8, 2);
    for (i = 0; i < count; i++) {
        if (lines[i].page != D_8009F902[player]) {
            continue;
        }
        func_800788F0(lines[i].action, 40, y, 16, 0, 1, 8, 2);
        parts = 0;
        for (from = 0; from < lines[i].count; from = keys_join(text, &lines[i], from, font, 284 - left)) {
            parts++;
        }
        part = (D_8009FA60 >> 9) % parts;
        from = keys_join(text, &lines[i], 0, font, 284 - left);
        while (part-- > 0) {
            from = keys_join(text, &lines[i], from, font, 284 - left);
        }
        func_800788F0(text, left, font == 0 ? y - 1 : y, 15, 0, 1, 8, font);
        y += 13;
    }
    return 1;
}
#endif

void func_8007C0F8(s32 player) {
    char text[16];
    u8 *buttons;
    UnkStruct_8009C018 *title;
    UnkStruct_8009BEF4 *line;
    u16 picture;
    s32 i;
    s32 x;
    s32 y;
    s32 align;
    s32 dx;
    s32 font;

#if VERSION_US
    font = 2;
#elif VERSION_EU
    font = D_800A0188_eu == 4 ? 2 : 0;
#else
    font = 0;
#endif
#ifdef TARGET_PC
    if (port_controls_on(player) && keys_screen(player)) {
        return;
    }
#endif
    title = &D_8009C018[D_8009F902[player]];
    func_800788F0(D_800A6FE0[player], 40, 52, 15, 0, 1, 8, 2);
    func_800788F0(NULL, 160, 52, 15, title->unk0, 4, 8, 2);
    func_800788F0(NULL, 270, 52, 15, 0x12F2, 2, 8, 2);
    sprintf(text, "%d", D_8009F900[player] + 1);
    func_800788F0(text, 270, 52, 15, 0, 1, 8, 2);
    picture = 0x48;
    x = 160;
    y = 105;
    if (func_8001EF34(D_800A3748.unk5 == 3) == 7) {
        picture = 0x49;
    }
    func_80082AB0(picture, x, y, -1, -1, 20, 0x80, 4, 0x20);
    buttons = D_8009BFD4[D_8009F900[player]];
    for (i = 0; i < 14; i++) {
        line = &D_8009BEF4[i];
        if (i < 7) {
            align = 2;
            dx = -2;
        } else {
            align = 1;
            dx = 2;
        }
        func_800788F0(NULL, x + line->unk0 + dx, y + line->unk1, 16, D_8009BF9C[buttons[i]][D_8009F902[player]], align, 0x20, font);
        if (picture == 0x49 && line->unk4 != 0) {
            if (line->unk6 == 1) {
                func_80082EF0(x + MIN(line->unk0, line->unk4), y + line->unk1, ABS(line->unk0 - line->unk4) + 1, 1, 10, 96, 192, 255);
                func_80082EF0(x + line->unk4, y + MIN(line->unk5, line->unk1), 1, ABS(line->unk5 - line->unk1) + 1, 10, 96, 192, 255);
            } else if (i == 4) {
                func_80082EF0(x + MIN(line->unk2, line->unk4), y + line->unk3, 1, ABS(line->unk5 - line->unk3) + 1, 10, 255, 255, 100);
                func_80082EF0(x + MIN(line->unk2, line->unk4), y + MAX(line->unk3, line->unk5), ABS(line->unk4 - line->unk2) + 1, 1, 10, 255, 255, 100);
            } else {
                func_80082EF0(x + MIN(line->unk0, line->unk4), y + line->unk1, ABS(line->unk0 - line->unk4) + 1, 1, 10, 255, 255, 100);
                func_80082EF0(x + line->unk4, y + MIN(line->unk5, line->unk1), 1, ABS(line->unk5 - line->unk1) + 1, 10, 255, 255, 100);
            }
        }
        if (picture != 0x49 || line->unk6 == 0) {
            func_80082EF0(x + MIN(line->unk0, line->unk2), y + line->unk1, ABS(line->unk0 - line->unk2) + 1, 1, 10, 96, 192, 255);
            func_80082EF0(x + line->unk2, y + MIN(line->unk3, line->unk1), 1, ABS(line->unk3 - line->unk1) + 1, 10, 96, 192, 255);
        }
    }
    for (i = 0; i < title->unk8; i++) {
        func_800788F0(NULL, x, y + 42 + i * 10, 15, title->unk4[i], 4, 8, 2);
    }
}

void func_8007C6EC(s32 what) {
    s32 port;
    s32 id0;
    s32 id1;

    if (what == D_8009F904) {
        func_80082EF0(32, 48, 256, 144, 3000, 0, 0, 0);
        func_8007C0F8(what);
        port = what == 1;
        id1 = 0x6AE;
        id0 = 0x1324;
        if (!((D_8009FA60 >> 9) & 1)) {
            id0 = 0x132E;
            id1 = 0x10CC;
            if ((D_8009FA60 >> 10) & 1) {
                if (func_8001EF34(port) != 0 && func_8001EAEC(port) != 0) {
                    if (D_8009F8D8[what] != 0) {
                        id1 = 0x1338;
                    } else {
                        id1 = 0x133D;
                    }
                }
            }
        }
#ifdef TARGET_PC
        if (port_controls_on(what)) { /* (the four sets of buttons aren't the keyboard's; the same on both machines of a match) */
            id0 = 0x44C;
            id1 = (D_8009FA60 >> 9) & 1 ? 0x6AE : 0x10CC;
        }
#endif
        func_80078B34(id0, 0, 0);
        func_80078B34(id1, 1, 0);
    }
}

void func_8007C80C(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    s32 player;

    player = D_8009F8B8;
#ifdef TARGET_PC
    if ((what == 1 || what == 2) && port_controls_on(player)) {
        return; /* (which set the pad has is chosen with the pad) */
    }
#endif
    if (player == D_8009F904) {
        switch (what) {
        case 3:
            func_8007BFCC(player, D_8009F900[player]);
            func_8001EC04(player, D_8009F8D8[player]);
            break;
        case 4:
        case 5:
            func_80046C84(0x46, NULL);
            D_8009F902[player] ^= 1;
            break;
        case 1:
            if (++D_8009F900[player] > 3) {
                D_8009F900[player] = 0;
            }
            func_80046C84(0x47, NULL);
            break;
        case 2:
            if (--D_8009F900[player] < 0) {
                D_8009F900[player] = 3;
            }
            func_80046C84(0x47, NULL);
            break;
        }
    }
}

s32 func_8007C93C(s32 arg0, s32 arg1) {
    s32 held = arg0;
    u8 on;

    if (arg1 == D_8009F904) {
        if ((held & ~D_8009F8B0[arg1]) < 0) {
            func_80046C84(0x48, NULL);
            if (func_8001EF34(arg1 == 1) != 0 && func_8001EAEC(arg1 == 1) != 0) {
                D_8009F8D8[arg1] ^= 1;
                if (D_8009F8D8[arg1] != 0) {
                    on = func_8001EB2C(arg1);
                    func_8001EC04(arg1, 1);
                    func_8001E96C(arg1, 1);
                    func_8001EC04(arg1, on);
                }
            }
        }
    }
    return held;
}

void func_8007CA30(UnkStruct_800A35F8 *menu) {
    if (D_8009F918 == 0) {
        func_800451F8(D_8009F908);
        func_80045238(D_8009F90C);
        func_80045294(D_8009F910);
        func_800451B4(D_8009F914);
    }
    if (D_8009F91C != NULL) {
        func_80046A34(D_8009F91C);
        D_8009F91C = NULL;
    }
    if (port_match_shared(func_80045288()) == 0 && func_8002A58C() == 1) {
        func_80024630(0);
    }
}

s32 func_8007CACC(s32 arg0, s32 arg1) {
    s32 kind;

    kind = 0;
    if (arg0 & 0x40000000) {
        D_8009F904 = arg1;
    }
    if (D_8009F468->unk5 == 0 || (D_8009F468->unk5 == 1 && arg1 == 0)) {
        if (D_8009F468->unk0[0] == 1) {
            kind = 1;
        } else if (D_8009F468->unk0[0] == 3) {
            kind = 2;
        }
        if (arg0 & 0x800000) {
            switch (D_8009F468->unk0[0]) {
            case 1:
                func_800451F8(func_8004522C() - 1);
                break;
            case 2:
                func_80045238(func_80045288() - 1);
                break;
            case 3:
                func_80045294(func_800452C8() - 1);
                break;
            }
        } else if (arg0 & 0x200000) {
            switch (D_8009F468->unk0[0]) {
            case 1:
                func_800451F8(func_8004522C() + 1);
                break;
            case 2:
                func_80045238(func_80045288() + 1);
                break;
            case 3:
                func_80045294(func_800452C8() + 1);
                break;
            }
        }
        if (kind == 1) {
            if (D_8009F91C != NULL && D_8009F920 != 0x4A) {
                func_80046A34(D_8009F91C);
                D_8009F91C = NULL;
            }
            if (D_8009F91C == NULL) {
                D_8009F91C = func_80046A58(port_match_shared(func_8004522C()), 10, 0, 0x4A);
                if (D_8009F91C != NULL) {
                    func_80046E88(0x4A, 0, 0, -1, D_8009F91C, NULL);
                    D_8009F920 = 0x4A;
                }
            } else {
                func_80047800(D_8009F91C, D_8009F91C->unk6, port_match_shared(func_8004522C()), -1);
            }
        } else if (kind == 2) {
            if (D_8009F91C != NULL && D_8009F920 != 0x4B) {
                func_80046A34(D_8009F91C);
                D_8009F91C = NULL;
            }
            if (D_8009F91C == NULL) {
                D_8009F91C = func_80046A58(port_match_shared(func_800452C8()), 10, 0, 0x4B);
                if (D_8009F91C != NULL) {
                    func_80046E88(0x4B, 0, 0, -1, D_8009F91C, NULL);
                    D_8009F920 = 0x4B;
                }
            } else {
                func_80047800(D_8009F91C, D_8009F91C->unk6, port_match_shared(func_800452C8()), -1);
            }
        } else if (D_8009F91C != NULL) {
            func_80046A34(D_8009F91C);
            D_8009F91C = NULL;
        }
    }
    return arg0;
}

void func_8007CE04(s32 picture, s32 y, s32 value, s32 max) {
    POLY_FT4 *poly;
    s32 width;
    s32 filled;

    func_80082FA4(159, y - 1, 90, 6, 20, 0, 0, 205, 2);
    poly = func_80082AB0(picture, 160, y, -1, -1, 20, 0x80, 1, 8);
    if (poly != NULL) {
        width = poly->u1 - poly->u0;
        filled = value * width / max;
        if (value != 0 && filled == 0) {
            filled = 1;
        }
        poly->u1 = poly->u0 + filled;
        poly->u3 = poly->u2 + filled;
        poly->x1 = poly->x0 + filled;
        poly->x3 = poly->x2 + filled;
        if (value == 0) {
            func_800788F0(NULL, width / 2 + 160, y - 2, 15, 0x10A4, 4, 8, 2);
        }
    }
}

void func_8007CFA0(s32 what) {
    if (what == 0) {
        func_800788F0(NULL, 160, 60, 16, 0xFA0, 4, 8, 2);
        func_800788F0(NULL, 160, 112, 16, 0x1004, 4, 8, 2);
        func_800788F0(NULL, 160, 141, 16, 0x1068, 4, 8, 2);
        func_8007CE04(20, 75, func_8004522C(), 127);
        func_8007CE04(20, 87, func_80045288(), 127);
        func_8007CE04(20, 98, func_800452C8(), 127);
        switch (D_8009F468->unk0[0]) {
        case 1:
        case 2:
        case 3:
            func_80078B34(0x10F4, 0, 0);
            break;
        case 4:
            func_80078B34(0x10FE, 0, 0);
            break;
        case 5:
            func_80078B34(0x10EA, 0, 0);
            break;
        case 0:
            func_80078B34(0x10D6, 0, 0);
            break;
        }
        if ((D_8009FA60 >> 9) & 1) {
            func_80078B34(0x10CC, 1, 0);
        } else {
            func_80078B34(0x44C, 1, 0);
        }
    }
}

void func_8007D138(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        D_8009F918 = 1;
    }
}

void func_8007D150(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3 && D_8009F91C != NULL) {
        func_80046A34(D_8009F91C);
        D_8009F91C = NULL;
    }
}

void func_8007D18C(void) {
    D_8009F918 = 0;
    D_8009F908 = func_8004522C();
    D_8009F90C = func_80045288();
    D_8009F910 = func_800452C8();
    D_8009F914 = func_800451E0();
    D_8009F91C = NULL;
    D_8009F920 = 0x47;
    if (D_8009F914 != 0) {
        D_8009BA38[4].unk16 = 0x100E;
    } else {
        D_8009BA38[4].unk16 = 0x1018;
    }
    D_8009F904 = 0;
    if (func_8002A58C() == 0) {
        func_8002A16C(0);
    }
    if (D_8009FA94->unk5C == 1) {
        if (D_8009FA94->unkC == 1) {
            D_800A3778.unk3 = 9;
        } else {
            D_800A3778.unk3 = 3;
        }
    } else {
        if (D_8009FA94->unkC == 1) {
            D_800A3778.unk3 = 1;
        } else {
            D_800A3778.unk3 = 8;
        }
    }
}

void func_8007D27C(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    switch (what) {
    case 1:
    case 2:
        func_80046C84(0x47, NULL);
        func_800451B4(func_800451E0() ^ 1);
        if (func_800451E0() != 0) {
            D_8009BA38[4].unk16 = 0x100E;
        } else {
            D_8009BA38[4].unk16 = 0x1018;
        }
        break;
    }
}

void func_8007D2DC(s32 all) {
    u8 *chosen;
    s32 player;
    s32 i;

    for (player = 0; player < 2; player++) {
        for (i = 0; i < 3; i++) {
            chosen = &D_8009C0A8[i].unk4[player];
            if (*chosen > D_8009C0A8[i].unkA) {
                if (all != 0 || ((player != 0 || i != D_8009F468->unk0[0] - 1) && (player != 1 || i != D_8009F468->unk0[1] - 5))) {
                    *chosen = D_8009C0A8[i].unk9;
                }
            }
        }
    }
}

u8 func_8007D39C(UnkStruct_8009C0A8 *choice, u8 id) {
    UnkStruct_8009C030 *entries;
    u8 i;

    entries = choice->unk0;
    for (i = 0; i < choice->unk8; i++) {
        if (entries[i].unk0 == id) {
            break;
        }
    }
    if (i == choice->unk8) {
        i = 0;
    }
    return i;
}

void func_8007D408(void) {
    if (D_8009FA94->unk5C == 1) {
        D_8009C0A8[2].unk0 = D_8009C090;
        D_8009C0A8[2].unk8 = 4;
        D_800A3628.unk3 = 7;
        D_8009C0A8[1].unk8 = 4;
    } else {
        D_8009C0A8[2].unk0 = D_8009C070;
        D_8009C0A8[2].unk8 = 5;
        D_800A3628.unk3 = 2;
        D_8009C0A8[1].unk8 = 5;
    }
    D_8009F924[0] = func_8007D39C(&D_8009C0A8[0], D_8009FA94->unk28[0]);
    D_8009F924[1] = func_8007D39C(&D_8009C0A8[0], D_8009FA94->unk28[3]);
    D_8009F926[0] = func_8007D39C(&D_8009C0A8[1], D_8009FA94->unk28[1]);
    D_8009F926[1] = func_8007D39C(&D_8009C0A8[1], D_8009FA94->unk28[4]);
    D_8009F928[0] = func_8007D39C(&D_8009C0A8[2], D_8009FA94->unk28[2]);
    D_8009F928[1] = func_8007D39C(&D_8009C0A8[2], D_8009FA94->unk28[5]);
    if (D_8009FA94->unk8C != 0) {
        D_8009C0A8[0].unk9 = 0;
    } else {
        D_8009C0A8[0].unk9 = 1;
    }
    D_8009C0A8[0].unkA = D_8009B4E4[D_8009F884[D_8009F880]].unk19;
    D_8009F924[0] = CLAMP(D_8009F924[0], D_8009C0A8[0].unk9, D_8009C0A8[0].unkA);
    D_8009F924[1] = CLAMP(D_8009F924[1], D_8009C0A8[0].unk9, D_8009C0A8[0].unkA);
    if (D_8009FA94->unk90 != 0) {
        D_8009C0A8[1].unk9 = 0;
    } else {
        D_8009C0A8[1].unk9 = 1;
    }
    D_8009C0A8[1].unkA = D_8009B4E4[D_8009F884[D_8009F880]].unk1A;
    D_8009F926[0] = CLAMP(D_8009F926[0], D_8009C0A8[1].unk9, D_8009C0A8[1].unkA);
    D_8009F926[1] = CLAMP(D_8009F926[1], D_8009C0A8[1].unk9, D_8009C0A8[1].unkA);
    if (D_8009FA94->unk94 != 0) {
        D_8009C0A8[2].unk9 = 0;
    } else {
        D_8009C0A8[2].unk9 = 1;
    }
    D_8009C0A8[2].unkA = D_8009B4E4[D_8009F884[D_8009F880]].unk1B;
    D_8009F928[0] = CLAMP(D_8009F928[0], D_8009C0A8[2].unk9, D_8009C0A8[2].unkA);
    D_8009F928[1] = CLAMP(D_8009F928[1], D_8009C0A8[2].unk9, D_8009C0A8[2].unkA);
    D_8009F8E0[0] = 0;
    D_8009F8E0[1] = 0;
    D_8009B7D0[0].unk16 = 100;
    D_8009B7D0[4].unk16 = 100;
}

void func_8007D7CC(UnkStruct_8009C030 *entry, s32 x, s32 y, s32 current, s32 row, s32 large) {
    s32 r;
    s32 g;
    s32 b;
    s32 border;
    s32 shade;
    u8 picture;
    POLY_FT4 *box;
    POLY_FT4 *part;
    UnkStruct_8009C0A8 *choice;
    u8 *chosen;
    s32 x1;
    s32 y1;
    s32 left;
    s32 top;
    s32 middle;

    if (current != 0) {
        border = 2;
        r = g = b = D_8009F3F8[(D_8009FA60 >> 4) & 7] + 0x80;
    } else {
        r = 0x60;
        g = 0xC0;
        b = 0xFF;
        border = 1;
    }
    if (large == 0) {
        picture = entry->unk2;
    } else {
        picture = entry->unk1;
    }
    chosen = D_8009C0A8[row].unk4;
    choice = &D_8009C0A8[row];
    shade = 0x80;
    if (chosen[D_8009F8B8] > choice->unkA) {
        shade = 0x30;
    }
    box = func_80082AB0(picture, x, y, -1, -1, 20, shade, 1, 8);
    if (box != NULL) {
        func_80082EF0(box->x0 - border, box->y0 - border, box->x1 - box->x0 + border * 2, box->y2 - box->y0 + border * 2, 3000, r, g, b);
        if (choice->unk4[D_8009F8B8] > choice->unkA) {
            x1 = x + (box->x1 - box->x0);
            y1 = y + (box->y2 - box->y0);
            func_80083060(x, y + 3, x + 3, y, x1 - 3, y1, x1, y1 - 3, 0, 0xFF, 0, 0, 2);
            func_80083060(x, y1 - 3, x + 3, y1, x1 - 3, y, x1, y + 3, 0, 0xFF, 0, 0, 2);
        }
        if (current != 0 && D_8009F468->unk5 != 2) {
            part = func_80082B0C(choice->unkF, choice->unk10, choice->unk12, -1, -1, 20, r, g, b, 1, 8);
            if (choice->unk11 != 0) {
                func_80082B0C(choice->unkF, choice->unk11, choice->unk12, -1, -1, 20, r, g, b, 1, 8);
            }
            if (part != NULL) {
                top = part->y0 + ((part->y2 - part->y0) >> 1);
                middle = box->y0 + ((box->y2 - box->y0) >> 1);
                func_80082EF0(part->x1, top, 126 - part->x1, 1, 10, 0x60, 0xC0, 0xFF);
                func_80082EF0(126, MIN(top, middle), 1, ABS(top - middle) + 1, 10, 0x60, 0xC0, 0xFF);
                left = border + 126;
                func_80082EF0(126, middle, box->x0 - left, 1, 10, 0x60, 0xC0, 0xFF);
            }
        }
        y--;
        x += box->x1 - box->x0 + 4;
    }
    if (D_8009F468->unk5 != 2) {
        x = 193;
        y++;
        y++;
    }
    func_80082AB0(D_8009C0A8[row].unkE, x + 1, y - 2, -1, -1, 20, 0x80, 1, 8);
    func_800788F0(NULL, x, y + func_80048E88()->unk6, 16, entry->unk4, 1, 8, 2);
}

void func_8007DD08(s32 what) {
    s32 place;
    s32 kind;
    s32 row;
    s32 x;
    s32 item;

    place = 0;
    kind = 0;
    item = D_8009F468->unk0[what];
    func_8007D2DC(0);
    row = item - 1;
    if (D_8009F468->unk5 == 2) {
        func_800788F0(D_800A6FE0[0], 35, 53, 16, 0, 1, 8, 2);
        func_800788F0(NULL, 35, 63, 16, 0x2710, 1, 8, 2);
        func_800788F0(D_800A6FE0[1], 164, 53, 16, 0, 1, 8, 2);
        func_800788F0(NULL, 164, 63, 16, 0x2710, 1, 8, 2);
        if (what != 0) {
            x = 164;
            row = item - 5;
            place = 2;
            if (D_8009F468->unk0[what] == 4) {
                kind = 1;
            } else if (D_8009C0A8[row].unk9 != D_8009C0A8[row].unkA) {
                kind = 2;
            }
        } else {
            x = 37;
            place = 1;
            if (D_8009F468->unk0[0] == 0) {
                kind = 1;
            } else if (D_8009C0A8[row].unk9 != D_8009C0A8[row].unkA) {
                kind = 2;
            }
        }
        func_8007D7CC(&D_8009C030[D_8009F924[what]], x, 79, row == 0, 0, 0);
        func_8007D7CC(&D_8009C050[D_8009F926[what]], x, 113, row == 1, 1, 0);
        func_8007D7CC(&D_8009C0A8[2].unk0[D_8009F928[what]], x, 147, row == 2, 2, 0);
    } else {
        if (D_8009F468->unk0[what] == 0) {
            kind = 1;
        } else if (D_8009C0A8[row].unk9 != D_8009C0A8[row].unkA) {
            kind = 2;
        }
        func_800788F0(D_800A6FE0[0], 83, 60, 16, 0, 4, 8, 2);
        func_800788F0(NULL, 83, 68, 16, 0x2710, 4, 8, 2);
        func_8007D7CC(&D_8009C030[D_8009F924[what]], 134, 53, row == 0, 0, 1);
        func_8007D7CC(&D_8009C050[D_8009F926[what]], 134, 95, row == 1, 1, 1);
        func_8007D7CC(&D_8009C0A8[2].unk0[D_8009F928[what]], 134, 137, row == 2, 2, 1);
    }
    func_80078B34(0x2968, 0, place);
    if (row >= 0 && D_8009C0A8[row].unk4[what] > D_8009C0A8[row].unkA) {
        func_80078B34(0x521C, 0, place);
    }
    func_80078B34(0x10CC, 1, place);
    if ((D_8009FA60 >> 9) & 1) {
        switch (kind) {
        case 1:
            func_80078B34(0x297C, 1, place);
            break;
        case 2:
            func_80078B34(0x2972, 1, place);
            break;
        }
    }
}

void func_8007E1A4(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    char text[16];
    s32 width;
    s32 height;
    s32 cursor;
    s32 row;
    s32 itemRow;
    s32 count;
    char *name;
    s32 font;
    UnkStruct_8009C0A8 *choice;
    u8 *chosen;

    cursor = D_8009F468->unk0[D_8009F8B8];
    itemRow = item - 1;
    row = cursor - 1;
    if (D_8009F8B8 == 1) {
        row = cursor - 5;
        itemRow = item - 5;
    }
#ifdef TARGET_PC
    /* (the original reads outside the table while the cursor is on another
       item, and doesn't use what it reads) */
    if ((u32) row >= ARRAY_COUNT(D_8009C0A8)) {
        chosen = NULL;
        choice = NULL;
    } else
#endif
    {
        chosen = D_8009C0A8[row].unk4;
        choice = &D_8009C0A8[row];
    }
    switch (what) {
    case 2:
        func_80046C84(0x46, NULL);
        chosen[D_8009F8B8]--;
        if ((s8) chosen[D_8009F8B8] < choice->unk9) {
            chosen[D_8009F8B8] = choice->unk8 - 1;
        }
        break;
    case 1:
        func_80046C84(0x46, NULL);
        chosen[D_8009F8B8]++;
        if ((s8) chosen[D_8009F8B8] >= choice->unk8) {
            chosen[D_8009F8B8] = choice->unk9;
        }
        break;
    case 0:
        count = D_8009C0A8[itemRow].unkA - D_8009C0A8[itemRow].unk9 + 1;
        if (count > 1) {
            name = func_80089914(D_8009C0A8[itemRow].unkC);
            if (name != NULL) {
                font = -1;
                if (D_8009F8BC != 2) {
                    font = D_8009F8BC;
                    func_80048E28(2);
                }
                func_800492A0(name, &width, &height);
                sprintf(text, " (%d)", count);
                func_800788F0(text, x + width, y, arg3, 0, 1, 8, 2);
                if (font != -1) {
                    func_80048E28(font);
                }
            }
        }
        break;
    }
}

void func_8007E3EC(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    u8 go;

    go = 0;
    switch (what) {
    case 3:
        if (D_8009F468->unk5 == 2) {
            D_8009F8E0[D_8009F8B8] = 1;
            if (D_8009F8E0[0] != 0 && D_8009F8E0[1] != 0) {
                go = 1;
                if (D_8009FA94->unk5C == 1) {
                    D_8009F45A = 2;
                } else {
                    D_8009F45A = 1;
                }
            }
        } else {
            go = 1;
            if (D_8009FA94->unk5C == 1) {
                D_8009F45A = 2;
            } else {
                D_8009F45A = 1;
            }
        }
        if (go) {
            func_8007D2DC(1);
            D_8009FA94->unk28[0] = D_8009C030[D_8009F924[0]].unk0;
            D_8009FA94->unk28[1] = D_8009C050[D_8009F926[0]].unk0;
            D_8009FA94->unk28[2] = D_8009C0A8[2].unk0[D_8009F928[0]].unk0;
            D_8009FA94->unk28[3] = D_8009C030[D_8009F924[1]].unk0;
            D_8009FA94->unk28[4] = D_8009C050[D_8009F926[1]].unk0;
            D_8009FA94->unk28[5] = D_8009C0A8[2].unk0[D_8009F928[1]].unk0;
            D_8009FA10 = 0;
            D_8009FA00 = 5;
        }
        break;
    case 0:
        if (D_8009F468->unk5 == 2) {
            if (D_8009F468->unk0[D_8009F8B8] != item) {
                D_8009F8E0[D_8009F8B8] = 0;
                if (D_8009F8B8 == 1) {
                    D_8009B7D0[4].unk16 = 100;
                } else {
                    D_8009B7D0[0].unk16 = 100;
                }
            }
            if (D_8009F8E0[D_8009F8B8] != 0) {
                if (D_8009F8B8 == 1) {
                    D_8009B7D0[4].unk16 = 110;
                } else {
                    D_8009B7D0[0].unk16 = 110;
                }
            }
        }
        break;
    }
}

void func_8007E67C(s32 what) {
    UnkStruct_8009C0E4 *text;
    UnkStruct_8009C18C *picture;
    u32 i;

    if (what == 0) {
        text = D_8009C0E4;
        for (i = 0; i < 28; i++, text++) {
            func_800788F0(NULL, text->unk2, text->unk4, 16, text->unk0, text->unk5, 8, 2);
        }
        picture = D_8009C18C;
        for (i = 0; i < 5; i++, picture++) {
            func_80082AB0(picture->unk0, picture->unk2, picture->unk4, -1, -1, 20, 0x80, 1, 8);
        }
    }
    func_80078B34(0x6AE, 0, 0);
    func_80078B34(0x10CC, 1, 0);
}

void func_8007E7A8(void) {
    s32 i;

    D_8009FAC4 = 1;
    if (D_8009FA94->unkC == 2) {
        D_800A35F8.unk5 = 0;
    } else {
        D_800A35F8.unk5 = 1;
    }
    func_8007F02C();
    for (i = 0; i < 10; i++) {
        if (i & 1) {
            D_800A3948[i] = D_8009C1BC[(D_800A3938[i] + i) & 7] - 'A';
        } else {
            D_800A3948[i] = D_8009C1AC[(D_800A3938[i] + i) & 0xF] - 'A';
        }
    }
    D_8009F8F8[0] = 0;
    D_8009F92A = 0;
    if (D_8009FA94->unk5C == 1) {
        if (D_8009FA94->unkC == 1) {
            D_800A35F8.unk3 = 9;
        } else {
            D_800A35F8.unk3 = 3;
        }
    } else {
        if (D_8009FA94->unkC == 1) {
            D_800A35F8.unk3 = 1;
        } else {
            D_800A35F8.unk3 = 8;
        }
    }
}

/* The progress as a password's ten numbers. */
void func_8007E8D8(u8 *numbers, u8 unk8C, u8 unk90, u8 unk94, u8 arg4, u8 level, u8 played0, u8 played1, u8 played2, u8 played3,
                   u8 arg10, u8 arg11, u8 played4, u8 arg13) {
    u8 sum;
    u8 sum0;
    u8 sum1;
    u8 sum2;
    u8 sum3;
    s32 extra0;
    s32 extra1;

    sum = level + played0 + played1 + played2 + played3 + played4;
    sum0 = sum & 3;
    sum = unk8C + sum + unk90 + unk94 + arg10 + arg11 + arg13 + arg4;
    sum2 = (sum & 0xF) >> 2;
    sum1 = sum & 3;
    sum3 = sum & 3;
    if (played0 == 10 && played1 == 10 && played2 == 10 && played3 == 10) {
        if (played4 > 5) {
            extra0 = 5;
            extra1 = played4 - 5;
        } else {
            extra0 = played4;
            extra1 = 0;
        }
        played0 += extra0;
        played1 += extra1;
    }
    numbers[0] = sum0 | ((played3 & 3) << 2);
    numbers[1] = (level & 3) | (unk8C << 2);
    numbers[2] = sum3 | ((played0 & 3) << 2);
    numbers[3] = ((level >> 2) & 3) | (arg4 << 2);
    numbers[4] = played1;
    numbers[5] = unk90 | ((played3 >> 1) & 6);
    numbers[6] = played2;
    numbers[7] = arg10 | (arg11 << 1) | (unk94 << 2);
    numbers[8] = ((played0 >> 2) & 3) | (sum2 << 2);
    numbers[9] = arg13 | (sum1 << 1);
}

/* What a password says, if it is one. */
u8 func_8007EA78(void) {
    u8 numbers[10];
    u32 i;
    u32 j;
    u8 letter;
    s8 valid;
    s8 sum0;
    s8 sum1;
    s8 sum2;
    u8 unk8C;
    u8 unk90;
    u8 unk94;
    u8 flag0;
    s8 flag1;
    s8 flag2;
    s8 flag3;
    s8 level;
    s8 played0;
    s8 played1;
    s8 played2;
    s8 played3;
    s8 played4;
    s32 sum;

    played4 = 0;
    valid = 0;
    do {
        for (i = 0; i < 10; i++) {
            letter = D_800A3948[i] + 'A';
            if (i & 1) {
                for (j = 0; j < 8; j++) {
                    if (letter == D_8009C1BC[j]) {
                        numbers[i] = (j - i) & 7;
                        break;
                    }
                }
                if (j == 8) {
                    break;
                }
            } else {
                for (j = 0; j < 16; j++) {
                    if (letter == D_8009C1AC[j]) {
                        numbers[i] = (j - i) & 0xF;
                        break;
                    }
                }
                if (j == 16) {
                    break;
                }
            }
        }
        if (i < 10) {
            break;
        }
        sum0 = numbers[0] & 3;
        level = numbers[1] & 3;
        sum1 = (numbers[9] >> 1) & 3;
        sum2 = (numbers[2] & 3) | (numbers[8] & 0xC);
        unk8C = (numbers[1] >> 2) & 1;
        unk90 = numbers[5] & 1;
        unk94 = (numbers[7] >> 2) & 1;
        level |= (numbers[3] & 3) << 2;
        played1 = numbers[4];
        flag0 = (numbers[3] >> 2) & 1;
        played0 = ((numbers[2] >> 2) & 3) | ((numbers[8] & 3) << 2);
        played2 = numbers[6];
        played3 = ((numbers[0] >> 2) & 3) | ((numbers[5] << 1) & 0xC);
        flag1 = numbers[7] & 1;
        flag2 = (numbers[7] >> 1) & 1;
        flag3 = numbers[9] & 1;
        if (played0 >= 10 && played1 >= 10 && played2 == 10 && played3 == 10) {
            played4 = played0 + (played1 - 20);
            played1 = played0 = 10;
        }
        level = CLAMP(level, 0, 8);
        played0 = CLAMP(played0, 0, 10);
        played1 = CLAMP(played1, 0, 10);
        played2 = CLAMP(played2, 0, 10);
        played3 = CLAMP(played3, 0, 10);
        played4 = CLAMP(played4, 0, 10);
        sum = level + played0 + played1 + played2 + played3 + played4;
        if (sum0 != (sum & 3)) {
            break;
        }
        sum = sum + unk8C + unk90 + unk94 + flag1 + flag2 + flag3 + flag0;
        if (sum1 != (sum & 3) || sum2 != (sum & 0xF)) {
            break;
        }
        if (unk8C != 0) {
            D_8009FA94->unk8C = unk8C;
        }
        if (unk90 != 0) {
            D_8009FA94->unk90 = unk90;
            D_8009FA94->unk94 = unk94;
        }
        if (flag0 != 0) {
            D_8009F3C0 = flag0;
        }
        if (flag1 != 0) {
            D_8009F3C1 = flag1;
        }
        if (flag2 != 0) {
            D_8009F3C3 = flag2;
        }
        if (flag3 != 0) {
            D_8009F3C4 = flag3;
        }
        D_8009F458[0] = level;
        D_8009F3F1 = level;
        D_8009B4E4[D_8009B72C[0]].unk1F = played0;
        D_8009B4E4[D_8009B72C[1]].unk1F = played1;
        D_8009B4E4[D_8009B72C[2]].unk1F = played2;
        D_8009B4E4[D_8009B72C[3]].unk1F = played3;
        D_8009B4E4[D_8009B72C[4]].unk1F = played4;
        D_8009B4E4[D_8009B72C[0]].unk20 = played0;
        D_8009B4E4[D_8009B72C[1]].unk20 = played1;
        D_8009B4E4[D_8009B72C[2]].unk20 = played2;
        D_8009B4E4[D_8009B72C[3]].unk20 = played3;
        D_8009B4E4[D_8009B72C[4]].unk20 = played4;
        func_80077FFC();
        if (D_8009FA94->unk5C == 1) {
            func_80077708();
        } else {
            func_800776B8();
            D_8009F882 = CLAMP(D_8009F458[0], 0, 7);
            D_8009F881 = 0;
            D_8009F880 = D_8009F882;
        }
        func_8007A168();
        valid = 1;
    } while (0);
    return valid;
}

void func_8007F02C(void) {
    func_8007E8D8(D_800A3938, D_8009FA94->unk8C, D_8009FA94->unk90, D_8009FA94->unk94, D_8009F3C0, D_8009F458[0],
                  D_8009B4E4[D_8009B72C[0]].unk1F, D_8009B4E4[D_8009B72C[1]].unk1F, D_8009B4E4[D_8009B72C[2]].unk1F,
                  D_8009B4E4[D_8009B72C[3]].unk1F, D_8009F3C1, D_8009F3C3, D_8009B4E4[D_8009B72C[4]].unk1F, D_8009F3C4);
}

/* Draws the password. */
void func_8007F128(s32 x, s32 y, s32 colour, s32 font, s32 alignX, s32 alignY) {
    char text[12];
    u32 i;

    for (i = 0; i < 10; i++) {
        if (i & 1) {
            text[i] = D_8009C1BC[(D_800A3938[i] + i) & 7];
        } else {
            text[i] = D_8009C1AC[(D_800A3938[i] + i) & 0xF];
        }
    }
    text[i] = 0;
    func_800788F0(text, x, y, colour, 0, alignX, alignY, font);
}

void func_8007F1F8(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    char text[2];
    s32 width;
    s32 height;
    s32 player;
    s32 cell;
    s32 cellHeight;
    s32 x1;
    s32 y1;
    s32 left;
    s32 top;
    s32 i;
    s32 shade;
    u16 colour;

    player = D_8009F8B8;
    switch (what) {
    case 3:
        if (func_8007EA78() == 0) {
            D_8009F92A = 0x3AAC;
            func_80046C84(0x4C, NULL);
        } else {
            func_80046C84(0x4D, NULL);
            func_80078740();
        }
        break;
    case 4:
        D_8009F92A = 0;
        func_80046C84(0x46, NULL);
        i = D_8009F8F8[0];
        if (D_800A3948[i] == 0) {
            D_800A3948[i] = 25;
        } else {
            D_800A3948[i]--;
        }
        break;
    case 5:
        D_8009F92A = 0;
        func_80046C84(0x46, NULL);
        i = D_8009F8F8[0];
        D_800A3948[i]++;
        if (D_800A3948[i] > 25) {
            D_800A3948[i] = 0;
        }
        break;
    case 1:
        D_8009F92A = 0;
        if (++D_8009F8F8[0] > 9) {
            D_8009F8F8[0] = 0;
        }
        func_80046C84(0x47, NULL);
        break;
    case 2:
        D_8009F92A = 0;
        if (--D_8009F8F8[0] < 0) {
            D_8009F8F8[0] = 9;
        }
        func_80046C84(0x47, NULL);
        break;
    case 0:
        if (D_8009F92A != 0) {
            func_800493C0(17, 31, 10, 10);
            func_800788F0(NULL, 160, 130, 17, D_8009F92A, 4, 8, 1);
        }
        if ((D_8009FA60 >> 9) & 1) {
            func_80078B34(0x6E5, 0, 0);
            func_80078B34(0x6E0, 1, 0);
        } else {
            func_80078B34(0x3AA2, 0, 0);
            func_80078B34(0x10CC, 1, 0);
        }
        func_800788F0(NULL, 160, 60, 16, 0x3A98, 4, 8, 1);
        func_800788F0(NULL, 160, 162, 16, 0x3AB6, 4, 8, 2);
        func_8007F128(160, 173, 15, 2, 4, 8);
        top = 100;
        cell = func_80048E88()->unk8;
        cellHeight = func_80048E88()->unk6;
        text[1] = 0;
        left = x - (cell + 1) * 5;
        for (i = 0; i < 10; i++) {
            text[0] = D_800A3948[i] + 'A';
            func_800492A0(text, &width, &height);
            if (i == D_8009F8F8[player]) {
                shade = D_8009F3F8[(D_8009FA60 >> 4) & 7] + 0x80;
                func_80082EF0(left, top + cellHeight + 2, cell, 2, 10, shade, shade, shade);
                colour = 8;
            } else {
                colour = 15;
            }
            func_80049100(text, left + (cell - width) / 2, top, colour);
            left += cell + 1;
        }
        break;
    }
}

s32 func_8007F5C8(s32 arg0) {
    return 2;
}

void func_8007F5D0(void) {
    if (D_8009FAC4 == 0 && D_8009FA10 != 0) {
        func_80078650(&D_800A3838, 1);
    } else {
        func_80078650(&D_800A3808, 1);
    }
}

void func_8007F618(void) {
    func_80046C84(0x49, NULL);
    D_8009F3E8 = 0;
    func_8007F5D0();
}

void func_8007F648(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    if (what == 3) {
        D_8009F3E8 = 1;
        func_8007F5D0();
    }
}

void func_8007F678(void) {
    D_8009F468->unk0[0] = 2;
}

/* Two sums over some bytes. */
void func_8007F688(u8 *data, u32 size, s32 *sum, s32 *hash) {
    u32 i;

    *sum = 0;
    *hash = 0;
    for (i = 0; i < size; i++, data++) {
        *sum += *data + i;
        *hash = ((*data ^ *hash) << 1) + i;
    }
}

void func_8007F6E0(void) {
    u32 i;

    func_8007F688((u8 *) &D_8009F92C->unk20C.unk200, sizeof(D_8009F92C->unk20C.unk200), &D_8009F92C->unk20C.unk210, &D_8009F92C->unk20C.unk214);
    for (i = 0; i < 10; i++) {
        func_8007F688((u8 *) &D_8009F92C->unk20C.unk218[i].unk0, sizeof(D_8009F92C->unk20C.unk218[i].unk0), &D_8009F92C->unk20C.unk218[i].unk68,
                      &D_8009F92C->unk20C.unk218[i].unk6C);
    }
}

s32 func_8007F750(void) {
    u32 i;
    s32 good;

    good = 1;
    if (func_8007F824((u8 *) &D_8009F92C->unk20C.unk200, sizeof(D_8009F92C->unk20C.unk200), D_8009F92C->unk20C.unk210, D_8009F92C->unk20C.unk214, 0) != 0) {
        D_8009F92C->unk923 = 1;
    } else {
        good = 0;
        D_8009F92C->unk923 = 0;
    }
    for (i = 0; i < 10; i++) {
        if (func_8007F824((u8 *) &D_8009F92C->unk20C.unk218[i].unk0, sizeof(D_8009F92C->unk20C.unk218[i].unk0), D_8009F92C->unk20C.unk218[i].unk68,
                          D_8009F92C->unk20C.unk218[i].unk6C, 1) == 0) {
            good = 0;
        }
    }
    return good;
}

s32 func_8007F824(u8 *data, u32 size, s32 sum, s32 hash, s32 clear) {
    s32 newSum;
    s32 newHash;

    func_8007F688(data, size, &newSum, &newHash);
    if (sum == newSum && hash == newHash) {
        return 1;
    }
    if (clear != 0) {
        func_8001E4C0(data, 0, size);
    }
    return 0;
}

static u8 D_8009F496 = 0; /* 1: the card is watched (func_8007FA88) */

void func_8007F8BC(void) {
    D_8009F464 = 2;
}

s32 func_8007F8CC(void) {
    return D_8009F464 != 2;
}

void func_8007F8E0(void) {
    D_8009F92C->unk921 = 0;
    D_8009F8BD = 0;
    D_8009F8BE = 0;
}

void func_8007F8FC(void) {
    func_8007FA88();
    func_8007F8E0();
    D_8009F8BD = 0;
    D_8009F8BE = 0;
    D_8009F92C->unk942 = 0;
    D_8009F92C->unk944 = 0;
    func_800776B8();
}

void func_8007F93C(void) {
    D_8009F92C->unk93D = 0;
    D_8009F92C->unk93F = 0;
    D_8009F92C->unk940 = 1;
    func_8007FA88();
    D_8009F92C->unk921 = 1;
    D_8009F8BD = 0;
    D_8009F8BE = 0;
    D_8009F92C->unk942 = 0;
    D_8009F92C->unk944 = 0;
    func_8007F02C();
    if (D_8009FA94->unkC == 2) {
        D_800A36B8.unk5 = 0;
    } else {
        D_800A36B8.unk5 = 1;
    }
}

void func_8007F9CC(void) {
    D_8009F92C = ALLOC(UnkStruct_8009F92C, 2);
    func_8001E4C0(D_8009F92C, 0, sizeof(UnkStruct_8009F92C));
    D_8009F92C->unk208 = 3;
#if VERSION_US
    D_8009F92C->unk945 = 2;
#elif VERSION_EU
    if (D_800A0188_eu == 4) {
        D_8009F92C->unk945 = 2;
    } else {
        D_8009F92C->unk945 = 0;
    }
#else
    D_8009F92C->unk945 = 0;
#endif
    D_8009F92C->unk904 = ALLOC_SIZES(func_80020610(), PSX_SIZEOF(UnkStruct_8009AB08), 2);
    D_8009F92C->unk200 = 1;
    func_80020618(0, D_8009F92C->unk904);
}

void func_8007FA48(void) {
    func_80020600();
    func_800181D4(D_8009F92C->unk904);
    func_800181D4(D_8009F92C);
}

void func_8007FA88(void) {
    func_800206D0();
    D_8009F92C->unk208 = -43;
    D_8009F92C->unk200 = 6;
    D_8009F92C->unk203 = 6;
    D_8009F496 = 1;
}

void func_8007FACC(void) {
    if (D_8009F496 != 0) {
        D_8009F8BD = 1;
        D_8009F8BE = 1;
        func_8002078C();
        D_8009F496 = 0;
    }
}

/* What the memory card is doing, and what to do next. */
s32 func_8007FB04(void) {
    s32 state;

    state = func_800207B4(0);
    if (state != D_8009F92C->unk208) {
        if (D_8009F468 != NULL && D_8009F468 != &D_800A36E8 && D_8009F468 != &D_800A36B8) {
            func_80078740();
        }
        D_8009F92C->unk203 = D_8009F92C->unk200;
        D_8009F92C->unk204 = D_8009F92C->unk201;
        if (state >= 0) {
            D_8009F92C->unk200 = 2;
            D_8009F92C->unk201 = 0;
            D_8009F92C->unk202 = 0;
            D_8009F8BD = 1;
            D_8009F8BE = 1;
            if (D_8009F92C->unk203 == 2 && (D_8009F92C->unk204 == 1 || D_8009F92C->unk204 == 2 || D_8009F92C->unk204 == 3)) {
                if (func_8001F37C() != 0) {
                    if (D_8009F92C->unk922 != 0) {
                        D_8009F92C->unk922--;
                        if (D_8009F92C->unk204 == 2) {
                            func_80080B70();
                        } else if (D_8009F92C->unk204 == 3) {
                            func_8008204C();
                        } else {
                            func_80081204();
                        }
                    } else {
                        D_8009F92C->unk202 = 3;
                    }
                } else if (D_8009F92C->unk204 == 1 || D_8009F92C->unk204 == 2) {
                    D_8009F92C->unk202 = 2;
                    D_8009F92C->unk205 = 1;
                    if (D_8009F92C->unk204 == 1) {
                        if (func_8007F750() != 0) {
                            func_80080010();
                            if (D_8009F92C->unk20C.unk200.unk0 != 1) {
                                D_8009F92C->unk205 = 3;
                                D_8009F92C->unk942 = 14290;
                            }
                            if (D_8009F464 == 2) {
                                func_80080AD4();
                                D_8009F464 = 3;
                            }
                        } else {
                            D_8009F92C->unk205 = 2;
                            D_8009F8BD = 0;
                        }
                    } else {
                        D_8009F92C->unk942 = 14240;
                    }
                }
            }
            if (D_8009F92C->unk202 == 0) {
                if (func_80020C90(SAVE_NAME) != 0) {
                    func_80081204();
                } else if (func_80020E68(sizeof(D_8009F92C->unk20C)) == 0) {
                    D_8009F8BD = 0;
                    D_8009F92C->unk206 = 1;
                } else {
                    func_8001E4C0(&D_8009F92C->unk20C, 0, sizeof(D_8009F92C->unk20C));
                    func_80080010();
                    if (D_8009F92C->unk921 == 0) {
                        D_8009F8BD = 0;
                    }
                }
            }
        } else {
            D_8009F92C->unk205 = 0;
            D_8009F92C->unk206 = 0;
            switch (state) {
            default:
                D_8009F92C->unk200 = 0;
                D_8009F92C->unk201 = 0;
                D_8009F92C->unk207 = 0;
                D_8009F8BD = 0;
                D_8009F8BE = 1;
                D_8009F92C->unk942 = 0;
                func_80082020();
                D_8009F8C0[0] = 0;
                break;
            case -1:
                D_8009F92C->unk200 = 3;
                D_8009F92C->unk202 = 0;
                D_8009F92C->unk201 = 0;
                D_8009F92C->unk207 = 0;
                func_80078650(&D_800A3718, 1);
                D_8009F468->unk0[0] = 1;
                D_8009F8BD = 1;
                D_8009F8BE = 1;
                D_8009F92C->unk942 = 0;
                func_80082020();
                D_8009F8C0[0] = 0;
                break;
            case -2:
                D_8009F92C->unk200 = 1;
                D_8009F92C->unk202 = 0;
                D_8009F92C->unk201 = 0;
                D_8009F92C->unk207 = 0;
                D_8009F8BD = 0;
                D_8009F8BE = 0;
                D_8009F92C->unk942 = 0;
                func_80082020();
                D_8009F8C0[0] = 0;
                break;
            case -4:
                D_8009F92C->unk200 = 2;
                D_8009F92C->unk201 = 1;
                D_8009F92C->unk207 = 0;
                D_8009F8BD = 0;
                D_8009F8BE = 0;
                D_8009F92C->unk942 = 0;
                func_80082020();
                D_8009F8C0[0] = 0;
                break;
            case -5:
                D_8009F92C->unk200 = 2;
                if (D_8009F92C->unk207 != 0) {
                    D_8009F92C->unk201 = 3;
                } else {
                    D_8009F92C->unk201 = 2;
                }
                D_8009F92C->unk207 = 0;
                D_8009F8BD = 0;
                D_8009F8BE = 0;
                D_8009F92C->unk942 = 0;
                D_8009F8C0[0] = 0;
                break;
            case -6:
                D_8009F92C->unk200 = 3;
                D_8009F92C->unk202 = 0;
                D_8009F92C->unk201 = 3;
                D_8009F92C->unk207 = 1;
                D_8009F8BD = 0;
                D_8009F8BE = 0;
                func_80082020();
                D_8009F92C->unk942 = 0;
                D_8009F8C0[0] = 0;
                break;
            }
        }
        D_8009F92C->unk208 = state;
    }
    return state;
}

void func_80080010(void) {
    func_800787D8(0, 1, 0);
}

/* The memory card's screen: how the card is, the games on it, and the one
   chosen's names and missions. */
void func_80080038(s32 what) {
    char number[8];
    UnkStruct_80080B70 *save;
    UnkStruct_8009B4E4 *mission;
    char *first;
    char *name;
    s8 *missions;
    u16 text;
    u16 id;
    s32 y;
    s32 current;
    u8 last;
    u8 played;
    s32 level;
    s32 count;
    s32 i;

    text = 0;
    if (what != 0) {
        return;
    }
    func_8007FB04();
    func_80082AB0(9, 36, 52, -1, -1, 500, 0x80, 1, 8);
    func_80082EF0(37, 155, 103, 2, 10, 0x60, 0xC0, 0xFF);
    func_80082AB0(8, 147, 52, -1, -1, 500, 0x80, 1, 8);
    if (D_8009F468 == &D_800A3718) {
        func_80078B34(0x44C, 0, 0);
        func_80078B34(0x10CC, 1, 0);
    } else if (D_8009F8BD != 0 && D_8009F468->unk0[0] < 10) {
        if (D_8009F92C->unk921 == 0) {
            func_80078B34(0x44C, 0, 0);
            if (D_8009F92C->unk20C.unk218[D_8009F468->unk0[0]].unk0.unk4[0] != 0) {
                if ((D_8009FA60 >> 9) & 1) {
                    func_80078B34(0x3912, 0, 0);
                }
                func_80078B34(0x3908, 1, 0);
            } else {
                func_80078B34(0x3908, 1, 0);
            }
        } else if (D_8009F8C0[0] != 0) {
            if ((D_8009FA60 >> 9) & 1) {
                func_80078B34((D_8009FA60 >> 10) & 1 ? 0x6E5 : 0x6D6, 0, 0);
                func_80078B34(0x6E0, 1, 0);
            } else {
                func_80078B34(0x3926, 0, 0);
                func_80078B34(0x10CC, 1, 0);
            }
        } else {
            func_80078B34(0x391C, 0, 0);
            func_80078B34(0x3908, 1, 0);
        }
    }
    switch (D_8009F92C->unk200) {
    case 1:
    case 6:
        text = 14120;
        break;
    case 0:
        if (D_8009F92C->unk203 == 3 && (D_8009F92C->unk204 == 3 || D_8009F92C->unk204 == 4)) {
            text = 14130;
            func_80078B34(0x3908, 1, 0);
        } else if (D_8009F92C->unk204 == 2) {
            text = 14140;
            func_80078B34(0x3908, 1, 0);
        } else if (D_8009F92C->unk204 == 1) {
            text = 14150;
            func_80078B34(0x3908, 1, 0);
        } else {
            text = 14160;
            func_80078B34(0x3908, 1, 0);
        }
        break;
    case 2:
        if (D_8009F92C->unk921 == 0) {
            if (D_8009F92C->unk201 == 1) {
                text = 14170;
            } else {
                switch (D_8009F92C->unk205) {
                case 1:
                    break;
                case 2:
                    text = 14190;
                    func_80078B34(0x3908, 1, 0);
                    break;
                case 3:
                    break;
                case 0:
                default:
                    text = 14210;
                    func_80078B34(0x3908, 1, 0);
                    break;
                }
            }
        } else if (D_8009F92C->unk201 == 1) {
            text = 14170;
        } else if (D_8009F92C->unk201 == 2) {
            text = 14230;
        } else if (D_8009F92C->unk204 == 2) {
            if (D_8009F92C->unk202 != 2) {
                text = 14140;
                func_80078B34(0x3908, 1, 0);
            }
        } else if (D_8009F92C->unk206 != 0) {
            text = 14260;
            func_80078B34(0x3908, 1, 0);
        } else {
            switch (D_8009F92C->unk205) {
            case 1:
                break;
            case 2:
                text = 14280;
                func_80078B34(0x3908, 1, 0);
                break;
            case 3:
                break;
            case 0:
            default:
                D_8009F92C->unk942 = 14300;
                break;
            }
        }
        break;
    case 3:
        switch (D_8009F92C->unk201) {
        case 3:
            text = 14310;
            break;
        case 4:
            text = 14130;
            break;
        case 0:
            text = 14330;
            break;
        }
        break;
    case 5:
        text = 14340;
        break;
    case 4:
        text = 14350;
        func_800788F0(NULL, 87, 108, 16, 14360, 4, 8, D_8009F92C->unk945);
        func_80078B34(0x3908, 1, 0);
        break;
    }
    if (text != 0) {
        func_800788F0(NULL, 87, 90, 16, text, 4, 8, D_8009F92C->unk945);
    }
    if (D_8009F92C->unk942 != 0) {
        if (D_8009F92C->unk942 == 14430) {
            D_8009F92C->unk944 = 1;
        }
        func_800788F0(NULL, 87, 163, 16, D_8009F92C->unk942, 4, 8, D_8009F92C->unk945);
    }
    if (D_8009F8BD != 0 && D_8009F468 != &D_800A3718 && D_8009F468->unk0[0] < 10) {
        save = &D_8009F92C->unk20C.unk218[D_8009F468->unk0[0]];
        if (save->unk0.unk4[0] != 0) {
            if (D_8009F92C->unk942 == 0) {
                first = save->unk0.unk1C[0];
                if (save->unk0.unk4C == 2) {
                    name = save->unk0.unk1C[1];
                    y = 156;
                } else {
                    name = NULL;
                    y = 161;
                }
                func_800788F0(first, 87, y, 16, 0, 4, 8, 0);
                y += 10;
                if (name != NULL) {
                    func_800788F0(name, 87, y, 16, 0, 4, 8, 0);
                    y += 10;
                }
                switch (save->unk0.unk3E) {
                case 2:
                    level = 0;
                    break;
                case 1:
                    level = 1;
                    break;
                case 0:
                    level = 2;
                    break;
                case 3:
                    level = 3;
                    break;
                default:
                    level = -1;
                    break;
                }
                if (level != -1) {
                    func_800788F0(NULL, 87, y, 16, D_8009C1C4[level], 4, 8, 0);
                }
            }
            if (save->unk0.unk44 == 1) {
                missions = D_8009B72C;
                current = 0;
                if (save->unk0.unk40[0] == 10 && save->unk0.unk40[1] == 10 && save->unk0.unk40[2] == 10 &&
                    save->unk0.unk40[3] == 10) {
                    last = 4;
                } else {
                    last = 3;
                }
            } else {
                current = save->unk0.unk34;
                missions = D_8009B724;
                last = CLAMP(current, 0, 7);
            }
            count = last + 1;
            for (i = 0; i < count; i++) {
                mission = &D_8009B4E4[missions[i]];
                if (i == current && save->unk0.unk44 == 0) {
                    func_800788F0(NULL, 151, 177, 16, mission->unk10, 1, 8, 2);
                }
                if (i < current) {
                    id = mission->unk12;
                } else {
                    id = mission->unk14;
                }
                if (save->unk0.unk44 == 1) {
                    if (i == 4) {
                        sprintf(number, "%d", CLAMP(save->unk0.unk4A + 1, 1, 10));
                        played = save->unk0.unk4A;
                    } else {
                        sprintf(number, "%d", CLAMP(save->unk0.unk40[i] + 1, 1, 10));
                        played = save->unk0.unk40[i];
                    }
                    if (played == 10) {
                        id = mission->unk12;
                    }
                    func_800788F0(number, mission->unk1C, mission->unk1E, 16, 0, 4, 0x20, 0);
                }
                func_80082AB0(id, mission->unk16, mission->unk18, -1, -1, 15, 0x80, 1, 8);
            }
        }
    }
    if (D_8009F92C->unk944 != 0) {
        func_800788F0(NULL, 160, 27, 16, 15030, 4, 8, 2);
        func_8007F128(160, 37, 15, 2, 4, 8);
    }
}

/* Sets the options as saved. */
void func_80080984(UnkStruct_80080A5C *options, u8 arg1) {
    func_800451B4(options->unk7);
    func_800451F8(options->unk4);
    func_80045238(options->unk5);
    func_80045294(options->unk6);
    func_8001EC04(0, options->unkA[0]);
    func_8001EC04(1, options->unkA[1]);
    func_8007BFCC(0, options->unk8[0]);
    func_8007BFCC(1, options->unk8[1]);
    if (port_match_shared(func_80045288()) == 0) {
        if (func_8002A58C() == 1) {
            func_80024630(0);
        }
    } else if (func_8002A58C() == 0) {
        func_8002A16C(1);
    }
#if VERSION_EU
    if (arg1) {
        D_800A0188_eu = options->unkC;
    } else if (options->unkD == 3 && D_800A0204_eu != options->unkD) {
        func_800780C0(3);
    }
#endif
}

/* The options, to save them. */
void func_80080A5C(UnkStruct_80080A5C *options) {
    options->unk4 = func_8004522C();
    options->unk5 = func_80045288();
    options->unk6 = func_800452C8();
    options->unk7 = func_800451E0();
    options->unkA[0] = func_8001EB2C(0);
    options->unkA[1] = func_8001EB2C(1);
    options->unk8[0] = D_8009FA98[0];
    options->unk8[1] = D_8009FA98[1];
#if VERSION_EU
    options->unkC = D_800A0188_eu;
    options->unkD = D_800A0204_eu;
#endif
}

void func_80080AD4(void) {
    if (D_8009F92C->unk923 != 0) {
        func_80080984(&D_8009F92C->unk20C.unk200, 1);
    }
}

void func_80080B08(void) {
    func_8007FB04();
    switch (D_8009F92C->unk200) {
    case 6:
    case 1:
        break;
    case 2:
        if (D_8009F92C->unk201 == 1) {
            break;
        }
    default:
        D_8009F464 = 3;
        break;
    }
}

/* Saves the game in the place unk924. */
void func_80080B70(void) {
    char *title;
    u32 i;

    title = func_80089914(14020);
    if (title != NULL) {
        func_800822CC(title);
    }
    func_8001E318(&D_8009F92C->unk20C, &D_8009F92C->unk0, sizeof(D_8009F92C->unk0));
    D_8009F92C->unk20C.unk200.unk0 = 1;
    func_80080A5C(&D_8009F92C->unk20C.unk200);
    func_80080A5C(&SAVE.unk50);
    strcpy(SAVE.unk1C[0], D_800A6FE0[0]);
    strcpy(SAVE.unk1C[1], D_800A6FE0[1]);
    SAVE.unk35 = D_8009FA94->unk8C;
    SAVE.unk36 = D_8009FA94->unk90;
    SAVE.unk37 = D_8009FA94->unk94;
    SAVE.unk38 = D_8009FA94->unk28[0];
    SAVE.unk39 = D_8009FA94->unk28[3];
    SAVE.unk3A = D_8009FA94->unk28[1];
    SAVE.unk3B = D_8009FA94->unk28[4];
    SAVE.unk3C = D_8009FA94->unk28[2];
    SAVE.unk3D = D_8009FA94->unk28[5];
    SAVE.unk3E = D_8009FA94->unk8;
    SAVE.unk3F = D_8009FA94->unk98;
    SAVE.unk4C = D_8009FA94->unkC;
    SAVE.unk44 = D_8009FA94->unk5C;
    SAVE.unk45 = D_8009F3C0;
    SAVE.unk46 = D_8009F3E6;
    SAVE.unk47 = D_8009F3E7;
    SAVE.unk48 = D_8009F3C1;
    SAVE.unk49 = D_8009F3C3;
    SAVE.unk4B = D_8009F3C4;
    SAVE.unk4A = D_8009B4E4[D_8009B72C[4]].unk1F;
    for (i = 0; i < 4; i++) {
        SAVE.unk40[i] = D_8009B4E4[D_8009B72C[i]].unk1F;
    }
    SAVE.unk34 = D_8009F458[0];
    D_8009F3F1 = D_8009F458[0];
    strcpy(SAVE.unk4, D_8009F92C->unk925);
    func_8007F6E0();
    D_8009F92C->unk922 = 3;
    D_8009F92C->unk201 = 2;
    D_8009F92C->unk202 = 1;
    D_8009F8BD = 0;
    D_8009FAC4 = 1;
    D_8009F8BE = 0;
    D_8009B4E4[D_8009B72C[0]].unk20 = D_8009B4E4[D_8009B72C[0]].unk1F;
    D_8009B4E4[D_8009B72C[1]].unk20 = D_8009B4E4[D_8009B72C[1]].unk1F;
    D_8009B4E4[D_8009B72C[2]].unk20 = D_8009B4E4[D_8009B72C[2]].unk1F;
    D_8009B4E4[D_8009B72C[3]].unk20 = D_8009B4E4[D_8009B72C[3]].unk1F;
    D_8009B4E4[D_8009B72C[4]].unk20 = D_8009B4E4[D_8009B72C[4]].unk1F;
    while (func_80020FDC(SAVE_NAME, (u8 *) &D_8009F92C->unk20C, sizeof(D_8009F92C->unk20C), 0) == 0) {
        if (D_8009F92C->unk922 != 0) {
            D_8009F92C->unk922--;
            continue;
        }
        D_8009F92C->unk200 = 2;
        D_8009F92C->unk201 = 0;
        D_8009F92C->unk204 = 2;
        D_8009F92C->unk202 = 3;
        D_8009F8BD = 1;
        D_8009F8BE = 1;
        break;
    }
}

/* Loads the games. */
void func_80081204(void) {
    D_8009F92C->unk922 = 3;
    D_8009F92C->unk201 = 1;
    D_8009F92C->unk202 = 1;
    D_8009F8BD = 0;
    D_8009F8BE = 0;
    func_80020D3C(SAVE_NAME, (u8 *) &D_8009F92C->unk20C, sizeof(D_8009F92C->unk20C));
}

/* A place for a game on the memory card: chosen, loads it, or saves there
   once it has its name. */
void func_8008125C(s32 what, s32 x, s32 y, s32 colour, s32 item) {
    char number[8];
    s32 cell;
    s32 cellHeight;
    s32 width;
    s32 height;
    s32 player;
    s32 i;
    s32 extras;
    s32 count;
    s32 shade;
    s32 left;
    s32 top;
    s32 textColour;
    s8 level;
    s8 last;
    u8 *numbers;
    char *text;
    char *name;

    player = D_8009F8B8;
    if (D_8009F8BD == 0 || D_8009F8BE == 0) {
        return;
    }
    switch (what) {
    case 3:
        D_8009F92C->unk942 = 0;
        D_8009F92C->unk924 = item;
        if (D_8009F92C->unk921 == 1) {
            if (D_8009F8C0[player] != 0) {
                D_8009F8C0[player] = 0;
                func_8007AA9C(D_8009F92C->unk925, D_800A3928[player], 8, D_8009F878);
                func_80080B70();
                return;
            }
            if (SAVE.unk4[0] == 0) {
                extras = D_8009FA94->unk8C != 0;
                if (D_8009FA94->unk90 != 0) {
                    extras++;
                }
                if (D_8009FA94->unk94 != 0) {
                    extras++;
                }
                if (extras != 0) {
                    sprintf(number, "%d", extras);
                } else {
                    strcpy(number, " ");
                }
                count = 0;
                if (D_8009FA94->unk5C == 1) {
                    for (i = 0; i < 4; i++) {
                        count += CLAMP(D_8009B4E4[D_8009B72C[i]].unk1F + 1, 1, 10);
                    }
                    count += CLAMP(D_8009B4E4[D_8009B72C[4]].unk1F + 1, 1, 10);
                    text = func_80089914(21200);
                    if (text != NULL && strlen(text) < 5) {
                        sprintf(D_8009F92C->unk925, "%s %02d%s", text, count, number);
                    } else {
                        sprintf(D_8009F92C->unk925, "SKY %02d%s", count, number);
                    }
                } else {
                    text = func_80089914(14440);
                    if (text != NULL && strlen(text) < 7) {
                        sprintf(D_8009F92C->unk925, "%s%d%s", text, D_8009F882 + 1, number);
                    } else {
                        sprintf(D_8009F92C->unk925, "Zone%d%s", D_8009F882 + 1, number);
                    }
                }
            } else {
                strcpy(D_8009F92C->unk925, SAVE.unk4);
            }
#if VERSION_EU
            if (SAVE.unk50.unkD == 3 && D_800A0204_eu != 3) {
                func_800780C0(3);
            }
#endif
            D_8009F8F8[player] = 0;
            func_8007A9D0(D_8009F92C->unk925, D_800A3928[player], 8, D_8009F878, D_8009F87C);
            if (SAVE.unk4[0] != 0) {
                D_8009F92C->unk200 = 5;
                D_8009F92C->unk201 = 0;
                D_8009F92C->unk204 = 0;
                func_80078650(&D_800A3718, 1);
                D_8009F468->unk0[0] = 1;
            } else {
                D_8009F8C0[player] = 1;
            }
        } else if (D_8009F92C->unk20C.unk218[item].unk0.unk4[0] != 0) {
            func_80080984(&SAVE.unk50, 0);
            strcpy(D_800A6FE0[0], SAVE.unk1C[0]);
            strcpy(D_800A6FE0[1], SAVE.unk1C[1]);
            if (SAVE.unk35 != 0) {
                D_8009FA94->unk8C = SAVE.unk35;
            }
            if (SAVE.unk36 != 0) {
                D_8009FA94->unk90 = SAVE.unk36;
            }
            if (SAVE.unk37 != 0) {
                D_8009FA94->unk94 = SAVE.unk37;
            }
            D_8009FA94->unk28[0] = SAVE.unk38;
            D_8009FA94->unk28[3] = SAVE.unk39;
            D_8009FA94->unk28[1] = SAVE.unk3A;
            D_8009FA94->unk28[4] = SAVE.unk3B;
            D_8009FA94->unk28[2] = SAVE.unk3C;
            D_8009FA94->unk28[5] = SAVE.unk3D;
            D_8009FA94->unk8 = SAVE.unk3E;
            D_8009FA94->unk98 = SAVE.unk3F;
            D_8009FA94->unkC = SAVE.unk4C;
            D_8009FA94->unk5C = SAVE.unk44;
            D_8009F3E6 = SAVE.unk46;
            D_8009F3E7 = SAVE.unk47;
            if (SAVE.unk45 != 0) {
                D_8009F3C0 = SAVE.unk45;
            }
            if (SAVE.unk48 != 0) {
                D_8009F3C1 = SAVE.unk48;
            }
            if (SAVE.unk49 != 0) {
                D_8009F3C3 = SAVE.unk49;
            }
            if (SAVE.unk4B != 0) {
                D_8009F3C4 = SAVE.unk4B;
            }
            for (i = 0; i < 4; i++) {
                D_8009B4E4[D_8009B72C[i]].unk1F = SAVE.unk40[i];
                D_8009B4E4[D_8009B72C[i]].unk20 = SAVE.unk40[i];
            }
            D_8009B4E4[D_8009B72C[4]].unk1F = SAVE.unk4A;
            D_8009B4E4[D_8009B72C[4]].unk20 = SAVE.unk4A;
            func_80077FFC();
            if (D_8009FA94->unk5C == 1) {
                D_8009F458[1] = 0;
                func_80077708();
            } else {
                func_800776B8();
                level = SAVE.unk34;
                D_8009F458[0] = level;
                D_8009F3F1 = SAVE.unk34;
                last = CLAMP(level, 0, 7);
                D_8009F882 = last;
                D_8009F881 = 0;
                D_8009F880 = last;
            }
            D_8009FA10 = 0;
            func_8007FACC();
            func_80078210();
        }
        break;
    case 4:
        D_8009F92C->unk942 = 0;
        if (D_8009F8C0[player] != 0 && item == D_8009F92C->unk924) {
            func_80046C84(0x46, NULL);
            numbers = D_800A3928[player];
            i = D_8009F8F8[player];
            if (numbers[i] == 0) {
                numbers[i] = D_8009F87C - 1;
            } else {
                numbers[i]--;
            }
        }
        break;
    case 5:
        D_8009F92C->unk942 = 0;
        if (D_8009F8C0[player] != 0 && item == D_8009F92C->unk924) {
            func_80046C84(0x46, NULL);
            numbers = D_800A3928[player];
            i = D_8009F8F8[player];
            numbers[i]++;
            if (numbers[i] >= D_8009F87C) {
                numbers[i] = 0;
            }
        }
        break;
    case 1:
        if (D_8009F8C0[player] != 0 && item == D_8009F92C->unk924) {
            if (++D_8009F8F8[player] >= 8) {
                D_8009F8F8[player] = 0;
            }
            func_80046C84(0x47, NULL);
        }
        break;
    case 2:
        if (D_8009F8C0[player] != 0 && item == D_8009F92C->unk924) {
            if (--D_8009F8F8[player] < 0) {
                D_8009F8F8[player] = 7;
            }
            func_80046C84(0x47, NULL);
        }
        break;
    case 0:
        top = y;
        if (D_8009F8C0[player] != 0 && item == D_8009F92C->unk924) {
            func_800492A0("M", &cell, &cellHeight);
            cell++;
            cellHeight = func_80048E88()->unk6;
            number[1] = 0;
            left = x - (cell + 1) * 4;
            numbers = D_800A3928[player];
            for (i = 0; i < 8; i++) {
                number[0] = D_8009F878[numbers[i]];
                func_800492A0(number, &width, &height);
                if (i == D_8009F8F8[player]) {
                    shade = D_8009F3F8[(D_8009FA60 >> 4) & 7] + 0x80;
                    func_80082EF0(left, top + cellHeight + 2, cell, 1, 10, shade, shade, shade);
                    textColour = 8;
                } else {
                    textColour = 15;
                }
                func_80049100(number, left + (cell - width) / 2, top, textColour);
                left += 1 + cell;
            }
        } else {
            if (D_8009F92C->unk20C.unk218[item].unk0.unk4[0] == 0) {
                name = func_80089914(14100);
                if (name == NULL || strlen(name) >= 9) {
                    name = "Empty";
                }
            } else {
                name = D_8009F92C->unk20C.unk218[item].unk0.unk4;
            }
            func_800788F0(name, x, y, colour, 0, 4, 8, 0);
        }
        break;
    }
}

void func_80082020(void) {
#ifdef TARGET_PC
    /* (no menu open: the original reads address 0, and func_800787D8 does
       nothing with it) */
    if (D_8009F468 == NULL) {
        return;
    }
#endif
    func_800787D8(D_8009F468->unk0[0], 1, 0);
}

/* Formats the memory card. */
void func_8008204C(void) {
    u32 tries;

    if (func_80020B64() != 0) {
        tries = 0;
        do {
            VSync(0);
            if (func_800207B4(0) != -1) {
                tries = 5;
                break;
            }
            if (func_80020B64() == 0) {
                D_8009F92C->unk922 = 3;
                D_8009F92C->unk201 = 3;
                D_8009F92C->unk202 = 1;
                D_8009F92C->unk207 = 1;
                D_8009F8BD = 0;
                D_8009F8BE = 0;
                break;
            }
            tries++;
        } while (tries < 5);
        if (tries == 5) {
            D_8009F92C->unk201 = 4;
        }
    } else {
        D_8009F92C->unk922 = 3;
        D_8009F92C->unk201 = 3;
        D_8009F92C->unk202 = 1;
        D_8009F92C->unk207 = 1;
        D_8009F8BD = 0;
        D_8009F8BE = 0;
    }
}

/* "Yes": to format the card, or to save over a game. */
void func_80082154(s32 what, s32 x, s32 y, s32 colour, s32 item) {
    if (what == 3) {
        if (D_8009F92C->unk200 == 3 && D_8009F92C->unk201 == 0) {
            if (item == 0) {
                func_8008204C();
            }
        } else if (D_8009F92C->unk200 == 5 && item == 0) {
            func_80078740();
            D_8009F8C0[D_8009F8B8] = 1;
            D_8009F92C->unk942 = 0;
        }
    }
}

void func_800821EC(UnkStruct_800A35F8 *menu) {
    if (D_8009F92C->unk200 == 3) {
        D_8009F92C->unk200 = 4;
        if (D_8009F92C->unk207 != 0) {
            D_8009F8BD = 0;
            D_8009F8BE = 0;
        } else {
            D_8009F8BD = 0;
            D_8009F8BE = 1;
        }
    } else if (D_8009F92C->unk200 == 5) {
        D_8009F92C->unk200 = 2;
        if (D_8009F92C->unk201 != 2 && D_8009F92C->unk201 != 3) {
            D_8009F92C->unk942 = 14430;
        }
    }
}

void func_8008227C(void) {
    D_8009F92C->unk942 = 14430;
}

s32 func_8008228C(s32 player) {
    s32 r;

    r = 0;
    if (D_8009F8C0[player] != 0) {
        r = D_8009F468->unk0[player] < 10 ? 2 : 0;
    }
    return r;
}

/* Sets the file's title, in Shift-JIS as the PlayStation's own menu has it. */
void func_800822CC(char *title) {
    s32 i;
    s32 length;
    u16 *out;

    func_8001E4C0(D_8009F92C->unk0.unk4, 0, sizeof(D_8009F92C->unk0.unk4));
    length = strlen(title);
    out = D_8009F92C->unk0.unk4;
    for (i = 0; i < length; i++) {
        *out = func_800210D0(*title);
        title++;
        out++;
    }
}

/* The memory card file's pictures: takes them out of the chunk. */
void func_80082358(UnkStruct_80019C38 *chunk) {
    UnkStruct_80019CA0 *part;
    UnkStruct_80019CA0 *end;
    UnkStruct_80082358 *file;
    s32 size;
    s32 pictures;
    s32 colours;
    u8 *data;

    if (D_8009F464 != 0 && chunk->unk18 == 'Cmic') {
        file = &D_8009F92C->unk0;
        file->unk0[0] = 'C';
        file->unk2 = 0x13;
        file->unk3 = 1;
        func_800822CC("FUTURE COP: L.A.P.D.");
        colours = 0;
        pictures = 0;
        part = chunk->unk0;
        end = (UnkStruct_80019CA0 *) ((u8 *) part + chunk->unk20);
        while (part < end) {
            data = (u8 *) &part->unk8;
            size = part->unk4 - 8;
            switch (part->unk0) {
            case TAG_PIX4:
                if (pictures != 3 && size == sizeof(file->unk80[0])) {
                    func_8001E318(file->unk80[pictures], data, sizeof(file->unk80[0]));
                    pictures++;
                }
                break;
            case 'PL16':
                if (colours == 0 && size == sizeof(file->unk60)) {
                    func_8001E318(file->unk60, data, sizeof(file->unk60));
                    colours = 1;
                }
                break;
            }
            part = (UnkStruct_80019CA0 *) ((u8 *) part + part->unk4);
        }
        if (colours == 1 && pictures == 3) {
            D_8009F92C->unk920 = 1;
        }
    }
    func_800181D4(chunk);
}

/* The menus' texture pages: puts them in the video memory. */
void func_800824CC(UnkStruct_80019C38 *chunk) {
    UnkStruct_800824CC *pages;
    u8 *pixels;
    s32 size;
    s32 i;

    pages = (UnkStruct_800824CC *) chunk->unk0;
    if (pages->unk0 == 2 && pages->unk4 == 0x35BFBC73) {
        pixels = (u8 *) pages->unk328 - (100 - pages->unk2) * sizeof(RECT);
        for (i = 0; i < pages->unk2; i++) {
            LoadImage2(&pages->unk8[i], (u32 *) pixels);
            size = pages->unk8[i].w * sizeof(u16) * pages->unk8[i].h;
            pixels += size;
        }
    }
    func_800181D4(chunk);
}

/* The list of the pictures in them: keeps it. */
void func_800825AC(UnkStruct_80019C38 *chunk) {
    s32 bad;

    bad = 0;
    if (D_8009F460 != NULL) {
        func_800181D4(D_8009F460);
    }
    D_8009F460 = chunk;
    D_8009F45C = (UnkStruct_8009F45C *) chunk->unk0;
    if (D_8009F45C->unk0 != 2) {
        bad = 1;
    } else if (D_8009F45C->unk4 != 0x35BFBC73) {
        bad = 1;
    }
    if (bad) {
        func_800181D4(D_8009F460);
        D_8009F460 = NULL;
        D_8009F45C = NULL;
    }
}

/* A background's picture: keeps it by its number. */
void func_8008263C(UnkStruct_80019C38 *chunk) {
    s32 id;

    id = chunk->unk1C;
    if (id >= 1 && id < 30) {
        if (D_8009F3F4 != NULL) {
            if (D_8009F3F4[id] == NULL) {
                D_8009F3F4[id] = chunk;
            } else {
                func_800181D4(chunk);
            }
        }
    } else {
        func_800181D4(chunk);
    }
}

/* The menu's background: loads its pictures if it is another, and draws it
   (it is at (320, 0) in the video memory). */
void func_800826A0(void) {
    struct {
        u16 unk0;
        s16 unk2[2];
        s16 unk6[2];
    } layers[2];
    UnkStruct_8009FA90 *p;
    u32 i;
    u32 j;
    u32 count;
    s32 background;
    s32 there;
    s32 top;
    u8 shade;

    if (D_8009F874 != D_8009F875) {
        D_8009F874 = D_8009F875;
        if (D_8009F3F4 == NULL) {
            return;
        }
        if ((u8) D_8009F875 < 14) {
            layers[0].unk2[0] = 0;
            layers[0].unk6[0] = 0;
            layers[0].unk2[1] = 0;
            layers[0].unk6[1] = 0;
            if (D_8009B32C[D_8009F875].unk2 != 0) {
                count = 2;
                layers[0].unk0 = 1;
                layers[1].unk2[0] = 32;
                layers[1].unk0 = D_8009F875;
                layers[1].unk6[0] = 49;
                layers[1].unk6[1] = 49;
            } else {
                layers[0].unk0 = D_8009F875;
                count = 1;
            }
            for (i = 0; i < count; i++) {
                background = layers[i].unk0;
                there = 0;
                for (j = 0; j < 2; j++) {
                    if (D_8009B32C[background].unk4[j] != 0 && D_8009F3F4[D_8009B32C[background].unk4[j]] != NULL) {
                        there++;
                        if (i == 1) {
                            if (j != 0) {
                                layers[1].unk2[j] = 0;
                            } else {
                                layers[1].unk2[0] = 32;
                            }
                        }
                    } else {
                        layers[i].unk2[j] = -1;
                    }
                }
                if (there == D_8009B32C[background].unk0) {
                    top = 0;
                    for (j = 0; j < 2; j++) {
                        if (layers[i].unk2[j] != -1) {
                            func_800861E4((UnkStruct_800861E4 *) D_8009F3F4[D_8009B32C[background].unk4[j]]->unk0, D_8009F876,
                                          layers[i].unk2[j] + 320, top + layers[i].unk6[j]);
                        }
                        top += 256;
                    }
                }
            }
        }
    }
    shade = 0x80;
    if (D_8009B32C[D_8009F874].unk3 != 0) {
        shade = 0x60;
    }
    p = &(D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)[0];
    setaddr(&p->tpage, 0xFFFF);
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE1000105;
    p = &(D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)[0];
    p->sprt.code = 0x64;
    p->sprt.w = 160;
    p->sprt.h = HEIGHT;
    setRGB0(&p->sprt, shade, shade, shade);
    p->sprt.u0 = 0;
    p->sprt.v0 = 0;
    p->sprt.x0 = 0;
    p->sprt.y0 = 0;
    setaddr(&p->sprt, 0xFFFF);
    setlen(&p->sprt, 4);
    p = &(D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)[0];
    setaddr(&p->tpage, 0xFFFF);
    setlen(&p->tpage, 1);
    p->tpage.code[0] = 0xE1000115;
    p = &(D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)[0];
    p->sprt.code = 0x64;
    p->sprt.w = 160;
    p->sprt.h = HEIGHT;
    setRGB0(&p->sprt, shade, shade, shade);
    p->sprt.x0 = 160;
    p->sprt.u0 = 0;
    p->sprt.v0 = 0;
    p->sprt.y0 = 0;
    setaddr(&p->sprt, 0xFFFF);
    setlen(&p->sprt, 4);
}

/* Draws a picture as func_80082B0C, in shades of grey. */
POLY_FT4 *func_80082AB0(s32 id, s32 x, s32 y, s32 w, s32 h, s32 depth, s32 shade, s8 alignX, s8 alignY) {
    return func_80082B0C(id, x, y, w, h, depth, shade, shade, shade, alignX, alignY);
}

/* Draws the menus' picture id: from x (alignX 1), up to it (2) or around it
   (4), and from y (alignY 8), up to it (0x10) or around it (0x20); w and h
   -1 are its own. */
POLY_FT4 *func_80082B0C(s32 id, s32 x, s32 y, s32 w, s32 h, s32 depth, s32 r, s32 g, s32 b, s8 alignX, s8 alignY) {
    UnkStruct_80082B0C *picture;
    POLY_FT4 *p;
    s32 x1;
    s32 y1;

    p = NULL;
    if (D_8009F45C != NULL && id >= 0 && id < D_8009F45C->unk2) {
        picture = &D_8009F45C->unk8[id];
        if (w == -1) {
            w = picture->unk6;
        }
        if (h == -1) {
            h = picture->unk8;
        }
        switch (alignX) {
        case 4:
            x -= w / 2;
            x1 = x + w;
            break;
        case 2:
            x1 = x;
            x = x1 - w;
            break;
        default:
            x1 = x + w;
            break;
        }
        switch (alignY) {
        case 0x20:
            y -= h / 2;
            y1 = y + h;
            break;
        case 0x10:
            y1 = y;
            y = y1 - h;
            break;
        default:
            y1 = y + h;
            break;
        }
        p = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)->ft4;
        setlen(p, 9);
        p->code = 0x2C;
        setRGB0(p, r, g, b);
        p->x0 = x;
        p->y0 = y;
        p->x1 = x1;
        p->y1 = y;
        p->x2 = x;
        p->y2 = y1;
        p->x3 = x1;
        p->y3 = y1;
        p->u0 = picture->unk2;
        p->v0 = picture->unk4;
        p->u1 = picture->unk2 + picture->unk6;
        p->v1 = picture->unk4;
        p->u2 = picture->unk2;
        p->v2 = picture->unk4 + picture->unk8;
        p->u3 = picture->unk2 + picture->unk6;
        p->v3 = picture->unk4 + picture->unk8;
        p->clut = picture->unkA;
        p->tpage = picture->unk0;
        setaddr(p, depth);
    }
    return p;
}

/* Whether a button in mask is held at the menu's unk1C, for 180 frames
   since *time: then again only 30 frames later. */
s32 func_80082D30(s32 *time, s32 mask) {
    s32 r;

    r = 0;
    if (D_8009F468->unk1C != NULL) {
        if (*time != 0 && (D_8009F468->unk1C(D_8009F8B8) & mask) && D_8009FA2C - *time > 180) {
            r = 1;
            *time = D_8009FA2C - 150;
        }
    }
    return r;
}

/* Plays a movie of D_8009F3D0's: small in the menus (size 1), or large. */
void func_80082DDC(char *movie, s32 size) {
    char path[40];
    s32 start;

    start = D_8009FA2C;
    func_80047690(0);
    switch (size) {
    case 1:
        sprintf(path, "%s%s", D_8009F3D0, movie);
        func_80089D44(path, 0x26, 32, 49, 256, 144);
        break;
    case 0:
    case 2:
        sprintf(path, "%s%s", D_8009F3D0, movie);
        func_80089D44(path, 4, 0, 24, 320, 192);
        break;
    }
    func_80047690(1);
    D_8009F874 = -1;
    D_8009F870 += D_8009FA2C - start;
}

/* Draws a rectangle. */
void func_80082EF0(s32 x, s32 y, s32 w, s32 h, s32 depth, s32 r, s32 g, s32 b) {
    POLY_F4 *p;
    s32 x1;
    s32 y1;

    x1 = x + w;
    y1 = y + h;
    p = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)->f4;
    setlen(p, 5);
    p->code = 0x28;
    setRGB0(p, r, g, b);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x1;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y1;
    p->x3 = x1;
    p->y3 = y1;
    setaddr(p, depth);
}

/* The same with a code of its own (2: semi-transparent). */
void func_80082FA4(s32 x, s32 y, s32 w, s32 h, s32 depth, s32 r, s32 g, s32 b, s32 code) {
    POLY_F4 *p;
    s32 x1;
    s32 y1;

    x1 = x + w;
    y1 = y + h;
    p = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)->f4;
    setlen(p, 5);
    p->code = code | 0x28;
    setRGB0(p, r, g, b);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x1;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y1;
    p->x3 = x1;
    p->y3 = y1;
    setaddr(p, depth);
}

/* And four corners. */
void func_80083060(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s32 depth, s32 r, s32 g, s32 b, s32 code) {
    POLY_F4 *p;

    p = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)->f4;
    setlen(p, 5);
    p->code = code | 0x28;
    setRGB0(p, r, g, b);
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y1;
    p->x2 = x2;
    p->y2 = y2;
    p->x3 = x3;
    p->y3 = y3;
    setaddr(p, depth);
}

/* The movie after the mission that was played (D_8009B300), and in *credits
   the credits' one if it has them. */
char *func_80083130(char **credits) {
    char name[20];
    char *movie;
    u32 i;
    u32 length;

    length = strlen(D_8009B300);
    movie = NULL;
    for (i = 0; i < length; i++) {
        name[i] = tolower(D_8009B300[i]);
        if (name[i] == '.') {
            break;
        }
    }
    name[i] = 0;
    if (strcmp(name, "lax2") == 0) {
        strcpy(name, "lax1");
    }
    for (i = 0; i < 16; i++) {
        if (strcmp(name, D_8009B4E4[i].unk0) == 0) {
            movie = D_8009B4E4[i].unk8;
            if (credits != NULL) {
                if (D_8009B4E4[i].unk21 != 0) {
                    *credits = "credits.wve";
                } else {
                    *credits = NULL;
                }
            }
            break;
        }
    }
    return movie;
}

/* Draws a frame that pulses, around (x, y). */
void func_80083280(s32 x, s32 y, s32 w, s32 h) {
    s32 left;
    s32 bottom;
    s32 shade;

    w = w + 1;
    left = x - (w >> 1);
    y = y - (h >> 1);
    bottom = y + h;
    shade = D_8009F3F8[(D_8009FA2C >> 4) & 7] + 0x80;
    func_80082EF0(left, y - 2, w, 2, 300, shade, shade, shade);
    func_80082EF0(left, y, 2, h, 300, shade, shade, shade);
    func_80082EF0(left + w - 2, y, 2, h, 300, shade, shade, shade);
    func_80082EF0(left, bottom, w, 2, 300, shade, shade, shade);
}

char *D_8009C1CC[5] = {
    "conft.mis",
    "slim.mis",
    "hk.mis",
    "ovmp.mis",
    "joke.mis",
};

char *func_800833A8(char *name) {
    u32 i;

    for (i = 0; i < 5; i++) {
        if (strcmp(name, D_8009C1CC[i]) == 0) {
            break;
        }
    }
    if (i == 5) {
        return D_8009F3D8;
    }
    return D_8009F3E0;
}
