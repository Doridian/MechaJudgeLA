/* 67EB8 (0x800776B8): the front end's menus, the memory card's screens, and
   the movies between missions. */
#include "67EB8.h"
#include "119FC.h"
#include "14FA8.h"
#include "356F8.h"
#include "3803C.h"
#include "4214.h"
#include "670C4.h"
#include "74FE0.h"
#include "78EC8.h"
#include "A874.h"
#include "CA7C.h"
#include "EB18.h"
#include "psyq/libc.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"

#ifdef SBSS_STATIC
#define SBSS static
#else
#define SBSS
#endif
SBSS u8 D_8009F3C0;
SBSS u8 D_8009F3C1;
SBSS u8 D_8009F3C2;
SBSS u8 D_8009F3C3;
SBSS u8 D_8009F3C4;
SBSS u8 D_8009F3E4;
SBSS u8 D_8009F3E6;
SBSS u8 D_8009F3E7;
SBSS u8 D_8009F3E8;
SBSS char *D_8009F3EC;
SBSS s8 D_8009F3F0;
SBSS s8 D_8009F3F1;
SBSS u8 D_8009F3F2;
SBSS void **D_8009F3F4;
SBSS s8 D_8009F458[2];
SBSS s8 D_8009F45A;
SBSS s32 D_8009F45C;
SBSS void *D_8009F460;
SBSS s32 D_8009F464;
SBSS UnkStruct_800A35F8 *D_8009F468;
SBSS u8 D_8009F46C;
SBSS s32 D_8009F870;
SBSS s8 D_8009F874;
SBSS s8 D_8009F875;
SBSS u8 D_8009F876;
SBSS char *D_8009F878;
SBSS s16 D_8009F87C;
SBSS s8 D_8009F87E;
SBSS s8 D_8009F87F;
SBSS s8 D_8009F880;
SBSS s8 D_8009F881;
SBSS s8 D_8009F882;
SBSS s8 *D_8009F884;
SBSS s8 D_8009F888;
SBSS s8 D_8009F889;
SBSS s32 D_8009F890[2];
SBSS s32 D_8009F898[2];
SBSS s32 D_8009F8A0[2];
SBSS s32 D_8009F8A8[2];
SBSS s32 D_8009F8B0[2];
SBSS s32 D_8009F8B8;
SBSS s8 D_8009F8BC;
SBSS u8 D_8009F8BD;
SBSS u8 D_8009F8BE;
SBSS s8 D_8009F8C0[2];
SBSS char *D_8009F8C4;
SBSS s32 D_8009F8C8;
SBSS u8 D_8009F8CC;
SBSS s32 D_8009F8D0[2];
SBSS u8 D_8009F8D8[2];
SBSS s32 D_8009F8E0[2];
SBSS s32 D_8009F8E8;
SBSS s32 D_8009F8F0[2];

u8 D_8009FA10;
u8 D_8009FAC4;

/* Without branches. */
#define MIN(a, b) (((((a) - (b)) >> 31) & ((a) - (b))) + (b))
#define MAX(a, b) ((a) - ((((a) - (b)) >> 31) & ((a) - (b))))
#define ABS(a) (((((a) >> 31) + (a)) ^ ((a) >> 31)))
#define CLAMP(x, low, high) ((x) < (low) ? (low) : (x) > (high) ? (high) : (x))

extern u8 D_8009F4E0; /* 74FE0's */
extern s32 D_8009F9A8; /* 670C4's */

extern char D_8009B3EC[0x40];
extern UnkStruct_8009B4E4 D_8009B4E4[16];
extern s8 D_8009B724[];
extern s8 D_8009B72C[];
extern UnkStruct_8009B734 D_8009B734[4];
extern UnkStruct_8009B744 D_8009B744[1];
extern UnkStruct_8009B744 D_8009B760[4];
extern UnkStruct_8009B744 D_8009B7D0[8];
extern UnkStruct_8009B744 D_8009B8B0[1];
extern UnkStruct_8009B744 D_8009B8CC[10];
extern UnkStruct_8009B744 D_8009B9E4[2];
extern UnkStruct_8009B744 D_8009BA1C[1];
extern UnkStruct_8009B744 D_8009BA38[6];
extern UnkStruct_8009B744 D_8009BAE0[3];
extern UnkStruct_8009B744 D_8009BB34[7];
extern UnkStruct_8009B744 D_8009BBF8[7];
extern UnkStruct_8009B744 D_8009BCBC[3];
extern UnkStruct_8009B744 D_8009BD10[6];
extern UnkStruct_8009B744 D_8009BDB8[4];
extern UnkStruct_8009B744 D_8009BE28[6];
extern UnkStruct_8009B744 D_8009BED0[1];
extern char D_8009F474[];
extern char D_8009F47C[];
extern char D_80011E60[];
extern char D_80012088[];
extern char D_80012094[];

