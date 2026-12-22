/* MechaJudgeLA: a match of two machines' rules in the game (docs/NETPLAY.md,
   "The rules"; port/standins/match.c).  All of it is the game's state, the
   same on both machines: what this machine alone does about it (its messages,
   its own volume) is port/net/netplay.c's and port/host/ear.c's. */
#ifndef PORT_MATCH_H
#define PORT_MATCH_H

#include "common.h"

/* 1: a match online is on, or what --match-rules plays; 0: the game's own */
extern s32 port_match;
void port_match_begin(void);

/* Whether player 2's controls count: in a mission with two players, and in a
   menu of player 2's own; everywhere else the host chooses. */
s32 port_match_guest(void);
/* (67EB8's: who the front end's menu listens to, its unk5; -1: none is shown) */
s32 port_menu_of(void);

/* where the game is: 'm' in its menu, 'p' in a mission that is played, 0
   between them */
s32 port_match_where(void);

/* Which players have the game stopped by a menu of theirs: 1, 2, 3 both */
s32 port_match_stopped(void);

/* The results: again (14) once both have pressed START, the end (5) if one
   presses SELECT. */
struct UnkStruct_800471C4;
void port_match_ask(struct UnkStruct_800471C4 *own0, struct UnkStruct_800471C4 *own1);
/* who has said so: 1, 2; and 0 when nobody is asked */
s32 port_match_again(void);

/* player `player` ends the match */
void port_match_quit(s32 player);
/* how many times that was, and who the last time */
s32 port_match_quits(s32 *player);

/* The match is over: the game goes to its menu.  Called at each vertical
   blank until it is there (1).  me: this machine's player, whose volumes
   are the game's from then on. */
s32 port_match_leave(s32 me);

/* ---- the volumes, each player's own ----
   The game's three volumes and stereo stay what they are at its start, so
   that a volume of 0, by which the game leaves sounds out, can't change it
   for both; what a player sets is theirs, and only what is written to the
   SPU of their machine follows it. */
/* (which: common.h's PORT_SOUNDS...) */
/* whose menu is being run: 0, 1; -1: none */
extern s32 port_match_menu;
/* 356F8's setters: 1 if it was that player's own that was set (the game's
   stays); its getters: the player's own, or `game` */
s32 port_match_set(s32 which, s32 value);
s32 port_match_get(s32 which, s32 game);
/* a volume the game compares with 0, or plays a sound for the menu at */
s32 port_match_shared(s32 volume);
/* `volume` (the game's, of kind `which`) and side as player `player` hears it */
void port_match_heard(s32 player, s32 which, s32 *volume, s32 *pan);

#endif /* PORT_MATCH_H */
