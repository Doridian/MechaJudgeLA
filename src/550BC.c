/* 550BC (0x800648BC): the ground: drawing its tiles, the map of it, its
   heights and what is between two places on it. */
#include "550BC.h"
#include "2FD70.h"
#include "3803C.h"
#include "39C00.h"
#include "3D084.h"
#include "4214.h"
#include "51FD8.h"
#include "5491C.h"
#include "54EBC.h"
#include "5CCC4.h"
#include "73BA8.h"
#include "A874.h"
#include "C948.h"
#include "game/fixed.h"
#include "game/player.h"
#include "text0.h"

/* 51FD8's (and 5491C's), $gp-relative here too: one file in the original. */
#ifndef TARGET_PC /* (51FD8's) */
UnkStruct_8006429C **D_8009F808;
UnkStruct_8009F80C *D_8009F80C;
UnkStruct_8009FA08 *D_8009FA08;
#endif

/* 51FD8's: the first tile of each player's of D_800AB3B8, z and x. */
extern u8 D_8009F834[2][2];

typedef union UnkStruct_8009AFE8 {
    u8 unk0[4];
    u32 unk4;
} UnkStruct_8009AFE8;
SIZE_CHECK(UnkStruct_8009AFE8, 4);

/* By a polygon's kind: its corners, from its cell's first point (in
   unkC's bytes, 3 a point and 51 a row): triangles below 0x47, the fourth
   the first again, then walls. */
UnkStruct_8009AFE8 D_8009AFE8[0x6F] = {
    {{0x03, 0x36, 0x33, 0x03}}, {{0x00, 0x03, 0x33, 0x00}}, {{0x04, 0x37, 0x34, 0x04}}, {{0x01, 0x04, 0x34, 0x01}},
    {{0x05, 0x38, 0x35, 0x05}}, {{0x02, 0x05, 0x35, 0x02}}, {{0x00, 0x36, 0x33, 0x00}}, {{0x00, 0x03, 0x36, 0x00}},
    {{0x01, 0x37, 0x34, 0x01}}, {{0x01, 0x04, 0x37, 0x01}}, {{0x02, 0x38, 0x35, 0x02}}, {{0x02, 0x05, 0x38, 0x02}},
    {{0x01, 0x36, 0x33, 0x01}}, {{0x01, 0x04, 0x36, 0x01}}, {{0x02, 0x37, 0x34, 0x02}}, {{0x02, 0x05, 0x37, 0x02}},
    {{0x04, 0x36, 0x33, 0x04}}, {{0x01, 0x04, 0x33, 0x01}}, {{0x05, 0x37, 0x34, 0x05}}, {{0x02, 0x05, 0x34, 0x02}},
    {{0x00, 0x03, 0x37, 0x00}}, {{0x00, 0x37, 0x34, 0x00}}, {{0x01, 0x04, 0x38, 0x01}}, {{0x01, 0x38, 0x35, 0x01}},
    {{0x00, 0x03, 0x34, 0x00}}, {{0x03, 0x37, 0x34, 0x03}}, {{0x01, 0x04, 0x35, 0x01}}, {{0x04, 0x38, 0x35, 0x04}},
    {{0x00, 0x37, 0x33, 0x00}}, {{0x00, 0x04, 0x37, 0x00}}, {{0x01, 0x38, 0x34, 0x01}}, {{0x01, 0x05, 0x38, 0x01}},
    {{0x00, 0x04, 0x33, 0x00}}, {{0x04, 0x37, 0x33, 0x04}}, {{0x01, 0x05, 0x34, 0x01}}, {{0x05, 0x38, 0x34, 0x05}},
    {{0x03, 0x36, 0x34, 0x03}}, {{0x01, 0x03, 0x34, 0x01}}, {{0x04, 0x37, 0x35, 0x04}}, {{0x02, 0x04, 0x35, 0x02}},
    {{0x01, 0x03, 0x36, 0x01}}, {{0x01, 0x36, 0x34, 0x01}}, {{0x02, 0x04, 0x37, 0x02}}, {{0x02, 0x37, 0x35, 0x02}},
    {{0x04, 0x36, 0x34, 0x04}}, {{0x00, 0x04, 0x34, 0x00}}, {{0x05, 0x37, 0x35, 0x05}}, {{0x01, 0x05, 0x35, 0x01}},
    {{0x01, 0x37, 0x33, 0x01}}, {{0x01, 0x03, 0x37, 0x01}}, {{0x02, 0x38, 0x34, 0x02}}, {{0x02, 0x04, 0x38, 0x02}},
    {{0x01, 0x03, 0x33, 0x01}}, {{0x03, 0x37, 0x33, 0x03}}, {{0x02, 0x04, 0x34, 0x02}}, {{0x04, 0x38, 0x34, 0x04}},
    {{0x00, 0x36, 0x34, 0x00}}, {{0x00, 0x04, 0x36, 0x00}}, {{0x01, 0x37, 0x35, 0x01}}, {{0x01, 0x05, 0x37, 0x01}},
    {{0x01, 0x04, 0x36, 0x33}}, {{0x02, 0x05, 0x37, 0x34}}, {{0x00, 0x03, 0x37, 0x34}}, {{0x01, 0x04, 0x38, 0x35}},
    {{0x00, 0x04, 0x37, 0x33}}, {{0x01, 0x05, 0x38, 0x34}}, {{0x01, 0x03, 0x36, 0x34}}, {{0x02, 0x04, 0x37, 0x35}},
    {{0x00, 0x03, 0x36, 0x33}}, {{0x01, 0x04, 0x37, 0x34}}, {{0x02, 0x05, 0x38, 0x35}}, {{0x00, 0x01, 0x33, 0x00}},
    {{0x01, 0x34, 0x33, 0x01}}, {{0x01, 0x02, 0x34, 0x01}}, {{0x02, 0x35, 0x34, 0x02}}, {{0x00, 0x34, 0x33, 0x00}},
    {{0x00, 0x01, 0x34, 0x00}}, {{0x01, 0x35, 0x34, 0x01}}, {{0x01, 0x02, 0x35, 0x01}}, {{0x00, 0x04, 0x03, 0x00}},
    {{0x00, 0x01, 0x04, 0x00}}, {{0x01, 0x05, 0x04, 0x01}}, {{0x01, 0x02, 0x05, 0x01}}, {{0x00, 0x01, 0x03, 0x00}},
    {{0x01, 0x04, 0x03, 0x01}}, {{0x01, 0x02, 0x04, 0x01}}, {{0x02, 0x05, 0x04, 0x02}}, {{0x33, 0x03, 0x04, 0x33}},
    {{0x33, 0x04, 0x34, 0x33}}, {{0x34, 0x04, 0x05, 0x34}}, {{0x34, 0x05, 0x35, 0x34}}, {{0x33, 0x03, 0x34, 0x33}},
    {{0x34, 0x03, 0x04, 0x34}}, {{0x34, 0x04, 0x35, 0x34}}, {{0x35, 0x04, 0x05, 0x35}}, {{0x00, 0x37, 0x36, 0x00}},
    {{0x00, 0x01, 0x37, 0x00}}, {{0x01, 0x38, 0x37, 0x01}}, {{0x01, 0x02, 0x38, 0x01}}, {{0x00, 0x01, 0x36, 0x00}},
    {{0x01, 0x37, 0x36, 0x01}}, {{0x01, 0x02, 0x37, 0x01}}, {{0x02, 0x38, 0x37, 0x02}}, {{0x33, 0x34, 0x04, 0x03}},
    {{0x34, 0x35, 0x05, 0x04}}, {{0x00, 0x01, 0x37, 0x36}}, {{0x01, 0x02, 0x38, 0x37}}, {{0x00, 0x01, 0x34, 0x33}},
    {{0x00, 0x01, 0x04, 0x03}}, {{0x01, 0x02, 0x35, 0x34}}, {{0x01, 0x02, 0x05, 0x04}},
};
/* And which way a triangle lies (bits 3 and up), or on which side of its
   cell a wall is (1 to 4), and its shape (bits 3 and up). */
u8 D_8009B1A4[0x70] = {
    0x08, 0x00, 0x08, 0x00, 0x08, 0x00, 0x10, 0x18, 0x10, 0x18, 0x10, 0x18,
    0x10, 0x18, 0x10, 0x18, 0x08, 0x00, 0x08, 0x00, 0x18, 0x10, 0x18, 0x10,
    0x00, 0x08, 0x00, 0x08, 0x10, 0x18, 0x10, 0x18, 0x00, 0x08, 0x00, 0x08,
    0x08, 0x00, 0x08, 0x00, 0x18, 0x10, 0x18, 0x10, 0x08, 0x00, 0x08, 0x00,
    0x10, 0x18, 0x10, 0x18, 0x00, 0x08, 0x00, 0x08, 0x10, 0x18, 0x10, 0x18,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x4A,
    0x52, 0x4A, 0x52, 0x52, 0x4A, 0x52, 0x4A, 0x61, 0x59, 0x61, 0x59, 0x59,
    0x61, 0x59, 0x61, 0x33, 0x2B, 0x33, 0x2B, 0x2B, 0x33, 0x2B, 0x33, 0x44,
    0x3C, 0x44, 0x3C, 0x3C, 0x44, 0x3C, 0x44, 0x6B, 0x6B, 0x74, 0x74, 0x7A,
    0x81, 0x7A, 0x81,
};

/* func_80067914's: the line's ends and where it meets a wall, from the
   cell's corner; and each wall it meets, where, which side and how high. */
extern UnkStruct_800A2600 D_800A2600;
extern UnkStruct_800A2600 D_800A2610;
extern UnkStruct_800A2600 D_800A2620;
extern u32 D_800A3260[8];
extern s32 D_800A3280[8];
extern UnkStruct_800A2600 D_800A32A0[8];
extern s32 D_800A3300[8];

extern u8 D_8009F37C[]; /* "P" (a literal of its own; in 48F14's .sdata as the objects are cut) */
extern u8 D_800A2630[0x100]; /* the lights' texture, 16 by 16 */
static s16 D_8009F83C; /* what to add to the scrolling polygons' texture coordinates */

