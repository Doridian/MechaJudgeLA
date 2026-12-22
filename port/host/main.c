/* MechaJudgeLA, a port of Future Cop: L.A.P.D. (Electronic Arts, 1998)
   built from its decompilation: the program.  It opens the player's disc
   image, fills the executable's data from it, and calls the game's main
   (func_80076A2C, as Psy-Q's crt0 does) on this thread; the game's VSync()
   is the frame (port_host_vblank).  docs/PORT.md. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "host.h"
#include "libgpu_port.h"

int host_headless;
int host_quiet;
int host_no_sound;
uint32_t port_vblanks;

static long max_frames;         /* --frames */
static int no_pace;             /* --fast, --headless */
static int hash_frames;         /* --hash: each frame's picture hash on stdout */
static const char *shot_dir;    /* --shots */
static long shot_every = 60;    /* --shot-every */
static const char *timing_path; /* --timing: the emulator's timing followed */
static const char *gpulog_path; /* --gpulog: what the GPU is fed */

/* the game's main (670C4) */
int func_80076A2C(void);

void port_log(const char *fmt, ...) {
    va_list ap;

    if (host_quiet) {
        return;
    }
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

void port_fatal(const char *fmt, ...) {
    va_list ap;

    fflush(stdout);
    fprintf(stderr, "mechajudgela: ");
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    exit(1);
}

/* each stub's first call, once */
void port_stub(const char *name) {
    static const char *seen[512];
    static int n;
    int i;

    for (i = 0; i < n; i++) {
        if (seen[i] == name || strcmp(seen[i], name) == 0) {
            return;
        }
    }
    if (n < 512) {
        seen[n++] = name;
    }
    port_log("stub: %s (frame %u)\n", name, port_vblanks);
}

/* A function of the game's that has no C yet (gen/missing.c): the run
   can't go on without it.  Exit code 3, so that a test can tell. */
void port_missing(const char *name) {
    fflush(stdout);
    fprintf(stderr, "mechajudgela: frame %u: %s has no C yet (docs/PORT.md, \"What is missing\")\n", port_vblanks, name);
    exit(3);
}

static double now_s(void) {
    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double) ts.tv_sec + (double) ts.tv_nsec * 1e-9;
}

static void pace(void) {
    static double next;
    const double period = 1.0 / PORT_VBLANK_RATE;
    double t = now_s();

    if (next == 0 || t > next + 0.25) {
        next = t;
    }
    next += period;
    if (next > t) {
        struct timespec ts;
        double d = next - t;

        ts.tv_sec = (time_t) d;
        ts.tv_nsec = (long) ((d - (double) ts.tv_sec) * 1e9);
        nanosleep(&ts, NULL);
    }
}

void port_host_vblank(void) {
    port_vblanks++;
    libgpu_port_log_frame(port_vblanks);
    host_spulog_frame();
    host_video_frame();
    host_cards_frame();
    host_input_poll();
    if (host_digest_on()) {
        host_digest_frame(port_vblanks, host_frame_hash());
    }
    if (hash_frames) {
        printf("%u %08x\n", port_vblanks, host_frame_hash());
    }
    if (shot_dir && port_vblanks % (uint32_t) shot_every == 0) {
        char path[1024];

        snprintf(path, sizeof(path), "%s/%06u.bmp", shot_dir, port_vblanks);
        host_frame_shot(path);
    }
    if (host_quit_requested() || (max_frames > 0 && port_vblanks >= (uint32_t) max_frames)) {
        libgpu_port_log_close();
        port_log("%u frames\n", port_vblanks);
        exit(0);
    }
    if (!no_pace) {
        pace();
    }
}

