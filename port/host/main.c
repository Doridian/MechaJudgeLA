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
#include <unistd.h>

#ifdef PORT_HAVE_SDL
#define SDL_MAIN_HANDLED
#include <SDL.h>
#endif

#include "host.h"
#include "libgpu_port.h"
#include "../net/netplay.h"
#include "../net/state.h"
#ifdef PORT_BOT
#include "bot.h"
#endif

int host_headless;
int host_quiet;
int host_no_sound;
int host_no_pace;
int host_no_dialogs;
int host_argc;
char **host_argv;
int host_fatal_status = 1;
uint32_t port_vblanks;
int port_more_memory;
int port_fast_loads;

static long max_frames;         /* --frames */
static int hash_frames;         /* --hash: each frame's picture hash on stdout */
static const char *shot_dir;    /* --shots */
long host_shot_every = 60;      /* --shot-every: --shots' and --gl-shots' */
static const char *timing_path; /* --timing: the emulator's timing followed */
static const char *gpulog_path; /* --gpulog: what the GPU is fed */
static const char *disc;        /* the disc's image given */
static const char *wav_path;    /* --wav */
static int more_memory_asked;   /* --more-memory on the command line itself */
static int fast_loads_asked;    /* and --fast-loads */
static int test_run;            /* a test or a recording: exact unless that asks */
static long test_stall;         /* --test-stall: ms */
static int gl_hash;             /* --gl-hash */
static int list_keys;           /* --list-keys */
static int load_stats;          /* --load-stats */
static int view_asked;          /* --view given */
static int check_disc = -1;     /* --check-disc, --any-disc; -1: with a window */

/* the game's side of the keyboard and the mouse (port/standins/controls.c) */
static const HostControls controls = { port_controls_vblank, port_controls_pad, port_controls_look };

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

/* (a player who started the program from its icon sees no console: a box) */
void port_fatal(const char *fmt, ...) {
    char msg[3000];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);
    fflush(stdout);
    fprintf(stderr, "mechajudgela: %s", msg);
#ifdef PORT_HAVE_SDL
    if (!host_headless && !host_no_dialogs && !isatty(2)) {
        SDL_SetMainReady();
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "MechaJudgeLA", msg, NULL);
    }
#endif
    exit(host_fatal_status);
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

/* --load-stats: how long a load took, in frames and by the clock */
void port_load_stats(const char *name) {
    static struct timespec from;
    static uint32_t frame;
    struct timespec t;

    if (!load_stats) {
        return;
    }
    clock_gettime(CLOCK_MONOTONIC, &t);
    if (name) {
        fprintf(stderr, "load: %s, %u frames from frame %u, %.0f ms\n", name, port_vblanks - frame, frame,
                (double) (t.tv_sec - from.tv_sec) * 1e3 + (double) (t.tv_nsec - from.tv_nsec) * 1e-6);
    }
    from = t;
    frame = port_vblanks;
}

/* --test-stall: a machine that is now fast, now slow */
static void stall(void) {
    static uint32_t random = 1;
    struct timespec ts = { 0, 0 };

    random = random * 0x41C64E6D + 0x3039 + (uint32_t) clock();
    if ((random >> 16) % 8 == 0) {
        ts.tv_nsec = (long) (random >> 8) % (test_stall * 1000000);
        nanosleep(&ts, NULL);
    }
}

/* headless, --fps: the pictures between this frame and the next that a
   display of so many a second would show, by the vertical blanks' clock */
static void between_headless(void) {
    uint64_t n = (uint64_t) (host_fps + 0.5), at = (uint64_t) port_vblanks * n, j;
    char path[1024];
    int i = 0;

    if ((n < PORT_VBLANK_HZ && !host_interp_stats) || !host_interp_ready()) {
        return;
    }
    /* (one at the blank itself where the picture shown isn't new) */
    for (j = host_interp_under_way() ? (at + PORT_VBLANK_HZ - 1) / PORT_VBLANK_HZ : at / PORT_VBLANK_HZ + 1; j * PORT_VBLANK_HZ < at + n; j++) {
        host_interp_draw(host_interp_at((double) (j * PORT_VBLANK_HZ - at) / (double) n));
        i++;
        if (hash_frames) {
            printf("%u.%d %08x\n", port_vblanks, i, host_gl_between_hash());
        }
        if (host_gl_shots && port_vblanks % (uint32_t) host_shot_every == 0) {
            snprintf(path, sizeof(path), "%s/%06u_%d.bmp", host_gl_shots, port_vblanks, i);
            host_gl_between_shot(path);
        }
    }
}