/* How many columns of cells the map shows (eu and de are taller), and where
   it starts on the screen. */
#if VERSION_US
#define MAP_COLS 24
#define MAP_Y 0x11
#else
#define MAP_COLS 25
#define MAP_Y 0xB
#endif
/* On a player's map a cell (0x2000 of a place) is 10 points, 0x10000 each. */
#define MAP_CELLS(n) (((n) * 10) << 16)
#define MAP_SCALE 80 /* MAP_CELLS(1) / 0x2000 */
/* Within the whole map's small picture, 0x36 wide. */
#define CLAMP_MAP(x) ((x) < 0 ? 0 : (x) > 0x35 ? 0x35 : (x))
/* A polygon's texture: tile->unk4[poly >> 22].
   fake: the offset in bytes (an index is shifted right and left, not masked) */
#define TILE_TEXTURE(tile, poly) ((UnkStruct_80016C88 *) ((uintptr_t) (tile)->unk4 + (((poly) >> 21) & 0x7FE)))
/* A polygon's scrolling texture coordinates, after D_8009B1A4's copy
   (0x1F800070). */
#define MOVED_UV ((UnkStruct_80016C88 *) ((s32 *) SCRATCHPAD + 0x1C))
/* The three colours of a polygon's corner n, the same. */
#define SET_GREY(p, n, c)     \
    {                         \
        light = (c);          \
        (p)->gt4.r##n = light; \
        (p)->gt4.g##n = light; \
        (p)->gt4.b##n = light; \
    }
/* Such a corner from a 15 bit colour, twice as bright when bit 15 is set. */
#define SET_RGB15(p, n, c)                       \
    {                                             \
        twice = (c) >> 15;                    \
        mask = 0x1F << (twice + 2);           \
        (p)->gt4.r##n = ((c) >> (8 - twice)) & mask; \
        (p)->gt4.g##n = ((c) >> (3 - twice)) & mask; \
        (p)->gt4.b##n = ((c) << (twice + 2)) & mask; \
    }
#define SWAP(a, b) ((a) ^= (b), (b) ^= (a), (a) ^= (b))
#define CLAMP_U8(x) ((x) < 0 ? 0 : (x) > 0xFF ? 0xFF : (x))
#define CLAMP_S8(x) ((x) < -0x80 ? -0x80 : (x) >= 0x80 ? 0x7F : (x))
#define MIN0(x) (((x) >> 31) & (x))
#define MIN(a, b) (MIN0((a) - (b)) + (b))
#define MAX(a, b) ((a) - MIN0((a) - (b)))
/* 0 if x is below 0. */
#define MAX0(x) ((((-(x)) >> 31) & (-(x))) + (x))

INCLUDE_ASM("asm/nonmatchings/550BC", func_800648BC);

void func_800648E8(UnkStruct_8009FA08 *verts, u32 poly, UnkStruct_800648E8 *coords, u32 cell) {
    s32 type;
    u32 flags;
    UnkStruct_80016C88 *tex;
    s32 depth;
    UnkStruct_80016C88 *moved;
    u8 all;
    UnkStruct_8009F9F0 *p;
    u32 corners;
    s32 page;
    u32 colour;
    UnkStruct_800646BC *c;
    u8 any;
    s32 t;
    u32 kind;
    u8 both;
    UnkStruct_800646BC *b;
    UnkStruct_80016C88 *uv;
    UnkStruct_800646BC *a;
    u8 *lights;
    UnkStruct_800646BC *d;
    u16 move;
    s32 which;
    u32 light;
    UnkStruct_80016C88 *colours;
    u8 *grey;

    type = (poly >> 15) & 0x7F;
    corners = D_8009AFE8[type].unk4;
    a = &verts[corners & 0xFF].ground;
    corners >>= 8;
    b = &verts[corners & 0xFF].ground;
    corners >>= 8;
    c = &verts[corners & 0xFF].ground;
    corners >>= 8;
    d = &verts[corners].ground;
    t = b->unk7;
    any = a->unk7;
    all = any & t;
    any |= t;
    t = c->unk7;
    all = all & t;
    any |= t;
    t = d->unk7;
    any |= t;
    both = d->unk7 & all;
    if (any & 1) {
        return;
    }
    if (!(any & 2) && both != 0) {
        return;
    }
    if ((poly & 1) && func_800648BC(a->unk0, b->unk0, c->unk0) != 0) {
        return;
    }
    if (a == d) {
        depth = d->unk4 + b->unk4 + c->unk4;
        depth += d->unk4 + depth * 4;
        depth >>= 4;
    } else {
        depth = (a->unk4 + b->unk4 + c->unk4 + d->unk4) >> 2;
    }
    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
    setaddr(p, depth);
    tex = TILE_TEXTURE(coords, poly);
    flags = tex->unk1;
    uv = &coords->unk8.unk1[(poly >> 1) & 0x3FF];
    if (flags & 0x800) {
        moved = MOVED_UV;
        move = D_8009F83C;
        moved[0].unk1 = uv[0].unk1 + move;
        moved[1].unk1 = uv[1].unk1 + move;
        moved[2].unk1 = uv[2].unk1 + move;
        moved[3].unk1 = uv[3].unk1 + move;
        uv = MOVED_UV;
    }
    page = D_800A8E80[(flags >> 8) & 7];
    kind = flags >> 13;
    switch (kind) {
        case 0:
        case 1:
            SET_GREY(p, 0, flags & 0xFC);
            p->ftw.unkC = uv[0].unk1 | (page & 0xFFFF0000);
            p->ftw.unk14 = uv[1].unk1 | (page << 16);
            p->ftw.unk8 = a->unk0;
            p->ftw.unk10 = b->unk0;
            if (kind == 0) {
                setlen(p, 7);
                p->gt4.code = ((flags & 0x1000) >> 11) | 0x24;
                p->ftw.unk18 = c->unk0;
                p->ftw.unk1C = uv[2].unk1;
            } else {
                setlen(p, 9);
                p->gt4.code = ((flags & 0x1000) >> 11) | 0x2C;
                p->ftw.unk24 = uv[2].unk1;
                p->ftw.unk1C = uv[3].unk1;
                p->ftw.unk20 = c->unk0;
                p->ftw.unk18 = d->unk0;
            }
            break;
        case 2:
        case 4:
        case 6:
            setlen(p, 9);
            p->gt4.code = ((flags & 0x1000) >> 11) | 0x34;
            p->gt4w.unkC = uv[0].unk1 | (page & 0xFFFF0000);
            p->gt4w.unk18 = uv[1].unk1 | (page << 16);
            p->gt4w.unk24 = uv[2].unk1;
            p->gt4w.unk8 = a->unk0;
            p->gt4w.unk14 = b->unk0;
            p->gt4w.unk20 = c->unk0;
            if (kind == 2) {
                flags = (flags << 16) | tex[1].unk1;
                SET_GREY(p, 0, (flags >> 16) & 0xFC);
                SET_GREY(p, 1, (flags >> 10) & 0xFC);
                SET_GREY(p, 2, (flags >> 4) & 0xFC);
            } else if (kind == 4) {
                u32 twice;
                s32 mask;

                colours = coords->unk0;
                colour = colours[flags & 0xFF].unk1;
                SET_RGB15(p, 0, colour);
                flags = tex[1].unk1;
                colour = colours[flags >> 8].unk1;
                SET_RGB15(p, 1, colour);
                colour = colours[flags & 0xFF].unk1;
                SET_RGB15(p, 2, colour);
            } else {
                u32 col;
                u32 row;
                u32 col1;
                u32 row1;

                lights = D_800A2630;
                which = flags & 7;
                col = cell & 0xF;
                row = cell & 0xF0;
                col1 = (col + 1) & 0xF;
                row1 = (row + 0x10) & 0xF0;
                grey = which != 1 ? &lights[cell] : &lights[row | col1];
                SET_GREY(p, 0, *grey);
                if (which == 3) {
                    light = lights[row1 | col1];
                } else {
                    light = lights[row1 | col];
                }
                SET_GREY(p, 2, light);
                if (which == 3 || which == 0) {
                    light = lights[row | col1];
                } else {
                    light = lights[row1 | col1];
                }
                SET_GREY(p, 1, light);
            }
            break;
        case 3:
        case 5:
        case 7:
            setlen(p, 12);
            p->gt4.code = ((flags & 0x1000) >> 11) | 0x3C;
            p->gt4w.unkC = uv[0].unk1 | (page & 0xFFFF0000);
            p->gt4w.unk18 = uv[1].unk1 | (page << 16);
            p->gt4w.unk30 = uv[2].unk1;
            p->gt4w.unk24 = uv[3].unk1;
            p->gt4w.unk8 = a->unk0;
            p->gt4w.unk14 = b->unk0;
            p->gt4w.unk2C = c->unk0;
            p->gt4w.unk20 = d->unk0;
            if (kind == 3) {
                flags = (flags << 16) | tex[1].unk1;
                SET_GREY(p, 0, (flags >> 16) & 0xFC);
                SET_GREY(p, 1, (flags >> 10) & 0xFC);
                SET_GREY(p, 3, (flags >> 4) & 0xFC);
                SET_GREY(p, 2, (flags & 0x3F) << 2);
            } else if (kind == 5) {
                s32 twice;
                s32 mask;

                colours = coords->unk0;
                colour = colours[flags & 0xFF].unk1;
                SET_RGB15(p, 0, colour);
                flags = tex[1].unk1;
                colour = colours[flags >> 8].unk1;
                SET_RGB15(p, 1, colour);
                colour = colours[flags & 0xFF].unk1;
                SET_RGB15(p, 3, colour);
                flags = tex[2].unk1;
                colour = colours[flags >> 8].unk1;
                SET_RGB15(p, 2, colour);
            } else {
                s32 col;
                s32 row;
                s32 col1;
                u32 row1;

                SET_GREY(p, 0, D_800A2630[cell]);
    col = cell & 0xF;
    row = cell & 0xF0;
    col1 = (col + 1) & 0xF;

                row1 = (row + 0x10) & 0xF0;
                SET_GREY(p, 1, D_800A2630[row | col1]);
                SET_GREY(p, 3, D_800A2630[row1 | col1]);
                SET_GREY(p, 2, D_800A2630[row1 | col]);
            }
            break;
    }
}

