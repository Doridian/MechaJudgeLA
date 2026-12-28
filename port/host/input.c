/* MechaJudgeLA: the two pads, as the PlayStation's send their buttons
   (active low; bit 0 SELECT, 3 START, 4-7 UP RIGHT DOWN LEFT, 8-11 L2 R2
   L1 R1, 12-15 TRIANGLE CIRCLE CROSS SQUARE), from the keyboard and SDL's
   game controllers, and from --input's script (FutureTankSR's tools/src/psx_run.c's
   format).  A pad is digital unless a game controller drives it or the
   script's line has a stick (LX=N, LY=N, RX=N, RY=N, or ANALOG): then a
   DualShock in its analog mode, whose motors shake the controller.  UNPLUGGED
   on a line: no controller there.  The
   keyboard and the mouse are player 1's (--keyboard 2: player 2's), as what
   they are (port_keys.h; port/standins/controls.c plays them), or, with
   --controls pad, the keyboard is that player's pad.  The first controller
   is pad 1's, the second pad 2's; a player has what was used last.  From
   FutureTankSR's port/host/input.c, the pad's keys after Fuse64's (the same
   author: NOTICES.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"
#include "web.h"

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
static int cut[2];   /* the script's UNPLUGGED */
static int there[2]; /* in a match online: which of the two are plugged in */
static PortKeys keys[2]; /* the players' keyboards and mice; KEYS_NONE: a pad */

#ifdef PORT_HAVE_SDL
static SDL_GameController *pads[2];
static uint32_t shaking[2]; /* the motors as last given to the controller */
static uint32_t shaken_at[2];
static int lost; /* the first controller was taken out, and nothing else is used since */
#endif

int host_input_keyboard = 1;
int host_input_digital;
int host_no_rumble;
int host_view; /* (whose machine this is) */
const HostControls *host_input_controls;
int host_input_scheme = HOST_CONTROLS_AUTO;
int host_mouse_speed = 100;
int host_mouse_invert;

/* --input: from FRAME on, BUTTON... held, and the ones after `every N`
   pressed for the last 4 of every N frames, until the next line;
   `2:BUTTON` is controller 2's */
#define TAP_FRAMES 4
static struct step {
    unsigned frame, held, tap, every;
    int analog;      /* ANALOG or a stick on the line */
    int cut;         /* UNPLUGGED */
    uint8_t axes[4]; /* RX RY LX LY (0x80 when not given) */
    PortKeys keys;   /* KEYS, k:ACTION, LOOK=X,Y, POINT=X,Y, TEXT=C */
} *steps[2];
static int nsteps[2];

/* what a keyboard and a mouse do: --input's names for it (k:FORWARD), and
   --key's; those from UP on are the menus', which can't be set */
static const struct {
    const char *name;
    uint32_t bit;
} action_names[] = {
    { "FORWARD", KEYS_FORWARD },   { "BACKWARD", KEYS_BACKWARD },   { "STRAFE_LEFT", KEYS_STRAFE_LEFT },
    { "STRAFE_RIGHT", KEYS_STRAFE_RIGHT }, { "TURN_LEFT", KEYS_TURN_LEFT }, { "TURN_RIGHT", KEYS_TURN_RIGHT },
    { "JUMP", KEYS_JUMP },         { "CROUCH", KEYS_CROUCH },       { "WALK", KEYS_WALK },
    { "GUN", KEYS_GUN },           { "HEAVY", KEYS_HEAVY },         { "SPECIAL", KEYS_SPECIAL },
    { "TARGET", KEYS_TARGET },     { "TRANSFORM", KEYS_TRANSFORM }, { "CAMERA", KEYS_CAMERA },
    { "MAP", KEYS_MAP },           { "PAUSE", KEYS_PAUSE },       { "ACTION", KEYS_ACTION },
#define ACTIONS_SET 18
    { "UP", KEYS_UP },             { "DOWN", KEYS_DOWN },           { "LEFT", KEYS_LEFT },
    { "RIGHT", KEYS_RIGHT },       { "ENTER", KEYS_ENTER },         { "BACK", KEYS_BACK },
    { "CLICK", KEYS_CLICK },
};
#define ACTIONS (sizeof(action_names) / sizeof(action_names[0]))

static const struct {
    const char *name;
    uint16_t bit;
} button_names[] = {
    { "CROSS", PAD_CROSS }, { "CIRCLE", PAD_CIRCLE }, { "SQUARE", PAD_SQUARE }, { "TRIANGLE", PAD_TRIANGLE },
    { "START", PAD_START }, { "SELECT", PAD_SELECT }, { "UP", PAD_UP },         { "DOWN", PAD_DOWN },
    { "LEFT", PAD_LEFT },   { "RIGHT", PAD_RIGHT },   { "L1", PAD_L1 },         { "R1", PAD_R1 },
    { "L2", PAD_L2 },       { "R2", PAD_R2 },
    { "L3", PAD_L3 },       { "R3", PAD_R3 },
};

/* a token of --input's that says what the keyboard and the mouse do: 1; -1:
   it is wrong */
