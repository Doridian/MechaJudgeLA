/* MechaJudgeLA: the game's memory (port/include/game_heap.h).

   Two halves: the PlayStation's books, which are its own allocator, 4214's
   (func_80017BA0 to func_800181D4, and the pools func_800194DC makes) and
   Psy-Q's malloc3, run on the words they would keep in main RAM, with the
   PlayStation's addresses; and an arena, where the blocks are.  A block's
   header has its address in the books.

   With port_more_memory the books are those of a PlayStation with more of
   it: the same code, with 128 MB of RAM, 64 of them the game's heap, and
   MORE_POOLS times as many blocks in the pools. */
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "4214.h"
#include "CA7C.h"
#include "game_heap.h"
#include "interp.h"
#include "port.h"
#include "wide.h"

#ifndef __has_feature
#define __has_feature(x) 0
#endif
#if defined(__SANITIZE_ADDRESS__) || __has_feature(address_sanitizer)
#define HEAP_ASAN 1
/* (the compiler's sanitizer/ headers aren't always installed) */
void __asan_poison_memory_region(void const volatile *addr, size_t size);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);
#elif __has_feature(memory_sanitizer)
#define HEAP_MSAN 1
void __msan_allocated_memory(const volatile void *addr, size_t size);
void __msan_unpoison(const volatile void *addr, size_t size);
#endif

/* ==== the PlayStation's books ==== */

#define RAM_SIZE (port_more_memory ? 0x8000000u : 0x200000u)
static u32 *ram;
#define WORD(address) (*word(address))

/* (a view beside the game's, wide or --view's, gives back what it reaches of
   the books: all of them are too much to copy for each frame) */
static u32 *word(u32 address) {
    u32 at = (address & (RAM_SIZE - 1)) / 4;

    if (port_wide != 0 || port_full != 0) {
        port_wide_keep(&ram[at & ~(PORT_WIDE_KEPT / 4 - 1)]);
    }
    return &ram[at];
}

/* ---- malloc3: a free list in the order of the addresses, a ring; a
   block's header, its next and its size in 8 bytes, is before it ---- */
#define HEAD_NEXT(block) WORD(block)
#define HEAD_SIZE(block) WORD((block) + 4)

/* Where the heap starts, the end of .bss (libsn's __SN_ENTRY_POINT); it
   goes on to 0x4000 (_stacksize) before the end of RAM, less 8. */
#if VERSION_US
#define HEAP_START 0x800AB6D8u
#elif VERSION_EU
#define HEAP_START 0x800AC4F8u
#else
#define HEAP_START 0x800ABA18u
#endif
#define HEAP_END (port_more_memory ? 0x87FFFFF8u : 0x801FBFF8u)
/* the game's part of it (func_80017BE8), or less if that isn't free */
#define GAME_HEAP (port_more_memory ? 0x4000000 : 0x15A000)
/* the table of its ranges, which nothing checks (0x204 words there) */
#define RANGES (port_more_memory ? 0x10000 : 0x204)

static u32 free_list; /* 0: not set up */

static void psx_heap_init(void) {
    u32 size = (HEAP_END - HEAP_START) / 8 * 8;
    u32 last = HEAP_START + size - 8;

    ram = calloc(1, RAM_SIZE);
    if (ram == NULL) {
        port_fatal("no memory\n");
    }
    HEAD_NEXT(last) = HEAP_START;
    HEAD_SIZE(last) = 0;
    HEAD_NEXT(HEAP_START) = last;
    HEAD_SIZE(HEAP_START) = size / 8 - 1;
    free_list = HEAP_START;
}

static u32 psx_malloc3(u32 size) {
    u32 units = (size + 7) / 8 + 1;
    u32 prev, block;

    if (free_list == 0) {
        psx_heap_init();
    }
    if (size == 0) {
        return 0;
    }
    prev = free_list;
    for (block = HEAD_NEXT(prev);; prev = block, block = HEAD_NEXT(block)) {
        if ((s32) HEAD_SIZE(block) >= (s32) units) {
            if (HEAD_SIZE(block) == units) {
                HEAD_NEXT(prev) = HEAD_NEXT(block);
            } else {
                HEAD_SIZE(block) -= units;
                block += HEAD_SIZE(block) * 8;
                HEAD_SIZE(block) = units;
            }
            free_list = prev;
            return block + 8;
        }
        if (block == free_list) {
            return 0;
        }
    }
}

