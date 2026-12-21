/* MechaJudgeLA: the two pads, as the PlayStation's send their buttons
   (active low; bit 0 SELECT, 3 START, 4-7 UP RIGHT DOWN LEFT, 8-11 L2 R2
   L1 R1, 12-15 TRIANGLE CIRCLE CROSS SQUARE), from the keyboard and SDL's
   game controllers, and from --input's script (FutureTankSR's tools/src/psx_run.c's
   format).  A pad is digital unless a game controller drives it or the
   script's line has a stick (LX=N, LY=N, RX=N, RY=N, or ANALOG): then a
   DualShock in its analog mode.  From FutureTankSR's port/host/input.c, its
   keys after Fuse64's (the same author: NOTICES.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"

#ifdef PORT_HAVE_SDL
#include <SDL.h>
#endif

enum {
    PAD_SELECT = 1 << 0,
    PAD_L3 = 1 << 1, /* (the DualShock's, in its analog mode) */
    PAD_R3 = 1 << 2,
    PAD_START = 1 << 3,
    PAD_UP = 1 << 4,
    PAD_RIGHT = 1 << 5,
    PAD_DOWN = 1 << 6,
    PAD_LEFT = 1 << 7,
    PAD_L2 = 1 << 8,
    PAD_R2 = 1 << 9,
    PAD_L1 = 1 << 10,
    PAD_R1 = 1 << 11,
    PAD_TRIANGLE = 1 << 12,
    PAD_CIRCLE = 1 << 13,
    PAD_CROSS = 1 << 14,
    PAD_SQUARE = 1 << 15
};

static uint16_t down[2]; /* the buttons held, active high */
/* the sticks (RX RY LX LY, as the pad sends them) and whether each pad
   answers as a DualShock in its analog mode */
static uint8_t axes[2][4];
static int analog[2];

#ifdef PORT_HAVE_SDL
static SDL_GameController *pads[2];
#endif

/* --input: from FRAME on, BUTTON... held, and the ones after `every N`
   pressed for the last 4 of every N frames, until the next line;
   `2:BUTTON` is controller 2's */
#define TAP_FRAMES 4
static struct step {
    unsigned frame, held, tap, every;
    int analog;      /* ANALOG or a stick on the line */
    uint8_t axes[4]; /* RX RY LX LY (0x80 when not given) */
} *steps[2];
static int nsteps[2];

static const struct {
    const char *name;
    uint16_t bit;
} button_names[] = {
    { "CROSS", PAD_CROSS }, { "CIRCLE", PAD_CIRCLE }, { "SQUARE", PAD_SQUARE }, { "TRIANGLE", PAD_TRIANGLE },
    { "START", PAD_START }, { "SELECT", PAD_SELECT }, { "UP", PAD_UP },         { "DOWN", PAD_DOWN },
    { "LEFT", PAD_LEFT },   { "RIGHT", PAD_RIGHT },   { "L1", PAD_L1 },         { "R1", PAD_R1 },
    { "L2", PAD_L2 },       { "R2", PAD_R2 },
};

