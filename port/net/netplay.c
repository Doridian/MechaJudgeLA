/* MechaJudgeLA: an online match of two (docs/NETPLAY.md).

   Each player's machine runs the whole game, and only the pads cross the
   network: delay-based lockstep.  At each vertical blank the local pad goes
   into the session (session.c) for the frame `delay` frames on, and the
   frame doesn't start until both players' pads for it are here; both
   machines then give the game the same two, pad 1 the host's and pad 2 the
   guest's.  The game is a function of the disc, the pads, the cards,
   --more-memory and --fast-loads, so both play the same one.

   That they do is checked: each frame's digest (state.c) crosses too, and
   at the first that differs both stop, exchange that frame's digests part
   by part, and say which parts differ.

   The rules around it (docs/NETPLAY.md, "The rules") are the game's part
   (port/standins/match.c), the same on both machines; here is what a machine
   does by itself: the words its player reads, and the game going on alone
   in its menu once the other player is gone.

   After FutureTankSR's port/host/netplay.c (the same author: NOTICES.md). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef PORT_WEB
#include <emscripten.h>
#endif

#include "build_id.h"
#include "host.h"
#include "link.h"
#include "netplay.h"
#include "overlay.h"
#include "port_match.h"
#include "session.h"
#include "state.h"

/* FoxDen's (docs/NETPLAY.md, "The signaling server"), unless told another:
   it introduces the players, and tells each the address others see */
#define DEFAULT_SERVER "wss://netplay.doridian.net/mechajudgela"
#define DEFAULT_ICE "stun:netplay.doridian.net:3478"
#define PROTOCOL 4
#define DEFAULT_DELAY 3
#define SILENCE 10.0 /* seconds without a word: the other is gone */
#define RESEND 0.016
#define WAIT_MS 8
#define CODE_MAX 24
#define NO_PAD 0xFF /* a pad's kind: the controller isn't plugged in */
#define FRAMES(seconds) ((seconds) * (VERSION_US ? 60u : 50u))

/* the messages besides the session's: their first four bytes */
#define M_HELLO "MJHI"
#define M_NO "MJNO"   /* refused; why: a NO_... */
#define M_BYE "MJBY"
#define M_STATE "MJDS" /* a frame's digests, part by part */

enum { NO_OTHER_GAME, NO_FULL };

static struct {
    int on, host;
    int port; /* --net-loopback */
    NetRoom room;
    int ice_set;
    char code[CODE_MAX + 1];
    int simulated;
    NetSim sim;
    int delay;
    int rules; /* --match-rules */
    const char *log, *report;
} opt = { .delay = DEFAULT_DELAY };

static NetLink *link_to;
static NetSession *session;
static int me;           /* this machine's player: 0 the host, 1 the guest */
static int other = -1;   /* who of the link's others the other player is: its hello has come */
static int met_us;       /* it has ours */
static int gone;         /* the other said goodbye */
static double last_sent, last_heard;
static FILE *net_log;
static int over;
static unsigned long waits;
static double waited, longest_wait;

/* what the player reads (host/overlay.c) */
static char told[200];     /* something that happened */
static uint32_t told_until;
static s32 quits_told;

/* the last frames' pads, for the report */
#define PADS_KEPT 16
static NsPad played[PADS_KEPT][2];
static int is_keys(const NsPad *p);

static double now_s(void) {
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double) ts.tv_sec + (double) ts.tv_nsec * 1e-9;
}

static void put32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t) v;
    p[1] = (uint8_t) (v >> 8);
    p[2] = (uint8_t) (v >> 16);
    p[3] = (uint8_t) (v >> 24);
}

static uint32_t get32(const uint8_t *p) {
    return (uint32_t) p[0] | (uint32_t) p[1] << 8 | (uint32_t) p[2] << 16 | (uint32_t) p[3] << 24;
}

/* ---- the options ---- */

static long number(const char *opt_name, const char *v, long min, long max) {
    char *end;
    long n = strtol(v, &end, 10);

    if (end == v || *end || n < min || n > max) {
        port_fatal("%s %s: a number from %ld to %ld\n", opt_name, v, min, max);
    }
    return n;
}

/* a code as players write it: letters and digits, in either case */
static void code_option(const char *v) {
    size_t i, n = strlen(v);

    for (i = 0; i < n && n <= CODE_MAX && isalnum((unsigned char) v[i]); i++) {
        opt.code[i] = (char) toupper((unsigned char) v[i]);
    }
    if (n < 4 || i < n) {
        port_fatal("--net-code %s: 4 to %d letters and digits\n", v, CODE_MAX);
    }
}