static void psx_free3(u32 address) {
    u32 block = address - 8;
    u32 at;

    for (at = free_list; !(at < block && block < HEAD_NEXT(at)); at = HEAD_NEXT(at)) {
        if (at >= HEAD_NEXT(at) && (at < block || block < HEAD_NEXT(at))) {
            break;
        }
    }
    if (block + HEAD_SIZE(block) * 8 == HEAD_NEXT(at) && HEAD_SIZE(HEAD_NEXT(at)) != 0) {
        HEAD_SIZE(block) += HEAD_SIZE(HEAD_NEXT(at));
        HEAD_NEXT(block) = HEAD_NEXT(HEAD_NEXT(at));
    } else {
        HEAD_NEXT(block) = HEAD_NEXT(at);
    }
    if (at + HEAD_SIZE(at) * 8 == block) {
        HEAD_SIZE(at) += HEAD_SIZE(block);
        HEAD_NEXT(at) = HEAD_NEXT(block);
    } else {
        HEAD_NEXT(at) = block;
    }
    free_list = at;
}

/* CA7C's func_8001E240 and func_8001E2C0 */
static u32 psx_malloc(s32 size) {
    u32 block;

    if (size == 0) {
        return 0;
    }
    block = psx_malloc3(size + 4);
    D_80010028 += size + 4;
    D_8001002C = D_80010028 >= D_8001002C ? D_80010028 : D_8001002C;
    if (block == 0) {
        return 0;
    }
    WORD(block) = size;
    return block + 4;
}

static void psx_mfree(u32 block) {
    if (block != 0) {
        D_80010028 -= WORD(block - 4) + 4;
        psx_free3(block - 4);
    }
}

/* ---- 4214's allocator; its variables, and a pool's fields as there ---- */
static u32 heap;   /* D_8009FA9C */
static s32 heap_size; /* D_8009F9E8 */
static u32 ranges; /* D_8009F590 */
static s32 count;  /* D_8009F594 */
static s32 last;   /* D_8009F598 */
static u32 pools[3]; /* D_8009FA4C, D_8009FAAC, D_8009F9D0: smallest first */
#define RANGE(i) WORD(ranges + (i) * 4)
#define POOL_SIZE(pool) WORD(pool)
#define POOL_END(pool) WORD((pool) + 4)
#define POOL_LEFT(pool) WORD((pool) + 0xC)
#define POOL_FREE(pool) WORD((pool) + 0x10)
#define POOL_BYTES 0x14

static u32 psx_alloc(s32 size, s32 kind);

static u32 psx_pool(s32 n, s32 size, s32 kind) {
    s32 total;
    u32 pool, block, prev;

    size = (size + 3) & ~3;
    total = n * size + POOL_BYTES;
    pool = psx_alloc(total, kind);
    if (pool != 0) {
        prev = 0;
        block = pool + POOL_BYTES;
        POOL_LEFT(pool) = n;
        POOL_SIZE(pool) = size;
        POOL_END(pool) = pool + total;
        while (n-- > 0) {
            WORD(block) = prev;
            prev = block;
            block += size;
        }
        POOL_FREE(pool) = prev;
    }
    return pool;
}

/* A range that has room, from the last one used on (func_80017D5C), or
   from the one before it back (func_80017E0C); -1 for none. */
static s32 range_after(s32 size) {
    s32 i;

    for (i = last; i < count; i += 2) {
        if ((s32) (RANGE(i + 1) - RANGE(i)) >= size) {
            return i;
        }
    }
    for (i = 1; i < last; i += 2) {
        if ((s32) (RANGE(i + 1) - RANGE(i)) >= size) {
            return i;
        }
    }
    return -1;
}

static s32 range_before(s32 size) {
    s32 i;

    for (i = last - 2; i > 0; i -= 2) {
        if ((s32) (RANGE(i + 1) - RANGE(i)) >= size) {
            return i;
        }
    }
    for (i = count - 2; i >= last; i -= 2) {
        if ((s32) (RANGE(i + 1) - RANGE(i)) >= size) {
            return i;
        }
    }
    return -1;
}