static void script(const char *path, int pad) {
    FILE *f = fopen(path, "r");
    char line[512];
    int lineno = 0;
    struct step *other = NULL; /* (2:BUTTON's, each line's) */
    int nother = 0, uses_other = 0;

    if (!f) {
        port_fatal("can't read %s\n", path);
    }
    while (fgets(line, sizeof(line), f)) {
        char *tok, *hash = strchr(line, '#');
        struct step st = { 0, 0, 0, 0, 0, { 0x80, 0x80, 0x80, 0x80 } };
        struct step st2 = { 0, 0, 0, 0, 0, { 0x80, 0x80, 0x80, 0x80 } };
        unsigned *b = &st.held, *b2 = &st2.held;

        lineno++;
        if (hash) {
            *hash = 0;
        }
        tok = strtok(line, " \t\r\n");
        if (!tok) {
            continue;
        }
        st.frame = st2.frame = (unsigned) strtoul(tok, NULL, 0);
        while ((tok = strtok(NULL, " \t\r\n")) != NULL) {
            size_t k;
            unsigned *into = b;

            if (strcmp(tok, "-") == 0) {
                continue;
            }
            if (strcmp(tok, "every") == 0) {
                tok = strtok(NULL, " \t\r\n");
                st.every = st2.every = tok ? (unsigned) strtoul(tok, NULL, 0) : 0;
                if (st.every < 2 * TAP_FRAMES) {
                    port_fatal("%s:%d: bad 'every'\n", path, lineno);
                }
                b = &st.tap;
                b2 = &st2.tap;
                continue;
            }
            if (strncmp(tok, "2:", 2) == 0 && pad == 0) {
                tok += 2;
                into = b2;
                uses_other = 1;
            }
            {
                static const char *const stick[4] = { "RX=", "RY=", "LX=", "LY=" };
                struct step *s = into == b2 ? &st2 : &st;
                int a;

                if (strcmp(tok, "ANALOG") == 0) {
                    s->analog = 1;
                    continue;
                }
                for (a = 0; a < 4; a++) {
                    if (strncmp(tok, stick[a], 3) == 0) {
                        unsigned long v = strtoul(tok + 3, NULL, 0);

                        if (v > 255) {
                            port_fatal("%s:%d: %s: a stick from 0 to 255\n", path, lineno, tok);
                        }
                        s->axes[a] = (uint8_t) v;
                        s->analog = 1;
                        break;
                    }
                }
                if (a < 4) {
                    continue;
                }
            }
            for (k = 0; k < sizeof(button_names) / sizeof(button_names[0]); k++) {
                if (strcmp(tok, button_names[k].name) == 0) {
                    *into |= button_names[k].bit;
                    break;
                }
            }
            if (k == sizeof(button_names) / sizeof(button_names[0])) {
                port_fatal("%s:%d: no button %s\n", path, lineno, tok);
            }
        }
        steps[pad] = realloc(steps[pad], sizeof(*steps[pad]) * (size_t) (nsteps[pad] + 1));
        steps[pad][nsteps[pad]++] = st;
        other = realloc(other, sizeof(*other) * (size_t) (nother + 1));
        other[nother++] = st2;
    }
    fclose(f);
    if (uses_other) {
        free(steps[1]);
        steps[1] = other;
        nsteps[1] = nother;
    } else {
        free(other);
    }
}

void host_input_script(const char *path) {
    script(path, 0);
}

/* the script's buttons for the frame the vertical blank starts (psx_run's frame
   F: the BIOS reads the pads in the blank at its start) */
static uint16_t script_buttons(int pad) {
    unsigned frame = port_vblanks + 1;
    const struct step *s = NULL;
    uint16_t b;
    int i;

    for (i = 0; i < nsteps[pad] && steps[pad][i].frame <= frame; i++) {
        s = &steps[pad][i];
    }
    if (!s) {
        return 0;
    }
    if (s->analog) {
        analog[pad] = 1;
        memcpy(axes[pad], s->axes, 4);
    }
    b = (uint16_t) s->held;
    if (s->every && (frame - s->frame) % s->every >= s->every - TAP_FRAMES) {
        b |= (uint16_t) s->tap;
    }
    return b;
}

/* the keys of each button (SDL's scancodes) */
#define KEYS_MAX 4
#ifdef PORT_HAVE_SDL
static const struct {
    uint16_t bit;
    int key[KEYS_MAX]; /* SDL_Scancode, 0: none */
} keymap[] = {
    { PAD_UP, { SDL_SCANCODE_UP } },
    { PAD_DOWN, { SDL_SCANCODE_DOWN } },
    { PAD_LEFT, { SDL_SCANCODE_LEFT } },
    { PAD_RIGHT, { SDL_SCANCODE_RIGHT } },
    { PAD_CROSS, { SDL_SCANCODE_X, SDL_SCANCODE_SPACE } },
    { PAD_CIRCLE, { SDL_SCANCODE_C } },
    { PAD_SQUARE, { SDL_SCANCODE_Z } },
    { PAD_TRIANGLE, { SDL_SCANCODE_S } },
    { PAD_L1, { SDL_SCANCODE_Q } },
    { PAD_R1, { SDL_SCANCODE_W } },
    { PAD_L2, { SDL_SCANCODE_A } },
    { PAD_R2, { SDL_SCANCODE_D } },
    { PAD_START, { SDL_SCANCODE_RETURN } },
    { PAD_SELECT, { SDL_SCANCODE_RSHIFT, SDL_SCANCODE_BACKSPACE } },
};
#endif

