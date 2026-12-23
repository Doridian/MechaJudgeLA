/* MechaJudgeLA: an emulator's timing, for checking the port against it
   (--timing, docs/PORT.md "Checking the port against the emulator").

   The port has no clock but the vertical blank, and its work takes no
   time.  On the PlayStation the game's work takes time and the game sees
   it: how many vertical blanks a frame of the menus took, in which of them
   a file's last sector came, whether the GPU is still drawing.  So a run of
   the port can't be frame for frame an emulator's on its own.

   With --timing TRACE it is.  TRACE is psx_run's $PSX_RUN_TRACE of the
   original's run in an emulator: in order, the library calls the game made
   whose answers depend on time, each interrupt's callback with what it
   called, and each read of the game's two clocks, all with the frame they
   were in.  Each such call or read of the port's finds the emulator's: the
   emulator's callbacks before it are made first, vertical blanks run until
   the port's frame is the emulator's, and the call returns what the
   emulator's returned.  What the game reads of its own clocks isn't
   replaced but checked: the first value that differs is reported.  The
   rest (the game's C, the libraries, the GPU, the MDEC) is the port's own:
   whatever then differs from the emulator is a bug.

   The trace is a sequence of calls and reads of the game's main line, with
   the callbacks among them; what a callback calls is only the callback's,
   and the port's callback (the one made for it) finds it there.

   Between two calls the emulator's interrupts come anywhere in the game's
   work.  The trace says how many of the game's functions the main line had
   entered or left since its last event, and the port's build for this
   (PORT_TIMING: -finstrument-functions) counts them too, so a callback comes
   between the same two of them.

   The method is FutureTankSR's (port/host/timing.c there, the same author:
   NOTICES.md); the callbacks as intervals and the clocks' reads are this
   game's, which lives on interrupts and two volatile counters.

   The frames are psx_run's: the port's frame n ends where the emulator's
   n-th retro_run() does, at the vertical blank (port_vblanks == n then).
   Something in the emulator's frame F happened after the blank that ended
   frame F - 1: the port gets to port_vblanks == F - 1 for it. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"
#include "libgpu_port.h"
#include "libspu_port.h"
#include "port.h"

/* the hooks: the port's, the PlayStation's symbol, psx_run's flags (S,
   which psx_run doesn't read: a point to bring the frame to, but no answer
   the port needs: the port's call is let go if the emulator's next isn't it).
   Several symbols may be one hook: a callback the game sets in turn. */
