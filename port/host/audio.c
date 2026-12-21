/* MechaJudgeLA: the sound out.  The SPU (port/spu) runs on the game's
   thread: after each vertical blank's work, the frame's samples (735 at
   60 Hz for us, 882 at 50 Hz for eu and de), rendered in pieces between
   the CD drive's sectors (port/psyq/libcd.c's clock, in the same samples),
   so that the CD's audio, the movies' frames and the SPU's voices keep the
   same time on every run.  The samples go to SDL's queue (nothing renders
   in the device's callback) and to --wav's file.  From FutureTankSR's
   port/host/audio.c (the same author: NOTICES.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"
#include "libspu_port.h"

#ifdef PORT_HAVE_SDL
#include <SDL.h>
static SDL_AudioDeviceID dev;
#endif

#define RATE 44100
#define FRAME (RATE / PORT_VBLANK_HZ)

static FILE *wav;
static uint32_t wav_frames;

static void le32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t) v;
    p[1] = (uint8_t) (v >> 8);
    p[2] = (uint8_t) (v >> 16);
    p[3] = (uint8_t) (v >> 24);
}

/* a RIFF header for 44100 Hz 16-bit stereo, `frames` long */
static void wav_header(uint8_t h[44], uint32_t frames) {
    memcpy(h, "RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x02\0\0\0\0\0\0\0\0\0\x04\0\x10\0data\0\0\0\0", 44);
    le32(h + 4, 36 + frames * 4);
    le32(h + 24, RATE);
    le32(h + 28, RATE * 4);
    le32(h + 40, frames * 4);
}

static void wav_close(void) {
    uint8_t h[44];

    if (!wav) {
        return;
    }
    wav_header(h, wav_frames);
    fseek(wav, 0, SEEK_SET);
    fwrite(h, 1, sizeof(h), wav);
    fclose(wav);
    wav = NULL;
}

void host_audio_init(const char *wav_path) {
    PsxSpu *spu = psxspu_create();

    if (!spu) {
        port_fatal("out of memory for the SPU\n");
    }
    libspu_port_init(spu); /* before the game's first sound call */
    psxspu_set_cd_input(spu, port_cdrom_audio, NULL);
    if (wav_path) {
        uint8_t h[44];

        wav = fopen(wav_path, "wb");
        if (!wav) {
            port_fatal("can't write %s\n", wav_path);
        }
        wav_header(h, 0);
        fwrite(h, 1, sizeof(h), wav);
        atexit(wav_close);
    }
#ifdef PORT_HAVE_SDL
    if (!host_headless && !host_no_sound) {
        SDL_AudioSpec want;

        if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
            port_log("no sound: %s\n", SDL_GetError());
            return;
        }
        memset(&want, 0, sizeof(want));
        want.freq = RATE;
        want.format = AUDIO_S16SYS;
        want.channels = 2;
        want.samples = 1024;
        dev = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);
        if (dev == 0) {
            port_log("no sound: %s\n", SDL_GetError());
            return;
        }
        SDL_PauseAudioDevice(dev, 0);
    }
#endif
}

void port_vsync_hooks(void) {
    int16_t buf[FRAME * 2];
    uint32_t done = 0;

    while (done < FRAME) {
        uint32_t n = port_cdrom_until();

        if (n > FRAME - done) {
            n = FRAME - done;
        }
        port_cdrom_feed(n); /* (the CD audio on the drive's clock, before its samples) */
        libspu_port_render(buf + 2 * done, n);
        port_cdrom_advance(n);
        done += n;
    }
    if (wav) {
        fwrite(buf, 4, FRAME, wav); /* (a little-endian host: port.h) */
        wav_frames += FRAME;
    }
#ifdef PORT_HAVE_SDL
    /* without the pace, more is made than played: past a quarter of a
       second waiting, a frame's sound is left out rather than late */
    if (dev != 0 && SDL_GetQueuedAudioSize(dev) < RATE * 4 / 4) {
        SDL_QueueAudio(dev, buf, sizeof(buf));
    }
#endif
}
