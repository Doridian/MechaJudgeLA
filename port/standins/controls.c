/* MechaJudgeLA: a player with a keyboard and a mouse (docs/PORT.md, "Keyboard
   and mouse"; port/include/port_keys.h, port_controls.h).

   The pad's 14 buttons turn the walker at a rate; the mouse turns it by what
   it moved, and the view with it.  Everything else goes through the game's
   own action bits (41EA0's func_800576A8), so that speeds, jumps, weapons and
   what they may do when are the game's. */
#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "14FA8.h"
#include "3D084.h"
#include "41EA0.h"
#include "4214.h"
#include "5A31C.h"
#include "550BC.h"
#include "EB18.h"
#include "356F8.h"
#include "psyq/libgte.h"
#include "port_controls.h"
#include "port_match.h"

#define PLAYING 4 /* (14FA8's state) */

extern s32 D_8009F9C4; /* (14FA8's, as match.c has it) */

/* the action bits (func_800576A8) */
#define DO_FORWARD 0x40000000
#define DO_BACKWARD 0x80000000
#define DO_LEFT 0x10000000 /* turns */
#define DO_RIGHT 0x20000000
#define DO_STRAFE_LEFT 0x100000
#define DO_STRAFE_RIGHT 0x200000
#define DO_JUMP 0x8000000
#define DO_ACTION 0x2000000
#define DO_GUN 0x4000000
#define DO_HEAVY 0x400000
#define DO_SPECIAL 0x1000000
#define DO_TARGET 0x800000
#define DO_START 0x80000
#define DO_SELECT 0x40000
#define DO_USE 0x20000 /* none of the game's: KEYS_ACTION, for port_controls_use() */

/* the pad's, as port_pad_buttons() has them */
#define PAD_START (1 << 3)
#define PAD_UP (1 << 4)
#define PAD_RIGHT (1 << 5)
#define PAD_DOWN (1 << 6)
#define PAD_LEFT (1 << 7)
#define PAD_TRIANGLE (1 << 12)
#define PAD_CROSS (1 << 14)

#define KEYS_MOVES (KEYS_FORWARD | KEYS_BACKWARD | KEYS_STRAFE_LEFT | KEYS_STRAFE_RIGHT | KEYS_TURN_LEFT | \
                    KEYS_TURN_RIGHT | KEYS_WALK)

enum { PLAY = 1, MAP, MENU, RESULTS };

#define TYPED 8

typedef struct Controls {
    s32 on;
    s32 look; /* the last blank's: KEYS_LOOK */
    /* since the last frame began */
    s32 blanks;
    u32 skip; /* since a movie last looked: it does every few blanks */
    u32 held;
    s32 moved[2];
    u8 typed[TYPED];
    s32 letters;
    s32 at[2]; /* where it points */
    /* the frame's */
    u32 now;
    u32 pressed;
    u32 fresh; /* pressed as the last vertical blank's was new */
    s32 turn[2]; /* 1/16ths of the game's angles */
    s32 pointed[2];
    s32 repointed; /* it points somewhere else than in the last */
    u8 letter[TYPED];
    s32 letter_count;
    s32 letter_at;
    /* what the player does */
    s32 where; /* PLAY ... */
    u32 stale; /* held since it was somewhere else: until they are let go */
    s32 open; /* above 0: the menu is to open once the map has */
    s32 leave; /* the map is to close once the menu has */
    s32 part; /* 1/16ths of an angle not turned by yet */
    s32 view; /* the angles the view is to turn by */
    s32 stepping; /* above 0: a walker's steps as it turns */
    s32 stepped; /* which way */
    s32 tilt; /* the view's, 1/16ths, past its place's */
    s32 chosen; /* the unk8 of the target the player chose, or 0 */
    /* the menus' and the movies' pad (each vertical blank) */
    s32 pad_where;
    u32 pad_stale;
    u16 pad;
} Controls;

static Controls controls[2];
static UnkStruct_8009AD08 placed;
static u8 text_out[256];

/* ---- the input ---- */

s32 port_controls_on(s32 player) {
    return controls[player].on;
}

int port_controls_look(int player, int *split) {
    s32 where = port_match_where();

    if (split != NULL) {
        *split = where == 'p' && D_8009FA0C == 2;
    }
    if (where != 'p' || D_8009FA84 > 0 || D_8009FA58[player] == NULL) {
        return 0;
    }
    return D_8009FA58[player]->unkAC->unk310 == 0;
}