int net_setting(int argc, char **argv, int *i) {
    const char *a = argv[*i], *v = *i + 1 < argc ? argv[*i + 1] : NULL;

    if (strcmp(a, "--net-relay") == 0) {
        opt.room.relay = 1;
        return 1;
    }
    if (!v) {
        return 0;
    }
    if (strcmp(a, "--net-server") == 0) {
        opt.room.server = v;
    } else if (strcmp(a, "--net-ice") == 0) {
        opt.ice_set = 1;
        if (strcmp(v, "none") == 0) {
            opt.room.nice = 0;
        } else if (opt.room.nice == NL_ICE_MAX) {
            port_fatal("--net-ice: %d servers at most\n", NL_ICE_MAX);
        } else if (strncmp(v, "stun:", 5) != 0 && strncmp(v, "turn:", 5) != 0 && strncmp(v, "turns:", 6) != 0) {
            port_fatal("--net-ice %s: stun:HOST:PORT or turn:USER:PASSWORD@HOST:PORT\n", v);
        } else {
            opt.room.ice[opt.room.nice++] = v;
        }
    } else if (strcmp(a, "--net-delay") == 0) {
        opt.delay = (int) number(a, v, 0, 30);
    } else {
        return 0;
    }
    ++*i;
    return 1;
}

int net_option(int argc, char **argv, int *i) {
    const char *a = argv[*i], *v = *i + 1 < argc ? argv[*i + 1] : NULL;

    if (net_setting(argc, argv, i)) {
        return 1;
    }
    if (strcmp(a, "--net-rtc-log") == 0) {
        opt.room.log = 1;
        return 1;
    }
    if (strcmp(a, "--net-selftest") == 0) { /* (a package's check: no disc, no other machine) */
        if (nl_selftest(20) != 0) {
            port_fatal("--net-selftest: no message through a data channel of this program's own\n");
        }
        printf("online matches: a data channel opened and a message went each way\n");
        exit(0);
    }
    if (strcmp(a, "--match-rules") == 0) {
        opt.rules = 1;
        return 1;
    }
    if (!v) {
        return 0;
    }
    if (strcmp(a, "--netplay") == 0) {
        opt.on = 1;
        opt.host = strcmp(v, "host") == 0;
        if (!opt.host && strcmp(v, "join") != 0) {
            port_fatal("--netplay %s: host or join\n", v);
        }
    } else if (strcmp(a, "--net-code") == 0) {
        code_option(v);
    } else if (strcmp(a, "--net-loopback") == 0) {
        opt.port = (int) number(a, v, 1, 65535);
    } else if (strcmp(a, "--net-sim") == 0) {
        if (!nl_sim_parse(v, &opt.sim)) {
            port_fatal("--net-sim %s: LATENCY,JITTER,LOSS[,TWICE[,SEED]] (ms, ms, %%, %%)\n", v);
        }
        opt.simulated = 1;
    } else if (strcmp(a, "--net-log") == 0) {
        opt.log = v;
    } else if (strcmp(a, "--net-report") == 0) {
        opt.report = v;
    } else if (strcmp(a, "--state-log") == 0) {
        net_state_log_open(v);
    } else if (strcmp(a, "--memory-log") == 0) {
        net_memory_log_open(v);
    } else if (strcmp(a, "--test-nudge") == 0) {
        net_nudge_option(v);
    } else {
        return 0;
    }
    ++*i;
    return 1;
}

int net_on(void) {
    return opt.on;
}

int net_player(void) {
    return opt.host ? 0 : 1;
}

void net_prepare(void) {
    if (!opt.on) {
        return;
    }
    if (port_unset_path || port_timing_following() || port_frame_test >= 0) {
        port_fatal("--unset, --timing and --test-frames: not in an online match\n");
    }
    host_cards_match();
}

/* ---- the end ---- */

static void send_message(const char *kind, const void *data, size_t size) {
    uint8_t b[NL_MESSAGE_MAX];

    memcpy(b, kind, 4);
    memcpy(b + 4, data, size);
    nl_send(link_to, b, 4 + size);
}

/* (more than once: one may be lost) */
static void say_goodbye(void) {
    int i;

    for (i = 0; link_to && i < 5; i++) {
        send_message(M_BYE, "", 0);
    }
}

static void goodbye(void) {
    if (link_to) {
        say_goodbye();
        nl_close(link_to);
        link_to = NULL;
    }
}

#ifdef PORT_WEB
/* the page is about to go (port/web/net.ts) */
EMSCRIPTEN_KEEPALIVE void web_net_leave(void) {
    say_goodbye();
}
#endif

