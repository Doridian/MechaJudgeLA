/* MechaJudgeLA: LIBETC for the port, from the documented interface
   (include/psyq/libetc.h).  The vertical blank is the port's frame: VSync()
   waits for the next one (port_host_vblank: the picture shown, the input
   read, the pace kept), then runs what the interrupt would have, in the
   PlayStation's order (the pad buffers, then VSyncCallback's function). */
#include <string.h>

#include "common.h"
#include "psyq/libetc.h"
#include "port.h"
#include "libspu_port.h"

void port_libapi_vblank(void);
void port_libpad_vblank(void);
void port_card_vblank(void);

static void (*vsync_cb)(void);
static u32 vsync_last;

/* --timing: the emulator's call of VSyncCallback's function */
static void timing_vsync_cb(uint32_t a0, uint32_t a1) {
    (void) a0;
    (void) a1;
    if (vsync_cb != NULL) {
        vsync_cb();
    }
}

/* one vertical blank: what its interrupt does (with --timing, its callback
   and the cards' come when the emulator's did) */
static void vblank(void) {
    port_host_vblank();
    port_libapi_vblank();
    port_libpad_vblank();
    if (!port_timing_following()) {
        if (vsync_cb != NULL) {
            vsync_cb();
        }
    }
    port_card_vblank();
    port_vsync_hooks(); /* the sound and the CD drive (port/host/audio.c) */
}

/* mode 0: the next vertical blank; n > 1: the n-th since the last call
   (counting from the last VSync's); 1: no wait, the horizontal lines since
   the last (0 here: the port has no time within a frame); -1: the
   vertical blanks so far */
s32 VSync(s32 mode) {
    uint32_t v;

    /* --timing: to where the emulator's returned */
    if (port_timing_call(PORT_T_VSYNC, 'R', -1, &v)) {
        if (mode >= 0) {
            vsync_last = port_vblanks;
        }
        return (s32) v;
    }
    if (mode < 0) {
        return (s32) port_vblanks;
    }
    if (mode == 1) {
        return 0;
    }
    if (mode == 0) {
        vblank();
    } else {
        do {
            vblank();
        } while (port_vblanks - vsync_last < (u32) mode);
    }
    vsync_last = port_vblanks;
    return 0;
}

/* a busy wait's turn (include/common.h): the end of the sound transfer that
   is due, else the next vertical blank */
void port_idle(void) {
    if (port_timing_idle()) {
        return;
    }
    if (libspu_port_poll()) {
        return;
    }
    vblank();
}

void port_idle_disc(void) {
    if (!port_fast_loads || !port_cdrom_now()) {
        port_idle();
    }
}

s32 port_idle_turns(s32 timeout, s32 turns) {
    u32 before = port_vblanks;

    if (port_timing_following()) {
        if (port_timing_went_on()) {
            return 0;
        }
        port_idle();
        return timeout;
    }
    port_idle();
    turns *= (s32) (port_vblanks - before);
    return timeout > turns ? timeout - turns : 0;
}

void port_vblank(void) {
    vblank();
}

void (*VSyncCallback(void (*func)(void)))(void) {
    void (*old)(void) = vsync_cb;

    vsync_cb = func;
    port_timing_set_callback(PORT_T_VSYNC_CB, timing_vsync_cb);
    return old;
}

s32 VSyncCallbacks(s32 ch, void (*func)(void)) {
    (void) ch;
    (void) func;
    PORT_STUB();
    return 0;
}

/* Psy-Q's (asm/libetc/intr.s, func_80091614 and func_80091A04): resets the
   callbacks the first time only, until StopCallback().  So DecDCTReset(0),
   which calls it, leaves libpress's callbacks. */
static int callbacks_on;

s32 ResetCallback(void) {
    if (callbacks_on) {
        return 0;
    }
    callbacks_on = 1;
    vsync_cb = NULL;
    return 1;
}

s32 StopCallback(void) {
    callbacks_on = 0;
    vsync_cb = NULL;
    return 0;
}

s32 RestartCallback(void) {
    callbacks_on = 1;
    return 0;
}

s32 CheckCallback(void) {
    return 0;
}

void *InterruptCallback(s32 irq, void (*func)(void)) {
    /* (CA7C takes the CD-ROM's away before CdInit() sets libcd's: the port's
       libcd needs none) */
    if (func != NULL) {
        port_log("InterruptCallback(%d): not modelled\n", irq);
    }
    return NULL;
}

void *DMACallback(s32 dma, void (*func)(void)) {
    (void) dma;
    (void) func;
    PORT_STUB();
    return NULL;
}

s32 GetIntrMask(void) {
    return 0;
}

s32 SetIntrMask(s32 mask) {
    (void) mask;
    return 0;
}

void PadInit(s32 mode) {
    (void) mode;
}

u32 PadRead(s32 id) {
    (void) id;
    return (u16) ~port_pad_buttons(0) | ((u32) (u16) ~port_pad_buttons(1) << 16);
}

void PadStop(void) {
}

/* (SetVideoMode and GetVideoMode: port/gpu/libgpu.c has them) */

/* A buffer of the streamed sound (src/12C84.c) without a sound; its caller
   writes the blocks' flags into it. */
u8 *port_silence(s32 size) {
    static u8 buffer[0x2FC0]; /* (what 13B14 gives func_80022484) */

    if (size > (s32) sizeof(buffer)) {
        port_fatal("port_silence: %d bytes\n", size);
    }
    memset(buffer, 0, sizeof(buffer));
    return buffer;
}
