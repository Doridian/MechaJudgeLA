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
#include "A874.h"
#include "EB18.h"
#include "port.h"
#include "interp.h"
#include "port_controls.h"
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

static int values_live; /* they come as the emulator runs (host_timing_live()) */

void port_unset_add(const char *what, int value) {
    Value v = { 0 };

    values_live = 1;
    snprintf(v.what, sizeof(v.what), "%s", what);
    v.value = value;
    values = realloc(values, (value_count + 1) * sizeof(*values));
    if (values == NULL) {
        port_fatal("out of memory\n");
    }
    values[value_count++] = v;
}

s32 port_unset(const char *what, s32 fixed) {
    size_t i;

    if (port_unset_path == NULL && !values_live) {
        return fixed;
    }
    if (values == NULL && !values_live) {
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

s32 port_frame_test = -1; /* --test-frames */
static s32 test_owed; /* with it, the time until the next frame */
static s32 demo_owed; /* the time a demo's frame has until the next begins */
static s32 demo_began; /* its clock as it did */

static int demo_runs(void) {
    return D_8009FA84 > 0 && !port_timing_following();
}

s32 port_frame_least(void) {
    if (port_frame_test > 0 && D_8009FA84 <= 0 && D_8009FA50 > 1) {
        return test_owed > 5 ? test_owed : 5;
    }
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

/* How long a frame took on a PlayStation, in the clock's 300 a second: the
   disc's demos hold each frame of a minute's play.  One player: 11.9 on
   average (us and de) and 11.3 (eu); two, in split screen: 16.9 and 16.7. */
enum { CONSOLE_FRAME_1 = 12, CONSOLE_FRAME_2 = 17 };

s32 port_frame_count; /* the console's frames the mission has had */
static s32 frame_console; /* a console's frame, 0: each of ours is one */
static s32 frame_done; /* how much of one had passed as this one began */
static s32 frame_dt; /* and how much this one is */
static s32 frame_step; /* the step a console's frame has, if not frame_console */

void port_frame_reset(void) {
    frame_console = frame_done = frame_dt = frame_step = 0;
    port_frame_count = 0;
}

void port_frame_begin(s32 elapsed, s32 dt) {
    const s32 console = D_8009FA0C == 2 ? CONSOLE_FRAME_2 : CONSOLE_FRAME_1;

    if (frame_console != 0) {
        frame_done = (frame_done + frame_dt) % frame_console;
    }
    frame_step = 0;
    if (port_frame_test > 0) {
        test_owed = (D_8009FA50 == 1 ? 0 : test_owed - elapsed) + port_frame_test;
    }
    if (D_8009FA84 > 0 || port_frame_test >= 0 || port_timing_following() || dt >= console) {
        frame_console = frame_done = frame_dt = 0;
    } else {
        frame_console = console;
        frame_dt = dt;
    }
    port_frame_count += port_per_frame(1);
}

s32 port_frame_fixed(s32 step) {
    frame_step = step;
    return port_per_frame(step);
}

s32 port_per_frame(s32 x) {
    const s64 size = x < 0 ? -(s64) x : x;
    s32 share;

    if (frame_console == 0) {
        return x;
    }
    share = (s32) (size * (frame_done + frame_dt) / frame_console - size * frame_done / frame_console);
    return x < 0 ? -share : share;
}

s32 port_frame_length(s32 dt) {
    return frame_console == 0 ? dt : frame_step != 0 ? frame_step : frame_console;
}

/* (n / d) to the power of this frame's share of a console's, 0x10000 for 1:
   the binomial series of (1 - k) ^ f, in whole numbers, which every machine
   has the same */
static s32 frame_power(s32 n, s32 d) {
    const s64 k = ((s64) (d - n) << 16) / d;
    const s64 f = ((s64) frame_dt << 16) / frame_console;
    s64 term = 0x10000;
    s64 sum = term;
    s32 i;

    for (i = 0; i < 12; i++) {
        term = term * (((s64) i << 16) - f) / ((i + 1) << 16) * k >> 16;
        sum += term;
    }
    return (s32) sum;
}

s32 port_frame_ease(s32 from, s32 to, s32 n, s32 d) {
    s64 part;

    if (frame_console == 0) {
        return to;
    }
    /* the whole way is 1 - n / d of what is left, this frame's 1 - (n / d) ^ f */
    part = n == d ? ((s64) frame_dt << 16) / frame_console : (s64) (0x10000 - frame_power(n, d)) * d / (d - n);
    return from + (s32) ((to - (s64) from) * part / 0x10000);
}

void port_frame_ease3(const UnkStruct_80044610 *from, UnkStruct_80044610 *to, s32 n, s32 d) {
    if (frame_console != 0) {
        to->unk0 = port_frame_ease(from->unk0, to->unk0, n, d);
        to->unk4 = port_frame_ease(from->unk4, to->unk4, n, d);
        to->unk8 = port_frame_ease(from->unk8, to->unk8, n, d);
    }
}

void port_frame_turn(const UnkStruct_80044610 *from, UnkStruct_80044610 *to, s32 n, s32 d) {
    if (frame_console != 0) {
        port_frame_ease3(from, to, n, d);
        func_8001A180(to);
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
    for (i = 0; i < 2; i++) {
        if (port_controls_on(i) && D_8009FA58[i] != NULL) {
            /* (port/tools/keys_check.py's: the view's heading and tilt, what the player is, whether its map and its
               menu are open, what it aims at and its action buttons) */
            UnkStruct_800471C4 *own = D_8009FA58[i]->unkAC;
            UnkStruct_80017994 *view = D_8009F9E4;

            func_80017B60(own->unkAC);
            fprintf(f, " keys%d=%d,%d,%d,%d,%d,%d,%x", (int) i, (int) D_8009F9E4->unk20 & 0xFFF, (int) D_8009F9E4->unk1C,
                    own->unkAD, own->unk310, own->unk312, own->unk6C != NULL ? (int) own->unk68 : 0, own->unk30);
            D_8009F9E4 = view;
        }
    }
    fputc('\n', f);
    fflush(f);
}