/* n of the table's words, from its from'th to its to'th */
static void move_ranges(s32 to, s32 from, s32 n) {
    s32 i;

    if (to < from) {
        for (i = 0; i < n; i++) {
            RANGE(to + i) = RANGE(from + i);
        }
    } else {
        for (i = n - 1; i >= 0; i--) {
            RANGE(to + i) = RANGE(from + i);
        }
    }
}

/* func_80017EBC */
static u32 psx_alloc(s32 size, s32 kind) {
    s32 retry = 1;
    s32 i;
    u32 block;

    if (size == 0) {
        return 0;
    }
    for (;;) {
        switch (kind) {
            case 0:
                block = psx_malloc(size);
                if (block != 0 || !retry) {
                    return block;
                }
                kind = 2;
                retry = 0;
                continue;
            case 2:
                size = (size + 7) & ~3;
                i = range_after(size);
                if (i < 0) {
                    break;
                }
                block = RANGE(i);
                last = i;
                WORD(block) = size;
                if ((RANGE(i) += size) == RANGE(i + 1) && count >= 4) {
                    move_ranges(i, i + 2, count - i - 1);
                    count -= 2;
                }
                return block + 4;
            case 1:
                size = (size + 7) & ~3;
                i = range_before(size);
                if (i < 0) {
                    break;
                }
                block = RANGE(i + 1) -= size;
                WORD(block) = size;
                if (RANGE(i) == RANGE(i + 1) && count >= 4) {
                    move_ranges(i, i + 2, count - i - 1);
                    count -= 2;
                    if (last >= i + 2) {
                        last -= 2;
                    }
                }
                return block + 4;
            case 3:
                for (i = 0; i < 3; i++) {
                    /* (the largest is taken whatever the size) */
                    if ((i == 2 || (s32) POOL_SIZE(pools[i]) >= size) && (s32) POOL_LEFT(pools[i]) > 0) {
                        block = POOL_FREE(pools[i]);
                        if (block != 0) {
                            POOL_FREE(pools[i]) = WORD(block);
                            POOL_LEFT(pools[i])--;
                        }
                        return block;
                    }
                }
                kind = 1;
                continue;
            default:
                return 0;
        }
        /* no range has room */
        size -= 4;
        kind = 0;
        retry = 0;
    }
}