static int script_keys(const char *tok, PortKeys *k) {
    size_t i;
    int x, y, n = 0;

    if (strcmp(tok, "KEYS") == 0) {
        k->mode = k->mode == KEYS_NONE ? KEYS_LOOK : k->mode;
        return 1;
    }
    if (strncmp(tok, "k:", 2) == 0) {
        for (i = 0; i < ACTIONS; i++) {
            if (strcmp(tok + 2, action_names[i].name) == 0) {
                k->held |= action_names[i].bit;
                k->mode = k->mode == KEYS_NONE ? KEYS_LOOK : k->mode;
                return 1;
            }
        }
        return -1;
    }
    if (strncmp(tok, "LOOK=", 5) == 0 || strncmp(tok, "POINT=", 6) == 0) {
        int look = tok[0] == 'L';

        if (sscanf(strchr(tok, '=') + 1, "%d,%d%n", &x, &y, &n) != 2 || strchr(tok, '=')[1 + n] != 0 || x < -32768 ||
            x > 32767 || y < -32768 || y > 32767) {
            return -1;
        }
        k->mode = look ? KEYS_LOOK : KEYS_POINT;
        k->x = (int16_t) x;
        k->y = (int16_t) y;
        return 1;
    }
    if (strncmp(tok, "TEXT=", 5) == 0) {
        k->text = strcmp(tok + 5, "SPACE") == 0 ? ' ' : strcmp(tok + 5, "ERASE") == 0 ? KEYS_ERASE : (uint8_t) tok[5];
        k->mode = k->mode == KEYS_NONE ? KEYS_LOOK : k->mode;
        return k->text == 0 || (tok[6] != 0 && k->text != ' ' && k->text != KEYS_ERASE) ? -1 : 1;
    }
    return 0;
}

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
        struct step st = { 0, 0, 0, 0, 0, 0, { 0x80, 0x80, 0x80, 0x80 }, { 0, 0, 0, 0, 0 } };
        struct step st2 = { 0, 0, 0, 0, 0, 0, { 0x80, 0x80, 0x80, 0x80 }, { 0, 0, 0, 0, 0 } };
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
                if (strcmp(tok, "-") == 0) {
                    continue;
                }
            }
            {
                static const char *const stick[4] = { "RX=", "RY=", "LX=", "LY=" };
                struct step *s = into == b2 ? &st2 : &st;
                int a;

                if (strcmp(tok, "ANALOG") == 0) {
                    s->analog = 1;
                    continue;
                }
                if (strcmp(tok, "UNPLUGGED") == 0) {
                    s->cut = 1;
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
                a = script_keys(tok, &s->keys);
                if (a < 0) {
                    port_fatal("%s:%d: %s: k:ACTION, LOOK=X,Y, POINT=X,Y or TEXT=C\n", path, lineno, tok);
                }
                if (a) {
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
static uint16_t script_buttons(int pad, uint32_t frame) {
    const struct step *s = NULL;
    uint16_t b;
    int i;

    for (i = 0; i < nsteps[pad] && steps[pad][i].frame <= frame; i++) {
        s = &steps[pad][i];
    }
    cut[pad] = s && s->cut;
    memset(&keys[pad], 0, sizeof(keys[pad]));
    if (!s || s->cut) {
        return 0;
    }
    keys[pad] = s->keys;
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

/* the keys of each button (SDL's scancodes): these, or --key's */
#define KEYS_MAX 4
#ifdef PORT_HAVE_SDL
static struct {
    uint16_t bit;
    int key[KEYS_MAX]; /* SDL_Scancode, 0: none */
    int set;           /* by --key */
} keymap[] = {
    { PAD_UP, { SDL_SCANCODE_UP }, 0 },
    { PAD_DOWN, { SDL_SCANCODE_DOWN }, 0 },
    { PAD_LEFT, { SDL_SCANCODE_LEFT }, 0 },
    { PAD_RIGHT, { SDL_SCANCODE_RIGHT }, 0 },
    { PAD_CROSS, { SDL_SCANCODE_X, SDL_SCANCODE_SPACE }, 0 },
    { PAD_CIRCLE, { SDL_SCANCODE_C }, 0 },
    { PAD_SQUARE, { SDL_SCANCODE_Z }, 0 },
    { PAD_TRIANGLE, { SDL_SCANCODE_S }, 0 },
    { PAD_L1, { SDL_SCANCODE_Q }, 0 },
    { PAD_R1, { SDL_SCANCODE_W }, 0 },
    { PAD_L2, { SDL_SCANCODE_A }, 0 },
    { PAD_R2, { SDL_SCANCODE_D }, 0 },
    { PAD_START, { SDL_SCANCODE_RETURN }, 0 },
    { PAD_SELECT, { SDL_SCANCODE_RSHIFT, SDL_SCANCODE_BACKSPACE }, 0 },
};
#endif

#ifdef PORT_HAVE_SDL
/* the keys of each action (--controls keys): scancodes, the places on the
   keyboard, or these */
enum {
    MOUSE_BUTTON = 1000, /* + SDL's number of it */
    WHEEL_UP = 1100,
    WHEEL_DOWN
};
static struct {
    int key[KEYS_MAX];
    int set; /* by --key */
} binds[ACTIONS_SET] = {
    { { SDL_SCANCODE_W, SDL_SCANCODE_UP }, 0 },
    { { SDL_SCANCODE_S, SDL_SCANCODE_DOWN }, 0 },
    { { SDL_SCANCODE_A }, 0 },
    { { SDL_SCANCODE_D }, 0 },
    { { SDL_SCANCODE_LEFT }, 0 },
    { { SDL_SCANCODE_RIGHT }, 0 },
    { { SDL_SCANCODE_SPACE }, 0 },
#ifdef PORT_WEB /* (Ctrl+W closes the page) */
    { { SDL_SCANCODE_C }, 0 },
#else
    { { SDL_SCANCODE_C, SDL_SCANCODE_LCTRL }, 0 },
#endif
    { { SDL_SCANCODE_LSHIFT }, 0 },
    { { MOUSE_BUTTON + SDL_BUTTON_LEFT, SDL_SCANCODE_1 }, 0 },
    { { MOUSE_BUTTON + SDL_BUTTON_RIGHT, SDL_SCANCODE_2 }, 0 },
    { { MOUSE_BUTTON + SDL_BUTTON_MIDDLE, SDL_SCANCODE_3 }, 0 },
    { { SDL_SCANCODE_Q, SDL_SCANCODE_TAB, WHEEL_UP, WHEEL_DOWN }, 0 },
    { { SDL_SCANCODE_F }, 0 },
    { { SDL_SCANCODE_V }, 0 },
    { { SDL_SCANCODE_M }, 0 },
    { { SDL_SCANCODE_P, SDL_SCANCODE_ESCAPE }, 0 },
    { { SDL_SCANCODE_E }, 0 },
};

static const struct {
    const char *name;
    int key;
} mouse_names[] = {
    { "Mouse Left", MOUSE_BUTTON + SDL_BUTTON_LEFT },     { "Mouse Right", MOUSE_BUTTON + SDL_BUTTON_RIGHT },
    { "Mouse Middle", MOUSE_BUTTON + SDL_BUTTON_MIDDLE }, { "Mouse 4", MOUSE_BUTTON + SDL_BUTTON_X1 },
    { "Mouse 5", MOUSE_BUTTON + SDL_BUTTON_X2 },          { "Wheel Up", WHEEL_UP },
    { "Wheel Down", WHEEL_DOWN },
};

static int key_from_name(const char *name) {
    size_t i;

    for (i = 0; i < sizeof(mouse_names) / sizeof(mouse_names[0]); i++) {
        if (SDL_strcasecmp(name, mouse_names[i].name) == 0) {
            return mouse_names[i].key;
        }
    }
    return (int) SDL_GetScancodeFromName(name);
}

static void bind(int key[KEYS_MAX], int *set, int to) {
    int n = 0;

    if (!*set) {
        memset(key, 0, sizeof(*key) * KEYS_MAX);
        *set = 1;
    }
    while (n < KEYS_MAX && key[n]) {
        n++;
    }
    if (to && n < KEYS_MAX) {
        key[n] = to;
    }
}

/* a key that --key gave to an action isn't any longer what another one has it
   for by default (JUMP=E and the action's E together would be a crouch) */
static void unbind_defaults(int key) {
    int a, n, to;

    for (a = 0; key && a < ACTIONS_SET; a++) {
        if (binds[a].set) {
            continue;
        }
        for (n = to = 0; n < KEYS_MAX; n++) {
            if (binds[a].key[n] != key) {
                binds[a].key[to++] = binds[a].key[n];
            }
        }
        while (to < KEYS_MAX) {
            binds[a].key[to++] = 0;
        }
    }
}
#endif

static int pad_keys_set; /* --key gave a button of the pad a key */

/* --key ACTION=KEY (JUMP=Space, GUN=Mouse Left: SDL's key names, which are the
   US keyboard's for the place; none: no key), or a pad's BUTTON=KEY for
   --controls pad: the first for one replaces its keys, the next ones add */
void host_input_key(const char *spec) {
    const char *eq = strchr(spec, '=');
    size_t len = eq ? (size_t) (eq - spec) : 0;
    size_t k, a;

    for (k = 0; eq && k < sizeof(button_names) / sizeof(button_names[0]); k++) {
        if (strlen(button_names[k].name) == len && strncmp(spec, button_names[k].name, len) == 0) {
            break;
        }
    }
    for (a = 0; eq && a < ACTIONS_SET; a++) {
        if (strlen(action_names[a].name) == len && strncmp(spec, action_names[a].name, len) == 0) {
            break;
        }
    }
    if (!eq || (a == ACTIONS_SET && k == sizeof(button_names) / sizeof(button_names[0]))) {
        port_fatal("--key %s: ACTION=KEY, ACTION one of FORWARD BACKWARD STRAFE_LEFT STRAFE_RIGHT TURN_LEFT "
                   "TURN_RIGHT JUMP CROUCH WALK GUN HEAVY SPECIAL TARGET TRANSFORM CAMERA MAP PAUSE ACTION; or a pad's "
                   "BUTTON=KEY (--controls pad), BUTTON one of CROSS CIRCLE SQUARE TRIANGLE START SELECT UP DOWN "
                   "LEFT RIGHT L1 R1 L2 R2\n", spec);
    }
#ifdef PORT_HAVE_SDL
    {
        int none = strcmp(eq + 1, "none") == 0;
        int key = none ? 0 : key_from_name(eq + 1);
        size_t j;

        if (!none && (key == SDL_SCANCODE_UNKNOWN || (a == ACTIONS_SET && key >= MOUSE_BUTTON))) {
            port_fatal("--key %s: no key \"%s\" (SDL's names: X, Space, Return, Left Shift, Keypad 8...; an action's "
                       "also Mouse Left, Mouse Right, Mouse Middle, Mouse 4, Mouse 5, Wheel Up, Wheel Down)\n", spec,
                       eq + 1);
        }
        if (a < ACTIONS_SET) {
            bind(binds[a].key, &binds[a].set, key);
            unbind_defaults(key);
            return;
        }
        pad_keys_set = 1;
        for (j = 0; keymap[j].bit != button_names[k].bit; j++) {
        }
        bind(keymap[j].key, &keymap[j].set, key);
    }
#else
    pad_keys_set |= a == ACTIONS_SET;
#endif
}

int host_input_keys(void) {
    /* (who has set the pad's keys before there was anything else keeps them) */
    return host_input_scheme == HOST_CONTROLS_KEYS || (host_input_scheme == HOST_CONTROLS_AUTO && !pad_keys_set);
}

#ifdef PORT_HAVE_SDL
/* the name of a key of `binds`: SDL's for its place, or (own) what this
   keyboard's layout has there */
static const char *key_name(int key, int own) {
    const char *name = "";
    size_t i;

    for (i = 0; i < sizeof(mouse_names) / sizeof(mouse_names[0]); i++) {
        if (mouse_names[i].key == key) {
            return mouse_names[i].name;
        }
    }
    if (own) {
        name = SDL_GetKeyName(SDL_GetKeyFromScancode((SDL_Scancode) key));
    }
    return *name ? name : SDL_GetScancodeName((SDL_Scancode) key);
}
#endif

int port_key_name(int player, uint32_t action, int n, char us[PORT_KEY_NAME], char own[PORT_KEY_NAME]) {
#ifdef PORT_HAVE_SDL
    int a;

    if (host_input_player >= 0 && player != host_input_player) {
        return -1;
    }
    for (a = 0; a < ACTIONS_SET && action_names[a].bit != action; a++) {
    }
    if (a == ACTIONS_SET || n < 0 || n >= KEYS_MAX || !binds[a].key[n]) {
        return 0;
    }
    SDL_strlcpy(us, key_name(binds[a].key[n], 0), PORT_KEY_NAME);
    SDL_utf8strlcpy(own, key_name(binds[a].key[n], 1), PORT_KEY_NAME);
#ifdef PORT_WEB
    host_web_key_name(us, own, PORT_KEY_NAME); /* (SDL has a US keyboard's there) */
#endif
    return 1;
#else
    (void) player, (void) action, (void) n, (void) us, (void) own;
    return -1;
#endif
}

/* --list-keys: what each action is on, by the names of this keyboard's layout */
void host_input_list(void) {
#ifdef PORT_HAVE_SDL
    size_t a;
    int n;

    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) { /* (which knows the layout) */
        fprintf(stderr, "no window can be opened here: the names are a US keyboard's\n");
    }
    for (a = 0; a < ACTIONS_SET; a++) {
        printf("%-13s", action_names[a].name);
        for (n = 0; n < KEYS_MAX && binds[a].key[n]; n++) {
            printf("%s%s", n ? ", " : "", key_name(binds[a].key[n], 1));
        }
        printf("\n");
    }
    SDL_Quit();
#endif
}

#ifdef PORT_HAVE_SDL
/* ---- the keyboard and the mouse as they are used ---- */

#define HOLD 2 /* the vertical blanks a press lasts at least, and the pause between two of the wheel's steps */

static SDL_Window *window; /* the one the events come from */
static int player_has = -1; /* the player of the keyboard has it in hand; 0: a controller; -1: nothing was used yet */
static uint8_t tapped[SDL_NUM_SCANCODES]; /* a key pressed: so many blanks more, if it is let go at once */
static uint8_t clicked[8];
static uint8_t clicking[8];
static int wheel[2]; /* steps not told yet, up and down */
static int wheel_at;  /* where in one it is, 0 to 2 * HOLD */
static int wheel_way;
static double motion[2]; /* the mouse's, not told yet */
static char letters[16]; /* typed, not told yet */
static int nletters;
static int typed_last;
static int captured;
static int capture_lost; /* until a click, or a menu */
static int swallow; /* the click that captured the mouse, while it is held */
static int press_pause; /* blanks */
static int pointer; /* it points in the menus: shown in the full screen too */

static int has_focus(void) {
    return window == NULL || (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) != 0;
}

static int keys_player(void) {
    return host_input_keyboard == 2 && host_input_player < 0;
}

static int looking(int *split) {
    int of = host_input_player >= 0 ? host_input_player : keys_player();

    *split = 0;
    return host_input_controls == NULL || host_input_controls->look(of, split);
}

/* The mouse is the game's: it is hidden, and its motion is all there is. */
static void capture(int on) {
    if (on == captured) {
        return;
    }
    captured = on;
    motion[0] = motion[1] = 0;
    if (on) { /* (letters are typed in the menus only) */
        SDL_StopTextInput();
    } else {
        SDL_StartTextInput();
    }
#ifdef PORT_WEB
    host_web_capture(on);
#else
    SDL_SetRelativeMouseMode(on ? SDL_TRUE : SDL_FALSE);
#endif
}

void host_input_capture_lost(int pause) {
    int split;

    if (captured && looking(&split)) {
        capture_lost = 1;
        press_pause = pause ? HOLD : 0;
    }
#ifdef PORT_WEB
    captured = 0; /* (the browser has let it go) */
#else
    capture(0);
#endif
}

/* (a capital letter's or a digit's place on the keyboard, or its text) */
static void typed(const char *text) {
    for (; *text; text++) {
        unsigned char c = (unsigned char) *text;

        if (c >= 'a' && c <= 'z') {
            c = (unsigned char) (c - 32);
        }
        if (c >= ' ' && c < 0x7F && c != '#' && nletters < (int) sizeof(letters)) {
            letters[nletters++] = (char) c;
        }
    }
}

static void keys_event(const SDL_Event *ev) {
    int split;

    switch (ev->type) {
    case SDL_KEYDOWN:
        window = SDL_GetWindowFromID(ev->key.windowID);
        if (!ev->key.repeat && ev->key.keysym.scancode < SDL_NUM_SCANCODES) {
            tapped[ev->key.keysym.scancode] = HOLD;
        }
        if (ev->key.keysym.scancode == SDL_SCANCODE_BACKSPACE && nletters < (int) sizeof(letters)) {
            letters[nletters++] = KEYS_ERASE;
        }
        player_has = 1;
        break;
    case SDL_TEXTINPUT:
        typed(ev->text.text);
        break;
    case SDL_MOUSEBUTTONDOWN:
        if (ev->button.which == SDL_TOUCH_MOUSEID || ev->button.button >= sizeof(clicked)) {
            break;
        }
        window = SDL_GetWindowFromID(ev->button.windowID);
        if (capture_lost && looking(&split)) {
            capture_lost = 0;
            swallow = ev->button.button;
            break;
        }
#ifdef PORT_WEB
        if (host_web_capture_again()) { /* (the browser wants a click for it) */
            swallow = ev->button.button;
            break;
        }
#endif
        clicking[ev->button.button] = 1;
        clicked[ev->button.button] = HOLD;
        player_has = 1;
        break;
    case SDL_MOUSEBUTTONUP:
        if (ev->button.button < sizeof(clicking)) {
            clicking[ev->button.button] = 0;
        }
        if (swallow == ev->button.button) {
            swallow = 0;
        }
        break;
    case SDL_MOUSEWHEEL:
        if (ev->wheel.y != 0 && ev->wheel.which != SDL_TOUCH_MOUSEID) {
            int down = (ev->wheel.y < 0) ^ (ev->wheel.direction == SDL_MOUSEWHEEL_FLIPPED);

            wheel[down] += wheel[down] < 4;
            wheel[!down] = 0;
            player_has = 1;
        }
        break;
    case SDL_MOUSEMOTION:
        if (ev->motion.which == SDL_TOUCH_MOUSEID) {
            break;
        }
        window = SDL_GetWindowFromID(ev->motion.windowID);
        if (!captured) {
            if ((ev->motion.xrel || ev->motion.yrel) && nsteps[keys_player()] == 0) {
                player_has = player_has < 0 ? 1 : player_has;
            }
        }
#ifndef PORT_WEB
        else {
            host_input_motion(ev->motion.xrel, ev->motion.yrel);
        }
#endif
        break;
    case SDL_WINDOWEVENT:
        if (ev->window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            /* (a match online goes on: it isn't this player's alone) */
            host_input_capture_lost(host_input_player < 0);
            memset(clicking, 0, sizeof(clicking));
            memset(tapped, 0, sizeof(tapped));
        }
        break;
    }
}

void host_input_motion(double x, double y) {
    motion[0] += x;
    motion[1] += y;
    if (x > 2 || x < -2 || y > 2 || y < -2) {
        player_has = 1;
    }
}

static int is_down(int key, const uint8_t *state) {
    if (key >= WHEEL_UP) {
        return wheel_at > HOLD && wheel_way == key - WHEEL_UP;
    }
    if (key >= MOUSE_BUTTON) {
        key -= MOUSE_BUTTON;
        return key < (int) sizeof(clicked) && key != swallow && (clicking[key] || clicked[key]);
    }
    return state[key] || tapped[key];
}

static int16_t whole(double *v) {
    double t = *v < -32000 ? -32000 : *v > 32000 ? 32000 : *v;
    int n = (int) t; /* (towards 0: the rest is for the next) */

    *v -= n;
    return (int16_t) n;
}

/* the keyboard and the mouse, as the player's keys */
static void keys_poll(PortKeys *k, const uint8_t *state, int had) {
    static const struct {
        int key;
        uint32_t bit;
    } menu[] = {
        { SDL_SCANCODE_UP, KEYS_UP },         { SDL_SCANCODE_DOWN, KEYS_DOWN },
        { SDL_SCANCODE_LEFT, KEYS_LEFT },     { SDL_SCANCODE_RIGHT, KEYS_RIGHT },
        { SDL_SCANCODE_RETURN, KEYS_ENTER },  { SDL_SCANCODE_KP_ENTER, KEYS_ENTER },
        { SDL_SCANCODE_ESCAPE, KEYS_BACK },   { MOUSE_BUTTON + SDL_BUTTON_LEFT, KEYS_CLICK },
        { WHEEL_UP, KEYS_UP },                { WHEEL_DOWN, KEYS_DOWN },
    };
    double unit = 10.0 * host_mouse_speed / 100; /* 1/16ths of a 4096th of a turn: 0.055 degrees at 100 */
    double d[2];
    int split, look = looking(&split);
    int focus = has_focus();
    size_t i;
    int n;

    if (!look) {
        capture_lost = 0;
    }
    capture(look && focus && had && !capture_lost);
    if (pointer != (had && !look)) {
        pointer = had && !look;
        SDL_ShowCursor(host_fullscreen && !pointer ? SDL_DISABLE : SDL_ENABLE);
    }
    if (wheel_at > 0) {
        wheel_at--;
    } else {
        for (n = 0; n < 2; n++) {
            if (wheel[n] > 0) {
                wheel[n]--;
                wheel_way = n;
                wheel_at = 2 * HOLD;
                break;
            }
        }
    }
    memset(k, 0, sizeof(*k));
    k->mode = look ? KEYS_LOOK : KEYS_POINT;
    if (focus) {
        for (i = 0; i < ACTIONS_SET; i++) {
            for (n = 0; n < KEYS_MAX && binds[i].key[n]; n++) {
                if (is_down(binds[i].key[n], state)) {
                    k->held |= action_names[i].bit;
                }
            }
        }
        for (i = 0; i < sizeof(menu) / sizeof(menu[0]); i++) {
            if (menu[i].key == SDL_SCANCODE_RETURN && (SDL_GetModState() & KMOD_ALT)) {
                continue; /* (the full screen: video.c) */
            }
            if (is_down(menu[i].key, state)) {
                k->held |= menu[i].bit;
            }
        }
    }
    if (press_pause > 0) {
        press_pause--;
        k->held = KEYS_PAUSE;
    }
    for (i = 0; i < SDL_NUM_SCANCODES; i++) {
        tapped[i] -= tapped[i] > 0;
    }
    for (i = 0; i < sizeof(clicked); i++) {
        clicked[i] -= clicked[i] > 0;
    }
    if (look) {
        d[0] = motion[0] * unit;
        d[1] = (host_mouse_invert ? -motion[1] : motion[1]) * unit;
        k->x = whole(&d[0]);
        k->y = whole(&d[1]);
        motion[0] = d[0] / unit;
        motion[1] = (host_mouse_invert ? -d[1] : d[1]) / unit;
        nletters = 0;
    } else {
        int x = 0, y = 0, px, py;

        motion[0] = motion[1] = 0;
        if (window != NULL && SDL_GetMouseFocus() == window) {
            SDL_GetMouseState(&x, &y);
            host_video_point(x, y, &px, &py);
        } else {
            px = py = -1000;
        }
        if (split) { /* (the middle of the player's own half is at 160) */
            px += keys_player() ? -80 : 80;
        }
        k->x = (int16_t) px;
        k->y = (int16_t) py;
        /* (one letter a blank, and a blank between two) */
        if (typed_last) {
            typed_last = 0;
        } else if (nletters > 0) {
            k->text = (uint8_t) letters[0];
            memmove(letters, letters + 1, (size_t) --nletters);
            typed_last = 1;
        }
    }
}
#endif

void host_input_event(const void *sdl_event) {
#ifdef PORT_HAVE_SDL
    const SDL_Event *ev = sdl_event;
    int i;

    if (host_input_keys()) {
        keys_event(ev);
    }
    if (ev->type == SDL_CONTROLLERDEVICEADDED) {
        for (i = 0; i < 2; i++) {
            if (!pads[i]) {
                pads[i] = SDL_GameControllerOpen(ev->cdevice.which);
                shaking[i] = 0;
                if (pads[i]) {
                    port_log("pad %d: %s\n", i + 1, SDL_GameControllerName(pads[i]));
                    lost = i == 0 ? 0 : lost;
                }
                break;
            }
        }
    } else if (ev->type == SDL_CONTROLLERDEVICEREMOVED) {
        for (i = 0; i < 2; i++) {
            if (pads[i] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pads[i])) == ev->cdevice.which) {
                SDL_GameControllerClose(pads[i]);
                pads[i] = NULL;
                port_log("pad %d: its controller is gone\n", i + 1);
                lost = i == 0 ? 1 : lost;
            }
        }
    }
#else
    (void) sdl_event;
#endif
}

uint16_t host_input_script_at(uint32_t frame) {
    return nsteps[0] ? script_buttons(0, frame) : 0;
}

/* --record-input FILE: what the pads gave, in --input's format, so that a
   run in the window can be played again */
static FILE *record;

static void record_close(void) {
    fclose(record);
}

void host_input_record(const char *path) {
    static int closing;

    if (record) {
        fclose(record);
    }
    record = fopen(path, "w");
    if (!record) {
        port_fatal("can't write %s\n", path);
    }
    if (!closing) {
        atexit(record_close);
        closing = 1;
    }
}

static void record_keys(const char *pad, const PortKeys *k) {
    size_t a;

    if (k->mode == KEYS_LOOK && k->x == 0 && k->y == 0) {
        fprintf(record, " %sKEYS", pad);
    } else {
        fprintf(record, " %s%s=%d,%d", pad, k->mode == KEYS_LOOK ? "LOOK" : "POINT", k->x, k->y);
    }
    for (a = 0; a < ACTIONS; a++) {
        if (k->held & action_names[a].bit) {
            fprintf(record, " %sk:%s", pad, action_names[a].name);
        }
    }
    if (k->text == KEYS_ERASE) {
        fprintf(record, " %sTEXT=ERASE", pad);
    } else if (k->text == ' ') {
        fprintf(record, " %sTEXT=SPACE", pad);
    } else if (k->text) {
        fprintf(record, " %sTEXT=%c", pad, k->text);
    }
}

static void record_frame(void) {
    static uint16_t was[2];
    static uint8_t was_axes[2][4];
    static int was_analog[2], was_there = -1;
    static PortKeys was_keys[2];
    static const char *const stick[4] = { "RX", "RY", "LX", "LY" };
    /* (a pad that isn't there is written down where the script can have it so) */
    int second = port_pad_present(1) || host_input_match || nsteps[1];
    int now_there = second | !port_pad_present(0) << 1 | !port_pad_present(1) << 2;
    int i, a;
    size_t k;

    if (now_there == was_there && memcmp(was, down, sizeof(was)) == 0 && memcmp(was_axes, axes, sizeof(axes)) == 0 &&
        memcmp(was_analog, analog, sizeof(analog)) == 0 && memcmp(was_keys, keys, sizeof(keys)) == 0) {
        return;
    }
    was_there = now_there;
    memcpy(was, down, sizeof(was));
    memcpy(was_axes, axes, sizeof(axes));
    memcpy(was_analog, analog, sizeof(analog));
    memcpy(was_keys, keys, sizeof(keys));
    fprintf(record, "%u", port_vblanks + 1);
    for (i = 0; i < 1 + second; i++) {
        const char *pad = i ? "2:" : "";

        if (!port_pad_present(i)) {
            fprintf(record, " %sUNPLUGGED", pad);
            continue;
        }
        if (keys[i].mode != KEYS_NONE) {
            record_keys(pad, &keys[i]);
            continue;
        }
        if (!down[i] && !analog[i]) {
            fprintf(record, i ? " 2:-" : " -");
        }
        for (k = 0; k < sizeof(button_names) / sizeof(button_names[0]); k++) {
            if (down[i] & button_names[k].bit) {
                fprintf(record, " %s%s", pad, button_names[k].name);
            }
        }
        for (a = 0; analog[i] && a < 4; a++) {
            fprintf(record, " %s%s=%d", pad, stick[a], axes[i][a]);
        }
    }
    fputc('\n', record);
}

static void poll_pads(void);

int host_input_player = -1;
void (*host_input_match)(uint16_t down[2], uint8_t axes[2][4], int analog[2], int there[2], PortKeys keys[2]);
uint16_t (*host_input_bot)(uint16_t buttons);

void host_input_poll(void) {
    poll_pads();
    if (host_input_bot) {
        down[0] = host_input_bot(down[0]);
    }
    if (host_input_match) {
        there[0] = !cut[0];
        there[1] = 0;
#ifdef PORT_HAVE_SDL
        there[0] = there[0] && !lost;
#endif
        host_input_match(down, axes, analog, there, keys);
    }
    if (host_input_controls) {
        host_input_controls->vblank(keys);
    }
    if (record) {
        record_frame();
    }
}

static void poll_pads(void) {
#ifdef PORT_HAVE_SDL
    static const SDL_GameControllerAxis stick[4] = { SDL_CONTROLLER_AXIS_RIGHTX, SDL_CONTROLLER_AXIS_RIGHTY,
                                                     SDL_CONTROLLER_AXIS_LEFTX, SDL_CONTROLLER_AXIS_LEFTY };
    const uint8_t *k;
    size_t j;
    int i, n;
#endif

    analog[0] = analog[1] = 0;
    memset(axes, 0x80, sizeof(axes));
    memset(keys, 0, sizeof(keys));
    down[0] = nsteps[0] ? script_buttons(0, port_vblanks + 1) : 0;
    down[1] = nsteps[1] ? script_buttons(1, port_vblanks + 1) : 0;
    if (host_input_player == 1) { /* (its own controls are pad 1's here) */
        down[0] = down[1];
        analog[0] = analog[1];
        memcpy(axes[0], axes[1], 4);
        cut[0] = cut[1];
        keys[0] = keys[1];
        memset(&keys[1], 0, sizeof(keys[1]));
    }
#ifdef PORT_HAVE_SDL
    if (host_headless) {
        return;
    }
    k = SDL_GetKeyboardState(NULL);
    for (j = 0; !host_input_keys() && j < sizeof(keymap) / sizeof(keymap[0]); j++) {
        for (n = 0; n < KEYS_MAX && keymap[j].key[n]; n++) {
            if (k[keymap[j].key[n]]) {
                down[host_input_keyboard == 2 && host_input_player < 0] |= keymap[j].bit;
                lost = 0;
            }
        }
    }
#ifdef PORT_WEB
    down[0] |= host_web_touch_buttons(0);
    down[1] |= host_web_touch_buttons(1);
    lost = lost && host_web_touch_buttons(0) == 0;
    i = keys_player();
    if (host_web_touch_buttons(i) != 0) {
        player_has = 0;
    }
#endif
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
        analog[i] = !host_input_digital;
        for (n = 0; n < 4; n++) {
            axes[i][n] = (uint8_t) ((SDL_GameControllerGetAxis(c, stick[n]) + 32768) >> 8);
        }
        down[i] |= p;
        if (i == keys_player()) {
            for (n = 0; n < 4; n++) {
                p |= analog[i] && (axes[i][n] < 0x40 || axes[i][n] >= 0xC0);
            }
            player_has = p ? 0 : player_has;
        }
    }
    /* the keyboard and the mouse, if that player used them last (nothing
       yet: if there is nothing else) */
    i = keys_player();
    if (host_input_keys()) {
        PortKeys now;
        int had = player_has;

        if (had < 0) {
            had = pads[i] == NULL && nsteps[i] == 0 && !host_input_bot;
#ifdef PORT_WEB
            had = had && !host_web_touch_shown();
#endif
        }
        keys_poll(&now, k, had);
        if (had) {
            keys[i] = now;
            down[i] = 0;
            analog[i] = 0;
            memset(axes[i], 0x80, 4);
            lost = i == 0 ? 0 : lost;
        }
    }
#endif
}

