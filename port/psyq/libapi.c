/* MechaJudgeLA: LIBAPI (the kernel's interface) for the port, written from
   the library's documented interface (include/psyq/libapi.h): the root
   counters on the frame count, events, the pad buffers (the BIOS's files,
   the memory cards', are port/psyq/bu.c). */
#include "common.h"
#include "psyq/libapi.h"
#include "port.h"
#include "port_heap.h"

/* the scratchpad (include/common.h) */
s64 port_scratchpad[0x80];

void EnterCriticalSection(void) {
}

void ExitCriticalSection(void) {
}

/* (LIBAPI's without the BIOS's call: nothing interrupts the port) */
void SwEnterCriticalSection(void) {
}

void SwExitCriticalSection(void) {
}

void SetMem(s32 size) {
    (void) size;
}

void InitHeap(u32 *head, u32 size) {
    (void) head;
    (void) size;
}

/* ---- the heap (malloc3's: CA7C's func_8001E240 allocates from it) ----
   An arena of the port's own, zeroed at the start, so that a block's
   contents and place are the same on every run.  It is larger than the
   PlayStation's (what is left of its 2 MB), as the game's structures are
   where a pointer is 8 bytes.  First fit, blocks a multiple of 16 bytes
   with a header of 16.  What malloc3 gives is 4 bytes short of a multiple
   of 16: its one caller, CA7C's func_8001E240, keeps the block's size in the
   word before what it gives out, which is then aligned for pointers. */
#define HEAP_BYTES (8 * 1024 * 1024)

typedef struct HeapBlock {
    u32 size; /* the header's included */
    s32 used;
    u32 pad[2];
} HeapBlock;
#define MALLOC_SHORT 4

static _Alignas(16) u8 heap[HEAP_BYTES];
static s32 heap_ready;

void InitHeap3(u32 *head, u32 size) {
    HeapBlock *b = (HeapBlock *) heap;

    (void) head;
    (void) size;
    b->size = HEAP_BYTES;
    b->used = 0;
    heap_ready = 1;
}

void *malloc3(u32 size) {
    u32 at, need = ((size - MALLOC_SHORT + 15) & ~15u) + sizeof(HeapBlock);

    if (!heap_ready) {
        InitHeap3(NULL, 0);
    }
    if (size < MALLOC_SHORT || need < size) {
        return NULL;
    }
    for (at = 0; at < HEAP_BYTES;) {
        HeapBlock *b = (HeapBlock *) &heap[at];

        /* the free blocks after a free one are part of it */
        while (!b->used && at + b->size < HEAP_BYTES && !((HeapBlock *) &heap[at + b->size])->used) {
            b->size += ((HeapBlock *) &heap[at + b->size])->size;
        }
        if (!b->used && b->size >= need) {
            if (b->size > need) {
                HeapBlock *rest = (HeapBlock *) &heap[at + need];

                rest->size = b->size - need;
                rest->used = 0;
                b->size = need;
            }
            b->used = 1;
            return (u8 *) (b + 1) - MALLOC_SHORT;
        }
        at += b->size;
    }
    port_log("malloc3: no %u bytes left\n", size);
    return NULL;
}

void free3(void *block) {
    if (block != NULL) {
        ((HeapBlock *) ((u8 *) block + MALLOC_SHORT) - 1)->used = 0;
    }
}

/* the game's own allocator, for the sanitizers (port_heap.h) */
#ifdef PORT_HEAP_ASAN
/* (the compiler's sanitizer/ headers aren't always installed) */
void __asan_poison_memory_region(void const volatile *addr, size_t size);
void __asan_unpoison_memory_region(void const volatile *addr, size_t size);

void port_heap_take(void *block, s32 size, s32 room) {
    __asan_poison_memory_region(block, (size_t) room);
    __asan_unpoison_memory_region(block, (size_t) size);
}

void port_heap_give(void *block, s32 room) {
    __asan_poison_memory_region(block, (size_t) room);
}

void port_heap_keep(void *block, s32 size) {
    __asan_unpoison_memory_region(block, (size_t) size);
}
#elif defined(PORT_HEAP_MSAN)
void __msan_allocated_memory(const volatile void *addr, size_t size);
void __msan_unpoison(const volatile void *addr, size_t size);

void port_heap_take(void *block, s32 size, s32 room) {
    (void) size;
    __msan_allocated_memory(block, (size_t) room);
}

void port_heap_give(void *block, s32 room) {
    __msan_allocated_memory(block, (size_t) room);
}

void port_heap_keep(void *block, s32 size) {
    __msan_unpoison(block, (size_t) size);
}
#endif

void FlushCache(void) {
}

/* ---- the root counters ----
   RCntCNT1 counts horizontal syncs: 53738's timing meter reads it within a
   frame.  The port has no time within a frame: the count is the lines of
   the frames so far (263 a frame, NTSC's; 313 PAL's), so a meter reads
   0 for work done between two vertical blanks. */
static u16 rcnt_target[4];

s32 SetRCnt(u32 spec, u16 target, s32 mode) {
    (void) mode;
    rcnt_target[spec & 3] = target;
    return 1;
}

s32 GetRCnt(u32 spec) {
    uint32_t v;

    if (port_timing_call(PORT_T_GETRCNT, 'R', -1, &v)) {
        return (s32) v;
    }
    if ((spec & 3) == 1) {
#if PORT_VBLANK_HZ == 50
        return (s32) ((port_vblanks * 313u) & 0xFFFF);
#else
        return (s32) ((port_vblanks * 263u) & 0xFFFF);
#endif
    }
    PORT_STUB();
    return 0;
}