void port_host_vblank(void) {
    port_vblanks++;
    if (test_stall) {
        stall();
    }
    libgpu_port_log_frame(port_vblanks);
    host_spulog_frame();
    host_video_frame(!host_pace_skip());
    if (hash_frames) {
        printf("%u %08x\n", port_vblanks, host_frame_hash());
    }
    if (gl_hash) {
        printf("%u gl %08x\n", port_vblanks, host_gl_hash());
    }
    if (shot_dir && port_vblanks % (uint32_t) host_shot_every == 0) {
        char path[1024];

        snprintf(path, sizeof(path), "%s/%06u.bmp", shot_dir, port_vblanks);
        host_frame_shot(path);
    }
    host_interp_checked();
    if (host_headless) {
        between_headless();
    }
    if (!host_no_pace) {
        host_pace(host_video_sync_hz(), host_video_between_hz());
    }
    host_interp_blank();
    /* (the pads after the wait: as late as can be) */
    host_video_events();
    host_cards_frame();
    net_nudge();
    net_state_log();
    host_input_poll();
    if (host_digest_on()) { /* (after the pads: their buffers are the game's) */
        host_digest_frame(port_vblanks, host_frame_hash());
    }
    if (host_quit_requested() || (max_frames > 0 && port_vblanks >= (uint32_t) max_frames)) {
        libgpu_port_log_close();
        net_finish();
        port_log("%u frames\n", port_vblanks);
        exit(host_timing_status());
    }
}