static void stop(int status, const char *why) {
    char text[512];

    snprintf(text, sizeof(text), "%s", why);
    goodbye();
    host_fatal_status = status;
    port_fatal("online match: %s\n", text);
}

/* ---- the hello: what has to be the same, and what the host chooses ---- */

#define HELLO 48 /* with the kind */

static uint8_t hello[HELLO];
static uint64_t exe_sum;

static void hello_make(void) {
    int i;

    if (exe_sum == 0) {
        uint32_t size = 0, k;
        uint8_t *exe = host_disc_load(port_disc_exe_name(), &size);

        exe_sum = 0xcbf29ce484222325ull;
        for (k = 0; exe && k < size; k++) {
            exe_sum = (exe_sum ^ exe[k]) * 0x100000001b3ull;
        }
        free(exe);
    }
    memset(hello, 0, sizeof(hello));
    memcpy(hello, M_HELLO, 4);
    hello[4] = PROTOCOL;
    hello[5] = (uint8_t) me;
    hello[6] = (uint8_t) (other >= 0);
    hello[7] = (uint8_t) opt.delay;
    memcpy(hello + 8, PORT_VERSION_NAME, 2);
    hello[10] = (uint8_t) port_more_memory;
    hello[11] = (uint8_t) port_fast_loads;
    for (i = 0; i < 20; i++) {
        unsigned byte = 0;

        sscanf(&PORT_BUILD_ID[2 * i], "%2x", &byte);
        hello[12 + i] = (uint8_t) byte;
    }
    put32(hello + 32, (uint32_t) exe_sum);
    put32(hello + 36, (uint32_t) (exe_sum >> 32));
}

/* why the other can't play with this one, for this one's player to read;
   NULL: it can */
static const char *hello_differs(const uint8_t *h) {
    static char why[200];

    if (memcmp(h + 8, hello + 8, 2) != 0) {
        snprintf(why, sizeof(why), "the other player has another version of the game: theirs is %.2s, yours is %.2s",
                 h[8] >= 'a' && h[8] <= 'z' && h[9] >= 'a' && h[9] <= 'z' ? (const char *) h + 8 : "??", PORT_VERSION_NAME);
        return why;
    }
    if (h[4] != PROTOCOL || memcmp(h + 12, hello + 12, 20) != 0) {
        snprintf(why, sizeof(why), "the other player has another build of MechaJudgeLA: theirs is %02x%02x%02x%02x, "
                 "yours is %.8s; both need the same", h[12], h[13], h[14], h[15], PORT_BUILD_ID);
        return why;
    }
    if (memcmp(h + 32, hello + 32, 8) != 0) {
        return "the other player's disc has another executable on it: both need an unchanged disc";
    }
    if (h[5] == me) { /* (two who join are no match, but they may wait for the same host) */
        return "somebody hosts with this code already: join them, or host with another code";
    }
    return NULL;
}

/* everyone who may be the other player hears from this one */
static void hello_send(void) {
    int i;

    if (other >= 0) {
        nl_send(link_to, hello, HELLO);
        return;
    }
    for (i = 0; i < nl_others(link_to); i++) {
        nl_send_to(link_to, i, hello, HELLO);
    }
}

static void refuse(int who, int why) {
    uint8_t b[5];

    memcpy(b, M_NO, 4);
    b[4] = (uint8_t) why;
    nl_send_to(link_to, who, b, sizeof(b));
}

static void hello_came(int who, const uint8_t *h) {
    const char *why;

    if (other >= 0 && who != other) { /* (a third one in the room) */
        if (h[5] != me || me == 0) {
            refuse(who, NO_FULL);
        }
        return;
    }
    if (h[5] == me && me == 1) {
        return;
    }
    why = hello_differs(h);
    if (why) {
        /* (it finds the same from this one's) */
        nl_choose(link_to, other = who);
        nl_send(link_to, hello, HELLO);
        refuse(who, NO_OTHER_GAME);
        stop(1, why);
    }
    met_us |= h[6] & 1;
    if (other < 0) {
        nl_choose(link_to, other = who);
        last_heard = now_s(); /* (its silence counts from now, not from when this one began to wait) */
        /* (both must have the memory for it: a phone hasn't) */
        port_more_memory = port_more_memory && h[10] != 0;
        if (me == 1) { /* (the host's choices) */
            opt.delay = h[7];
            port_fast_loads = h[11] != 0;
        }
        hello_make();
        nl_send(link_to, hello, HELLO);
    } else if (!(h[6] & 1)) { /* (ours was lost) */
        nl_send(link_to, hello, HELLO);
    }
}