/* func_8001814C: the last bound that isn't after the address */
static s32 find_range(u32 address) {
    s32 hi = count - 1;
    s32 lo = 0;
    s32 mid;

    while (hi - lo >= 2) {
        mid = (lo + hi) / 2;
        if (address < RANGE(mid)) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    return address >= RANGE(hi) ? hi : lo;
}

/* func_800181D4 */
static void psx_free(u32 block) {
    static const u8 order[3] = { 0, 2, 1 };
    u32 start, end, old;
    s32 i;

    for (i = 0; i < 3; i++) {
        u32 pool = pools[order[i]];

        if (block >= pool && block < POOL_END(pool)) {
            WORD(block) = POOL_FREE(pool);
            POOL_FREE(pool) = block;
            POOL_LEFT(pool)++;
            return;
        }
    }
    if (block < RANGE(0) || block >= RANGE(count)) {
        psx_mfree(block);
        return;
    }
    start = block - 4;
    i = find_range(start);
    end = start + WORD(start);
    if (start == RANGE(i)) {
        if (end == RANGE(i + 1)) {
            if (i == 0) {
                RANGE(1) = start;
            } else if (i == count - 1) {
                RANGE(i) = end;
            } else {
                move_ranges(i, i + 2, count - i - 1);
                count -= 2;
                if (last >= i) {
                    last -= 2;
                }
            }
        } else if (i > 0) {
            RANGE(i) = end;
        } else {
            move_ranges(3, 1, count);
            RANGE(1) = start;
            RANGE(2) = end;
            count += 2;
            last += 2;
        }
    } else if (end == RANGE(i + 1)) {
        if (i + 1 < count) {
            RANGE(i + 1) = start;
        } else {
            old = RANGE(count);
            RANGE(count) = start;
            RANGE(count + 1) = end;
            count += 2;
            RANGE(count) = old;
        }
    } else {
        move_ranges(i + 3, i + 1, count - i);
        count += 2;
        if (i < last) {
            last += 2;
        }
        RANGE(i + 1) = start;
        RANGE(i + 2) = end;
    }
}

/* ==== the host's blocks ==== */

/* An arena, so that a block's contents and place are the same on every run.
   First fit, blocks a multiple of 16 bytes with a header of 16. */
#define ARENA_BYTES ((port_more_memory ? 256u : 32u) * 1024 * 1024)
/* Raw data (a file's) may be read a little past its end, as the original
   does (78EC8's func_80089BBC, a script's last word), and that is zeros. */
#define SLACK 0x40
#if defined(HEAP_ASAN)
#define GUARD 16 /* bytes no one may use after each block */
#else
#define GUARD 0
#endif

typedef struct HostBlock {
    u32 room; /* the header's bytes included */
    s32 used;
    s32 size; /* what was asked for */
    u32 psx;  /* where the books have it, or 0 */
} HostBlock;

static u8 *arena;
static u32 arena_first; /* no free block before it */

#define BLOCK(at) ((HostBlock *) &arena[at])
#define HEADER(block) ((HostBlock *) (block) - 1)

static void *host_alloc(s32 size, s32 slack, u32 psx) {
    u32 need = ((size + slack + GUARD + 15) & ~15u) + sizeof(HostBlock);
    u32 at;

    if (arena == NULL) {
        arena = calloc(1, ARENA_BYTES); /* (aligned to 16: 64-bit hosts' are) */
        if (arena == NULL) {
            port_fatal("no memory\n");
        }
        BLOCK(0)->room = ARENA_BYTES;
    }
    for (at = arena_first; at < ARENA_BYTES; at += BLOCK(at)->room) {
        HostBlock *b = BLOCK(at);

        if (b->used) {
            continue;
        }
        /* the free blocks after a free one are part of it */
        while (at + b->room < ARENA_BYTES && !BLOCK(at + b->room)->used) {
            b->room += BLOCK(at + b->room)->room;
        }
        if (b->room >= need) {
            if (b->room > need) {
                HostBlock *rest = BLOCK(at + need);

#ifdef HEAP_ASAN
                __asan_unpoison_memory_region(rest, sizeof(*rest));
#endif
                rest->room = b->room - need;
                rest->used = 0;
                b->room = need;
            }
            if (at == arena_first) {
                arena_first += need;
            }
            b->used = 1;
            b->size = size;
            b->psx = psx;
#if defined(HEAP_ASAN)
            __asan_unpoison_memory_region(b + 1, need - sizeof(*b));
#endif
            /* (what is after its end too: else half of an old pointer may
               stay there, another one in each run, for --memory-log to find) */
            memset(b + 1, 0, need - sizeof(*b));
#if defined(HEAP_ASAN)
            __asan_poison_memory_region((u8 *) (b + 1) + size + slack, need - sizeof(*b) - size - slack);
#endif
#if defined(HEAP_MSAN)
            if (psx != 0) { /* (the port's own are zeros by contract) */
                __msan_allocated_memory(b + 1, size);
            }
#endif
            return b + 1;
        }
    }
    port_fatal("the port's memory is full: no %d bytes left\n", (int) size);
    return NULL;
}

static void host_free(HostBlock *b) {
    b->used = 0;
    if (b->room == 0) { /* a slot */
        return;
    }
#if defined(HEAP_ASAN)
    __asan_poison_memory_region(b + 1, b->room - sizeof(*b));
#elif defined(HEAP_MSAN)
    __msan_allocated_memory(b + 1, b->room - sizeof(*b));
#endif
    if ((u32) ((u8 *) b - arena) < arena_first) {
        arena_first = (u32) ((u8 *) b - arena);
    }
}

/* The actors' pools' blocks, one for each of the PlayStation's: the game
   goes on reading an actor that went (to find out, by its unk8, or for where
   it was: 3F8F0's func_8004F330), and finds there what the PlayStation has,
   its last state until the block is given out again, then the next actor. */
#define SLOTS (0x82 + 0x64 + 0x145)
#define POOL_TIMES (port_more_memory ? MORE_POOLS : 1)
#define SLOT_ROOM(psx) (((psx) * 2 + 0x40 + 15) & ~15) /* (pointers take twice as much) */
static u32 slots[3];     /* where in slot_room each pool's start */
static u32 slot_size[3]; /* their size there */
static u8 *slot_room;
#define SLOT_BYTES (SLOTS * POOL_TIMES * (SLOT_ROOM(0x168) + sizeof(HostBlock)))

static void slots_reset(void) {
    u32 at = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        slots[i] = at;
        slot_size[i] = POOL_SIZE(pools[i]);
        at += POOL_LEFT(pools[i]) * (SLOT_ROOM(slot_size[i]) + sizeof(HostBlock));
    }
    if (at > SLOT_BYTES) {
        port_fatal("the actors' pools are larger than the port's\n");
    }
    if (slot_room == NULL && (slot_room = malloc(SLOT_BYTES)) == NULL) {
        port_fatal("no memory\n");
    }
#ifdef HEAP_ASAN
    __asan_unpoison_memory_region(slot_room, SLOT_BYTES);
#endif
    memset(slot_room, 0, SLOT_BYTES);
}