static const struct {
    int hook;
    const char *name;
    const char *psx;
    const char *flags;
} hooks[] = {
    { PORT_T_VSYNC, "VSync", "VSync", "R" },
    { PORT_T_DRAWSYNC, "DrawSync", "DrawSync", "R" },
    { PORT_T_CDSYNC, "CdSync", "CdSync", "R@5x2" },
    { PORT_T_CDREADY, "CdReady", "CdReady", "R@5x2" },
    { PORT_T_CDCONTROL, "CdControl", "CdControl", "R@6x2" },
    { PORT_T_CDCONTROLF, "CdControlF", "CdControlF", "R" },
    { PORT_T_CDCONTROLB, "CdControlB", "CdControlB", "R@6x2" },
    /* (its first three words: a sector's header, which says which one the
       emulator's drive was at) */
    { PORT_T_CDGETSECTOR, "CdGetSector", "CdGetSector", "R@4x3" },
    { PORT_T_CDSEARCHFILE, "CdSearchFile", "CdSearchFile", "R" },
    { PORT_T_CDINIT, "CdInit", "CdInit", "R" },
    { PORT_T_DECDCTINSYNC, "DecDCTinSync", "DecDCTinSync", "R" },
    { PORT_T_DECDCTOUTSYNC, "DecDCToutSync", "DecDCToutSync", "R" },
    /* the frame only */
    { PORT_T_SETDISPMASK, "SetDispMask", "SetDispMask", "RS" },
    { PORT_T_PUTDISPENV, "PutDispEnv", "PutDispEnv", "RS" },
    { PORT_T_LOADIMAGE, "LoadImage", "LoadImage", "ES" },
    /* (its entry: psx_run's $PSX_RUN_RAM_AT, --digest-at's point too) */
    { PORT_T_DRAWOTAG, "DrawOTag", "DrawOTag", "ES" },
    /* (119FC's func_800222CC works a voice's volume out, then sets it: the
       vertical blank's callback can come between the two) */
    { PORT_T_SPUVOICE, "SpuNSetVoiceAttr", "SpuNSetVoiceAttr", "ES" },
    /* the callbacks the game sets.  VSyncCallback's: EB18's (the clocks),
       its card's, the movies' */
    { PORT_T_VSYNC_CB, "VSyncCallback", "func_8001EFF8", "I" },
    { PORT_T_VSYNC_CB, "VSyncCallback", "func_80020024", "I" },
    { PORT_T_VSYNC_CB, "VSyncCallback", "func_80086D74", "I" },
    /* CdSyncCallback's and CdReadyCallback's: CA7C's, the movies' (78EC8) */
    { PORT_T_CDSYNC_CB, "CdSyncCallback", "func_8001C614", "I" },
    { PORT_T_CDSYNC_CB, "CdSyncCallback", "func_80088D74", "I" },
    { PORT_T_CDREADY_CB, "CdReadyCallback", "func_8001C808", "I" },
    { PORT_T_CDREADY_CB, "CdReadyCallback", "func_80088A1C", "I" },
    /* DecDCToutCallback's (a movie's slice) */
    { PORT_T_DECDCTOUT_CB, "DecDCToutCallback", "func_80085074", "I" },
    /* SpuSetTransferCallback's: 119FC's, the movies'; SpuSetIRQCallback's:
       12C84's stream, the movies' */
    { PORT_T_SPU_TRANSFER_CB, "SpuTransferCallback", "func_8002139C", "I" },
    { PORT_T_SPU_TRANSFER_CB, "SpuTransferCallback", "func_80086950", "I" },
    { PORT_T_SPU_IRQ_CB, "SpuIRQCallback", "func_80022FA8", "I" },
    { PORT_T_SPU_IRQ_CB, "SpuIRQCallback", "func_80086AC0", "I" },
    /* the cards' events' handlers (EB18's func_80020120 opens them in this order:
       software, then hardware, each done, error, timeout, new) */
    { PORT_T_CARD_EVENT + 0, "SwCARD.IOE", "func_8001FAB8", "I" },
    { PORT_T_CARD_EVENT + 1, "SwCARD.ERROR", "func_8001FF44", "I" },
    { PORT_T_CARD_EVENT + 2, "SwCARD.TIMOUT", "func_8001FE40", "I" },
    { PORT_T_CARD_EVENT + 3, "SwCARD.NEW", "func_8001FD28", "I" },
    { PORT_T_CARD_EVENT + 4, "HwCARD.IOE", "func_8001F394", "I" },
    { PORT_T_CARD_EVENT + 5, "HwCARD.ERROR", "func_8001F968", "I" },
    { PORT_T_CARD_EVENT + 6, "HwCARD.TIMOUT", "func_8001F818", "I" },
    { PORT_T_CARD_EVENT + 7, "HwCARD.NEW", "func_8001F784", "I" },
    /* the pads' buffers (PadInitDirect's, EB18): LIBPAD fills them some time
       after the vertical blank, as the pads answer */
    { PORT_T_PAD + 0, "pad 1's buffer", "D_800A78F0", "B" },
    { PORT_T_PAD + 1, "pad 2's buffer", "D_800A78F0+0x24", "B" },
    /* the clocks (port_clock) */
    { PORT_T_CLOCK, "clock", "D_8009FA2C", "C" },
    { PORT_T_GAME_CLOCK, "game clock", "D_8009FA60", "C" },
    /* 119FC's lock, voices to key on and voices to key off: a store of the
       main line's counts as a function entered does (port_step) */
    { PORT_T_CLOCK, "", "D_800A07A8+0x10", "P" },
    { PORT_T_CLOCK, "", "D_800A07A8+0x14", "P" },
    { PORT_T_CLOCK, "", "D_800A07A8+0x18", "P" },
    /* a picture to show at the next vertical blank */
    { PORT_T_CLOCK, "", "D_8009FA3C", "P" },
    /* the pads' buffers as the main line reads their buttons (EB18's
       func_8001EF8C): they may be filled right before or after */
    { PORT_T_CLOCK, "", "D_800A78F0", "L" },
    { PORT_T_CLOCK, "", "D_800A78F0+0x24", "L" },
};
#define NHOOKS (sizeof(hooks) / sizeof(hooks[0]))