/* ---- the session's packets ---- */

static void send_packet(void) {
    uint8_t b[NS_PACKET_MAX];

    if (link_to && !gone) {
        nl_send(link_to, b, ns_packet(session, 1 - me, b));
    }
    last_sent = now_s();
}

/* the other's digests of the frame that differs */
#define CHUNK 256
static struct {
    int asked;       /* a desync: seen here, or told by the other */
    uint32_t frame;
    uint32_t *parts; /* the other's */
    uint8_t *have;
    int left;
    int done;        /* the other has all of ours */
} split;

static void split_at(uint32_t frame) {
    int n = net_state_parts();

    split.asked = 1;
    split.frame = frame;
    split.left = n;
    split.done = 0;
    split.parts = realloc(split.parts, (size_t) n * sizeof(*split.parts));
    split.have = realloc(split.have, (size_t) n);
    if (!split.parts || !split.have) {
        port_fatal("out of memory\n");
    }
    memset(split.have, 0, (size_t) n);
}

static void split_came(const uint8_t *b, size_t size) {
    uint32_t frame, n, first, i, all = (uint32_t) net_state_parts();

    if (size < 12) {
        return;
    }
    frame = get32(b);
    n = (uint32_t) (b[4] | b[5] << 8);
    first = (uint32_t) (b[6] | b[7] << 8);
    if (size != 12 + n * 4 || first + n > all) {
        return;
    }
    if (!split.asked || frame < split.frame) {
        if (!net_state_of(frame)) {
            return;
        }
        split_at(frame);
    }
    if (frame != split.frame) {
        return;
    }
    split.done |= b[8];
    for (i = 0; i < n; i++) {
        if (!split.have[first + i]) {
            split.have[first + i] = 1;
            split.parts[first + i] = get32(b + 12 + i * 4);
            split.left--;
        }
    }
}

static void split_send(void) {
    uint32_t n = (uint32_t) net_state_parts(), first, i;
    const uint32_t *ours = net_state_of(split.frame);
    uint8_t b[12 + CHUNK * 4];

    for (first = 0; ours && first < n; first += CHUNK) {
        uint32_t k = n - first < CHUNK ? n - first : CHUNK;

        memset(b, 0, 12);
        put32(b, split.frame);
        b[4] = (uint8_t) k;
        b[5] = (uint8_t) (k >> 8);
        b[6] = (uint8_t) first;
        b[7] = (uint8_t) (first >> 8);
        b[8] = split.left == 0;
        for (i = 0; i < k; i++) {
            put32(b + 12 + i * 4, ours[first + i]);
        }
        send_message(M_STATE, b, 12 + k * 4);
    }
}

static void pump(void) {
    uint8_t b[NL_MESSAGE_MAX + 1];
    size_t n;
    int who;

    while (link_to && (n = nl_receive(link_to, b, &who)) != 0) {
        if (who == other) {
            last_heard = now_s();
        }
        if (n == HELLO && memcmp(b, M_HELLO, 4) == 0) {
            hello_came(who, b);
        } else if (n == 5 && memcmp(b, M_NO, 4) == 0 && (other < 0 || who == other) && !session) {
            /* (its hello says the same, seen from here; if that was lost:) */
            stop(1, b[4] == NO_FULL ? "the match with this code has two players already"
                                    : "the other player's machine refused the match: another version or build of the game");
        } else if (who != other) {
            /* (nothing else is anyone's but the other player's) */
        } else if (n == 4 && memcmp(b, M_BYE, 4) == 0) {
            gone = 1;
        } else if (n >= 4 && memcmp(b, M_STATE, 4) == 0) {
            split_came(b + 4, n - 4);
        } else if (session) {
            ns_receive(session, 1 - me, b, n);
        } else if (n >= 4 && b[0] == 'M' && b[1] == 'J' && b[2] < 'A') {
            met_us = 1; /* (it has begun already: a packet of its session, which it sends again) */
        }
    }
}

/* ---- the two machines' games differ ---- */

