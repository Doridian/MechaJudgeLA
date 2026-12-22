/* MechaJudgeLA: the state both players' machines must share, digested each
   frame, part by part (docs/NETPLAY.md, "The state's digest").  The same on
   every host given the same game: no addresses, no padding. */
#ifndef NET_STATE_H
#define NET_STATE_H

#include <stdint.h>

/* the state now, as `frame`'s; its parts are kept NET_STATES frames */
#define NET_STATES 256
uint64_t net_state(uint32_t frame);
/* the parts: how many, their names, and a frame's 32-bit digests of them
   (NULL: not kept any more) */
int net_state_parts(void);
const char *net_state_name(int part);
const uint32_t *net_state_of(uint32_t frame);

/* --state-log FILE: each vertical blank's digest */
void net_state_log_open(const char *path);
void net_state_log(void);
/* --memory-log FILE: each vertical blank, all of the game's writable memory
   digested, for builds that lay it out alike (64-bit ones) */
void net_memory_log_open(const char *path);

/* --test-nudge FRAME,rand|player: the state really changed there on this
   machine alone, so that the checks can be seen to fail */
void net_nudge_option(const char *text);
void net_nudge(void);

#endif /* NET_STATE_H */