extern UnkStruct_800A3578 D_800A3578[2];
extern UnkStruct_800A3588 D_800A3588[2];
extern UnkStruct_800A3588 D_800A3598[2];
extern UnkStruct_800A3588 D_800A35A8[2];
extern UnkStruct_800A3588 D_800A35B8[2];
extern UnkStruct_800A3588 D_800A35C8[2];
extern UnkStruct_800A3588 D_800A35D8[2];
extern UnkStruct_800A3588 D_800A35E8[2];
extern UnkStruct_800A35F8 D_800A35F8;
extern UnkStruct_800A35F8 D_800A3628;
extern UnkStruct_800A35F8 D_800A3658;
extern UnkStruct_800A35F8 D_800A3688;
extern UnkStruct_800A35F8 D_800A36B8;
extern UnkStruct_800A35F8 D_800A36E8;
extern UnkStruct_800A35F8 D_800A3718;
extern UnkStruct_800A35F8 D_800A3748;
extern UnkStruct_800A35F8 D_800A3778;
extern UnkStruct_800A35F8 D_800A37A8;
extern UnkStruct_800A35F8 D_800A37D8;
extern UnkStruct_800A35F8 D_800A3808;
extern UnkStruct_800A35F8 D_800A3838;
extern UnkStruct_800A35F8 D_800A3868;
extern UnkStruct_800A35F8 D_800A3898;
extern UnkStruct_800A35F8 D_800A38C8;
extern UnkStruct_800A35F8 D_800A38F8;
extern char D_800A6FE0[2][9];

void func_80077AD4(s32 arg0);
void func_80077FFC(void);
void func_800782EC(void);
void func_800785F8(void);
void func_80078650(UnkStruct_800A35F8 *menu, s32 from);
s32 func_80078740(void);
void func_800787D8(s8 item, s8 step, s8 cursor);
void func_800788B4(void);
void func_800788F0(char *text, s32 x, s32 y, s32 colour, s32 id, s32 alignX, s32 alignY, s32 font);
void func_80078B34(u16 id, s32 line, s32 place);
void func_80079F54(void);
void func_8007A168(void);
s32 func_8007A2C4(s32 arg0, s32 arg1);
s32 func_8007AB0C(s32 arg0, s32 arg1);
void func_8007C0F8(s32 player);
void func_8007B004(void);
s32 func_8007B0D4(s32 arg0);
void func_8007B17C(s32 what);
void func_8007B3F4(void);
void func_8007BCF4(s32 what);
void func_8007C088(void);
void func_8007C6EC(s32 what);
s32 func_8007C93C(s32 arg0, s32 arg1);
void func_8007CA30(UnkStruct_800A35F8 *menu);
s32 func_8007CACC(s32 arg0, s32 arg1);
void func_8007CFA0(s32 what);
void func_8007D18C(void);
void func_8007D408(void);
void func_8007DD08(s32 what);
void func_8007E67C(s32 what);
void func_8007E7A8(void);
s32 func_8007F5C8(s32 arg0);
void func_8007F02C(void);
void func_8007F618(void);
s32 func_8007F824(u8 *data, u32 size, s32 sum, s32 hash, s32 clear);
void func_8007F678(void);
void func_8007F8FC(void);
void func_8007F93C(void);
void func_80080038(s32 what);
void func_800821EC(UnkStruct_800A35F8 *menu);
s32 func_8008228C(s32 arg0);
void func_80082DDC(char *movie, s32 arg1);
#ifdef SBSS_STATIC
static s32 D_8009F8F8[2];
#else
s32 D_8009F8F8[2];
#endif

extern u16 D_8009BEEC[4];
extern u8 D_8009F3F8[8];
extern u8 D_800A3928[2][8];