static void report_to(FILE *f, uint32_t now) {
    const uint32_t *ours = net_state_of(split.frame);
    int n = net_state_parts(), i, k, differ = 0;
    uint32_t p;

    fprintf(f, "MechaJudgeLA %s, build %s: the two machines' games differ\n", PORT_VERSION_NAME, PORT_BUILD_ID);
    fprintf(f, "player %d; input delay %d; %s; %s loads; seen in frame %u\n", me + 1, opt.delay,
            port_more_memory ? "without the PlayStation's memory limits" : "the PlayStation's memory limits",
            port_fast_loads ? "fast" : "the PlayStation's", now);
    fprintf(f, "first different: the state before frame %u\n", split.frame);
    if (!ours || split.left == n) {
        fprintf(f, "which parts of it: not known (%s)\n", ours ? "the other player's didn't come" : "too long ago");
    } else {
        for (i = 0; i < n; i++) {
            if (split.have[i] && split.parts[i] != ours[i]) {
                fprintf(f, "  %s: %08x here, %08x there\n", net_state_name(i), ours[i], split.parts[i]);
                differ++;
            }
        }
        fprintf(f, "%d of %d parts differ%s\n", differ, n, split.left ? " (some of the other player's didn't come)" : "");
    }
    fprintf(f, "the last frames' pads (buttons, kind, sticks):\n");
    for (p = now < PADS_KEPT ? 0 : now - PADS_KEPT; p < now; p++) {
        fprintf(f, "  %u", p);
        for (k = 0; k < 2; k++) {
            const NsPad *d = &played[p % PADS_KEPT][k];

            fprintf(f, "  %04x %02x %02x%02x%02x%02x", d->buttons, d->kind, d->sticks[0], d->sticks[1], d->sticks[2],
                    d->sticks[3]);
            if (is_keys(d)) {
                fprintf(f, " %02x%02x", (uint8_t) d->x, (uint8_t) d->y);
            }
        }
        fputc('\n', f);
    }
}

static void differs(uint32_t now) {
    double t0 = now_s(), sent = 0;
    char *path = NULL, why[400];
    uint32_t frame;
    int peer;
    FILE *f;

    if (!split.asked) {
        ns_desync(session, &frame, &peer);
        split_at(frame);
    }
    /* each other's digests of that frame, until both have them */
    while (now_s() - t0 < 3 && !gone && !(split.left == 0 && split.done)) {
        if (now_s() - sent > 0.05) {
            split_send();
            sent = now_s();
        }
        pump();
        nl_wait(link_to, WAIT_MS);
    }
    split_send(); /* (that we have all of the other's, once more) */
    report_to(stderr, now);
    if (opt.report) {
        path = strdup(opt.report);
    } else if (!host_headless) {
        path = host_path_in(host_data_dir(), "desync.txt");
    }
    f = NULL;
    if (path) {
        host_make_dirs(path);
        f = fopen(path, "w");
    }
    if (f) {
        report_to(f, now);
        fclose(f);
    }
    snprintf(why, sizeof(why), "stopped, because the two machines' games differ from frame %u on%s%s", split.frame,
             f ? "; the report: " : "", f ? path : "");
    free(path);
    stop(4, why);
}

/* ---- what the player reads ---- */

static void show(const char *text) {
    static char now[200];
    size_t i;

    if (strcmp(text, now) == 0) {
        return;
    }
    snprintf(now, sizeof(now), "%s", text);
    host_overlay(now);
    if (now[0]) {
        char line[200];

        snprintf(line, sizeof(line), "%s", now);
        for (i = 0; line[i]; i++) {
            line[i] = line[i] == '\n' ? ' ' : line[i];
        }
        port_log("online match: (frame %u) %s\n", port_vblanks, line);
    }
}

/* it happened: for a while, unless there is something to say about now */
static void tell(const char *text, unsigned seconds) {
    snprintf(told, sizeof(told), "%s", text);
    told_until = port_vblanks + FRAMES(seconds);
}

/* about the frame that starts, with these pads */
static void say(const NsPad *pads) {
    int mine = 1 << me, theirs = 2 >> me;
    static s32 place;
    s32 where = port_match_where(), who, stopped = port_match_stopped(), again = port_match_again(), quits = port_match_quits(&who);

    if (where != place) {
        port_log("online match: (frame %u) %s\n", port_vblanks,
                 where == 'm' ? "the menu" : where == 'p' ? "a mission begins" : place == 'm' ? "the menu is left" : "the mission ends");
        place = where;
    }
    if (quits != quits_told) {
        quits_told = quits;
        if (who != me) {
            tell("The other player quit the match", 8);
        }
    }
    if (pads[me].kind == NO_PAD) {
        show("Your controller is unplugged:\nplug it in, or press a key");
    } else if (pads[1 - me].kind == NO_PAD) {
        show("The other player's controller\nis unplugged");
    } else if ((stopped & theirs) && !(stopped & mine)) {
        show("The other player paused the game");
    } else if ((again & theirs) && !(again & mine)) {
        show("The other player wants to play again");
    } else if (again & mine) {
        show("Waiting for the other player's choice");
    } else {
        show(port_vblanks < told_until ? told : "");
    }
}

