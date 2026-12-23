/* MechaJudgeLA: the pictures between the game's frames (--interpolate;
   docs/PORT.md, "Pictures between the frames").

   The game draws a picture every vertical blank (a demo's stay for several:
   port_interp_span()).  When one is shown, the
   next is drawn already (the PlayStation's double buffer), so what lies
   between the two can be shown before it is due, later by nothing.  Such a
   picture is the next frame's primitives, which the renderer keeps
   (gpu_gl.h's tape), drawn again with each corner where it is at that time:

   - Every vertex the game projects goes through the port's stand-ins, whose
     calls are told here (interp.h).  A call's vertices are kept with their
     places in the camera's space.  The primitives made after it, up to the
     next, are of it: a corner is the call's vertex at the same place on the
     screen, or, for the shapes the game makes round a projected point or
     line, goes with the nearest.
   - A call has a name: the model or effect it is of (port_object() in the
     game's C) and which of its calls it is.  The last frame's call of that
     name says where its vertices were.  One without (new, the ground, a
     block of the heap given to another since) stood still in the world: its
     vertices were where the last frame's camera has them.
   - At t (0 the last frame, 1 the next) a vertex is on the straight line
     between the two, in the camera's space, projected as the GTE does.
   - What is not of a call is the 2D and stays where it is.

   There is none across a cut: when the camera is another, or has jumped,
   when most of what is drawn wasn't there before, or when a frame has
   something drawn into it besides primitives (a picture loaded).

   Nothing here is read by the game.  After FutureTankSR's port/host/
   interp.c, itself after DozerEncore's (the same author: NOTICES.md): the
   idea and the camera-space moves are theirs, the names and how the
   primitives find their vertices this game's own. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "4214.h"
#include "psyq/libgpu.h"
#include "game_heap.h"
#include "gte_macros.h"
#include "host.h"
#include "interp.h"
#include "wide.h"

s32 port_interp;
int host_interpolate;
int host_interp_stats;
int host_interp_break;
double host_fps;

#if defined(PORT_HAVE_SDL) && defined(PORT_HAVE_GL)
#include "gpu_gl.h"
#include "gte_watch.h"
#include "libgpu_port.h"

/* one projected vertex */
typedef struct Vertex {
    float x, y, z;   /* in the camera's space, the GTE's units */
    int16_t sx, sy;  /* on the screen, as the game has it */
    int call;
    int next;        /* another of the group's at the same place, -1: none */
} Vertex;

/* the camera */
typedef struct Camera {
    const void *node; /* the game's record of it */
    float r[3][3];    /* the world's axes to the camera's, as the GTE has them */
    float at[3];      /* its place in the world, the GTE's units */
} Camera;

typedef struct Call {
    const void *object, *in;
    int nth;          /* of the object's calls (without one: of those from `in`) */
    int uses;         /* the first's: how many there were */
    int n, first;     /* its vertices */
    int still;        /* the ground */
    int alt;          /* in a view built for the picture alone (wide.c) */
    int camera;
    float h, ox, oy;  /* the projection */
    /* worked out by pair() */
    int paired;       /* 0: stood still in the world, 1: was[] is the last frame's */
    int was;          /* that call */
    int went;         /* own[] is known */
    float own[3];     /* its own way in the world since the last frame's of its name */
    float turn[3][3], move[3]; /* from this camera's space to the last's, for what stands still */
} Call;

/* the calls between which no primitive was made: its primitives' vertices */
typedef struct Group {
    const char *at[2]; /* where the game's two buffers of primitives were */
    int first, n;      /* its vertices */
    int flat;
} Group;

typedef struct Corners {
    int v[4];          /* the vertex each corner is or goes with, -1: none */
    int16_t x[4], y[4]; /* the corner's own place, where it isn't the vertex's */
    uint8_t n, own;    /* own: a bit for each corner that isn't its vertex */
} Corners;

#define NAMES 0x2000

typedef struct Frame {
    Vertex *v;
    int nv, room_v;
    Call *c;
    int nc, room_c;
    Corners *p;
    int np, room_p;
    Camera cam[16];
    int ncam;
    struct Born {
        const char *from, *to;
    } born[256];
    int over;          /* lists of 2D alone drawn over it */
    int nborn;         /* more than there is room for: nothing is known */
    int name[NAMES];   /* the calls by their names, + 1; 0: none */
} Frame;

/* The game projects a frame, waits for the picture before it to be shown
   (A874's func_8001B4A8), then draws it, and shows it a vertical blank
   later, having projected the next: so there are three. */
static Frame frames[3];
static Frame *made = &frames[0];  /* being projected */
static Frame *now = &frames[1];   /* drawn, to be shown next */
static Frame *before = &frames[2]; /* shown */
static Group *groups[2]; /* since the last list drawn: the game's own, a view's */
static int ngroups[2], room_groups[2];
static int open_alt;     /* the list the last group is in */
static const void *object;
static int once;         /* it is the next call's alone */
static int alt_only;     /* a view was built for the list to come: its own calls aren't wanted */
static int cur = -1, left; /* the call being projected, and how many of its vertices are to come */
static int paired;       /* `now` is worked out: 1 there can be a picture, -1 there can't */
static PsxGl *gl;
static int tape;         /* psxgl_tape()'s flags */
static int span = 1;     /* the vertical blanks the picture shown stays for (port_interp_span) */
static int shown;        /* those that have passed */
static int asleep;       /* the frames to be shown before it knows them again (host_interp_on) */

