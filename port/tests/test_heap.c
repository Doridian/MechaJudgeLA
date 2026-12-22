/* MechaJudgeLA: the game's memory (standins/game_heap.c), with the
   PlayStation's limits and without them (port_more_memory): what a crowd
   gets, and that a second run gets the same. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "4214.h"
#include "CA7C.h"
#include "game_heap.h"
#include "port.h"

int port_more_memory;
s32 D_80010028, D_8001002C; /* (CA7C's) */
s32 port_wide, port_full; /* (0: no view beside the game's here) */
void port_wide_keep(void *page) { (void) page; }
/* (0: no pictures between the frames here) */
s32 port_interp;
void port_interp_born(const void *block, s32 size) { (void) block, (void) size; }

void port_fatal(const char *fmt, ...) {
    va_list ap;

    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    exit(1);
}

static int failed;
#define CHECK(what, is)                                      \
    do {                                                     \
        if (!(is)) {                                         \
            printf("FAILED: %s, more_memory %d\n", what, port_more_memory); \
            failed = 1;                                      \
        }                                                    \
    } while (0)

/* A mission's pools (14FA8), then ACTORS actors and BLOCKS blocks of the heap;
   how many were given, and a sum of their addresses. */
#define ACTORS 2000
#define BLOCKS 4000
static void *got[ACTORS + BLOCKS];

static void crowd(int *actors, int *blocks, u32 *sum) {
    int i;

    func_80017C68(0x168, 0x82, 0x118, 0x64, 0xFC, 0x145);
    *actors = *blocks = 0;
    *sum = 0;
    for (i = 0; i < ACTORS + BLOCKS; i++) {
        s32 psx = i < ACTORS ? 0xF0 + i % 3 * 0x30 : 0x400;

        got[i] = port_alloc(psx * 2, psx, i < ACTORS ? 3 : i % 3);
        if (got[i] != NULL) {
            memset(got[i], 0xA5, psx * 2);
            *(i < ACTORS ? actors : blocks) += 1;
            *sum = *sum * 31 + port_heap_address(got[i]);
        }
        if (i % 7 == 6 && got[i - 3] != NULL) { /* (holes) */
            func_800181D4(got[i - 3]);
            got[i - 3] = NULL;
        }
    }
    CHECK("never in too many pieces", !port_more_memory || func_80017B88() == 0);
    for (i = 0; i < ACTORS + BLOCKS; i++) {
        func_800181D4(got[i]);
    }
}

int main(int argc, char **argv) {
    int actors, blocks, actors2, blocks2;
    u32 sum, sum2;
    UnkStruct_800194DC *pool;
    int n;

    port_more_memory = argc > 1 && strcmp(argv[1], "more") == 0;
    func_80017BE8();
    crowd(&actors, &blocks, &sum);
    crowd(&actors2, &blocks2, &sum2);
    printf("%d of %d actors, %d of %d blocks\n", actors, ACTORS, blocks, BLOCKS);
    CHECK("the same twice", actors == actors2 && blocks == blocks2 && sum == sum2);
    if (port_more_memory) {
        CHECK("everything is given", actors == ACTORS && blocks == BLOCKS);
    } else {
        CHECK("a crowd fills the heap", blocks < BLOCKS);
    }
    func_80017C68(8, 0, 8, 0, 8, 0);
    pool = port_pool(10, 64, 32, 2);
    for (n = 0; func_800195A4(pool) != NULL; n++) {
    }
    CHECK("a pool's blocks", n == (port_more_memory ? 10 * MORE_POOLS : 10));
    return failed;
}
