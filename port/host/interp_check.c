/* MechaJudgeLA: --interp-check, whether the pictures between the game's
   frames (interp.c) are what they should be (docs/PORT.md, "Pictures
   between the frames"; port/tools/interp_check.py runs it):

   - The frame about to be shown, drawn again as those pictures are but not
     moved, is the frame, pixel for pixel, when it is shown.
   - The picture half way holds nothing that is in neither of the two
     frames it is between: each of its pixels has a colour that is (or lies
     between ones that are) within REACH pixels of there in one of them.  A
     primitive drawn across the screen, or a hole, isn't. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "host.h"

int host_interp_check;

#define REACH 8  /* of the PlayStation's pixels */
#define NEAR 24  /* of 255: the dithering's, and what blending makes */

typedef struct Picture {
    uint8_t *px; /* 4 bytes each */
    int w, h, room;
} Picture;

static struct {
    Picture last, half, own;
    Picture low, high, tmp; /* the least and the most of each colour around */
    uint32_t same;
    int wait;
    unsigned long frames, differ, strange, over;
    uint32_t first, first_over;
    int worst;
    uint32_t worst_at;
} chk;

static void report(void) {
    fprintf(stderr, "interp-check: %lu frames drawn again, %lu differ (the first: %u)\n"
            "interp-check: half way %.2f pixels a picture are in neither frame, at most %d (%u), %lu pictures have over %d (the first: %u)\n",
            chk.frames, chk.differ, chk.first, chk.frames ? (double) chk.strange / (double) chk.frames : 0, chk.worst, chk.worst_at,
            chk.over, host_interp_limit, chk.first_over);
}

int host_interp_limit = 200;

static void room(Picture *p, int w, int h) {
    if (w * h > p->room) {
        p->px = realloc(p->px, (size_t) (w * h) * 4);
        if (!p->px) {
            port_fatal("out of memory\n");
        }
        p->room = w * h;
    }
    p->w = w;
    p->h = h;
}

static void keep(Picture *p, const uint32_t *px, int w, int h) {
    room(p, px ? w : 0, px ? h : 0);
    if (px) {
        memcpy(p->px, px, (size_t) (w * h) * 4);
    }
}

/* the least (or the most) within r of each place along lines of n */
static void along(uint8_t *out, const uint8_t *in, int n, int step, int lines, int next, int r, int most) {
    int line, i, k, c;

    for (line = 0; line < lines; line++) {
        for (i = 0; i < n; i++) {
            int from = i - r < 0 ? 0 : i - r, to = i + r >= n ? n - 1 : i + r;

            for (c = 0; c < 3; c++) {
                const uint8_t *p = in + (line * next + from * step) * 4 + c;
                uint8_t v = *p;

                for (k = from; k <= to; k++, p += step * 4) {
                    v = most ? (*p > v ? *p : v) : (*p < v ? *p : v);
                }
                out[(line * next + i * step) * 4 + c] = v;
            }
        }
    }
}

static void around(Picture *out, const Picture *p, int r, int most) {
    room(&chk.tmp, p->w, p->h);
    room(out, p->w, p->h);
    along(chk.tmp.px, p->px, p->w, 1, p->h, p->w, r, most);
    along(out->px, chk.tmp.px, p->h, p->w, p->w, 1, r, most);
}

/* the pixels of the picture half way that are in neither */
static int strange(void) {
    static uint8_t *known;
    static int n_known;
    const Picture *of[2] = { &chk.last, &chk.own };
    int n = chk.half.w * chk.half.h, i, j, c, count = 0, r = REACH * (chk.half.h / 200 ? chk.half.h / 200 : 1);

    if (chk.last.w != chk.half.w || chk.own.w != chk.half.w || chk.last.h != chk.half.h || chk.own.h != chk.half.h) {
        return 0;
    }
    if (n > n_known) {
        known = realloc(known, (size_t) n);
        n_known = n;
        if (!known) {
            port_fatal("out of memory\n");
        }
    }
    memset(known, 0, (size_t) n);
    for (j = 0; j < 2; j++) {
        around(&chk.low, of[j], r, 0);
        around(&chk.high, of[j], r, 1);
        for (i = 0; i < n; i++) {
            const uint8_t *p = &chk.half.px[i * 4], *lo = &chk.low.px[i * 4], *hi = &chk.high.px[i * 4];

            for (c = 0; c < 3 && p[c] + NEAR >= lo[c] && p[c] <= hi[c] + NEAR; c++) {
            }
            known[i] |= c == 3;
        }
    }
    for (i = 0; i < n; i++) {
        count += !known[i];
    }
    return count;
}

/* before each vertical blank's wait: a frame has just been shown */
void host_interp_checked(void) {
    const uint32_t *px;
    char path[1024];
    int w = 0, h = 0, n;
    Picture was;

    if (!host_interp_check) {
        return;
    }
    px = host_gl_picture(0, &w, &h);
    if (chk.wait) {
        chk.wait = 0;
        if (chk.frames++ == 0) {
            atexit(report);
        }
        if (host_gl_hash() != chk.same && chk.differ++ == 0) {
            chk.first = port_vblanks;
        }
        keep(&chk.own, px, w, h);
        n = strange();
        chk.strange += (unsigned long) n;
        if (n > chk.worst) {
            chk.worst = n;
            chk.worst_at = port_vblanks - 1;
        }
        if (n > host_interp_limit) {
            if (chk.over++ == 0) {
                chk.first_over = port_vblanks - 1;
            }
            if (host_interp_stats > 1) {
                fprintf(stderr, "frame %u: %d pixels of the picture after it in neither\n", port_vblanks - 1, n);
            }
        }
        was = chk.last;
        chk.last = chk.own;
        chk.own = was;
    } else {
        keep(&chk.last, px, w, h);
    }
    if (host_interp_ready()) {
        host_interp_draw(0.5);
        px = host_gl_picture(1, &w, &h);
        keep(&chk.half, px, w, h);
        host_interp_same();
        chk.same = host_gl_between_hash();
        if (host_gl_shots && (port_vblanks + 1) % (uint32_t) host_shot_every == 0) {
            snprintf(path, sizeof(path), "%s/%06u_again.bmp", host_gl_shots, port_vblanks + 1);
            host_gl_between_shot(path);
        }
        chk.wait = 1;
    }
}
