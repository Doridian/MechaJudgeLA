/* The ways a walker can go over a mission's ground: a net of places half a
   cell apart, each on up to four heights, found as they are asked for with
   the game's own tests of the ground (550BC's func_80066F78 and
   func_800684AC), and the shortest way through it (A*).  What stands on the
   ground (the actors with a body) is looked at anew for each way. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "41EA0.h"
#include "4214.h"
#include "51FD8.h"
#include "550BC.h"
#include "5491C.h"
#include "game/model.h"
#include "game/object.h"
#include "game/player.h"
#include "game_vars.h"
#include "nav.h"
#include "port.h"

enum {
    LEVELS = 4,
    DIRS = 8,
    LINKS = 2 * DIRS,   /* walked, then jumped */
    STAND = 0xAE0,      /* the height of its box: lower walls are stepped over (41EA0's func_800518A8) */
    CLIMB = 0xECC,      /* the ground it finds above its feet (func_800549F0) */
    JUMP = 0x2700,      /* how high it jumps */
    FALL = 0x4000,      /* how far down it may */
    WATER = 1,
    ORTHO = 10, DIAGONAL = 14, JUMPING = 250, EDGE = 6 /* what a step costs, a jump, and a way down beside it */
};
enum { UNKNOWN = -2, NONE = -1 };
enum { LASERS = 0xC }; /* the kind of actor that burns who is in it */
enum { CRATE = 0x20 }; /* the kind that gives health, shots or a weapon */

extern UnkStruct_8009F80C *D_8009F80C;

typedef struct Node {
    s32 height;
    u8 kind;        /* what the ground is (func_80066F78's) */
    u8 edge;        /* how many ways it falls down a step from there */
    s8 to[LINKS];   /* the level it leads to there, UNKNOWN or NONE */
    u8 far[DIRS];   /* a jump's length, in steps */
} Node;

typedef struct Cell {
    u8 count;
    Node at[LEVELS];
} Cell;

/* What stands in the way: a box, turned (its sides along `ax` and `az`). */
typedef struct Body {
    UnkStruct_8002AD58 *actor;
    s32 x, y, z;
    s32 ax[2], az[2]; /* its x and z, 0x1000 for 1 */
    s32 half[3];
    s32 next; /* in the cell */
} Body;

typedef struct Mark {
    s32 body;
    s32 next;
} Mark;

static s32 size_x, size_z;
static s32 low, high_x, high_z; /* what is played in */
static Cell *cells;
static u8 *avoid;
static s32 half_width;

static Body *bodies;
static s32 body_count, body_room;
static Mark *marks;
static s32 mark_count, mark_room;
static s32 *cell_marks;

static s32 *cost, *from;
static u8 *closed;
static u32 *heap; /* of nodes */
static s32 *heap_key, heap_count, heap_room;

static const s8 dir_x[DIRS] = { 0, 1, 1, 1, 0, -1, -1, -1 };
static const s8 dir_z[DIRS] = { 1, 1, 0, -1, -1, -1, 0, 1 };

/* One of the game's static variables. */
static const void *game_var(const char *name) {
    const PortGameVar *const *t;
    const PortGameVar *v;

    for (t = port_game_var_tables; *t; t++) {
        for (v = *t; v->addr; v++) {
            if (strcmp(v->name, name) == 0) {
                return v->addr;
            }
        }
    }
    port_fatal("bot: no variable %s\n", name);
}

static void *room(void *p, size_t bytes) {
    p = realloc(p, bytes);
    if (p == NULL) {
        port_fatal("bot: out of memory\n");
    }
    return p;
}

void nav_reset(void) {
    size_x = size_z = 0;
}