/* The block for one of the pools', or NULL if it isn't of them. */
static void *slot_alloc(s32 size, u32 psx) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (psx >= pools[i] + POOL_BYTES && psx < POOL_END(pools[i])) {
            s32 room = SLOT_ROOM(slot_size[i]);
            HostBlock *b = (HostBlock *) &slot_room[slots[i] + (psx - pools[i] - POOL_BYTES) / slot_size[i] * (room + sizeof(HostBlock))];

            if (size > room) {
                port_fatal("an actor of %d bytes, in a block of %d\n", (int) size, (int) room);
            }
            b->room = 0; /* (not of the arena) */
            b->used = 1;
            b->size = size;
            b->psx = psx;
#ifdef HEAP_ASAN
            __asan_unpoison_memory_region(b + 1, room);
#endif
            memset(b + 1, 0, room); /* (its end too, as in host_alloc()) */
#ifdef HEAP_ASAN
            __asan_poison_memory_region((u8 *) (b + 1) + size, room - size);
#endif
#ifdef HEAP_MSAN
            __msan_allocated_memory(b + 1, size);
#endif
            return b + 1;
        }
    }
    return NULL;
}

/* What was in the game's heap goes with it (the port's own blocks too,
   which belong to its). */
static void host_reset(void) {
    u32 at;

    for (at = 0; arena != NULL && at < ARENA_BYTES && BLOCK(at)->room != 0; at += BLOCK(at)->room) {
        HostBlock *b = BLOCK(at);

        if (b->used && (b->psx == 0 || (b->psx >= heap && b->psx < heap + heap_size))) {
            host_free(b);
        }
    }
}

void port_heap_keep(void *block, s32 size) {
#if defined(HEAP_ASAN)
    __asan_unpoison_memory_region(block, size);
#elif defined(HEAP_MSAN)
    __msan_unpoison(block, size);
#else
    (void) block;
    (void) size;
#endif
}

void *port_heap_arena(void) {
    return arena;
}

void *port_heap_pools(u32 *size) {
    *size = slot_room != NULL ? SLOT_BYTES : 0;
    return slot_room;
}

/* (up to the last block's end, and the header of the free one after it) */
u32 port_heap_used(void) {
    u32 at, used = 0;

    for (at = 0; at < ARENA_BYTES && BLOCK(at)->room != 0; at += BLOCK(at)->room) {
        if (BLOCK(at)->used) {
            used = at + BLOCK(at)->room;
        }
    }
    used += sizeof(HostBlock);
    return used < ARENA_BYTES ? used : ARENA_BYTES;
}

/* ==== the game's functions ==== */

/* every block given out and taken back, in order (a view beside the game's
   gives it back too: it is one of the game's variables, port/host/wide.c) */
static u32 history;

static void remember(u32 what) {
    history = (history ^ what) * 0x01000193u + 1;
}

u32 port_heap_history(void) {
    return history;
}

static void *born(void *block, s32 size) {
    if (port_interp && block != NULL) {
        port_interp_born(block, size);
    }
    return block;
}

void *port_alloc(s32 host, s32 psx, s32 kind) {
    u32 address = 0;

    if (psx != 0) {
        void *slot;

        address = psx_alloc(psx, kind);
        remember(address);
        if (address == 0) {
            return NULL;
        }
        if (kind == 3 && (slot = slot_alloc(host, address)) != NULL) {
            return born(slot, host);
        }
    }
    return born(host_alloc(host, 0, address), host);
}

