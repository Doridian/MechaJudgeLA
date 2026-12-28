/* MechaJudgeLA: a player's keyboard and mouse, as the game's side takes them
   (docs/PORT.md, "Keyboard and mouse"): what they ask for, not which keys
   they are.  Sampled once a vertical blank like the pads (port/host/input.c),
   sent in a match online (port/net/netplay.c), written by --record-input and
   read by --input; port/standins/controls.c plays them. */
#ifndef PORT_KEYS_H
#define PORT_KEYS_H

#include <stdint.h>

/* what is held */
enum {
    KEYS_FORWARD = 1 << 0,
    KEYS_BACKWARD = 1 << 1,
    KEYS_STRAFE_LEFT = 1 << 2,
    KEYS_STRAFE_RIGHT = 1 << 3,
    KEYS_TURN_LEFT = 1 << 4,  /* (as a pad's: at the game's rate) */
    KEYS_TURN_RIGHT = 1 << 5,
    KEYS_JUMP = 1 << 6,       /* the hovercraft's brake */
    KEYS_CROUCH = 1 << 7,
    KEYS_WALK = 1 << 8,       /* slowly */
    KEYS_GUN = 1 << 9,
    KEYS_HEAVY = 1 << 10,
    KEYS_SPECIAL = 1 << 11,
    KEYS_TARGET = 1 << 12,    /* the next one */
    KEYS_TRANSFORM = 1 << 13,
    KEYS_CAMERA = 1 << 14,
    KEYS_MAP = 1 << 15,
    KEYS_PAUSE = 1 << 16,
    KEYS_ACTION = 1 << 17,    /* uses what the player is at (a pad's button for it is KEYS_WALK's too) */
    /* the menus', whatever the keys above are set to */
    KEYS_UP = 1 << 18,
    KEYS_DOWN = 1 << 19,
    KEYS_LEFT = 1 << 20,
    KEYS_RIGHT = 1 << 21,
    KEYS_ENTER = 1 << 22,
    KEYS_BACK = 1 << 23,
    KEYS_CLICK = 1 << 24,
    KEYS_ALL = (1 << 25) - 1 /* (netplay.c's keys_packed() has room for these, and no more) */
};

/* who the player's controls are, and what x and y say */
enum {
    KEYS_NONE = 0,  /* a pad: nothing here counts */
    KEYS_LOOK = 1,  /* how far the mouse moved in this vertical blank, to the right and down: 1/16ths of the game's
                       angles (4096 a turn), by which the player turns */
    KEYS_POINT = 2  /* where it points in the menus: in the picture's 320 by 240 (eu, de: 256), the middle of the player's own view
                       at x 160 */
};

#define KEYS_ERASE 8 /* text's: the last letter away */

typedef struct PortKeys {
    uint32_t held;
    int16_t x, y;
    uint8_t mode;
    uint8_t text; /* a letter typed in this vertical blank (its ASCII, a capital one), KEYS_ERASE, or 0 */
} PortKeys;

/* a vertical blank's, both players' (port/standins/controls.c); called for
   every one of them, by port/host/input.c's host_input_poll() */
void port_controls_vblank(const PortKeys keys[2]);
/* the buttons of a pad that the menus and the movies read, active high, as
   port_pad_buttons()'s (after port_controls_vblank()) */
uint16_t port_controls_pad(int player);
/* whether the game is where player `player`'s mouse turns it (else it
   points); split: whether each player has half of the picture there */
int port_controls_look(int player, int *split);
/* whether a name or a password is typed now, so that letters are letters */
int port_controls_typing(int player);

/* What is on a player's actions, for the game's screen about them
   (port/standins/keys_screen.c).  This machine's alone: what the game does
   must not depend on it.  The n-th key (from 0) that does `action` (one bit,
   KEYS_FORWARD to KEYS_ACTION): us, its name on a US keyboard, as --key takes
   it, and own, the one this keyboard has for it (UTF-8).  1; 0: there are no
   more; -1: it isn't known here (the other machine's player in a match
   online, a build without SDL). */
#define PORT_KEY_NAME 32
int port_key_name(int player, uint32_t action, int n, char us[PORT_KEY_NAME], char own[PORT_KEY_NAME]);

#endif /* PORT_KEYS_H */
