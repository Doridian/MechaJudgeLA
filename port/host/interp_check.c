/* MechaJudgeLA: --interp-check, whether the pictures between the game's
   frames (interp.c) are what they should be (docs/PORT.md, "Pictures
   between the frames"; port/tools/interp_check.py runs it):

   - The frame about to be shown, drawn again as those pictures are but not
     moved, is the frame when it is shown: pixel for pixel at scale 1,
     above it but for one in a thousand that is plainly another (a
     triangle's plane rounds otherwise at another place, and the 4:3 frame
     is drawn at VRAM's).
   - The picture half way holds nothing that is in neither of the two
     frames it is between: each of its pixels has a colour that is (or lies
     between ones that are) within REACH pixels of there in one of them.  A
     primitive drawn across the screen, or a hole, isn't.  And it isn't
     just the next frame, where the two differ. */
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
    Picture last, half, own, again;
    Picture way, last_way, next; /* of a picture that stays: what is shown in its place now, and was a blank ago; the next one */
    unsigned long steps, stuck;
    Picture low, high, tmp; /* the least and the most of each colour around */
    int off; /* the most pixels a frame drawn again was off by */
    int wait;
    unsigned long frames, differ, strange, over, unmoved;
    uint32_t first, first_over;
    int worst, moved;
    uint32_t worst_at;
} chk;

static void report(void) {
    fprintf(stderr, "interp-check: %lu frames drawn again, %lu differ (the first: %u; by %d pixels at most)\n"
            "interp-check: half way %.2f pixels a picture are in neither frame, at most %d (%u), %lu pictures have over %d (the first: %u), "
            "%lu are but the next frame\n"
            "interp-check: %lu pictures in place of one that stays, %lu are the one before them or the next frame\n",
            chk.frames, chk.differ, chk.first, chk.off, chk.frames ? (double) chk.strange / (double) chk.frames : 0, chk.worst, chk.worst_at,
            chk.over, host_interp_limit, chk.first_over, chk.unmoved, chk.steps, chk.stuck);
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

/* how far apart two pixels' colours are */
static int apart(const uint8_t *p, const uint8_t *q) {
    int i, d, most = 0;

    for (i = 0; i < 3; i++) {
        d = abs(p[i] - q[i]);
        most = d > most ? d : most;
    }
    return most;
}

/* the pixels in which the two aren't the same; `loose`: those of a that are
   plainly nothing b has there or in the pixels beside it (an edge or a texel's
   border that lies on a pixel's middle goes to either side by the rounding) */
static int other(const Picture *a, const Picture *b, int loose) {
    int x, y, i, j, n = 0;

    if (a->w != b->w || a->h != b->h) {
        return a->w * a->h;
    }
    for (y = 0; y < a->h; y++) {
        for (x = 0; x < a->w; x++) {
            const uint8_t *p = a->px + (y * a->w + x) * 4;
            int same = apart(p, b->px + (y * a->w + x) * 4) <= (loose ? 16 : 0);

            for (j = y - 1; loose && !same && j <= y + 1; j++) {
                for (i = x - 1; !same && i <= x + 1; i++) {
                    same = i >= 0 && j >= 0 && i < a->w && j < a->h && apart(p, b->px + (j * a->w + i) * 4) <= 16;
                }
            }
            n += !same;
        }
    }
    return n;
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

/* above scale 1: of the k x k pixels of each of the PlayStation's, the least
   (the most) */
static void less(Picture *out, const Picture *p, int k, int most) {
    int w = p->w / k, h = p->h / k, x, y, i, j, c;

    room(out, w, h);
    memset(out->px, most ? 0 : 255, (size_t) (w * h) * 4);
    for (y = 0; y < h; y++) {
        for (j = 0; j < k; j++) {
            const uint8_t *in = p->px + (y * k + j) * p->w * 4;
            uint8_t *o = out->px + y * w * 4;

            for (x = 0; x < w; x++, o += 4) {
                for (i = 0; i < k; i++, in += 4) {
                    for (c = 0; c < 3; c++) {
                        o[c] = (most ? in[c] > o[c] : in[c] < o[c]) ? in[c] : o[c];
                    }
                }
            }
        }
    }
}

static void around(Picture *out, const Picture *p, int k, int most) {
    less(out, p, k, most);
    room(&chk.tmp, out->w, out->h);
    along(chk.tmp.px, out->px, out->w, 1, out->h, out->w, REACH, most);
    along(out->px, chk.tmp.px, out->h, out->w, out->w, 1, REACH, most);
}

/* the PlayStation's pixels of the picture half way that are in neither */
static int strange(void) {
    static uint8_t *known;
    static int n_known;
    const Picture *of[2] = { &chk.last, &chk.own };
    int k = chk.half.h / 200 ? chk.half.h / 200 : 1, w = chk.half.w / k, h = chk.half.h / k, n = w * h, i, j, c, count = 0;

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
        around(&chk.low, of[j], k, 0);
        around(&chk.high, of[j], k, 1);
        for (i = 0; i < n; i++) {
            const uint8_t *p = &chk.half.px[((i / w) * k * chk.half.w + (i % w) * k) * 4];
            const uint8_t *lo = &chk.low.px[i * 4], *hi = &chk.high.px[i * 4];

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
        keep(&chk.own, px, w, h);
        n = other(&chk.again, &chk.own, h > 256);
        chk.off = n > chk.off ? n : chk.off;
        if (n > (h > 256 ? w * h / 1000 : 0) && chk.differ++ == 0) {
            chk.first = port_vblanks;
        }
        chk.unmoved += !chk.moved && chk.last.w == w && chk.last.h == h && memcmp(chk.last.px, px, (size_t) (w * h) * 4) != 0;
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
    /* a picture that stays for several blanks (a demo's): at each after the first something else is to be shown, on the
       way to the next one, if that is another */
    if (host_interp_under_way()) {
        host_interp_same();
        px = host_gl_picture(1, &w, &h);
        keep(&chk.next, px, w, h);
        host_interp_draw(host_interp_at(0));
        px = host_gl_picture(1, &w, &h);
        keep(&chk.way, px, w, h);
        if (other(&chk.next, &chk.last_way, 0) > 0) {
            chk.steps++;
            chk.stuck += other(&chk.way, &chk.last_way, 0) == 0 || other(&chk.way, &chk.next, 0) == 0;
        }
        was = chk.last_way;
        chk.last_way = chk.way;
        chk.way = was;
    } else {
        keep(&chk.last_way, (const uint32_t *) chk.last.px, chk.last.w, chk.last.h);
    }
    if (host_interp_due()) {
        host_interp_draw(0.5);
        px = host_gl_picture(1, &w, &h);
        keep(&chk.half, px, w, h);
        host_interp_same();
        px = host_gl_picture(1, &w, &h);
        keep(&chk.again, px, w, h);
        chk.moved = other(&chk.again, &chk.half, 0) != 0;
        if (host_gl_shots && (port_vblanks + 1) % (uint32_t) host_shot_every == 0) {
            snprintf(path, sizeof(path), "%s/%06u_again.bmp", host_gl_shots, port_vblanks + 1);
            host_gl_between_shot(path);
        }
        chk.wait = 1;
    }
}
