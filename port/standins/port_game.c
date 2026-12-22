/* MechaJudgeLA: port/include/port_game.h's (docs/PORT.md, "The demos
   against the emulator"). */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "14FA8.h"
#include "3D084.h"
#include "41EA0.h"
#include "4214.h"
#include "EB18.h"
#include "port.h"
#include "interp.h"
#include "port_game.h"

extern s32 D_8009F7C0[2]; /* 41EA0's: the buttons */

const char *port_unset_path; /* --unset */
const char *port_game_log_path; /* --game-log */

typedef struct Value {
    char what[16];
    s32 value;
    int used;
} Value;

static Value *values;
static size_t value_count;

static void read_values(void) {
    FILE *f = fopen(port_unset_path, "r");
    Value v = { 0 };

    if (f == NULL) {
        port_fatal("%s: %s\n", port_unset_path, strerror(errno));
    }
    while (fscanf(f, "%15s %d", v.what, &v.value) == 2) {
        values = realloc(values, (value_count + 1) * sizeof(*values));
        if (values == NULL) {
            port_fatal("out of memory\n");
        }
        values[value_count++] = v;
    }
    if (!feof(f)) {
        port_fatal("%s: line %zu isn't WHAT VALUE\n", port_unset_path, value_count + 1);
    }
    fclose(f);
}

s32 port_unset(const char *what, s32 fixed) {
    size_t i;

    if (port_unset_path == NULL) {
        return fixed;
    }
    if (values == NULL) {
        read_values();
    }
    for (i = 0; i < value_count; i++) {
        if (!values[i].used && strcmp(values[i].what, what) == 0) {
            values[i].used = 1;
            return values[i].value;
        }
    }
    return fixed;
}

static s32 demo_owed; /* the time a demo's frame has until the next begins */
static s32 demo_began; /* its clock as it did */

static int demo_runs(void) {
    return D_8009FA84 > 0 && !port_timing_following();
}

s32 port_frame_least(void) {
    return demo_runs() && D_8009FA50 > 1 && demo_owed > 5 ? demo_owed : 5;
}

void port_demo_frame(s32 elapsed, s32 step) {
    const s32 blank = 300 / PORT_VBLANK_HZ;

    if (demo_runs()) {
        /* (the mission's first has nothing before it) */
        demo_owed = (D_8009FA50 == 1 ? 0 : demo_owed - elapsed) + step;
        demo_began = D_8009FA60;
        port_interp_span((demo_owed + blank - 1) / blank);
    }
}

void port_demo_hold(void) {
    const s32 blank = 300 / PORT_VBLANK_HZ;

    if (demo_runs()) {
        while (D_8009FA60 - demo_began + blank < demo_owed) {
            port_idle();
        }
    }
}

/* (with -q too: a comparison with the console that fails should show it) */
void port_not_the_consoles(const char *why) {
    fprintf(stderr, "not the console's game from here: %s\n", why);
}

void port_game_player(s32 player, s32 out[PORT_PLAYER_WORDS]) {
    UnkStruct_80047088 *p = D_8009FA58[player];

    memset(out, 0, sizeof(*out) * PORT_PLAYER_WORDS);
    if (p != NULL) {
        UnkStruct_80044610 *at = &p->unk0.unk28.unk4.unk24;

        out[0] = at->unk0;
        out[1] = at->unk4;
        out[2] = at->unk8;
        out[3] = (s32) ((u16) p->unkB0 | (u32) (u16) p->unkB2 << 16);
        out[4] = (s32) ((u16) p->unk0.unk1C | (u32) (u16) p->unk0.unk1E << 16);
    }
}

s32 port_game_nudge(void) {
    if (D_8009FA58[0] == NULL) {
        return 0;
    }
    D_8009FA58[0]->unk0.unk28.unk4.unk24.unk0 += 1;
    return 1;
}

s32 port_game_over(void) {
    if (D_8009FA58[0] == NULL) {
        return 0;
    }
    if (D_8009FA94->unk5C == 1) {
        D_8009FA70 = 1;
    } else {
        func_80025CFC(D_8009FA58[0]);
    }
    return 1;
}

void port_game_frame(void) {
    static FILE *f;
    static int match;
    s32 random[4];
    s32 i;

    if (port_game_log_path == NULL) {
        return;
    }
    if (f == NULL && (f = fopen(port_game_log_path, "w")) == NULL) {
        port_fatal("%s: %s\n", port_game_log_path, strerror(errno));
    }
    if (D_8009FA50 == 1) {
        match++;
    }
    port_random_state(random);
    fprintf(f, "%d %d %u %x %x %x %x %x %x %x %x", match, D_8009FA50, port_vblanks, D_8009F9FC, D_8009FAA4,
            D_8009F7C0[0], D_8009F7C0[1], random[0], random[1], random[2], random[3]);
    for (i = 0; i < 2; i++) {
        s32 p[PORT_PLAYER_WORDS];

        port_game_player(i, p);
        fprintf(f, " %x %x %x %x %x", p[0], p[1], p[2], p[3], p[4]);
    }
    fputc('\n', f);
    fflush(f);
}