void *port_alloc_sizes(s32 sizes, s32 kind) {
    return port_alloc(PORT_SIZES_HOST(sizes), sizes >> 16, kind);
}

void *func_80017EBC(s32 size, s32 kind) {
    return port_alloc(size + (kind == 3 ? 0 : SLACK), size, kind);
}

void func_800181D4(void *block) {
    if (block != NULL) {
        HostBlock *b = HEADER(block);

        if (b->psx != 0) {
            remember(b->psx);
            psx_free(b->psx);
        }
        host_free(b);
    }
}

s32 func_80018460(s32 *block) {
    return HEADER(block)->size;
}

u32 port_heap_address(const void *block) {
    return HEADER(block)->psx;
}

s32 func_80017B88(void) {
    return !port_more_memory && count >= 0x182;
}

void func_80017BA0(void) {
    host_reset();
    psx_mfree(heap);
    psx_mfree(ranges);
    heap = 0;
    ranges = 0;
}

void func_80017BE8(void) {
    ranges = psx_malloc(RANGES * 4);
    heap_size = GAME_HEAP;
    while ((heap = psx_malloc(heap_size)) == 0) {
        heap_size -= 0x1000;
    }
}

void func_80017C68(s32 size0, s32 count0, s32 size1, s32 count1, s32 size2, s32 count2) {
    host_reset();
    count = 3;
    last = 1;
    RANGE(0) = heap;
    RANGE(1) = heap;
    RANGE(2) = heap + heap_size;
    RANGE(3) = heap + heap_size;
    pools[2] = psx_pool(count0 * POOL_TIMES, size0, 2);
    pools[0] = psx_pool(count2 * POOL_TIMES, size2, 2);
    pools[1] = psx_pool(count1 * POOL_TIMES, size1, 2);
    slots_reset();
}

/* (the pools into themselves, as there: nothing is allocated before the next
   func_80017C68) */
void func_80017D20(void) {
    psx_free(pools[0]);
    psx_free(pools[1]);
    psx_free(pools[2]);
}

#define POOL_HEADER ((s32) (sizeof(UnkStruct_800194DC) + 15) & ~15)

UnkStruct_800194DC *port_pool(s32 n, s32 host, s32 psx, s32 kind) {
    UnkStruct_800194DC *pool;
    void **block;
    void *prev;

    n *= POOL_TIMES;
    host = (host + 15) & ~15;
    pool = port_alloc(n * host + POOL_HEADER, n * ((psx + 3) & ~3) + POOL_BYTES, kind);
    if (pool != NULL) {
        prev = NULL;
        block = (void **) ((u8 *) pool + POOL_HEADER);
        pool->unk8 = n;
        pool->unkC = n;
        pool->unk0 = host;
        pool->unk4 = (u8 *) block + n * host;
        while (n-- > 0) {
            *block = prev;
            prev = block;
            block = (void **) ((u8 *) prev + host);
        }
        pool->unk10 = prev;
    }
    return pool;
}

void func_80019584(UnkStruct_800194DC *pool) {
    func_800181D4(pool);
}

void *func_800195A4(UnkStruct_800194DC *pool) {
    void **block = pool->unk10;

    if (block != NULL) {
        pool->unk10 = *block;
        pool->unkC--;
    }
    return born(block, pool->unk0);
}

void func_800195D0(UnkStruct_800194DC *pool, void *block) {
    *(void **) block = pool->unk10;
    pool->unk10 = block;
    pool->unkC++;
}

void *port_malloc(s32 host, s32 psx) {
    u32 address = psx_malloc(psx);

    remember(address);
    return address != 0 ? host_alloc(host, SLACK, address) : NULL;
}

void *func_8001E240(s32 size, s32 arg1) {
    (void) arg1;
    return port_malloc(size, size);
}

void func_8001E2C0(void *block) {
    if (block != NULL) {
        remember(HEADER(block)->psx);
        psx_mfree(HEADER(block)->psx);
        host_free(HEADER(block));
    }
}

/* A block's size, -1 for none. */
s32 func_8001E304(void *block) {
    return block != NULL ? HEADER(block)->size : -1;
}
