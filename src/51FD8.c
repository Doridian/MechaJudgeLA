#include "common.h"
#include "game/fixed.h"
#include "game/object.h"
#include "game/player.h"
#include "psyq/libc.h"
#include "psyq/libgpu.h"
#include "51FD8.h"
#include "361C.h"
#include "5CCC4.h"
#include "3803C.h"
#include "39C00.h"
#include "3D084.h"
#include "4214.h"
#include "73BA8.h"
#include "A16C.h"
#include "A874.h"
#include "text0.h"
#ifdef TARGET_PC
#include "port_game.h"
#endif

/* .sbss: 5491C and 550BC reach D_8009F808 and D_8009F80C too, $gp-relative,
   and 550BC D_8009F834: they were one file with this one in the original,
   its handwritten functions (548D8, 54EBC) in between. */
BSS_GLOBAL(D_8009F808);
BSS_GLOBAL(D_8009F80C);
BSS_GLOBAL(D_8009F834);
BSS UnkStruct_8006429C **D_8009F808; /* the sectors, by their chunks' third word */
BSS UnkStruct_8009F80C *D_8009F80C; /* the grid of them */
static UnkStruct_80019C38 *D_8009F810;  /* the entry D_8009F80C is in */
static s32 D_8009F814;                  /* how many of D_800A2990 are used, and one */
static UnkStruct_8002AD58 **D_8009F818[2]; /* the actors near each player, 0x100 at most */
/* A cell: an index in D_800A2990 (0: empty). */
#ifdef TARGET_PC
typedef u16 GridCell;
#else
typedef u8 GridCell;
#endif
static GridCell *D_8009F820;                  /* a grid: the last of D_800A2990 in each cell */
static s32 D_8009F828[2];               /* how many D_8009F818 has */
static void *D_8009F830;
BSS u8 D_8009F834[2][2]; /* the first sector of each player's of D_800AB3B8, z and x */
static s32 D_8009F838;      /* how many D_800A31A0 has */

/* .bss: 550BC's too, as above (51FD8.h) */
BSS UnkStruct_800A2600 D_800A2600;
BSS UnkStruct_800A2600 D_800A2610;
BSS UnkStruct_800A2600 D_800A2620;
BSS u8 D_800A2630[0x100];
BSS UnkStruct_800A2730 D_800A2730;
BSS UnkStruct_800A2940 D_800A2940;
BSS UnkStruct_800A2950 D_800A2950;
BSS UnkStruct_800A2970 D_800A2970;
BSS UnkStruct_800A2990 D_800A2990[0x100];
BSS UnkStruct_800A3190 D_800A3190[2];
BSS UnkStruct_800A31A0 D_800A31A0[0x18];
BSS u32 D_800A3260[8];
BSS s32 D_800A3280[8];
BSS UnkStruct_800A2600 D_800A32A0[8];
BSS s32 D_800A3300[8];

/* The grid's actors (the first isn't used: 0 is an empty cell), and those
   that can be stood on. */
#ifdef TARGET_PC
#define MORE_FLOORS 0x400
static UnkStruct_800A2990 more_grid_actors[NEAR_MORE + 1];
static UnkStruct_800A31A0 more_floors[MORE_FLOORS];
#define GRID_ACTORS LIMIT(D_800A2990, more_grid_actors)
#define FLOORS LIMIT(D_800A31A0, more_floors)
#else
#define GRID_ACTORS D_800A2990
#define FLOORS D_800A31A0
#endif

/* Commons */
UnkStruct_800A6F38 D_800A6F38;
UnkStruct_800A8DC0 D_800A8DC0[2];
u32 D_800A8E80[10];
UnkStruct_80064460 D_800AB3B8[2][5 * 5];
UnkStruct_8009FA04 *D_8009FA04; /* the animated texture coordinates */
UnkStruct_8009FA08 *D_8009FA08; /* where the ground's vertices go, and a sphere's */

#define ABS(x) ((((x) >> 31) + (x)) ^ ((x) >> 31))

#define SWAP(a, b) ((a) ^= (b), (b) ^= (a), (a) ^= (b))

#ifdef TARGET_PC
static s32 grid_said; /* this game's was said */

static void grid_full(void) {
    if (!grid_said) {
        grid_said = 1;
        port_not_the_consoles("more than 255 actors that may touch: the PlayStation writes past its table (51FD8)");
    }
}
#endif

void func_800617D8(void) {
    s32 i;

#ifdef TARGET_PC
    grid_said = 0;
#endif
    D_8009F820 = NULL;
    for (i = 0; i < 2; i++) {
        D_8009F818[i] = ALLOC_POINTERS(LIMIT(0x100, NEAR_MORE), UnkStruct_8002AD58, 2);
    }
    D_8009F830 = func_80017EBC(0x400, 2);
    for (i = 1; i >= 0; i--) {
        D_800A8DC0[i].unk0 = 0;
    }
}

void func_80061860(void) {
    s32 i;

    if (D_8009F820 != NULL) {
        func_800181D4(D_8009F820);
    }
    for (i = 0; i < 2; i++) {
        func_800181D4(D_8009F818[i]);
    }
    func_800181D4(D_8009F830);
}

/* Which of an instance's boxes a point is in, or within radius of: its
   index, or -1.  The first is around the others, if there is more than
   one.  (A box's frames are next to each other, the boxes stride apart.) */
s32 func_800618CC(UnkStruct_800175F8 *box, UnkStruct_80044610 *pos, s32 radius, s32 count, s32 stride) {
    s32 i;
    s32 d;

    i = 0;
    if (count >= 2) {
        i = 1;
        box = (UnkStruct_800175F8 *) ((u8 *) box + stride);
    }
    for (; i < count; i++, box = (UnkStruct_800175F8 *) ((u8 *) box + stride)) {
        d = pos->unk0 - (box->unk0.vx << 4);
        d = ABS(d);
        if (d < (box->unk0.pad << 4) + radius) {
            d = pos->unk4 - (box->unk0.vy << 4);
            d = ABS(d);
            if (d < (box->unk8 << 4) + radius) {
                d = pos->unk8 - (box->unk0.vz << 4);
                d = ABS(d);
                if (d < (box->unkA << 4) + radius) {
                    break;
                }
            }
        }
    }
    return i != count ? i : -1;
}

#define ADD_ABS(sum, x) \
    if ((x) < 0) {      \
        (sum) -= (x);   \
    } else {            \
        (sum) += (x);   \
    }

/* Which of count boxes one more, turned and moved by m, touches: a bit
   each, from bit 31 down. */