void host_input_event(const void *sdl_event) {
#ifdef PORT_HAVE_SDL
    const SDL_Event *ev = sdl_event;
    int i;

    if (ev->type == SDL_CONTROLLERDEVICEADDED) {
        for (i = 0; i < 2; i++) {
            if (!pads[i]) {
                pads[i] = SDL_GameControllerOpen(ev->cdevice.which);
                break;
            }
        }
    } else if (ev->type == SDL_CONTROLLERDEVICEREMOVED) {
        for (i = 0; i < 2; i++) {
            if (pads[i] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pads[i])) == ev->cdevice.which) {
                SDL_GameControllerClose(pads[i]);
                pads[i] = NULL;
            }
        }
    }
#else
    (void) sdl_event;
#endif
}

void host_input_poll(void) {
#ifdef PORT_HAVE_SDL
    static const SDL_GameControllerAxis stick[4] = { SDL_CONTROLLER_AXIS_RIGHTX, SDL_CONTROLLER_AXIS_RIGHTY,
                                                     SDL_CONTROLLER_AXIS_LEFTX, SDL_CONTROLLER_AXIS_LEFTY };
    const uint8_t *k;
    size_t j;
    int i, n;
#endif

    analog[0] = analog[1] = 0;
    memset(axes, 0x80, sizeof(axes));
    down[0] = nsteps[0] ? script_buttons(0) : 0;
    down[1] = nsteps[1] ? script_buttons(1) : 0;
#ifdef PORT_HAVE_SDL
    if (host_headless) {
        return;
    }
    k = SDL_GetKeyboardState(NULL);
    for (j = 0; j < sizeof(keymap) / sizeof(keymap[0]); j++) {
        for (n = 0; n < KEYS_MAX && keymap[j].key[n]; n++) {
            if (k[keymap[j].key[n]]) {
                down[0] |= keymap[j].bit;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        SDL_GameController *c = pads[i];
        uint16_t p = 0;

        if (!c) {
            continue;
        }
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_DPAD_UP)) p |= PAD_UP;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_DPAD_DOWN)) p |= PAD_DOWN;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_DPAD_LEFT)) p |= PAD_LEFT;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) p |= PAD_RIGHT;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_A)) p |= PAD_CROSS;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_B)) p |= PAD_CIRCLE;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_X)) p |= PAD_SQUARE;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_Y)) p |= PAD_TRIANGLE;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_LEFTSHOULDER)) p |= PAD_L1;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) p |= PAD_R1;
        if (SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 16384) p |= PAD_L2;
        if (SDL_GameControllerGetAxis(c, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 16384) p |= PAD_R2;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_START)) p |= PAD_START;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_BACK)) p |= PAD_SELECT;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_LEFTSTICK)) p |= PAD_L3;
        if (SDL_GameControllerGetButton(c, SDL_CONTROLLER_BUTTON_RIGHTSTICK)) p |= PAD_R3;
        analog[i] = 1;
        for (n = 0; n < 4; n++) {
            axes[i][n] = (uint8_t) ((SDL_GameControllerGetAxis(c, stick[n]) + 32768) >> 8);
        }
        down[i] |= p;
    }
#endif
}

uint16_t port_pad_buttons(int port) {
    return (uint16_t) ~down[port & 1];
}

int port_pad_present(int port) {
    if ((port & 1) == 0 || nsteps[1]) {
        return 1;
    }
#ifdef PORT_HAVE_SDL
    return !host_headless && pads[1] != NULL;
#else
    return 0;
#endif
}

int port_pad_analog(int port, uint8_t sticks[4]) {
    port &= 1;
    memcpy(sticks, axes[port], 4);
    return analog[port] ? 0x73 : 0;
}