/* the vertices by group and place on the screen */
#define BITS 16
static struct Slot {
    uint32_t key, stamp;
    int group, v;
} table[1 << BITS];
static uint32_t stamp = 1;
static int used;

static struct {
    unsigned long frames, whole, cuts[8], pictures;
    unsigned long calls, named, far, sudden, spun, new_, corners, own, none;
    unsigned long wanted, lost;
    unsigned long looked, stretched, leapt, first_stretched, first_leapt;
    double furthest;
} st;
static const char *const why[8] = { "", "nothing in 3D", "loaded into", "another camera", "the camera jumped",
                                    "the camera turned", "other things in it", "first" };

#define GROW(p, n, room, T)                                                   \
    do {                                                                      \
        if ((n) >= (room)) {                                                  \
            (room) = (room) ? (room) * 2 : 1024;                              \
            (p) = realloc((p), sizeof(T) * (size_t) (room));                  \
            if (!(p)) {                                                       \
                port_fatal("out of memory\n");                                \
            }                                                                 \
        }                                                                     \
    } while (0)

/* ---- what the game projects ---- */

static unsigned name_hash(const void *obj, const void *in, int nth, int alt, const void *camera) {
    uint64_t h = (uint64_t) (uintptr_t) obj * 31 + (uint64_t) (uintptr_t) in;

    h = (h ^ (uint64_t) nth << 48 ^ (uint64_t) alt << 60) * 0x9E3779B97F4A7C15u;
    h = (h ^ h >> 29 ^ (uint64_t) (uintptr_t) camera) * 0xBF58476D1CE4E5B9u;
    return (unsigned) (h >> 40);
}

/* the frame's call of that name, or where it goes (*at) */
static int find(const Frame *f, const void *obj, const void *in, int nth, int alt, const void *camera, int *at) {
    unsigned i = name_hash(obj, in, nth, alt, camera) % NAMES;
    int k;

    for (k = 0; k < NAMES; k++, i = (i + 1) % NAMES) {
        const Call *c = f->name[i] ? &f->c[f->name[i] - 1] : NULL;

        if (!c) {
            if (at) {
                *at = (int) i;
            }
            return -1;
        }
        if (c->object == obj && c->in == in && c->nth == nth && c->alt == alt &&
            f->cam[c->camera].node == camera) {
            return f->name[i] - 1;
        }
    }
    if (at) {
        *at = -1;
    }
    return -1;
}

static int camera(void) {
    Frame *f = made;
    Camera c;
    int i, j;

    memset(&c, 0, sizeof(c));
    if (D_8009F9E4) {
        const UnkStruct_80044610 *m = D_8009F9E4->unk28.unk0.unk0;
        const UnkStruct_80044610 *at = &D_8009F9E4->unk58.unk24;

        /* (as handwritten.c's rotation() gives it to the GTE) */
        for (j = 0; j < 3; j++) {
            c.r[0][j] = (float) m[j].unk0 / 65536;
            c.r[1][j] = (float) -m[j].unk4 / 65536;
            c.r[2][j] = (float) m[j].unk8 / 65536;
        }
        c.at[0] = (float) at->unk0 / 16;
        c.at[1] = (float) at->unk4 / 16;
        c.at[2] = (float) at->unk8 / 16;
        c.node = D_8009F9E4;
    }
    for (i = f->ncam - 1; i >= 0; i--) {
        if (memcmp(&f->cam[i], &c, sizeof(c)) == 0) {
            return i;
        }
    }
    if (f->ncam == 16) {
        return 15;
    }
    f->cam[f->ncam] = c;
    return f->ncam++;
}

static Group *group(int alt, int flat) {
    Group *g;

    GROW(groups[alt], ngroups[alt], room_groups[alt], Group);
    g = &groups[alt][ngroups[alt]++];
    g->at[0] = (const char *) D_8009F9F0;
    g->at[1] = (const char *) D_8009FA90;
    g->first = made->nv;
    g->n = 0;
    g->flat = flat;
    open_alt = alt;
    return g;
}

void port_interp_object(const void *obj, s32 calls) {
    object = obj;
    once = calls;
}

void port_interp_flat(void) {
    int alt = port_wide != 0 || port_full != 0;

    if (ngroups[alt] == 0 || !groups[alt][ngroups[alt] - 1].flat) {
        group(alt, 1);
    }
}

void port_interp_born(const void *block, s32 size) {
    Frame *f = made;

    if (port_wide != 0 || port_full != 0) {
        return; /* (given back at the view's end) */
    }
    if (f->nborn < 256) {
        f->born[f->nborn].from = block;
        f->born[f->nborn].to = (const char *) block + size;
    }
    f->nborn++;
}

