/* MechaJudgeLA: the sound as one player of a game of two hears it (--view 1
   or 2; port/include/wide.h; docs/PORT.md, "Two players, two screens").

   356F8's func_800458E8 and func_800460D4 give a sound the volume it has
   for the nearer listener and a side made of both; the voices are taken and
   taken away by those volumes, and they are in the game's state, which both
   machines of a match online share.  So they stay, and here is, for each
   voice, how much of its volume this machine's player hears and from which
   side: applied to what is written to the SPU alone, which nothing of the
   game's reads.

   In a match online each player's own volumes too (port_match.h): the
   game's stay what they were. */
#include "common.h"
#include "356F8.h"
#include "A874.h"
#include "host.h"
#include "port_match.h"
#include "wide.h"

#define FAR 0x20000 /* (from here on nothing is heard: 356F8's VOLUME) */

typedef struct Ear {
    s32 own, all; /* its volume for this player, and the game's; all 0: heard as the game has it */
    s32 pan;
    s32 asked, asked_pan; /* what the game last asked of it */
} Ear;

static Ear ears[24];
static uint8_t kinds[24]; /* what each plays: PORT_SOUNDS... */

static s32 clamp(s32 v, s32 lo, s32 hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

void port_ear_none(s32 voice) {
    if (!port_spu_deaf) {
        ears[voice].all = 0;
        kinds[voice] = PORT_SOUNDS;
    }
}

void port_ear_kind(s32 voice, s32 kind) {
    kinds[voice] = (uint8_t) kind;
}

s32 port_movie_volume(s32 volume) {
    s32 pan = 0x40;

    if (port_match && host_input_player >= 0) {
        volume = port_match_shared(volume);
        port_match_heard(host_input_player, PORT_VOICES, &volume, &pan);
    }
    return volume;
}

void port_ear(s32 voice, s32 x, s32 z, s32 whose, const UnkStruct_800A1920 *at, s32 volume, s32 stereo) {
    Ear *e = &ears[voice];
    s32 me = host_view - 1, i, side[2], v[2];

    if (port_spu_deaf) {
        return;
    }
    e->all = 0; /* (called each frame: what kind it plays stays) */
    if (host_view == 0) {
        return;
    }
    if (x == 0 && z == 0) {
        e->all = 1;
        e->own = whose < 0 || whose == me;
        e->pan = 0x40;
        return;
    }
    for (i = 0; i < 2; i++) {
        s32 d[2];

        d[0] = x - at[i].unk0[0];
        d[1] = z - at[i].unk0[2];
        v[i] = clamp(volume - ((clamp(func_8001A074(d), 0, FAR) * volume) >> 17), 0, volume);
        if (i == me) {
            side[0] = d[0];
            side[1] = d[1];
        }
    }
    e->own = v[me];
    e->all = v[0] > v[1] ? v[0] : v[1];
    e->pan = 0x40;
    if (stereo && e->own > 0) {
        func_8001A578(at[me].unkC, side);
        e->pan = clamp((side[0] >> 10) + 0x40, 0, 0x7F);
    }
    if (e->all == 0) { /* (neither hears it) */
        e->all = 1;
    }
}

s32 port_heard(s32 voice, s32 *volume, s32 *pan) {
    const Ear *e = &ears[voice];

    if (e->all != 0) {
        *volume = *volume * e->own / e->all;
        *pan = (*pan & ~0x7F) | e->pan;
    }
    if (port_match && host_input_player >= 0) {
        port_match_heard(host_input_player, kinds[voice], volume, pan);
        return 1;
    }
    return e->all != 0;
}

void port_ear_asked(s32 voice, s32 volume, s32 pan) {
    if (!port_spu_deaf) {
        ears[voice].asked = volume;
        ears[voice].asked_pan = pan;
    }
}

s32 port_heard_asked(s32 voice, s32 *volume, s32 *pan) {
    *volume = ears[voice].asked;
    *pan = ears[voice].asked_pan;
    return port_heard(voice, volume, pan);
}
