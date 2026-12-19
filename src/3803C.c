#include "common.h"
#include "3803C.h"
#include "14FA8.h"
#include "356F8.h"
#include "3D084.h"
#include "48F14.h"
#include "5A31C.h"
#include "A874.h"
#include "4214.h"
#include "psyq/libc.h"
#include "psyq/libgpu.h"

/* The larger of a and b, without a branch (each argument evaluated more
   than once). */
#define MAX(a, b) ((a) - ((((a) - (b)) >> 31) & ((a) - (b))))

/* us's y, or eu's and de's (their screens, PAL, are taller) */
#if VERSION_US
#define Y(ntsc, pal) (ntsc)
#else
#define Y(ntsc, pal) (pal)
#endif

/* .sbss, as commons: the asm's .sbss piece places them */
s32 D_8009F760; /* D_8009FAC8 when func_800487CC last ran */
u16 D_8009F768; /* the palettes' id in VRAM, 0 until func_80048BF8 loads them */
u16 D_8009F76A; /* the next font's y in VRAM, from 0x100 */
s32 D_8009F76C; /* the index of D_8009F35C in D_800A19A0 */
s32 D_8009FAB8; /* 0 to 2 (func_800487CC) */
s32 D_8009FAC8; /* what 14FA8's func_80029748 gives (func_800486FC) */
#if VERSION_EU
char **D_800A057C_eu; /* D_8009B9C4_eu or D_8009B9E0_eu, as D_800A0188_eu says (func_8004783C) */
#endif

/* .data: the names func_80047F30 shows (its strings come out last to
   first, as GCC emits a table's) */
#if VERSION_EU
char *D_8009B9C4_eu[7] = {
    "Standard Camera",
    "Close-Up Camera",
    "Standard Side Camera",
    "Close-Up Side Camera",
    "Sky Camera",
    "Crowd Control Camera",
    "Crowd Control Side Camera",
};
char *D_8009B9E0_eu[7] = {
    "Vue arri\350re",
    "Gros-plan",
    "Vue lat\351rale",
    "Gros-plan lat\351ral",
    "Vue a\351rienne",
    "Contr\364le de foule",
    "Vue lat\351rale contr\364le de foule",
};
#elif VERSION_DE
char *D_8009AC58[7] = {
    "Standard-Kamera",
    "Nah-Kamera",
    "Standard-Seiten-Kamera",
    "Nah-Seiten-Kamera",
    "Vogel-Kamera",
    "Ordnungseinsatz-Kamera",
    "Ordnungseinsatz-Seiten-Kamera",
};
#else
char *D_8009AC58[7] = {
    "Standard Camera",
    "Close-Up Camera",
    "Standard Side Camera",
    "Close-Up Side Camera",
    "Sky Camera",
    "Crowd Control Camera",
    "Crowd Control Side Camera",
};
#endif

/* .sdata */
#if !VERSION_EU
char **D_8009F348 = D_8009AC58;
#endif

void func_8004783C(void) {
    D_8009FAB8 = 0;
    D_8009F760 = 0;
    D_8009FAC8 = 0;
    func_80048EC4();
#if VERSION_EU
    if (D_800A0188_eu == 4) {
        D_800A057C_eu = D_8009B9C4_eu;
    } else {
        D_800A057C_eu = D_8009B9E0_eu;
    }
#endif
}

void func_80047868(void) {
    func_80048F3C();
}

INCLUDE_ASM("asm/nonmatchings/3803C", func_80047888);