static void usage(int code) {
    fputs("MechaJudgeLA, a port of Future Cop: L.A.P.D.\n"
          "usage: mechajudgela [options] [DISC]\n"
          "DISC: the zip, .cue or .bin; without one, the disc played last, or it asks\n"
          "  --enhanced           every enhancement (the default, but for tests): --scale 0\n"
          "                       --aspect window --msaa 4 --perspective --no-wobble --bilinear\n"
          "                       --no-dither --interpolate --more-memory --fast-loads\n"
          "  --original           none of them: the game as it was; options after either change it\n"
          "Game:\n"
          "  --more-memory        without the PlayStation's memory limits: nothing left out for\n"
          "                       want of memory, so the game may go otherwise than the original\n"
          "                       (--no-more-memory: with them)\n"
          "  --fast-loads         no waiting for the disc's drive, no loading screens\n"
          "                       (--no-fast-loads: a load takes what the PlayStation's drive did)\n"
          "Picture:\n"
          "  --fullscreen         (F11 or Alt+Enter changes it)\n"
          "  --renderer soft|gl   OpenGL 3.3 (the default, where a graphics card has it) or the\n"
          "                       software renderer, the PlayStation's picture;\n"
          "                       the options below need gl, and choose it:\n"
          "  --scale N            the resolution, 1 to 8 times the PlayStation's; 0: the window's\n"
          "  --aspect W:H|window  a wide picture in missions with one player: 16:9, ... or the\n"
          "                       window's shape (4:3)\n"
          "  --view split|1|2     matches of two: the split screen (the default), or that\n"
          "                       player's view, sound and rumble alone, over the whole picture\n"
          "  --msaa N             edges smoothed, 2 to 8 samples (above scale 1)\n"
          "  --perspective        textures without the PlayStation's warping (above scale 1)\n"
          "  --no-wobble          corners not cut to whole pixels (above scale 1)\n"
          "  --bilinear           textures smoothed (above scale 1)\n"
          "  --no-dither          smooth shades in place of the dither pattern\n"
          "                       (--no-perspective, --wobble, --no-bilinear, --dither, --no-interpolate: off)\n"
          "  --interpolate        pictures between the game's frames, as many as the display shows:\n"
          "                       smoother above the game's 60 a second (eu, de: 50); later by nothing\n"
          "  --fps N              N pictures a second at most (0: the display's)\n"
          "  --no-vsync           pictures shown without waiting for the display\n"
          "Sound: --volume 0-100, --no-sound, --sound-buffer SAMPLES (512; more if it crackles)\n"
          "Controls (docs/PORT.md, \"Controls\"):\n"
          "  --controls keys|pad  the keyboard and the mouse as a PC game has them (the default),\n"
          "                       or the keyboard as the PlayStation's pad\n"
          "  --key ACTION=KEY     an action's key or mouse button (GUN=Mouse Left); again to add\n"
          "                       one; BUTTON=KEY (CROSS=Space): the pad's, and --controls pad\n"
          "  --list-keys          the actions and what they are on\n"
          "  --mouse-speed N      10 to 1000 per cent (100); --invert-mouse: up looks down\n"
          "  --keyboard 1|2       the player who has the keyboard and the mouse\n"
          "  --digital            game controllers without their sticks\n"
          "  --no-rumble\n"
          "Files:\n"
          "  --card1, --card2 FILE|none|blank   the memory cards\n"
          "  --settings FILE, --no-settings     these options from FILE, or no file's\n"
          "  --any-disc           play a changed disc\n"
          "  --no-dialogs         errors on the console only\n"
          "Online (docs/NETPLAY.md):\n"
          "  --netplay host|join  a match of two, each player on a machine of their own\n"
          "  --net-server URL     the signaling server they meet at, ws:// or wss:// (netplay.doridian.net's)\n"
          "  --net-code CODE      the match's code: the host's is made up if there is none\n"
          "  --net-ice SERVER     stun:HOST:PORT or turn:USER:PASSWORD@HOST:PORT; may be repeated\n"
          "                       (none: none; netplay.doridian.net's STUN if the server is its own)\n"
          "  --net-relay          only through a TURN server\n"
          "  --net-delay N        the frames from a button to the game, 3; the host's counts\n"
          "  --net-loopback PORT  between two programs on this machine, without a server\n"
          "Tests:\n"
          "  --headless           no window, as fast as it goes\n"
          "  --fast               a window, without the pace\n"
          "  --pace               headless with the pace\n"
          "  --frames N           stop after N frames\n"
          "  --hash               each frame's number and picture hash on stdout\n"
          "  --shots DIR          a BMP of the picture every --shot-every N frames (60)\n"
          "  --gl-check           the OpenGL picture compared with the software one's (scale 1)\n"
          "  --view-check         that a view built for the picture alone leaves nothing changed\n"
          "                       (port/tools/view_check.py)\n"
          "  --gl-hash            a hash of it each frame, on stdout\n"
          "  --gl-shots DIR       a BMP of it, as often\n"
          "  --fps N              headless with --interpolate: the pictures a display of N a second\n"
          "                       would show between the frames too, in --hash and --gl-shots\n"
          "  --interp-check       --interpolate's way of drawing a frame again gives the frame,\n"
          "                       and half way nothing is in neither (port/tools/interp_check.py)\n"
          "  --interp-stats       what it knew of the frames, at the end (--interp-each: and what may streak)\n"
          "  --interp-break N     it goes wrong: 1 across cuts, 2 wrong pairs, 3 nothing moves\n"
          "  --input FILE         the pads' buttons by frame (docs/PORT.md, \"Input\")\n"
          "  --record-input FILE  the pads' buttons written so, to play them again\n"
          "  --wav FILE           the sound to a .wav\n"
          "  --gpulog FILE        what the GPU is fed (FutureTankSR's tools/src/psx_run.c's format)\n"
          "  --spulog FILE        what the SPU is fed (host/spulog.c)\n"
          "  --digest-log FILE    each frame's picture hash and a digest of the game's variables\n"
          "                       as the PlayStation lays them out (host/digest.c)\n"
          "  --digest-at N,...    and at those frames, the variables: FILE.N.ram, FILE.mask\n"
          "  --state-log FILE     each frame's digest as an online match compares it\n"
          "  --memory-log FILE    all of the game's memory digested each frame (port/net/state.c)\n"
          "  --net-sim MS,MS,PCT   the link made worse: latency, jitter, loss (port/net/link.h)\n"
          "  --net-selftest       a data channel between two ends in this program, and out\n"
          "  --net-rtc-log        what the transport's library says\n"
          "  --match-rules        an online match's rules on one machine, for its pads played again\n"
          "  --net-log FILE       an online match's pads and digests by frame\n"
          "  --net-report FILE    where to say what differed when the two games do\n"
          "  --test-stall MS      the program held up at random, up to so long\n"
          "  --test-hz N          the display taken to be one of N Hz\n"
          "  --test-nudge N,WHAT  the state changed at frame N: rand, player or over (the mission's end)\n"
          "  --test-frames N      a mission's frames N/300 s long and each taken for one of the\n"
          "                       PlayStation's; 0: the port's (port/tools/frame_rates.py)\n"
          "  --unset FILE         values for what the game reads and never set (port_demos.py)\n"
          "  --game-log FILE      a line for each frame of a match (port_demos.py)\n"
          "  --timing FILE        an emulator's timing followed (make port-check)\n"
          "  --timing-skip FILE   the functions the emulator didn't count (make port-check)\n"
          "  --timing-hooks       what the emulator's trace is to have, for psx_run\n"
          "  --check-disc         the disc's sha1 checked, headless too\n"
          "  --load-stats         how long each load took\n"
          "  --pace-stats         what the pace and the sound did, at the end\n"
          "  -q                   quiet\n",
          code ? stderr : stdout);
    exit(code);
}

