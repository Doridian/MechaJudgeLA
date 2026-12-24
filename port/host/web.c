/* MechaJudgeLA: the host in a browser's page (PORT_WEB, port/web/shell.html;
   docs/PORT.md, "In the browser").  From FutureTankSR's port/host/web.c
   (the same author: NOTICES.md).

   - The disc's .bin is the file the player gave, kept in the browser's
     storage (IndexedDB) as Blobs, never copied whole into memory: disc.c
     opens it by name and reads sectors from a cache of 1 MiB pieces, a piece
     the cache lacks read from the Blob (asynchronously: Asyncify unwinds
     the game's loop meanwhile).
   - The page makes the image's sha1 once, when the player gives it, with
     sha1.c (web_sum_...), and keeps it with the disc; disc.c compares it.
   - The frame's wait (pace.c) is the browser's turns.
   - The memory card is a file in IDBFS (/save), synced to IndexedDB after
     the game writes it.
   - The page's on-screen buttons are the pads' too (input.c).
   - The page can hold the game (its tab hidden, its menu open), have the
     picture made anew (the browser took WebGL's memory away) and have it
     cost less (a machine that can't keep up).

   The page's side is TypeScript, an emcc --js-library: the functions
   declared here without a body are port/host/web_lib.ts's. */
#include "web.h"

#ifdef PORT_WEB
#include <emscripten.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "EB18.h"
#include "host.h"
#include "sha1.h"
#include "wide.h"

/* ---- the disc's file ---- */

/* the page's file `path` (Module.discFiles, from port/web/game.ts): its handle
   (from 1) and size, 0 if the page has no such file */
int web_file_open(const char *path, double *size);

/* `n` bytes at `off` of file `h` from the cache of 1 MiB pieces: 1, or 0
   when a piece isn't there */
int web_read_cached(int h, double off, void *buf, int n);

/* the pieces that hold `n` bytes at `off` of file `h`, read from its Blob
   into the cache (the oldest pieces dropped past 64 MiB) */
int web_read_fetch(int h, double off, int n);

int host_web_file_open(const char *path, double *size) {
    return web_file_open(path, size);
}

int host_web_file_read(int h, long off, void *buf, int n) {
    if (web_read_cached(h, (double) off, buf, n)) {
        return 1;
    }
    return web_read_fetch(h, (double) off, n) && web_read_cached(h, (double) off, buf, n);
}

/* its sha1: the page gives the file's bytes in order, and keeps the sum's
   text with the file */
static Sha1 summing;

EMSCRIPTEN_KEEPALIVE void web_sum_begin(void) {
    sha1_init(&summing);
}

EMSCRIPTEN_KEEPALIVE void web_sum_add(const uint8_t *p, int n) {
    sha1_add(&summing, p, (size_t) n);
}

EMSCRIPTEN_KEEPALIVE const char *web_sum_end(void) {
    static char text[41];
    uint8_t sum[20];
    int i;

    sha1_end(&summing, sum);
    for (i = 0; i < 20; i++) {
        snprintf(text + 2 * i, 3, "%02x", sum[i]);
    }
    return text;
}

static int sum_of(const char *text, uint8_t sum[20]) {
    int i;
    unsigned v;

    for (i = 0; i < 20; i++) {
        if (sscanf(text + 2 * i, "%2x", &v) != 1) {
            return 0;
        }
        sum[i] = (uint8_t) v;
    }
    return 1;
}

/* whether it is the original disc's of this build's version (disc.c) */
EMSCRIPTEN_KEEPALIVE int web_sum_original(const char *text) {
    uint8_t sum[20];
    const char *v = strlen(text) == 40 && sum_of(text, sum) ? host_disc_known(sum) : NULL;

    return v != NULL && strcmp(v, PORT_VERSION_NAME) == 0;
}

void web_file_sum(int h, char *out);

int host_web_file_sum(int h, uint8_t sum[20]) {
    char text[41];

    web_file_sum(h, text);
    return strlen(text) == 40 && sum_of(text, sum);
}

/* ---- the frame's wait ---- */

/* the browser's turn until about `ms` from now: the next animation frame,
   or a timer while the page is hidden (no animation frames then).  The
   game goes on in a task of its own after the frame's callbacks: resumed
   inside one, it would hold the frame (its picture is the canvas as the
   thread gives it back) until its next wait, and draw over the picture
   that was to be shown in it */
void web_wait(double ms);

static double now_s(void) {
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double) ts.tv_sec + (double) ts.tv_nsec * 1e-9;
}

static double last_turn; /* when the last turn came */
static double waited;    /* the time in them, s */

static void turn(double ms) {
    double t = now_s();

    web_wait(ms);
    last_turn = now_s();
    waited += last_turn - t;
}

/* (a turn is a refresh of the display: with less than 5 ms left, the frame
   starts early rather than a refresh late) */
