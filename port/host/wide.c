/* MechaJudgeLA: the wide picture's view (--aspect; port/include/wide.h;
   docs/PORT.md, "Widescreen").

   What is kept while it is built is every variable of the game's
   (gen/game_vars.c), its heap up to the last block, the scratchpad, the GTE
   and rand()'s seed.  Its primitives are in buffers here, which the game's
   state doesn't have; they are sorted like the frame's own and drawn into
   the GL renderer's wide picture alone (gl_wide.c), never into VRAM. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "4214.h"
#include "psyq/libgpu.h"
#include "game_heap.h"
#include "game_vars.h"
#include "gte_macros.h"
#include "A874.h"
#include "host.h"
#include "libgpu_port.h"
#include "interp.h"
#include "wide.h"

s32 port_wide;
s32 port_full;

/* (the game's frame has 0x898 and 0x400 at most, eight times that without its
   memory limits: A874's func_8001B2C8) */
#define N34 LIMIT(0x4000, 0x10000)
#define N1C LIMIT(0x2000, 0x8000)
#define DEPTHS 0x4000
#define RANGES 64

/* the sanitizers' eyes off the heap's unused bytes, which are copied too */
#if defined(__has_attribute)
#if __has_attribute(no_sanitize)
#define RAW_COPY __attribute__((no_sanitize("address", "memory", "undefined"), noinline))
#endif
#endif
#ifndef RAW_COPY
#define RAW_COPY
#endif

static uint8_t *kept;
static size_t kept_room;
static size_t heap_bytes;
static UnkStruct_8009F9F0 *prims34;
static UnkStruct_8009FA90 *prims1C;
static OTTag *table;
static int count34, count1C; /* the wide view's, waiting for port_wide_draw() */
static int ready;
static int columns; /* of the view that waits */
static int full, narrow; /* it is --view's; its map and menu, 320 columns and no more */
static struct {
    unsigned long views, most34, most1C, pages;
    size_t bytes;
} st;

void port_wide_prims(const char *from[2], const char *to[2]) {
    from[0] = (const char *) prims34;
    to[0] = (const char *) (prims34 + (prims34 ? N34 : 0));
    from[1] = (const char *) prims1C;
    to[1] = (const char *) (prims1C + (prims1C ? N1C : 0));
}

/* the HUD's primitives, in the buffers they were made in */
typedef struct Range {
    const char *from, *to; /* to: NULL while it goes on */
} Range;
static Range hud[RANGES];
static int nhud;

static RAW_COPY void copy(uint8_t *to, const uint8_t *from, size_t n) {
#if defined(__SANITIZE_ADDRESS__)
    size_t i;

    for (i = 0; i + 8 <= n; i += 8) {
        *(volatile uint64_t *) (to + i) = *(const volatile uint64_t *) (from + i);
    }
    for (; i < n; i++) {
        *(volatile uint8_t *) (to + i) = *(const volatile uint8_t *) (from + i);
    }
#else
    memcpy(to, from, n);
#endif
}

/* everything of the game's into `kept` (back 0) or out of it (1); its size */
static size_t each(int back, int size_only) {
    const PortGameVar *const *t;
    const PortGameVar *v;
    size_t at = 0;
    PsxGte *gte = port_gte();
    void *pools;
    u32 pools_size;
    u32 seed;

#define PIECE(address, bytes)                                                 \
    do {                                                                      \
        size_t n = (bytes);                                                   \
        if (!size_only) {                                                     \
            if (back) {                                                       \
                copy((uint8_t *) (address), kept + at, n);                    \
            } else {                                                          \
                copy(kept + at, (const uint8_t *) (address), n);              \
            }                                                                 \
        }                                                                     \
        at += (n + 7) & ~(size_t) 7;                                          \
    } while (0)

    for (t = port_game_var_tables; *t; t++) {
        for (v = *t; v->addr; v++) {
            PIECE(v->addr, v->size);
        }
    }
    PIECE(port_heap_arena(), heap_bytes);
    pools = port_heap_pools(&pools_size);
    PIECE(pools, pools_size);
    PIECE(SCRATCHPAD, sizeof(port_scratchpad));
    PIECE(gte, sizeof(*gte));
    seed = port_rand_seed();
    PIECE(&seed, sizeof(seed));
    if (back) {
        srand(seed);
    }
#undef PIECE
    return at;
}