s32 func_800619C0(UnkStruct_8009AA38 *m, UnkStruct_800175F8 *box, UnkStruct_800175F8 *boxes, s32 count, s32 stride) {
    UnkStruct_80044610 in[4];
    UnkStruct_80044610 out[4];
    s32 x;
    s32 y;
    s32 z;
    s32 x0;
    s32 y0;
    s32 z0;
    s32 px;
    s32 pz;
    s32 t;
    s32 mask;
    s32 n;

    in[3].unk0 = box->unk0.vx << 4;
    in[3].unk4 = box->unk0.vy << 4;
    in[3].unk8 = box->unk0.vz << 4;
    in[0].unk0 = box->unk0.pad << 4;
    in[0].unk4 = 0;
    in[0].unk8 = 0;
    in[1].unk0 = 0;
    in[1].unk4 = box->unk8 << 4;
    in[1].unk8 = 0;
    in[2].unk0 = 0;
    in[2].unk4 = 0;
    in[2].unk8 = box->unkA << 4;
    func_80010820(&m->unk0);
    func_8001006C(in, out, 4);
    y = z = 0;
    x = out[0].unk0;
    px = out[3].unk0 + m->unk24.unk0;
    out[3].unk4 += m->unk24.unk4;
    pz = out[3].unk8 + m->unk24.unk8;
    out[3].unk0 = px;
    out[3].unk8 = pz;
    if (x < 0) {
        x = -x;
    }
    t = out[1].unk0;
    ADD_ABS(x, t);
    t = out[2].unk0;
    ADD_ABS(x, t);
    t = out[3].unk0;
    x0 = t - x;
    x += t;
    t = out[0].unk4;
    ADD_ABS(y, t);
    t = out[1].unk4;
    ADD_ABS(y, t);
    t = out[2].unk4;
    ADD_ABS(y, t);
    t = out[3].unk4;
    y0 = t - y;
    y += t;
    t = out[0].unk8;
    ADD_ABS(z, t);
    t = out[1].unk8;
    ADD_ABS(z, t);
    t = out[2].unk8;
    ADD_ABS(z, t);
    t = out[3].unk8;
    z0 = t - z;
    z += t;
    x >>= 4;
    x0 >>= 4;
    y >>= 4;
    y0 >>= 4;
    z >>= 4;
    z0 >>= 4;
    mask = 0;
    n = count;
    if (count >= 2) {
        n = count - 1;
        boxes = (UnkStruct_800175F8 *) ((u8 *) boxes + stride);
    }
    for (; n > 0; n--, boxes = (UnkStruct_800175F8 *) ((u8 *) boxes + stride)) {
        /* (a do .. while (0), a macro's: mask's register needs the depth) */
        do {
            mask <<= 1;
            if (boxes->unk0.vx - boxes->unk0.pad < x && x0 < boxes->unk0.vx + boxes->unk0.pad &&
                boxes->unk0.vy - boxes->unk8 < y && y0 < boxes->unk0.vy + boxes->unk8 &&
                boxes->unk0.vz - boxes->unkA < z && z0 < boxes->unk0.vz + boxes->unkA) {
                mask |= 1;
            }
        } while (0);
    }
    return mask << (0x20 - count);
}

s32 func_80061CAC(UnkStruct_8003CF6C *a, UnkStruct_8003CF6C *b) {
    UnkStruct_8009AA38 m1;
    UnkStruct_8009AA38 m2;
    UnkStruct_80044610 pos;
    u32 masks[8];
    UnkStruct_80013F08 *amodel;
    UnkStruct_80013F08 *bmodel;
    UnkStruct_800175F8 *aboxes;
    UnkStruct_800175F8 *bboxes;
    UnkStruct_800175F8 *box;
    u8 kinds;
    s32 i;
    s32 j;
    s32 n;
    u32 all;
    u32 bit;
    u32 mask;
    u32 hits;

    kinds = 0;
    if (a->unk0 != NULL) {
        amodel = a->unk0->unk34;
        kinds = a->unk0->unkC.unk1.unk3_3;
    }
    if (b->unk0 != NULL) {
        if (b->unk0->unkC.unk1.unk3_3) {
            kinds |= 2;
        }
        bmodel = b->unk0->unk34;
    }
    switch (kinds) {
        case 0:
            return 0x10001;
        case 1:
            aboxes = &amodel->unk8[a->unk48];
            func_80018860(&a->unk4, &m1);
            func_8001A970(&m1, &b->unk34, &pos);
            n = func_800618CC(aboxes, &pos, b->unk40, amodel->unk0, amodel->unk4);
            if (n >= 0) {
                return (1 << (31 - n)) | 1;
            }
            break;
        case 2:
            bboxes = &bmodel->unk8[b->unk48];
            func_80018860(&b->unk4, &m1);
            func_8001A970(&m1, &a->unk34, &pos);
            n = func_800618CC(bboxes, &pos, a->unk40, bmodel->unk0, bmodel->unk4);
            if (n >= 0) {
                return (1 << (15 - n)) | 0x10000;
            }
            break;
        case 3:
            aboxes = &amodel->unk8[a->unk48];
            bboxes = &bmodel->unk8[b->unk48];
            func_80019470(&b->unk4.unk0, &m1.unk0);
            pos = a->unk4.unk24;
            a->unk4.unk24.unk0 -= b->unk4.unk24.unk0;
            a->unk4.unk24.unk4 -= b->unk4.unk24.unk4;
            a->unk4.unk24.unk8 -= b->unk4.unk24.unk8;
            j = 0;
            all = 0;
            func_80010820(&m1.unk0);
            func_8001006C(&a->unk4.unk0.unk0[0], &m2.unk0.unk0[0], 4);
            a->unk4.unk24 = pos;
            n = amodel->unk0;
            box = aboxes;
            if (n >= 2) {
                j = 1;
                box = (UnkStruct_800175F8 *) ((u8 *) box + amodel->unk4);
                masks[0] = 0;
            }
            for (; j < n; j++) {
                mask = func_800619C0(&m2, box, bboxes, bmodel->unk0, bmodel->unk4);
                all |= mask;
                masks[j] = mask;
                box = (UnkStruct_800175F8 *) ((u8 *) box + amodel->unk4);
            }
            if (all == 0) {
                break;
            }
            func_80018860(&m2, &m1);
            i = 0;
            box = bboxes;
            n = bmodel->unk0;
            bit = 0x80000000;
            if (n >= 2) {
                i = 1;
                bit = 0x40000000;
                box = (UnkStruct_800175F8 *) ((u8 *) box + bmodel->unk4);
            }
            hits = 0;
            for (; i < n; i++) {
                if (bit & all) {
                    mask = func_800619C0(&m1, box, aboxes, amodel->unk0, amodel->unk4);
                    if (mask != 0) {
                        for (j = 0; j < (u32) amodel->unk0; j++) {
                            if ((mask & 0x80000000) && ((masks[j] << i) & 0x80000000)) {
                                hits |= 1 << (31 - j);
                                hits |= 1 << (15 - i);
                            }
                            mask <<= 1;
                        }
                    }
                }
                box = (UnkStruct_800175F8 *) ((u8 *) box + bmodel->unk4);
                bit >>= 1;
            }
            return hits;
    }
    return 0;
}