static void usage(int code) {
    fputs("MechaJudgeLA, a port of Future Cop: L.A.P.D.\n"
          "usage: mechajudgela [options] DISC.cue\n"
          "  --headless        no window, as fast as it goes\n"
          "  --fast            a window, without the pace\n"
          "  --frames N        stop after N frames\n"
          "  --hash            each frame's number and picture hash on stdout\n"
          "  --shots DIR       a BMP of the picture every --shot-every N frames (60)\n"
          "  --input FILE      the pads' buttons by frame (docs/PORT.md, \"Input\")\n"
          "  --wav FILE        the sound to a .wav\n"
          "  --no-sound        no sound device\n"
          "  --spulog FILE     what the SPU is fed (host/spulog.c)\n"
          "  --digest-log FILE each frame's picture hash and a digest of the game's variables\n"
          "                    as the PlayStation lays them out (host/digest.c)\n"
          "  --digest-at N,... and at those frames, the variables: FILE.N.ram, FILE.mask\n"
          "  --gpulog FILE     what the GPU is fed (FutureTankSR's tools/src/psx_run.c's format)\n"
          "  --timing FILE     an emulator's timing followed (make port-check)\n"
          "  --timing-hooks    what the emulator's trace is to have, for psx_run\n"
          "  --card1, --card2 FILE|none|blank   the memory cards\n"
          "  -q                quiet\n",
          code ? stderr : stdout);
    exit(code);
}

int main(int argc, char **argv) {
    const char *disc = NULL;
    const char *wav = NULL;
    int i;

    for (i = 1; i < argc; i++) {
        const char *a = argv[i];
        int more = i + 1 < argc;

        if (strcmp(a, "--headless") == 0) {
            host_headless = no_pace = 1;
        } else if (strcmp(a, "--fast") == 0) {
            no_pace = 1;
        } else if (strcmp(a, "--frames") == 0 && more) {
            max_frames = strtol(argv[++i], NULL, 0);
        } else if (strcmp(a, "--hash") == 0) {
            hash_frames = 1;
        } else if (strcmp(a, "--shots") == 0 && more) {
            shot_dir = argv[++i];
        } else if (strcmp(a, "--shot-every") == 0 && more) {
            shot_every = strtol(argv[++i], NULL, 0);
            if (shot_every < 1) {
                usage(2);
            }
        } else if (strcmp(a, "--input") == 0 && more) {
            host_input_script(argv[++i]);
        } else if (strcmp(a, "--wav") == 0 && more) {
            wav = argv[++i];
        } else if (strcmp(a, "--no-sound") == 0) {
            host_no_sound = 1;
        } else if (strcmp(a, "--spulog") == 0 && more) {
            host_spulog_open(argv[++i]);
        } else if (strcmp(a, "--digest-log") == 0 && more) {
            host_digest_open(argv[++i]);
        } else if (strcmp(a, "--digest-at") == 0 && more) {
            host_digest_at(argv[++i]);
        } else if (strcmp(a, "--gpulog") == 0 && more) {
            gpulog_path = argv[++i];
        } else if (strcmp(a, "--timing") == 0 && more) {
            timing_path = argv[++i];
        } else if (strcmp(a, "--timing-skip") == 0 && more) {
            host_timing_skip(argv[++i]);
        } else if (strcmp(a, "--timing-hooks") == 0) {
            host_timing_list();
            return 0;
        } else if (strcmp(a, "-q") == 0) {
            host_quiet = 1;
        } else if (strcmp(a, "--help") == 0) {
            usage(0);
        } else if (host_cards_option(argc, argv, &i)) {
            /* (cards.c's) */
        } else if (a[0] == '-' || disc) {
            usage(2);
        } else {
            disc = a;
        }
    }
    if (!disc) {
        usage(2);
    }
    host_disc_open(disc);
    if (strcmp(port_disc_version(), PORT_VERSION_NAME) != 0) {
        port_fatal("%s is the %s version's disc; this build is %s's\n", disc, port_disc_version(), PORT_VERSION_NAME);
    }
    host_exe_fill();
    host_video_init();
    if (host_headless) {
        no_pace = 1; /* (video.c: no window after all) */
    }
    host_audio_init(wav);
    host_cards_init();
    host_input_poll();
    if (gpulog_path && !libgpu_port_log_open(gpulog_path)) {
        port_fatal("can't write %s\n", gpulog_path);
    }
    if (timing_path) {
        host_timing_load(timing_path);
    }
    i = func_80076A2C();
    port_log("the game's main returned %d (frame %u)\n", i, port_vblanks);
    return 0;
}