static u16 pad_of(Controls *c, u32 held) {
    s32 where = port_match_where();
    s32 player = c - controls;
    u16 pad = 0;

    if (D_8009FA84 > 0) { /* (a demonstration: any of them ends it) */
        where = 'd';
    }
    if (where != c->pad_where) {
        c->pad_where = where;
        c->pad_stale = held;
    }
    c->pad_stale &= held;
    held &= ~c->pad_stale;
    if (where == 'p') {
        return 0; /* (port_controls_buttons()) */
    }
    if (where == 'd') {
        return held != 0 ? PAD_START : 0;
    }
    if (!port_controls_typing(player)) {
        /* (the keys that walk and jump) */
        if (held & KEYS_FORWARD) pad |= PAD_UP;
        if (held & KEYS_BACKWARD) pad |= PAD_DOWN;
        if (held & (KEYS_STRAFE_LEFT | KEYS_TURN_LEFT)) pad |= PAD_LEFT;
        if (held & (KEYS_STRAFE_RIGHT | KEYS_TURN_RIGHT)) pad |= PAD_RIGHT;
        if (held & KEYS_JUMP) pad |= PAD_CROSS;
    }
    if (held & KEYS_UP) pad |= PAD_UP;
    if (held & KEYS_DOWN) pad |= PAD_DOWN;
    if (held & KEYS_LEFT) pad |= PAD_LEFT;
    if (held & KEYS_RIGHT) pad |= PAD_RIGHT;
    if (held & KEYS_ENTER) pad |= PAD_CROSS;
    if (where == 'm') {
        /* (a click: 67EB8's menu_keys(), which knows what is there) */
        if (held & KEYS_BACK) pad |= PAD_TRIANGLE;
    } else {
        if (held & KEYS_CLICK) pad |= PAD_CROSS;
        if (held & KEYS_BACK) pad |= PAD_START;
    }
    return pad;
}

void port_controls_vblank(const PortKeys keys[2]) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Controls *c = &controls[i];
        const PortKeys *k = &keys[i];
        u32 held = k->held & KEYS_ALL;

        if (k->mode == KEYS_NONE) {
            if (c->on) {
                static const Controls none;

                *c = none;
            }
            continue;
        }
        c->on = 1;
        c->look = k->mode == KEYS_LOOK;
        c->held |= held;
        c->blanks++;
        c->skip |= held;
        if (c->look) {
            c->moved[0] += k->x;
            c->moved[1] += k->y;
        } else {
            c->at[0] = k->x;
            c->at[1] = k->y;
        }
        if (k->text != 0 && c->letters < TYPED) {
            c->typed[c->letters++] = k->text;
        }
        c->pad = pad_of(c, held);
    }
}

uint16_t port_controls_pad(int player) {
    return controls[player].pad;
}

void port_controls_frame(s32 menu) {
    s32 i, j;

    if ((!controls[0].on && !controls[1].on) || menu != (port_menu_of() >= 0)) {
        return; /* (the frame's start is there in the menus too, beside their own) */
    }

    for (i = 0; i < 2; i++) {
        Controls *c = &controls[i];
        /* (what was pressed stays so for two frames: the third weapon
           fires as its button is held: func_80055E10) */
        u32 now = c->held | c->fresh;

        if (!c->on) {
            continue;
        }
        if (c->blanks == 0) { /* (the menus have several frames in one vertical blank: nothing new came) */
            c->pressed = 0;
            c->turn[0] = c->turn[1] = c->repointed = c->letter_count = c->letter_at = 0;
            continue;
        }
        c->blanks = 0;
        c->pressed = c->fresh = now & ~c->now;
        c->now = now;
        c->held = 0;
        c->repointed = 0;
        for (j = 0; j < 2; j++) {
            c->turn[j] = c->moved[j];
            c->moved[j] = 0;
            c->repointed |= c->pointed[j] != c->at[j];
            c->pointed[j] = c->at[j];
        }
        for (j = 0; j < c->letters; j++) {
            c->letter[j] = c->typed[j];
        }
        c->letter_count = c->letters;
        c->letter_at = c->letters = 0;
    }
}