void nav_begin(const UnkStruct_80047088 *player) {
    size_t n, i;
    s32 k;

    if (size_x != 0) {
        return;
    }
    size_x = D_8009F80C->unk8 * 32;
    size_z = D_8009F80C->unk4 * 32;
    low = D_8009F80C->unk18 * 32 + 1;
    high_x = size_x - low - 32;
    high_z = size_z - low - 32;
    n = (size_t) size_x * size_z;
    cells = room(cells, n * sizeof(*cells));
    memset(cells, 0, n * sizeof(*cells));
    avoid = room(avoid, n);
    memset(avoid, 0, n);
    cell_marks = room(cell_marks, n * sizeof(*cell_marks));
    cost = room(cost, n * LEVELS * sizeof(*cost));
    from = room(from, n * LEVELS * sizeof(*from));
    closed = room(closed, n * LEVELS);
    for (i = 0; i < n; i++) {
        cell_marks[i] = -1;
    }
    half_width = 0;
    for (k = 0; k < 4; k++) {
        s32 w = abs(player->unkAC->unkEC.unk0[k].vx), d = abs(player->unkAC->unkEC.unk0[k].vz);

        w = (w > d ? w : d) * 16;
        half_width = w > half_width ? w : half_width;
    }
    half_width += 0x100;
    port_log("bot: a ground of %d by %d places, a body 0x%x wide\n", size_x, size_z, 2 * half_width);
}

static int probing;
void nav_probe(s32 x, s32 z, s32 h, s32 x1, s32 z1);

static int deadly(s32 kind) {
    return kind == 2 || (kind >= 6 && kind <= 15);
}

/* The ground under (x, z) as one comes from `height`. */
static int ground(s32 x, s32 z, s32 height, s32 *out, s32 *kind) {
    UnkStruct_80044610 at;

    at.unk0 = x;
    at.unk4 = height + 0xCCC;
    at.unk8 = z;
    *out = func_80066F78(&at, NULL, kind, NULL);
    *kind &= 0x3F;
    if (*out == 0 && *kind == 0 && func_80067684(&at, -1) == 0 && func_80067684(&at, -2) == 0 && abs(height) > 0x400) {
        return 0; /* (no ground there) */
    }
    return 1;
}

static int wall(s32 x0, s32 y0, s32 z0, s32 x1, s32 y1, s32 z1) {
    UnkStruct_80044610 a, b;

    a.unk0 = x0;
    a.unk4 = y0;
    a.unk8 = z0;
    b.unk0 = x1;
    b.unk4 = y1;
    b.unk8 = z1;
    return (func_800684AC(&a, &b, NULL, NULL, 0) & 7) != 0;
}

int nav_sees(const UnkStruct_80044610 *a, const UnkStruct_80044610 *b) {
    UnkStruct_80044610 p = *a, q = *b;

    return func_800684AC(&p, &q, NULL, NULL, 0) == 0;
}

/* Walks from (x, z) at *height to (x1, z1): the height there. */
static int walk(s32 x, s32 z, s32 x1, s32 z1, s32 *height, s32 *kind, s32 fall) {
    s32 dx = x1 - x, dz = z1 - z;
    s32 length = (s32) sqrt((double) dx * dx + (double) dz * dz);
    s32 n = length / 0x400 + 1;
    s32 h = *height, i, side, sx, sz, ex, ez;

    if (length == 0) {
        return 1;
    }
    /* its width to each side, and in front */
    sx = (s32) ((s64) dz * half_width / length);
    sz = (s32) -((s64) dx * half_width / length);
    ex = (s32) ((s64) dx * half_width / length);
    ez = (s32) ((s64) dz * half_width / length);
    for (i = 1; i <= n; i++) {
        s32 px = x + (s32) ((s64) dx * (i - 1) / n), pz = z + (s32) ((s64) dz * (i - 1) / n);
        s32 qx = x + (s32) ((s64) dx * i / n), qz = z + (s32) ((s64) dz * i / n);
        s32 next;

        if (probing > 1) {
            s32 g = ground(qx, qz, h, &next, kind);
            printf("  probe %d %d: ground %d 0x%x kind %d; heights 0x%x 0x%x\n", qx >> 8, qz >> 8, g, next, *kind,
                   func_80067684(&(UnkStruct_80044610) { qx, h + 0xCCC, qz }, -1),
                   func_80067684(&(UnkStruct_80044610) { qx, h + 0xCCC, qz }, -2));
        }
        if (!ground(qx, qz, h, &next, kind) || next - h > CLIMB || h - next > fall || deadly(*kind) || *kind == WATER) {
            return 0;
        }
        if (next - h > 0x640) { /* (steeper than it climbs, unless a step) */
            return 0;
        }
        for (side = -1; side <= 1; side++) {
            if (wall(px + side * sx, h + STAND, pz + side * sz, qx + side * sx + ex, (h > next ? h : next) + STAND,
                     qz + side * sz + ez)) {
                if (probing) {
                    printf("  probe: a wall to the side %d\n", side);
                }
                return 0;
            }
        }
        h = next;
    }
    *height = h;
    return 1;
}

