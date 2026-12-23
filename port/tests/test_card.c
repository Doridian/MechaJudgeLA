/* MechaJudgeLA: LIBCARD (psyq/libcard.c) without the game: which events an
   operation ends in and at which vertical blank, as a real BIOS gives them
   to this game (docs/PORT.md, "The memory card"). */
#include <stdio.h>
#include <string.h>

#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libcard.h"
#include "port.h"

static u8 image[1024 * 128];
static int present;
static char events[4096]; /* "blank:event ..." since the operation began */
static int blanks;

uint8_t *port_card_image(int slot) { return slot == 0 && present ? image : NULL; }
void port_card_flush(int slot) { (void) slot; }
int port_fast_loads;
int port_event_heard(u32 desc) { (void) desc; return 1; }
int port_timing_following(void) { return 0; }
void port_timing_same(const char *what, uint32_t ours, uint32_t theirs) { (void) what; (void) ours; (void) theirs; }
void port_timing_set_callback(int hook, void (*fn)(uint32_t a0, uint32_t a1)) { (void) hook; (void) fn; }

static int reads; /* so many more, one begun at each one's end, as the game does */

void DeliverEvent(u32 desc, u32 spec) {
    static u8 buf[128];

    if (desc == HwCARD && reads > 0) {
        reads--;
        _card_read(0, reads, buf);
    }
    sprintf(events + strlen(events), "%d:%s-%s ", blanks, desc == SwCARD ? "sw" : "hw",
            spec == EvSpIOE ? "done" : spec == EvSpTIMOUT ? "timeout" : spec == EvSpNEW ? "new" : "error");
}

static int failed;

static void expect(const char *what, const char *want) {
    if (strcmp(events, want) != 0) {
        printf("FAILED: %s: %s, not %s\n", what, events, want);
        failed = 1;
    }
}

void port_card_vblank(void);

/* n vertical blanks */
static void run(int n) {
    for (blanks = 1; blanks <= n; blanks++) {
        port_card_vblank();
    }
}

/* To the blank after which slot 2 is served next, so that every operation
   starts at the same place. */
static void start(void) {
    _card_info(0);
    while (!_card_status(0)) {
        run(1);
    }
    events[0] = '\0';
}

int main(void) {
    u8 frame[128], back[128];
    char want[4096];
    int i;

    for (i = 0; i < 128; i++) {
        frame[i] = i ^ 0x5A;
    }
    memcpy(image, "MC", 2);

    /* a card just put in is new until it is written to */
    present = 1;
    start();
    _card_info(0);
    run(4);
    expect("a new card", "2:sw-new 2:hw-new ");
    start();
    _new_card();
    _card_write(0, 100, frame);
    run(4);
    expect("a frame written", "2:hw-done ");
    start();
    _card_info(0);
    run(4);
    expect("a card written to", "2:sw-done 2:hw-done ");

    /* two blanks an operation, one at a time */
    start();
    if (!_card_read(0, 100, back) || _card_read(0, 101, back) || _card_status(0)) {
        printf("FAILED: a second operation is refused\n");
        failed = 1;
    }
    run(4);
    expect("a frame read", "2:hw-done ");
    if (memcmp(back, frame, 128) != 0 || memcmp(image + 100 * 128, frame, 128) != 0) {
        printf("FAILED: the frame written is not the one read\n");
        failed = 1;
    }
    start();
    _card_read(0, 1024, back);
    run(4);
    expect("a frame past the end", "2:hw-error ");

    /* a refused _card_info: the one before ends in the hardware's event alone */
    start();
    _card_info(0);
    _card_info(0);
    run(4);
    expect("_card_info twice", "2:hw-done ");

    /* the directory: 36 frames, the software's event at the last */
    start();
    _card_load(0);
    run(80);
    want[0] = '\0';
    for (i = 1; i <= 36; i++) {
        sprintf(want + strlen(want), "%s%d:hw-done ", i == 36 ? "72:sw-done " : "", 2 * i);
    }
    expect("_card_load", want);

    /* with fast loads all of it at once, but the game's own frames one a turn */
    port_fast_loads = 1;
    start();
    _card_load(0);
    run(8);
    want[0] = '\0';
    for (i = 1; i <= 36; i++) {
        strcat(want, i == 36 ? "1:sw-done 1:hw-done " : "1:hw-done ");
    }
    expect("_card_load with fast loads", want);
    start();
    reads = 3;
    _card_read(0, 3, back);
    run(10);
    expect("frames read with fast loads", "2:hw-done 4:hw-done 6:hw-done 8:hw-done ");
    port_fast_loads = 0;

    /* a card that isn't formatted: known from its first frame */
    memset(image, 0, 2);
    start();
    _card_load(0);
    run(80);
    expect("_card_load, not formatted", "2:sw-new 2:hw-done ");

    /* no card: asked at the slot's turn, known a blank later, which is no slot's */
    start();
    present = 0;
    _card_info(0);
    run(8);
    expect("no card", "3:sw-timeout 3:hw-timeout ");
    present = 1;
    start();
    _card_read(0x10, 0, back);
    run(8);
    expect("no card in slot 2", "2:hw-timeout ");
    if (!failed) {
        printf("ok\n");
    }
    return failed;
}