typedef struct Page {
    uint8_t *at;
    uint8_t was[PORT_WIDE_KEPT];
} Page;
static Page *pages; /* the heap's books' */
static int npages, pages_room;

void port_wide_keep(void *page) {
    int i;

    for (i = 0; i < npages; i++) {
        if (pages[i].at == page) {
            return;
        }
    }
    if (npages == pages_room) {
        pages_room = pages_room * 2 + 16;
        pages = realloc(pages, sizeof(*pages) * (size_t) pages_room);
        if (!pages) {
            port_fatal("out of memory\n");
        }
    }
    pages[npages].at = page;
    memcpy(pages[npages++].was, page, PORT_WIDE_KEPT);
}

void port_wide_report(void) {
    fprintf(stderr, "wide: %lu views, at most %lu and %lu primitives; %zu bytes kept for each, and %lu pages of the heap's books\n",
            st.views, st.most34, st.most1C, st.bytes, st.pages);
}

/* ---- --view-check: that nothing the view changed is left changed ----

   The variables of the whole program (the libraries' too, and the host's)
   as they are before a view, against what they are after it.  Those that
   may differ are view_check.py's to know (port/tools), which names them:
   here each is a distance from port_wide, once. */
#if defined(__linux__) && !defined(__SANITIZE_ADDRESS__)
extern char __data_start[], _end[];
static uint64_t *before;
static uint8_t *told;

static void check_begin(void) {
    size_t n = (size_t) (_end - __data_start);

    if (!before) {
        before = malloc(n);
        told = calloc(1, n / 8 + 1);
        if (!before || !told) {
            port_fatal("out of memory\n");
        }
    }
    copy((uint8_t *) before, (const uint8_t *) __data_start, n & ~(size_t) 7);
}

static void check_end(void) {
    const volatile uint64_t *now = (const volatile uint64_t *) (const void *) __data_start;
    size_t n = (size_t) (_end - __data_start) / 8, i;

    for (i = 0; i < n; i++) {
        if (now[i] != before[i] && !told[i]) {
            told[i] = 1;
            fprintf(stderr, "view-check: %ld\n", (long) ((const char *) &now[i] - (const char *) &port_wide));
        }
    }
}
#else
static void check_begin(void) {}
static void check_end(void) {}
#endif

static int begin(int off, int is_full);

s32 port_wide_begin(void) {
    int off = host_gl_wide_columns();

    return off > 0 && begin(off, 0);
}

s32 port_view_begin(s32 player, s32 wide) {
    if (host_view != player + 1 || !host_gl_view()) {
        return 0;
    }
    narrow = !wide;
    return begin(wide ? host_gl_wide_columns() : 0, 1);
}