static long number(const char *opt, const char *v, long min, long max) {
    char *end;
    long n = strtol(v, &end, 0);

    if (end == v || *end || n < min || n > max) {
        port_fatal("%s %s: a number from %ld to %ld\n", opt, v, min, max);
    }
    return n;
}

/* the options that are one word: what each sets, and whether it needs the
   OpenGL renderer */
static const struct {
    const char *name;
    int *var;
    int value, gl;
} flags[] = {
    { "--fullscreen", &host_fullscreen, 1, 0 }, { "--perspective", &host_gl_perspective, 1, 1 },
    { "--no-wobble", &host_gl_no_wobble, 1, 1 }, { "--bilinear", &host_gl_bilinear, 1, 1 },
    { "--no-perspective", &host_gl_perspective, 0, 0 }, { "--wobble", &host_gl_no_wobble, 0, 0 },
    { "--no-bilinear", &host_gl_bilinear, 0, 0 }, { "--dither", &host_gl_no_dither, 0, 0 },
    { "--more-memory", &port_more_memory, 1, 0 }, { "--no-more-memory", &port_more_memory, 0, 0 },
    { "--fast-loads", &port_fast_loads, 1, 0 }, { "--no-fast-loads", &port_fast_loads, 0, 0 },
    { "--no-dither", &host_gl_no_dither, 1, 1 }, { "--no-vsync", &host_vsync, 0, 0 },
    { "--no-sound", &host_no_sound, 1, 0 },     { "--digital", &host_input_digital, 1, 0 },
    { "--invert-mouse", &host_mouse_invert, 1, 0 }, { "--list-keys", &list_keys, 1, 0 },
    { "--no-rumble", &host_no_rumble, 1, 0 },   { "--any-disc", &check_disc, 0, 0 },
    { "--check-disc", &check_disc, 1, 0 },      { "--no-dialogs", &host_no_dialogs, 1, 0 },
    { "--pace", &host_no_pace, 0, 0 },          { "--fast", &host_no_pace, 1, 0 },          { "--hash", &hash_frames, 1, 0 },
    { "--gl-hash", &gl_hash, 1, 1 },         { "--load-stats", &load_stats, 1, 0 },
    { "--gl-check", &host_gl_check, 1, 1 },     { "--pace-stats", &host_pace_stats, 1, 0 },
    { "--interpolate", &host_interpolate, 1, 1 }, { "--no-interpolate", &host_interpolate, 0, 0 },
    { "--interp-check", &host_interp_check, 1, 1 },  { "--interp-stats", &host_interp_stats, 1, 1 },
    { "--interp-each", &host_interp_stats, 2, 1 },
    { "--view-check", &host_view_check, 1, 0 }, { "-q", &host_quiet, 1, 0 },
};

