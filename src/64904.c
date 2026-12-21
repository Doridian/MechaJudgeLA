#include "common.h"
#include "game/object.h"
#include "64904.h"
#include "2B10C.h"
#include "39C00.h"
#include "48F14.h"
#include "4214.h"
#include "550BC.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"
#include "game/fixed.h"
#include "psyq/libgpu.h"

/* Where a trail's texture is: its page (func_80074104's), then u, v, how
   wide and how high. */
typedef struct UnkStruct_8009B234 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} UnkStruct_8009B234;
SIZE_CHECK(UnkStruct_8009B234, 0x14);

UnkStruct_8009B234 D_8009B234[5] = {
    { 9, 0x90, 0x54, 0x13, 0x40 }, /* taken when unk72 is over 1 */
    { 8, 0, 0xA7, 0x19, 0x2B },
    { 8, 0x19, 0xA7, 0x19, 0x2B },
    { 8, 0x32, 0xA7, 0x19, 0x2B },
    { 8, 0x4B, 0xA7, 0x19, 0x2B },
};
/* func_80074104's: the head of an object's trail as a piece, and for it and
   the pieces after it (0x28) where they are on the screen, how wide the
   trail is there and which are off the screen. */
UnkStruct_800754B8 D_800A3548;
SVECTOR D_800A6418[0x29];
s16 D_800A7840[0x29];
s16 D_800A7898[0x29];
u8 D_800AB388[0x29];

/* A matrix's nine words. */
#define COPY_ROTATION(dst, src) \
    {                           \
        (dst)[0] = (src)[0];    \
        (dst)[1] = (src)[1];    \
        (dst)[2] = (src)[2];    \
        (dst)[3] = (src)[3];    \
        (dst)[4] = (src)[4];    \
        (dst)[5] = (src)[5];    \
        (dst)[6] = (src)[6];    \
        (dst)[7] = (src)[7];    \
        (dst)[8] = (src)[8];    \
    }

#if VERSION_US
#define SCREEN_H 240
#else
#define SCREEN_H 256
#endif
/* Whether a four-cornered primitive is right of the screen or below it. */
#define OFF_SCREEN(p) \
    (((p)->x0 >= 320 || (p)->y0 >= SCREEN_H) && \
     ((p)->x1 >= 320 || (p)->y1 >= SCREEN_H) && \
     ((p)->x2 >= 320 || (p)->y2 >= SCREEN_H) && \
     ((p)->x3 >= 320 || (p)->y3 >= SCREEN_H))