void host_web_sleep_until(double t) {
    double now;

    while ((now = now_s()) < t - 0.005) {
        turn((t - now) * 1000);
    }
}

void host_web_turn(void) {
    turn(0);
}

double host_web_turn_time(void) {
    return last_turn;
}

double web_display_hz(void);

double host_web_display_hz(void) {
    return web_display_hz();
}

/* the page holds the game: until it lets go */
int web_held(void);
void web_held_wait(void);

void host_web_breathe(void) {
    while (web_held()) {
        web_held_wait();
        last_turn = now_s();
    }
    if (now_s() - last_turn > 0.05) {
        turn(0);
    }
}

/* for the page's test (port/tools/web_check.mts): the vertical blanks so
   far, and the time the game has waited (ms) */
EMSCRIPTEN_KEEPALIVE uint32_t web_frames(void) {
    return port_vblanks;
}

EMSCRIPTEN_KEEPALIVE double web_waited_ms(void) {
    return waited * 1000;
}

/* and the pictures shown between the frames (--interpolate) */
EMSCRIPTEN_KEEPALIVE uint32_t web_between(void) {
    return (uint32_t) host_pace_between();
}

/* the pictures left out so far, as they came too late: the page has the
   picture made lighter when there are many (port/web/slow.ts;
   host_gl_lighter()'s answers) */
EMSCRIPTEN_KEEPALIVE uint32_t web_skipped(void) {
    return (uint32_t) host_pace_skipped();
}

EMSCRIPTEN_KEEPALIVE int web_lighter(void) {
    return host_renderer == HOST_GL ? host_gl_lighter() : 0;
}

/* the browser gave the canvas's WebGL context back, empty */
EMSCRIPTEN_KEEPALIVE void web_picture_lost(void) {
    host_video_lost();
}

/* --gl-check's counts so far, and the views built beside (a page's program has no atexit) */
EMSCRIPTEN_KEEPALIVE void web_gl_check(void) {
    host_gl_check_report();
    port_wide_report();
}

/* ---- the memory card ---- */

/* (port/web/page.ts, once the burst of writes is over) */
void web_cards_written(void);

void host_web_cards_written(void) {
    web_cards_written();
}

/* the page put another card's image in slot 1's file: the card out and in
   again at the next frame, a new one to the game (cards.c) */
EMSCRIPTEN_KEEPALIVE void web_card_reload(void) {
    host_card_change(0, "out");
    host_card_change(0, "in");
}

/* ---- the pads ---- */

int web_touch_buttons(int pad);

int web_touch_pad2(void);

int web_touch_shown(void);

uint16_t host_web_touch_buttons(int pad) {
    return (uint16_t) web_touch_buttons(pad);
}

int host_web_touch_pad2(void) {
    return web_touch_pad2();
}

int host_web_touch_shown(void) {
    return web_touch_shown();
}

/* ---- the mouse ---- */

void web_mouse_capture(int on);

int web_mouse_again(void);

void host_web_capture(int on) {
    web_mouse_capture(on);
}

int host_web_capture_again(void) {
    return web_mouse_again();
}

void web_key_name(const char *us, char *own, int size);

void host_web_key_name(const char *us, char *own, int size) {
    web_key_name(us, own, size);
}

/* (port/web/mouse.ts) the captured mouse moved, in the mouse's own counts
   where the browser has them; and the browser let it go: by Esc, which the
   page never sees, or because the page isn't in front any more, which doesn't
   stop a match online */
EMSCRIPTEN_KEEPALIVE void web_mouse_moved(double x, double y) {
    host_input_motion(x, y);
}

EMSCRIPTEN_KEEPALIVE void web_mouse_lost(int by_hand) {
    host_input_capture_lost(by_hand || host_input_player < 0);
}

/* the button (input.c's bit) that does `action` for pad 0 or 1, as the player
   has chosen among the game's controller options: D_800AAC50's 14, in
   67EB8's order (D_8009BFD4: 0 to 3 forward, back, left, right; 4 to 7 the
   gun, heavy, special, jump; 8 the next target; 9 action; 10, 11 jink left,
   right; 12 the camera; 13 the map).  0: the game hasn't set them yet */
EMSCRIPTEN_KEEPALIVE int web_pad_button(int pad, int action) {
    if (host_input_player >= 0) {
        pad = host_input_player; /* (this machine's own player) */
    }
    if (pad < 0 || pad > 1 || action < 0 || action > 13) {
        return 0;
    }
    return (int) (D_800AAC50[pad].unk0[action] >> 16);
}

/* (SDL's emscripten driver has no rumble) */
void web_rumble(int pad, double strong, double weak);

void host_web_rumble(int pad, double strong, double weak) {
    web_rumble(pad, strong, weak);
}

#endif /* PORT_WEB */