/* out = the length of (a, b), as A874's func_8001A074, less another; sum
   is the caller's (one for both of func_800620D8's). */
#define LENGTH(out, a, b, less)                                        \
    {                                                                  \
        s32 x = (a);                                                   \
        s32 y;                                                         \
                                                                       \
        if (x < 0) {                                                   \
            x = -x;                                                    \
        }                                                              \
        y = (b);                                                       \
        if (y < 0) {                                                   \
            y = -y;                                                    \
        }                                                              \
        if (x < y) {                                                   \
            SWAP(x, y);                                                \
        }                                                              \
        if ((x >> 1) < y) {                                            \
            sum = x + y;                                               \
            sum = (sum << 6) + (sum << 3) + (sum << 1) + x + (y << 5); \
            y = x - y;                                                 \
            x = sum >> 7;                                              \
        }                                                              \
        (out) = x + (y >> 2) - (y >> 6) - (less);                      \
    }

/* Two actors near each other: tells each with message 0xB if they touch,
   else keeps the nearest that looks for one in unk88 and unk90. */
void func_800620D8(UnkStruct_8002AD58 *a, UnkStruct_8002AD58 *b, s32 flags) {
    UnkStruct_8003CF6C *am;
    UnkStruct_8003CF6C *bm;
    UnkStruct_800A8DC0 *near;
    UnkStruct_800A8DC0_4 *entry;
    UnkStruct_80047088 *player;
    UnkStruct_8002AD58 *other;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sum;
    s32 flat;
    s32 dist;
    s32 radius;
    u32 hits;

    am = &a->unk28;
    bm = &b->unk28;
    dz = am->unk34.unk8 - bm->unk34.unk8;
    dx = am->unk34.unk0 - bm->unk34.unk0;
    LENGTH(flat, dz, dx, 0);
    radius = am->unk40 + bm->unk40;
    if (flat - radius >= 0x4000) {
        return;
    }
    dy = am->unk34.unk4 - bm->unk34.unk4;
    LENGTH(dist, flat, dy, radius);
    if (dist >= 0x4000) {
        return;
    }
    hits = 0;
    if (flags & 0x200) {
        if ((flags & 0x40000040) == 0x40000040 && dist < 0x1800) {
            if (a->unk16 == 1) {
                player = (UnkStruct_80047088 *) a;
                other = b;
            } else {
                player = (UnkStruct_80047088 *) b;
                other = a;
            }
            near = &D_800A8DC0[player->unkAC->unkC1];
            entry = &near->unk4[near->unk0++ & 7];
            entry->unk0 = other->unk8;
            entry->unk4 = other;
        }
        if (dist < 0) {
            dist = 0;
            if (flat - (((s16) am->unk46 + (s16) bm->unk46) << 4) < 0 && ABS(dy) - (((s16) am->unk44 + (s16) bm->unk44) << 4) < 0) {
                hits = func_80061CAC(am, bm);
            }
        }
    }
    if (hits != 0) {
        a->unk4(0xB, a, (uintptr_t) b, hits);
        b->unk4(0xB, b, (uintptr_t) a, (hits << 16) | (hits >> 16));
        return;
    }
    dist >>= 8;
    if (dist < a->unk90 && (b->unk24 & 0x2000)) {
        a->unk90 = dist;
        a->unk88 = b;
    }
    if (dist < b->unk90 && (a->unk24 & 0x2000)) {
        b->unk90 = dist;
        b->unk88 = a;
    }
}

/* Each pair of a cell's actors, unless one of them has bit 23 of its unk24
   and answers 0 to message 0xA. */
void func_800623FC(UnkStruct_800A2990 *cell) {
    UnkStruct_8002AD58 *a;
    UnkStruct_8002AD58 *b;
    UnkStruct_800A2990 *entry;
    s32 aflags;
    s32 flags;

    do {
        a = cell->unk0;
        cell = cell->unk4;
        aflags = a->unk24;
        entry = cell;
        while (entry != NULL) {
            b = entry->unk0;
            entry = entry->unk4;
            flags = aflags | b->unk24;
            if ((flags & 0x2200) && (!(aflags & 0x800000) || a->unk4(0xA, a, (uintptr_t) b, 0) != 0) &&
                (!(b->unk24 & 0x800000) || b->unk4(0xA, b, (uintptr_t) a, 0) != 0)) {
                func_800620D8(a, b, flags);
            }
        }
    } while (cell != NULL);
}

/* The same for each actor of one cell with each of another's. */
void func_80062504(UnkStruct_800A2990 *acell, UnkStruct_800A2990 *bcell) {
    UnkStruct_8002AD58 *a;
    UnkStruct_8002AD58 *b;
    UnkStruct_800A2990 *entry;
    s32 aflags;
    s32 flags;

    do {
        entry = bcell;
        a = acell->unk0;
        acell = acell->unk4;
        aflags = a->unk24;
        do {
            b = entry->unk0;
            entry = entry->unk4;
            flags = aflags | b->unk24;
            if ((flags & 0x2200) && (!(aflags & 0x800000) || a->unk4(0xA, a, (uintptr_t) b, 0) != 0) &&
                (!(b->unk24 & 0x800000) || b->unk4(0xA, b, (uintptr_t) a, 0) != 0)) {
                func_800620D8(a, b, flags);
            }
        } while (entry != NULL);
    } while (acell != NULL);
}

/* func_80062504 with the actors of another cell. */
#define NEAR_CELL(c)                                                                \
    do {                                                                            \
        s32 n = (c);                                                                \
                                                                                    \
        if (n != 0) {                                                               \
            func_80062504(entry, &entries[n]);                                      \
        }                                                                           \
    } while (0)

/* Each pair of actors in the same cell of the grid, or in cells next to
   each other. */
void func_80062614(void) {
    UnkStruct_800A2990 *entry;
    UnkStruct_800A2990 *entries;
    GridCell *cell;
    s32 width;
    s32 i;
    s32 j;
    GridCell last;

    entries = GRID_ACTORS;
    cell = D_8009F820;
    width = D_800A2970.unk8;
    for (j = D_800A2970.unkC - 1; j > 0; j--) {
        if (*cell != 0) {
            entry = &entries[*cell];
            func_800623FC(entry);
            NEAR_CELL(cell[1]);
            NEAR_CELL(cell[width]);
            NEAR_CELL(cell[width + 1]);
        }
        cell++;
        for (i = width - 2; i > 0; i--) {
            if (*cell != 0) {
                entry = &entries[*cell];
                func_800623FC(entry);
                NEAR_CELL(cell[1]);
                NEAR_CELL(cell[width]);
                NEAR_CELL(cell[width + 1]);
                NEAR_CELL(cell[width - 1]);
            }
            cell++;
        }
        if (*cell != 0) {
            entry = &entries[*cell];
            func_800623FC(entry);
            NEAR_CELL(cell[width]);
            NEAR_CELL(cell[width - 1]);
        }
        cell++;
    }
    for (i = width - 1; i > 0; i--) {
        if (*cell != 0) {
            entry = &entries[*cell];
            func_800623FC(entry);
            NEAR_CELL(cell[1]);
        }
        cell++;
    }
    last = *cell;
    if (last != 0) {
        func_800623FC(&entries[last]);
    }
}