void port_interp_points(const void *in, s32 n, s32 still) {
    Frame *f = made;
    const PsxGte *g = port_gte();
    int alt = port_wide != 0 || port_full != 0;
    Group *gr;
    Call *c;
    int at, nth, first;

    cur = -1;
    if (alt) {
        alt_only = 1;
    } else if (alt_only) {
        object = once ? NULL : object;
        once = 0;
        return;
    }
    gr = ngroups[alt] ? &groups[alt][ngroups[alt] - 1] : NULL;
    if (!gr || gr->flat || gr->at[0] != (const char *) D_8009F9F0 || gr->at[1] != (const char *) D_8009FA90) {
        group(alt, 0);
    }
    GROW(f->c, f->nc, f->room_c, Call);
    c = &f->c[f->nc];
    memset(c, 0, sizeof(*c));
    c->object = object;
    c->in = in;
    c->n = n;
    c->first = f->nv;
    c->still = still;
    c->alt = alt;
    c->camera = camera();
    c->h = g->h;
    c->ox = (float) g->ofx / 65536;
    c->oy = (float) g->ofy / 65536;
    if (!still) {
        first = find(f, object, in, 0, alt, f->cam[c->camera].node, &at);
        nth = 0;
        if (first >= 0) {
            nth = f->c[first].uses++;
            find(f, object, in, nth, alt, f->cam[c->camera].node, &at);
        }
        c->nth = nth;
        c->uses = 1;
        if (at < 0) {
            c->still = 1; /* (more names than there is room for) */
        } else {
            f->name[at] = f->nc + 1;
        }
    }
    cur = f->nc++;
    left = n;
    if (once) {
        object = NULL;
        once = 0;
    }
}

static void w_load(int v, const void *src) {}

static void w_store(void *dst, unsigned reg) {}

static void w_rtp(const PsxGte *g, int n) {}

static void w_done(const PsxGte *g, int n) {
    Frame *f = made;
    Group *gr;
    Vertex *v;
    uint32_t key;
    unsigned i;
    int k;

    if (cur < 0 || n != 1) {
        return;
    }
    if (left-- <= 0) {
        cur = -1;
        return;
    }
    gr = &groups[open_alt][ngroups[open_alt] - 1];
    GROW(f->v, f->nv, f->room_v, Vertex);
    v = &f->v[f->nv];
    v->x = (float) g->vec[0][0] + (float) (g->mtx[0][0] * g->v[0][0] + g->mtx[0][1] * g->v[0][1]
                                           + g->mtx[0][2] * g->v[0][2]) / 4096;
    v->y = (float) g->vec[0][1] + (float) (g->mtx[0][3] * g->v[0][0] + g->mtx[0][4] * g->v[0][1]
                                           + g->mtx[0][5] * g->v[0][2]) / 4096;
    v->z = (float) g->vec[0][2] + (float) (g->mtx[0][6] * g->v[0][0] + g->mtx[0][7] * g->v[0][1]
                                           + g->mtx[0][8] * g->v[0][2]) / 4096;
    v->sx = g->sxy[2][0];
    v->sy = g->sxy[2][1];
    v->call = cur;
    v->next = -1;
    if (f->c[cur].still) {
        f->c[cur].n = f->nv + 1 - f->c[cur].first; /* (only the heights there are) */
    }
    gr->n = f->nv + 1 - gr->first;
    if (used < 3 << (BITS - 2)) {
        k = gr->first;
        key = (uint16_t) v->sx | (uint32_t) (uint16_t) v->sy << 16;
        for (i = ((key ^ (uint32_t) k * 0x85EBCA6Bu) * 0x9E3779B1u) >> (32 - BITS);
             table[i].stamp == stamp && (table[i].key != key || table[i].group != k); i = (i + 1) & ((1 << BITS) - 1)) {
        }
        if (table[i].stamp == stamp) {
            v->next = table[i].v;
        } else {
            used++;
            table[i].stamp = stamp;
            table[i].key = key;
            table[i].group = k;
        }
        table[i].v = f->nv;
    }
    f->nv++;
}

static const PortGteWatch watch = { w_load, w_rtp, w_store, w_done };

/* ---- the primitives as they are drawn ---- */

/* the vertex of group g at x, y (of several, the one whose depth is
   nearest to z); -1: none */
static int vertex_at(const Group *g, int x, int y, float z, int *several) {
    uint32_t key = (uint16_t) x | (uint32_t) (uint16_t) y << 16;
    unsigned i = ((key ^ (uint32_t) g->first * 0x85EBCA6Bu) * 0x9E3779B1u) >> (32 - BITS);
    int v, best;

    for (; table[i].stamp == stamp; i = (i + 1) & ((1 << BITS) - 1)) {
        if (table[i].key == key && table[i].group == g->first) {
            best = table[i].v;
            *several = made->v[best].next >= 0;
            if (z > 0) {
                for (v = made->v[best].next; v >= 0; v = made->v[v].next) {
                    if (fabsf(made->v[v].z - z) < fabsf(made->v[best].z - z)) {
                        best = v;
                    }
                }
            }
            return best;
        }
    }
    return -1;
}

static int nearest(const Group *g, int x, int y, int *distance) {
    int i, best = -1, d, least = 0x7FFFFFFF;

    for (i = g->first; i < g->first + g->n; i++) {
        const Vertex *v = &made->v[i];

        if (v->z < 0x40) {
            continue;
        }
        d = abs(v->sx - x) + abs(v->sy - y);
        if (d < least) {
            least = d;
            best = i;
        }
    }
    *distance = least;
    return best;
}

