/* MechaJudgeLA: LIBPAD (the controller library, EB18's) for the port, from
   its documented interface (include/psyq/libpad.h).  The library fills the
   game's two buffers at each vertical blank with what the pads answer
   (port_libpad_vblank, port/psyq/libetc.c): a status (0: there, 0xFF: no
   pad), the kind << 4 | its halfwords, the buttons (active low), then a
   DualShock's sticks.  The library's own handshake with a pad takes some
   frames on the console; here a pad's state is final at once. */
#include <string.h>

#include "common.h"
#include "psyq/libpad.h"
#include "port.h"

static u8 *buf[2];
static s32 started;
/* each pad's motors: PadSetAct()'s data, which the library reads anew at
   each vertical blank, and PadSetActAlign()'s: which byte is each one's */
static struct {
    const u8 *data;
    s32 len;
    u8 align[2];
} act[2] = { { NULL, 0, { 0xFF, 0xFF } }, { NULL, 0, { 0xFF, 0xFF } } };

/* what a DualShock's two motors are, as PadInfoAct() gives them: the
   function (1), the sub-function (1 the fast one, 2 the slow), the bytes of
   PadSetAct()'s data (0: a bit of one), the current (in 10 mA units) */
static const u8 motors[2][4] = { { 1, 2, 0, 10 }, { 1, 1, 1, 20 } };

static s32 port_of(s32 port) {
    return (port >> 4) & 1;
}

/* the kind, 7 a DualShock in its analog mode, 4 the digital pad, 0 none */
static s32 kind(s32 i) {
    uint8_t sticks[4];

    if (!started || !port_pad_present(i)) {
        return 0;
    }
    return port_pad_analog(i, sticks) ? 7 : 4;
}

/* --timing: the emulator's LIBPAD has filled a buffer: `word` its first
   four bytes, but the buttons are the port's own, which must be the same */
static void timing_pad(s32 i, uint32_t word) {
    u16 b = port_pad_buttons(i);

    if (buf[i] == NULL) {
        return;
    }
    if ((word & 0xFF) == 0 && word >> 16 != b) {
        port_log("pad %d: the buttons are %04x, the emulator's %04x\n", (int) i + 1, b, (unsigned) (word >> 16));
    }
    buf[i][0] = (u8) word;
    buf[i][1] = (u8) (word >> 8);
    buf[i][2] = (u8) (word >> 16);
    buf[i][3] = (u8) (word >> 24);
}

static void timing_pad1(uint32_t a0, uint32_t a1) {
    (void) a1;
    timing_pad(0, a0);
}

static void timing_pad2(uint32_t a0, uint32_t a1) {
    (void) a1;
    timing_pad(1, a0);
}

void PadInitDirect(u8 *pad1, u8 *pad2) {
    buf[0] = pad1;
    buf[1] = pad2;
    port_timing_set_callback(PORT_T_PAD + 0, timing_pad1);
    port_timing_set_callback(PORT_T_PAD + 1, timing_pad2);
}

/* PADENTRY's +0x20 and +0x40, which follow PadInitDirect() and precede
   the exit: PadStartCom's and PadStopCom's place in the library */
void func_80089E00(void) {
    started = 1;
}

void func_80089E20(void) {
    started = 0;
}

void port_libpad_vblank(void) {
    s32 i, m;

    if (port_timing_following()) {
        return;
    }

    for (i = 0; i < 2; i++) {
        uint8_t sticks[4];
        u8 on[2] = { 0, 0 };
        u16 b;
        s32 k = kind(i);

        for (m = 0; k == 7 && m < 2; m++) {
            if (act[i].align[m] < act[i].len) {
                on[m] = act[i].data[act[i].align[m]];
            }
        }
        port_pad_motors(i, on[0] & 1, on[1]);

        if (buf[i] == NULL || !started) {
            continue;
        }
        if (k == 0) {
            buf[i][0] = 0xFF;
            buf[i][1] = 0;
            continue;
        }
        b = port_pad_buttons(i);
        buf[i][0] = 0;
        buf[i][1] = k == 7 ? 0x73 : 0x41;
        buf[i][2] = (u8) b;
        buf[i][3] = (u8) (b >> 8);
        if (k == 7) {
            port_pad_analog(i, sticks);
            memcpy(&buf[i][4], sticks, 4);
        }
    }
}

s32 PadGetState(s32 port) {
    switch (kind(port_of(port))) {
        case 0:
            return PadStateDiscon;
        case 7:
            return PadStateStable;
        default:
            return PadStateFindCTP1;
    }
}

/* term 1: the kind; 2: the extended kind (0 for a pad with none); 3: the
   mode it is in; 4: the kind of mode offs (offs -1: how many) */
s32 PadInfoMode(s32 port, s32 term, s32 offs) {
    s32 k = kind(port_of(port));

    switch (term) {
        case 1:
            return k;
        case 2:
            return k == 7 ? 7 : 0;
        case 3:
            return k == 7;
        case 4:
            if (k != 7) {
                return 0;
            }
            return offs < 0 ? 2 : offs == 0 ? 4 : offs == 1 ? 7 : 0;
        default:
            return 0;
    }
}

/* acno -1: how many motors; else motor acno's term (1 to 4) */
s32 PadInfoAct(s32 port, s32 acno, s32 term) {
    if (kind(port_of(port)) != 7) {
        return 0;
    }
    if (acno < 0) {
        return 2;
    }
    return acno < 2 && term >= 1 && term <= 4 ? motors[acno][term - 1] : 0;
}

s32 PadSetActAlign(s32 port, u8 *data) {
    if (kind(port_of(port)) != 7) {
        return 0;
    }
    memcpy(act[port_of(port)].align, data, 2);
    return 1;
}

void PadSetAct(s32 port, u8 *data, s32 len) {
    act[port_of(port)].data = data;
    act[port_of(port)].len = len;
}
