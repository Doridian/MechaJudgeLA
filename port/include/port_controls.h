/* MechaJudgeLA: the game played with a keyboard and a mouse (docs/PORT.md,
   "Keyboard and mouse"): what the game's C asks of port/standins/controls.c.
   All of it is the game's state, made of its input (port_keys.h) alone, so
   the same on both machines of a match.  While a player has a pad, each of
   these leaves the game as it is. */
#ifndef PORT_CONTROLS_H
#define PORT_CONTROLS_H

#include "common.h"
#include "41EA0.h"
#include "port_keys.h"

/* a function of the port's own in src/, called with pads too: make port-check
   counts the game's functions, and this isn't one (port/host/timing.c) */
#define PORT_UNCOUNTED __attribute__((no_instrument_function))

/* A frame of the game's (menu: of its menus) begins: what came since the
   last is this one's. */
void port_controls_frame(s32 menu);
/* whether player `player` has a keyboard and a mouse now */
s32 port_controls_on(s32 player);
/* its action buttons (UnkStruct_800471C4's unk30); 0: it has a pad */
s32 port_controls_buttons(u32 *buttons, s32 player);

/* The action bits by which the player uses things (func_80055E10): a pad's
   action button, which also slows them down, crouches and transforms; with
   the keys KEYS_ACTION alone, which does nothing else. */
u32 port_controls_use(s32 player, u32 buttons);

/* A mission was loaded, in no time: what is held chose it, and counts once it
   has been let go (as the pads' port_load_held()). */
void port_controls_loaded(void);

/* A frame of the player's motion: the mouse's turn, at once. */
void port_controls_turn(UnkStruct_80047088 *obj);
/* the animation of a walker that stands: 14 or 15 while the mouse turns it,
   else `want` */
s32 port_controls_step(s32 player, s32 want);
/* the hovercraft's speed to the side: as the game has it when it moves
   forward as well */
s32 port_controls_side(s32 player, s32 speed);

/* The view follows at once too, and the mouse tilts it: `base`, the tilt of
   its own place; `fixed`: its heading isn't the player's. */
void port_controls_view(s32 player, s32 base, s32 fixed);
/* a place of the view's, tilted so */
UnkStruct_8009AD08 *port_controls_place(s32 player, UnkStruct_8009AD08 *place);

/* What the player aims at: what is nearest to straight ahead, unless it has
   chosen one itself (port_controls_chose()). */
void port_controls_aim(UnkStruct_80047088 *obj);
void port_controls_chose(UnkStruct_80047088 *obj);
/* where its shots go with nothing to aim at; 0: that isn't shown */
s32 port_controls_sight(UnkStruct_80047088 *obj, UnkStruct_80044610 *at);

/* the menus: what was pressed in this frame, the next letter typed (0: no
   more), and where the mouse points (0: nowhere; moved: since the last
   frame) */
u32 port_controls_pressed(s32 player);
u32 port_controls_held(s32 player);
s32 port_controls_typed(s32 player);
s32 port_controls_pointer(s32 player, s32 *x, s32 *y, s32 *moved);

/* what leaves a movie out, as the pad's buttons (func_8001EF8C()): a click,
   Space or Enter this one, Esc those after it too */
u32 port_controls_skip(s32 player);

/* where the mouse is, down in the picture, for a screen without items; 1:
   it moved there since it was last asked */
s32 port_controls_over(s32 player, s32 *y);

/* A text of the game's that names a pad's buttons, with the keys' names if
   the player has them; or the text itself. */
enum {
    PORT_TEXT_MENU,   /* the font's button signs; START */
    PORT_TEXT_MAP,    /* the map's: START closes it, SELECT opens the menu */
    PORT_TEXT_RESULTS /* START goes on, SELECT ends; both players' */
};
u8 *port_controls_text(s32 player, u8 *text, s32 what);

/* 67EB8's screen "Controller Options" for a player with a keyboard and a
   mouse, in two pages: each action by the game's own word for it, and what is
   on it (keys_screen.c).  How many; 0: the keys aren't known on this machine
   (port_key_name()).  For the picture alone. */
#define PORT_KEYS_LINES 18
#define PORT_KEYS_EACH 5 /* four keys, and the mouse */
typedef struct PortKeysLine {
    s32 page; /* 0: moving; 1: the rest */
    s32 count;
    char action[40];
    char key[PORT_KEYS_EACH][32];
} PortKeysLine;
s32 port_controls_keys(s32 player, PortKeysLine lines[PORT_KEYS_LINES]);

/* 14FA8's: the menu's last line, whether it asks to be sure (0: no; 1: the
   answer is no, 2: yes), and how far from the middle of the view the answers
   part; and that answer set (0: it asks no more) */
s32 port_quit_asked(s32 *part);
void port_quit_answer(s32 answer);

#endif /* PORT_CONTROLS_H */