/* A quarter of a quarter of a tile: 4 by 4 cells from the first, (z, x)
   where it is looked at from (cells * 16). */
void func_80065134(UnkStruct_8006429C *tile, UnkStruct_8009FA08 *verts, s32 z, s32 x, u32 first) {
    s32 row;
    u32 at;
    u32 side;
    u32 cell;
    u32 p;
    UnkStruct_800648E8 coords;
    s32 col;
    s32 d;
    u32 *poly;
    s32 n;

    n = 0;
    /* (a byte offset, in the file) */
    poly = (u32 *) ((u8 *) tile->unk5D0 + (tile->unk3CC[first] >> 4));
    coords = tile->unk0;
#ifndef TARGET_PC
    tile = (UnkStruct_8006429C *) &coords; /* fake: the parameter used again for its copy */
#endif
    do {
        p = *poly++;
        side = ((u8 *) SCRATCHPAD)[(p >> 15) & 0x7F] & 7;
        cell = first;
        if (p & 1) {
            p &= ~1;
            n++;
            first++;
            if (!(n & 3)) {
                first = cell + 13;
            }
        }
        if (side == 0) {
            p |= (p >> 11) & 1;
        } else {
            switch (side) {
                case 1:
                    d = (cell & 0xF0) - x;
                    break;
                case 2:
                    d = ((cell << 4) & 0xF0) - z;
                    break;
                case 3:
                    col = (cell << 4) & 0xF0;
                    row = (cell & 0xF0) + 0x10;
                    d = col + row - z - x;
                    break;
                case 4:
                    d = z - x - ((cell << 4) & 0xF0) + (cell & 0xF0);
                    break;
            }
            if (d >= 0) {
                if (!(p & 0x800)) {
                    continue;
                }
                if (d > 0) {
                    goto draw;
                }
            }
            if (!(p & 0x1000)) {
                continue;
            }
        }
    draw:
        at = cell + (cell >> 4);
        at *= 3;
        #ifdef TARGET_PC
        func_800648E8(&verts[at], p, &coords, cell);
#else
        func_800648E8(&verts[at], p, &tile->unk0, cell);
#endif
    } while (n < 16);
}

/* Draws a player's 5 by 5 tiles from (z, x). */
void func_8006531C(s32 z, s32 x, UnkStruct_80064460 *tiles) {
    UnkStruct_8009FA08 *verts;
    s32 dx;
    s32 j;
    s32 dz;
    s32 i;
    s32 col;
    s32 *to;
    UnkStruct_8006429C *tile;
    s32 effect;
    s32 row;
    s32 mask;
    s32 *from;

    from = (s32 *) D_8009B1A4;
    z <<= 8;
    x <<= 8;
    dz = (D_8009F9E4->unk0.unk8 >> 9) - z;
    dx = (D_8009F9E4->unk0.unk0 >> 9) - x;
    verts = D_8009FA08;
    to = SCRATCHPAD;
    D_800A6F38.unk1 = -1;
    for (; (intptr_t) to < (intptr_t) SCRATCHPAD + (intptr_t) sizeof(D_8009B1A4); to++, from++) {
        *to = *from;
    }
    for (i = 5; i > 0; i--) {
        for (j = 5; j > 0; j--) {
            if (tiles->unk0 != 0) {
                mask = tiles->unk0;
                tile = tiles->unk4;
                effect = tile->unk36F;
                if (effect != -1 && effect != D_800A6F38.unk1) {
                    D_800A6F38.unk1 = effect;
                    func_800654F8(D_800A6F38.unk4[effect]);
                }
                D_8009F83C = (func_80065744(tile->unk3C9) << 8) | func_80065744(tile->unk3C8);
                func_800646BC(tile, verts, &tiles->unk8, mask << 16);
                for (row = 0xC0; row >= 0; row -= 0x40) {
                    for (col = 0xC; col >= 0; col -= 4) {
                        if (mask & 1) {
                            func_80065134(tile, verts, dz, dx, row + col);
                        }
                        mask >>= 1;
                    }
                }
            }
            dz -= 0x100;
            tiles++;
        }
        dz += 0x500;
        dx -= 0x100;
    }
}

/* Makes the lights' texture (D_800A2630) by an effect (an entry of
   D_800A6F38), its kind in bits 28 to 31.  0: a wave that moves with the
   time; 1: 51FD8's D_800A2730. */
void func_800654F8(u32 effect) {
    s32 hb;
    s32 c;
    s32 v;
    s32 both;
    s32 shift;
    s32 level;
    s32 hd;
    u8 *half;
    s32 down;
    u8 *to;
    u8 *now;
    s32 base;
    s32 hc;
    s32 row;
    u8 *out;
    s32 step;
    s32 b;
    s32 i;
    s32 mask;
    s32 add;
    s32 time;
    s32 ha;
    s32 d;
    s32 n;
    s32 j;
    s32 a;

    switch (effect >> 28) {
        case 0:
            shift = (effect >> 16) & 0xF;
            out = D_800A2630;
            step = 0x100 << shift;
            both = (effect >> 24) & 0xF;
            down = ((effect >> 20) & 0xF) + 8;
            base = (effect >> 8) & 0xFF;
            time = D_8009FAA4 * (effect & 0xFF);
            mask = (0x1000 << shift) - 1;
            for (i = step * 15; i >= 0; i -= step) {
                row = i;
                if (both == 0) {
                    row = 0;
                }
                for (j = step * 15; j >= 0; j -= step) {
                    shift = time + (j + row);
                    shift &= mask;
                    v = 0;
                    if (shift < 0x1000) {
                        v = func_80018534(shift) >> down;
                    }
                    v = v + base;
                    level = CLAMP_U8(v);
                    *out++ = level;
                }
            }
            break;
        case 1:
            add = (effect >> 8) & 0xFF;
            effect &= 0xFF;
            add <<= effect;
            to = D_800A2630;
            now = D_800A2730.unk0;
            half = D_800A2730.unk100;
            for (n = 0x40; n > 0; n--) {
                a = now[0];
                b = now[1];
                c = now[2];
                ha = half[0];
                d = now[3];
                hb = half[1];
                hc = half[2];
                hd = half[3];
                if (ha < a) {
                    a = ha * 2 - a;
                }
                if (hb < b) {
                    b = hb * 2 - b;
                }
                if (hc < c) {
                    c = hc * 2 - c;
                }
                if (hd < d) {
                    d = hd * 2 - d;
                }
                now += 4;
                half += 4;
                to[0] = (add + a) >> effect;
                to[1] = (add + b) >> effect;
                to[2] = (add + c) >> effect;
                to[3] = (add + d) >> effect;
                to += 4;
            }
            break;
    }
}

/* The texture's offset (0 to 27 rows, of 0x20 texels) of a tile's scrolling
   polygons: speed above 0x20: 0 or 28, in turns. */
s32 func_80065744(s32 speed) {
    s32 rows;

    if (speed == 0) {
        return 0;
    }
    if (speed > 0x20) {
        speed -= 0x20;
        speed = (speed * D_8009FAA4) >> 10;
        rows = 0;
        if (speed & 1) {
            rows = 28;
        }
        return rows;
    }
    if (speed > 0) {
        return ((speed * D_8009FAA4) >> 6) % 28;
    }
    return 27 - ((-speed * D_8009FAA4) >> 6) % 28;
}

void func_80065834(UnkStruct_8002AD58 *actor, UnkStruct_800A3190 *from, UnkStruct_800A3190 *to, s32 player) {
    s32 x0;
    s32 cz;
    s32 z;
    s32 sx;
    s32 cx;
    UnkStruct_80044610 *place;
    u32 colour;
    UnkStruct_8009FA90 *tile;
    u16 px;
    u16 py;
    s32 sum;
    s32 off;
    s32 sz;
    s32 x;
    UnkStruct_800175F8 *box;
    s32 mark;
    s32 radius;
    UnkStruct_8009F9F0 *p;
    SVECTOR corners[4];
    s32 cy;
    s32 i;
    UnkStruct_80044610 out[4];
    UnkStruct_800A3190 at;
    s32 kind;
    UnkStruct_8003CF6C *model;

    mark = actor->unk23;
    model = &actor->unk28;
    if (mark >> 5 == 2 && actor->unk16 == 0x1C && D_8009FA94->unk5C == 1) {
        off = 0;
        if (player != 0) {
            off = 0x50;
        }
        func_800694C8(&at.unk0, &at.unk4, actor->unk28.unk4.unk24.unk8, actor->unk28.unk4.unk24.unk0);
        colour = D_800A6F60[mark & 0x1F];
        if (D_8009FA90 < D_8009F9C0) {
            tile = D_8009FA90++;
        } else {
            tile = D_8009FA90;
        }
        at.unk0 += off;
        SET_TAG(&tile->tpage, 3);
        tile->tpage.code[0] = colour | 0x60000000;

        px = at.unk0 + 0xD;
        py = at.unk4 + MAP_Y;
        tile->sprt.x0 = px;
        tile->sprt.y0 = py;
        tile->tile.unk8.unk0[1] = 0x20002;
    }
    kind = actor->unk16;
    radius = model->unk40;
    if (actor->unk16 == 1) {
        model = &((UnkStruct_80047088 *) actor)->unkAC->unk25C;
        radius = model->unk40;
        radius += radius * 2;
    }
    z = actor->unk28.unk4.unk24.unk8;
    if (z + radius < from->unk0 || z - radius > to->unk0) {
        return;
    }
    x = actor->unk28.unk4.unk24.unk0;
    if (x + radius < from->unk4 || x - radius > to->unk4) {
        return;
    }
    box = &model->unk0->unk34->unk8[model->unk48];
    cx = box->unk0.vx;
    sx = box->unk0.pad;
    cy = box->unk0.vy;
    cz = box->unk0.vz;
    sz = box->unkA;

    if (actor->unk16 == 1) {
        sx *= 3;
        sz *= 3;
    }
    corners[0].vx = cx - sx;
    corners[0].vy = cy;
    corners[0].vz = cz + sz;
    corners[1].vx = cx + sx;
    corners[1].vy = cy;
    corners[1].vz = cz + sz;
    corners[2].vx = cx + sx;
    corners[2].vy = cy;
    corners[2].vz = cz - sz;
    corners[3].vx = cx - sx;
    corners[3].vy = cy;
    corners[3].vz = cz - sz;
    if (actor->unk16 == 1) {
        model = &actor->unk28;
    }
    func_80010750(&model->unk4);
    place = out;
    func_80010234(corners, place, 4);
    sum = 0;
    for (i = 0; i < 4; i++) {
        place = &out[i];
        place->unk8 = ((place->unk8 - from->unk0) * MAP_SCALE) >> 16;
        place->unk0 = ((place->unk0 - from->unk4) * MAP_SCALE) >> 16;
        sum += place->unk4;

    }
    p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
    colour = D_800A6F60[mark & 0x1F];
    sum = 0x400 - (sum >> 8);
    if (sum <= 0) {
        sum = 1;
    }
    SET_TAG_Z(&p->g4, 6, sum);
    p->g4w.unk4 = 0x30808080;
    p->g4w.unk14 = colour;
    p->g4w.unkC = colour;
    p->g4.x0 = (out[0].unk8 + out[1].unk8) / 2;
    p->g4.y0 = (out[0].unk0 + out[1].unk0) / 2;
    p->g4.x1 = out[2].unk8;
    p->g4.y1 = out[2].unk0;
    p->g4.x2 = out[3].unk8;
    p->g4.y2 = out[3].unk0;
    if (actor->unk16 == 1) {
        func_80049100(D_8009F37C, ((out[0].unk8 + out[1].unk8) / 2 + out[2].unk8 + out[3].unk8) / 3 - 4, ((out[0].unk0 + out[1].unk0) / 2 + out[2].unk0 + out[3].unk0) / 3 - 4, (D_8009FA94->unk5C == 1) * 8);
    }
}

