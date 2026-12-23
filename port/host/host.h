/* MechaJudgeLA: the host's own files' shared declarations (port/host).
   What it gives the Psy-Q libraries is port/include/port.h's. */
#ifndef HOST_H
#define HOST_H

#include <stdint.h>

#include "port.h"
#include "port_keys.h"

/* ---- options (main.c) ---- */
extern int host_headless;         /* --headless: no window, no pace */
extern int host_quiet;            /* -q */
extern int host_no_sound;         /* --no-sound */
extern int host_no_pace;          /* --fast, --headless */
extern int host_fatal_status;     /* port_fatal's exit status (1) */
extern int host_no_dialogs;       /* --no-dialogs: errors and the disc on the console only */

/* main's own */
extern int host_argc;
extern char **host_argv;

/* ---- the other versions' programs in a package (beside.c) ---- */
/* whether the disc of `version` can be played: by this program, or by its
   own beside this one */
int host_plays(const char *version);
/* started again as that one; disc: its path, NULL when it was an argument */
void host_hand_over(const char *version, const char *disc) __attribute__((noreturn));
#ifdef _WIN32
void host_win32_console(void);
#endif

/* ---- the user's directories (paths.c), malloc'd; NULL when the platform
   gives none ---- */
char *host_data_dir(void);        /* the memory cards, the disc remembered */
char *host_config_dir(void);      /* the settings */
char *host_cache_dir(void);       /* a zip's disc unpacked */
/* the directories a file's path needs, made */
void host_make_dirs(const char *path);
/* dir/name, malloc'd; dir is freed (NULL stays NULL) */
char *host_path_in(char *dir, const char *name);

/* ---- the settings (settings.c): the command line's options in a file ---- */
/* the options of the file at path (NULL: the user's own, made with every
   line a comment when there is none), as arguments: *argc of them */
char **host_settings_read(const char *path, int *argc);

/* ---- the disc (disc.c) ---- */
/* a zip, .cue or .bin: opened if it is Future Cop's disc of a version that
   can be played here (host_plays(); port_disc_version() is which) and, with
   check, an unchanged one: the sha1; else 0, and host_disc_error() says why,
   for the player to read */
int host_disc_try(const char *path, int check);
const char *host_disc_error(void);
/* the .cue or .bin opened (a zip's: the unpacked one's) */
const char *host_disc_path(void);
/* the player's disc without one on the command line (discfind.c): the one
   remembered, or the one picked now; opened.  With a path, that one,
   remembered if the window is on */
void host_disc_find(const char *path, int check);
/* the only .bin in a zip into file `out` (zip.c), its sha1 made on the way;
   0, and why in err, when it can't be */
int host_zip_find(const char *path, uint32_t *crc, uint64_t *size, char *err, size_t errlen);
int host_zip_unpack(const char *path, const char *out, uint8_t sha1[20], char *err, size_t errlen);
/* the version whose original disc has this sha1, NULL: none */
const char *host_disc_known(const uint8_t sum[20]);
/* a file of the disc's, malloc'd; NULL if it isn't there */
uint8_t *host_disc_load(const char *name, uint32_t *size);

/* ---- the executable's data (exefill.c) ---- */
void host_exe_fill(void);

/* ---- the picture (video.c) ----
   The software renderer always draws: its VRAM is what the game reads back
   and what --hash and --shots take, whatever the window shows.  The OpenGL
   renderer (video_gl.c) draws the same beside it, for the window only. */
extern int host_renderer;         /* --renderer: HOST_SOFT, HOST_GL */
extern int host_gl_unasked;       /* HOST_GL is only the default: not worth it where the processor does it */
extern int host_gl_picture_unasked; /* its scale, aspect and smoothed edges are only the default: made lighter where too slow */
enum { HOST_SOFT, HOST_GL };
extern int host_fullscreen;       /* --fullscreen */
extern int host_vsync;            /* --no-vsync: 0 */
extern double host_test_hz;       /* --test-hz: the display's rate taken to be that; 0: as it says */
void host_video_init(void);
/* the picture shown (present 0: only the renderer's work done) */
void host_video_frame(int present);
/* the last picture shown again, with what overlay.c has over it now */
void host_video_again(void);
/* what the window's context had is gone (web.c): it is made anew at the next
   frame */
void host_video_lost(void);
/* the window's events, given to input.c too */
void host_video_events(void);
/* where a point of the window's is in the game's picture, 320 wide and 240
   high (a wide picture's sides are outside) */
void host_video_point(int x, int y, int *px, int *py);
int host_quit_requested(void);
/* the window's display's refresh rate when the pictures shown wait for it,
   else 0 */
double host_video_sync_hz(void);
/* its refresh rate when there can be pictures between the frames
   (--interpolate), else 0; the one at t (0 to 1) of the way from the frame
   shown to the next, shown (0: there is none); the frame itself once more */
