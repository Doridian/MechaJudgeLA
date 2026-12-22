/* MechaJudgeLA: the game's memory (port/standins/game_heap.c).

   What the PlayStation's allocator says decides what the game does: a crowd
   that fills its pools gets blocks of the heap, then malloc3's, then none,
   and 30BD0 and 3B290 hold back when it is in many pieces (func_80017B88).
   So the port keeps the PlayStation's books, with the sizes blocks have
   there, and an allocation gives a block or NULL exactly when it does
   there; the block itself is the host's, of the size it needs here. */
#ifndef GAME_HEAP_H
#define GAME_HEAP_H

#include "common.h"

/* A block of `host` bytes here and `psx` there (0: the port's own, not in
   the books), from where `kind` says (4214's func_80017EBC).  Its bytes
   are 0. */
void *port_alloc(s32 host, s32 psx, s32 kind);
/* Without the PlayStation's limits (LIMIT) the pools have so many times
   more. */
#define MORE_POOLS 8
/* A pool (4214's func_800194DC) whose elements have those sizes. */
struct UnkStruct_800194DC *port_pool(s32 count, s32 host, s32 psx, s32 kind);
/* CA7C's func_8001E240, malloc3's. */
void *port_malloc(s32 host, s32 psx);
/* Where the PlayStation has a block (0: nowhere). */
u32 port_heap_address(const void *block);
/* What it has given out and taken back so far, digested (port/net/state.c). */
u32 port_heap_history(void);
/* The first `size` bytes of a freed block may still be read (3D084's
   func_8004D598); for the sanitizers. */
void port_heap_keep(void *block, s32 size);

/* The heap's own memory, and how much of it has been in use or is: what a
   copy of the heap needs (port/host/wide.c). */
void *port_heap_arena(void);
u32 port_heap_used(void);
/* the actors' pools' blocks, which aren't in it, and their size */
void *port_heap_pools(u32 *size);

/* Two sizes in one number, which can be added and multiplied (4214.h's
   SIZES_OF); no more than 0x7FFF bytes. */
#define PORT_SIZES(host, psx) ((psx) << 16 | (s32) (host))
#define PORT_SIZES_HOST(sizes) ((sizes) & 0xFFFF)
void *port_alloc_sizes(s32 sizes, s32 kind);

#endif /* GAME_HEAP_H */