/* the primitive's corners (its words after the tag, as the GPU has them) */
static int corners(const void *prim, int16_t x[4], int16_t y[4]) {
    const uint32_t *w = (const uint32_t *) ((const char *) prim + sizeof(OTTag));
    int code = getcode((const P_TAG *) prim), n = 0, i, at = 1, step = 1;

    if (getlen((const P_TAG *) prim) == 0) {
        return 0;
    }
    switch (code >> 5) {
        case 1:
            n = code & 8 ? 4 : 3;
            step = 1 + ((code >> 2) & 1) + ((code >> 4) & 1);
            break;
        case 2:
            if (code & 8) {
                return 0; /* (a line of several pieces: none in 3D) */
            }
            n = 2;
            step = code & 0x10 ? 2 : 1;
            break;
        case 3:
            n = 1;
            break;
    }
    for (i = 0; i < n; i++, at += step) {
        x[i] = (int16_t) w[at];
        y[i] = (int16_t) (w[at] >> 16);
    }
    return n;
}

static const Group *group_of(const void *prim) {
    const char *p = prim, *from[2], *to[2];
    int alt, buffer, lo, hi, mid;

    port_wide_prims(from, to);
    for (buffer = 0; buffer < 2 && !(p >= from[buffer] && p < to[buffer]); buffer++) {
    }
    alt = buffer < 2;
    if (!alt) {
        UnkStruct_8009F9F0 *p34;
        UnkStruct_8009FA90 *p1C;

        port_prims_first(&p34, &p1C);
        if (p >= (const char *) p34 && p < (const char *) (D_8009F9F0 + 1)) {
            buffer = 0;
        } else if (p >= (const char *) p1C && p < (const char *) (D_8009FA90 + 1)) {
            buffer = 1;
        } else {
            return NULL;
        }
    }
    /* the last group that was opened at or before it */
    lo = -1;
    hi = ngroups[alt];
    while (hi - lo > 1) {
        mid = (lo + hi) / 2;
        if (groups[alt][mid].at[buffer] <= p) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return lo >= 0 && !groups[alt][lo].flat && groups[alt][lo].n > 0 ? &groups[alt][lo] : NULL;
}

/* what is made round a point or along a line: within this of it, when no
   corner is the point */
#define ROUND 64

static const void *hint(const void *prim) {
    static PsxGlTag tag;
    const void *next = host_precise_hint ? host_precise_hint(prim) : NULL;
    Frame *f = made;
    const Group *g;
    Corners c;
    float z = 0;
    int i, n, sure = 0, exact = 0, several[4] = { 0, 0, 0, 0 }, d, least = 0x7FFFFFFF;

    if (!(g = group_of(prim)) || (n = corners(prim, c.x, c.y)) == 0) {
        return next;
    }
    c.n = (uint8_t) n;
    c.own = 0;
    for (i = 0; i < n; i++) {
        c.v[i] = vertex_at(g, c.x[i], c.y[i], 0, &several[i]);
        if (c.v[i] >= 0) {
            exact++;
            if (!several[i]) {
                z += f->v[c.v[i]].z;
                sure++;
            }
        }
    }
    if (sure) {
        z /= (float) sure;
        for (i = 0; i < n; i++) {
            if (several[i]) {
                c.v[i] = vertex_at(g, c.x[i], c.y[i], z, &several[i]);
            }
        }
    }
    if (exact < n) {
        if (f->c[f->v[g->first].call].still) {
            return next;
        }
        for (i = 0; i < n; i++) {
            if (c.v[i] < 0) {
                c.v[i] = nearest(g, c.x[i], c.y[i], &d);
                c.own |= (uint8_t) (1 << i);
                least = d < least ? d : least;
                if (c.v[i] < 0) {
                    return next;
                }
            }
        }
        if (exact == 0) {
            if (least > ROUND) {
                st.none++;
                return next;
            }
            /* (a square round a point: all of it with that one) */
            if (n == 4) {
                int x = (c.x[0] + c.x[1] + c.x[2] + c.x[3]) / 4, y = (c.y[0] + c.y[1] + c.y[2] + c.y[3]) / 4;
                int v = nearest(g, x, y, &d);

                if (d <= 2) {
                    c.v[0] = c.v[1] = c.v[2] = c.v[3] = v;
                }
            }
        }
    }
    st.corners += (unsigned long) exact;
    st.own += (unsigned long) (n - exact);
    GROW(f->p, f->np, f->room_p, Corners);
    f->p[f->np] = c;
    tag.h.magic = PSXGL_TAG_MAGIC;
    tag.h.next = next;
    tag.id = now->np + f->np++; /* (where drawn() puts it) */
    tag.first = 0;
    return &tag;
}

static void clear(Frame *f) {
    f->nv = f->nc = f->np = f->ncam = f->nborn = f->over = 0;
    memset(f->name, 0, sizeof(f->name));
}

/* `made`'s after `now`'s: a frame of two lists (the split screen) */
static void append(void) {
    int i, k, at;

    for (i = 0; i < made->nv; i++) {
        GROW(now->v, now->nv + i, now->room_v, Vertex);
        now->v[now->nv + i] = made->v[i];
        now->v[now->nv + i].call += now->nc;
    }
    for (i = 0; i < made->np; i++) {
        GROW(now->p, now->np + i, now->room_p, Corners);
        now->p[now->np + i] = made->p[i];
        for (k = 0; k < made->p[i].n; k++) {
            now->p[now->np + i].v[k] += now->nv;
        }
    }
    for (i = 0; i < made->nc; i++) {
        Call *c;

        GROW(now->c, now->nc + i, now->room_c, Call);
        c = &now->c[now->nc + i];
        *c = made->c[i];
        c->first += now->nv;
        c->camera += now->ncam;
        if (c->camera > 15) {
            c->camera = 15;
        }
    }
    for (i = 0; i < made->ncam && now->ncam + i < 16; i++) {
        now->cam[now->ncam + i] = made->cam[i];
    }
    for (i = 0; i < made->nborn && i < 256 && now->nborn + i < 256; i++) {
        now->born[now->nborn + i] = made->born[i];
    }
    now->nborn += made->nborn;
    now->np += made->np;
    now->nv += made->nv;
    now->ncam = now->ncam + made->ncam < 16 ? now->ncam + made->ncam : 16;
    k = now->nc;
    now->nc += made->nc;
    for (i = k; i < now->nc; i++) {
        const Call *c = &now->c[i];

        if (!c->still && find(now, c->object, c->in, c->nth, c->alt, now->cam[c->camera].node, &at) < 0 && at >= 0) {
            now->name[at] = i + 1;
        }
    }
    clear(made);
}

/* the list is drawn: the buffers are used again */
static void drawn(void) {
    if (now->nc == 0 && now->nborn == 0) {
        Frame *f = now;

        now = made;
        made = f;
    } else {
        now->over += made->nc == 0;
        append();
    }
    ngroups[0] = ngroups[1] = 0;
    alt_only = 0;
    object = NULL;
    cur = -1;
    stamp++;
    used = 0;
    if (host_precise_drawn) {
        host_precise_drawn();
    }
}

/* ---- the last frame's and this one's ---- */

static int invert(const float a[3][3], float out[3][3]) {
    float det;
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            int p = (i + 1) % 3, q = (i + 2) % 3, r = (j + 1) % 3, s = (j + 2) % 3;

            out[j][i] = a[p][r] * a[q][s] - a[p][s] * a[q][r];
        }
    }
    det = a[0][0] * out[0][0] + a[0][1] * out[1][0] + a[0][2] * out[2][0];
    if (fabsf(det) < 1e-6f) {
        return 0;
    }
    for (i = 0; i < 9; i++) {
        out[i / 3][i % 3] /= det;
    }
    return 1;
}