/* out = what is nearest to at, no more than size from it, on the way to
   to. */
#define NEAREST(out, at, to)         \
    d = (at) - (to);                 \
    if (size >= ABS(d)) {            \
        (out) = (to);                \
    } else if (d > 0) {              \
        (out) = (at) - size;         \
    } else {                         \
        (out) = (at) + size;         \
    }

/* Puts the actors D_800A8F90 lists in D_8009F818 and the grid: two
   players. */
void func_80062874(void) {
    UnkStruct_8002AD58 **cursor;
    UnkStruct_8002AD58 **slot;
    UnkStruct_8002AD58 *actor;
    UnkStruct_800A2990 *entry;
    UnkStruct_80064460 *cells;
    UnkStruct_80064460 *cells1;
    GridCell *cell;
    GridCell below;
    s32 used;
    s32 height;
    s32 firstz;
    s32 firstx;
    s32 count0;
    s32 count1;
    s32 n;
    s32 z0;
    s32 x0;
    s32 z1;
    s32 x1;
    s32 width;
    s32 az;
    s32 ax;
    s32 size;
    s32 z;
    s32 x;
    s32 near0;
    s32 near1;
    s32 mask;
    s32 bit;
    s32 i;
    s32 d;
    s32 j;

    cursor = NEAR_ACTORS;
    z0 = D_800A3190[0].unk0;
    x0 = D_800A3190[0].unk4;
    z1 = D_800A3190[1].unk0;
    x1 = D_800A3190[1].unk4;
    cells = D_800AB3B8[0];
    cells1 = D_800AB3B8[1];
    count0 = D_8009F828[0];
    count1 = D_8009F828[1];
    n = D_800A8F90.unk0;
    width = D_800A2970.unk8;
    height = D_800A2970.unkC;
    firstz = D_800A2970.unk0;
    firstx = D_800A2970.unk4;
    used = 1;
    for (; n > 0; n--) {
        actor = *cursor++;
        if (actor->unk8 <= 0) {
            continue;
        }
        ax = actor->unk28.unk34.unk0;
        az = actor->unk28.unk34.unk8;
        size = actor->unk28.unk40;
        x = ax;
        NEAREST(z, az, z0);
        NEAREST(x, x, x0);
        near0 = 0;
        i = (x >> 17) - D_8009F834[0][1];
        if ((u32) i < 5) {
            i *= 5;
            d = (z >> 17) - D_8009F834[0][0];
            if ((u32) d < 5) {
                i += d;
                mask = cells[i].unk0;
                if (mask != 0) {
                    i = (x >> 13) & 0xC;
                    i += (z >> 15) & 3;
                    bit = 1 << (15 - i);
                    if (mask & bit) {
                        near0 = 1;
                        if (count0 >= LIMIT(0x100, NEAR_MORE)) {
                            continue;
                        }
                        slot = D_8009F818[0];
                        slot += count0;
                        *slot = actor;
                        count0++;
                    }
                }
            }
        }
        x = ax;
        NEAREST(z, az, z1);
        NEAREST(x, x, x1);
        near1 = 0;
        i = (x >> 17) - D_8009F834[1][1];
        if ((u32) i < 5) {
            i *= 5;
            d = (z >> 17) - D_8009F834[1][0];
            if ((u32) d < 5) {
                i += d;
                mask = cells1[i].unk0;
                if (mask != 0) {
                    i = (x >> 13) & 0xC;
                    i += (z >> 15) & 3;
                    bit = 1 << (15 - i);
                    if (mask & bit) {
                        near1 = 1;
                    } else {
                        near1 = 0;
                    }
                    if (count1 >= LIMIT(0x100, NEAR_MORE)) {
                        continue;
                    }
                    slot = D_8009F818[1];
                    slot += count1;
                    *slot = actor;
                    count1++;
                }
            }
        }
        if (!(actor->unk24 & 4) && (near0 || near1 || (actor->unk24 & 0x100))) {
            i = (az >> 15) - firstz;
            if (i >= 0 && i < width) {
                j = (ax >> 15) - firstx;
                if (j >= 0 && j < height) {
#ifdef TARGET_PC
                    /* (nothing checks it on the PlayStation: the actors after
                       the 255th go over what is after D_800A2990) */
                    if (used >= LIMIT(ARRAY_COUNT(D_800A2990), ARRAY_COUNT(more_grid_actors))) {
                        grid_full();
                        continue;
                    }
#endif
                    i += j * width;
                    cell = D_8009F820 + i;
                    below = *cell;
                    *cell = used;
                    entry = &GRID_ACTORS[used];
                    used++;
                    entry->unk0 = actor;
                    if (below == 0) {
                        entry->unk4 = NULL;
                    } else {
                        entry->unk4 = &GRID_ACTORS[below];
                    }
                }
            }
        }
    }
    D_8009F814 = used;
    D_8009F828[0] = count0;
    D_8009F828[1] = count1;
}