#define C1 (col + 1) & 0xF
#define I1 row | col1
#define I2 row1 | col1
#define I3 row1 | col
void func_80065CA8(UnkStruct_8006429C *tile, s32 cell, s32 z, s32 x) {
    s32 count;
    s32 sum;
    u32 corner;
    UnkStruct_80065CA8 at[4];
    UnkStruct_8009F9F0 *p;
    UnkStruct_80016C88 *uv;
    u32 kind;
    s32 row;
    UnkStruct_80016C88 *tex;
    s32 type;
    u32 *poly;
    u32 flags;
    UnkStruct_80016C88 *moved;
    s32 col;
    s8 *points;
    u32 colour;
    s32 page;
    u32 word;
    s32 col1;
    u16 move;
    u8 *corners;
    UnkStruct_80016C88 *colours;
    s32 which;
    s32 row1;
    s32 c;
    s32 light;

    z >>= 16;
    x >>= 16;
    flags = cell >> 4; /* (the point: 17 a row) */
    c = cell;
    which = tile->unk3CC[c];
    poly = (u32 *) ((u8 *) tile->unk5D0 + (which >> 4));
    flags += c;
    points = tile->unkC[flags];
    count = which & 0xF;
    for (; count > 0; count--) {
        word = *poly++;
        type = (word >> 15) & 0x7F;
        if (type >= 0x47) {
            return;
        }
        corners = D_8009AFE8[type].unk0;
        sum = points[corners[0]] + points[corners[1]] + points[corners[2]] + points[corners[3]];
        switch (D_8009B1A4[type] >> 3) {
            case 0:
                at[0].unk0.unk0 = at[2].unk0.unk0 = z;
                at[0].unk0.unk2 = at[1].unk0.unk2 = x;
                at[1].unk0.unk0 = z + 10;
                at[2].unk0.unk2 = x + 10;
                break;
            case 1:
                at[0].unk0.unk0 = at[1].unk0.unk0 = z + 10;
                at[0].unk0.unk2 = x;
                at[2].unk0.unk0 = z;
                at[1].unk0.unk2 = at[2].unk0.unk2 = x + 10;
                break;
            case 2:
                at[0].unk0.unk0 = at[2].unk0.unk0 = z;
                at[0].unk0.unk2 = x;
                at[1].unk0.unk0 = z + 10;
                at[1].unk0.unk2 = at[2].unk0.unk2 = x + 10;
                break;
            case 3:
                at[0].unk0.unk0 = z;
                at[0].unk0.unk2 = at[1].unk0.unk2 = x;
                at[1].unk0.unk0 = at[2].unk0.unk0 = z + 10;
                at[2].unk0.unk2 = x + 10;
                break;
            case 4:
                at[0].unk0.unk0 = at[3].unk0.unk0 = z;
                at[0].unk0.unk2 = at[1].unk0.unk2 = x;
                at[1].unk0.unk0 = at[2].unk0.unk0 = z + 10;
                at[2].unk0.unk2 = at[3].unk0.unk2 = x + 10;
                break;
        }
        p = D_8009F9F0 < D_8009FA28 ? D_8009F9F0++ : D_8009F9F0;
        setaddr(p, 0x400 - sum);
        tex = TILE_TEXTURE(&tile->unk0, word);
        flags = tex->unk1;
        uv = &tile->unk0.unk8.unk1[(word >> 1) & 0x3FF];
        if (flags & 0x800) {
            moved = MOVED_UV;
            move = D_8009F83C;
            moved[0].unk1 = uv[0].unk1 + move;
            moved[1].unk1 = uv[1].unk1 + move;
            moved[2].unk1 = uv[2].unk1 + move;
            moved[3].unk1 = uv[3].unk1 + move;
            uv = MOVED_UV;
        }
        page = D_800A8E80[(flags >> 8) & 7];
        kind = flags >> 13;
        switch (kind) {
            case 0:
                setlen(p, 7);
                p->gt4.code = ((flags & 0x1000) >> 11) | 0x24;
                SET_GREY(p, 0, flags & 0xFC);
                p->ftw.unkC = uv[0].unk1 | (page & 0xFFFF0000);
                p->ftw.unk14 = uv[1].unk1 | (page << 16);
                p->ftw.unk1C = uv[2].unk1;
                p->ftw.unk8 = at[0].unk1;
                p->ftw.unk10 = at[1].unk1;
                p->ftw.unk18 = at[2].unk1;
                break;
            case 1:
                setlen(p, 9);
                p->gt4.code = ((flags & 0x1000) >> 11) | 0x2C;
                SET_GREY(p, 0, flags & 0xFC);
                p->ftw.unkC = uv[0].unk1 | (page & 0xFFFF0000);
                p->ftw.unk14 = uv[1].unk1 | (page << 16);
                p->ftw.unk24 = uv[2].unk1;
                p->ftw.unk1C = uv[3].unk1;
                p->ftw.unk8 = at[0].unk1;
                p->ftw.unk10 = at[1].unk1;
                p->ftw.unk20 = at[2].unk1;
                p->ftw.unk18 = at[3].unk1;
                break;
            case 2:
            case 4:
            case 6:
                setlen(p, 9);
                p->gt4.code = ((flags & 0x1000) >> 11) | 0x34;
                p->gt4w.unkC = uv[0].unk1 | (page & 0xFFFF0000);
                p->gt4w.unk18 = uv[1].unk1 | (page << 16);
                p->gt4w.unk24 = uv[2].unk1;
                p->gt4w.unk8 = at[0].unk1;
                p->gt4w.unk14 = at[1].unk1;
                p->gt4w.unk20 = at[2].unk1;
                if (kind == 2) {
                    flags = (flags << 16) | tex[1].unk1;
                    SET_GREY(p, 0, (flags >> 16) & 0xFC);
                    SET_GREY(p, 1, (flags >> 10) & 0xFC);
                    SET_GREY(p, 2, (flags >> 4) & 0xFC);
                } else if (kind == 4) {
                    u32 twice;
                    s32 mask;

                    colours = tile->unk0.unk0;
                    colour = colours[flags & 0xFF].unk1;
                    SET_RGB15(p, 0, colour);
                    flags = tex[1].unk1;
                    colour = colours[flags >> 8].unk1;
                    SET_RGB15(p, 1, colour);
                    colour = colours[flags & 0xFF].unk1;
                    SET_RGB15(p, 2, colour);
                } else {
                    u8 *lights;
                    u8 *grey;

                    which = flags & 7;
                    lights = D_800A2630;
                    col = c & 0xF;
                    row = c & 0xF0;
                    col1 = (col + 1) & 0xF;
                    row1 = (row + 0x10) & 0xF0;
                    grey = which != 1 ? &lights[c] : &lights[row | col1];
                    SET_GREY(p, 0, *grey);
                    corner = which != 3 ? row1 | col : row1 | col1;
                    SET_GREY(p, 2, lights[corner]);
                    corner = which != 3 && which != 0 ? row1 | col1 : row | col1;
                    SET_GREY(p, 1, lights[corner]);
                }
                break;
            case 3:
            case 5:
            case 7:
                setlen(p, 12);
                p->gt4.code = ((flags & 0x1000) >> 11) | 0x3C;
                p->gt4w.unkC = uv[0].unk1 | (page & 0xFFFF0000);
                p->gt4w.unk18 = uv[1].unk1 | (page << 16);
                p->gt4w.unk30 = uv[2].unk1;
                p->gt4w.unk24 = uv[3].unk1;
                p->gt4w.unk8 = at[0].unk1;
                p->gt4w.unk14 = at[1].unk1;
                p->gt4w.unk2C = at[2].unk1;
                p->gt4w.unk20 = at[3].unk1;
                if (kind == 3) {
                    flags = (flags << 16) | tex[1].unk1;
                    SET_GREY(p, 0, (flags >> 16) & 0xFC);
                    SET_GREY(p, 1, (flags >> 10) & 0xFC);
                    SET_GREY(p, 3, (flags >> 4) & 0xFC);
                    SET_GREY(p, 2, (flags & 0x3F) << 2);
                } else if (kind == 5) {
                    u32 twice;
                    s32 mask;

                    colours = tile->unk0.unk0;
                    colour = colours[flags & 0xFF].unk1;
                    SET_RGB15(p, 0, colour);
                    flags = tex[1].unk1;
                    colour = colours[flags >> 8].unk1;
                    SET_RGB15(p, 1, colour);
                    colour = colours[flags & 0xFF].unk1;
                    SET_RGB15(p, 3, colour);
                    flags = tex[2].unk1;
                    colour = colours[flags >> 8].unk1;
                    SET_RGB15(p, 2, colour);
                } else {
                    s32 col;
                    u32 row;
                    s32 col1;
                    s32 row1;
                    u8 *grey1;
                    u8 *grey2;
                    u8 *grey3;

                    col = c & 0xF;
                    row = c & 0xF0;
                    SET_GREY(p, 0, D_800A2630[c]);
                    col1 = (col + 1) & 0xF;
                    row1 = (row + 0x10) & 0xF0;
                    grey1 = &D_800A2630[row | col1];
                    SET_GREY(p, 1, *grey1);
                    grey2 = &D_800A2630[row1 | col1];
                    SET_GREY(p, 3, *grey2);
                    grey3 = &D_800A2630[row1 | col];
                    SET_GREY(p, 2, *grey3);
                }
                break;
        }
    }
}

