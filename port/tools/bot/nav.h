/* The ways a walker can go over a mission's ground, for the bot (bot.h). */
#ifndef PORT_BOT_NAV_H
#define PORT_BOT_NAV_H

#include "common.h"
#include "game/object.h"
#include "game/player.h"

#define NAV_STEP 0x1000 /* between two places of the net: half a cell */

/* A way: its places, from the player's to the goal's. */
typedef struct NavPath {
    s32 count;
    s32 jump[4096]; /* 1: a jump leads there from the last */
    UnkStruct_80044610 at[4096];
} NavPath;

/* Forgets the ground (another mission). */
void nav_reset(void);
/* Looks at the ground, the first time of a mission: before the rest. */
void nav_begin(const UnkStruct_80047088 *player);
#define NAV_ANY 0x7FFFFFFF
/* The way from the player to (x, z) at the height y (NAV_ANY: at any), or as
   near as `radius`; where there is
   none, the way to the place reached that is nearest, and 0. */
int nav_find(const UnkStruct_80047088 *player, s32 x, s32 y, s32 z, s32 radius, NavPath *path);
/* Whether it can go straight from one place to another. */
int nav_straight(const UnkStruct_80044610 *from, const UnkStruct_80044610 *to);
/* A place to keep away from: the player was stuck there. */
void nav_avoid(s32 x, s32 z);
/* What stands at a place and stops a player, or NULL. */
UnkStruct_8002AD58 *nav_blocker(s32 x, s32 y, s32 z);
/* Whether a shot from one place gets to the other. */
int nav_sees(const UnkStruct_80044610 *from, const UnkStruct_80044610 *to);
/* For whoever writes a plan: the ground and the last way as a picture. */
void nav_picture(const char *file, const NavPath *path);
/* The same: what stands around the way from one place to another. */
void nav_probe(s32 x, s32 z, s32 h, s32 x1, s32 z1);
/* The kind of ground there. */
s32 nav_kind(const UnkStruct_80044610 *at);
#endif