/* The same for one. */
void func_80062C3C(void) {
    UnkStruct_8002AD58 **cursor;
    UnkStruct_8002AD58 **list;
    UnkStruct_8002AD58 **slot;
    UnkStruct_8002AD58 *actor;
    UnkStruct_800A2990 *entry;
    UnkStruct_80064460 *cells;
    GridCell *cell;
    GridCell below;
    s32 used;
    s32 count;
    s32 n;
    s32 z0;
    s32 x0;
    s32 firstz;
    s32 firstx;
    s32 width;
    s32 height;
    s32 sz;
    s32 sx;
    s32 az;
    s32 ax;
    s32 size;
    s32 z;
    s32 x;
    s32 near;
    s32 mask;
    s32 bit;
    s32 i;
    s32 d;
    s32 j;

    cursor = NEAR_ACTORS;
    z0 = D_800A3190[0].unk0;
    x0 = D_800A3190[0].unk4;
    cells = D_800AB3B8[0];
    count = D_8009F828[0];
    sz = D_8009F834[0][0];
    sx = D_8009F834[0][1];
    n = D_800A8F90.unk0;
    width = D_800A2970.unk8;
    height = D_800A2970.unkC;
    firstz = D_800A2970.unk0;
    firstx = D_800A2970.unk4;
    list = D_8009F818[0];
    used = 1;
    for (; n > 0; n--) {
        actor = *cursor++;
        if (actor->unk8 <= 0) {
            continue;
        }
        ax = actor->unk28.unk34.unk0;
        az = actor->unk28.unk34.unk8;
        size = actor->unk28.unk40;
        x = ax;
        NEAREST(z, az, z0);
        NEAREST(x, x, x0);
        near = 0;
        i = (x >> 17) - sx;
        if ((u32) i < 5) {
            i *= 5;
            d = (z >> 17) - sz;
            if ((u32) d < 5) {
                i += d;
                mask = cells[i].unk0;
                if (mask != 0) {
                    i = (x >> 13) & 0xC;
                    i += (z >> 15) & 3;
                    bit = 1 << (15 - i);
                    if (mask & bit) {
                        near = 1;
                        if (count >= LIMIT(0x100, NEAR_MORE)) {
                            continue;
                        }
                        slot = list;
                        slot += count;
                        *slot = actor;
                        count++;
                    }
                }
            }
        }
        if (!(actor->unk24 & 4) && (near || (actor->unk24 & 0x100))) {
            i = (az >> 15) - firstz;
            if (i >= 0 && i < width) {
                j = (ax >> 15) - firstx;
                if (j >= 0 && j < height) {
#ifdef TARGET_PC
                    /* (nothing checks it on the PlayStation: the actors after
                       the 255th go over what is after D_800A2990) */
                    if (used >= LIMIT(ARRAY_COUNT(D_800A2990), ARRAY_COUNT(more_grid_actors))) {
                        grid_full();
                        continue;
                    }
#endif
                    i += j * width;
                    cell = D_8009F820 + i;
                    below = *cell;
                    *cell = used;
                    entry = &GRID_ACTORS[used];
                    used++;
                    entry->unk0 = actor;
                    if (below == 0) {
                        entry->unk4 = NULL;
                    } else {
                        entry->unk4 = &GRID_ACTORS[below];
                    }
                }
            }
        }
    }
    D_8009F814 = used;
    D_8009F828[0] = count;
}

#ifdef TARGET_PC
/* The actors near a player for its view's tiles, as func_80062C3C
   finds them, but not into the grid. */
void port_wide_actors(s32 player) {
    UnkStruct_8002AD58 *actor;
    s32 z;
    s32 x;
    s32 i;
    s32 j;
    s32 n;
    s32 d;

    D_8009F828[player] = 0;
    for (n = 0; n < D_800A8F90.unk0 && D_8009F828[player] < LIMIT(0x100, NEAR_MORE); n++) {
        actor = NEAR_ACTORS[n];
        if (actor->unk8 <= 0) {
            continue;
        }
        {
            s32 ax = actor->unk28.unk34.unk0;
            s32 az = actor->unk28.unk34.unk8;
            s32 size = actor->unk28.unk40;

            NEAREST(z, az, D_800A3190[player].unk0);
            NEAREST(x, ax, D_800A3190[player].unk4);
        }
        i = (x >> 17) - D_8009F834[player][1];
        j = (z >> 17) - D_8009F834[player][0];
        if ((u32) i < 5 && (u32) j < 5
            && (D_800AB3B8[player][i * 5 + j].unk0 & (1 << (15 - (((x >> 13) & 0xC) + ((z >> 15) & 3)))))) {
            D_8009F818[player][D_8009F828[player]++] = actor;
        }
    }
}
#endif

/* Message 3 to each actor near a player, then its model's shadow. */
void func_80062EB8(s32 player) {
    UnkStruct_8002AD58 **list;
    UnkStruct_8002AD58 *actor;
    s32 n;

    list = D_8009F818[player];
    for (n = D_8009F828[player]; n > 0; n--) {
        actor = *list;
        actor->unk4(3, actor, 0, 0);
        list++;
    }
    list = D_8009F818[player];
    for (n = D_8009F828[player]; n > 0; n--, list++) {
        actor = *list;
        if (!(actor->unk24 & 0x20) && (actor->unk28.unk4A & 0x10)) {
            func_800164F4(&actor->unk28);
        }
    }
}

/* Finds the actors near each player, and those that touch. */
void func_80062FB4(void) {
    u32 z;
    u32 x;
    u32 z2;
    u32 x2;
    s32 width;
    s32 height;
    s32 *p;
    u32 n;
    u32 i;

    D_8009F828[1] = 0;
    D_8009F828[0] = 0;
    if (D_8009FA94->unk5C == 1) {
        height = D_800A2970.unk14 - 0x10;
        width = D_800A2970.unk10 - D_8009F80C->unk18 * 8 + 8;
        x = (D_8009F80C->unk18 - 1) * 4;
        z = x;
    } else if (D_8009FA0C == 1) {
        width = 0x14;
        height = width;
        z = D_8009F834[0][0] * 4;
        x = D_8009F834[0][1] * 4;
    } else {
        z = D_8009F834[0][0] * 4;
        x = D_8009F834[0][1] * 4;
        z2 = D_8009F834[1][0] * 4;
        x2 = D_8009F834[1][1] * 4;
        if (z2 < z) {
            SWAP(z2, z);
        }
        if (x2 < x) {
            SWAP(x2, x);
        }
        width = z2 - z + 0x14;
        height = x2 - x + 0x14;
    }
    i = (u32) (width * height) >> 2;
    p = (s32 *) D_8009F820;
    D_800A2970.unk0 = z;
    D_800A2970.unk4 = x;
    D_800A2970.unk8 = width;
    D_800A2970.unkC = height;
#ifdef TARGET_PC
    for (; i != 0; i--, p += 2) {
        p[0] = 0;
        p[1] = 0;
    }
#else
    while (i != 0) {
        *p++ = 0;
        i--;
    }
#endif
    if (D_8009FA0C == 1) {
        func_80062C3C();
    } else {
        func_80062874();
    }
    if (!PER_FRAME(1)) {
        return;
    }
    for (i = 0; i < 2; i++) {
        D_800A8DC0[i].unk0 = 0;
    }
    func_80062614();
}

void func_80063134(void) {
    D_800A2940.unkC = NULL;
    D_8009F838 = 0;
    D_800A2730.unk201 = 0;
}

s32 func_8006314C(UnkStruct_8002AD58 *obj, u8 arg1) {
    s32 n = D_8009F838;

    if (n == LIMIT(ARRAY_COUNT(D_800A31A0), MORE_FLOORS)) {
        return 0;
    }
    FLOORS[n].unk4 = arg1;
    FLOORS[n].unk0 = obj;
    D_8009F838++;
    return 1;
}