static s32 level_of(s32 cx, s32 cz, s32 height, s32 kind) {
    Cell *cell = &cells[(size_t) cx * size_z + cz];
    s32 i, k;

    for (i = 0; i < cell->count; i++) {
        if (abs(cell->at[i].height - height) < 0x200) {
            return i;
        }
    }
    if (cell->count == LEVELS) {
        return NONE;
    }
    cell->at[i].height = height;
    cell->at[i].kind = (u8) kind;
    cell->at[i].edge = 0;
    for (k = 0; k < DIRS; k++) {
        s32 there, what;

        if (ground((cx + dir_x[k]) << 12, (cz + dir_z[k]) << 12, height, &there, &what) && height - there > 0x900) {
            cell->at[i].edge++;
        }
    }
    memset(cell->at[i].to, UNKNOWN, sizeof(cell->at[i].to));
    cell->count++;
    return i;
}

/* (the middle of the ground's cells and their edges: a gate one cell wide is gone through at its middle) */
#define PLACE(c) (((c) << 12) + 0x10)

static void link_node(s32 cx, s32 cz, s32 level, s32 dir) {
    Node *node = &cells[(size_t) cx * size_z + cz].at[level];
    s32 x = PLACE(cx), z = PLACE(cz), h = node->height, kind;
    s32 nx = cx + dir_x[dir], nz = cz + dir_z[dir], n;

    node->to[dir] = node->to[DIRS + dir] = NONE;
    if (nx < low || nz < low || nx > high_x || nz > high_z) {
        return;
    }
    if (walk(x, z, PLACE(nx), PLACE(nz), &h, &kind, FALL)) {
        s32 to = level_of(nx, nz, h, kind);

        cells[(size_t) cx * size_z + cz].at[level].to[dir] = (s8) to;
        return;
    }
    /* over it, or up */
    for (n = 2; n <= 5; n++) {
        UnkStruct_80044610 at;
        s32 top, side, bad = 0;

        nx = cx + dir_x[dir] * n;
        nz = cz + dir_z[dir] * n;
        if (nx < low || nz < low || nx > high_x || nz > high_z) {
            return;
        }
        at.unk0 = PLACE(nx);
        at.unk4 = node->height + JUMP - 0x200;
        at.unk8 = PLACE(nz);
        h = func_80066F78(&at, NULL, &kind, NULL);
        kind &= 0x3F;
        if ((h == 0 && func_80067684(&at, -1) == 0 && func_80067684(&at, -2) == 0) || h - node->height > JUMP ||
            node->height - h > 0x1000 || deadly(kind) || kind == WATER ||
            (dir_x[dir] && dir_z[dir] && h - node->height > 0x800)) { /* (up only straight at it) */
            continue;
        }
        top = (h > node->height ? h : node->height) + 0xC00;
        for (side = -1; side <= 1; side++) {
            s32 sx = dir_z[dir] * half_width * side, sz = -dir_x[dir] * half_width * side;

            bad |= wall(x + sx, top, z + sz, PLACE(nx) + sx + dir_x[dir] * half_width, top,
                        PLACE(nz) + sz + dir_z[dir] * half_width);
        }
        if (!bad) {
            s32 to = level_of(nx, nz, h, kind);

            node = &cells[(size_t) cx * size_z + cz].at[level];
            node->to[DIRS + dir] = (s8) to;
            node->far[dir] = (u8) n;
            return;
        }
    }
}

static int stood_on(const UnkStruct_8002AD58 *actor) {
    static const s32 *floors; /* 51FD8's D_8009F838: how many of D_800A31A0 */
    s32 i;

    if (floors == NULL) {
        floors = game_var("D_8009F838");
    }
    for (i = 0; i < *floors; i++) {
        if (D_800A31A0[i].unk0 == actor) {
            return 1;
        }
    }
    return 0;
}

