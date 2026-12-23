/* MechaJudgeLA: LIBCARD (the memory cards) for the port, from the
   documented interface (include/psyq/libcard.h) and the BIOS's card
   functions as psx-spx describes them and as they are seen to behave (the
   events this game gets from a real BIOS in PCSX-ReARMed, frame by frame;
   docs/PORT.md, "The memory card"), over port/host/cards.c's card images.

   The game (EB18) reads and writes the card's frames itself, in callbacks
   of the kernel's events (OpenEvent with EvMdINTR), and asks for the card
   again and again (_card_info) in them.  So an operation can't end inside
   the call that starts it.  The kernel serves the two slots in turn, one
   each vertical blank (port_card_vblank), so a frame of 128 bytes takes two
   of them.  A slot without a card doesn't answer: that is known at the
   vertical blank after its turn, which is no slot's turn then.  One
   operation at a time: a second one while it is under way is refused (0).

   Its end is an event of the hardware's (HwCARD): EvSpIOE when done,
   EvSpTIMOUT with no card, EvSpERROR for a frame past the card's end,
   EvSpNEW for a new card.  _card_info and _card_load are the "bu" device's,
   which hears that event before the game does and gives the software's
   (SwCARD): for _card_info after its one operation; for _card_load, which
   reads the card's directory, the hardware's event for each of the 36 frames
   and the software's before the last, or EvSpNEW after the first if the card
   isn't formatted (it isn't "MC").  A _card_info that is refused also makes
   the device forget the one before, whose end is then the hardware's event
   alone: the game does that each second time.

   The new card: a card's FLAG bit is set when it is inserted (at startup,
   or put in while running: port_card_changed) and cleared by its first
   write.  While it is set, an operation ends in EvSpNEW, unless
   _new_card() came just before (it lets the next operation through). */
#include <string.h>

#include "common.h"
#include "psyq/libcard.h"
#include "psyq/libapi.h"
#include "port.h"

#define CARD_FRAME_SIZE 128
#define CARD_FRAMES 1024

static int card_new[2] = { 1, 1 }; /* the FLAG bit: inserted, not yet written */
static int skip_new;               /* _new_card(): the next operation ignores it */

#define DIRECTORY_FRAMES 36 /* the directory, and the list of broken frames */

enum { OP_NONE, OP_INFO, OP_READ, OP_WRITE };

/* the operation under way */
static struct {
    int kind;
    s32 chan;
    s32 frame;
    u8 *buf;
    int skip; /* _new_card() came before it */
} op;

/* the "bu" device's: the call it is to give the software's event for */
static enum { BU_IDLE, BU_INFO, BU_LOAD } bu;
static u8 directory[CARD_FRAME_SIZE]; /* _card_load's, the frame just read */

static int turn;       /* the slot served at this vertical blank */
static int unanswered; /* its operation was sent, and nothing came back */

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
    op.chan = chan;
    op.frame = frame;
    op.buf = buf;
    op.skip = skip_new;
    skip_new = 0;
    return 1;
}

static s32 read_directory(s32 chan, s32 frame) {
    skip_new = 1;
    return begin(OP_READ, chan, frame, directory);
}

/* the operation done: the event it ends in */
static u32 finish(void) {
    int slot = slot_of(op.chan);
    u8 *image = slot < 0 ? NULL : port_card_image(slot);
    u8 *f;

    if (image == NULL) {
        return EvSpTIMOUT;
    }
    if (card_new[slot] && !op.skip) {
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
            port_card_flush(slot);
        }
        card_new[slot] = 0; /* a write clears the FLAG bit */
    }
    return EvSpIOE;
}

/* The operation under way ends: the hardware's event it gives, and in *sw
   the software's before it, 0 if none. */
static u32 end_operation(u32 *sw) {
    s32 chan = op.chan, frame = op.frame;
    u32 hw = finish();
    int device = bu;

    op.kind = OP_NONE; /* (the handlers start the next) */
    bu = BU_IDLE;
    *sw = 0;
    if (device == BU_INFO) {
        *sw = hw;
    } else if (device == BU_LOAD) {
        if (hw == EvSpIOE && frame == 0 && (directory[0] != 'M' || directory[1] != 'C')) {
            *sw = EvSpNEW;
        } else if (hw != EvSpIOE || frame == DIRECTORY_FRAMES - 1) {
            *sw = hw;
        } else {
            read_directory(chan, frame + 1);
            bu = BU_LOAD;
        }
    }
    return hw;
}

/* one slot's turn */
static void card_turn(void) {
    u32 sw, hw;

    /* (--timing: the emulator's trace has the events with their handlers,
       timing_event(); while the game listens to none, an operation begun
       before ends here) */
    if (port_timing_following() && port_event_heard(HwCARD)) {
        return;
    }
    if (unanswered) {
        unanswered = 0;
    } else {
        turn ^= 1;
        if (op.kind == OP_NONE || ((op.chan >> 4) & 1) != turn) {
            return;
        }
        if (slot_of(op.chan) < 0 || port_card_image(slot_of(op.chan)) == NULL) {
            unanswered = 1;
            return;
        }
    }
    hw = end_operation(&sw);
    if (sw != 0) {
        DeliverEvent(SwCARD, sw);
    }
    DeliverEvent(HwCARD, hw);
}

/* With port_fast_loads the device's look at the directory (_card_load) is over
   at once.  The game's own reads and writes keep the card's pace: its menu
   looks at each frame of its own whether one is under way, and a save it never
   saw begin is one it waits for forever. */
void port_card_vblank(void) {
    int turns = port_fast_loads ? 2 * DIRECTORY_FRAMES : 1;

    do {
        card_turn();
    } while (--turns > 0 && bu == BU_LOAD);
}

/* --timing: an event of the emulator's (PORT_T_CARD_EVENT + 0 to 7), whose
   handler ran then: the operation under way is over by it, and its events
   have to be the port's own. */
static void timing_event(u32 desc, s32 spec) {
    static u32 hw; /* the hardware's event to come after the software's */
    u32 sw = 0;

    if (hw == 0 && op.kind != OP_NONE) {
        hw = end_operation(&sw);
    }
    if (desc == SwCARD) {
        port_timing_same("a card's event (software)", sw, (u32) spec);
    } else {
        port_timing_same("a card's event (software)", sw, 0);
        port_timing_same("a card's event (hardware)", hw, (u32) spec);
        hw = 0;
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
    bu = BU_IDLE;
    unanswered = 0;
    return 1;
}

void _bu_init(void) {
}

/* whether a card is there (a read that stops after the card's ID) */
s32 _card_info(s32 chan) {
    s32 started = begin(OP_INFO, chan, 0, NULL);

    bu = started ? BU_INFO : BU_IDLE;
    return started;
}

/* the card's directory read into the BIOS's: here it only says whether the
   card is formatted */
s32 _card_load(s32 chan) {
    s32 started = read_directory(chan, 0);

    bu = started ? BU_LOAD : BU_IDLE;
    return started;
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
