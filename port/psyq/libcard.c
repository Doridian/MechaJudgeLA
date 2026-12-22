/* MechaJudgeLA: LIBCARD (the memory cards) for the port, from the
   documented interface (include/psyq/libcard.h) and the BIOS's card
   functions as psx-spx describes them, over port/host/cards.c's card
   images (docs/PORT.md, "Memory cards").

   The game (EB18) reads and writes the card's frames itself, in callbacks
   of the kernel's events (OpenEvent with EvMdINTR), and asks for the card
   again and again (_card_info) in them.  So an operation can't end inside
   the call that starts it: it ends at the next vertical blank
   (port_card_vblank), one frame of 128 bytes a vertical blank, which is
   also the kernel's own pace (psx-spx).  One operation at a time: a second
   one while it is under way is refused (0), as the kernel does.

   Its end is an event: the hardware's (HwCARD) for _card_read and
   _card_write; for _card_info and _card_load the software's (SwCARD) and
   then the hardware's, which EB18's handler shows: it leaves out the first
   HwCARD event after a read or write that a SwCARD handler began
   (func_8001F394's unk994).  EvSpIOE when done, EvSpTIMOUT with no card,
   EvSpERROR for a frame past the card's end, EvSpNEW for a new card.

   The new card: a card's FLAG bit is set when it is inserted (at startup,
   or put in while running: port_card_changed) and cleared by its first
   write.  While it is set, _card_info, _card_read and _card_write end in
   EvSpNEW, unless _new_card() came just before (it lets the next operation
   through).  _card_load ends in EvSpNEW when the card isn't formatted (its
   first frame isn't "MC"). */
#include <string.h>

#include "common.h"
#include "psyq/libcard.h"
#include "psyq/libapi.h"
#include "port.h"

#define CARD_FRAME_SIZE 128
#define CARD_FRAMES 1024

static int card_new[2] = { 1, 1 }; /* the FLAG bit: inserted, not yet written */
static int skip_new;               /* _new_card(): the next operation ignores it */

enum { OP_NONE, OP_INFO, OP_LOAD, OP_READ, OP_WRITE };

/* the operation under way */
static struct {
    int kind;
    int slot;
    s32 frame;
    u8 *buf;
    int skip; /* _new_card() came before it */
} op;

void port_card_changed(int slot) {
    if (slot == 0 || slot == 1) {
        card_new[slot] = 1;
    }
}

/* the slot of a channel, (port << 4) | card: 0x00 is slot 1, 0x10 slot 2; -1
   when nothing can be there (a multitap's cards) */
static int slot_of(s32 chan) {
    if ((chan & 0x0F) != 0 || ((chan >> 4) & ~1) != 0) {
        return -1;
    }
    return (chan >> 4) & 1;
}

static s32 begin(int kind, s32 chan, s32 frame, u8 *buf) {
    if (op.kind != OP_NONE) {
        return 0;
    }
    op.kind = kind;
    op.slot = slot_of(chan);
    op.frame = frame;
    op.buf = buf;
    op.skip = skip_new;
    skip_new = 0;
    return 1;
}

/* the operation done: the event it ends in */
static u32 finish(void) {
    u8 *image = op.slot < 0 ? NULL : port_card_image(op.slot);
    u8 *f;

    if (image == NULL) {
        return EvSpTIMOUT;
    }
    if (op.kind == OP_LOAD) {
        return image[0] == 'M' && image[1] == 'C' ? EvSpIOE : EvSpNEW;
    }
    if (card_new[op.slot] && !op.skip) {
        return EvSpNEW;
    }
    if (op.kind == OP_INFO) {
        return EvSpIOE;
    }
    if (op.frame < 0 || op.frame >= CARD_FRAMES) {
        return EvSpERROR;
    }
    f = image + op.frame * CARD_FRAME_SIZE;
    if (op.kind == OP_READ) {
        memcpy(op.buf, f, CARD_FRAME_SIZE);
    } else {
        /* (with no buffer, _card_clear's, the PlayStation writes the 128
           bytes at address 0, the kernel's; the port leaves the frame) */
        if (op.buf != NULL && memcmp(f, op.buf, CARD_FRAME_SIZE) != 0) {
            memcpy(f, op.buf, CARD_FRAME_SIZE);
            port_card_flush(op.slot);
        }
        card_new[op.slot] = 0; /* a write clears the FLAG bit */
    }
    return EvSpIOE;
}