static int begin(int off, int is_full) {
    UnkStruct_8009F9F0 *first34;
    UnkStruct_8009FA90 *first1C;
    int i, n34, n1C;
    size_t n;

    ready = 0;
    if (!prims34) {
        prims34 = malloc(sizeof(*prims34) * N34);
        prims1C = malloc(sizeof(*prims1C) * N1C);
        table = malloc(sizeof(*table) * (DEPTHS + 2));
        if (!prims34 || !prims1C || !table) {
            port_fatal("out of memory\n");
        }
        if (host_pace_stats || host_gl_check) {
            atexit(port_wide_report);
        }
    }
    if (host_view_check) {
        check_begin();
    }
    heap_bytes = port_heap_used();
    n = each(0, 1);
    if (n > kept_room) {
        kept_room = n + n / 4;
        kept = realloc(kept, kept_room);
        if (!kept) {
            port_fatal("out of memory\n");
        }
    }
    each(0, 0);
    st.bytes = n;
    st.views++;
    /* what the frame has already is in the wide view too */
    port_prims_first(&first34, &first1C);
    n34 = (int) (D_8009F9F0 - first34);
    n1C = (int) (D_8009FA90 - first1C);
    memcpy(prims34, first34, sizeof(*prims34) * (size_t) n34);
    memcpy(prims1C, first1C, sizeof(*prims1C) * (size_t) n1C);
    for (i = 0; i < nhud; i++) {
        /* (closed ranges, as nothing is being drawn now) */
        if (hud[i].from >= (char *) first34 && hud[i].to <= (char *) D_8009F9F0) {
            hud[i].from += (char *) prims34 - (char *) first34;
            hud[i].to += (char *) prims34 - (char *) first34;
        } else if (hud[i].from >= (char *) first1C && hud[i].to <= (char *) D_8009FA90) {
            hud[i].from += (char *) prims1C - (char *) first1C;
            hud[i].to += (char *) prims1C - (char *) first1C;
        }
    }
    D_8009F9F0 = prims34 + n34;
    D_8009FA90 = prims1C + n1C;
    D_8009FA28 = prims34 + N34 - 1;
    D_8009F9C0 = prims1C + N1C - 1;
    port_wide = columns = off;
    port_full = full = is_full;
    port_spu_deaf = 1; /* (the menu's sounds: the game's own call of it makes them) */
    return 1;
}

void port_wide_end(void) {
    port_wide_hud(0);
    count34 = (int) (D_8009F9F0 - prims34);
    count1C = (int) (D_8009FA90 - prims1C);
    if ((unsigned long) count34 > st.most34) {
        st.most34 = (unsigned long) count34;
    }
    if ((unsigned long) count1C > st.most1C) {
        st.most1C = (unsigned long) count1C;
    }
    each(1, 0);
    if ((unsigned long) npages > st.pages) {
        st.pages = (unsigned long) npages;
    }
    while (npages > 0) {
        npages--;
        memcpy(pages[npages].at, pages[npages].was, PORT_WIDE_KEPT);
    }
    port_wide = port_full = 0;
    port_spu_deaf = 0;
    if (host_view_check) {
        check_end();
    }
    ready = 1;
}

void port_wide_hud(s32 on) {
    static int open;

    if (on == open) {
        return;
    }
    open = on;
    if (on) {
        if (nhud + 2 > RANGES) {
            open = 0;
            return;
        }
        hud[nhud].from = (const char *) D_8009F9F0;
        hud[nhud + 1].from = (const char *) D_8009FA90;
        hud[nhud].to = hud[nhud + 1].to = NULL;
        nhud += 2;
    } else {
        hud[nhud - 2].to = (const char *) D_8009F9F0;
        hud[nhud - 1].to = (const char *) D_8009FA90;
    }
}

static int is_hud(const void *prim) {
    const char *p = prim;
    int i;

    for (i = 0; i < nhud; i++) {
        if (p >= hud[i].from && p < hud[i].to) {
            return 1;
        }
    }
    return 0;
}

/* a primitive's corners' x (its words after the tag, as the GPU has them) */
static int corners(void *prim, s16 *x[4]) {
    u32 *w = (u32 *) ((char *) prim + sizeof(OTTag));
    int code = getcode((P_TAG *) prim), n = 0, i, at = 1;

    if (getlen((P_TAG *) prim) == 0) {
        return 0;
    }
    switch (code >> 5) {
        case 1:
            n = code & 8 ? 4 : 3;
            for (i = 0; i < n; i++) {
                x[i] = (s16 *) &w[at];
                at += 1 + ((code >> 2) & 1) + ((code >> 4) & 1);
            }
            break;
        case 2:
            if (!(code & 8)) { /* (a line of one piece) */
                n = 2;
                x[0] = (s16 *) &w[1];
                x[1] = (s16 *) &w[code & 0x10 ? 3 : 2];
            }
            break;
        case 3:
            n = 1;
            x[0] = (s16 *) &w[1];
            break;
    }
    return n;
}