static void add_body(UnkStruct_8002AD58 *actor, const UnkStruct_800175F8 *box) {
    const UnkStruct_8009AA38 *m = &actor->unk28.unk4;
    s32 local[3], world[3], i, reach, x, z;
    Body *b;

    if (box->unk8 << 4 < 0x380 && !(actor->unk24 & 0x80)) {
        return; /* (low enough to be stepped over) */
    }
    local[0] = box->unk0.vx << 4;
    local[1] = box->unk0.vy << 4;
    local[2] = box->unk0.vz << 4;
    if (body_count == body_room) {
        body_room = body_room * 2 + 256;
        bodies = room(bodies, body_room * sizeof(*bodies));
    }
    /* (a row of the matrix is where one of its axes points) */
    for (i = 0; i < 3; i++) {
        const s32 *row0 = &m->unk0.unk0[0].unk0, *row1 = &m->unk0.unk0[1].unk0, *row2 = &m->unk0.unk0[2].unk0;

        world[i] = (s32) (((s64) row0[i] * local[0] + (s64) row1[i] * local[1] + (s64) row2[i] * local[2]) >> 16);
    }
    b = &bodies[body_count];
    b->actor = actor;
    b->x = m->unk24.unk0 + world[0];
    b->y = m->unk24.unk4 + world[1];
    b->z = m->unk24.unk8 + world[2];
    b->ax[0] = m->unk0.unk0[0].unk0 >> 4;
    b->ax[1] = m->unk0.unk0[0].unk8 >> 4;
    b->az[0] = m->unk0.unk0[2].unk0 >> 4;
    b->az[1] = m->unk0.unk0[2].unk8 >> 4;
    b->half[0] = box->unk0.pad << 4;
    b->half[1] = box->unk8 << 4;
    b->half[2] = box->unkA << 4;
    reach = b->half[0] + b->half[2] + half_width;
    for (x = (b->x - reach) >> 12; x <= (b->x + reach) >> 12; x++) {
        for (z = (b->z - reach) >> 12; z <= (b->z + reach) >> 12; z++) {
            s32 *head;

            if (x < 0 || z < 0 || x >= size_x || z >= size_z) {
                continue;
            }
            if (mark_count == mark_room) {
                mark_room = mark_room * 2 + 4096;
                marks = room(marks, mark_room * sizeof(*marks));
            }
            head = &cell_marks[(size_t) x * size_z + z];
            marks[mark_count].body = body_count;
            marks[mark_count].next = *head;
            *head = mark_count++;
        }
    }
    body_count++;
}

/* (a crate that is itself the goal is no body: one walks into it) */
static void find_bodies(const UnkStruct_80047088 *player, s32 goal_x, s32 goal_z) {
    UnkStruct_8002AD58 *actor;
    s32 i;

    for (i = 0; i < size_x * size_z; i++) {
        cell_marks[i] = -1;
    }
    body_count = mark_count = 0;
    for (actor = D_8009FA40; actor != NULL; actor = actor->unk0) {
        const UnkStruct_80013F08 *frames;
        const UnkStruct_800175F8 *box;

        if (actor->unk8 <= 0 || (!(actor->unk24 & 0x40) && actor->unk16 != LASERS) || actor->unk16 == 1 || actor == &player->unkDC->unk0 ||
            actor->unk28.unk0 == NULL || actor->unk84 != 0 || stood_on(actor) ||
            (actor->unk16 == CRATE && actor->unk28.unk34.unk0 == goal_x && actor->unk28.unk34.unk8 == goal_z)) {
            continue;
        }
        frames = actor->unk28.unk0->unk34;
        box = &frames->unk8[actor->unk28.unk48];
        i = frames->unk0;
        if (i >= 2) {
            box = (const UnkStruct_800175F8 *) ((const u8 *) box + frames->unk4);
            i--;
        }
        for (; i > 0; i--) {
            add_body(actor, box);
            box = (const UnkStruct_800175F8 *) ((const u8 *) box + frames->unk4);
        }
    }
}

UnkStruct_8002AD58 *nav_blocker(s32 x, s32 y, s32 z) {
    s32 cx = x >> 12, cz = z >> 12, i;

    if (size_x == 0 || cx < 0 || cz < 0 || cx >= size_x || cz >= size_z) {
        return NULL;
    }
    for (i = cell_marks[(size_t) cx * size_z + cz]; i >= 0; i = marks[i].next) {
        const Body *b = &bodies[marks[i].body];
        s32 dx = x - b->x, dz = z - b->z;
        s32 u = (s32) (((s64) dx * b->ax[0] + (s64) dz * b->ax[1]) >> 12);
        s32 v = (s32) (((s64) dx * b->az[0] + (s64) dz * b->az[1]) >> 12);

        if (abs(u) < b->half[0] + half_width && abs(v) < b->half[2] + half_width && y + 0x1200 > b->y - b->half[1] &&
            y < b->y + b->half[1]) {
            return b->actor;
        }
    }
    return NULL;
}

