/* MechaJudgeLA: a player made of a program, for tests (docs/PORT.md,
   "Missions played to their ends"): only in a build with -DPORT_BOT=ON.  It
   reads the game's variables and gives nothing but pad 1's buttons, which
   --record-input writes down for a build without it. */
#ifndef PORT_BOT_H
#define PORT_BOT_H

#include <stdint.h>

/* --bot PLAN */
void bot_open(const char *path);
/* Pad 1's buttons for the vertical blank that starts; `script` are the
   script's, which are left alone where the plan has nothing to press. */
uint16_t bot_buttons(uint16_t script);
/* --bot-pads: the same for the emulator's next frame, before it runs
   (host_timing_live()); bot_buttons() gives them again at that blank. */
uint16_t bot_decide(uint32_t frame);

#endif