void func_80063194(UnkStruct_8002AD58 *obj) {
    s32 i;

    for (i = 0; i < D_8009F838; i++) {
        if (FLOORS[i].unk0 == obj) {
            D_8009F838--;
            if (i < D_8009F838) {
                FLOORS[i] = FLOORS[D_8009F838];
            } else {
                FLOORS[i].unk0 = NULL;
            }
            return;
        }
    }
}

UnkStruct_8002AD58 *func_8006320C(UnkStruct_80044610 *pos, UnkStruct_80044610 *up, s32 *height, u8 *value) {
    UnkStruct_8009AA38 m;
    UnkStruct_80044610 in;
    UnkStruct_80044610 out;
    UnkStruct_8002AD58 *actor;
    UnkStruct_8003CF6C *model;
    UnkStruct_8003CDAC *mesh;
    UnkStruct_80013F08 *frames;
    UnkStruct_800175F8 *box;
    s32 i;
    s32 n;
    s32 d;
    s32 j;
    s32 a;

    for (i = 0; i < D_8009F838; i++) {
        actor = FLOORS[i].unk0;
        if (!(actor->unk24 & 0x20000000)) {
            continue;
        }
        d = func_8001A750(&actor->unk28.unk34, pos);
        model = &actor->unk28;
        if (d >= (s16) model->unk46 << 4) {
            continue;
        }
        func_80018860(&actor->unk28.unk4, &m);
        func_8001A970(&m, pos, &in);
        mesh = actor->unk28.unk0;
        frames = mesh->unk34;
        box = &frames->unk8[model->unk48];
        n = frames->unk0;
        if (n >= 2) {
            n--;
            box = (UnkStruct_800175F8 *) ((u8 *) box + frames->unk4);
        }
        do {
            d = in.unk0 - (box->unk0.vx << 4);
            a = ABS(d);
            if (a <= box->unk0.pad << 4) {
                d = in.unk8 - (box->unk0.vz << 4);
                a = ABS(d);
                if (a <= box->unkA << 4 && in.unk4 + 0x200 >= (box->unk0.vy - box->unk8) << 4) {
                    in.unk4 = (box->unk0.vy + box->unk8) << 4;
                    func_8001A970(&model->unk4, &in, &out);
                    *height = (out.unk4 + 0x80) & ~0xFF;
                    if (up != NULL) {
                        *up = model->unk4.unk0.unk0[1];
                    }
                    *value = FLOORS[i].unk4;
                    return actor;
                }
            }
            n--;
            box = (UnkStruct_800175F8 *) ((u8 *) box + mesh->unk34->unk4);
        } while (n > 0);
    }
    return NULL;
}

UnkStruct_80012E1C *func_80063428(void) {
    s32 i;
    u8 *p;

    for (i = 0x200, p = (u8 *) &D_800A2730 + i; i >= 0; i--) {
        *p-- = 0;
    }
    func_80063134();
    D_8009F80C = NULL;
    D_8009F810 = NULL;
    D_8009F808 = ALLOC_POINTERS(0x68, UnkStruct_8006429C, 2);
    memset(D_8009F808, 0, func_80018460((s32 *) D_8009F808));
#ifdef TARGET_PC
    /* (361C's four tables of pointers too: larger than the points here with
       64-bit pointers, smaller with 32-bit ones) */
    i = 17 * 17 * 3 * sizeof(UnkStruct_8009FA08);
    if (i < (s32) (4 * sizeof(UnkStruct_80012E1C))) {
        i = 4 * sizeof(UnkStruct_80012E1C);
    }
    D_8009FA08 = port_alloc(i, 17 * 17 * 3 * PSX_SIZEOF(UnkStruct_8009FA08), 2);
#else
    D_8009FA08 = func_80017EBC(17 * 17 * 3 * sizeof(UnkStruct_8009FA08), 2);
#endif
    memset(D_8009FA08, 0, func_80018460((s32 *) D_8009FA08));
    for (i = 9; i >= 0; i--) {
        D_800A8E80[i] = 0;
    }
    D_8009FA04 = NULL;
    D_800A6F38.unk0 = 0;
    return (UnkStruct_80012E1C *) D_8009FA08;
}

void func_800634F4(void) {
    if (D_8009F808 != NULL) {
        func_800181D4(D_8009F808);
    }
    if (D_8009F810 != NULL) {
        func_800181D4(D_8009F810);
    }
    if (D_8009FA08 != NULL) {
        func_800181D4(D_8009FA08);
    }
    if (D_800A2940.unkC != NULL) {
        func_800181D4(D_800A2940.unkC);
    }
}

/* Steps the animated texture coordinates and the lights' effects of kind
   1. */