/* What it costs to go through there: 0, more, or -1 where it can't. */
static s32 toll(const UnkStruct_80047088 *player, s32 x, s32 y, s32 z) {
    const UnkStruct_8002AD58 *actor = nav_blocker(x, y, z);
    s32 t = avoid[(size_t) (x >> 12) * size_z + (z >> 12)] * 40;

    if (actor == NULL) {
        return t;
    }
    if (actor->unk1C > 0 && actor->unk18 != player->unk0.unk18 && !(actor->unk24 & 0x80)) {
        return t + 60; /* (it can be shot) */
    }
    return -1;
}

int nav_straight(const UnkStruct_80044610 *a, const UnkStruct_80044610 *b) {
    s32 dx = b->unk0 - a->unk0, dz = b->unk8 - a->unk8;
    s32 n = (abs(dx) > abs(dz) ? abs(dx) : abs(dz)) / 0x800 + 1;
    s32 h = a->unk4, kind, i;

    for (i = 1; i <= n; i++) {
        s32 x = a->unk0 + (s32) ((s64) dx * i / n), z = a->unk8 + (s32) ((s64) dz * i / n);

        if (nav_blocker(x, a->unk4, z) != NULL || (i < n && avoid[(size_t) (x >> 12) * size_z + (z >> 12)])) {
            return 0;
        }
    }
    /* (no short cut through a pit) */
    return walk(a->unk0, a->unk8, b->unk0, b->unk8, &h, &kind, 0x900) && abs(h - b->unk4) < 0x800;
}

void nav_avoid(s32 x, s32 z) {
    s32 cx = x >> 12, cz = z >> 12, i, j;

    for (i = cx - 1; i <= cx + 1; i++) {
        for (j = cz - 1; j <= cz + 1; j++) {
            if (size_x != 0 && i >= 0 && j >= 0 && i < size_x && j < size_z && avoid[(size_t) i * size_z + j] < 200) {
                avoid[(size_t) i * size_z + j] += i == cx && j == cz ? 2 : 1;
            }
        }
    }
}