/* where v of c was, had it stood still */
static void stood(const Call *c, const Vertex *v, float out[3]) {
    int i;

    for (i = 0; i < 3; i++) {
        out[i] = c->turn[i][0] * v->x + c->turn[i][1] * v->y + c->turn[i][2] * v->z + c->move[i];
    }
}

/* the last frame's camera of the same record; 0 if there is none, or it was
   somewhere else: < 0 the reason */
static int camera_moves(int cam, float turn[3][3], float move[3]) {
    const Camera *c = &now->cam[cam], *o = NULL;
    float inverse[3][3], d[3], cosine, far;
    int i, j, k;

    for (i = 0; i < before->ncam; i++) {
        if (before->cam[i].node == c->node) {
            o = &before->cam[i];
        }
    }
    if (!o || !c->node || !invert(c->r, inverse)) {
        return -3;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (turn[i][j] = 0, k = 0; k < 3; k++) {
                turn[i][j] += o->r[i][k] * inverse[k][j];
            }
        }
        d[i] = c->at[i] - o->at[i];
    }
    for (i = 0; i < 3; i++) {
        move[i] = o->r[i][0] * d[0] + o->r[i][1] * d[1] + o->r[i][2] * d[2];
    }
    far = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (far > st.furthest) {
        st.furthest = far;
    }
    if (far > 0x600) { /* (three quarters of a cell of the ground, in a frame) */
        return -4;
    }
    cosine = (turn[0][0] + turn[1][1] + turn[2][2] - 1) / 2;
    if (cosine < 0.94f) { /* (20 degrees) */
        return -5;
    }
    return 1;
}

static int born(const void *obj) {
    const char *p = obj;
    int i;

    if (now->nborn > 256) {
        return 1;
    }
    for (i = 0; i < now->nborn; i++) {
        if (p >= now->born[i].from && p < now->born[i].to) {
            return 1;
        }
    }
    return 0;
}

#define SUDDEN 32 /* on the screen, of the PlayStation's pixels */

