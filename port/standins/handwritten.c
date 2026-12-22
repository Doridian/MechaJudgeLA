/* MechaJudgeLA: the game's handwritten assembly in C, for the port: text0,
   4214's func_80013ECC, A104, A7CC, 2FD30, 34A60, 48ED4, 548D8, 54EBC and
   550BC's func_800648BC.
   Each gives bit for bit what the original's instructions do, which
   port/tests/test_handwritten.c checks against them, run by an R3000
   interpreter from the player's own executable.  The GTE's registers are
   left as the original leaves them, but for the vector registers (V0-V2):
   its loops load the next vector before they know there is one.

   Not here: text0's five functions nothing calls (func_800102A0,
   func_8001054C, func_80010630, func_8001072C, func_800108D8). */
#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "game/model.h"
#include "game/object.h"
#include "2B10C.h"
#include "2FD30.h"
#include "30BD0.h"
#include "34A60.h"
#include "41EA0.h"
#include "4214.h"
#include "48ED4.h"
#include "548D8.h"
#include "54EBC.h"
#include "550BC.h"
#include "A104.h"
#include "A7CC.h"
#include "A874.h"
#include "text0.h"
#include "gte_macros.h"
#include "interp.h"
#include "standin.h"

/* the commands, as the original has them */
/* (RTPS is port_gte_rtps(), which a watcher of the GTE sees: port/host/precise.c) */
#define GTE_RT    0x4A480012 /* rotation x V0 + translation */
#define GTE_RTV0  0x4A486012 /* rotation x V0 */
#define GTE_OP    0x4B78000C /* outer product */
#define GTE_NCLIP 0x4B400006 /* which way round SXY0 to SXY2 are */

/* the screen's halves func_8001047C and func_800646BC keep to */
#define SCREEN_WIDTH() (D_8009FA0C == 1 || port_full ? 0x140 + 2 * port_wide : 0xA0)
#if VERSION_US
#define SCREEN_HEIGHT 0xF0
#else
#define SCREEN_HEIGHT 0x100
#endif

static s32 data(u32 reg) {
    return (s32) psx_gte_read_data(port_gte(), reg);
}

static void vector(u32 xy, u32 z) {
    psx_gte_write_data(port_gte(), 0, xy);
    psx_gte_write_data(port_gte(), 1, z);
}

static u32 halves(s32 low, s32 high) {
    return (low & 0xFFFF) | ((u32) high << 16);
}

/* ---- text0 ---- */

STANDIN void func_80010030(s32 arg0, s32 arg1, s32 arg2) {
    SetGeomOffset(arg0, arg1);
    SetGeomScreen(arg2);
}

STANDIN void func_8001006C(UnkStruct_80044610 *in, UnkStruct_80044610 *out, s32 n) {
    for (; n > 0; n--, in++, out++) {
        vector(halves(in->unk0 >> 4, in->unk4 >> 4), in->unk8 >> 4);
        psx_gte_op(port_gte(), GTE_RTV0);
        out->unk0 = data(9) << 4;
        out->unk4 = -data(10) << 4;
        out->unk8 = data(11) << 4;
    }
}

/* n vertices through a command: IR1-IR3, y negated */
static void turn(SVECTOR *in, SVECTOR *out, s32 n, u32 command) {
    for (; n > 0; n--, in++, out++) {
        vector(halves(in->vx, in->vy), in->vz);
        psx_gte_op(port_gte(), command);
        out->vx = data(9);
        out->vy = -data(10);
        out->vz = data(11);
    }
}

STANDIN void func_8001010C(SVECTOR *in, SVECTOR *out, s32 n) {
    turn(in, out, n, GTE_RTV0);
}

#if !VERSION_US
/* func_8001010C with each y less a 16th */
static void turn_down(SVECTOR *in, SVECTOR *out, s32 n) {
    s32 y;

    for (; n > 0; n--, in++, out++) {
        turn(in, out, 1, GTE_RTV0);
        y = -data(10);
        out->vy = y - (y >> 4);
    }
}
#endif

#if VERSION_EU
STANDIN void func_8001016C_eu(SVECTOR *in, SVECTOR *out, s32 n) {
    turn_down(in, out, n);
}
#elif VERSION_DE
STANDIN void func_8001016C_de(SVECTOR *in, SVECTOR *out, s32 n) {
    turn_down(in, out, n);
}
#endif

STANDIN void func_800101D4(SVECTOR *in, SVECTOR *out, s32 n) {
    turn(in, out, n, GTE_RT);
}

