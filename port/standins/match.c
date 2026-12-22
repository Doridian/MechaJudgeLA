/* MechaJudgeLA: port/include/port_match.h's (docs/NETPLAY.md, "The rules"). */
#include "common.h"
#include "game/object.h"
#include "game/player.h"
#include "14FA8.h"
#include "356F8.h"
#include "4214.h"
#include "EB18.h"
#include "port_match.h"

#define PLAYING 4 /* (14FA8's states) */
#define ENDED 5
#define SCORES 13
#define AGAIN 14

/* The game's own volume at its start (356F8's func_80044EF8): all three */
#define GAMES 0x40

extern s32 D_8009F9C4; /* 14FA8's: the front end is run (or, in a mission, a movie shown) */

s32 port_match;
s32 port_match_menu = -1;

static s32 own[2][PORT_VOLUMES];
static struct {
    s32 frame; /* the last in which the players were asked */
    s32 yes;
} ask;
static s32 quits;
static s32 quitter;

void port_match_begin(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        own[i][PORT_SOUNDS] = own[i][PORT_MUSIC] = own[i][PORT_VOICES] = GAMES;
        own[i][PORT_STEREO] = 1;
    }
    port_match = 1;
}

s32 port_match_guest(void) {
    s32 of = port_menu_of();

    if (of >= 0 || D_8009F9C4 != 0) {
        return of >= 2;
    }
    return D_8009FA0C == 2 && D_8009FA84 <= 0;
}

s32 port_match_where(void) {
    if (port_menu_of() >= 0) {
        return 'm';
    }
    return D_8009F9C4 == 0 && D_8009FA00 == PLAYING && D_8009FA50 >= 1 ? 'p' : 0;
}

s32 port_match_stopped(void) {
    s32 i;
    s32 who = 0;

    if (D_8009F9C4 != 0 || D_8009FA00 != PLAYING || D_8009FA24 == 0) {
        return 0;
    }
    for (i = 0; i < 2 && i < D_8009FA0C; i++) {
        UnkStruct_800471C4 *p;

        if (D_8009FA58[i] == NULL) {
            continue;
        }
        p = D_8009FA58[i]->unkAC;
        /* (Precinct Assault: the map alone stops nobody) */
        if (p->unk310 != 0 && (D_8009FA94->unk5C == 0 || D_8009FA0C == 1 || p->unk312 >= 0)) {
            who |= 1 << i;
        }
    }
    return who;
}

void port_match_ask(UnkStruct_800471C4 *own0, UnkStruct_800471C4 *own1) {
    UnkStruct_800471C4 *p[2];
    s32 i;

    p[0] = own0;
    p[1] = own1;
    if (ask.frame == 0 || D_8009FA50 != ask.frame + 1) {
        ask.yes = 0;
    }
    ask.frame = D_8009FA50;
    for (i = 0; i < 2; i++) {
        if (p[i]->unk44.unk4 == 0) {
            port_match_quit(i);
            D_8009FA00 = ENDED;
            return;
        }
        if (p[i]->unk31C.unk4 == 0) {
            ask.yes |= 1 << i;
        }
    }
    if (ask.yes == 3) {
        D_8009FA00 = AGAIN;
    }
}

s32 port_match_again(void) {
    /* (its next frame may have begun) */
    return D_8009FA00 == SCORES && ask.frame != 0 && D_8009FA50 - ask.frame <= 1 ? ask.yes : 0;
}

void port_match_quit(s32 player) {
    quits++;
    quitter = player;
}

s32 port_match_quits(s32 *player) {
    *player = quitter;
    return quits;
}

s32 port_match_leave(s32 me) {
    if (port_match) {
        port_match = 0;
        port_match_menu = -1;
        func_800451F8(own[me][PORT_SOUNDS]);
        func_80045238(own[me][PORT_MUSIC]);
        func_80045294(own[me][PORT_VOICES]);
        func_800451B4(own[me][PORT_STEREO]);
    }
    if (port_menu_of() >= 0) {
        return 1;
    }
    if (D_8009F9C4 == 0 && D_8009FA50 >= 1 && (D_8009FA00 == PLAYING || D_8009FA00 == SCORES)) {
        D_8009FA00 = ENDED;
    }
    return 0;
}

s32 port_match_set(s32 which, s32 value) {
    if (!port_match || port_match_menu < 0) {
        return 0;
    }
    if (which == PORT_STEREO) {
        value = value != 0;
    } else {
        value = value < 0 ? 0 : value > 0x7F ? 0x7F : value;
    }
    own[port_match_menu][which] = value;
    return 1;
}

s32 port_match_get(s32 which, s32 game) {
    return port_match && port_match_menu >= 0 ? own[port_match_menu][which] : game;
}

s32 port_match_shared(s32 volume) {
    return port_match ? GAMES : volume;
}

void port_match_heard(s32 player, s32 which, s32 *volume, s32 *pan) {
    s32 v = *volume * own[player][which] / GAMES;

    *volume = v > 0x7F ? 0x7F : v;
    if (!own[player][PORT_STEREO]) {
        *pan = (*pan & ~0x7F) | 0x40;
    }
}