/* the call's of the last frame; 0: none it can have moved from */
static int pair_call(Call *c) {
    const Call *o;
    const Vertex *a, *b;
    float mid[3] = { 0, 0, 0 }, was[3] = { 0, 0, 0 }, at[3], d, far = 0, spread = 0;
    const void *node = now->cam[c->camera].node;
    int i, k;

    if (c->still) {
        return 0;
    }
    k = find(before, c->object, c->in, c->nth, c->alt, node, NULL);
    if (host_interp_break == 2) { /* (wrong pairs, on purpose: port/tools/interp_check.py) */
        for (i = 0; i < before->nc && (before->c[i].n != c->n || before->c[i].still || i == k); i++) {
        }
        k = i < before->nc ? i : -1;
    }
    if (k < 0 || before->c[k].n != c->n || before->c[k].still || (c->object && born(c->object))) {
        return 0;
    }
    if (!c->object && host_interp_break != 2) {
        /* (one of several from the same array, known by their order alone:
           as many as there were) */
        int first = find(now, NULL, c->in, 0, c->alt, node, NULL), last = find(before, NULL, c->in, 0, c->alt, node, NULL);

        if (first < 0 || last < 0 || now->c[first].uses != before->c[last].uses) {
            return 0;
        }
    }
    c->was = k;
    o = &before->c[k];
    a = &now->v[c->first];
    b = &before->v[o->first];
    for (i = 0; i < c->n; i++) {
        stood(c, &a[i], at);
        mid[0] += at[0];
        mid[1] += at[1];
        mid[2] += at[2];
        was[0] += b[i].x;
        was[1] += b[i].y;
        was[2] += b[i].z;
    }
    for (i = 0; i < 3; i++) {
        mid[i] /= (float) c->n;
        was[i] /= (float) c->n;
        far += (mid[i] - was[i]) * (mid[i] - was[i]);
    }
    for (i = 0; i < 3; i++) {
        const Camera *cam = &before->cam[o->camera];

        c->own[i] = cam->r[0][i] * (mid[0] - was[0]) + cam->r[1][i] * (mid[1] - was[1]) + cam->r[2][i] * (mid[2] - was[2]);
    }
    c->went = 1;
    if (host_interp_break == 2) {
        return 1;
    }
    /* its own way in a frame: what goes far in one went as far in the frame
       before too (a shot, from its second frame on).  What didn't was put
       there, or is another of the same name: a gun's streak or a sight on
       the next target */
    far = sqrtf(far);
    if (far > 0x400 + mid[2] / 8) {
        st.far++;
        return 0;
    }
    if (far * c->h > SUDDEN * mid[2]) {
        float change = 0;

        for (i = 0; i < 3; i++) {
            d = c->own[i] - (o->went ? o->own[i] : 0);
            change += d * d;
        }
        if (sqrtf(change) > far / 2) {
            st.sudden++;
            return 0;
        }
    }
    /* turned so far that a straight line isn't its corners' way (half a
       circle would draw it through its middle): moved as a whole */
    for (i = 0, d = 0; i < c->n; i++) {
        stood(c, &a[i], at);
        for (k = 0; k < 3; k++) {
            float p = at[k] - mid[k], q = b[i].x * (k == 0) + b[i].y * (k == 1) + b[i].z * (k == 2) - was[k];

            spread += p * p + q * q;
            d += (p - q) * (p - q);
        }
    }
    if (spread > 0 && d > spread * 0.5f) { /* (60 degrees) */
        st.spun++;
        for (i = 0; i < 3; i++) {
            c->move[i] += was[i] - mid[i];
        }
        return 0;
    }
    return 1;
}

static int pair(void) {
    static uint8_t *drew;
    static int room;
    int of[16], i, k, wanted = 0, lost = 0, three = 0;
    float turn[16][3][3], move[16][3];

    if (paired) {
        return paired;
    }
    paired = -1;
    st.frames++;
    if (now->np == 0) {
        st.cuts[1]++;
        return paired;
    }
    if (now->over) { /* (a screen of the menus, or "Loading in progress") */
        st.cuts[6]++;
        return paired;
    }
    if (!psxgl_tape_whole(gl)) {
        st.cuts[2]++;
        return paired;
    }
    if (before->nc == 0) {
        st.cuts[7]++;
        return paired;
    }
    if (now->nc > room) {
        room = now->room_c;
        drew = realloc(drew, (size_t) room);
        if (!drew) {
            port_fatal("out of memory\n");
        }
    }
    memset(drew, 0, (size_t) now->nc);
    for (i = 0; i < now->np; i++) {
        for (k = 0; k < now->p[i].n; k++) {
            drew[now->v[now->p[i].v[k]].call] = 1;
        }
    }
    for (i = 0; i < now->ncam; i++) {
        of[i] = 0;
    }
    for (i = 0; i < now->nc; i++) {
        Call *c = &now->c[i];

        if (!drew[i] && c->object) {
            continue;
        }
        if (!of[c->camera]) {
            of[c->camera] = camera_moves(c->camera, turn[c->camera], move[c->camera]);
        }
        if (of[c->camera] < 0) {
            if (drew[i] && host_interp_break != 1) {
                st.cuts[-of[c->camera]]++;
                return paired;
            }
            if (of[c->camera] == -3) {
                continue;
            }
        }
        memcpy(c->turn, turn[c->camera], sizeof(c->turn));
        memcpy(c->move, move[c->camera], sizeof(c->move));
        c->paired = pair_call(c);
        if (drew[i]) {
            three = 1;
            st.calls++;
            st.named += (unsigned long) c->paired;
            if (c->object && !c->still && c->n > 4) {
                wanted++;
                lost += find(before, c->object, c->in, c->nth, c->alt, now->cam[c->camera].node, NULL) < 0;
            }
        }
    }
    if (!three) {
        st.cuts[1]++;
        return paired;
    }
    st.wanted += (unsigned long) wanted;
    st.lost += (unsigned long) lost;
    if (wanted >= 8 && lost * 2 > wanted && host_interp_break != 1) {
        st.cuts[6]++;
        return paired;
    }
    st.whole++;
    return paired = 1;
}