STANDIN void func_80010234(SVECTOR *in, UnkStruct_80044610 *out, s32 n) {
    for (; n > 0; n--, in++, out++) {
        vector(halves(in->vx, in->vy), in->vz);
        psx_gte_op(port_gte(), GTE_RT);
        out->unk0 = data(25) << 4;
        out->unk4 = -data(26) << 4;
        out->unk8 = data(27) << 4;
    }
}

/* A flag each: 1 nearer than 0x400 (or the GTE's: then nothing is
   written), 0x40 left of the screen's right, 0x80 above its bottom. */
STANDIN s32 func_8001047C(SVECTOR *in, UnkStruct_8001047C *out, u8 *flags, s32 n) {
    s32 width = SCREEN_WIDTH();
    s32 all = 0;
    s32 z;
    u32 flag;
    u32 xy;

    if (port_interp) {
        port_interp_points(in, n, 0);
    }
    for (; n > 0; n--, in++, out++, flags++) {
        vector(halves(in->vx, in->vy), in->vz);
        port_gte_rtps();
        flag = psx_gte_read_ctrl(port_gte(), 31);
        all |= flag;
        if (flag & 0x1C66000) {
            *flags = 1;
            continue;
        }
        xy = data(14);
        z = data(19);
        out->unk0 = xy;
        out->unk4 = z;
        out->unk6 = z >> 16;
        *flags = (z < 0x400) | ((s32) ((xy + port_wide) & 0xFFFF) < width) << 6 | ((s32) (xy >> 16) < SCREEN_HEIGHT) << 7;
    }
    return all;
}

STANDIN s32 func_80010704(SVECTOR *in, SVECTOR *out) {
    u32 xy;

    if (port_interp) {
        port_interp_points(in, 1, 0);
    }
    vector(halves(in->vx, in->vy), in->vz);
    port_gte_rtps();
    xy = data(14);
    out->vx = xy;
    out->vy = xy >> 16;
    out->vz = data(19);
    out->pad = data(19) >> 16;
    return psx_gte_read_ctrl(port_gte(), 31);
}

/* the rotation: the matrix across its diagonal, y (its second row here)
   negated, 0x10000 to 0x1000 = 1.0 */
static void rotation(UnkStruct_800188D0 *m) {
    PsxGte *g = port_gte();

    psx_gte_write_ctrl(g, 0, halves(m->unk0[0].unk0 >> 4, m->unk0[1].unk0 >> 4));
    psx_gte_write_ctrl(g, 1, halves(m->unk0[2].unk0 >> 4, -m->unk0[0].unk4 >> 4));
    psx_gte_write_ctrl(g, 2, halves(-m->unk0[1].unk4 >> 4, -m->unk0[2].unk4 >> 4));
    psx_gte_write_ctrl(g, 3, halves(m->unk0[0].unk8 >> 4, m->unk0[1].unk8 >> 4));
    psx_gte_write_ctrl(g, 4, halves(m->unk0[2].unk8 >> 4, 0));
}

STANDIN void func_80010750(UnkStruct_8009AA38 *m) {
    PsxGte *g = port_gte();

    rotation(&m->unk0);
    psx_gte_write_ctrl(g, 5, m->unk24.unk0 >> 4);
    psx_gte_write_ctrl(g, 6, -m->unk24.unk4 >> 4);
    psx_gte_write_ctrl(g, 7, m->unk24.unk8 >> 4);
}

STANDIN void func_80010820(UnkStruct_800188D0 *arg0) {
    PsxGte *g = port_gte();

    rotation(arg0);
    psx_gte_write_ctrl(g, 5, 0);
    psx_gte_write_ctrl(g, 6, 0);
    psx_gte_write_ctrl(g, 7, 0);
}

/* (a in the rotation's diagonal, whose words it leaves there) */
STANDIN void func_80010974(UnkStruct_80044610 *a, UnkStruct_80044610 *b, UnkStruct_80044610 *out) {
    PsxGte *g = port_gte();

    psx_gte_write_ctrl(g, 0, a->unk0 >> 4);
    psx_gte_write_ctrl(g, 2, a->unk4 >> 4);
    psx_gte_write_ctrl(g, 4, a->unk8 >> 4);
    psx_gte_write_data(g, 11, b->unk8 >> 4);
    psx_gte_write_data(g, 9, b->unk0 >> 4);
    psx_gte_write_data(g, 10, b->unk4 >> 4);
    psx_gte_op(g, GTE_OP);
    out->unk0 = data(25) << 4;
    out->unk4 = data(26) << 4;
    out->unk8 = data(27) << 4;
}