double host_video_between_hz(void);
int host_video_between(double t);
void host_video_again(void);
/* FNV-1a of the displayed picture, and the picture as a BMP */
uint32_t host_frame_hash(void);
/* the software renderer's VRAM, which the game reads back */
const void *host_vram(size_t *size);
void host_frame_shot(const char *path);
/* pixels (0x00RRGGBB) as a 24-bit BMP */
void host_bmp_write(const char *path, const uint32_t *pic, int w, int h);

/* ---- the OpenGL renderer (video_gl.c) ---- */
extern int host_gl_scale;         /* --scale: the internal resolution, 0: the window's */
extern int host_gl_msaa;          /* --msaa */
extern int host_gl_no_dither;     /* --no-dither */
extern int host_gl_perspective;   /* --perspective */
extern int host_gl_no_wobble;     /* --no-wobble */
extern int host_gl_bilinear;      /* --bilinear */
extern double host_gl_aspect;     /* --aspect: width over height, 0: the window's */
/* the wide picture (wide.c): its columns past each side of the 320, 0 for none;
   a list drawn into it alone, whose 4:3 one DrawOTag has next */
int host_gl_wide_columns(void);
void host_gl_wide_draw(const void *ot, int narrow); /* narrow: not past the 320 */
/* --view: 1 or 2, the player of a game of two whose view is the whole
   picture; 0: the split screen.  host_gl_view(): whether it can be shown;
   host_gl_wide_own(): the next list isn't for the picture */
extern int host_view;
int host_gl_view(void);
void host_gl_wide_own(void);
extern int host_view_check; /* --view-check (wide.c) */
extern int host_gl_check;         /* --gl-check: each frame compared with the software one's */
extern long host_shot_every; /* --shot-every (main.c) */
extern const char *host_gl_shots; /* --gl-shots: its pictures as BMPs */
struct PsxSoft;
/* the window (SDL_Window *, NULL: none could be made) with the renderer
   attached beside `soft` */
void *host_gl_init(struct PsxSoft *soft);
void host_gl_present(void);
/* the picture's shape in the window, width over height */
double host_gl_shape(void);
/* it is made anew at the next frame, from the software one's VRAM (the page:
   the browser took its memory away; web.c); and made to cost less for the
   rest of the run: 1: 2x at most and no edges smoothed, 2: 4:3, 3: 1x,
   0: nothing is left to take away */
void host_gl_again(void);
int host_gl_lighter(void);
/* the picture host_interp_draw() made: shown; as a BMP; its hash */
void host_gl_between_present(void);
void host_gl_between_shot(const char *path);
uint32_t host_gl_between_hash(void);
/* that one (1), or the frame's own (0): RGBA bytes */
const uint32_t *host_gl_picture(int between, int *w, int *h);
/* the frame's own picture's hash */
uint32_t host_gl_hash(void);
/* --view's from now on (host_view) */
void host_gl_set_view(int view);
/* after each frame, for --gl-check and --gl-shots */
void host_gl_frame(const struct PsxSoft *soft);
/* --gl-check's counts so far, on stderr (at the exit too, but in the page) */
void host_gl_check_report(void);
/* the precise GTE path (precise.c), for --perspective and --no-wobble */
struct PsxGl;
void host_precise_attach(struct PsxGl *gl);
/* its hooks into libgpu, for interp.c's to call (NULL: none) */
extern const void *(*host_precise_hint)(const void *prim);
extern void (*host_precise_drawn)(void);

/* ---- the pictures between the game's frames (interp.c) ---- */
extern int host_interpolate;      /* --interpolate */
extern int host_interp_stats;     /* --interp-stats */
extern int host_interp_break;     /* --interp-break: wrong on purpose, for the check */
extern int host_interp_check;     /* --interp-check (interp_check.c) */
extern int host_interp_limit;     /* its pictures' pixels that may be in neither frame */
void host_interp_checked(void);   /* in each vertical blank */
extern double host_fps;           /* --fps: the pictures a second at most, headless exactly; 0: the display's */
/* idle: the renderer's wide picture is there for this alone */
void host_interp_attach(struct PsxGl *gl, int idle);
/* the renderer was made anew */
void host_interp_renderer(struct PsxGl *gl);
/* whether there will be pictures between, for now: nothing is kept else */
void host_interp_on(int on);
/* the display has moved to the frame drawn last */
void host_interp_flip(void);
/* whether the frame drawn last is about to be shown and there are pictures
   between the one that is and it */
int host_interp_ready(void);
/* the one at t (0 to 1) drawn, for host_gl_between_*() */
void host_interp_draw(double t);
/* the frame drawn last as it is, the same way (the check's) */
void host_interp_same(void);
/* a picture may stay for several vertical blanks (a demo's: port_interp_span()): how far on the way to the next one
   t of the way from this blank to the next is; whether some have passed, so that what is shown in place of the picture
   itself is one on the way; whether the next is shown at the next blank; a blank has passed */
double host_interp_at(double t);
int host_interp_under_way(void);
int host_interp_due(void);
void host_interp_blank(void);

/* ---- the frame's pace (pace.c) ---- */
/* waits until the next frame is due; hz: host_video_sync_hz()'s, and
   host_video_between_hz()'s */