POLY_FT4 *func_80082AB0(s32 arg0, s32 x, s32 y, s32 w, s32 h, s32 arg5, s32 arg6, s32 alignX, s32 alignY);
POLY_FT4 *func_80082B0C(s32 id, s32 x, s32 y, s32 w, s32 h, s32 arg5, s32 r, s32 g, s32 b, s32 alignX, s32 alignY);
void func_80082EF0(s32 x, s32 y, s32 w, s32 h, s32 arg4, s32 r, s32 g, s32 b);
SBSS s8 D_8009F900[2];
SBSS u8 D_8009F902[2];
SBSS s8 D_8009F904;
SBSS s32 D_8009F908;
SBSS s32 D_8009F90C;
SBSS s32 D_8009F910;
SBSS s32 D_8009F914;
SBSS s32 D_8009F918;
SBSS UnkStruct_800AACC8 *D_8009F91C;
SBSS s32 D_8009F920;
s8 D_8009FA98[2];

extern u8 D_8009B3D4[8][3];
extern UnkStruct_8009BEF4 D_8009BEF4[14];
extern u16 D_8009BF9C[14][2];
extern u8 D_8009BFD4[4][14];
extern UnkStruct_8009C018 D_8009C018[2];
extern UnkStruct_8009C0A8 D_8009C0A8[3];

void func_80082FA4(s32 x, s32 y, s32 w, s32 h, s32 arg4, s32 r, s32 g, s32 b, s32 arg8);
SBSS s8 D_8009F924[2];
SBSS s8 D_8009F926[2];
SBSS s8 D_8009F928[2];
SBSS u16 D_8009F92A;
SBSS UnkStruct_8009F92C *D_8009F92C;

extern UnkStruct_8009C030 D_8009C030[5];
extern UnkStruct_8009C030 D_8009C050[5];
extern UnkStruct_8009C030 D_8009C070[5];
extern UnkStruct_8009C030 D_8009C090[4];
extern UnkStruct_8009C0E4 D_8009C0E4[28];
extern UnkStruct_8009C18C D_8009C18C[5];
extern u8 D_8009C1AC[16];
extern u8 D_8009C1BC[];
extern u8 D_800A3938[10];
extern u8 D_800A3948[10];

void func_8007D2DC(s32 all);
void func_80083060(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3, s32 arg8, s32 r, s32 g, s32 b, s32 arg12);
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

void func_80077944(s32 what, s32 item) {
    if (what == 3 && D_8009F46C != 0) {
        D_8009F8E8 = D_8009FA2C + 1;
        func_800778E4(0);
    }
}