/* ---- the picture ---- */

/* where v is at t: its place on the screen (to add to the game's own) and
   its depth; 0: behind the camera */
static int place(const Vertex *v, float t, int precise, float *dx, float *dy, float *z) {
    const Call *c = &now->c[v->call];
    float was[3], x, y, x1, y1, x0, y0, e0x, e0y, e1x, e1y;

    if (c->paired) {
        const Vertex *b = &before->v[before->c[c->was].first + (v - now->v - c->first)];

        was[0] = b->x;
        was[1] = b->y;
        was[2] = b->z;
    } else {
        stood(c, v, was);
    }
    if (!(v->z > 1) || !(was[2] > v->z / 4)) {
        return 0;
    }
    *z = was[2] + (v->z - was[2]) * t;
    x = c->ox + (was[0] + (v->x - was[0]) * t) * c->h / *z;
    y = c->oy + (was[1] + (v->y - was[1]) * t) * c->h / *z;
    x1 = c->ox + v->x * c->h / v->z;
    y1 = c->oy + v->y * c->h / v->z;
    if (precise) { /* (precise.c's half a pixel) */
        *dx = x - 0.5f - v->sx;
        *dy = y - 0.5f - v->sy;
        return 1;
    }
    /* the game cut both ends to whole pixels: from one's to the other's */
    x0 = c->ox + was[0] * c->h / was[2];
    y0 = c->oy + was[1] * c->h / was[2];
    e0x = floorf(x0) - x0;
    e0y = floorf(y0) - y0;
    e1x = (float) v->sx - x1;
    e1y = (float) v->sy - y1;
    if (fabsf(e1x) > 2 || fabsf(e1y) > 2) {
        return 0; /* (the GTE's clamps) */
    }
    *dx = x + e0x + (e1x - e0x) * t - v->sx;
    *dy = y + e0y + (e1y - e0y) * t - v->sy;
    return 1;
}

static int move(void *ctx, int id, int first, int n, const PsxGlPrecise *was, float dx[4], float dy[4], float w[4]) {
    const Corners *c = &now->p[id];
    float t = *(const float *) ctx, z, s;
    int precise = was && host_gl_no_wobble && psxgl_scale(gl) > 1;
    int i;

    for (i = 0; i < n; i++) {
        const Vertex *v = &now->v[c->v[i + first]];

        if (!place(v, t, precise && !(c->own >> (i + first) & 1), &dx[i], &dy[i], &z)) {
            return 0;
        }
        if (c->own >> (i + first) & 1) { /* (as far from it as its depth has it) */
            s = v->z / z - 1;
            dx[i] += (float) (c->x[i + first] - v->sx) * s;
            dy[i] += (float) (c->y[i + first] - v->sy) * s;
        }
        w[i] = 1.0f / z;
    }
    return 1;
}

/* --interp-stats: what would streak across the screen, primitive by
   primitive: one much larger where the picture's way starts than where it
   ends, and one whose model goes far (its own way, without the camera's)
   and didn't in the frame before: a wrong pair's does.  By the pairs, not
   the pictures, so it is every frame's */
static void look(void) {
    int i, k;

    for (i = 0; i < now->np; i++) {
        const Corners *c = &now->p[i];
        float x0[4], y0[4], w0, h0, w1, h1, dx, dy, z, way = 0;
        float lx[2] = { 1e9f, 1e9f }, hx[2] = { -1e9f, -1e9f }, ly[2] = { 1e9f, 1e9f }, hy[2] = { -1e9f, -1e9f };
        const Call *call = &now->c[now->v[c->v[0]].call];
        int seen = 0;

        for (k = 0; k < c->n; k++) {
            const Vertex *v = &now->v[c->v[k]];

            if (!place(v, 0, 0, &dx, &dy, &z)) {
                break;
            }
            x0[k] = c->x[k] + dx;
            y0[k] = c->y[k] + dy;
            lx[0] = fminf(lx[0], x0[k]), hx[0] = fmaxf(hx[0], x0[k]);
            ly[0] = fminf(ly[0], y0[k]), hy[0] = fmaxf(hy[0], y0[k]);
            lx[1] = fminf(lx[1], c->x[k]), hx[1] = fmaxf(hx[1], c->x[k]);
            ly[1] = fminf(ly[1], c->y[k]), hy[1] = fmaxf(hy[1], c->y[k]);
            seen |= c->x[k] >= 0 && c->x[k] < 320 && c->y[k] >= 0 && c->y[k] < 240;
        }
        if (k < c->n || !seen) {
            continue;
        }
        if (call->paired) {
            const Call *o = &before->c[call->was];
            float far = 0, change = 0, d;

            for (k = 0; k < 3; k++) {
                d = call->own[k] - (o->went ? o->own[k] : 0);
                change += d * d;
                far += call->own[k] * call->own[k];
            }
            if (change > far / 4) {
                way = sqrtf(far) * call->h / now->v[c->v[0]].z;
            }
        }
        st.looked++;
        w0 = hx[0] - lx[0], h0 = hy[0] - ly[0], w1 = hx[1] - lx[1], h1 = hy[1] - ly[1];
        if (fmaxf(w0, h0) > 2 * fmaxf(w1, h1) + 12) {
            if (st.stretched++ == 0) {
                st.first_stretched = port_vblanks;
            }
        }
        if (way > 40) {
            if (st.leapt++ == 0) {
                st.first_leapt = port_vblanks;
            }
        }
        if (host_interp_stats > 1 && (way > 40 || fmaxf(w0, h0) > 2 * fmaxf(w1, h1) + 12)) {
            fprintf(stderr, "frame %u: a primitive of %p's (%d vertices from %p, its call %d%s): %.0f x %.0f from %.0f x %.0f, its way %.0f, "
                    "depth %.0f\n", port_vblanks, call->object, call->n, call->in, call->nth, call->paired ? "" : ", stood still",
                    w1, h1, w0, h0, way, now->v[c->v[0]].z);
        }
    }
}

