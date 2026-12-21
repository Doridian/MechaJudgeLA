/* MechaJudgeLA: the game's allocator (4214's func_80017EBC and its pools)
   and the sanitizers.  Its blocks are cut from one large one, so
   AddressSanitizer would see nothing of a block overrun or used after it
   was freed, and MemorySanitizer nothing of one read before it is written.
   These tell them (port/psyq/libapi.c), and do nothing in other builds. */
#ifndef PORT_HEAP_H
#define PORT_HEAP_H

#include "common.h"

#ifndef __has_feature
#define __has_feature(x) 0
#endif
#if defined(__SANITIZE_ADDRESS__) || __has_feature(address_sanitizer)
#define PORT_HEAP_ASAN 1
#elif __has_feature(memory_sanitizer)
#define PORT_HEAP_MSAN 1
#endif

#if defined(PORT_HEAP_ASAN) || defined(PORT_HEAP_MSAN)
/* bytes no one may use after each block */
#define PORT_HEAP_GUARD 16
/* the `room` bytes from block on: `size` of them are given out */
void port_heap_take(void *block, s32 size, s32 room);
/* and given back */
void port_heap_give(void *block, s32 room);
/* (but for its first `size` bytes, which may still be read) */
void port_heap_keep(void *block, s32 size);
#else
#define PORT_HEAP_GUARD 0
#define port_heap_take(block, size, room)
#define port_heap_give(block, room)
#define port_heap_keep(block, size)
#endif

#endif /* PORT_HEAP_H */