/* The options that make a run a test or a recording: it is exact, and none of
   the enhancements is on by itself (docs/PORT.md, "The enhancements"). */
static int is_test(const char *a) {
    static const char *const tests[] = {
        "--headless", "--hash", "--input", "--record-input", "--wav", "--gpulog", "--spulog", "--unset", "--game-log",
        "--digest-log", "--digest-at", "--bot", "--timing", "--gl-hash", "--gl-check", "--gl-shots", "--shots",
        "--view-check", "--interp-check",
    };
    size_t i;

    for (i = 0; i < sizeof(tests) / sizeof(tests[0]); i++) {
        if (strcmp(a, tests[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static void need_gl(void) {
    host_renderer = HOST_GL;
    host_gl_unasked = 0;
}

/* --enhanced and --original: every enhancement on or off together (the next
   one's place is here too) */
static void enhancements(int on) {
    host_gl_aspect = on ? 0 : 4.0 / 3.0;
    host_renderer = on ? HOST_GL : HOST_SOFT;
    host_gl_scale = on ? 0 : 1;
    host_gl_msaa = on ? 4 : 0;
    host_gl_perspective = host_gl_no_wobble = host_gl_bilinear = host_gl_no_dither = on;
    host_interpolate = on;
    port_more_memory = on;
    port_fast_loads = on;
}

/* the options of argv; from: the settings' file they are of, NULL: the
   command line */
static void options(int argc, char **argv, const char *from) {
    int i;
    size_t k;

    for (i = 0; i < argc; i++) {
        const char *a = argv[i];
        const char *v = i + 1 < argc ? argv[i + 1] : NULL;

        test_run |= is_test(a);
        for (k = 0; k < sizeof(flags) / sizeof(flags[0]) && strcmp(a, flags[k].name) != 0; k++) {
        }
        if (k < sizeof(flags) / sizeof(flags[0])) {
            *flags[k].var = flags[k].value;
            if (flags[k].gl) {
                need_gl();
            }
            if (!from) {
                more_memory_asked |= flags[k].var == &port_more_memory;
                fast_loads_asked |= flags[k].var == &port_fast_loads;
            }
            continue;
        }
        if (strcmp(a, "--enhanced") == 0 || strcmp(a, "--original") == 0) {
            enhancements(a[2] == 'e');
            host_gl_unasked = host_gl_picture_unasked = 0;
            continue;
        }
        if (host_cards_option(argc, argv, &i)) {
            continue; /* (cards.c's) */
        }
        if (from ? net_setting(argc, argv, &i) : net_option(argc, argv, &i)) {
            continue; /* (net/netplay.c's) */
        }
        if (!from) {
            if (strcmp(a, "--headless") == 0 || strcmp(a, "--no-settings") == 0) {
                continue; /* (main's) */
            }
            if (strcmp(a, "--help") == 0) {
                usage(0);
            }
#ifdef __APPLE__
            if (strncmp(a, "-psn_", 5) == 0) {
                continue; /* (Finder's, to an app opened the first time after a download) */
            }
#endif
            if (a[0] != '-' && !disc) {
                disc = a;
                continue;
            }
        }
        if (!v) {
            k = 0;
        } else if (strcmp(a, "--settings") == 0 && !from) {
            k = 1; /* (main's) */
        } else if (strcmp(a, "--renderer") == 0 && (strcmp(v, "soft") == 0 || strcmp(v, "gl") == 0)) {
            host_renderer = strcmp(v, "gl") == 0 ? HOST_GL : HOST_SOFT;
            host_gl_unasked = 0;
        } else if (strcmp(a, "--scale") == 0) {
            host_gl_scale = (int) number(a, v, 0, 8);
            host_gl_picture_unasked = 0;
            need_gl();
        } else if (strcmp(a, "--aspect") == 0) {
            int w, h;
            char end;

            host_gl_picture_unasked = 0;
            if (strcmp(v, "window") == 0) {
                host_gl_aspect = 0;
            } else if (sscanf(v, "%d:%d%c", &w, &h, &end) == 2 && w > 0 && h > 0 && w * 3 >= h * 4) {
                host_gl_aspect = (double) w / h;
            } else {
                port_fatal("--aspect %s: 4:3 or wider (16:9, 21:9), or window\n", v);
            }
            if (host_gl_aspect == 0 || w * 3 > h * 4) {
                need_gl();
            }
        } else if (strcmp(a, "--view") == 0
                   && (strcmp(v, "split") == 0 || strcmp(v, "1") == 0 || strcmp(v, "2") == 0)) {
            host_view = v[0] == 's' ? 0 : v[0] - '0';
            view_asked = 1;
            if (host_view) {
                need_gl();
            }
        } else if (strcmp(a, "--msaa") == 0) {
            host_gl_msaa = (int) number(a, v, 0, 16);
            host_gl_picture_unasked = 0;
            need_gl();
        } else if (strcmp(a, "--fps") == 0) {
            host_fps = number(a, v, 0, 1000);
        } else if (strcmp(a, "--test-hz") == 0 && !from) {
            host_test_hz = number(a, v, 0, 1000);
        } else if (strcmp(a, "--test-frames") == 0 && !from) {
            port_frame_test = (int32_t) number(a, v, 0, 60);
        } else if (strcmp(a, "--interp-break") == 0 && !from) {
            host_interp_break = (int) number(a, v, 1, 3);
        } else if (strcmp(a, "--gl-shots") == 0) {
            host_gl_shots = v;
            need_gl();
        } else if (strcmp(a, "--volume") == 0) {
            host_volume = number(a, v, 0, 100) / 100.0;
        } else if (strcmp(a, "--sound-buffer") == 0) {
            host_sound_buffer = (int) number(a, v, 64, 8192);
        } else if (strcmp(a, "--key") == 0) {
            host_input_key(v);
        } else if (strcmp(a, "--controls") == 0 && (strcmp(v, "keys") == 0 || strcmp(v, "pad") == 0)) {
            host_input_scheme = v[0] == 'k' ? HOST_CONTROLS_KEYS : HOST_CONTROLS_PAD;
        } else if (strcmp(a, "--mouse-speed") == 0) {
            host_mouse_speed = (int) number(a, v, 10, 1000);
        } else if (strcmp(a, "--keyboard") == 0) {
            host_input_keyboard = (int) number(a, v, 1, 2);
        } else if (strcmp(a, "--frames") == 0) {
            max_frames = number(a, v, 0, 0x7FFFFFFF);
        } else if (strcmp(a, "--test-stall") == 0 && !from) {
            test_stall = number(a, v, 1, 900);
        } else if (strcmp(a, "--shots") == 0) {
            shot_dir = v;
        } else if (strcmp(a, "--shot-every") == 0) {
            host_shot_every = number(a, v, 1, 0x7FFFFFFF);
        } else if (strcmp(a, "--input") == 0) {
            host_input_script(v);
        } else if (strcmp(a, "--record-input") == 0) {
            host_input_record(v);
        } else if (strcmp(a, "--wav") == 0) {
            wav_path = v;
        } else if (strcmp(a, "--gpulog") == 0) {
            gpulog_path = v;
        } else if (strcmp(a, "--spulog") == 0 && !from) {
            host_spulog_open(v);
        } else if (strcmp(a, "--unset") == 0 && !from) {
            port_unset_path = v;
        } else if (strcmp(a, "--game-log") == 0 && !from) {
            port_game_log_path = v;
        } else if (strcmp(a, "--digest-log") == 0 && !from) {
            host_digest_open(v);
        } else if (strcmp(a, "--digest-at") == 0 && !from) {
            host_digest_at(v);
#ifdef PORT_BOT
        } else if (strcmp(a, "--bot") == 0 && !from) {
            bot_open(v);
            host_input_bot = bot_buttons;
        } else if (strcmp(a, "--bot-pads") == 0 && !from) {
            host_timing_live(v, bot_decide);
#endif
        } else if (strcmp(a, "--timing-skip") == 0 && !from) {
            host_timing_skip(v);
        } else if (strcmp(a, "--timing") == 0 && !from) {
            timing_path = v;
        } else {
            k = 0;
        }
        if (k == 0) {
            if (from) {
                port_fatal("%s: no option \"%s%s%s\" (mechajudgela --help has them all)\n", from, a + 2, v ? " " : "",
                           v ? v : "");
            }
            fprintf(stderr, "mechajudgela: %s: no such option, or not a value of its\n", a);
            usage(2);
        }
        i++;
    }
}

int main(int argc, char **argv) {
    const char *settings = NULL;
    int no_settings = 0;
    int i, n;

    host_argc = argc;
    host_argv = argv;
#ifndef PORT_HAVE_SDL
    host_no_dialogs = 1; /* (a build without a window: PORT_SDL) */
#endif
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            usage(0);
        }
        if (strcmp(argv[i], "--timing-hooks") == 0) {
            host_timing_list();
            return 0;
        }
        test_run |= is_test(argv[i]);
        if (strcmp(argv[i], "--headless") == 0) {
            host_headless = host_no_pace = 1;
        } else if (strcmp(argv[i], "--no-settings") == 0) {
            no_settings = 1;
        } else if (strcmp(argv[i], "--no-dialogs") == 0) {
            host_no_dialogs = 1;
        } else if (strcmp(argv[i], "--settings") == 0 && i + 1 < argc) {
            settings = argv[++i];
        }
    }
#ifndef PORT_HAVE_SDL
    if (!host_headless) {
        port_fatal("this build has no window (PORT_SDL): --headless\n");
    }
#endif
    if (!test_run) { /* (what is on without a word) */
        enhancements(1);
        host_gl_unasked = host_gl_picture_unasked = 1;
    }
    /* (a headless run is a test: the same whatever the user's settings) */
    if (!no_settings && (settings || !host_headless)) {
        char **args = host_settings_read(settings, &n);

        options(n, args, settings ? settings : "the settings (settings.txt)");
    }
    options(argc - 1, argv + 1, NULL);
    if (list_keys) {
        host_input_list();
        return 0;
    }
    host_input_controls = &controls;
#ifdef _WIN32
    if (!host_headless) {
        host_win32_console();
    }
#endif
    /* (tests and recordings are exact, whatever the settings or --enhanced) */
    if (test_run) {
        port_more_memory &= more_memory_asked;
        port_fast_loads &= fast_loads_asked;
    }
    if (host_headless && host_fps <= 0 && !host_interp_check && !host_interp_stats) {
        host_interpolate = 0; /* (nobody sees them) */
    }
    if (net_on() && !view_asked && !host_headless) {
        host_view = net_player() + 1; /* (each player's own view alone) */
        host_renderer = HOST_GL;
    }
#ifdef PORT_COMPILE_ONLY
    port_fatal("this program was built without the game's data, only to see that it builds (PORT_COMPILE_ONLY)\n");
#endif
    host_disc_find(disc, check_disc >= 0 ? check_disc : !host_headless);
    host_exe_fill();
    host_video_init();
    host_audio_init(wav_path);
    net_prepare();
    host_cards_init();
    net_init();
    host_input_poll();
    if (gpulog_path && !libgpu_port_log_open(gpulog_path)) {
        port_fatal("can't write %s\n", gpulog_path);
    }
    if (timing_path) {
        host_timing_load(timing_path);
    }
    port_log("memory: %s\n", port_more_memory ? "without the PlayStation's limits" : "the PlayStation's limits");
    port_log("loads: %s\n", port_fast_loads ? "as fast as they can be" : "at the PlayStation's drive's pace");
    i = func_80076A2C();
    port_log("the game's main returned %d (frame %u)\n", i, port_vblanks);
    return 0;
}