void port_controls_loaded(void) {
    controls[0].where = controls[1].where = 0; /* (port_controls_buttons() sees a new place) */
}

u32 port_controls_skip(s32 player) {
    u32 held = controls[player].skip;

    controls[player].skip = 0;
    return (held & (KEYS_CLICK | KEYS_JUMP | KEYS_ENTER) ? 0x40000000 : 0) | (held & (KEYS_BACK | KEYS_PAUSE) ? 0x80000 : 0);
}

u32 port_controls_pressed(s32 player) {
    return controls[player].on ? controls[player].pressed : 0;
}

u32 port_controls_held(s32 player) {
    return controls[player].on ? controls[player].now : 0;
}

s32 port_controls_typed(s32 player) {
    Controls *c = &controls[player];

    return c->on && c->letter_at < c->letter_count ? c->letter[c->letter_at++] : 0;
}

s32 port_controls_pointer(s32 player, s32 *x, s32 *y, s32 *moved) {
    Controls *c = &controls[player];

    if (!c->on || c->look) {
        return 0;
    }
    *x = c->pointed[0];
    *y = c->pointed[1];
    *moved = c->repointed;
    return 1;
}

s32 port_controls_over(s32 player, s32 *y) {
    Controls *c = &controls[player];
    s32 moved = c->on && !c->look && c->pointed[1] != c->at[1];

    if (moved) {
        c->pointed[1] = c->at[1];
    }
    *y = c->at[1];
    return moved;
}

/* ---- the action buttons ---- */

/* one of two opposite ones, neither if both are held */
static u32 one_of(u32 held, u32 a, u32 b, u32 do_a, u32 do_b) {
    s32 is_a = (held & a) != 0;
    s32 is_b = (held & b) != 0;

    return is_a == is_b ? 0 : is_a ? do_a : do_b;
}

/* The pause menu's lines (14FA8's func_800260B8): six of them, 14 apart
   from y 83, in a box 110 wide in the middle of the view. */
#define LINES 6
#define LINE_VOLUMES 1 /* to 3 */
#define LINE_STEREO 4
#define LINE_QUIT 5

static u32 menu_mouse(Controls *c, UnkStruct_800471C4 *p, u32 now, u32 pressed) {
    s32 x = c->pointed[0] - 160;
    s32 y = c->pointed[1] - 80;
    s32 line = y / 14;
    s32 part, asked;

    if (c->look || x < -55 || x > 55 || y < 0 || line >= LINES) {
        return 0;
    }
    if (c->repointed || (pressed & KEYS_CLICK)) {
        if (p->unk312 != line) {
            p->unk312 = line;
            port_quit_answer(0);
            func_80046C84(0x3F, D_8009FA58[c - controls]);
        }
        asked = port_quit_asked(&part);
        if (line == LINE_QUIT && asked != 0) {
            port_quit_answer(x < part ? 1 : 2);
        }
    }
    if (p->unk312 != line) {
        return 0;
    }
    if (line >= LINE_VOLUMES && line <= LINE_STEREO) {
        return now & KEYS_CLICK ? (x < 0 ? DO_LEFT : DO_RIGHT) : 0;
    }
    return pressed & KEYS_CLICK ? KEYS_CLICK : 0;
}