void host_pace(double hz, double between_hz);
/* before a frame's picture is shown: 0, or how far on the way to the next
   the picture is to be that takes its place (--interpolate); < 0: none
   yet (--fps) */
double host_pace_first(double between_hz);
/* the pictures between shown so far */
unsigned long host_pace_between(void);
/* and those of the game's own left out, as they came too late */
unsigned long host_pace_skipped(void);
/* whether the next picture is so late that it is better not shown */
int host_pace_skip(void);
/* --pace-stats: what the pace did, on stderr at the end */
extern int host_pace_stats;

/* ---- the input (input.c) ---- */
/* --input: a script, the pads' buttons by frame */
void host_input_script(const char *path);
/* --record-input: such a script written */
void host_input_record(const char *path);
void host_input_event(const void *sdl_event);
/* --key ACTION=KEY or BUTTON=KEY, --keyboard 1|2, --analog on|off */
void host_input_key(const char *spec);
void host_input_list(void);       /* --list-keys */
/* --controls: the keyboard and the mouse as what they are, or the keyboard
   as a pad; auto: the first, unless --key gave a pad's button a key */
enum { HOST_CONTROLS_AUTO, HOST_CONTROLS_KEYS, HOST_CONTROLS_PAD };
extern int host_input_scheme;
int host_input_keys(void);        /* whether it is the first */
extern int host_mouse_speed;      /* --mouse-speed, in per cent */
extern int host_mouse_invert;     /* --invert-mouse */
/* the mouse moved while the game had it; it lost it (the browser's Esc):
   pause: the game is to stop */
void host_input_motion(double x, double y);
void host_input_capture_lost(int pause);
/* the game's side of the keyboard and the mouse (port_keys.h;
   port/standins/controls.c), NULL in a program without the game */
typedef struct {
    void (*vblank)(const PortKeys keys[2]);
    uint16_t (*pad)(int player);
    int (*look)(int player, int *split);
} HostControls;
extern const HostControls *host_input_controls;
extern int host_input_keyboard;
extern int host_input_digital;
extern int host_no_rumble;        /* --no-rumble */
/* the pads as the next frame's game code reads them */
void host_input_poll(void);
/* an online match (port/net/netplay.c): the player this machine's own
   controls are (0 or 1; -1: no match), and who gives both pads: the local
   one's is in [0] of each, and the two players' are put in their place
   (there: whether it is plugged in) */
extern int host_input_player;
extern void (*host_input_match)(uint16_t down[2], uint8_t axes[2][4], int analog[2], int there[2], PortKeys keys[2]);
/* the script's buttons for a frame */
uint16_t host_input_script_at(uint32_t frame);
/* --bot (port/tools/bot, a build with PORT_BOT): pad 1's buttons, given the script's */
extern uint16_t (*host_input_bot)(uint16_t buttons);

/* ---- the sound (audio.c) ---- */
/* wav_path: --wav's file or NULL */
void host_audio_init(const char *wav_path);
extern double host_volume;        /* --volume, 0 to 1 */
extern int host_sound_buffer;     /* --sound-buffer: the device's, in samples */

/* ---- the memory cards (cards.c) ---- */
int host_cards_option(int argc, char **argv, int *i);
void host_cards_init(void);
/* an online match's: a blank card in memory in slot 1, none in slot 2,
   whatever the options say */
void host_cards_match(void);
/* it is over: the player's own cards again */
void host_cards_match_over(void);
void host_cards_frame(void);
/* at the next frame: slot 0 or 1's card out, in, none, blank or a file */
void host_card_change(int slot, const char *spec);

/* ---- what the SPU is fed (spulog.c, --spulog) ---- */
void host_spulog_open(const char *path);
void host_spulog_frame(void);

/* ---- the game's variables, digested (digest.c, --digest-log, --digest-at) ---- */
void host_digest_open(const char *path);
void host_digest_at(const char *list);
int host_digest_on(void);
void host_digest_frame(uint32_t frame, uint32_t picture);
/* a digest of each variable (out NULL: only how many), and its name */
int host_digest_parts(uint32_t *out);
const char *host_digest_part_name(int i);
/* under --timing: at the game's DrawOTag() that the emulator made in `frame` */
void host_digest_point(uint32_t frame);

/* ---- an emulator's timing (timing.c, --timing) ---- */
void host_timing_load(const char *path);
/* before it, in a build with PORT_BOT: the trace is a pipe from an emulator
   that runs beside the port, one frame each time it is given pad 1's buttons
   for it through the pipe `pads`: `buttons` says them (port/tools/bot_play.py) */
void host_timing_live(const char *pads, uint16_t (*buttons)(uint32_t frame));
/* --timing-skip: the functions the emulator doesn't count */
void host_timing_skip(const char *path);
/* the exit status of a run that ends: 0, or 4 if it parted from the
   emulator's calls (0 without --timing) */
int host_timing_status(void);
/* --timing-hooks: what psx_run is to trace */
void host_timing_list(void);

#endif /* HOST_H */