/* ---- the other player is gone: the game goes on here alone, in its menu ---- */

static void alone_pads(uint16_t down[2], uint8_t axes[2][4], int analog[2], int there[2], PortKeys keys[2]) {
    static int in_menu;

    (void) down;
    (void) axes;
    (void) analog;
    (void) keys;
    (void) there; /* (player 1's are this machine's own, and there is no player 2) */
    if (!in_menu && port_match_leave(me)) {
        in_menu = 1;
        port_log("online match: over, and in the menu at frame %u\n", port_vblanks);
        host_cards_match_over();
    }
    show(port_vblanks < told_until ? told : "");
    if (in_menu && port_vblanks >= told_until) {
        host_input_match = NULL;
    }
}

static void account(void) {
    unsigned long came = 0, lost = 0;

    if (link_to) {
        nl_counts(link_to, &came, &lost);
    }
    port_log("online match: %lu digests compared, %lu frames waited for (%.2f s, the longest %.3f), %lu messages, %lu "
             "lost on purpose\n", ns_compared(session), waits, waited, longest_wait, came, lost);
}

static void log_close(void) {
    if (net_log) {
        fclose(net_log);
        net_log = NULL;
    }
}

static void other_gone(const char *why) {
    account();
    goodbye();
    ns_free(session);
    session = NULL;
    log_close();
    tell(why, 10);
    host_input_player = -1;
    if (host_view == me + 1) {
        host_gl_set_view(0);
    }
    host_input_match = alone_pads;
}

/* ---- a frame ---- */

/* what every wait does; since: when it began.  0: the other is gone */
static int wait_turn(double since) {
    static double events, shown;
    double t = now_s();

    pump();
    if (t - events > RESEND) {
        events = t;
        host_video_events();
        if (host_quit_requested()) {
            goodbye();
            exit(0);
        }
    }
    if (other >= 0 && (nl_gone(link_to, other) || t - (last_heard > since ? last_heard : since) > SILENCE)) {
        return 0;
    }
    /* (the last picture stays; these words are new) */
    if (t - since > 1 && t - shown > 0.2) {
        shown = t;
        if (session) {
            show("Waiting for the other player");
        }
        host_video_again();
    }
    nl_wait(link_to, WAIT_MS);
    return 1;
}

static void log_frame(uint32_t f, const NsPad *p, uint64_t h) {
    int i;

    fprintf(net_log, "%u %04x %04x %016llx", f, p[0].buttons, p[1].buttons, (unsigned long long) h);
    for (i = 0; i < 2; i++) {
        fprintf(net_log, " %02x%02x%02x%02x%02x", p[i].kind, p[i].sticks[0], p[i].sticks[1], p[i].sticks[2],
                p[i].sticks[3]);
        if (is_keys(&p[i])) {
            fprintf(net_log, "%02x%02x", (uint8_t) p[i].x, (uint8_t) p[i].y);
        }
    }
    fputc('\n', net_log);
}

/* A player's keyboard and mouse (port_keys.h) as a pad of the session's, in
   the same nine bytes: `kind` its mode, `buttons`, `x` and
   the top bit of `y` what is held, the rest of `y` the letter (ASCII), `sticks` its x and y */
static int is_keys(const NsPad *p) {
    return p->kind == KEYS_LOOK || p->kind == KEYS_POINT;
}

static NsPad keys_packed(const PortKeys *k) {
    NsPad p;

    p.kind = k->mode;
    p.buttons = (uint16_t) k->held;
    p.x = (int8_t) (uint8_t) (k->held >> 16);
    p.y = (int8_t) (uint8_t) ((k->text & 0x7F) | (k->held >> 24 & 1) << 7);
    p.sticks[0] = (uint8_t) k->x;
    p.sticks[1] = (uint8_t) ((uint16_t) k->x >> 8);
    p.sticks[2] = (uint8_t) k->y;
    p.sticks[3] = (uint8_t) ((uint16_t) k->y >> 8);
    return p;
}

static PortKeys keys_unpacked(const NsPad *p) {
    PortKeys k;

    k.mode = p->kind;
    k.held = p->buttons | (uint32_t) (uint8_t) p->x << 16 | (uint32_t) ((uint8_t) p->y >> 7) << 24;
    k.text = (uint8_t) p->y & 0x7F;
    k.x = (int16_t) (uint16_t) (p->sticks[0] | p->sticks[1] << 8);
    k.y = (int16_t) (uint16_t) (p->sticks[2] | p->sticks[3] << 8);
    return k;
}