/* ---- 4214 ---- */

/* A direction into the light matrix's first row, the others 0.  (Its x is
   shifted without its sign and not masked: a negative one's top bits are in
   y too.) */
STANDIN void func_80013ECC(UnkStruct_80044610 *v) {
    PsxGte *g = port_gte();

    psx_gte_write_ctrl(g, 8, ((u32) v->unk0 >> 4) | ((u32) v->unk4 >> 4) << 16);
    psx_gte_write_ctrl(g, 9, (u32) v->unk8 >> 4);
    psx_gte_write_ctrl(g, 10, 0);
    psx_gte_write_ctrl(g, 11, 0);
    psx_gte_write_ctrl(g, 12, 0);
}

/* ---- A104 ---- */

extern u16 *D_8009F5B0; /* (4214's: 0x400 halfwords, func_80019828) */

STANDIN s32 func_80019904(s32 x) {
    s32 shift = 0x16 - (Lzc(x) & ~1);
    s32 v;

    if (shift <= 0) {
        shift = 0;
    }
    v = D_8009F5B0[x >> shift];
    return ((v >> 5) << (v & 0x1F)) >> (shift >> 1);
}

/* ---- A7CC ---- */

static s32 square(s32 x) {
    return (s32) (((s64) x * x) >> 16);
}

STANDIN s32 func_80019FCC(VECTOR *v) {
    return square(v->vx) + square(v->vy) + square(v->vz);
}

STANDIN s32 func_8001A030(s32 *vec) {
    return square(vec[0]) + square(vec[1]);
}

/* ---- 2FD30 and 48ED4: a call with its stack in the scratchpad, for its
   speed: the port calls the function itself ---- */

STANDIN void func_8003F530(s32 dt) {
    func_8003F4A0(dt);
}

STANDIN s32 func_800586D4(UnkStruct_80047088 *obj, s32 dt, s32 arg2, s32 *flags) {
    return func_80055988(obj, dt, arg2, flags);
}

/* ---- 34A60 ---- */

/* An object's particles, a square each, behind a texture page for the
   semi-transparent ones' mode.  The original reads the GTE's SXY2 and tests
   its x in the next instruction, before the register has it (the R3000's
   load delay): each particle is kept by the x of the one before it, the
   first by what func_80010750 left in the register. */
STANDIN void func_80044260(UnkStruct_8003C14C *obj, UnkStruct_80044610 *pos) {
    UnkStruct_80043430 *kind = (UnkStruct_80043430 *) obj;
    UnkStruct_80042764 *part = kind->unk68;
    UnkStruct_8009AA38 *place;
    UnkStruct_8009AA38 m;
    UnkStruct_80044610 d;
    UnkStruct_8009FA90 *p;
    UnkStruct_8009FA90 *page;
    u32 mode;
    u32 code;
    u32 xy;
    u32 before;
    u32 x;
    s32 size;
    s32 z;

    if (obj->unk1A & 0x100) {
        place = func_8003D9C4(obj);
        d.unk0 = place->unk24.unk0 - pos->unk0;
        d.unk4 = place->unk24.unk4 - pos->unk4;
        d.unk8 = place->unk24.unk8 - pos->unk8;
        if (func_8001A100(&d) > 0x1FFFF) {
            return;
        }
        d.unk0 = place->unk24.unk0 - D_8009F9E4->unk58.unk24.unk0;
        d.unk4 = place->unk24.unk4 - D_8009F9E4->unk58.unk24.unk4;
        d.unk8 = place->unk24.unk8 - D_8009F9E4->unk58.unk24.unk8;
        func_80010820(&D_8009F9E4->unk28.unk0);
        func_8001006C(place->unk0.unk0, m.unk0.unk0, 3);
    } else {
        d.unk0 = obj->unk28.unk0 - D_8009F9E4->unk58.unk24.unk0;
        d.unk4 = obj->unk28.unk4 - D_8009F9E4->unk58.unk24.unk4;
        d.unk8 = obj->unk28.unk8 - D_8009F9E4->unk58.unk24.unk8;
        m.unk0 = D_8009F9E4->unk28.unk0;
    }
    func_80010820(&D_8009F9E4->unk28.unk0);
    func_8001006C(&d, &m.unk24, 1);
    func_80010750(&m);
    before = m.unk24.unk0 >> 4;

    mode = 0;
    code = 0x60;
    if (kind->unk8D & 0x10) {
        mode = 0xE10006A0;
        code = 0x62;
    } else if (kind->unk8D & 0x20) {
        mode = 0xE1000680;
        code = 0x62;
    } else if (kind->unk8D & 8) {
        code = 0x62;
    }
    for (; part != NULL; part = part->unk0) {
        page = NULL;
        if (mode != 0) {
            page = NEW_PRIM();
        }
        p = NEW_PRIM();
        if (port_interp) {
            port_interp_object(part, 1);
            port_interp_points(part, 1, 0);
        }
        vector(halves(part->unk4.vx, part->unk4.vy), part->unk4.vz);
        port_gte_rtps();
        p->rect.r0 = part->unk15;
        p->rect.g0 = part->unk16;
        p->rect.b0 = part->unk17;
        p->rect.code = code;
        size = (u16) part->unk18 >> 13;
        p->rect.w = size;
        p->rect.h = size;
        xy = data(14);
        z = data(19);
        x = before & 0xFFFF;
        before = xy;
        if (x < 0x140) {
            p->rect.x0 = xy;
            p->rect.y0 = xy >> 16;
            if (xy >> 16 < SCREEN_HEIGHT && z > 0x40) {
                setlen(p, 3);
                setaddr(p, (z - 0x100) & 0xFFFF);
                if (page != NULL) {
                    setlen(page, 1);
                    setaddr(page, (z - 0x100) & 0xFFFF);
                    page->tpage.code[0] = mode;
                }
                continue;
            }
        }
        /* (given back, though the last may not have been taken: when the
           buffer is full, as the original does) */
        D_8009FA90 -= mode != 0 ? 2 : 1;
    }
    port_flat();
}