void func_80077990(void) {
    char *text;
    u8 failed;

    failed = 0;
    D_8009F8E8 = D_8009FA2C + 1500;
    if (D_8009F3E4 == 0) {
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

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80077AD4);

void func_80077FFC(void) {
    if (D_8009B4E4[D_8009B72C[0]].unk1F == 10 && D_8009B4E4[D_8009B72C[1]].unk1F == D_8009B4E4[D_8009B72C[0]].unk1F &&
        D_8009B4E4[D_8009B72C[2]].unk1F == D_8009B4E4[D_8009B72C[1]].unk1F &&
        D_8009B4E4[D_8009B72C[3]].unk1F == D_8009B4E4[D_8009B72C[2]].unk1F) {
        D_8009F3C2 = 1;
    } else {
        D_8009F3C2 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/67EB8", func_800780C0);

#if VERSION_EU
INCLUDE_ASM("asm/nonmatchings/67EB8", func_80078C3C_eu);

#endif
void func_800780DC(void) {
    u32 i;

    D_8009FAC4 = 0;
    D_8009F3F0 = 1;
    D_8009F3EC = NULL;
    func_80077FFC();
    D_8009F3F4 = func_80017EBC(30 * sizeof(void *), 2);
    func_8001E4C0(D_8009F3F4, 0, 30 * sizeof(void *));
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
            D_8009F45C = 0;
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

void func_80078B98(void) {
    s32 y;
    u32 line;
    u32 i;
    s32 font;

    font = 2;
    y = 199;
    for (line = 0; line < 2; line++) {
        for (i = 0; i < 2; i++) {
            if (D_800A3578[line].unk0[i].unk0 != 0) {
                if (D_800A3578[line].unk0[i].unk0 == 0x521C) {
                    func_800788F0(NULL, D_800A3578[line].unk0[i].unk2, y, 12, D_800A3578[line].unk0[i].unk0, 4, 8, font);
                } else {
                    func_800788F0(NULL, D_800A3578[line].unk0[i].unk2, y, 16, D_800A3578[line].unk0[i].unk0, 4, 8, font);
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

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80078DD0);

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

void func_80079FE0(s32 what, s32 item) {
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

void func_8007A0A4(s32 what, s32 item) {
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

void func_8007A3AC(s32 what, s32 item) {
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

void func_8007A450(s32 what, s32 item) {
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

void func_8007A4CC(s32 what, s32 item) {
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

void func_8007A56C(s32 what, s32 item) {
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
        i = D_8009F881;
        end = D_8009F882 - D_8009F881 + 1;
        for (; i < end; i++) {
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
            func_80082B0C(id, mission->unk16, mission->unk18, -1, -1, 15, r, g, b, 1, 8);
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

    font = 2;
    title = &D_8009C018[D_8009F902[player]];
    func_800788F0(D_800A6FE0[player], 40, 52, 15, 0, 1, 8, font);
    func_800788F0(NULL, 160, 52, 15, title->unk0, 4, 8, font);
    func_800788F0(NULL, 270, 52, 15, 0x12F2, 2, 8, font);
    sprintf(text, "%d", D_8009F900[player] + 1);
    func_800788F0(text, 270, 52, 15, 0, 1, 8, font);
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
        func_80078B34(id0, 0, 0);
        func_80078B34(id1, 1, 0);
    }
}

void func_8007C80C(s32 what, s32 x, s32 y, s32 arg3, s32 item) {
    s32 player;

    player = D_8009F8B8;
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
    u8 on;

    if (arg1 == D_8009F904) {
        if ((arg0 & ~D_8009F8B0[arg1]) < 0) {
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
    return arg0;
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
    if (func_80045288() == 0 && func_8002A58C() == 1) {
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
                D_8009F91C = func_80046A58(func_8004522C(), 10, 0, 0x4A);
                if (D_8009F91C != NULL) {
                    func_80046E88(0x4A, 0, 0, -1, D_8009F91C, NULL);
                    D_8009F920 = 0x4A;
                }
            } else {
                func_80047800(D_8009F91C, D_8009F91C->unk6, func_8004522C(), -1);
            }
        } else if (kind == 2) {
            if (D_8009F91C != NULL && D_8009F920 != 0x4B) {
                func_80046A34(D_8009F91C);
                D_8009F91C = NULL;
            }
            if (D_8009F91C == NULL) {
                D_8009F91C = func_80046A58(func_800452C8(), 10, 0, 0x4B);
                if (D_8009F91C != NULL) {
                    func_80046E88(0x4B, 0, 0, -1, D_8009F91C, NULL);
                    D_8009F920 = 0x4B;
                }
            } else {
                func_80047800(D_8009F91C, D_8009F91C->unk6, func_800452C8(), -1);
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
    choice = &(&D_8009C0A8[0])[row];
    shade = 0x80;
    if (choice->unk4[D_8009F8B8] > choice->unkA) {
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
        x += 4;
        x += box->x1 - box->x0;
    }
    if (D_8009F468->unk5 != 2) {
        x = 193;
        do { /* fake: the loop's depth, for y's register */
            y += 2;
        } while (0);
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
    choice = &(&D_8009C0A8[0])[row];
    chosen = choice->unk4;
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
    u8 sum0;
    u8 sum1;

    sum0 = level + played0 + played1 + played2 + played3 + played4;
    sum1 = sum0 + unk8C + unk90 + unk94 + arg10 + arg11 + arg13 + arg4;
    if (played0 == 10 && played1 == 10 && played2 == 10 && played3 == 10) {
        played0 += played4 > 5 ? 5 : played4;
        played1 += played4 > 5 ? played4 - 5 : 0;
    }
    numbers[0] = (sum0 & 3) | ((played3 & 3) << 2);
    numbers[1] = (level & 3) | (unk8C << 2);
    numbers[2] = (sum1 & 3) | ((played0 & 3) << 2);
    numbers[3] = ((level >> 2) & 3) | (arg4 << 2);
    numbers[4] = played1;
    numbers[5] = unk90 | ((played3 >> 1) & 6);
    numbers[6] = played2;
    numbers[7] = arg10 | (arg11 << 1) | (unk94 << 2);
    numbers[8] = ((played0 >> 2) & 3) | (((sum1 >> 2) & 3) << 2);
    numbers[9] = arg13 | ((sum1 & 3) << 1);
}

/* What a password says, if it is one. */
u8 func_8007EA78(void) {
    u8 numbers[10];
    u32 i;
    u32 j;
    u8 letter;
    u8 valid;
    u8 sum0;
    u8 sum1;
    u8 sum2;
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
    if (i >= 10) {
        sum0 = numbers[0] & 3;
        sum1 = (numbers[9] >> 1) & 3;
        sum2 = (numbers[2] & 3) | (numbers[8] & 0xC);
        unk8C = (numbers[1] >> 2) & 1;
        unk90 = numbers[5] & 1;
        unk94 = (numbers[7] >> 2) & 1;
        level = (numbers[1] & 3) | ((numbers[3] & 3) << 2);
        played0 = ((numbers[2] >> 2) & 3) | ((numbers[8] & 3) << 2);
        played1 = numbers[4];
        played2 = numbers[6];
        played3 = ((numbers[0] >> 2) & 3) | ((numbers[5] << 1) & 0xC);
        flag1 = numbers[7] & 1;
        flag2 = (numbers[7] >> 1) & 1;
        flag3 = numbers[9] & 1;
        flag0 = (numbers[3] >> 2) & 1;
        if (played0 >= 10 && played1 >= 10 && played2 == 10 && played3 == 10) {
            played4 = played0 - 20 + played1;
            played1 = played0 = 10;
        }
        level = CLAMP(level, 0, 8);
        played0 = CLAMP(played0, 0, 10);
        played1 = CLAMP(played1, 0, 10);
        played2 = CLAMP(played2, 0, 10);
        played3 = CLAMP(played3, 0, 10);
        played4 = CLAMP(played4, 0, 10);
        sum = level + played0 + played1 + played2 + played3 + played4;
        if (sum0 == (sum & 3)) {
            sum = sum + unk8C + unk90 + unk94 + flag1 + flag2 + flag3 + flag0;
            if (sum1 == (sum & 3) && sum2 == (sum & 0xF)) {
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
                    D_8009F880 = D_8009F882 = CLAMP(D_8009F458[0], 0, 7);
                    D_8009F881 = 0;
                }
                valid = 1;
                func_8007A168();
            }
        }
    }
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

    func_8007F688((u8 *) &D_8009F92C->unk40C, sizeof(D_8009F92C->unk40C), &D_8009F92C->unk41C, &D_8009F92C->unk420);
    for (i = 0; i < 10; i++) {
        func_8007F688((u8 *) &D_8009F92C->unk424[i].unk0, sizeof(D_8009F92C->unk424[i].unk0), &D_8009F92C->unk424[i].unk68,
                      &D_8009F92C->unk424[i].unk6C);
    }
}

s32 func_8007F750(void) {
    u32 i;
    s32 good;

    good = 1;
    if (func_8007F824((u8 *) &D_8009F92C->unk40C, sizeof(D_8009F92C->unk40C), D_8009F92C->unk41C, D_8009F92C->unk420, 0) != 0) {
        D_8009F92C->unk923 = 1;
    } else {
        good = 0;
        D_8009F92C->unk923 = 0;
    }
    for (i = 0; i < 10; i++) {
        if (func_8007F824((u8 *) &D_8009F92C->unk424[i].unk0, sizeof(D_8009F92C->unk424[i].unk0), D_8009F92C->unk424[i].unk68,
                          D_8009F92C->unk424[i].unk6C, 1) == 0) {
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

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007F8BC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007F8CC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007F8E0);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007F8FC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007F93C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007F9CC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007FA48);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007FA88);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007FACC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8007FB04);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80080010);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80080038);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80080984);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80080A5C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80080AD4);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80080B08);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80080B70);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80081204);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8008125C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082020);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8008204C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082154);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_800821EC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8008227C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8008228C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_800822CC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082358);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_800824CC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_800825AC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_8008263C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_800826A0);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082AB0);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082B0C);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082D30);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082DDC);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082EF0);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80082FA4);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80083060);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80083130);

INCLUDE_ASM("asm/nonmatchings/67EB8", func_80083280);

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