void port_card_vblank(void) {
    int software = op.kind == OP_INFO || op.kind == OP_LOAD;
    u32 ev;

    if (op.kind == OP_NONE) {
        return;
    }
    ev = finish();
    op.kind = OP_NONE; /* (the handlers start the next) */
    if (software) {
        DeliverEvent(SwCARD, ev);
    }
    DeliverEvent(HwCARD, ev);
}

/* --timing: an event of the emulator's (PORT_T_CARD_EVENT + 0 to 7), whose
   handler ran then: the operation under way is over by it */
static void timing_event(u32 desc, s32 spec) {
    if (op.kind != OP_NONE) {
        (void) finish();
        op.kind = OP_NONE;
    }
    DeliverEvent(desc, (u32) spec);
}

#define TIMING_EVENT(name, desc, spec)               \
    static void name(uint32_t a0, uint32_t a1) {     \
        (void) a0;                                   \
        (void) a1;                                   \
        timing_event(desc, spec);                    \
    }
TIMING_EVENT(timing_sw_ioe, SwCARD, EvSpIOE)
TIMING_EVENT(timing_sw_error, SwCARD, EvSpERROR)
TIMING_EVENT(timing_sw_timout, SwCARD, EvSpTIMOUT)
TIMING_EVENT(timing_sw_new, SwCARD, EvSpNEW)
TIMING_EVENT(timing_hw_ioe, HwCARD, EvSpIOE)
TIMING_EVENT(timing_hw_error, HwCARD, EvSpERROR)
TIMING_EVENT(timing_hw_timout, HwCARD, EvSpTIMOUT)
TIMING_EVENT(timing_hw_new, HwCARD, EvSpNEW)

void InitCARD(s32 val) {
    static void (*const event[8])(uint32_t, uint32_t) = {
        timing_sw_ioe, timing_sw_error, timing_sw_timout, timing_sw_new,
        timing_hw_ioe, timing_hw_error, timing_hw_timout, timing_hw_new,
    };
    int i;

    (void) val;
    for (i = 0; i < 8; i++) {
        port_timing_set_callback(PORT_T_CARD_EVENT + i, event[i]);
    }
}

s32 StartCARD(void) {
    return 1;
}

s32 StopCARD(void) {
    op.kind = OP_NONE;
    return 1;
}

void _bu_init(void) {
}

/* whether a card is there (a read that stops after the card's ID) */
s32 _card_info(s32 chan) {
    return begin(OP_INFO, chan, 0, NULL);
}

/* the card's directory read into the BIOS's: here it only says whether the
   card is formatted */
s32 _card_load(s32 chan) {
    return begin(OP_LOAD, chan, 0, NULL);
}

s32 _card_read(s32 chan, s32 block, u8 *buf) {
    return begin(OP_READ, chan, block, buf);
}

/* (the frame is written at the end, from `buf` as it is then) */
s32 _card_write(s32 chan, s32 block, u8 *buf) {
    return begin(OP_WRITE, chan, block, buf);
}

/* the new card's flag cleared: a write of frame 0x3F (LIBCARD's CARD.OBJ) */
s32 _card_clear(s32 chan) {
    _new_card();
    return _card_write(chan, 0x3F, NULL);
}

void _new_card(void) {
    skip_new = 1;
}

/* bit 0: ready for the next operation */
s32 _card_status(s32 drv) {
    (void) drv;
    return op.kind == OP_NONE;
}

/* (the BIOS's: whether _card_info() and _card_load() go on by themselves) */
s32 _card_auto(s32 val) {
    static s32 now;
    s32 old = now;

    now = val;
    return old;
}