/* Keeps a place in the ground that is played in, with z's margin less
   0x4000 and x's 0x14000: 1 if z was out, 2 x. */
s32 func_800665E8(UnkStruct_80044610 *pos, s32 margin) {
    s32 out;
    s32 z;
    s32 x;

    margin -= 0x4000;
    out = 0;
    z = pos->unk8;
    x = pos->unk0;
    if (z < D_800A2950.unk0 + margin) {
        pos->unk8 = D_800A2950.unk0 + margin;
        out = 1;
    } else if (z > D_800A2950.unk4 - margin) {
        pos->unk8 = D_800A2950.unk4 - margin;
        out = 1;
    }
    if (x < D_800A2950.unk8 + 0x14000) {
        pos->unk0 = D_800A2950.unk8 + 0x14000;
        out |= 2;
    } else if (x > D_800A2950.unkC - 0x14000) {
        pos->unk0 = D_800A2950.unkC - 0x14000;
        out |= 2;
    }
    return out;
}

/* The places of a UnkStruct_800426A8 that show, on the map from `from`,
   (sizez, sizex) big: rings that grow. */
void func_80066684(UnkStruct_800426A8 *obj, UnkStruct_800A3190 *from, s32 sizez, s32 sizex) {
    SVECTOR pos;
    u32 bits;
    s32 radius;
    s32 r;
    s32 i;
    s32 d;

    if (obj == NULL) {
        return;
    }
    bits = obj->unkA4;
    if (!(bits & 0x492492)) {
        return;
    }
    r = (D_8009FAA4 & 0xFF) * 2;
    pos.vz = 0x1000;
    radius = r * 0x67;
    sizez += radius;
    sizex += radius;
    for (i = 0; i < 8; i++) {
        if (bits & 2) {
            d = (obj->unkB0[i].unk0.unk0 << 9) - from->unk0;
            if (d + radius >= 0 && d < sizez) {
                d = (u32) (d * 5) >> 12;
                pos.vx = d;
                d = (obj->unkB0[i].unk0.unk2 << 9) - from->unk4;
                if (d + radius >= 0 && d < sizex) {
                    d = (u32) (d * 5) >> 12;
                    pos.vy = d;
                    func_8001484C(&pos, D_800A6F60[obj->unkA8[i] & 0x1F] << 8, 0, 0x20, r, 0xE00, 0);
                }
            }
        }
        bits >>= 3;
    }
}

void func_8006680C(UnkStruct_80047088 *actor, UnkStruct_80044610 *pos) {
    UnkStruct_800A3190 from;
    UnkStruct_800A3190 to;
    s32 margin;
    s32 m2;
    s32 a;
    s32 row0;
    s32 col0;
    s32 dz;
    s32 dx;
    s32 size;
    s32 tz;
    s32 half;
    s32 tx;
    s32 z;
    s32 i;
    s32 mx;
    s32 j;
    s32 r;
    s32 mz;
    s32 c;
    s32 w;
    s32 h;
    s32 effect;
    UnkStruct_8006429C *tile;

    size = 0x20;
    if (D_8009FA0C >= 2) {
        size = 0x10;
    }
    half = (u32) size / 2;
    margin = MAP_CELLS(half) / MAP_SCALE;
    func_800665E8(pos, margin);
    dz = pos->unk8;
    row0 = dz >> 13;
    margin = dz - margin;
    from.unk0 = margin;
    dz &= 0x1FFF;
    dz *= MAP_SCALE;
    row0 -= half;
    dx = pos->unk0;
    col0 = dx >> 13;
    D_800A6F38.unk1 = -1;
    from.unk4 = dx - 0x18000;
    dx &= 0x1FFF;
    dx *= MAP_SCALE;
    col0 -= 0xC;

    for (tx = col0 >> 4; tx <= (col0 + MAP_COLS) >> 4; tx++) {
        for (tz = row0 >> 4; tz <= (row0 + size) >> 4; tz++) {
            tile = D_8009F808[(D_8009F80C->unk24[tz + D_8009F80C->unk4 * tx] >> 2) & 0x3FFF];
            effect = tile->unk36F;
            if (effect != -1 && effect != D_800A6F38.unk1) {
                D_800A6F38.unk1 = effect;
                func_800654F8(D_800A6F38.unk4[effect]);
            }
            D_8009F83C = (func_80065744(tile->unk3C9) << 8) | func_80065744(tile->unk3C8);
            for (i = 0; i < 16; i++) {
                c = tx * 16 + i - col0;
                if (c < 0) {
                    continue;
                }
                if (c >= MAP_COLS + 2) {
                    break;
                }
                for (j = 0; j < 16; j++) {
                    r = tz * 16 + j - row0;
                    if (r < 0) {
                        continue;
                    }
                    if (r > size) {
                        break;
                    }
                    func_80065CA8(tile, i * 16 + j, MAP_CELLS(r) - dz, MAP_CELLS(c) - dx);
                }
            }
        }
    }
    m2 = MAP_CELLS(size) / MAP_SCALE;
    to.unk0 = from.unk0 + m2;
    to.unk4 = from.unk4 + MAP_COLS * 0x2000;
    func_8004ED18(&from, &to, actor->unkAC->unkC1);
    func_800694C8(&mz, &mx, from.unk0, from.unk4);
    w = m2 * ((s32) D_800A2950.unk10 >> 8);
    w >>= 24;
    z = mz + w;
    a = CLAMP_MAP(z);
    mz = a - w;
    h = ((s32) D_800A2950.unk14 >> 8) * (MAP_COLS * 0x2000);
    h >>= 24;
    c = mx + h;
    c = CLAMP_MAP(c);
    mx = c - h;
    r = 0;
    if (actor->unkAC->unkC1 != 0) {
        r = 0x50;
    }
    func_8001C214(0x7FFF, (r + 0xD + mz) * 2, (mx + MAP_Y) * 2, w * 2, h * 2, 1);
    func_80066684(actor->unkAC->unk300, &from, MAP_CELLS(size) / MAP_SCALE, MAP_COLS * 0x2000);
}

/* Where a player looks at the ground's height, and which tiles show. */
#ifdef NON_MATCHING
/* 32 differing words (us 32, eu 32, de 32): the registers of the two sums' intermediates.
   The original's first factor, first value and second factor share $v0 (one variable, set
   three times), and the camera's y and the first product share $a2; the second product and
   value are locals of their own.  `at` is computed first, in $a1. */
void func_80066C9C(s32 player, UnkStruct_80047088 *actor) {
    s32 z;
    s32 v;
    s32 x;
    s32 scale;
    s32 ground;
    UnkStruct_800A3190 *at;
    s32 t;
    s32 q;

    func_80017B60(actor->unkAC->unkAC);
    func_80010820(&D_8009F9E4->unk28.unk0);
    v = actor->unk0.unk28.unk4.unk24.unk4;
    ground = MAX0(v);
    scale = DIV_FIXED16(D_8009F9E4->unk58.unk24.unk4 - ground, D_8009F9E4->unk58.unk0.unk0[2].unk4);
    at = D_800A3190;
    at += player;
    t = D_8009F9E4->unk58.unk0.unk0[2].unk8;
    q = MUL_FIXED16_K(scale, t);
    t = D_8009F9E4->unk58.unk24.unk8;
    t -= q;
    at->unk0 = t;
    z = at->unk0;
    t = D_8009F9E4->unk58.unk0.unk0[2].unk0;
    t = MUL_FIXED16_K(scale, t);
    x = D_8009F9E4->unk58.unk24.unk0;
    x -= t;
    at->unk4 = x;
    x = at->unk4;
    z >>= 17;
    z -= 2;
    x = (x >> 17) - 2;
    func_80064460(z, x, D_800AB3B8[player]);
    D_8009F834[player][0] = z;
    D_8009F834[player][1] = x;
}
#else
INCLUDE_ASM("asm/nonmatchings/550BC", func_80066C9C);
#endif

/* Draws what a player sees. */
void func_80066E98(s32 player, UnkStruct_80047088 *actor) {
    UnkStruct_80064460 *tiles;
    s32 z;
    s32 x;

    func_80017B60(actor->unkAC->unkAC);
    func_80010820(&D_8009F9E4->unk28.unk0);
    tiles = D_800AB3B8[player];
    z = D_8009F834[player][0];
    x = D_8009F834[player][1];
    func_8006531C(z, x, tiles);
    func_80010820(&D_8009F9E4->unk28.unk0);
    func_8004A924(z, x, tiles);
    func_80084398(z, x, tiles);
    func_80062EB8(player);
    func_8003F6E4(player);
}

/* A shift by 0, of the normal's: by 32 in the original, whose low five bits
   the R3000A takes. */