typedef struct Event {
    uint32_t frame;
    uint32_t a, b;   /* E, I: $a0 $a1; R: $v0; L, W: the value, the pc */
    uint32_t n;      /* L, W: times in a row; I: the functions entered or left before it */
    uint32_t end;    /* I: the event after its last */
    uint32_t words;  /* what the call wrote: where its words are, and how many */
    uint32_t nwords;
    uint8_t hook;
    char kind;       /* E R I L W */
    uint8_t sync;    /* S */
} Event;

static Event *ev;
static size_t nev;
static uint32_t *words;
static int active;
static uint32_t log_from = 1, log_to; /* $PORT_TIMING_LOG=A-B: each call in frames A-B */
static void (*deliver[PORT_TIMING_HOOKS])(uint32_t a0, uint32_t a1);
static uint32_t last_words[PORT_TIMING_HOOKS], last_nwords[PORT_TIMING_HOOKS];

/* where the port is: the main line (0), or in a callback (1), or in one
   that came during another (2 and on) */
#define LEVELS 8
static struct {
    size_t next; /* the emulator's next event */
    size_t end;
    uint32_t used; /* of a clock's N reads in a row at `next`, those made */
} line[LEVELS];
static int level;
static uint32_t steps; /* functions entered or left since the main line's last event */
static size_t idle_at; /* port_timing_idle(): where the last was */
static unsigned idles;

/* what happened, for the summary */
static unsigned long matched, skipped, extra, late, delivered, clocks_differ, cards_differ;
static unsigned reports;

static const char *hook_name(int hook) {
    size_t i;

    for (i = 0; i < NHOOKS; i++) {
        if (hooks[i].hook == hook) {
            return hooks[i].name;
        }
    }
    return "?";
}

int port_timing_following(void) {
    return active;
}

/* psx_run's $PSX_RUN_HOOKS but for the addresses: SYMBOL NAME FLAGS */
void host_timing_list(void) {
    size_t i;

    for (i = 0; i < NHOOKS; i++) {
        printf("%s %s %s\n", hooks[i].psx, hooks[i].psx, hooks[i].flags);
    }
}