void func_80063568(s32 elapsed) {
    s32 a;
    s32 b;
    UnkStruct_8009FA04 *chunk;
    UnkStruct_80063568 *anim;
    UnkStruct_80016C88 *from;
    UnkStruct_80016C88 *to;
    u8 *p;
    u8 *q;
    s32 i;
    s32 moved;
    u32 phase;
    s32 v1;
    s32 v2;
    s32 v3;
    s32 v0;
    s32 step;
    u8 flags;

    for (chunk = D_8009FA04; chunk != NULL; chunk = chunk->unk0) {
        anim = chunk->unkC;
        for (i = 0; i < chunk->unk8; i++, anim++) {
            flags = anim->unk3;
            if (flags & 4) {
                continue;
            }
            moved = 0;
            if (anim->unk2 < 0x10) {
                anim->unk6 -= elapsed;
                if (anim->unk6 <= 0) {
                    moved = 1;
                    anim->unk6 += anim->unk4;
                    switch (anim->unk2) {
                        case 0:
                            anim->unk1++;
                            if (anim->unk1 == anim->unk0) {
                                anim->unk1 = 0;
                            }
                            break;
                        case 2:
                            if (flags & 2) {
                                if (anim->unk1 == 0) {
                                    anim->unk1++;
                                    anim->unk3 = flags ^ 2;
                                } else {
                                    anim->unk1--;
                                }
                            } else {
                                anim->unk1++;
                                if (anim->unk1 == anim->unk0) {
                                    anim->unk1 = anim->unk0 - 2;
                                    anim->unk3 = flags ^ 2;
                                }
                            }
                            break;
                        case 1:
                            if (anim->unk1 == 0) {
                                anim->unk1 = anim->unk0;
                            }
                            anim->unk1--;
                            break;
                        case 3:
                            anim->unk1 = (u32) func_80019668() % anim->unk0;
                            break;
                    }
                }
            } else {
                phase = anim->unk6;
                step = elapsed * anim->unk4;
                step >>= 3;
                phase += step;
                phase &= 0x7FFF;
                anim->unk6 = phase;
                if (anim->unk2 == 0x11) {
                    func_8001846C(phase >> 3, &a, &b);
                } else {
                    func_8001846C((phase & 0x3FFF) >> 3, &b, &a);
                }
                a += 0x10000;
                a = (a * anim->unk0) >> 17;
                if (a >= anim->unk0) {
                    a = anim->unk0 - 1;
                }
                if (a != anim->unk1) {
                    anim->unk1 = a;
                    moved = 1;
                }
            }
            if (moved) {
                from = anim->unk8;
                if (flags & 1) {
                    from += anim->unk1 * 4;
                } else {
                    from += anim->unk1 * 3;
                }
                to = anim->unkC;
                to[0].unk1 = from[0].unk1;
                to[1].unk1 = from[1].unk1;
                to[2].unk1 = from[2].unk1;
                if (flags & 1) {
                    to[3].unk1 = from[3].unk1;
                }
            }
        }
    }
    if (D_800A2730.unk201 == 0) {
        return;
    }
    elapsed += D_800A2730.unk200;
    elapsed /= 4;
    D_800A2730.unk200 = elapsed & 3;
    p = D_800A2730.unk0;
    q = D_800A2730.unk100;
    for (i = 0x40; i > 0; i--) {
        v0 = p[0];
        v1 = p[1];
        v2 = p[2];
        v3 = p[3];
        v0 -= elapsed;
        v1 -= elapsed;
        v2 -= elapsed;
        v3 -= elapsed;
        if (v0 < 0) {
            v0 = func_80019668() & 0x3F;
            v0 += 0x40;
            q[0] = v0;
            v0 <<= 1;
        }
        if (v1 < 0) {
            v1 = func_80019668() & 0x3F;
            v1 += 0x40;
            q[1] = v1;
            v1 <<= 1;
        }
        if (v2 < 0) {
            v2 = func_80019668() & 0x3F;
            v2 += 0x40;
            q[2] = v2;
            v2 <<= 1;
        }
        if (v3 < 0) {
            v3 = func_80019668() & 0x3F;
            v3 += 0x40;
            q[3] = v3;
            v3 <<= 1;
        }
        q += 4;
        p[0] = v0;
        p[1] = v1;
        p[2] = v2;
        p[3] = v3;
        p += 4;
    }
}

#ifdef TARGET_PC
/* A ScTA chunk as it is in the file: its sector and it are made in blocks of
   the entry's, since their pointers don't fit in the file's words. */
typedef struct AnimsChunk {
    UnkStruct_80019CA0 unk0; /* (its unk8: how many) */
    struct {
        u8 unk0[4];
        s16 unk4[2];
        s32 unk8; /* from the end of these */
        s32 unkC; /* from the sector's unk8 */
    } unkC[1];
} AnimsChunk;

static UnkStruct_80019C38 *file_entry; /* whose chunks func_800639D4 reads */

static UnkStruct_8006429C *host_sector(UnkStruct_80019CA0 *chunk) {
    s32 size = chunk->unk4 - sizeof(*chunk);
    UnkStruct_8006429C *sector = port_entry_block(file_entry, sizeof(sector->unk0) + size);

    sector->unk0.unk8.unk0 = chunk->unk8;
    memcpy(sector->unkC, chunk + 1, size);
    return sector;
}

static UnkStruct_8009FA04 *host_anims(AnimsChunk *chunk, UnkStruct_8006429C *sector) {
    s32 n = chunk->unk0.unk8;
    UnkStruct_8009FA04 *anims = port_entry_block(file_entry, sizeof(*anims) + n * sizeof(anims->unkC[0]));
    u8 *frames = (u8 *) &chunk->unkC[n];
    s32 i;

    anims->unk4 = chunk->unk0.unk4;
    anims->unk8 = n;
    for (i = 0; i < n; i++) {
        memcpy(&anims->unkC[i], &chunk->unkC[i], 8);
        anims->unkC[i].unk8 = (UnkStruct_80016C88 *) (frames + chunk->unkC[i].unk8);
        anims->unkC[i].unkC = (UnkStruct_80016C88 *) ((u8 *) sector->unk0.unk8.unk1 + chunk->unkC[i].unkC);
    }
    return anims;
}
#endif

/* A sector's chunks, as its file has them: the sector, its animated
   texture coordinates and its lights' effect. */
void func_800639D4(UnkStruct_80019CA0 *chunks, s32 size, s32 index) {
    UnkStruct_80019CA0 *end;
    UnkStruct_80019CA0 *chunk;
    UnkStruct_8006429C *sector;
    UnkStruct_8009FA04 *anims;
    UnkStruct_80063568 *anim;
    UnkStruct_80016C88 *frames;
    s32 counts;
    s32 other;
    s32 i;
    u32 effect;

    end = (UnkStruct_80019CA0 *) ((u8 *) chunks + size);
    sector = NULL;
    while (chunks < end) {
        chunk = chunks;
        chunks = (UnkStruct_80019CA0 *) ((u8 *) chunks + chunks->unk4);
        switch (chunk->unk0) {
            case TAG_SECT:
#ifdef TARGET_PC
                sector = host_sector(chunk);
#else
                sector = (UnkStruct_8006429C *) chunk;
#endif
                counts = sector->unk0.unk8.unk0;
                other = counts & 0xFFFF;
                counts >>= 16;
                sector->unk0.unk8.unk1 = (UnkStruct_80016C88 *) &sector->unk5D0[sector->unk3CA];
                sector->unk0.unk0 = sector->unk0.unk8.unk1 + counts;
                sector->unk0.unk4 = sector->unk0.unk0 + other;
                D_8009F808[index] = sector;
                sector->unk36F = -1;
                break;
            case TAG_SCTA:
#ifdef TARGET_PC
                anims = host_anims((AnimsChunk *) chunk, sector);
#else
                anims = (UnkStruct_8009FA04 *) chunk;
#endif
                anim = anims->unkC;
                anims->unk0 = D_8009FA04;
                D_8009FA04 = anims;
                frames = (UnkStruct_80016C88 *) &anim[anims->unk8];
                for (i = 0; i < anims->unk8; i++, anim++) {
#ifndef TARGET_PC
                    /* offsets in bytes, in the file */
                    anim->unk8 = (UnkStruct_80016C88 *) ((u8 *) frames + (s32) anim->unk8);
                    anim->unkC = (UnkStruct_80016C88 *) ((u8 *) sector->unk0.unk8.unk1 + (s32) anim->unkC);
#endif
                    if (anim->unk2 >= 0x10) {
                        anim->unk4 = 0x20000 / (anim->unk4 * anim->unk0);
                    }
                }
                break;
            case TAG_SLFX:
                effect = chunk->unk8;
                if (effect >> 28 == 1) {
                    D_800A2730.unk201 = effect >> 28;
                    effect &= ~0xFC;
                }
                for (i = D_800A6F38.unk0 - 1; i >= 0; i--) {
                    if (D_800A6F38.unk4[i] == effect) {
                        break;
                    }
                }
                if (i < 0) {
                    i = D_800A6F38.unk0++;
                    if (effect >> 28 == 1) {
                        effect &= ~0xFC;
                    }
                    D_800A6F38.unk4[i] = effect;
                }
                sector->unk36F = i;
                break;
            case TAG_SCLA:
                break;
        }
    }
}