s32 port_controls_buttons(u32 *buttons, s32 player) {
    Controls *c = &controls[player];
    UnkStruct_800471C4 *p;
    u32 now, pressed, out, close, accept, clicked;
    s32 where;

    if (!c->on || D_8009FA84 > 0 || D_8009FA58[player] == NULL) {
        return 0;
    }
    p = D_8009FA58[player]->unkAC;
    where = D_8009FA00 != PLAYING ? RESULTS : p->unk310 == 0 ? PLAY : p->unk312 < 0 ? MAP : MENU;
    if (where != c->where) {
        c->where = where;
        c->stale = where == PLAY ? c->now & ~KEYS_MOVES : c->now;
        if (where == PLAY || where == RESULTS) {
            c->leave = 0;
        }
    }
    c->stale &= c->now;
    now = c->now & ~c->stale;
    pressed = c->pressed & ~c->stale;
    out = 0;
    switch (where) {
    case RESULTS:
        if (pressed & KEYS_ENTER) out |= DO_START;
        if (pressed & (KEYS_BACK | KEYS_PAUSE)) out |= DO_SELECT;
        break;
    case PLAY:
        if (D_8009F9A0 != NULL) { /* (what is shown is left out: func_80055988) */
            if (pressed & (KEYS_ENTER | KEYS_JUMP | KEYS_BACK | KEYS_PAUSE | KEYS_CLICK)) out |= DO_START;
            break;
        }
        out |= one_of(now, KEYS_FORWARD, KEYS_BACKWARD, DO_FORWARD, DO_BACKWARD);
        out |= one_of(now, KEYS_STRAFE_LEFT, KEYS_STRAFE_RIGHT, DO_STRAFE_LEFT, DO_STRAFE_RIGHT);
        out |= one_of(now, KEYS_TURN_LEFT, KEYS_TURN_RIGHT, DO_LEFT, DO_RIGHT);
        if (now & KEYS_JUMP) out |= DO_JUMP;
        if (now & KEYS_WALK) out |= DO_ACTION;
        if (now & KEYS_ACTION) out |= DO_USE;
        if (now & KEYS_CROUCH) out |= DO_ACTION | DO_JUMP;
        if (now & KEYS_GUN) out |= DO_GUN;
        if (now & KEYS_HEAVY) out |= DO_HEAVY;
        if (now & KEYS_SPECIAL) out |= DO_SPECIAL;
        if (pressed & KEYS_TARGET) out = (out & ~DO_ACTION) | DO_TARGET;
        if (pressed & KEYS_TRANSFORM) out |= DO_TARGET | DO_ACTION;
        if (pressed & KEYS_CAMERA) out |= DO_SELECT;
        if (pressed & (KEYS_PAUSE | KEYS_BACK)) {
            out |= DO_START;
            c->open = 8;
        } else if (pressed & KEYS_MAP) {
            out |= DO_START;
            c->open = 0;
        } else if (c->open > 0) { /* (it wasn't stopped after all) */
            c->open--;
        }
        break;
    case MAP:
        if (c->open > 0) {
            c->open = 0;
            out |= DO_SELECT;
        } else if (c->leave || (pressed & (KEYS_PAUSE | KEYS_BACK | KEYS_MAP))) {
            c->leave = 0;
            out |= DO_START;
        } else {
            if (pressed & KEYS_ENTER) out |= DO_SELECT;
            out |= one_of(now, KEYS_FORWARD | KEYS_UP, KEYS_BACKWARD | KEYS_DOWN, DO_FORWARD, DO_BACKWARD);
            out |= one_of(now, KEYS_STRAFE_LEFT | KEYS_TURN_LEFT | KEYS_LEFT,
                          KEYS_STRAFE_RIGHT | KEYS_TURN_RIGHT | KEYS_RIGHT, DO_LEFT, DO_RIGHT);
            if (now & KEYS_JUMP) out |= DO_ACTION; /* (back to where the player is) */
        }
        break;
    case MENU:
        accept = D_8009FA98[player] & 2 ? DO_JUMP : DO_HEAVY; /* (14FA8's func_800247A8) */
        close = accept ^ (DO_JUMP | DO_HEAVY);
        out |= one_of(now, KEYS_FORWARD | KEYS_UP, KEYS_BACKWARD | KEYS_DOWN, DO_FORWARD, DO_BACKWARD);
        out |= one_of(now, KEYS_STRAFE_LEFT | KEYS_TURN_LEFT | KEYS_LEFT,
                      KEYS_STRAFE_RIGHT | KEYS_TURN_RIGHT | KEYS_RIGHT, DO_LEFT, DO_RIGHT);
        clicked = menu_mouse(c, p, now, pressed);
        out |= clicked & (DO_LEFT | DO_RIGHT);
        if ((pressed & (KEYS_ENTER | KEYS_JUMP)) || (clicked & KEYS_CLICK)) {
            out |= accept;
            c->leave = p->unk312 == 0; /* ("Continue") */
        } else if (pressed & (KEYS_PAUSE | KEYS_BACK | KEYS_MAP)) {
            out |= close;
            c->leave = 1;
        }
        break;
    }
    *buttons = out;
    return 1;
}

u32 port_controls_use(s32 player, u32 buttons) {
    if (!controls[player].on) {
        return buttons;
    }
    return buttons & DO_USE ? DO_ACTION : 0;
}

/* ---- the motion ---- */