#ifdef NON_MATCHING
/* 4 differing words (us 4, eu 4, de 4): the next piece's colour, shifted, stays in a0 where the original has v1 (twice) */
void func_80074104(UnkStruct_800762B0 *list, UnkStruct_80044610 *pos) {
    UnkStruct_80044610 d;
    UnkStruct_8009AA38 m;
    UnkStruct_80044610 q;
    UnkStruct_800762B0 *obj;
    UnkStruct_800754B8 *p;
    UnkStruct_8009AA38 *turn;
    UnkStruct_8009AA38 *mat;
    UnkStruct_8009B234 *tex;
    UnkStruct_8009F9F0 *g;
    s32 n;
    s32 i;
    s32 prev;
    s32 next;
    s32 flags;
    u32 colour;
    u32 clut2;
    u32 page2;
    u32 clut;
    u32 page;
    u16 uv3;
    u16 uv2;

    for (; list != NULL; list = (UnkStruct_800762B0 *) list->unk0.unk0) {
        next = 1;
        if (list->unk0.unkF & 8) {
            continue;
        }
        n = 0;
        prev = 0;
        p = (UnkStruct_800754B8 *) list->unk64.unk4;
        obj = list;
        if (p == NULL) {
            continue;
        }
        turn = func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A,
                             (s8) obj->unk0.unkE, 1, obj->unk0.unk1C, &obj->unk0.unk34);
        mat = func_8003D9C4(&obj->unk0);
        if (!(obj->unk0.unk10 & 1)) {
            if (mat != NULL) {
                d.unk0 = mat->unk24.unk0 - pos->unk0;
                d.unk4 = mat->unk24.unk4 - pos->unk4;
                d.unk8 = mat->unk24.unk8 - pos->unk8;
                if (func_8001A100(&d) >= 0x20000) {
                    continue;
                }
            } else {
                d.unk0 = turn->unk24.unk0 - pos->unk0;
                d.unk4 = turn->unk24.unk4 - pos->unk4;
                d.unk8 = turn->unk24.unk8 - pos->unk8;
                if (func_8001A100(&d) >= 0x20000) {
                    continue;
                }
            }
        }
        if (!(obj->unk8E & 0x2000)) {
            D_800A3548.unk10 = obj->unk0.unk12;
            D_800A3548.unk15 = obj->unk73[0];
            D_800A3548.unk16 = obj->unk76[0];
            D_800A3548.unk17 = obj->unk79[0];
            D_800A3548.unk0 = p;
            if (obj->unk0.unk1A & 0x100) {
                func_8001A81C(&mat->unk0, &obj->unk0.unk34.unk24, &q);
                D_800A6418[n].vx = q.unk0 >> 4;
                D_800A6418[n].vy = q.unk4 >> 4;
                D_800A6418[n].vz = q.unk8 >> 4;
            } else if (obj->unk8E & 0x10) {
                q = obj->unk0.unk28;
                D_800A6418[n].vx = (q.unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
                D_800A6418[n].vy = (q.unk4 - D_8009F9E4->unk58.unk24.unk4) >> 4;
                D_800A6418[n].vz = (q.unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
            } else {
                func_80010820(&mat->unk0);
                func_8001006C(&obj->unk0.unk28, &q, 1);
                q.unk0 = obj->unk0.unk28.unk0 + mat->unk24.unk0;
                q.unk4 = obj->unk0.unk28.unk4 + mat->unk24.unk4;
                q.unk8 = obj->unk0.unk28.unk8 + mat->unk24.unk8;
                D_800A6418[n].vx = (q.unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
                D_800A6418[n].vy = (q.unk4 - D_8009F9E4->unk58.unk24.unk4) >> 4;
                D_800A6418[n].vz = (q.unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
            }
            n++;
        }
        for (; p != NULL; n++, p = p->unk0) {
            if (p->unk18 & 1) {
                break;
            }
            if (obj->unk0.unk1A & 0x100) {
                D_800A6418[n].vx = p->unk4.unk0 >> 4;
                D_800A6418[n].vy = p->unk4.unk4 >> 4;
                D_800A6418[n].vz = p->unk4.unk8 >> 4;
            } else {
                D_800A6418[n].vx = (p->unk4.unk0 - D_8009F9E4->unk58.unk24.unk0) >> 4;
                D_800A6418[n].vy = (p->unk4.unk4 - D_8009F9E4->unk58.unk24.unk4) >> 4;
                D_800A6418[n].vz = (p->unk4.unk8 - D_8009F9E4->unk58.unk24.unk8) >> 4;
            }
        }
        if (n < 2) {
            continue;
        }
        if (obj->unk0.unk1A & 0x100) {
            d.unk0 = mat->unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
            d.unk4 = mat->unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
            d.unk8 = mat->unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
            func_80010820(&D_8009F9E4->unk28.unk0);
            func_8001006C(mat->unk0.unk0, m.unk0.unk0, 3);
        } else {
            d.unk0 = turn->unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
            d.unk4 = turn->unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
            d.unk8 = turn->unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
            COPY_ROTATION((s32 *) &m, (s32 *) &D_8009F9E4->unk28);
        }
        func_80010820(&D_8009F9E4->unk28.unk0);
        func_8001006C(&d, &m.unk24, 1);
        if (obj->unk0.unk1A & 0x100) {
            func_80010750(&m);
        } else {
            func_80010820(&m.unk0);
        }
        func_8001047C(D_800A6418, (UnkStruct_8001047C *) D_800A6418, D_800AB388, n);

        if (!(obj->unk8E & 0x2000)) {
            p = &D_800A3548;
        } else {
            p = (UnkStruct_800754B8 *) obj->unk64.unk4;
        }
        for (i = 0; i < n; i++) {
            flags = D_800AB388[i] | D_800AB388[prev] | D_800AB388[next];
            if (!(flags & 1) && flags == 0xC0) {
                s32 size;
                s32 dy;
                s32 len;

                size = (p->unk10 << 9) / D_800A6418[prev].vz;
                if (size < 3) {
                    size = 3;
                }
                D_800A7840[i] = D_800A6418[next].vy - D_800A6418[prev].vy;
                D_800A7898[i] = D_800A6418[prev].vx - D_800A6418[next].vx;
                dy = D_800A7840[i];
                len = LENGTH2(dy, D_800A7898[i]);
                if (len > 0) {
                    size = (size << 10) / len;
                    D_800A7840[i] = (dy * size) >> 10;
                    D_800A7898[i] = (D_800A7898[i] * size) >> 10;
                } else {
                    D_800A7840[i] = D_800A7898[i] = 0;
                }
            }
            next = i + 2;
            p = p->unk0;
            prev = i;
            if (next >= n) {
                next = n - 1;
            }
        }

        if (!(obj->unk8E & 0x2000)) {
            p = &D_800A3548;
        } else {
            p = (UnkStruct_800754B8 *) obj->unk64.unk4;
        }
        if (!(obj->unk8E & 4)) {
            if (obj->unk72 >= 0) {
                tex = D_8009B234;
                if (obj->unk72 < 2) {
                    tex = &D_8009B234[obj->unk72];
                }
                page = getTPage(1, 1, ((tex->unk0 >> 1) << 7) + 0x180, (tex->unk0 & 1) << 8) << 16;
                clut = getClut(((tex->unk0 << 6) & 0x100) + 0x180, (tex->unk0 & 3) + ((tex->unk0 << 5) | 0xFC)) << 16;
                clut |= tex->unk4 | (tex->unk8 << 8);
                page |= (tex->unk4 + tex->unkC - 1) | (tex->unk8 << 8);
                uv3 = (tex->unk4 + tex->unkC - 1) | ((tex->unk8 + tex->unk10 - 1) << 8);
                uv2 = tex->unk4 | ((tex->unk8 + tex->unk10 - 1) << 8);
            }
        } else {
            tex = NULL;
        }
        for (i = 0; i < n - 1; i++) {
            flags = D_800AB388[i] | D_800AB388[i + 1];
            if (!(flags & 1) && flags == 0xC0) {
                s16 depth;

                if (!(obj->unk8E & 4) && obj->unk72 < 0) {
                    if (p->unk0 != NULL) {
                        tex = &D_8009B234[p->unk0->unk28.unk2];
                    } else {
                        tex = &D_8009B234[p->unk28.unk2];
                    }
                    page2 = getTPage(1, 1, ((tex->unk0 >> 1) << 7) + 0x180, (tex->unk0 & 1) << 8) << 16;
                    clut2 = getClut(((tex->unk0 << 6) & 0x100) + 0x180, (tex->unk0 & 3) + ((tex->unk0 << 5) | 0xFC)) << 16;
                }
                depth = ((D_800A6418[i].vz + D_800A6418[i + 1].vz) >> 1) - 0x100;
                if (tex != NULL) {
                    g = &(D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0)[0];
                    g->gt4.x0 = D_800A6418[i].vx + D_800A7840[i];
                    g->gt4.x1 = D_800A6418[i].vx - D_800A7840[i];
                    g->gt4.y0 = D_800A6418[i].vy + D_800A7898[i];
                    g->gt4.y1 = D_800A6418[i].vy - D_800A7898[i];
                    g->gt4.x3 = D_800A6418[i + 1].vx - D_800A7840[i + 1];
                    g->gt4.x2 = D_800A6418[i + 1].vx + D_800A7840[i + 1];
                    g->gt4.y3 = D_800A6418[i + 1].vy - D_800A7898[i + 1];
                    g->gt4.y2 = D_800A6418[i + 1].vy + D_800A7898[i + 1];
                    if (OFF_SCREEN(&g->gt4)) {
                        D_8009F9F0--;
                    } else {
                        u32 colour2;

                        colour = *(u32 *) &p->unk14 >> 8;
                        colour2 = *(u32 *) &p->unk0->unk14;
                        colour |= 0x3E000000;
                        colour2 >>= 8;
                        g->gt4w.unk10 = colour;
                        g->gt4w.unk4 = colour;
                        g->gt4w.unk28 = colour2;
                        g->gt4w.unk1C = colour2;
                        if (obj->unk72 < 0) {
                            u16 v = tex->unk8;
                            u16 u = tex->unk4;

                            v = u | (v << 8);
                            SET_UV(&g->gt4, 0, v | clut2);
                            SET_UV(&g->gt4, 1, (u16) ((tex->unk4 + tex->unkC - 1) | (tex->unk8 << 8)) | page2);
                            g->gt4w.unk30 = (tex->unk4 + tex->unkC - 1) | ((tex->unk8 + tex->unk10 - 1) << 8);
                            g->gt4w.unk24 = tex->unk4 | ((tex->unk8 + tex->unk10 - 1) << 8);
                        } else {
                            SET_UV(&g->gt4, 0, clut);
                            SET_UV(&g->gt4, 1, page);
                            g->gt4w.unk30 = uv3;
                            g->gt4w.unk24 = uv2;
                        }
                        SET_TAG_Z(&g->gt4, 12, depth);
                    }
                } else {
                    g = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)[0];
                    SET_TAG_Z(&g->tpage, 1, depth);
                    g->tpage.code[0] = 0xE10006A0;
                    g = &(D_8009F9F0 >= D_8009FA28 ? D_8009F9F0 : D_8009F9F0++)[0];
                    g->g4.x0 = D_800A6418[i].vx + D_800A7840[i];
                    g->g4.y0 = D_800A6418[i].vy + D_800A7898[i];
                    g->g4.x1 = D_800A6418[i].vx;
                    g->g4.y1 = D_800A6418[i].vy;
                    g->g4.x2 = D_800A6418[i + 1].vx + D_800A7840[i + 1];
                    g->g4.y2 = D_800A6418[i + 1].vy + D_800A7898[i + 1];
                    g->g4.x3 = D_800A6418[i + 1].vx;
                    g->g4.y3 = D_800A6418[i + 1].vy;
                    if (OFF_SCREEN(&g->g4)) {
                        D_8009F9F0--;
                    } else {
                        u32 colour2;

                        colour = *(u32 *) &p->unk14 >> 8;
                        colour2 = *(u32 *) &p->unk0->unk14;
                        colour |= 0x3A000000;
                        SET_COLOUR(&g->g4, 0x3A000000);
                        *(u32 *) &g->g4.r1 = colour;
                        *(u32 *) &g->g4.r2 = 0;
                        *(u32 *) &g->g4.r3 = colour2 >> 8;
                        SET_TAG_Z(&g->g4, 8, depth);
                        g = &(D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0)[0];
                        g->g4.x0 = D_800A6418[i].vx;
                        g->g4.y0 = D_800A6418[i].vy;
                        g->g4.x1 = D_800A6418[i].vx - D_800A7840[i];
                        g->g4.y1 = D_800A6418[i].vy - D_800A7898[i];
                        g->g4.x2 = D_800A6418[i + 1].vx;
                        g->g4.y2 = D_800A6418[i + 1].vy;
                        g->g4.x3 = D_800A6418[i + 1].vx - D_800A7840[i + 1];
                        g->g4.y3 = D_800A6418[i + 1].vy - D_800A7898[i + 1];
                        if (OFF_SCREEN(&g->g4)) {
                            D_8009F9F0--;
                        } else {
                            u32 colour2;

                            colour = *(u32 *) &p->unk14 >> 8;
                            colour2 = *(u32 *) &p->unk0->unk14;
                            colour |= 0x3A000000;
                            colour2 >>= 8;
                            *(u32 *) &g->g4.r1 = 0;
                            *(u32 *) &g->g4.r3 = 0;
                            SET_COLOUR(&g->g4, colour);
                            SET_TAG_Z(&g->g4, 8, depth);
                            *(u32 *) &g->g4.r2 = colour2;
                        }
                    }
                }
            }
            p = p->unk0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/64904", func_80074104);
#endif

u8 func_800751A4(UnkStruct_800754B8 *p, s32 dr, s32 dg, s32 db, u8 r, u8 g, u8 b) {
    s32 n = 3;

    if (dr > 0) {
        u8 c = p->unk15;

        if (r <= c + dr) {
            n--;
            p->unk15 = r;
        } else {
            p->unk15 = c + dr;
        }
    } else if (dr < 0) {
        u8 c = p->unk15;

        if (r >= c + dr) {
            n--;
            p->unk15 = r;
        } else {
            p->unk15 = c + dr;
        }
    } else {
        n--;
    }
    if (dg > 0) {
        u8 c = p->unk16;

        if (g <= c + dg) {
            n--;
            p->unk16 = g;
        } else {
            p->unk16 = c + dg;
        }
    } else if (dg < 0) {
        u8 c = p->unk16;

        if (g >= c + dg) {
            n--;
            p->unk16 = g;
        } else {
            p->unk16 = c + dg;
        }
    } else {
        n--;
    }
    if (db > 0) {
        u8 c = p->unk17;

        if (b <= c + db) {
            n--;
            p->unk17 = b;
        } else {
            p->unk17 = c + db;
        }
    } else if (db < 0) {
        u8 c = p->unk17;

        if (b >= c + db) {
            n--;
            p->unk17 = b;
        } else {
            p->unk17 = c + db;
        }
    } else {
        n--;
    }
    return n;
}

/* A piece's light (48F14's func_8005A6A4, 39C00's block). */
void func_800752E0(UnkStruct_800754B8 *p) {
    UnkStruct_80049C38 rec;

    rec.unk8 = p->unk4;
    rec.unk14 = 0x16;
    rec.unk16 = rec.unk8.unk4 >> 4;
    rec.unk1C = p->unk1A = func_80019668() & 0xFFF;
    rec.unk22 = -1;
    rec.unk1E = 0;
    rec.unk28 = -1;
    rec.unk20 = 0;
    rec.unk18 = rec.unk1A = (u16) p->unk10 * 2; /* fake: (u16), its lhu */
    rec.unk23 = p->unk15;
    rec.unk24 = p->unk16;
    rec.unk25 = p->unk17;
    func_8005A6A4(0xA, &rec, &p->unk24);
    if (p->unk24 != NULL) {
        p->unk24->unk9 = p->unk15;
        p->unk24->unkA = p->unk16;
        p->unk24->unkB = p->unk17;
    }
}

/* A piece's light moved with it and given its colour; one made once the
   piece is big enough. */
void func_800753D0(UnkStruct_800754B8 *p) {
    s32 size = p->unk10 << 5;

    if (p->unk24 != NULL) {
        p->unk24->unk9 = p->unk15;
        p->unk24->unkA = p->unk16;
        p->unk24->unkB = p->unk17;
        func_80049980(p->unk24, p->unk4.unk0, p->unk4.unk8, p->unk4.unk4, size, size, p->unk1A, 0, 0);
    } else if (size > 0x500) {
        func_800752E0(p);
    }
}

/* A piece's light let go. */
void func_80075478(UnkStruct_800754B8 *p) {
    if (p->unk24 != NULL) {
        func_800498F0(p->unk24);
        p->unk24 = NULL;
    }
}

/* A new piece at pos, in its first phase. */
void func_800754B8(UnkStruct_800762B0 *obj, UnkStruct_800754B8 *p, UnkStruct_80044610 *pos, UnkStruct_8009AA38 *m) {
    SVECTOR *dir;
    UnkStruct_8009AA38 *mat;

    p->unk18 = 0;
    p->unk4 = *pos;
    p->unk10 = obj->unk0.unk12;
    p->unk14 = 0;
    p->unk15 = obj->unk73[p->unk14];
    p->unk16 = obj->unk76[p->unk14];
    p->unk17 = obj->unk79[p->unk14];
    p->unk12 = 0;
    if (obj->unk72 < 0) {
        p->unk28.unk0 = 1;
        p->unk28.unk4 = 0x4B;
        p->unk28.unk1 = 4;
        p->unk28.unk2 = p->unk28.unk0;
        p->unk28.unk6 = p->unk28.unk4;
    }
    if (obj->unk8E & 0x8000) {
        dir = (SVECTOR *) obj->unk9A;
        if (obj->unk0.unk1C != NULL && obj->unk0.unk1C->unk48 != NULL) {
            dir = (SVECTOR *) obj->unk0.unk1C->unk48->unk4(4, &obj->unk0, (s32) pos, 1);
            if (dir == NULL) {
                dir = (SVECTOR *) obj->unk9A;
            }
        }
        mat = &obj->unk0.unk34;
        if (!(obj->unk0.unk1A & 0x100)) {
            mat = m;
        }
        func_8001B148(mat, dir, &p->unk1C, 1);
        if (obj->unk94 != 0) {
            p->unk1C.vx += ((func_80019668() >> 20) * obj->unk94) >> 12;
            p->unk1C.vy += ((func_80019668() >> 20) * obj->unk94) >> 12;
            p->unk1C.vz += ((func_80019668() >> 20) * obj->unk94) >> 12;
        }
    }
    if (obj->unk8E & 2) {
        func_800752E0(p);
    }
}

/* This kind's handler (func_800762B0). */
s32 func_80075698(s32 msg, UnkStruct_8003C14C *arg1, s32 arg2, s32 arg3) {
    UnkStruct_8009AA38 local;
    UnkStruct_80044610 pos;
    UnkStruct_8009AA38 *m;
    UnkStruct_8009AA38 *src;
    UnkStruct_8003CF6C *model;
    UnkStruct_800754B8 *p;
    UnkStruct_800754B8 *q;
    s32 t;

    if (func_8003C7B8(msg, arg1, arg2, arg3) != 0) {
        return 0;
    }
    switch ((u32) msg) {
        case 0:
            m = func_8003D9C4(arg1);
            if (!(arg1->unk1A & 0x100)) {
                model = arg1->unk1C != NULL ? arg1->unk1C->unk34 : NULL;
                src = m;
                if (model != NULL && (s8) arg1->unkE >= 0 && (s8) arg1->unkE < 4) {
                    func_80017668(model, (s8) arg1->unkE, &local.unk24);
                    /* fake: the first word through t, loaded first and stored last */
                    t = arg1->unk34.unk0.unk0[0].unk0;
                    local.unk0.unk0[0].unk4 = arg1->unk34.unk0.unk0[0].unk4;
                    local.unk0.unk0[0].unk8 = arg1->unk34.unk0.unk0[0].unk8;
                    local.unk0.unk0[1].unk0 = arg1->unk34.unk0.unk0[1].unk0;
                    local.unk0.unk0[1].unk4 = arg1->unk34.unk0.unk0[1].unk4;
                    local.unk0.unk0[1].unk8 = arg1->unk34.unk0.unk0[1].unk8;
                    local.unk0.unk0[2].unk0 = arg1->unk34.unk0.unk0[2].unk0;
                    local.unk0.unk0[2].unk4 = arg1->unk34.unk0.unk0[2].unk4;
                    local.unk0.unk0[2].unk8 = arg1->unk34.unk0.unk0[2].unk8;
                    src = &local;
                    local.unk0.unk0[0].unk0 = t;
                }
                if (((UnkStruct_800762B0 *) arg1)->unk8E & 0x10) {
                    arg1->unk28 = src->unk24;
                } else {
                    arg1->unk28.unk0 = src->unk24.unk0 - m->unk24.unk0;
                    arg1->unk28.unk4 = src->unk24.unk4 - m->unk24.unk4;
                    arg1->unk28.unk8 = src->unk24.unk8 - m->unk24.unk8;
                }
            } else {
                func_8003D9F8(arg1->unk1C != NULL ? arg1->unk1C->unk34 : NULL, arg1->unk1A, arg1->unkE, 1,
                              arg1->unk1C, &arg1->unk34);
            }
            if (arg1->unk1C != NULL && arg1->unk1C->unk48 != NULL) {
                arg1->unk1C->unk48->unk4(3, arg1, 0, 0);
            }
            p = (UnkStruct_800754B8 *) func_8003BEF0(&((UnkStruct_800762B0 *) arg1)->unk64);
            if (p != NULL) {
                if (arg1->unk1A & 0x100) {
                    func_8001A81C(&m->unk0, &arg1->unk34.unk24, &pos);
                } else if (((UnkStruct_800762B0 *) arg1)->unk8E & 0x10) {
                    pos = arg1->unk28;
                } else {
                    func_80010820(&m->unk0);
                    func_8001006C(&arg1->unk28, &pos, 1);
                    pos.unk0 = arg1->unk28.unk0 + m->unk24.unk0;
                    pos.unk4 = arg1->unk28.unk4 + m->unk24.unk4;
                    pos.unk8 = arg1->unk28.unk8 + m->unk24.unk8;
                }
                func_800754B8((UnkStruct_800762B0 *) arg1, p, &pos, m);
            }
            return 1;
        case 10:
            if (arg1->unk1C != NULL && arg1->unk1C->unk48 != NULL) {
                arg1->unk1C->unk48->unk4(2, arg1, 0, 0);
            }
            if (((UnkStruct_800762B0 *) arg1)->unk8E & 2) {
                for (q = (UnkStruct_800754B8 *) ((UnkStruct_800762B0 *) arg1)->unk64.unk4; q != NULL; q = q->unk0) {
                    func_80075478(q);
                }
            }
            func_8003BDEC(&((UnkStruct_800762B0 *) arg1)->unk64);
            func_800181D4(arg1);
            return 0;
        case 7:
            ((UnkStruct_800762B0 *) arg1)->unk8E |= 0x2001;
            if (((UnkStruct_800762B0 *) arg1)->unk8E & 0x4000) {
                arg1->unkF |= 1;
            }
        case 6:
            return 1;
        case 8:
            ((UnkStruct_800762B0 *) arg1)->unk8E |= 0x2001;
        case 1:
        case 9:
            break;
        default:
            return func_8003C980(msg, arg1, arg2, arg3);
    }
    return 0;
}

/* Each object of the list (2B10C's D_800A1070[5]) a frame on, arg1 its
   length: new pieces let out as it moves, each piece moved, grown and
   faded, and freed once gone. */
void func_80075A84(UnkStruct_8003C14C *list, s32 arg1) {
    VECTOR d;
    UnkStruct_80044610 pos;
    UnkStruct_8009AA38 local;
    u16 grow;
    UnkStruct_800762B0 *obj;
    UnkStruct_8009AA38 *m;
    UnkStruct_8009AA38 *src;
    UnkStruct_8003CF6C *model;
    UnkStruct_800754B8 *p;
    UnkStruct_800754B8 *next;
    UnkStruct_800754B8 *prev;
    UnkStruct_800754B8 *q;
    UnkStruct_80075A84 *anim;
    s16 dist;
    s32 step;
    s32 t;
    s32 dr;
    s32 dg;
    s32 db;
    u8 res;
    u8 phase;
    u8 gone;

    step = arg1 * 16;
    for (; list != NULL; list = list->unk0) {
        if (list->unkF & 8) {
            continue;
        }
        phase = 3;
        prev = NULL;
        gone = 0;
        grow = (u32) (((UnkStruct_800762B0 *) list)->unk70 * step) >> 12;
        obj = (UnkStruct_800762B0 *) list;
        if (obj->unk64.unk4 == NULL) {
            if (obj->unk8E & 1) {
                obj->unk0.unkF |= 1;
            }
            continue;
        }
        m = func_8003D9C4(&obj->unk0);
        if (obj->unk8E & 0x10) {
            /* fake: the first word through t, loaded first and stored last */
            t = obj->unk0.unk34.unk0.unk0[0].unk0;
            local.unk0.unk0[0].unk4 = obj->unk0.unk34.unk0.unk0[0].unk4;
            local.unk0.unk0[0].unk8 = obj->unk0.unk34.unk0.unk0[0].unk8;
            local.unk0.unk0[1].unk0 = obj->unk0.unk34.unk0.unk0[1].unk0;
            local.unk0.unk0[1].unk4 = obj->unk0.unk34.unk0.unk0[1].unk4;
            local.unk0.unk0[1].unk8 = obj->unk0.unk34.unk0.unk0[1].unk8;
            local.unk0.unk0[2].unk0 = obj->unk0.unk34.unk0.unk0[2].unk0;
            local.unk0.unk0[2].unk4 = obj->unk0.unk34.unk0.unk0[2].unk4;
            local.unk0.unk0[2].unk8 = obj->unk0.unk34.unk0.unk0[2].unk8;
            local.unk0.unk0[0].unk0 = t;
            local.unk24 = obj->unk0.unk28;
            m = &local;
        } else if (!(obj->unk0.unk1A & 0x100)) {
            model = obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL;
            if (model != NULL && (s8) obj->unk0.unkE >= 0 && (s8) obj->unk0.unkE < 4) {
                func_80017668(model, (s8) obj->unk0.unkE, &local.unk24);
                t = obj->unk0.unk34.unk0.unk0[0].unk0;
                local.unk0.unk0[0].unk4 = obj->unk0.unk34.unk0.unk0[0].unk4;
                local.unk0.unk0[0].unk8 = obj->unk0.unk34.unk0.unk0[0].unk8;
                local.unk0.unk0[1].unk0 = obj->unk0.unk34.unk0.unk0[1].unk0;
                local.unk0.unk0[1].unk4 = obj->unk0.unk34.unk0.unk0[1].unk4;
                local.unk0.unk0[1].unk8 = obj->unk0.unk34.unk0.unk0[1].unk8;
                local.unk0.unk0[2].unk0 = obj->unk0.unk34.unk0.unk0[2].unk0;
                local.unk0.unk0[2].unk4 = obj->unk0.unk34.unk0.unk0[2].unk4;
                local.unk0.unk0[2].unk8 = obj->unk0.unk34.unk0.unk0[2].unk8;
                local.unk0.unk0[0].unk0 = t;
                src = &local;
            } else {
                src = m;
            }
            obj->unk0.unk28.unk0 = src->unk24.unk0 - m->unk24.unk0;
            obj->unk0.unk28.unk4 = src->unk24.unk4 - m->unk24.unk4;
            obj->unk0.unk28.unk8 = src->unk24.unk8 - m->unk24.unk8;
        } else {
            func_8003D9F8(obj->unk0.unk1C != NULL ? obj->unk0.unk1C->unk34 : NULL, obj->unk0.unk1A, obj->unk0.unkE, 1,
                          obj->unk0.unk1C, &obj->unk0.unk34);
        }
        if (obj->unk0.unk1A & 0x100) {
            func_8001A81C(&m->unk0, &obj->unk0.unk34.unk24, &pos);
        } else if (obj->unk8E & 0x10) {
            pos = obj->unk0.unk28;
        } else {
            func_80010820(&m->unk0);
            func_8001006C(&obj->unk0.unk28, &pos, 1);
            pos.unk0 = obj->unk0.unk28.unk0 + m->unk24.unk0;
            pos.unk4 = obj->unk0.unk28.unk4 + m->unk24.unk4;
            pos.unk8 = obj->unk0.unk28.unk8 + m->unk24.unk8;
        }
        d.vx = pos.unk0 - ((UnkStruct_800754B8 *) obj->unk64.unk4)->unk4.unk0;
        d.vy = pos.unk4 - ((UnkStruct_800754B8 *) obj->unk64.unk4)->unk4.unk4;
        d.vz = pos.unk8 - ((UnkStruct_800754B8 *) obj->unk64.unk4)->unk4.unk8;
        dist = func_80019F54(&d) >> 4;
        if (!(obj->unk8E & 0x2000)) {
            while (dist >= obj->unk90) {
                dist -= obj->unk90;
                q = (UnkStruct_800754B8 *) func_8003BEF0(&obj->unk64);
                if (q != NULL) {
                    func_800754B8(obj, q, &pos, m);
                }
            }
        }
        for (p = (UnkStruct_800754B8 *) obj->unk64.unk4; p != NULL; p = next) {
            next = p->unk0;
            if (p->unk12 > 0) {
                if (--p->unk12 <= 0) {
                    p->unk18 |= 1;
                }
            }
            if (p->unk18 & 1) {
                gone = 1;
            }
            anim = &p->unk28;
            if ((anim->unk6 = p->unk28.unk6 - arg1) <= 0) {
                if ((anim->unk2 = p->unk28.unk2 + 1) >= p->unk28.unk0 + p->unk28.unk1) {
                    p->unk28.unk2 = p->unk28.unk0;
                }
                p->unk28.unk6 = p->unk28.unk4;
            }
            if (p->unk14 < 3) {
                dr = (obj->unk7C[p->unk14] * arg1) >> 8;
                dg = (obj->unk82[p->unk14] * arg1) >> 8;
                db = (obj->unk88[p->unk14] * arg1) >> 8;
                if (p->unk14 == 2) {
                    res = func_800751A4(p, dr, dg, db, 0, 0, 0) == 0;
                } else {
                    res = func_800751A4(p, dr, dg, db, obj->unk73[p->unk14 + 1], obj->unk76[p->unk14 + 1],
                                        obj->unk79[p->unk14 + 1]) == 0;
                }
                if (res) {
                    if (++p->unk14 < 3) {
                        p->unk15 = obj->unk73[p->unk14];
                        p->unk16 = obj->unk76[p->unk14];
                        p->unk17 = obj->unk79[p->unk14];
                    }
                }
            }
            p->unk10 += grow;
            if (obj->unk8E & 0x8000) {
                if (obj->unk96 != 0) {
                    p->unk1C.vy += (obj->unk96 * step) >> 12;
                }
                if (obj->unk98 != 0) {
                    p->unk1C.vx -= (p->unk1C.vx * obj->unk98) >> 12;
                    p->unk1C.vy -= (p->unk1C.vy * obj->unk98) >> 12;
                    p->unk1C.vz -= (p->unk1C.vz * obj->unk98) >> 12;
                }
                p->unk4.unk0 += (p->unk1C.vx * step) >> 8;
                p->unk4.unk4 += (p->unk1C.vy * step) >> 8;
                p->unk4.unk8 += (p->unk1C.vz * step) >> 8;
            }
            if (obj->unk8E & 2) {
                func_800753D0(p);
            }
            if (gone || phase + p->unk14 == 6) {
                if (obj->unk8E & 2) {
                    func_80075478(p);
                }
                func_8003BF1C(&obj->unk64, (UnkStruct_8003BEF0 *) prev, (UnkStruct_8003BEF0 *) p);
                if (obj->unk64.unk4 == NULL && (obj->unk8E & 1)) {
                    obj->unk0.unkF |= 1;
                    break;
                }
            } else {
                if ((obj->unk8E & 8) && p->unk4.unk4 < func_80066F78(&p->unk4, 0, 0, 0)) {
                    p->unk18 |= 1;
                }
                prev = p;
            }
            phase = p->unk14;
        }
    }
}

/* An object of kind 0x57 from its record (func_800767E4). */
UnkStruct_800762B0 *func_800762B0(UnkStruct_800767E4 *record) {
    UnkStruct_800767E4 *rec;
    UnkStruct_800762B0 *obj;
    s16 dur[3];
    UnkStruct_800188D0 m;
    s32 a;
    s32 b;
    s32 i;
    s16 total;
    u16 flags;

    obj = func_80017EBC(sizeof(UnkStruct_800762B0), 1);
    if (obj == NULL) {
        return NULL;
    }
    if (func_8003BE2C(&obj->unk64, sizeof(UnkStruct_800754B8), 0x28) != 1) {
        func_800181D4(obj);
        return NULL;
    }
    func_8003C14C(&obj->unk0, &record->unk0);
    rec = record; /* fake: a second pointer to the record, which alone keeps it in $s1 */
    obj->unk0.unk24 = func_80075698;
    obj->unk72 = rec->unk41;
    obj->unk0.unk12 = rec->unk34;
    obj->unk90 = rec->unk48;
    obj->unk94 = rec->unk50;
    obj->unk96 = rec->unk52;
    obj->unk98 = rec->unk54;
    if (rec->unk4A < 0) {
        a = func_80019668() % (u32) -rec->unk4A;
    } else {
        a = rec->unk4A;
    }
    if (rec->unk4C < 0) {
        b = func_80019668() % (u32) -rec->unk4C;
    } else {
        b = rec->unk4C;
    }
    func_800188D0(a, -b, 0, &m);
    obj->unk9A[0] = ((m.unk0[2].unk0 >> 4) * rec->unk4E) >> 12;
    obj->unk9A[1] = ((m.unk0[2].unk4 >> 4) * rec->unk4E) >> 12;
    obj->unk9A[2] = ((m.unk0[2].unk8 >> 4) * rec->unk4E) >> 12;
    dur[0] = rec->unk42[0];
    dur[1] = rec->unk42[1];
    dur[2] = rec->unk42[2];
    obj->unk73[0] = rec->unk38[0][0];
    obj->unk76[0] = rec->unk38[0][1];
    obj->unk79[0] = rec->unk38[0][2];
    obj->unk73[1] = rec->unk38[1][0];
    obj->unk76[1] = rec->unk38[1][1];
    obj->unk79[1] = rec->unk38[1][2];
    obj->unk73[2] = rec->unk38[2][0];
    obj->unk76[2] = rec->unk38[2][1];
    obj->unk79[2] = rec->unk38[2][2];
    for (i = 0; i < 3; i++) {
        if (dur[i] < 0x10) {
            obj->unk7C[i] = 0;
            obj->unk82[i] = 0;
            obj->unk88[i] = 0;
        } else if (i == 2) {
            obj->unk7C[2] = (-obj->unk73[2] << 12) / dur[2];
            obj->unk82[2] = (-obj->unk76[2] << 12) / dur[2];
            obj->unk88[2] = (-obj->unk79[2] << 12) / dur[2];
        } else {
            obj->unk7C[i] = ((obj->unk73[i + 1] - obj->unk73[i]) << 12) / dur[i];
            obj->unk82[i] = ((obj->unk76[i + 1] - obj->unk76[i]) << 12) / dur[i];
            obj->unk88[i] = ((obj->unk79[i + 1] - obj->unk79[i]) << 12) / dur[i];
        }
    }
    obj->unk70 = total = dur[2] + (dur[0] + dur[1]);
    if (total != 0) {
        obj->unk70 = (rec->unk36 << 12) / total;
    }
    flags = rec->unk56;
    if ((rec->unk4E != 0) | rec->unk50 | rec->unk52) {
        flags |= 0x8000;
    }
    obj->unk8E = flags;
    if (rec->unk48 < (rec->unk4E * (dur[0] + dur[1] + dur[2])) >> 12) {
        obj->unk8E = flags | 0x4000;
    }
    obj->unk0.unkA = 10;
    obj->unk0.unk8 = 0;
    return obj;
}

void func_800767E4(UnkStruct_800767E4 *record) {
    UnkStruct_800767E4 *copy;

    if (func_8003C2A4(&record->unk0) != 0) {
        return;
    }
    copy = func_80017EBC(sizeof(UnkStruct_800767E4), 2);
    if (copy == NULL) {
        return;
    }
    *copy = *record;
    func_8003C404(&copy->unk0);
}

void func_80076878(UnkStruct_80019C38 *entry) {
    /* the chunk's data starts 4 bytes into the record */
    func_800767E4((UnkStruct_800767E4 *) (func_80019C38(entry->unk0, entry->unk20, 0x74414354, entry->unk1C) - 4));
    func_800181D4(entry);
}