static void report(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
static void report(const char *fmt, ...) {
    va_list ap;

    if (reports++ < 60) {
        fprintf(stderr, "timing: frame %u: ", port_vblanks + 1);
        va_start(ap, fmt);
        vfprintf(stderr, fmt, ap);
        va_end(ap);
    }
}

static void summary(void) {
    fprintf(stderr,
            "timing: %lu calls and reads followed, %lu callbacks made; %lu of the emulator's calls passed over, "
            "%lu made that it didn't, %lu late, %lu clock values different, %lu cards' events; trace at %zu of %zu\n",
            matched, delivered, skipped, extra, late, clocks_differ, cards_differ, line[0].next, nev);
}

int host_timing_status(void) {
    return skipped || extra || late || clocks_differ || cards_differ ? 4 : 0;
}

void port_timing_same(const char *what, uint32_t ours, uint32_t theirs) {
    if (ours != theirs) {
        cards_differ++;
        report("%s is 0x%x, the emulator's 0x%x\n", what, ours, theirs);
    }
}

static int gpu_call(int call, uint32_t *value) {
    static const struct {
        int hook;
        char kind;
    } hook[] = {
        [LIBGPU_T_DRAWSYNC] = { PORT_T_DRAWSYNC, 'R' },     [LIBGPU_T_SETDISPMASK] = { PORT_T_SETDISPMASK, 'R' },
        [LIBGPU_T_PUTDISPENV] = { PORT_T_PUTDISPENV, 'R' }, [LIBGPU_T_LOADIMAGE] = { PORT_T_LOADIMAGE, 'E' },
        [LIBGPU_T_DRAWOTAG] = { PORT_T_DRAWOTAG, 'E' },
    };
    return port_timing_call(hook[call].hook, hook[call].kind, -1, value);
}

void port_step(void);

static void spu_voice_call(void) {
    (void) port_timing_call(PORT_T_SPUVOICE, 'E', -1, NULL);
}

static void spu_transfer_cb(uint32_t a0, uint32_t a1) {
    (void) a0;
    (void) a1;
    libspu_port_transfer_callback();
}

static void spu_irq_cb(uint32_t a0, uint32_t a1) {
    (void) a0;
    (void) a1;
    libspu_port_irq_callback();
}

static void *grow(void *p, size_t n, size_t *cap, size_t size) {
    if (n < *cap) {
        return p;
    }
    *cap = *cap ? *cap * 2 : 1 << 16;
    p = realloc(p, *cap * size);
    if (!p) {
        port_fatal("out of memory\n");
    }
    return p;
}

/* the trace being read */
static struct {
    size_t cap, wcap, nw;
    size_t open[LEVELS]; /* the callbacks being read */
    int depth;
} rd;

static void read_line(char *text) {
    char name[64], kind;
    unsigned long frame, a = 0, b = 0, n = 0;
    size_t h;
    int used = 0;
    Event *e;

    if (sscanf(text, "%lu %c %63s %n", &frame, &kind, name, &used) < 3) {
        return;
    }
    for (h = 0; h < NHOOKS && strcmp(hooks[h].psx, name) != 0; h++) {
    }
    if (h == NHOOKS) {
        return;
    }
    if (kind == 'M') { /* what the call just returned from wrote */
        char *p = text + used, *end;
        unsigned long count = strtoul(p, &end, 10), k;

        if (nev == 0) {
            return;
        }
        ev[nev - 1].words = (uint32_t) rd.nw;
        ev[nev - 1].nwords = (uint32_t) count;
        for (k = 0; k < count; k++) {
            p = end;
            words = grow(words, rd.nw, &rd.wcap, sizeof(*words));
            words[rd.nw++] = (uint32_t) strtoul(p, &end, 10);
        }
        return;
    }
    if (kind == 'O') {
        if (rd.depth > 0) {
            ev[rd.open[--rd.depth]].end = (uint32_t) nev;
        }
        return;
    }
    if (kind == 'L' || kind == 'W') {
        (void) sscanf(text + used, "%lu %lx %lu", &a, &b, &n);
        /* (a clock stepped, `lw`, `addiu`, `sw`: one access of the C's) */
        if (kind == 'W' && nev > 0 && ev[nev - 1].kind == 'L' && ev[nev - 1].hook == hooks[h].hook &&
            ev[nev - 1].n == 1 && b - ev[nev - 1].b <= 16) {
            return;
        }
    } else {
        (void) sscanf(text + used, "%lu %lu %lu", &a, &b, &n);
    }
    ev = grow(ev, nev, &rd.cap, sizeof(*ev));
    e = &ev[nev++];
    memset(e, 0, sizeof(*e));
    e->frame = (uint32_t) frame;
    e->a = (uint32_t) a;
    e->b = (uint32_t) b;
    e->n = (uint32_t) n;
    e->hook = (uint8_t) hooks[h].hook;
    e->kind = kind;
    e->sync = strchr(hooks[h].flags, 'S') != NULL;
    e->end = (uint32_t) nev;
    if (kind == 'I') {
        if (rd.depth == LEVELS - 1) {
            port_fatal("the emulator's trace: more than %d callbacks in one another\n", LEVELS - 1);
        }
        rd.open[rd.depth++] = nev - 1;
    }
}

/* ---- the emulator running beside the port (PORT_BOT: port/tools/bot_play.py) ----
   Its trace comes a frame at a time, once it has the pads for it; the frame
   ends with a line "F".  Lines "U WHAT VALUE" are --unset's. */
static FILE *live_trace, *live_pads;
static uint16_t (*live_buttons)(uint32_t frame);

static int fetch(void) {
#ifdef PORT_BOT
    static uint32_t live_frame;
    char text[1024], what[16];
    int value;

    if (!live_trace) {
        return 0;
    }
    do {
        uint16_t b;

        live_frame++;
        active = 0; /* (what it asks the game's functions isn't the game's doing) */
        b = live_buttons(live_frame);
        active = 1;
        fprintf(live_pads, "%x\n", b);
        fflush(live_pads);
        for (;;) {
            if (!fgets(text, sizeof(text), live_trace)) {
                port_fatal("the emulator has stopped\n");
            }
            if (text[0] == 'F') {
                break;
            }
            if (text[0] == 'U') {
                if (sscanf(text + 1, "%15s %d", what, &value) == 2) {
                    port_unset_add(what, value);
                }
                continue;
            }
            read_line(text);
        }
    } while (rd.depth > 0);
    line[0].end = nev;
    return 1;
#else
    (void) live_buttons;
    return 0;
#endif
}

/* whether the trace goes on after what the main line has had of it */
static int more(void) {
    while (line[0].next >= nev) {
        if (!fetch()) {
            return 0;
        }
    }
    return 1;
}

void host_timing_live(const char *pads, uint16_t (*buttons)(uint32_t frame)) {
    live_pads = fopen(pads, "w");
    if (!live_pads) {
        port_fatal("%s: can't write it\n", pads);
    }
    live_buttons = buttons;
}

void host_timing_load(const char *path) {
    FILE *f = fopen(path, "r");
    char text[1024];

    if (!f) {
        port_fatal("%s: can't read it\n", path);
    }
    if (live_pads) {
        live_trace = f;
    } else {
        while (fgets(text, sizeof(text), f)) {
            read_line(text);
        }
        fclose(f);
        while (rd.depth > 0) {
            ev[rd.open[--rd.depth]].end = (uint32_t) nev;
        }
    }
    active = 1;
    line[0].next = 0;
    line[0].end = nev;
    if (getenv("PORT_TIMING_LOG")) {
        sscanf(getenv("PORT_TIMING_LOG"), "%u-%u", &log_from, &log_to);
    }
    libgpu_port_set_timing(gpu_call);
    libspu_port_callbacks_by_host();
    libspu_port_set_voice_call(spu_voice_call, port_step);
    port_timing_set_callback(PORT_T_SPU_TRANSFER_CB, spu_transfer_cb);
    port_timing_set_callback(PORT_T_SPU_IRQ_CB, spu_irq_cb);
    atexit(summary);
}

void port_timing_set_callback(int hook, void (*fn)(uint32_t a0, uint32_t a1)) {
    deliver[hook] = fn;
}

static int logged(void) {
    return port_vblanks + 1 >= log_from && port_vblanks + 1 <= log_to;
}

/* the vertical blanks to the emulator's frame (port_vblanks == frame - 1) */
static void sync_to(uint32_t frame) {
    while (port_vblanks + 1 < frame) {
        port_vblank();
    }
    if (port_vblanks + 1 > frame) {
        late++;
        report("the emulator is at %u: the port is late\n", frame);
    }
}

static size_t pass(size_t upto);

/* one of the emulator's callbacks, event i of the line the port is on */
static void callback(size_t i) {
    size_t n;
    const Event at = ev[i], *e = &at; /* (ev may move) */

    sync_to(e->frame);
    if (logged()) {
        fprintf(stderr, "timing: frame %u: the callback %s (%u)\n", port_vblanks + 1, hook_name(e->hook), e->a);
    }
    if (!deliver[e->hook]) {
        skipped++;
        report("%s: the port has no such callback set\n", hook_name(e->hook));
        return;
    }
    delivered++;
    level++;
    line[level].next = i + 1;
    line[level].end = e->end;
    line[level].used = 0;
    deliver[e->hook](e->a, e->b);
    /* (those that came during it, after its last call) */
    i = line[level].next;
    n = pass(e->end);
    if (n && e->end < nev) { /* (else the trace ends in it) */
        skipped += n;
        report("%s: the emulator's went on to %s %c\n", hook_name(e->hook), hook_name(ev[i].hook), ev[i].kind);
    }
    level--;
    if (level == 0) {
        steps = 0;
    }
}

/* the line's next event passed over up to event `upto`, its callbacks
   made; *n counts the calls among them */
static size_t pass(size_t upto) {
    size_t n = 0;

    while (line[level].next < upto) {
        size_t i = line[level].next;
        const Event *e = &ev[i];

        if (e->kind == 'I') {
            line[level].next = e->end;
            line[level].used = 0;
            callback(i);
            continue;
        }
        n += !e->sync && line[level].used == 0;
        line[level].next = i + 1;
        line[level].used = 0;
    }
    return n;
}

/* how far ahead a call looks for the emulator's: past what a wait polled,
   but not to another time (a call the emulator didn't make) */
#define AHEAD 4000
#define AHEAD_FRAMES 120

/* The emulator's next event of this hook and kind on this line; line[].end
   if it has none near. */
static size_t find(int hook, char kind, int sync_only) {
    size_t i = line[level].next, tried = 0;
    uint32_t from = i < line[level].end ? ev[i].frame : 0;

    for (;; i = ev[i].kind == 'I' ? ev[i].end : i + 1) {
        const Event *e;

        while (i >= line[level].end && level == 0 && fetch()) {
        }
        if (i >= line[level].end) {
            break;
        }
        e = &ev[i];

        if (e->kind == 'I') {
            continue;
        }
        if (e->hook == hook && (e->kind == kind || (kind == 'L' && e->kind == 'W'))) {
            return i;
        }
        if (sync_only && !e->sync) {
            break;
        }
        if (++tried > AHEAD || e->frame > from + AHEAD_FRAMES) {
            break;
        }
    }
    return line[level].end;
}

/* the event found: everything before it, then its frame */
static const Event *arrive(size_t i) {
    int hook = ev[i].hook;
    size_t n = pass(i);

    if (n) {
        report("%zu of the emulator's calls and reads passed over, to its %s in frame %u\n", n, hook_name(hook),
               ev[i].frame);
        skipped += n;
    }
    sync_to(ev[i].frame);
    matched++;
    return &ev[i];
}

int port_timing_call(int hook, char kind, long key, uint32_t *value) {
    const Event *e;
    size_t i;

    (void) key;
    if (!active || !more()) {
        return 0;
    }
    i = find(hook, kind, hook >= PORT_T_SYNC_ONLY);
    if (logged()) {
        const Event *o = line[level].next < line[level].end ? &ev[line[level].next] : NULL;

        fprintf(stderr, "timing: frame %u: %sthe port's %s %c; the emulator's next: frame %u %s %c %u%s\n",
                port_vblanks + 1, level ? "  " : "", hook_name(hook), kind, o ? o->frame : 0,
                o ? hook_name(o->hook) : "-", o ? o->kind : '-', o ? o->a : 0, i == line[level].end ? ": none" : "");
    }
    if (i == line[level].end) {
        /* (in the trace's last frame it may be past its end) */
        if (hook < PORT_T_SYNC_ONLY && (level || port_vblanks + 1 < ev[nev - 1].frame)) {
            extra++;
            report("the port's %s: the emulator made no such call here\n", hook_name(hook));
        }
        return 0;
    }
    e = arrive(i);
    if (hook == PORT_T_DRAWOTAG) {
        host_digest_point(e->frame); /* (--digest-at's dumps: psx_run's $PSX_RUN_RAM_AT) */
    }
    if (value) {
        *value = e->a;
    }
    last_words[hook] = e->words;
    last_nwords[hook] = e->nwords;
    line[level].next = i + 1;
    line[level].used = 0;
    if (level == 0) {
        steps = 0;
    }
    return 1;
}

const uint32_t *port_timing_words(int hook, uint32_t *n) {
    *n = last_nwords[hook];
    return *n ? words + last_words[hook] : NULL;
}

/* A read (or a write) of one of the game's clocks. */
volatile int32_t *port_clock(volatile int32_t *clock, int which) {
    int hook = which ? PORT_T_GAME_CLOCK : PORT_T_CLOCK;
    const Event *e;
    size_t i;

    if (!active || !more()) {
        return clock;
    }
    i = find(hook, 'L', 0);
    if (i == line[level].end) {
        if (logged()) {
            fprintf(stderr, "timing: frame %u: the port's %s: none\n", port_vblanks + 1, hook_name(hook));
        }
        if (level || port_vblanks + 1 < ev[nev - 1].frame) {
            extra++;
            report("the port reads the %s: the emulator didn't here\n", hook_name(hook));
        }
        return clock;
    }
    if (i > line[level].next || ev[i].frame > port_vblanks + 1) {
        if (i > line[level].next) {
            arrive(i);
        } else {
            sync_to(ev[i].frame);
            matched++;
        }
    }
    e = &ev[i];
    if (logged()) {
        fprintf(stderr, "timing: frame %u: %sthe port's %s %d; the emulator's: %u at %08x (%u of %u)\n",
                port_vblanks + 1, level ? "  " : "", hook_name(hook), *clock, e->a, e->b, line[level].used + 1, e->n);
    }
    if (e->kind == 'L' && e->a != (uint32_t) *clock) {
        if (clocks_differ++ < 10) {
            report("the %s is %d, the emulator's %u (read at %08x)\n", hook_name(hook), *clock, e->a, e->b);
        }
    }
    if (level == 0) {
        steps = 0;
    }
    if (++line[level].used >= e->n) {
        line[level].next = i + 1;
        line[level].used = 0;
    }
    return clock;
}

/* the functions in src/ that only the port has (tools/port_hooks.py):
   OFFSET NAME, the offset from host_timing_load() */
static long skips[256];
static size_t nskips;

void host_timing_skip(const char *path) {
    FILE *f = fopen(path, "r");
    char text[256];

    if (!f) {
        port_fatal("%s: can't read it\n", path);
    }
    while (fgets(text, sizeof(text), f)) {
        if (nskips == sizeof(skips) / sizeof(skips[0])) {
            port_fatal("%s: too many functions\n", path);
        }
        skips[nskips++] = strtol(text, NULL, 10);
    }
    fclose(f);
}

/* A step of the main line's (a function of the game's entered or left, a store
   of flag P's, a write to an SPU voice's registers: tools/port_hooks.py's
   `regs`): the callbacks the emulator's had before it. */
void port_step(void) {
    if (!active || level != 0) {
        return;
    }
    steps++;
    while (more() && ev[line[0].next].kind == 'I' && ev[line[0].next].n < steps) {
        pass(ev[line[0].next].end);
        steps = 1;
    }
}

/* a function of the game's entered or left */
static void step(void *fn) {
    size_t i;

    for (i = 0; i < nskips; i++) {
        if ((char *) fn - (char *) host_timing_load == skips[i]) {
            return;
        }
    }
    port_step();
}

void __cyg_profile_func_enter(void *fn, void *from);
void __cyg_profile_func_exit(void *fn, void *from);

void __cyg_profile_func_enter(void *fn, void *from) {
    (void) from;
    step(fn);
}

void __cyg_profile_func_exit(void *fn, void *from) {
    (void) from;
    step(fn);
}

/* No callback comes before the main line's next call or read of a clock: a
   wait without any of its own, whose condition isn't met, has ended by its
   timeout. */
int port_timing_went_on(void) {
    return active && level == 0 && more() && ev[line[0].next].kind != 'I';
}

/* A busy wait's turn (port_idle()): the emulator's next callback, past the
   reads of the clocks the wait made before it; a call next instead is the
   wait's own, to be made again.  0: not following. */
int port_timing_idle(void) {
    size_t i;

    if (!active || !more()) {
        return 0;
    }
    if (level > 0) {
        return 1; /* (a callback's waits are for its own calls' answers) */
    }
    if (idle_at == line[0].next) {
        idles++;
    } else {
        idles = 0;
    }
    for (i = line[0].next; (i < nev || fetch()) && ev[i].kind != 'I'; i++) {
        if (ev[i].kind != 'L' && idles < 2) {
            idle_at = line[0].next;
            return 1;
        }
    }
    if (idles >= 2) {
        /* the port still waits where the emulator went on */
        for (i = line[0].next; (i < nev || fetch()) && ev[i].kind != 'I'; i++) {
        }
        report("the port waits, the emulator went on to %s %c in frame %u\n", hook_name(ev[line[0].next].hook),
               ev[line[0].next].kind, ev[line[0].next].frame);
        late++;
    }
    if (i >= nev) {
        line[0].next = nev;
        return 1;
    }
    line[0].next = i;
    line[0].used = 0;
    pass(ev[i].end);
    idle_at = line[0].next;
    idles = 0;
    return 1;
}