/* the pads of the frame that starts (host_input_poll's: input.c) */
static void match_pads(uint16_t down[2], uint8_t axes[2][4], int analog[2], int there[2], PortKeys keys[2]) {
    uint32_t f = port_vblanks - 1;
    NsPad pad, out[NS_MAXP];
    uint64_t h;
    double t0;
    int i;

    if (port_vblanks == 0) { /* (main.c's, before the game) */
        memset(down, 0, 2 * sizeof(*down));
        memset(axes, 0x80, 8);
        analog[0] = analog[1] = 0;
        there[0] = there[1] = 1;
        memset(keys, 0, 2 * sizeof(*keys));
        return;
    }
    h = net_state(f);
    ns_hash(session, f, h);
    memset(&pad, 0, sizeof(pad));
    if (keys[0].mode != KEYS_NONE) {
        pad = keys_packed(&keys[0]);
    } else if (there[0]) {
        pad.buttons = down[0];
        pad.kind = analog[0] ? 0x73 : 0;
        memcpy(pad.sticks, axes[0], 4);
    } else {
        pad.kind = NO_PAD;
    }
    while (ns_next_local(session) <= f + (uint32_t) opt.delay) {
        ns_local(session, ns_next_local(session), pad);
    }
    ns_set_frame(session, f);
    pump();
    send_packet();
    t0 = now_s();
    if (!ns_ready(session, f)) {
        double t;

        while (!ns_ready(session, f) && !split.asked && !ns_desync(session, NULL, NULL)) {
            if (gone) {
                other_gone("The other player left");
                return;
            }
            if (!wait_turn(t0)) {
                other_gone("The connection\nto the other player is lost");
                return;
            }
            if (now_s() - last_sent > RESEND) {
                send_packet();
            }
        }
        t = now_s() - t0;
        waits++;
        waited += t;
        longest_wait = t > longest_wait ? t : longest_wait;
    }
    if (split.asked || ns_desync(session, NULL, NULL)) {
        differs(f);
    }
    ns_pads(session, f, out);
    ns_played(session, f);
    say(out);
    if (!port_match_guest()) { /* (the host chooses: the guest's pad is there, and nobody touches it) */
        out[1].buttons = 0;
        if (is_keys(&out[1])) {
            out[1].kind = KEYS_LOOK;
            out[1].x = out[1].y = 0;
            memset(out[1].sticks, 0, 4);
        } else {
            memset(out[1].sticks, 0x80, 4);
        }
    }
    for (i = 0; i < 2; i++) {
        memset(&keys[i], 0, sizeof(keys[i]));
        if (is_keys(&out[i])) {
            keys[i] = keys_unpacked(&out[i]);
            there[i] = 1;
            down[i] = 0;
            analog[i] = 0;
            memset(axes[i], 0x80, 4);
            played[f % PADS_KEPT][i] = out[i];
            continue;
        }
        there[i] = out[i].kind != NO_PAD;
        down[i] = out[i].buttons;
        analog[i] = there[i] && out[i].kind != 0;
        if (analog[i]) {
            memcpy(axes[i], out[i].sticks, 4);
        } else {
            memset(axes[i], 0x80, 4);
        }
        played[f % PADS_KEPT][i] = out[i];
    }
    if (net_log) {
        log_frame(f, out, h);
    }
}

/* ---- the match's beginning and end ---- */

static void leaving(void) {
    goodbye(); /* (whatever ended this run: the other needn't wait) */
}