void func_80063C20(UnkStruct_80019C38 *entry) {
    func_80019A74(entry);
#ifdef TARGET_PC
    file_entry = entry;
#endif
    func_800639D4(entry->unk0, entry->unk20, entry->unk1C);
}

/* A texture of the ground's into VRAM: the entry's unk1C says which, from 1
   (eu's and de's take its chunks, and which from 0). */
#if VERSION_US
void func_80063C5C(UnkStruct_80019C38 *entry) {
#else
void func_80063C5C(UnkStruct_80019CA0 *chunks, s32 size, s32 index) {
#endif
    UnkStruct_8001996C *image;
#if VERSION_US
    s32 index;
#else
    s32 depth;
    u8 *lkup;
#endif
    s32 x;
    s32 y;
    u32 tpage;
    u32 clut;

#if VERSION_US
    index = entry->unk1C - 1;
    image = func_8001996C(entry->unk0, entry->unk20);
#else
    image = func_8001996C(chunks, size, &depth, &lkup);
#endif
    y = (index & 1) << 8;
    x = ((index >> 1) << 7) + 0x180;
    {
        RECT rect;

        setRECT(&rect, x, y, 0x80, 0xFC);
        LoadImage(&rect, (u32 *) image->unk28);
        DrawSync(0);
    }
    tpage = getTPage(1, 0, x, y);
    x = ((index / 4) << 8 & 0x100) + 0x180;
    y = (index & 3) + (((index / 8) << 8) | 0xFC);
    {
        RECT rect;

        setRECT(&rect, x, y, 0x100, 1);
        LoadImage(&rect, (u32 *) (image->unk2C + 8));
        DrawSync(0);
    }
    if (index == 9) {
        func_80048DEC();
    }
    clut = getClut(x, y);
    D_800A8E80[index] = (clut << 16) | tpage;
#if VERSION_US
    func_800181D4(entry);
#endif
}

#if VERSION_EU
void func_8006445C_eu(UnkStruct_80019C38 *entry) {
    func_80063C5C(entry->unk0, entry->unk20, entry->unk1C - 1);
    func_800181D4(entry);
}
#elif VERSION_DE
void func_80064098_de(UnkStruct_80019C38 *entry) {
    func_80063C5C(entry->unk0, entry->unk20, entry->unk1C - 1);
    func_800181D4(entry);
}
#endif

/* The grid of sectors: its chunk (the entry stays). */
void func_80063DC8(UnkStruct_80019C38 *entry) {
    UnkStruct_80019CA0 *chunk;
    UnkStruct_80044610 pos;
    s32 z;
    s32 *data;
    s32 y;

    D_8009F810 = entry;
    D_8009F80C = NULL;
    chunk = entry->unk0;
    do {
        data = (s32 *) (chunk + 1);
        if (chunk->unk0 == TAG_GRDB) {
            D_8009F80C = (UnkStruct_8009F80C *) data;
        }
        chunk = (UnkStruct_80019CA0 *) ((u8 *) chunk + chunk->unk4);
    } while ((u32) ((u8 *) chunk - (u8 *) entry->unk0) < entry->unk20);
    z = D_8009F80C->unkC.unk0;
    y = D_8009F80C->unkC.unk4;
    D_8009F80C->unkC.unk4 = 0;
    D_8009F80C->unkC.unk8 = z;
    D_8009F80C->unkC.unk0 = y;
    pos = D_8009F80C->unkC;
    D_8009F80C->unkC.unk0 = -D_8009F80C->unkC.unk0;
    D_8009F80C->unkC.unk4 = -D_8009F80C->unkC.unk4;
    D_8009F80C->unkC.unk8 = -D_8009F80C->unkC.unk8;
    D_800A2950.unk0 = pos.unk8 + (D_8009F80C->unk18 << 17);
    D_800A2950.unk4 = pos.unk8 + (D_8009F80C->unk4 << 17) - ((D_8009F80C->unk18 + 1) << 17);
    D_800A2950.unk8 = pos.unk0 + (D_8009F80C->unk18 << 17);
    D_800A2950.unkC = pos.unk8 + (D_8009F80C->unk8 << 17) - ((D_8009F80C->unk18 + 1) << 17);
    D_800A2950.unk10 = MULU_FIXED16_K(0x360000, 0x80000000 / (u32) ((D_800A2950.unk4 - D_800A2950.unk0) >> 1));
    D_800A2950.unk14 = MULU_FIXED16_K(0x360000, 0x80000000 / (u32) ((D_800A2950.unkC - D_800A2950.unk8) >> 1));
    D_800A2970.unk10 = (D_8009F80C->unk4 - 1) * 4;
    D_800A2970.unk14 = (D_8009F80C->unk8 - 1) * 4;
    D_8009F820 = ALLOC_SIZES((D_8009F80C->unk4 - 1) * (D_8009F80C->unk8 - 1) * 16 * sizeof(GridCell),
                             (D_8009F80C->unk4 - 1) * (D_8009F80C->unk8 - 1) * 16, 2);
    func_800496D0(D_8009F80C->unk4 - 1, D_8009F80C->unk8 - 1);
    func_800834C4(D_8009F80C->unk4 - 1, D_8009F80C->unk8 - 1);
}

/* Whether a ball of radius around a point (in the view, 16ths) may show. */
s32 func_80063FF8(SVECTOR *v, s32 radius) {
    s32 depth;
    s32 d;
    s32 x;
    s32 y;

    depth = v->vz << 4;
    if (depth + radius <= 0x600) {
        return 0;
    }
    if (D_8009FA0C == 1 || port_full) {
        d = depth + (v->vz * 0x40 + radius * 0x10 + ((radius + radius * 2) >> 2));
        x = v->vx << 8;
    } else {
        d = depth + (v->vz * 0x40 + radius * 0x20 + ((radius + radius * 2) >> 3));
        x = v->vx << 9;
    }
    if (x < 0) {
        x = -x;
    }
#ifdef TARGET_PC
    if (port_wide != 0) { /* (one player's view, wider) */
        x = x * 160 / (160 + port_wide);
    }
#endif
    if (d < x) {
        return 0;
    }
    y = v->vy << 10;
    if (y < 0) {
        y = -y;
    }
    depth = depth * 15 + radius * 0x40 + ((radius * 111) >> 6);
    return depth >= y;
}