s32 StartRCnt(u32 spec) {
    (void) spec;
    return 1;
}

s32 StopRCnt(u32 spec) {
    (void) spec;
    return 1;
}

s32 ResetRCnt(u32 spec) {
    (void) spec;
    return 1;
}

/* ---- events: the memory card's (EB18): an event is its descriptor
   (SwCARD, HwCARD) and spec (EvSpIOE: done, EvSpERROR, EvSpTIMOUT: no
   card, EvSpNEW: a new card).  The cards (port/psyq/libcard.c) deliver
   them; one opened with EvMdINTR calls its handler then, the others wait
   for TestEvent ---- */
#define MAX_EVENTS 32

static struct {
    u32 desc;
    s32 spec;
    s32 open;
    s32 enabled;
    s32 pending;
    s32 (*func)(void); /* EvMdINTR's */
} events[MAX_EVENTS];

s32 OpenEvent(u32 desc, s32 spec, s32 mode, s32 (*func)(void)) {
    s32 i;

    for (i = 0; i < MAX_EVENTS; i++) {
        if (!events[i].open) {
            events[i].desc = desc;
            events[i].spec = spec;
            events[i].open = 1;
            events[i].enabled = 0;
            events[i].pending = 0;
            events[i].func = mode == EvMdINTR ? func : NULL;
            return (s32) (0xF1000000u | (u32) i);
        }
    }
    return -1;
}

s32 CloseEvent(s32 event) {
    events[event & (MAX_EVENTS - 1)].open = 0;
    return 1;
}

s32 TestEvent(s32 event) {
    s32 i = event & (MAX_EVENTS - 1);
    uint32_t v;

    if (port_timing_call(PORT_T_TESTEVENT, 'R', -1, &v)) {
        events[i].pending = 0;
        return (s32) v;
    }
    if (events[i].pending) {
        events[i].pending = 0;
        return 1;
    }
    return 0;
}

/* nothing would ever deliver it: it doesn't wait */
s32 WaitEvent(s32 event) {
    if (TestEvent(event)) {
        return 1;
    }
    PORT_STUB();
    return 0;
}

s32 EnableEvent(s32 event) {
    events[event & (MAX_EVENTS - 1)].enabled = 1;
    return 1;
}

s32 DisableEvent(s32 event) {
    events[event & (MAX_EVENTS - 1)].enabled = 0;
    return 1;
}

void DeliverEvent(u32 ev1, u32 ev2) {
    s32 i;

    for (i = 0; i < MAX_EVENTS; i++) {
        if (events[i].open && events[i].enabled && events[i].desc == ev1 && events[i].spec == (s32) ev2) {
            if (events[i].func != NULL) {
                events[i].func();
            } else {
                events[i].pending = 1;
            }
        }
    }
}

void UnDeliverEvent(u32 ev1, u32 ev2) {
    s32 i;

    for (i = 0; i < MAX_EVENTS; i++) {
        if (events[i].open && events[i].desc == ev1 && events[i].spec == (s32) ev2) {
            events[i].pending = 0;
        }
    }
}

/* ---- the controllers: InitPAD's two buffers, which the BIOS fills at each
   vertical blank (port_libapi_vblank) as the pad answers: a status byte (0:
   there), the pad's kind (0x41, the digital pad; 0x73, a DualShock in its
   analog mode, 0x53 the analog joystick: port_pad_analog), its two bytes of buttons, active low, and
   the DualShock's four sticks; for a port with no pad (port_pad_present),
   0xFF 0xFF ---- */
static u8 *pad_buf[2];
static s32 pad_len[2];

s32 InitPAD(char *bufA, s32 lenA, char *bufB, s32 lenB) {
    pad_buf[0] = (u8 *) bufA;
    pad_len[0] = lenA;
    pad_buf[1] = (u8 *) bufB;
    pad_len[1] = lenB;
    return 1;
}

s32 StartPAD(void) {
    return 1;
}

void StopPAD(void) {}

void ChangeClearPAD(s32 val) {
    (void) val;
}

void EnablePAD(void) {
}

void DisablePAD(void) {
}

void port_libapi_vblank(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        u16 b;

        if (pad_buf[i] == NULL || pad_len[i] < 4) {
            continue;
        }
        if (!port_pad_present(i)) {
            /* no pad: the poll's answer is the bus's 0xFF, the status 0xFF
               (no more data), the rest left as it was (the BIOS's
               PADpoll; the emulator's HLE BIOS's, psxbios.c) */
            pad_buf[i][0] = 0xFF;
            pad_buf[i][1] = 0xFF;
            continue;
        }
        b = port_pad_buttons(i);
        pad_buf[i][0] = 0x00;
        pad_buf[i][1] = 0x41;
        pad_buf[i][2] = (u8) b;
        pad_buf[i][3] = (u8) (b >> 8);
        if (pad_len[i] >= 8) {
            uint8_t sticks[4];
            int kind = port_pad_analog(i, sticks);

            if (kind) {
                pad_buf[i][1] = (u8) kind;
                pad_buf[i][4] = sticks[0];
                pad_buf[i][5] = sticks[1];
                pad_buf[i][6] = sticks[2];
                pad_buf[i][7] = sticks[3];
            }
        }
    }
}
