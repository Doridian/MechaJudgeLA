/* MechaJudgeLA: the frame's pace (docs/PORT.md, "Pace"): 59.94 frames a
   second for us, 50 for eu and de, on a display of any rate.

   When the display's rate is the game's within 1% (60 Hz for us), the
   display is the clock: each picture waits for it, and the sound follows
   (audio.c), so no picture is shown twice.  Otherwise a timer is the
   clock, and each picture is shown at the display's next refresh.  A
   driver that doesn't wait, or a window that isn't shown, makes the first
   way run too fast: 2.5 frames ahead of the clock it is left for the
   timer, and tried again later.  Either way, frames that took too long (the
   game loading) are caught up by leaving pictures out, up to 4 frames. */
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "host.h"
#include "web.h"

int host_pace_stats;

static double next;        /* the timer: when the next frame is due */
static double locked_hz;   /* the display's rate while it is the clock, else 0 */
static double lock_start;  /* when it became the clock */
static double lock_frames; /* the frames since */
static double behind;      /* how late the last frame was by that clock, in frames */
static double retry_at, retry_wait = 30;
static double last;        /* the last host_pace()'s end */
static int skipped;        /* pictures not shown in a row */

static struct {
    double first, sum2, worst;
    unsigned long frames, locked, late, skipped;
    uint32_t worst_at;
} st;

static double now_s(void) {
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double) ts.tv_sec + (double) ts.tv_nsec * 1e-9;
}

static void sleep_until(double t) {
#ifdef PORT_WEB
    host_web_sleep_until(t);
#else
    double d;

    while ((d = t - now_s()) > 0) {
        struct timespec ts;

        ts.tv_sec = (time_t) d;
        ts.tv_nsec = (long) ((d - (double) ts.tv_sec) * 1e9);
        nanosleep(&ts, NULL);
    }
#endif
}

static void report(void) {
    double n = st.frames > 1 ? (double) (st.frames - 1) : 1;
    double mean = (last - st.first) / n;

    fprintf(stderr, "pace: %lu frames, %.3f a second; from frame to frame %.2f ms (spread %.2f, longest %.2f, frame %u); "
            "%lu by the display's clock, %lu late, %lu pictures left out\n",
            st.frames, 1 / mean, mean * 1e3, sqrt(fmax(0, st.sum2 / n - mean * mean)) * 1e3, st.worst * 1e3, st.worst_at, st.locked,
            st.late, st.skipped);
}

static void count(double t) {
    if (!host_pace_stats) {
        return;
    }
    if (st.frames++ == 0) {
        st.first = t;
        atexit(report);
    } else {
        double d = t - last;

        st.sum2 += d * d;
        if (d > st.worst) {
            st.worst = d;
            st.worst_at = port_vblanks;
        }
    }
    st.locked += locked_hz != 0;
}

void host_pace(double hz) {
    const double period = 1.0 / PORT_VBLANK_RATE;
    double t = now_s();

    if (locked_hz != 0 && (hz != locked_hz || t - last > 0.25)) {
        locked_hz = 0; /* (another display, or a long stop: counted anew) */
    }
    if (locked_hz == 0 && fabs(hz - PORT_VBLANK_RATE) < PORT_VBLANK_RATE * 0.01 && t >= retry_at) {
        locked_hz = hz;
        lock_start = t;
        lock_frames = 0;
        behind = 0;
    }
    if (locked_hz != 0) {
        lock_frames++;
        if (t - lock_start > 60) {
            retry_wait = 30; /* (it works) */
        }
        if (lock_start + lock_frames / locked_hz - t > 2.5 / locked_hz) {
            locked_hz = 0;
            retry_at = t + retry_wait;
            retry_wait = fmin(retry_wait * 2, 300);
            next = t;
        } else {
            behind = (t - lock_start) * locked_hz - lock_frames;
            if (behind > 4) { /* (a stop, as below) */
                lock_start += behind / locked_hz;
                behind = 0;
            } else if (behind > 0 && behind <= 0.75) {
                /* (the display's clock may be a little slower than its rate
                   says: followed slowly; a frame's lateness is caught up) */
                lock_start += behind * 0.02 / locked_hz;
            }
            st.late += behind > 0.75;
            next = t + period;
        }
    }
    if (locked_hz == 0) {
        if (next == 0 || t > next + 4 * period) {
            next = t; /* (the first, or a stop the sound has run dry in: no hurry after it) */
        }
        next += period;
        st.late += t > next;
        sleep_until(next);
    }
    t = now_s();
    count(t);
    last = t;
}

/* (next: when this frame was due, so its picture has a frame's time, and
   half of one more is let pass) */
int host_pace_skip(void) {
    int late = locked_hz != 0 ? behind > 0.75 : next != 0 && now_s() >= next + 1.5 / PORT_VBLANK_RATE;

    if (host_no_pace || !late || skipped >= 4) {
        skipped = 0;
        return 0;
    }
    skipped++;
    st.skipped++;
    return 1;
}
