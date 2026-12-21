/* MechaJudgeLA: the port's stand-ins (port/standins): C for what src/ has
   no C of (docs/PORT.md, "What is missing").  Each is weak: the game's own
   C takes its place in the link as soon as src/ has it. */
#ifndef PORT_STANDIN_H
#define PORT_STANDIN_H

#define STANDIN __attribute__((weak))

#endif /* PORT_STANDIN_H */