#ifdef NON_MATCHING
/* 124 differing words (us 124, eu 124, de 124): the stores of both quads in another order */
void func_80047BE8(s32 x, s32 y, s32 len, s32 r, s32 g, s32 b, s32 blink) {
    POLY_G4 *p;
    s32 r4;
    s32 g4;
    s32 b4;

    func_8001C214(0x2000, x * 2, y * 2 - 0x60, 0x10, 0x60, 1);
    r *= 2;
    g *= 2;
    b *= 2;
    r4 = r / 4;
    g4 = g / 4;
    b4 = b / 4;
    if (blink && (D_8009FAA4 & 0xFF) >= 0x80) {
        r /= 2;
        g /= 2;
        b /= 2;
        r4 /= 2;
        g4 /= 2;
        b4 /= 2;
    }
    len = (len + 1) / 2;

    p = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)->g4;
    p->x0 = x;
    p->x2 = x;
    x += 4;
    setlen(p, 8);
    p->code = 0x38;
    p->y0 = y - len;
    p->y1 = y - len;
    setRGB0(p, r4, g4, b4);
    setRGB1(p, r, g, b);
    setRGB3(p, r, g, b);
    setRGB2(p, r4, g4, b4);
    p->x1 = x;
    p->x3 = x;
    p->y3 = y;
    p->y2 = y;
    setaddr(p, 0);

    p = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)->g4;
    p->x0 = x;
    p->x2 = x;
    p->x1 = x + 4;
    p->x3 = x + 4;
    x -= 2;
    setlen(p, 8);
    p->code = 0x38;
    p->y0 = y - len;
    p->y1 = y - len;
    setRGB0(p, r, g, b);
    setRGB1(p, r4, g4, b4);
    setRGB3(p, r4, g4, b4);
    setRGB2(p, r, g, b);
    p->y3 = y;
    p->y2 = y;
    setaddr(p, 0);

    func_8001C214(0x7FFF, x * 2, y * 2 - 0x60, 8, 2, 0);
    func_8001C214(0x7FFF, x * 2, y * 2 - 0x30, 8, 2, 0);
    func_8001C214(0x7FFF, x * 2, y * 2 - 2, 8, 2, 0);
    x++;
    func_8001C214(0x7FFF, x * 2, y * 2 - 0x48, 4, 2, 0);
    func_8001C214(0x7FFF, x * 2, y * 2 - 0x18, 4, 2, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/3803C", func_80047BE8);
#endif

#ifdef NON_MATCHING
/* 294 differing words (us 294, eu 298, de 298): the registers, and a word longer */
void func_80047F30(UnkStruct_80047088 *obj) {
    char buf[0x20];
    UnkStruct_800471C4 *player;
    char *name;
    s32 x;
    s32 len;
    s32 ratio;
    s32 n;
    s32 wide;
    s32 blink;
    s32 left;

    if (D_8009FA00 == 4) {
        func_80047888(obj);
        func_8006C080(obj);
        player = obj->unkAC;
        len = (s8) ((player->unk58 * player->unk5C + 0x8000) >> 16);
        if (len < 0) {
            len = 0;
        }
        if (player->unk326 > 0 && (D_8009FAA4 & 0x80)) {
            func_80047BE8(0xC, Y(0xCE, 0xE2), len, 0, 0x40, 0x7F, player->unk64 < 2);
        } else {
            ratio = (MAX(obj->unk1C, 0) << 16) / obj->unk1E;
            func_80047BE8(0xF, Y(0xCE, 0xE2), len, ((ratio * -0x3F) >> 16) + 0x7F, ((ratio * 0x60) >> 16) + 0x1F,
                          (ratio << 6) >> 16, player->unk64 < 2);
        }
        func_8005AB8C(obj, obj->unk50, &obj->unkA0);
        func_8004EDC8(obj);
        if (obj->unkAC->unkAE > 0) {
#if VERSION_EU
            name = D_800A057C_eu[obj->unkAC->unkA4];
#else
            name = D_8009F348[obj->unkAC->unkA4];
#endif
            x = 0xC;
#if VERSION_US
            if (obj->unkAC->unkC1 != 0) {
#else
            if (obj->unkAC->unkC1 == 1) {
#endif
                x = 0x94 - func_80049340(name) / 2;
            }
            func_80049100(name, x, Y(0x4A, 0x44), 8);
        }
        if (D_8009FA0C >= 2 && obj->unkAC->unkC1 == 0) {
            func_8001C214(1, 0x13E, 0, 2, Y(0x1E0, 0x200), 0);
        }
        if (D_8009FA94->unk5C == 1) {
            n = D_8009FA94->unk64[obj->unkAC->unkC1];
            blink = 0;
            sprintf(buf, "%03ld", n);
            if (n >= 30 && (D_8009FAA4 & 0x80)) {
                blink = D_8009FA94->unk84 + D_8009FA94->unk88 < 4;
            }
            wide = 0;
            if (n >= 1000) {
                wide = 6;
            }
            left = 0;
            if (D_8009FA0C == 1) {
                left = 0x98;
            }
            if (obj->unkAC->unkC1 == 0) {
                func_8001C214(1, (0x87 - wide + left) * 2, Y(0x28, 0x1C), (wide + 0x16) * 2, 0x14, 1);
                func_80049100(buf, 0x8A - wide + left, Y(0x14, 0xE), blink ? 9 : 1);
                sprintf(buf, "%02ld/%02ld", D_8009FA94->unk6C[0][0], D_8009FA94->unk6C[0][1]);
                func_8001C214(1, (left + 0x7F) * 2, Y(0x40, 0x34), 0x3C, 0x14, 1);
                func_80049100(buf, left + 0x82, Y(0x20, 0x1A), 1);
                if (D_8009FA0C == 1) {
                    n = D_8009FA94->unk64[1];
                    blink = 0;
                    sprintf(buf, "%03ld", n);
                    if (n >= 30 && (D_8009FAA4 & 0x80)) {
                        blink = D_8009FA94->unk84 + D_8009FA94->unk88 < 4;
                    }
                    wide = 0;
                    if (n >= 1000) {
                        wide = 6;
                    }
                    func_8001C214(1, (0x87 - wide + left) * 2, Y(0x58, 0x4C), (wide + 0x16) * 2, 0x14, 1);
                    func_80049100(buf, 0x8A - wide + left, Y(0x2C, 0x26), blink ? 9 : 3);
                    sprintf(buf, "%02ld/%02ld", D_8009FA94->unk6C[1][0], D_8009FA94->unk6C[1][1]);
                    func_8001C214(1, (left + 0x7F) * 2, Y(0x70, 0x64), 0x3C, 0x14, 1);
                    func_80049100(buf, left + 0x82, Y(0x38, 0x32), 3);
                    if (D_8009F9EC != NULL) {
                        sprintf(buf, "L%02d", D_8009FA94->unk4C + 1);
                        func_80049100(buf, 0x112, Y(0xD8, 0xEC), 8);
                        if (D_8009F9EC->unk1C > 0) {
                            ratio = (D_8009F9EC->unk1C << 16) / D_8009F9EC->unk1E;
                            func_80047BE8(0x127, Y(0xCE, 0xE2),
                                          (s8) ((D_8009F9EC->unk134->unkA4 * D_8009F9EC->unk134->unkA8 + 0x8000) >> 16),
                                          ((ratio * -0x3F) >> 16) + 0x7F, ((ratio * 0x60) >> 16) + 0x1F, (ratio << 6) >> 16,
                                          D_8009F9EC->unk1C * 3 < D_8009F9EC->unk1E);
                        }
                    }
                }
            } else {
                func_8001C214(1, 6, Y(0x28, 0x1C), (wide + 0x16) * 2, 0x14, 1);
                func_80049100(buf, 6, Y(0x14, 0xE), blink ? 9 : 3);
                sprintf(buf, "%02ld/%02ld", D_8009FA94->unk6C[1][0], D_8009FA94->unk6C[1][1]);
                func_8001C214(1, 6, Y(0x40, 0x34), 0x3C, 0x14, 1);
                func_80049100(buf, 6, Y(0x20, 0x1A), 3);
            }
        }
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/3803C", func_80047F30);
#endif

#ifndef NON_MATCHING
/* func_80047F30's strings, in .sdata ("%03ld", "L%02d") and .rodata */
char D_8009F34C[] = "%03ld";
char D_8009F354[] = "L%02d";
const char D_800117C0[] = "%02ld/%02ld";
#endif

/* .sdata, after func_80047F30's strings */
UnkStruct_800A19A0 *D_8009F35C = NULL;
s32 D_8009F360 = 0;
s32 D_8009F364 = 0;

void func_800485AC(s32 arg0) {
    UnkStruct_8009FA90 *p;
    s16 x;

    if (D_8009FAC8 != 0 && D_8009F9B0 == 0) {
        x = 0xF4;
        if (D_8009FA0C != 1) {
            x = (arg0 == 0) << 7;
        }
        p = D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90;
        setaddr(&p->tpage, 0);
        setlen(&p->tpage, 1);
        p->tpage.code[0] = 0xE100011F;
        p = D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90;
        p->sprt.code = 0x64;
        setRGB0(&p->sprt, 0x80, 0x80, 0x80);
        setaddr(&p->sprt, 0);
        setlen(&p->sprt, 4);
        if (D_8009FA0C == 1) {
            p->sprt.u0 = 0;
            p->sprt.w = 0x40;
        } else {
            p->sprt.u0 = 0;
            if (arg0 == 1) {
                p->sprt.u0 = 0x20;
            }
            p->sprt.w = 0x20;
        }
        p->sprt.v0 = 0xCC;
        p->sprt.h = 0x30;
        p->sprt.x0 = x;
        p->sprt.y0 = Y(0xB2, 0xC6);
    }
}

void func_800486FC(u8 arg0) {
    if (D_8009FA00 == 4) {
        func_80049260();
    }
    D_8009FAC8 = func_80029748(&D_8009F9B4);
    func_800487CC(0);
    if (D_8009FAB8 != 0) {
        if (D_8009FAB8 == 2 && arg0 && D_8009FA0C == 1) {
            func_800485AC(0);
        }
    }
}

u8 func_80048790(void) {
    if (D_8009FAB8 != 0) {
        if (D_8009FAB8 != 2 || D_8009F760 != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

void func_800487CC(u8 arg0) {
    u8 cycle;
    s32 cur;

    if (arg0 && D_8009FA00 == 5) {
        arg0 = 0;
    }
    cur = D_8009FAC8;
    if (cur != 0 && D_8009F760 != cur) {
        D_8009FAB8 = 2;
        arg0 = 0;
    }
    D_8009F760 = cur;
    /* fake: the do-while (0) (a macro's?) gives the registers */
    do {
        cycle = 0;
        if (func_80048790() || arg0) {
            cycle = 1;
        }
    } while (0);
    if (cycle) {
        do {
            if (++D_8009FAB8 >= 3) {
                D_8009FAB8 = 0;
            }
        } while (func_80048790());
    }
}

#ifdef NON_MATCHING
/* 36 differing words (us 36, eu 36, de 36): the registers of the loop */
void func_800488A4(s32 index, s32 blue, s32 green, s32 red) {
    u16 *p;
    s32 i;
    s32 b;
    s32 g;
    s32 r;
    s32 bshift;
    s32 gshift;
    s32 top;
    s32 hi;

    if (index < 0 || D_8009F360 < index) {
        return;
    }
    bshift = 10;
    gshift = 5;
    p = D_800A1E10[index];
    p[0] = 0;
    i = 2;
    hi = 0x8000;
    red &= 0xFF;
    r = red * 2;
    green &= 0xFF;
    g = green * 2;
    blue &= 0xFF;
    b = blue * 2;
    for (; i < 0x11; i++) {
        top = 0;
        if (i < 8) {
            top = hi;
        }
        p[i - 1] = top | (((b / 16) << bshift) | ((g / 16) << gshift) | (r / 16));
        r += red;
        g += green;
        b += blue;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/3803C", func_800488A4);
#endif

void func_80048978(u8 blue, u8 green, u8 red) {
    if (D_8009F360 < 0x14) {
        func_800488A4(D_8009F360, blue, green, red);
        D_8009F360++;
    }
}

UnkStruct_800489C8 *func_800489C8(UnkStruct_800A19A0 *font, s32 c) {
    return &font->unk10[font->unk1C[c]];
}

s32 func_800489EC(UnkStruct_80048BF8 *image) {
    s32 ret = 4;

    if (image->unk0 == 0x40) {
        ret = 4;
    } else if (image->unk0 == 0x44) {
        ret = 1;
    }
    return ret;
}

#ifdef NON_MATCHING
/* 101 differing words (us 101, eu 101, de 101): font->unk10 not loaded again for the loop */
void func_80048A14(UnkStruct_80048A14 *data, UnkStruct_80048A14 *block) {
    UnkStruct_800A19A0 *font;
    UnkStruct_80048BF8 *image;
    UnkStruct_800489C8 *c;
    s32 i;

    if (D_8009F364 < 4) {
        font = &D_800A19A0[D_8009F364];
        image = (UnkStruct_80048BF8 *) ((u8 *) data + data->unk1C);
        font->unk18 = block;
        font->unk2 = (s8) data->unk12;
        font->unk6 = 0;
        font->unk4 = (s8) data->unk13;
        font->unk14 = image;
        font->unkC = data->unkA;
        font->unk8 = 0;
        font->unkA = 0;
        font->unk10 = (UnkStruct_800489C8 *) ((u8 *) data + data->unk14);
        c = font->unk10;
        for (i = 0; i < font->unkC; i++, c++) {
            font->unk1C[c->unk0] = i;
            font->unkA += c->unk2;
            if (font->unk8 < c->unk2) {
                font->unk8 = c->unk2;
            }
            if (font->unk6 < c->unk3) {
                font->unk6 = c->unk3;
            }
        }
        font->unkA /= font->unkC;
        font->unk0 = func_800489EC(image);
        font->unkE = ((image->unk4 * func_800489EC(image) + 0x1F) & ~0x1F) >> 3;
        func_80048BF8(D_8009F364);
        D_8009F364++;
        if (D_8009F364 == 1) {
            func_80048E28(0);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/3803C", func_80048A14);
#endif

#ifdef NON_MATCHING
/* 63 differing words (us 63, eu 63, de 63): the loads around the first LoadImage in another order */
void func_80048BF8(s32 index) {
    RECT rect;
    RECT clut;
    s16 h;
    UnkStruct_80048BF8 *image;
    s32 size;
    s32 i;

    if (index < 4) {
        image = D_800A19A0[index].unk14;
        if (D_8009F76A + image->unk6 < 0x1FF) {
            size = image->unk4 * image->unk6 / 2;
            for (i = 0; i < size; i++) {
                i[image->unk10] = ((i[image->unk10] & 0xF) << 4) | (i[image->unk10] >> 4);
            }
            D_800A1970[index] = D_8009F76A;
            h = image->unk6;
            rect.x = 0x380;
            rect.y = D_800A1970[index] + 0x100;
            D_8009F76A += h;
            rect.w = image->unk4 / 4;
            rect.h = image->unk6;
            LoadImage(&rect, (u32 *) image->unk10);
            DrawSync(0);
            D_800A1940[index] = getTPage(0, 0, 0x380, D_800A1970[index] + 0x100);
            if (index == 0) {
                setRECT(&clut, 0x380, 0x1FF, 0x10, 1);
                LoadImage(&clut, (u32 *) D_800A1E10);
                DrawSync(0);
                D_8009F768 = getClut(0x380, 0x1FF);
            }
            for (i = 0; i < size; i++) {
                i[image->unk10] = ((i[image->unk10] & 0xF) << 4) | (i[image->unk10] >> 4);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/3803C", func_80048BF8);
#endif

void func_80048DEC(void) {
    if (D_8009F76C == 0 && D_8009F364 == 1) {
        D_8009F76A = 1;
        func_80048BF8(0);
    }
}

s32 func_80048E28(s32 index) {
    if (index < D_8009F364) {
        D_8009F76C = index;
        D_8009F35C = &D_800A19A0[index];
        func_80048DEC();
        return 1;
    }
    return 0;
}

UnkStruct_800A19A0 *func_80048E88(void) {
    return D_8009F35C;
}

s32 func_80048E94(void) {
    return 0;
}

void func_80048E9C(UnkStruct_80048A14 *font) {
    func_80048A14(*(UnkStruct_80048A14 **) font, font);
}

void func_80048EC4(void) {
    s32 i;

    D_8009F76A = 1;
    D_8009F768 = 0;
    for (i = 0; i < 0x14; i++) {
        D_800A1940[i] = 0;
        D_800A1970[i] = 0;
    }
    D_8009F35C = NULL;
    D_8009F360 = 0;
    D_8009F364 = 0;
    D_8009FACC = 0;
    func_80048978(0x1F, 0x1F, 0x1F);
}

void func_80048F3C(void) {
    s32 i;

    for (i = 0; i < D_8009F364; i++) {
        func_800181D4(D_800A19A0[i].unk18);
    }
}

s32 func_80048F98(u8 c, s32 x, s32 y, u16 colour) {
    SPRT *p;
    UnkStruct_800489C8 *g;

    p = &(D_8009FA90 >= D_8009F9C0 ? D_8009FA90 : D_8009FA90++)->sprt;
    setaddr(p, 0);
    g = func_800489C8(D_8009F35C, c);
    setlen(p, 4);
    p->code = 0x64;
    colour = D_8009AAE0[colour];
    p->r0 = (colour >> 8) & 0x7C;
    p->g0 = (colour >> 3) & 0x7C;
    p->b0 = (colour & 0x1F) << 2;
    p->u0 = g->unk4;
    p->v0 = g->unk6 + D_800A1970[D_8009F76C];
    p->w = g->unk2;
    p->h = g->unk3;
    p->x0 = x + g->unk9;
    p->y0 = y + g->unkA;
    p->clut = D_8009F768;
    return g->unk8;
}

void func_80049100(u8 *text, s32 x, s32 y, u16 colour) {
    DR_TPAGE *p;
    u8 c;

    if (D_8009F768 == 0) {
        return;
    }
    p = &(D_8009FA90 < D_8009F9C0 ? D_8009FA90++ : D_8009FA90)->tpage;
    setaddr(p, 0);
    setlen(p, 1);
    p->code[0] = (D_800A1940[D_8009F76C] & 0x9FF) | 0xE1000000;
    while ((c = *text) != 0) {
        text++;
        if (c >= 10 && c < 0x20) {
            colour = c - 10;
        } else {
            x += func_80048F98(c, x, y, colour);
        }
    }
}

void func_800491F8(s32 value, s32 x, s32 y, u16 colour) {
    char buf[0x20];

    sprintf(buf, "%ld", value);
    func_80049100(buf, x, y, colour);
}

void func_80049260(void) {
    if (D_8009FACC != 0) {
        if ((u32) D_8009FACC < 0x82) {
            func_80046C84(D_8009FACC, NULL);
        }
        D_8009FACC = 0;
    }
}

void func_800492A0(u8 *text, s32 *width, s32 *height) {
    s32 w;
    s32 h;
    u8 c;

    h = w = 0;
    if (D_8009F35C != NULL) {
        while ((c = *text) != 0) {
            text++;
            if (c >= 0x20) {
                w += func_800489C8(D_8009F35C, c)->unk8;
            }
        }
        h = D_8009F35C->unk6;
    }
    *height = h;
    *width = w;
}

s32 func_80049340(u8 *text) {
    UnkStruct_800A19A0 *font;
    s32 w;
    u8 c;

    font = D_8009F35C;
    w = 0;
    if (font != NULL) {
        while ((c = *text++) != 0) {
            if (c >= 0x20) {
                w += func_800489C8(font, c)->unk8;
            }
        }
    }
    return w * 2;
}

void func_800493C0(u32 index, u8 blue, u8 green, u8 red) {
    if (index < 0x14) {
        D_8009AAE0[index] = (blue << 10) | (green << 5) | red;
    }
}
