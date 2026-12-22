/* MechaJudgeLA: state.h's.

   The parts are the game's variables (port/host/digest.c, as --digest-log
   has them) and what decides the game outside of them: rand()'s seed, the
   GTE's registers, everything the heap has given out and taken back (its
   addresses are the PlayStation's), and the two players, whose objects are
   in the heap.  The other actors aren't digested themselves: what they do
   differently reaches the random numbers, the heap or a player. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gte_macros.h"
#include "gte.h"
#include "host.h"
#include "game_heap.h"
#include "port_game.h"
#include "psyq/libc.h"
#include "state.h"

enum { PART_RAND, PART_GTE, PART_HEAP, PART_PLAYER1, PART_PLAYER2, EXTRA };
static const char *const extra_names[EXTRA] = { "rand()'s seed", "the GTE's registers", "the heap's history",
                                               "player 1", "player 2" };

static int nvars = -1;
static uint32_t *kept;
static uint32_t kept_frame[NET_STATES];
static int kept_any[NET_STATES];

static uint32_t fnv(const void *data, size_t n) {
    const uint8_t *b = data;
    uint32_t h = 0x811C9DC5u;
    size_t i;

    for (i = 0; i < n; i++) {
        h = (h ^ b[i]) * 0x01000193u;
    }
    return h;
}

int net_state_parts(void) {
    if (nvars < 0) {
        nvars = host_digest_parts(NULL);
        kept = calloc((size_t) NET_STATES * (size_t) (nvars + EXTRA), sizeof(*kept));
        if (!kept) {
            port_fatal("out of memory\n");
        }
    }
    return nvars + EXTRA;
}

const char *net_state_name(int part) {
    return part < nvars ? host_digest_part_name(part) : extra_names[part - nvars];
}

uint64_t net_state(uint32_t frame) {
    int n = net_state_parts(), i;
    uint32_t *at = kept + (size_t) (frame % NET_STATES) * (size_t) n;
    uint32_t seed = port_rand_seed(), heap = port_heap_history();
    uint64_t h = 0xcbf29ce484222325ull;

    host_digest_parts(at);
    at[nvars + PART_RAND] = fnv(&seed, sizeof(seed));
    at[nvars + PART_GTE] = fnv(port_gte(), sizeof(PsxGte));
    at[nvars + PART_HEAP] = heap;
    for (i = 0; i < 2; i++) {
        s32 p[PORT_PLAYER_WORDS];

        port_game_player(i, p);
        at[nvars + PART_PLAYER1 + i] = fnv(p, sizeof(p));
    }
    kept_frame[frame % NET_STATES] = frame;
    kept_any[frame % NET_STATES] = 1;
    for (i = 0; i < n; i++) {
        h = (h ^ at[i]) * 0x100000001b3ull;
    }
    return h;
}

const uint32_t *net_state_of(uint32_t frame) {
    uint32_t i = frame % NET_STATES;

    return kept_any[i] && kept_frame[i] == frame ? kept + (size_t) i * (size_t) net_state_parts() : NULL;
}

/* ---- --state-log ---- */

static FILE *state_log;

void net_state_log_open(const char *path) {
    state_log = fopen(path, "w");
    if (!state_log) {
        port_fatal("can't write %s\n", path);
    }
}

void net_state_log(void) {
    if (state_log) {
        fprintf(state_log, "%u %016llx\n", port_vblanks, (unsigned long long) net_state(port_vblanks - 1));
        fflush(state_log);
    }
}

/* ---- --test-nudge ---- */

static unsigned nudge_at;
static int nudge_player;

void net_nudge_option(const char *text) {
    char what[8], end;

    if (sscanf(text, "%u,%7[a-z]%c", &nudge_at, what, &end) != 2 || nudge_at == 0 ||
        (strcmp(what, "rand") != 0 && strcmp(what, "player") != 0)) {
        port_fatal("--test-nudge %s: FRAME,rand or FRAME,player\n", text);
    }
    nudge_player = what[0] == 'p';
}

void net_nudge(void) {
    if (nudge_at == 0 || port_vblanks != nudge_at) {
        return;
    }
    if (!nudge_player) {
        srand(port_rand_seed() ^ 1);
    } else if (!port_game_nudge()) {
        port_fatal("--test-nudge: no player at frame %u\n", nudge_at);
    }
    port_log("frame %u: the state changed on purpose (--test-nudge)\n", port_vblanks);
}