/* how far the view may be tilted: 0, along the ground, to 1024, from above */
#define TILT_LEAST 240
#define TILT_MOST 930
#define BETWEEN(x, low, high) ((x) < (low) ? (low) : (x) > (high) ? (high) : (x))

void port_controls_turn(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *p = obj->unkAC;
    Controls *c = &controls[p->unkC1 & 1];
    s32 turn;

    if (!c->on || p->unk310 != 0 || p->unk31A > 0 || p->unkDE != 0 || D_8009F9A0 != NULL || D_8009FA00 != PLAYING) {
        return;
    }
    c->part += c->turn[0];
    turn = c->part >> 4;
    c->part &= 15;
    if (turn != 0) {
        obj->unkB0 = (obj->unkB0 + turn) & 0xFFF;
        func_8001846C(obj->unkB0, &obj->unkA0.unk0, &obj->unkA0.unk8);
        obj->unkA0.unk4 = 0;
        c->view += turn;
        if (turn >= 4 || turn <= -4) {
            c->stepping = 8;
            c->stepped = turn > 0 ? 15 : 14;
        }
    }
}

s32 port_controls_step(s32 player, s32 want) {
    Controls *c = &controls[player & 1];

    if (!c->on || c->stepping <= 0) {
        return want;
    }
    c->stepping--;
    return want == 0 ? c->stepped : want;
}

s32 port_controls_side(s32 player, s32 speed) {
    /* (0x6666 at 181/256, func_800537D0's diagonal, for its 0x2000) */
    return controls[player & 1].on ? speed * (0x6666 * 181 / 256) / 0x2000 : speed;
}

/* ---- the view ---- */

void port_controls_view(s32 player, s32 base, s32 fixed) {
    Controls *c = &controls[player & 1];
    s32 was;

    if (!c->on) {
        return;
    }
    if (!fixed) {
        D_8009F9E4->unk20 += c->view;
    }
    c->view = 0;
    if (c->where != PLAY || D_8009F9A0 != NULL) {
        return;
    }
    was = c->tilt >> 4;
    c->tilt += c->turn[1];
    c->tilt = BETWEEN(c->tilt, (TILT_LEAST - base) * 16, (TILT_MOST - base) * 16);
    D_8009F9E4->unk1C += (c->tilt >> 4) - was;
}

UnkStruct_8009AD08 *port_controls_place(s32 player, UnkStruct_8009AD08 *place) {
    Controls *c = &controls[player & 1];

    if (!c->on || c->tilt >> 4 == 0) {
        return place;
    }
    placed = *place;
    placed.unk2 = BETWEEN(place->unk2 + (c->tilt >> 4), TILT_LEAST, TILT_MOST);
    placed.unk4 = func_800564A8(placed.unk2); /* (as func_80057358 fills it in) */
    return &placed;
}

/* ---- what it aims at ---- */

/* the game's own (5A31C's func_8006C34C): how far, and how far to a side */
#define AIM_RANGE 0x18000
#define AIM_COS 0xF9EE

/* how far `other` is from straight ahead, in angles, and a little for how
   far away it is; -1: too far */
static s32 off_aim(UnkStruct_80047088 *obj, UnkStruct_8002AD58 *other) {
    s32 dist = func_8004E5F0(&obj->unk0, other, AIM_RANGE, AIM_COS);
    s32 off;

    if (dist < 0) {
        return -1;
    }
    off = ratan2(other->unk28.unk4.unk24.unk0 - obj->unk0.unk28.unk4.unk24.unk0,
                 other->unk28.unk4.unk24.unk8 - obj->unk0.unk28.unk4.unk24.unk8) - obj->unkB0;
    off = (off + 0x800) & 0xFFF;
    off = off < 0x800 ? 0x800 - off : off - 0x800;
    return off + dist / (AIM_RANGE / 64);
}