/* ---- 548D8 ---- */

STANDIN s32 func_800640D8(SVECTOR *v, SVECTOR *out) {
    turn(v, out, 1, GTE_RTV0);
    return psx_gte_read_ctrl(port_gte(), 31);
}

/* ---- 54EBC ---- */

STANDIN void func_800646BC(UnkStruct_8006429C *tile, UnkStruct_8009FA08 *verts, UnkStruct_80064678 *at, u32 mask) {
    s32 width = SCREEN_WIDTH();
    s8 *height = tile->unkC[0];
    UnkStruct_800646BC *out = &verts->ground;
    u32 last = 0;
    u32 bits;
    u32 xy;
    s32 row;
    s32 left;
    s32 cells;
    s32 was;
    s32 x = at->unk0.vx;
    s32 z;
    s32 depth;
    s32 i;
    s32 skip;
    s32 side;

    if (port_interp) {
        port_interp_points(tile, 17 * 17 * 3, 1);
    }
    for (row = 0; row <= 0x10; row++, x += 0x200) {
        bits = mask << (row & ~3) & 0xF0000000;
        /* (a row on a block's edge is the one before's too) */
        skip = bits | last;
        last = bits;
        bits = skip;
        if (bits == 0) {
            height += 17 * 3;
            out += 17 * 3;
            continue;
        }
        z = at->unk0.vz;
        left = 17;
        was = 0;
        while (left > 0) {
            /* a block's 4 cells, or the one after the last block */
            cells = was;
            was = 0;
            if ((s32) bits < 0) {
                cells = 4;
                was = 1;
            }
            bits <<= 1;
            skip = 4 - cells;
            for (; cells > 0 && left > 0; cells--, left--, z += 0x200) {
                for (i = 0; i < 3; i++, height++, out++) {
                    out->unk7 = 0;
                    if (*height == -0x80) {
                        continue;
                    }
                    vector(halves(x, at->unk0.vy + (*height << 4)), z);
                    port_gte_rtps();
                    xy = data(14);
                    depth = data(19);
                    out->unk0 = xy;
                    out->unk4 = depth;
                    if (depth <= 0x600) {
                        continue;
                    }
                    side = (s32) ((xy + port_wide) & 0xFFFF) < width ? 0x32 : 0x38;
                    side &= xy >> 16 < SCREEN_HEIGHT ? 0xE : 0x2C;
                    out->unk7 = side;
                }
            }
            if (skip == 0) {
                continue;
            }
            if (bits == 0 || skip > left) {
                skip = left;
            }
            height += skip * 3;
            out += skip * 3;
            left -= skip;
            z += skip * 0x200;
        }
    }
}

/* ---- 550BC ---- */

STANDIN s32 func_800648BC(s32 a, s32 b, s32 c) {
    psx_gte_write_data(port_gte(), 12, a);
    psx_gte_write_data(port_gte(), 13, b);
    psx_gte_write_data(port_gte(), 14, c);
    psx_gte_op(port_gte(), GTE_NCLIP);
    return data(24) < 0;
}