#ifdef TARGET_PC
#define SHIFT_0 0
#else
#define SHIFT_0 0x20
#endif
s32 func_80066F78(UnkStruct_80044610 *pos, UnkStruct_80044610 *up, s32 *kind, UnkStruct_8002AD58 **on) {
    s32 da;
    s32 best;
    s32 row;
    s32 fz;
    s32 cell;
    s32 fx;
    s32 entry;
    s32 x;
    s32 az;
    s32 ax;
    s32 index;
    s32 there;
    u8 value;
    s32 top;
    s32 z;
    u32 under;
    s32 col;
    s32 bx;
    s32 height;
    u32 over;
    s32 a;
    s32 bz;
    s32 db;
    s32 n;
    s32 above;
    s32 neg;
    s32 b;
    s32 c;
    s32 half;
    s32 t;
    s32 u;
    u32 p;
    s32 type;
    u32 *poly;
    s8 *points;
    u8 *corners;
    UnkStruct_8006429C *tile;
    UnkStruct_8002AD58 *actor;

    if (kind != NULL) {
        *kind = 0;
    }
    top = pos->unk4;
    z = pos->unk8;
    x = pos->unk0;
    if (z < 0 || (row = z >> 17) >= D_8009F80C->unk4 - 1 || x < 0 || (col = x >> 17) >= D_8009F80C->unk8 - 1) {
        return 0;
    }
    index = D_8009F80C->unk24[row + D_8009F80C->unk4 * col];
    index >>= 2;
    index &= 0x3FFF;
    tile = D_8009F808[index];
    t = x >> 13;
    t &= 0xF;
    cell = t * 16 + ((z >> 13) & 0xF);
    t += cell;
    points = tile->unkC[t];
    cell = tile->unk3CC[cell];
    top += 0x200;
    poly = (u32 *) ((u8 *) tile->unk5D0 + (cell >> 4));
    if (!(cell & 0xF)) {
        return 0;
    }
    n = cell & 0xF;
    above = 0x40000000;
    best = (s32) 0xC0000000;
    fz = (z * 8) & 0xFFFF;
    fx = (x * 8) & 0xFFFF;
    for (entry = n; entry > 0; entry--) {
        p = *poly++;
        type = (p >> 15) & 0x7F;
        if (type >= 0x47) {
            break;
        }
        value = (p >> 13) & 3;
        if (value == 0 || !(tile->unk370[value] & 0x40)) {
            if (func_80067480(points, type, fz, fx, &height)) {
                if (height < above) {
                    above = height;
                    over = p;
                }
                if (height < top && height > best) {
                    best = height;
                    under = p;
                }
            }
        }
    }
    if (above == 0x40000000) {
        return 0;
    }
    if (best == (s32) 0xC0000000) {
        best = above;
        under = over;
    }
    if (on != NULL) {
        actor = func_8006320C(pos, up, &there, &value);
        if (actor != NULL && there >= best) {
            if (up != NULL) {
                *up = actor->unk28.unk4.unk0.unk0[1];
            }
            *on = actor;
            if (kind != NULL) {
                *kind = value;
            }
            return there;
        }
        *on = NULL;
    }
    if (kind != NULL && top - best < 0x2000) {
        *kind = tile->unk370[(under >> 13) & 3];
    }
    if (up != NULL) {
        neg = 0;
        ax = 5;
        type = (under >> 15) & 0x7F;
        corners = D_8009AFE8[type].unk0;
        a = points[corners[0]];
        b = points[corners[1]];
        c = points[corners[2]];
        da = b - a;
        db = c - a;
        if (type >= 0x3C) {
            if (fx < fz) {
                bx = SHIFT_0;
                az = 5;
                bz = 5;
            } else {
                da = db;
                bz = 5;
                bx = 5;
                az = SHIFT_0;
                db = points[corners[3]] - a;
            }
        } else {
            half = D_8009B1A4[type];
            switch (half >> 3) {
                case 0:
                    az = SHIFT_0;
                    bx = SHIFT_0;
                    bz = 5;
                    break;
                case 1:
                    bx = 5;
                    bz = SHIFT_0;
                    az = 5;
                    neg = 1;
                    break;
                case 2:
                    az = SHIFT_0;
                    bz = 5;
                    bx = 5;
                    break;
                case 3:
                    bx = SHIFT_0;
                    az = 5;
                    bz = 5;
                    break;
            }
        }
        up->unk8 = (db << bx) - (da << ax);
        t = 1 << (ax + bz);
        u = 1 << (az + bx);
        if (neg) {
            da = -da;
        }
        up->unk4 = neg ? t + u : t - u;
        up->unk0 = (da << az) - (db << bz);
        func_8001A180(up);
    }
    return best;
}

/* The height at (z, x) of a cell (16 bits each) on a polygon of the kind,
   from the cell's first point; 0 if it isn't on it. */
s32 func_80067480(s8 *points, u32 kind, s32 z, s32 x, s32 *out) {
    u8 *corners;
    s32 half;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 h0;
    s32 h1;

    corners = D_8009AFE8[kind].unk0;
    a = points[corners[0]];
    b = points[corners[1]];
    c = points[corners[2]];
    if (kind >= 0x3C) {
        d = points[corners[3]];
        h0 = (a << 7) + (((b - a) * z) >> 9);
        h1 = (d << 7) + (((c - d) * z) >> 9);
    } else {
        half = D_8009B1A4[kind];
        switch (half >> 3) {
            case 0:
                if (x + z > 0x10000) {
                    return 0;
                }
                h0 = (a << 7) + (((b - a) * z) >> 9);
                h1 = (c << 7) + (((b - c) * z) >> 9);
                break;
            case 1:
                if (x + z <= 0xFFFF) {
                    return 0;
                }
                h0 = (c << 7) + (((a - c) * z) >> 9);
                h1 = (c << 7) + (((b - c) * z) >> 9);
                break;
            case 2:
                if (x < z) {
                    return 0;
                }
                h0 = (a << 7) + (((b - a) * z) >> 9);
                h1 = (c << 7) + (((b - c) * z) >> 9);
                break;
            case 3:
                if (z < x) {
                    return 0;
                }
                h0 = (a << 7) + (((b - a) * z) >> 9);
                h1 = (a << 7) + (((c - a) * z) >> 9);
                break;
        }
    }
    *out = h0 * 2 + (((h1 - h0) * x) >> 15);
    return 1;
}

/* The ground's height at a place: which 0, 1 or 2: from the lowest up; -1:
   the highest; -2: the lowest; -3: 0, as where there is none. */
s32 func_80067684(UnkStruct_80044610 *pos, s32 which) {
    s32 heights[8];
    UnkStruct_8006429C *tile;
    u32 *poly;
    s8 *points;
    s32 count;
    s32 i;
    s32 j;
    s32 fz;
    s32 fx;
    s32 z;
    s32 x;
    s32 row;
    s32 cell;
    s32 index;
    s32 n;

    if (which == -3) {
        return 0;
    }
    z = pos->unk8;
    x = pos->unk0;
    if (z < 0 || z >> 17 >= D_8009F80C->unk4 - 1 || x < 0 || x >> 17 >= D_8009F80C->unk8 - 1) {
        return 0;
    }
    row = (x >> 13) & 0xF;
    cell = row * 16 + ((z >> 13) & 0xF);
    index = D_8009F80C->unk24[(z >> 17) + D_8009F80C->unk4 * (x >> 17)];
    index >>= 2;
    index &= 0x3FFF;
    tile = D_8009F808[index];
    row += cell;
    cell = tile->unk3CC[cell];
    /* (a byte offset, in the file) */
    poly = (u32 *) ((u8 *) tile->unk5D0 + (cell >> 4));
    points = tile->unkC[row];
    n = cell & 0xF;
    if (n == 0) {
        return 0;
    }
    count = 0;
    fz = (z << 3) & 0xFFFF;
    fx = (x << 3) & 0xFFFF;
    for (i = n; i > 0; i--) {
        cell = (*poly++ >> 15) & 0x7F;
        if (cell >= 0x47) {
            break;
        }
        if (func_80067480(points, cell, fz, fx, &heights[count]) != 0) {
            count++;
        }
    }
    if (count <= 0) {
        return 0;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (heights[i] > heights[j]) {
                SWAP(heights[i], heights[j]);
            }
        }
    }
    switch (which) {
        case -2:
            return heights[0];
        case -1:
            return heights[count - 1];
        case 0:
        case 1:
        case 2:
            return heights[which];
    }
    return 0;
}

#ifdef TARGET_PC
/* What func_80067914 has in `best` (its $s1) when no wall's test set it: its
   caller's xline, a line of cells, or, when it needed none, that one's
   caller's $s1, mostly a small number or a pointer (negative): 0 here, and
   the last wall found stays. */
static s32 port_wall_best;
#endif