void port_interp_span(s32 blanks) {
    span = blanks < 1 ? 1 : blanks;
}

/* (the next one is drawn as soon as the last is shown.  Whether it is shown at the next blank says D_8009FA3C;
   else it is known to be only when the game has said how long it will be) */
int host_interp_ready(void) {
    int had = paired;

    if (!port_interp || asleep > 0 || (D_8009FA3C == 0 && span == 1) || pair() < 0) {
        return 0;
    }
    if (host_interp_stats && !had) {
        look();
    }
    return 1;
}

void host_interp_draw(double t) {
    float at = (float) t;

    st.pictures++;
    psxgl_between(gl, host_interp_break == 3 ? NULL : move, &at);
}

void host_interp_same(void) {
    psxgl_between(gl, NULL, NULL);
}

double host_interp_at(double t) {
    return span == 1 ? t : fmin((shown + t) / span, 1);
}

int host_interp_under_way(void) {
    return span > 1 && shown > 0 && host_interp_ready();
}

int host_interp_due(void) {
    return D_8009FA3C != 0 && host_interp_ready();
}

void host_interp_blank(void) {
    shown++;
}

void host_interp_flip(void) {
    Frame *f = before;

    if (!port_interp) {
        return;
    }
    asleep -= asleep > 0;
    span = 1;
    shown = 0;
    before = now;
    now = f;
    clear(f);
    paired = 0;
}

static void report(void) {
    int i;

    fprintf(stderr, "interpolation: %lu frames, %lu with pictures before them (%lu drawn)", st.frames, st.whole, st.pictures);
    for (i = 1; i < 8; i++) {
        if (st.cuts[i]) {
            fprintf(stderr, ", %lu %s", st.cuts[i], why[i]);
        }
    }
    fprintf(stderr, "; %lu calls drawn, %lu known from the frame before, %lu too far, %lu suddenly far, %lu turned too far; corners %lu, "
            "%lu round one, %lu primitives of none; models %lu, %lu new; the camera's furthest %.0f\n"
            "interp-stats: %lu primitives, %lu stretched (the first at %lu), %lu leapt (the first at %lu)\n",
            st.calls, st.named, st.far, st.sudden, st.spun, st.corners, st.own, st.none, st.wanted, st.lost, st.furthest,
            st.looked, st.stretched, st.first_stretched, st.leapt, st.first_leapt);
}

/* (in a vertical blank: the frames begun by then aren't known whole) */
void host_interp_on(int on) {
    if (!gl || on == port_interp) {
        return;
    }
    port_interp = on;
    psxgl_tape(gl, on ? tape : tape & PSXGL_TAPE_IDLE);
    clear(made);
    clear(now);
    clear(before);
    ngroups[0] = ngroups[1] = 0;
    object = NULL;
    once = alt_only = paired = used = 0;
    cur = -1;
    stamp++;
    span = 1;
    asleep = 3;
}

void host_interp_attach(PsxGl *g, int idle) {
    gl = g;
    if (!port_gtewatch_add(&watch)) {
        port_fatal("no room for another GTE watcher\n");
    }
    libgpu_port_set_prim_hint(hint);
    libgpu_port_set_after_otag(drawn);
    tape = PSXGL_TAPE_ON | (idle ? PSXGL_TAPE_IDLE : 0) | (host_interp_check ? PSXGL_TAPE_BASE : 0);
    psxgl_tape(gl, tape);
    port_interp = 1;
    if (host_interp_stats) {
        atexit(report);
    }
}

void host_interp_renderer(PsxGl *g) {
    int on = port_interp;

    if (!gl) {
        return;
    }
    gl = g;
    psxgl_tape(gl, tape & PSXGL_TAPE_IDLE);
    port_interp = 0; /* (what it knew is of the old one's tape) */
    host_interp_on(on);
}
#else
void host_interp_renderer(struct PsxGl *g) {}

void port_interp_object(const void *obj, s32 calls) {}

void port_interp_flat(void) {}

void port_interp_points(const void *in, s32 n, s32 still) {}

void port_interp_born(const void *block, s32 size) {}

void port_interp_span(s32 blanks) {}

void host_interp_on(int on) {}

int host_interp_ready(void) {
    return 0;
}

void host_interp_draw(double t) {}

void host_interp_same(void) {}

double host_interp_at(double t) {
    return t;
}

int host_interp_under_way(void) {
    return 0;
}

int host_interp_due(void) {
    return 0;
}

void host_interp_blank(void) {}
#endif