/* The HUD to the edges; what covers the 320 columns (a flash, a fade)
   covers the picture. */
static void place(void *prim) {
    s16 *x[4];
    int n = corners(prim, x), i, sum = 0;

    if (n == 0) {
        return;
    }
    if (is_hud(prim)) {
        for (i = 0; i < n; i++) {
            sum += *x[i];
        }
        for (i = 0; i < n; i++) {
            *x[i] = (s16) (*x[i] + (sum < 160 * n ? -columns : columns));
        }
    } else if (n == 1 && (getcode((P_TAG *) prim) & 0x7C) == 0x60 && *x[0] <= 0) {
        TILE *t = prim;

        if (t->x0 + t->w >= 320) {
            t->w = (s16) (t->w + 2 * columns);
            t->x0 = (s16) (t->x0 - columns);
        }
    }
}

static void put(void *prim, s32 lo, s32 shift) {
    s32 d = (s32) ((uintptr_t) getaddr((P_TAG *) prim) & 0xFFFFFF);

    if (d != 0) {
        d = d < lo ? 1 : ((d - lo) >> shift) + 1;
        if (d > DEPTHS) {
            d = DEPTHS;
        }
    }
    place(prim);
    addPrim(&table[d], prim);
}

/* the depths of a view that isn't the frame's own: lo and shift found as
   A874's func_8001B4A8 does */
static void depths(s32 *lo, s32 *shift) {
    s32 hi = -0x400000, d, n = port_prims_depths();
    int i;

    *lo = 0x400000;
    for (i = 0; i < count34 + count1C; i++) {
        P_TAG *p = i < count34 ? (P_TAG *) &prims34[i] : (P_TAG *) &prims1C[i - count34];

        d = (s32) ((uintptr_t) getaddr(p) & 0xFFFFFF);
        if (d != 0) {
            hi = d > hi ? d : hi;
            *lo = d < *lo ? d : *lo;
        }
    }
    n = (n + hi - 1 - *lo) / n;
    *shift = 1;
    if (n > 0) {
        for (*shift = 0; n >> *shift; ++*shift) {
        }
    }
}

/* the whole screen, whatever half the last list drew into */
static void screen(void) {
    static DR_AREA area;
    static DR_OFFSET offset;
    RECT rect;
    u16 ofs[2];

    rect.x = ofs[0] = 0;
    rect.y = ofs[1] = func_8001C034() ? 0x100 : 0;
    rect.w = 320;
    rect.h = VERSION_US ? 240 : 256;
    SetDrawOffset(&offset, ofs);
    addPrim(&table[DEPTHS], &offset);
    SetDrawArea(&area, &rect);
    addPrim(&table[DEPTHS], &area);
}

void port_wide_draw(s32 lo, s32 shift, s32 split) {
    int i;

    if (split && host_view != 0 && host_gl_view()) {
        host_gl_wide_own(); /* (this half isn't shown) */
    }
    if (ready) {
        if (full) {
            depths(&lo, &shift);
        }
        table[0].len = 0;
        table[0].addr = NULL;
        for (i = 1; i <= DEPTHS; i++) {
            table[i].len = 0;
            table[i].addr = &table[i - 1];
        }
        for (i = count1C - 1; i >= 0; i--) {
            put(&prims1C[i], lo, shift);
        }
        for (i = count34 - 1; i >= 0; i--) {
            put(&prims34[i], lo, shift);
        }
        if (full) {
            screen();
        }
        host_gl_wide_draw(&table[DEPTHS], full && narrow);
    }
    ready = narrow = 0;
    nhud = 0;
}