void port_controls_aim(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *p = obj->unkAC;
    Controls *c = &controls[p->unkC1 & 1];
    UnkStruct_8002AD58 *other;
    UnkStruct_8002AD58 *best = NULL;
    s32 least = 0x7FFFFFFF;
    s32 off, i;

    if (p->unk6C != NULL && c->chosen != 0 && c->chosen == p->unk68) {
        return; /* (until func_8006C3E0 lets it go) */
    }
    c->chosen = 0;
    p->unk70 = NULL;
    for (i = 0; i < D_800A8F90.unk0; i++) {
        /* (func_8006C224's conditions) */
        other = NEAR_ACTORS[i];
        if (other->unk18 == obj->unk0.unk18 || other->unk8 <= 0 || other == &obj->unk0 || (other->unk24 & 0x20005)) {
            continue;
        }
        off = off_aim(obj, other);
        if (off < 0) {
            continue;
        }
        if (other == p->unk6C) {
            off -= 32; /* (or two that are as near would take turns) */
        }
        if (off < least) {
            least = off;
            best = other;
        }
    }
    p->unk6C = best;
    p->unk68 = best != NULL ? best->unk8 : 0;
}

void port_controls_chose(UnkStruct_80047088 *obj) {
    UnkStruct_800471C4 *p = obj->unkAC;

    controls[p->unkC1 & 1].chosen = p->unk6C != NULL ? p->unk68 : 0;
}

s32 port_controls_sight(UnkStruct_80047088 *obj, UnkStruct_80044610 *at) {
    UnkStruct_80044610 from, to;

    if (!port_controls_on(obj->unkAC->unkC1 & 1) || D_8009F9A0 != NULL || D_8009FA84 > 0
        || obj->unkAC->unk318 > 0) {
        return 0;
    }
    func_80017668(&obj->unkDC->unk0.unk28, 0, &from);
    to.unk0 = from.unk0 + obj->unkA0.unk0 + obj->unkA0.unk0 / 2; /* (AIM_RANGE) */
    to.unk4 = from.unk4;
    to.unk8 = from.unk8 + obj->unkA0.unk8 + obj->unkA0.unk8 / 2;
    if (func_800684AC(&from, &to, at, 0, 1) == 0) {
        *at = to;
    }
    return 1;
}

/* ---- the texts ---- */

static s32 same_word(const u8 *text, const char *word) {
    s32 i;

    for (i = 0; word[i] != 0; i++) {
        if ((text[i] >= 'a' && text[i] <= 'z' ? text[i] - 32 : text[i]) != word[i]) {
            return 0;
        }
    }
    return i;
}

u8 *port_controls_text(s32 player, u8 *text, s32 what) {
    const char *start = what == PORT_TEXT_MAP ? "ESC" : "ENTER";
    const char *select = what == PORT_TEXT_MAP ? "ENTER" : "ESC";
    const char *put;
    s32 started = 0;
    s32 n = 0;
    s32 taken;

    if (text == NULL || D_8009FA84 > 0) {
        return text;
    }
    if (what == PORT_TEXT_RESULTS && D_8009FA0C == 2) {
        if (!controls[0].on && !controls[1].on) {
            return text;
        }
        if (!controls[0].on || !controls[1].on) {
            start = "START/ENTER";
            select = "SELECT/ESC";
        }
    } else if (!controls[player].on) {
        return text;
    }
    while (*text != 0 && n < (s32) sizeof(text_out) - 16) {
        put = NULL;
        taken = 1;
        if (what == PORT_TEXT_MENU && same_word(text, "START:") != 0) { /* (its own word: "Start: X") */
            for (; taken < 5; taken++) {
                text_out[n++] = *text++;
            }
            taken = 1;
        } else if ((taken = same_word(text, "START")) != 0 && !((text[5] | 32) >= 'a' && (text[5] | 32) <= 'z')) {
            /* (not German's "Starten: X") */
            put = start;
            started = 1;
        } else if ((taken = same_word(text, "SELECT:")) != 0) { /* (its own word: what a button does) */
            taken = 1;
        } else if (what != PORT_TEXT_MENU && (taken = same_word(text, "SELECT")) != 0) {
            put = select;
        } else {
            taken = 1;
            if (what == PORT_TEXT_MENU || what == PORT_TEXT_MAP) {
                /* (3803C's font has the pad's signs in these places) */
                if (*text == '*') put = started ? "ESC" : "ENTER"; /* ("START or X") */
                else if (*text == '~') put = "ESC";
                else if (*text == '#') put = "BACKSPACE";
            }
        }
        if (put != NULL) {
            while (*put != 0) {
                text_out[n++] = *put++;
            }
        } else {
            text_out[n++] = *text;
        }
        text += taken;
    }
    text_out[n] = 0;
    return text_out;
}