s32 func_80067914(UnkStruct_800A2600 *from, UnkStruct_800A2600 *to, UnkStruct_80044610 *out, s32 *height, s32 floors) {
    s32 h0;
    s32 z;
    s32 c;
    s32 cell;
    u32 word;
    s8 *points;
    s32 index;
    s32 vz;
    s32 z0;
    s32 b;
    s32 side;
    u8 *corners;
    s32 type;
    s32 low;
    s32 vx;
    s32 y0;
    s32 x;
    s32 d0;
    s32 y1;
    s32 dx;
    s32 high;
    s32 best;
    s32 count;
    s32 x0;
    s32 oz;
    s32 hit;
    s32 ux;
    s32 shape;
    s32 d;
    UnkStruct_800A2600 *place;
    s32 dist;
    UnkStruct_800A2600 *end;
    s32 a;
    s32 row;
    UnkStruct_8006429C *tile;
    s32 d1;
    u32 *poly;
    s32 h1;

    z = from->unk0 + to->unk0;
    x = from->unk4 + to->unk4;
    z /= 2;
    z0 = z >> 13;
    x /= 2;
    x0 = x >> 13;
    index = D_8009F80C->unk24[(z >> 17) + D_8009F80C->unk4 * (x >> 17)];
    row = x0 & 0xF;
    index >>= 2;
    cell = row * 16 + (z0 & 0xF);
    index &= 0x3FFF;
    hit = -1;
    row += cell;
    tile = D_8009F808[index];
    cell = tile->unk3CC[cell];
    z0 <<= 13;
    poly = (u32 *) ((u8 *) tile->unk5D0 + (cell >> 4));
    D_800A2600.unk0 = from->unk0 - z0;
    x0 <<= 13;
    D_800A2600.unk4 = from->unk4 - x0;
    points = tile->unkC[row];
    D_800A2600.unk8 = from->unk8;
    D_800A2610.unk0 = to->unk0 - z0;
    D_800A2610.unk4 = to->unk4 - x0;
    count = cell & 0xF;
    D_800A2610.unk8 = to->unk8;
#ifdef TARGET_PC
    best = port_wall_best;
#endif
    for (; count > 0; count--) {
        word = *poly++;
        type = (word >> 15) & 0x7F;
        if (type < 0x47) {
            if (!floors) {
                continue;
            }
            corners = D_8009AFE8[type].unk0;
            a = points[corners[0]];
            b = points[corners[1]];
            c = points[corners[2]];
            high = a;
            low = a;
            if (a < b) {
                high = b;
            } else if (b < a) {
                low = b;
            }
            if (high < c) {
                high = c;
            } else if (c < low) {
                low = c;
            }
            y0 = from->unk8 >> 8;
            y1 = to->unk8 >> 8;
            end = to;
            if (y1 < y0) {
                end = from;
                SWAP(y0, y1);
            }
            if (high < y0 || y1 < low) {
                continue;
            }
            d = a;
            oz = 0;
            dx = 0x20;
            switch (D_8009B1A4[type] >> 3) {
                case 0:
                    ux = 0;
                    vz = 0;
                    vx = 0x20;
                    break;
                case 1:
                    d = b;
                    oz = 0x20;
                    vz = 0x20;
                    vx = 0;
                    ux = -0x20;
                    break;
                case 2:
                    ux = 0;
                    vx = 0x20;
                    vz = 0x20;
                    break;
                case 3:
                case 4:
                    vz = 0;
                    ux = 0x20;
                    vx = 0x20;
                    break;
            }
            b -= a;
            c -= a;
            y0 = ux * b - c * vx;
            shape = dx * vx - ux * vz;
            high = c * vz - dx * b;
            d0 = D_800A2600.unk4 * y0 + (D_800A2600.unk0 - oz) * high + (D_800A2600.unk8 - (d << 8)) * shape;
            d1 = D_800A2610.unk4 * y0 + (D_800A2610.unk0 - oz) * high + (D_800A2610.unk8 - (d << 8)) * shape;
            if ((d0 ^ d1) > 0) {
                continue;
            }
            if (height != NULL) {
                *height = end->unk8;
            }
            if (out != NULL) {
                out->unk0 = end->unk4;
                out->unk4 = end->unk8;
                out->unk8 = end->unk0;
            }
            return (tile->unk370[(word >> 13) & 3] << 8) | 5;
        }
        side = D_8009B1A4[type];
        shape = side >> 3;
        side &= 7;
        switch (side) {
            case 1:
                if (D_800A2600.unk4 > 0 && D_800A2610.unk4 > 0) {
                    continue;
                }
                break;
            case 2:
                if (D_800A2600.unk0 > 0 && D_800A2610.unk0 > 0) {
                    continue;
                }
                break;
            case 3:
                dist = D_800A2600.unk0 + D_800A2600.unk4 - 0x2000;
                best = D_800A2610.unk0 + D_800A2610.unk4 - 0x2000;
                dist ^= best;
                if (best != 0 && dist >= 0) {
                    continue;
                }
                break;
            case 4:
                dist = D_800A2600.unk0 - D_800A2600.unk4;
                best = D_800A2610.unk0 - D_800A2610.unk4;
                dist ^= best;
                if (best != 0 && dist >= 0) {
                    continue;
                }
                break;
        }
        corners = D_8009AFE8[type].unk0;
        a = points[corners[0]];
        b = points[corners[1]];
        c = points[corners[2]];
        d = points[corners[3]];
        switch (side) {
            case 1:
                if (shape == 12) {
                    d = c;
                    c = b;
                    b = a;
                } else if (shape == 11) {
                    d = c;
                }
                end = D_800A2600.unk4 != 0 ? &D_800A2610 : &D_800A2600;
                dist = end->unk0;
                break;
            case 2:
                if (shape == 10) {
                    d = c;
                    c = b;
                    b = a;
                } else if (shape == 9) {
                    d = c;
                }
                end = D_800A2600.unk0 != 0 ? &D_800A2610 : &D_800A2600;
                dist = end->unk4;
                break;
            case 3:
                if (shape == 6) {
                    d = c;
                    c = b;
                    b = a;
                } else if (shape == 5) {
                    d = b;
                    b = c;
                    c = d;
                }
                if (D_800A2600.unk0 == D_800A2610.unk0) {
                    end = &D_800A2600;
                } else {
                    s32 dx;
                    s32 u;
                    s32 dz;
                    s32 size;
                    s32 t;
                    s32 q;

                    dz = D_800A2610.unk0 - D_800A2600.unk0;
                    dx = D_800A2610.unk4 - D_800A2600.unk4;
                    t = dx + dz;
                    if (t == 0) {
                        return 0;
                    }
                    u = D_800A2600.unk0 * dx;
                    size = 0x2000;
                    u = (u + (size - D_800A2600.unk4) * dz) / t;
                    q = (D_800A2610.unk8 - D_800A2600.unk8) * (u - D_800A2600.unk0) / dz;
                    D_800A2620.unk8 = D_800A2600.unk8 + q;
                    D_800A2620.unk0 = u;
                    size -= u;
                    D_800A2620.unk4 = size;
                    end = &D_800A2620;
                }
                dist = end->unk0;
                break;
            case 4:
                if (shape == 8) {
                    d = c;
                    c = b;
                    b = a;
                } else if (shape == 7) {
                    d = c;
                }
                if (D_800A2600.unk0 == D_800A2610.unk0) {
                    end = &D_800A2600;
                } else {
                    s32 dx;
                    s32 dz;
                    s32 u;
                    s32 t;
                    s32 q;

                    dz = D_800A2610.unk0 - D_800A2600.unk0;
                    dx = D_800A2610.unk4 - D_800A2600.unk4;
                    t = dx - dz;
                    if (t == 0) {
                        return 0;
                    }
                    u = D_800A2600.unk0 * dx - D_800A2600.unk4 * dz;
                    u /= t;
                    q = (D_800A2610.unk8 - D_800A2600.unk8) * (u - D_800A2600.unk0) / dz;
                    D_800A2620.unk8 = D_800A2600.unk8 + q;
                    D_800A2620.unk4 = u;
                    D_800A2620.unk0 = u;
                    end = &D_800A2620;
                }
                dist = end->unk0;
                break;
        }
        h0 = (a << 8) + (((d - a) * dist) >> 5);
        h1 = (b << 8) + (((c - b) * dist) >> 5);
        if (h1 < h0) {
            SWAP(h0, h1);
        }
        if (end->unk8 < h1 && h0 < end->unk8) {
            hit++;
            place = &D_800A32A0[hit];
            *place = *end;
            D_800A3260[hit] = word;
            D_800A3280[hit] = side;
            D_800A3300[hit] = h1;
        }
    }
    if (hit < 0) {
        return 0;
    }
    if (hit > 0) {
        /* The nearest: best is what the last wall's test left, or was never
           set (port_wall_best). */
        for (count = hit; count >= 0; count--) {
            dist = LENGTH2(D_800A32A0[count].unk0 - D_800A2600.unk0, D_800A32A0[count].unk4 - D_800A2600.unk4);
            if (dist < best) {
                best = dist;
                hit = count;
            }
        }
    }
    if (height != NULL) {
        *height = D_800A3300[hit];
    }
    if (out != NULL) {
        UnkStruct_800A2600 *q = &D_800A32A0[hit];

        out->unk0 = q->unk4 + x0;
        out->unk4 = q->unk8;
        out->unk8 = q->unk0 + z0;
    }
    return D_800A3280[hit] | (tile->unk370[(D_800A3260[hit] >> 13) & 3] << 8);
}