static void push(u32 node, s32 key) {
    s32 i = heap_count++;

    if (heap_count > heap_room) {
        heap_room = heap_room * 2 + 4096;
        heap = room(heap, heap_room * sizeof(*heap));
        heap_key = room(heap_key, heap_room * sizeof(*heap_key));
    }
    while (i > 0 && heap_key[(i - 1) / 2] > key) {
        heap[i] = heap[(i - 1) / 2];
        heap_key[i] = heap_key[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap[i] = node;
    heap_key[i] = key;
}

static u32 pop(void) {
    u32 first = heap[0], node = heap[--heap_count];
    s32 key = heap_key[heap_count], i = 0, child;

    while ((child = 2 * i + 1) < heap_count) {
        if (child + 1 < heap_count && heap_key[child + 1] < heap_key[child]) {
            child++;
        }
        if (heap_key[child] >= key) {
            break;
        }
        heap[i] = heap[child];
        heap_key[i] = heap_key[child];
        i = child;
    }
    heap[i] = node;
    heap_key[i] = key;
    return first;
}

/* How far it is at least, 10 a step. */
static s32 least(s32 dx, s32 dz) {
    dx = abs(dx) >> 8;
    dz = abs(dz) >> 8;
    return dx > dz ? (dx * ORTHO + dz * (DIAGONAL - ORTHO)) >> 4 : (dz * ORTHO + dx * (DIAGONAL - ORTHO)) >> 4;
}

int nav_find(const UnkStruct_80047088 *player, s32 x, s32 y, s32 z, s32 radius, NavPath *path) {
    const UnkStruct_80044610 *at = &player->unk0.unk28.unk4.unk24;
    size_t n;
    s32 cx, cz, kind, h, level, best = -1, best_left = 0x7FFFFFFF, found = 0, i, count;

    nav_begin(player);
    n = (size_t) size_x * size_z * LEVELS;
    find_bodies(player, x, z);
    memset(closed, 0, n);
    memset(cost, 0x7F, n * sizeof(*cost));
    heap_count = 0;
    path->count = 0;
    cx = (at->unk0 + 0x800) >> 12;
    cz = (at->unk8 + 0x800) >> 12;
    /* the places around it that it can get to: its own may be on another height */
    for (i = -1; i < DIRS; i++) {
        s32 sx = cx + (i < 0 ? 0 : dir_x[i]), sz = cz + (i < 0 ? 0 : dir_z[i]);

        if (sx < 1 || sz < 1 || sx >= size_x - 1 || sz >= size_z - 1) {
            continue;
        }
        h = at->unk4;
        if (!walk(at->unk0, at->unk8, PLACE(sx), PLACE(sz), &h, &kind, FALL)) {
            if (i >= 0) {
                continue;
            }
            (void) ground(PLACE(sx), PLACE(sz), at->unk4, &h, &kind); /* (whatever it is) */
        }
        level = level_of(sx, sz, h, kind);
        if (level >= 0) {
            u32 node = (u32) (((size_t) sx * size_z + sz) * LEVELS + level);

            cost[node] = least(PLACE(sx) - at->unk0, PLACE(sz) - at->unk8);
            from[node] = -1;
            push(node, cost[node] + least(PLACE(sx) - x, PLACE(sz) - z));
        }
    }
    while (heap_count > 0) {
        u32 node = pop();
        s32 px, pz, left, dir;
        Node *here;

        if (closed[node]) {
            continue;
        }
        closed[node] = 1;
        level = node % LEVELS;
        cz = (s32) (node / LEVELS % size_z);
        cx = (s32) (node / LEVELS / size_z);
        px = PLACE(cx);
        pz = PLACE(cz);
        left = least(px - x, pz - z);
        if (y != NAV_ANY) {
            left += abs(cells[(size_t) cx * size_z + cz].at[level].height - y) >> 7;
        }
        if (left < best_left) {
            best_left = left;
            best = (s32) node;
        }
        if (abs(px - x) <= radius && abs(pz - z) <= radius &&
            (y == NAV_ANY || abs(cells[(size_t) cx * size_z + cz].at[level].height - y) < 0x800)) {
            found = 1;
            best = (s32) node;
            break;
        }
        for (dir = 0; dir < LINKS; dir++) {
            s32 d = dir % DIRS, steps, price, more, nx, nz;
            u32 next;

            here = &cells[(size_t) cx * size_z + cz].at[level];
            if (here->to[dir] == UNKNOWN) {
                link_node(cx, cz, level, d);
            }
            if (here->to[dir] < 0) {
                continue;
            }
            steps = dir < DIRS ? 1 : here->far[d];
            nx = cx + dir_x[d] * steps;
            nz = cz + dir_z[d] * steps;
            next = (u32) (((size_t) nx * size_z + nz) * LEVELS + here->to[dir]);
            if (closed[next]) {
                continue;
            }
            more = toll(player, PLACE(nx), cells[(size_t) nx * size_z + nz].at[here->to[dir]].height, PLACE(nz));
            if (more < 0) {
                continue;
            }
            price = cost[node] + (dir_x[d] && dir_z[d] ? DIAGONAL : ORTHO) * steps + (dir < DIRS ? 0 : JUMPING) + more +
                    cells[(size_t) nx * size_z + nz].at[here->to[dir]].edge * EDGE;
            if (price < cost[next]) {
                cost[next] = price;
                from[next] = (s32) (node << 1 | (dir >= DIRS));
                push(next, price + least(PLACE(nx) - x, PLACE(nz) - z));
            }
        }
    }
    if (best < 0) {
        return 0;
    }
    count = 0;
    for (i = best; ; i = (s32) ((u32) from[i] >> 1)) {
        count++;
        if (from[i] < 0) {
            break;
        }
    }
    if (count > (s32) (sizeof(path->at) / sizeof(path->at[0]))) {
        port_log("bot: a way of %d places\n", count);
        return 0;
    }
    path->count = count;
    for (i = best; ; i = (s32) ((u32) from[i] >> 1)) {
        UnkStruct_80044610 *p = &path->at[--count];

        cz = i / LEVELS % size_z;
        cx = i / LEVELS / size_z;
        p->unk0 = PLACE(cx);
        p->unk4 = cells[(size_t) cx * size_z + cz].at[i % LEVELS].height;
        p->unk8 = PLACE(cz);
        path->jump[count] = from[i] >= 0 && (from[i] & 1);
        if (from[i] < 0) {
            break;
        }
    }
    return found;
}

/* The ground as a picture (a .ppm, 3 pixels a place): grey for its height,
   green where the last way looked for got to, red for what stands there, blue
   for water, magenta for ground that hurts, white for the way itself. */
void nav_picture(const char *file, const NavPath *path) {
    enum { SCALE = 3 };
    FILE *f = fopen(file, "wb");
    u8 *row, *way;
    s32 x, z, i;

    if (f == NULL || size_x == 0) {
        port_fatal("bot: no picture %s\n", file);
    }
    way = calloc((size_t) size_x * size_z, 1);
    row = calloc((size_t) size_x * SCALE, 3);
    if (way == NULL || row == NULL) {
        port_fatal("bot: out of memory\n");
    }
    for (i = 0; i < path->count; i++) {
        way[(size_t) (path->at[i].unk0 >> 12) * size_z + (path->at[i].unk8 >> 12)] = 1;
    }
    fprintf(f, "P6\n%d %d\n255\n", size_x * SCALE, size_z * SCALE);
    for (z = 0; z < size_z; z++) {
        for (x = 0; x < size_x; x++) {
            size_t c = (size_t) x * size_z + z;
            UnkStruct_80044610 at;
            s32 kind, h, shade, got = 0;
            u8 r, g, b;

            at.unk0 = PLACE(x);
            at.unk4 = 0x7FFF;
            at.unk8 = PLACE(z);
            h = func_80066F78(&at, NULL, &kind, NULL);
            kind &= 0x3F;
            shade = 100 + (h >> 8);
            r = g = b = (u8) (shade < 10 ? 10 : shade > 200 ? 200 : shade);
            for (i = 0; i < LEVELS; i++) {
                got |= closed[c * LEVELS + i];
            }
            if (got) {
                r /= 2;
                b /= 2;
                g = (u8) (g + 55);
            }
            if (kind == WATER) {
                b = 255;
            } else if (deadly(kind)) {
                r = b = 255;
            }
            if (nav_blocker(PLACE(x), h, PLACE(z)) != NULL) {
                r = 255;
            }
            if (way[c]) {
                r = g = b = 255;
            }
            for (i = 0; i < SCALE; i++) {
                row[(x * SCALE + i) * 3] = r;
                row[(x * SCALE + i) * 3 + 1] = g;
                row[(x * SCALE + i) * 3 + 2] = b;
            }
        }
        for (i = 0; i < SCALE; i++) {
            fwrite(row, 3, (size_t) size_x * SCALE, f);
        }
    }
    fclose(f);
    free(row);
    free(way);
}

void nav_probe(s32 x, s32 z, s32 h, s32 x1, s32 z1) {
    s32 kind;
    probing = getenv("BOT_PROBE_ALL") ? 2 : 1;
    printf("probe: %d\n", walk(x, z, x1, z1, &h, &kind, FALL));
    probing = 0;
    for (kind = 0; kind < body_count; kind++) {
        const Body *b = &bodies[kind];
        if (abs(b->x - x) < 0x8000 && abs(b->z - z) < 0x8000) {
            printf("  body of %d kind 0x%x side %d health %d flags 0x%x: %d 0x%x %d, half %d 0x%x %d; ax %x %x\n", b->actor->unk14,
                   b->actor->unk16, b->actor->unk18, b->actor->unk1C, b->actor->unk24, b->x >> 8, b->y, b->z >> 8, b->half[0] >> 8,
                   b->half[1], b->half[2] >> 8, b->ax[0], b->ax[1]);
        }
    }
}

s32 nav_kind(const UnkStruct_80044610 *at) {
    UnkStruct_80044610 p = *at;
    s32 kind = 0;

    p.unk4 += 0xCCC;
    (void) func_80066F78(&p, NULL, &kind, NULL);
    return kind & 0x3F;
}
