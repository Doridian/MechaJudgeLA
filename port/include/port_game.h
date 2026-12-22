/* MechaJudgeLA: what the game's C calls on the port alone, for testing it
   (port/standins/port_game.c, port/tools/port_demos.py). */
#ifndef PORT_GAME_H
#define PORT_GAME_H

#include "common.h"

/* What the game reads before anything has set it: `fixed`, the port's
   value for it, or, with --unset FILE, the next of the values the file gives
   for `what` (lines "WHAT VALUE").  docs/PORT.md, "What was never set". */
s32 port_unset(const char *what, s32 fixed);

/* --game-log FILE: a line for each frame of a match, once its pads and its
   length are known: the match, its frame (both from 1), the vertical
   blank, then in hex what tools/demo_play.py's records() has. */
void port_game_frame(void);

/* A player (0 or 1) for the state's digest (port/net/state.c): where, the
   heading, the health; zeros while there is none.  And player 1 moved a
   little, for --test-nudge: 0 if there is none. */
#define PORT_PLAYER_WORDS 5
void port_game_player(s32 player, s32 out[PORT_PLAYER_WORDS]);
s32 port_game_nudge(void);
/* The mission over, as the game ends it: player 1 has lost Crime War, or
   Precinct Assault's last word was said; 0 if there is no mission. */
s32 port_game_over(void);

/* The random numbers' two states (4214's, private to it), as the log has
   them: each one's place in its sums and the first of these. */
void port_random_state(s32 state[4]);

/* A line in the log: from here on this game isn't the PlayStation's, as it
   did there what the port can't. */
void port_not_the_consoles(const char *why);

#endif