uint16_t port_pad_buttons(int port) {
    port &= 1;
    if (keys[port].mode != KEYS_NONE && host_input_controls) {
        return (uint16_t) ~host_input_controls->pad(port);
    }
    return (uint16_t) ~down[port];
}

int port_pad_present(int port) {
    port &= 1;
    if (host_input_match) {
        return there[port];
    }
    if (port == 0 || nsteps[1]) {
        return !cut[port];
    }
#ifdef PORT_WEB
    if (!host_headless && host_web_touch_pad2()) {
        return 1;
    }
#endif
#ifdef PORT_HAVE_SDL
    return !host_headless && (pads[1] != NULL || host_input_keyboard == 2);
#else
    return 0;
#endif
}

int port_pad_analog(int port, uint8_t sticks[4]) {
    port &= 1;
    memcpy(sticks, axes[port], 4);
    return analog[port] ? 0x73 : 0;
}

/* a DualShock's motors as the game last set them: the fast one on or off,
   the slow one's strength.  SDL stops a controller by itself after the
   time given, so a motor that goes on is asked for again. */
void port_pad_motors(int port, int fast, int slow) {
#ifdef PORT_HAVE_SDL
    uint32_t want = (uint32_t) (fast != 0) << 8 | (uint32_t) (slow & 0xFF);

    port &= 1;
    if (host_view != 0 && port != host_view - 1) { /* (the other player's hands are elsewhere) */
        return;
    }
    if (host_input_player >= 0) {
        if (port != host_input_player) {
            return;
        }
        port = 0;
    }
    if (host_headless || host_no_rumble || !pads[port] ||
        (want == shaking[port] && (want == 0 || port_vblanks - shaken_at[port] < 20))) {
        return;
    }
    shaking[port] = want;
    shaken_at[port] = port_vblanks;
#ifdef PORT_WEB
    host_web_rumble(port, (slow & 0xFF) / 255.0, fast != 0);
#else
    SDL_GameControllerRumble(pads[port], (uint16_t) ((slow & 0xFF) * 257), fast ? 0xFFFF : 0, want ? 1000 : 0);
#endif
#endif
}
