/* MechaJudgeLA: the host's own files' shared declarations (port/host).
   What it gives the Psy-Q libraries is port/include/port.h's. */
#ifndef HOST_H
#define HOST_H

#include <stdint.h>

#include "port.h"

/* ---- options (main.c) ---- */
extern int host_headless;         /* --headless: no window, no pace */
extern int host_quiet;            /* -q */
extern int host_no_sound;         /* --no-sound */

/* ---- the disc (disc.c) ---- */
void host_disc_open(const char *path);
/* a file of the disc's, malloc'd; NULL if it isn't there */
uint8_t *host_disc_load(const char *name, uint32_t *size);

/* ---- the executable's data (exefill.c) ---- */
void host_exe_fill(void);

/* ---- the picture (video.c) ---- */
void host_video_init(void);
void host_video_frame(void);
int host_quit_requested(void);
/* FNV-1a of the displayed picture, and the picture as a BMP */
uint32_t host_frame_hash(void);
void host_frame_shot(const char *path);

/* ---- the input (input.c) ---- */
/* --input: a script, the pads' buttons by frame */
void host_input_script(const char *path);
void host_input_event(const void *sdl_event);
/* the pads as the next frame's game code reads them */
void host_input_poll(void);

/* ---- the sound (audio.c) ---- */
/* wav_path: --wav's file or NULL */
void host_audio_init(const char *wav_path);

/* ---- the memory cards (cards.c) ---- */
int host_cards_option(int argc, char **argv, int *i);
void host_cards_init(void);
void host_cards_frame(void);

/* ---- what the SPU is fed (spulog.c, --spulog) ---- */
void host_spulog_open(const char *path);
void host_spulog_frame(void);

/* ---- the game's variables, digested (digest.c, --digest-log, --digest-at) ---- */
void host_digest_open(const char *path);
void host_digest_at(const char *list);
int host_digest_on(void);
void host_digest_frame(uint32_t frame, uint32_t picture);
/* under --timing: at the game's DrawOTag() that the emulator made in `frame` */
void host_digest_point(uint32_t frame);

/* ---- an emulator's timing (timing.c, --timing) ---- */
void host_timing_load(const char *path);
/* --timing-skip: the functions the emulator doesn't count */
void host_timing_skip(const char *path);
/* --timing-hooks: what psx_run is to trace */
void host_timing_list(void);

#endif /* HOST_H */