/* a code that reads well aloud: no I, O, 0 or 1 */
static void code_make(void) {
    static const char of[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
    uint64_t v = (uint64_t) time(NULL) * 0x9E3779B97F4A7C15ull ^ (uint64_t) (now_s() * 1e9) ^ (uintptr_t) &v;
    FILE *f = fopen("/dev/urandom", "rb");
    int i;

    if (f) {
        (void) !fread(&v, 1, sizeof(v), f);
        fclose(f);
    }
    for (i = 0; i < 6; i++, v >>= 5) {
        opt.code[i] = of[v & 31];
    }
}

static void link_open(void) {
    NetSim *sim = opt.simulated ? &opt.sim : NULL;
    static char name[64];
    char err[600];
    int i, turns;

    if (opt.port) {
        link_to = nl_loopback(opt.host, opt.port, sim, err, sizeof(err));
        port_log("online match: player %d, waiting for the other (127.0.0.1:%d)\n", me + 1, opt.port);
    } else {
        if (!opt.room.server) {
            opt.room.server = DEFAULT_SERVER;
            /* (with a server of one's own nothing else is asked) */
            if (!opt.ice_set) {
                opt.room.ice[opt.room.nice++] = DEFAULT_ICE;
            }
        } else if (strncmp(opt.room.server, "ws://", 5) != 0 && strncmp(opt.room.server, "wss://", 6) != 0) {
            port_fatal("--net-server %s: ws://HOST:PORT or wss://HOST\n", opt.room.server);
        }
        if (!opt.code[0]) {
            if (!opt.host) {
                port_fatal("online match: --net-code CODE: the one the host was given\n");
            }
            code_make();
        }
        for (turns = i = 0; i < opt.room.nice; i++) {
            turns += strncmp(opt.room.ice[i], "turn", 4) == 0;
        }
        if (opt.room.relay && !turns) {
            port_fatal("--net-relay: needs a TURN server (--net-ice turn:USER:PASSWORD@HOST:PORT)\n");
        }
        /* (not the version: who has another is to hear so) */
        snprintf(name, sizeof(name), "mechajudgela-%s", opt.code);
        opt.room.name = name;
        link_to = nl_room(&opt.room, sim, err, sizeof(err));
        port_log("online match: player %d, waiting for the other; the code: %s\n", me + 1, opt.code);
    }
    if (!link_to) {
        port_fatal("online match: %s\n", err);
    }
}

/* until there is another player this one can play with */
static void meet(void) {
    double t0 = now_s(), sent = 0;
    int failed = 0, i;
    char text[100] = "Waiting for the other player";

    hello_make();
    if (!opt.port) {
        snprintf(text, sizeof(text), "Waiting for the other player\nthe code: %s", opt.code);
    }
    while (other < 0 || !met_us) {
        /* (it is waited for all the same: a connection may still come about, or somebody else come, or the
           same player again from elsewhere) */
        show(other < 0 && nl_unreached(link_to)
                 ? "The other player was found, but can't be reached directly from here: another network, or a TURN "
                   "server, may help"
                 : text);
        if (now_s() - sent > 0.1) {
            hello_send();
            sent = now_s();
        }
        if (!wait_turn(t0)) {
            stop(1, "the connection to the other player is lost");
        }
        if (gone) {
            stop(5, "the other player left before the match");
        }
        if (other < 0 && nl_broken(link_to)) {
            char why[400];

            snprintf(why, sizeof(why), "the signaling server %s: %s", opt.room.server, nl_broken(link_to));
            stop(1, why);
        }
        for (i = failed; other < 0 && i < nl_others(link_to); i++) {
            if (nl_gone(link_to, i) && i == failed) {
                failed++;
                if (!nl_unreached(link_to)) {
                    port_log("online match: one who had the code left\n");
                }
            }
        }
    }
}

void net_init(void) {
    if (opt.on || opt.rules) {
        port_match_begin();
    }
    if (!opt.on) {
        return;
    }
    me = net_player();
    atexit(leaving);
    link_open();
    meet();
    session = ns_new(2, me, opt.delay);
    if (!session) {
        port_fatal("out of memory\n");
    }
    if (opt.log) {
        net_log = fopen(opt.log, "w");
        if (!net_log) {
            port_fatal("can't write %s\n", opt.log);
        }
    }
    host_input_player = me;
    host_input_match = match_pads;
    port_log("online match: it begins (input delay %d)\n", opt.delay);
    tell(me == 0 ? "The other player is here" : "The other player is here\nand chooses in the menus", 8);
}

/* (the other may lack our last pads, and either the other's last digests) */
void net_finish(void) {
    double t0 = now_s(), acked = 0;

    if (!session || over) {
        return;
    }
    over = 1;
    while (!gone && now_s() - t0 < 5) {
        if (now_s() - last_sent > RESEND) {
            send_packet();
        }
        pump();
        if (split.asked || ns_desync(session, NULL, NULL)) {
            differs(port_vblanks - 1);
        }
        if (acked == 0 && ns_acked(session, 1 - me) >= ns_next_local(session)) {
            acked = now_s();
        }
        if (acked != 0 && ns_compared(session) >= port_vblanks) {
            break;
        }
        nl_wait(link_to, WAIT_MS);
    }
    account();
    if (acked != 0) { /* (the other may still lack this one's last digests) */
        for (t0 = now_s(); !gone && now_s() - t0 < 0.3;) {
            if (now_s() - last_sent > RESEND) {
                send_packet();
            }
            pump();
            nl_wait(link_to, WAIT_MS);
        }
    }
    goodbye();
    log_close();
}