s32 func_800684AC(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out, s32 *height, s32 floors) {
    s32 x0;
    s32 dz;
    s32 y1;
    s32 stepz;
    s32 atw;
    s32 xstep;
    s32 atz;
    s32 t;
    s32 stepw;
    s32 stepx;
    s32 z1;
    s32 x1;
    s32 dy;
    UnkStruct_800A2600 from;
    s32 flags;
    s32 aty;
    s32 n;
    s32 z0;
    UnkStruct_800A2600 to;
    s32 atx;
    s32 zline;
    s32 limit;
    s32 stepy;
    s32 xline;
    s32 dx;
    s32 y0;

    flags = 0;
    x0 = a->unk0 << 5;
    z0 = a->unk8 << 5;
    y0 = a->unk4 << 5;
    x1 = b->unk0 << 5;
    z1 = b->unk8 << 5;
    y1 = b->unk4 << 5;
    limit = (D_8009F80C->unk4 - 1) << 22;
    if (z0 < 0 || z0 >= limit || z1 < 0 || z1 >= limit) {
        return 0;
    }
    limit = (D_8009F80C->unk8 - 1) << 22;
    if (x0 < 0 || x0 >= limit || x1 < 0 || x1 >= limit) {
        return 0;
    }
    dy = y1 - y0;
    dz = z1 - z0;
    dx = x1 - x0;
    if (ABS_SHIFT(dz) < ABS_SHIFT(dx)) {
        flags = 1;
        SWAP(z0, x0);
        SWAP(z1, x1);
        SWAP(dz, dx);
    }
    if (dz < 0) {
        flags |= 2;
        z0 = -z0;
        z1 = -z1;
        x0 = -x0;
        x1 = -x1;
        dz = -dz;
        dx = -dx;
    }
    if ((z1 >> 18) == (z0 >> 18)) {
        zline = 0x40000000;
    } else {
        zline = ((z0 >> 18) + 1) << 18;
        if (dz >= 0x80) {
            stepx = DIV_FIXED16(dx, dz >> 5);
        } else {
            stepx = dx << 10;
        }
        atx = x0 + (MUL_FIXED16(zline - z0, stepx) >> 5);
        if (dz >= 0x80) {
            stepy = DIV_FIXED16(dy, dz >> 5);
        } else {
            stepy = dy << 10;
        }
        aty = y0 + (MUL_FIXED16(zline - z0, stepy) >> 5);
    }
    n = (x1 >> 18) - (x0 >> 18);
    if (n > 0) {
        xline = ((x0 >> 18) + 1) << 18;
        if (n > 1) {
            if (dx >= 0x80) {
                stepz = DIV_FIXED16(dz, dx >> 5);
            } else {
                stepz = dz << 10;
            }
            atz = z0 + (MUL_FIXED16(xline - x0, stepz) >> 5);
            if (dx >= 0x80) {
                stepw = DIV_FIXED16(dy, dx >> 5);
            } else {
                stepw = dy << 10;
            }
            atw = y0 + (MUL_FIXED16(xline - x0, stepw) >> 5);
        } else {
            stepz = 0x40000000;
            atz = z0 + MUL_FIXED16_K(dz, DIV_FIXED16(xline - x0, dx));
            atw = y0 + MUL_FIXED16_K(dy, DIV_FIXED16(xline - x0, dx));
        }
        xstep = 0x40000;
    } else if (n < 0) {
        xline = (x0 >> 18) << 18;
        if (n < -1) {
            if (-dx >= 0x80) {
                stepz = -DIV_FIXED16(dz, dx >> 5);
            } else {
                stepz = -dz << 10;
            }
            atz = z0 - (MUL_FIXED16(xline - x0, stepz) >> 5);
            if (-dx >= 0x80) {
                stepw = -DIV_FIXED16(dy, dx >> 5);
            } else {
                stepw = -dy << 10;
            }
            atw = y0 - (MUL_FIXED16(xline - x0, stepw) >> 5);
        } else {
            stepz = 0x40000000;
            atz = z0 + MUL_FIXED16_K(dz, DIV_FIXED16(xline - x0, dx));
            atw = y0 + MUL_FIXED16_K(dy, DIV_FIXED16(xline - x0, dx));
        }
        xstep = -0x40000;
    } else {
        atz = 0x40000000;
#ifdef TARGET_PC
        xline = 0;
#endif
    }
    to.unk0 = (z0 + 0x10) >> 5;
    to.unk4 = (x0 + 0x10) >> 5;
    to.unk8 = y0 >> 5;
    if (flags & 2) {
        to.unk0 = -to.unk0;
        to.unk4 = -to.unk4;
    }
    if (flags & 1) {
        SWAP(to.unk0, to.unk4);
    }
    stepz >>= 3;
    stepx >>= 3;
    stepw >>= 3;
    stepy >>= 3;
    while (zline < z1 || atz < z1) {
        from = to;
        if (zline <= atz) {
            to.unk0 = (zline + 0x10) >> 5;
            to.unk4 = (atx + 0x10) >> 5;
            zline += 0x40000;
            atx += stepx;
            to.unk8 = (aty + 0x10) >> 5;
            aty += stepy;
        } else {
            to.unk0 = (atz + 0x10) >> 5;
            to.unk4 = (xline + 0x10) >> 5;
            to.unk8 = (atw + 0x10) >> 5;
            xline += xstep;
            atz += stepz;
            atw += stepw;
        }
        if (flags & 2) {
            to.unk0 = -to.unk0;
            to.unk4 = -to.unk4;
        }
        if (flags & 1) {
            SWAP(to.unk0, to.unk4);
        }
#ifdef TARGET_PC
        port_wall_best = xline;
#endif
        t = func_80067914(&from, &to, out, height, floors);
        if (t != 0) {
            return t;
        }
    }
    from = to;
    to.unk0 = (z1 + 0x10) >> 5;
    to.unk4 = (x1 + 0x10) >> 5;
    to.unk8 = y1 >> 5;
    if (flags & 2) {
        to.unk0 = -to.unk0;
        to.unk4 = -to.unk4;
    }
    if (flags & 1) {
        SWAP(to.unk0, to.unk4);
    }
#ifdef TARGET_PC
    port_wall_best = xline;
#endif
    return func_80067914(&from, &to, out, height, floors);
}

/* The same with a margin of 0x800. */
s32 func_8006943C(UnkStruct_80044610 *pos) {
    s32 out;
    s32 z;
    s32 x;
    s32 end;

    out = 0;
    z = pos->unk8;
    x = pos->unk0;
    end = D_800A2950.unk0 + 0x800;
    if (z < end || (end = D_800A2950.unk4 - 0x800, end < z)) {
        pos->unk8 = end;
        out = 1;
    }
    end = D_800A2950.unk8 + 0x800;
    if (x < end || (end = D_800A2950.unkC - 0x800, end < x)) {
        pos->unk0 = end;
        out |= 2;
    }
    return out;
}

/* Where (z, x) is on the map of the whole ground, 0 to 0x35 each way. */
void func_800694C8(s32 *outz, s32 *outx, s32 z, s32 x) {
    if (D_8009F80C != NULL) {
        z -= D_800A2950.unk0;
        z *= (s32) D_800A2950.unk10 >> 8;
        z += 0x800000;
        z >>= 24;
        x -= D_800A2950.unk8;
        x *= (s32) D_800A2950.unk14 >> 8;
        x += 0x800000;
        x >>= 24;
        if (z >= 0) {
            if (z < 0x36) {
                *outz = z;
            } else {
                *outz = 0x35;
            }
        } else {
            *outz = 0;
        }
        if (x >= 0) {
            if (x < 0x36) {
                *outx = x;
            } else {
                *outx = 0x35;
            }
        } else {
            *outx = 0;
        }
    } else {
        *outx = 0;
        *outz = 0;
    }
}

/* Where a player looks, its height 0. */
void func_80069580(u32 player, UnkStruct_80044610 *out) {
    s32 z;

    z = D_800A3190[player].unk0;
    out->unk4 = 0;
    out->unk8 = z;
    out->unk0 = D_800A3190[player].unk4;
}

/* Makes D_800A2940's heights: 8 by 8 a tile, each the highest of 6 bytes
   of two rows of points, then smoothed with those around it (never below
   itself). */
#define MAX2(a, b) ((a) < (b) ? (b) : (a))
void func_800695A8(void) {
    s8 *out;
    s8 *q;
    s8 *points;
    s32 k;
    s32 i;
    s32 index;
    s8 *map;
    s8 *high;
    s32 width;
    s8 *after;
    s32 sum;
    s32 edge;
    s8 *p;
    s32 height;
    s32 m;
    s32 j;
    s8 *before;
    s32 max;
    s32 l;
    s8 *at;

    width = D_8009F80C->unk4 - 1;
    width -= D_8009F80C->unk18 * 2;
    width += 2;
    height = D_8009F80C->unk8 - 1;
    height -= D_8009F80C->unk18 * 2;
    height += 2;
    high = func_80017EBC(width * height * 64, 1);
    edge = D_8009F80C->unk18 - 1;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            index = D_8009F80C->unk24[j + edge + D_8009F80C->unk4 * (i + edge)];
            index >>= 2;
            index &= 0x3FFF;
            points = D_8009F808[index]->unkC[0];
            for (k = 0; k < 8; k++) {
                index = (i * 8 + k) * 8;
                at = high + (width * index + j * 8);
                for (l = 0; l < 8; l++) {
                    p = points + (k * (17 * 2 * 3) + l * 6);
                    q = p + 17 * 3;
                    max = -0x80;
                    for (m = 0; m < 6; m++) {
                        sum = p[m];
                        if (max < sum) {
                            max = sum;
                        }
                        sum = q[m];
                        if (max < sum) {
                            max = sum;
                        }
                    }
                    at[l] = max;
                }
            }
        }
    }
    width *= 8;
    height *= 8;
    map = func_80017EBC(width * height, 2);
    for (i = 0; i < height; i++) {
        before = high + MAX(0, i - 1) * width;
        at = high + i * width;
        after = high + MIN(i + 1, height - 1) * width;
        out = map + i * width;
        sum = before[0] + before[0] * 2 + before[1];
        sum += at[0] * 2 + at[0] * 4 + at[1] * 2;
        sum += after[0] + after[0] * 2 + after[1];
        sum += 8;
        sum >>= 4;
        sum = CLAMP_S8(sum);
        if (sum < at[0]) {
            sum = at[0];
        }
        *out++ = sum;
        before++;
        after++;
        at++;
        for (j = 1; j < width - 1; j++) {
            sum = before[-1] + before[0] * 2 + before[1];
            sum += at[-1] * 2 + at[0] * 4 + at[1] * 2;
            sum += after[-1] + after[0] * 2 + after[1];
            sum += 8;
            sum >>= 4;
            sum = CLAMP_S8(sum);
            if (sum < at[0]) {
                sum = at[0];
            }
            *out++ = sum;
            before++;
            after++;
            at++;
        }
        sum = before[-1] + before[0] * 2 + before[0];
        sum += at[-1] * 2 + at[0] * 4 + at[0] * 2;
        sum += after[-1] + after[0] * 2 + after[0];
        sum += 8;
        sum >>= 4;
        sum = CLAMP_S8(sum);
        max = at[0];
        if (sum < max) {
            sum = max;
        }
        *out = sum;
    }
    func_800181D4(high);
    D_800A2940.unkC = map;
    D_800A2940.unk0 = ((D_8009F80C->unk18 - 1) << 17) + 0x2000;
    D_800A2940.unk4 = width;
    D_800A2940.unk8 = height - 2;
}

/* The ground's highest point around a place (D_800A2940), between its
   values; 0x8000 out of them. */
s32 func_80069A38(UnkStruct_80044610 *pos) {
    s32 width;
    s32 z;
    s32 x;
    s32 row;
    s32 col;
    s32 a;
    s32 b;
    s8 *p;

    width = D_800A2940.unk4;
    z = pos->unk8 - D_800A2940.unk0;
    x = pos->unk0 - D_800A2940.unk0;
    col = z >> 14;
    z &= 0x3FFF;
    row = x >> 14;
    x &= 0x3FFF;
    if (col < 0 || col > width - 2 || row < 0 || row > D_800A2940.unk8) {
        return 0x8000;
    }
    p = &D_800A2940.unkC[col + row * width];
    a = p[0] << 8;
    a += (((p[1] << 8) - a) * z) >> 14;
    p += width;
    b = p[0] << 8;
    b += (((p[1] << 8) - b) * z) >> 14;
    return a + (((b - a) * x) >> 14);
}
