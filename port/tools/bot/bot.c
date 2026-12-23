/* The player made of a program (bot.h): a plan, one order after the other,
   and what it does by itself on the way: it finds its way over the ground
   (nav.c), shoots at what is of another side and in sight, and gets loose
   where it is stuck.

   A plan's lines (# starts a comment; places are the ground's, 256 to a unit
   as in the mission's files' records shifted down by 8):

     mission NAME            waits until that mission is played
     go X Z [R] [@H]         goes there, R around it (32: a cell of the
                             ground), at the height H where it has several
     walk X Z [R]            straight there, without looking (4 around it)
     ... else NAME           (go, use, walk, jump) if it can't be done, on from
                             the mark NAME
     jump X Z [@H]           turns to it, then jumps that way
     use X Z [R]             the same, then taps the action button there
     kill KEY...             the actors of that number (their record's), one
                             after the other: waits for one that isn't there yet
     hunt KEY G N OP X       as kill, those that come after it too, until so
     until V|C|T|G N OP X    waits for one of the mission's variables
                             (tools/rpn.py), going on with what is near
     if V|C|T|G N OP X       the next order only if it is so
     heal N                  goes to the crates with health it can get to
                             while it has less than N in 100
     skip KEY                a crate it doesn't go to; 0: to all again
     save N M                N shots of the heavy weapon and M of the special
                             one kept for later
     fire KEY                shoots at it from where it is until it is gone
     wait N                  so many vertical blanks
     tap BUTTON... [N]       held for 8 blanks, then N (60) without
     hold BUTTON... N        held for N blanks
     peace, war, stand       it does not stop to fight; it does (as it begins);
                             it does and stays where it is when it shoots
                             (stand N: a step aside and back every N blanks)
     mark NAME               a moment to compare the run at (bot_play.py)
     again NAME              from then on, where a death isn't the end (Precinct
                             Assault): on from the mark NAME, in its base again
     roam N                  N blanks from one actor to another, whichever, as
                             often as it dies (pads that see much of a mission)
     end won|lost            waits until the mission is over, and it has to be so

   The run ends with the plan, with status 0; with 5 when an order takes too
   long or the mission ends otherwise than it should. */
#include <errno.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "14FA8.h"
#include "1ADB4.h"
#include "41EA0.h"
#include "4214.h"
#include "51FD8.h"
#include "670C4.h"
#include "bot.h"
#include "game/model.h"
#include "game/object.h"
#include "game/player.h"
#include "game_vars.h"
#include "gte_macros.h"
#include "host.h"
#include "nav.h"
#include "port.h"

enum {
    SELECT = 1 << 0, START = 1 << 3, UP = 1 << 4, RIGHT = 1 << 5, DOWN = 1 << 6, LEFT = 1 << 7, L2 = 1 << 8,
    R2 = 1 << 9, L1 = 1 << 10, R1 = 1 << 11, TRIANGLE = 1 << 12, CIRCLE = 1 << 13, CROSS = 1 << 14, SQUARE = 1 << 15
};
/* the game's own names for them, its first controls */
enum { GUN = SQUARE, HEAVY = CROSS, SPECIAL = CIRCLE, JUMP = TRIANGLE, TARGET = R1, ACTION = L1, JINK_LEFT = L2, JINK_RIGHT = R2 };
enum { PLAYING = 4, SCORES = 13 }; /* D_8009FA00 */
extern s32 D_8009F9C4; /* 14FA8's: the menus are played */
enum { THINK = 4 };   /* blanks between two looks at the game */

static const struct {
    const char *name;
    uint16_t bit;
} button_names[] = {
    { "SELECT", SELECT }, { "START", START }, { "UP", UP }, { "RIGHT", RIGHT }, { "DOWN", DOWN }, { "LEFT", LEFT },
    { "L2", L2 }, { "R2", R2 }, { "L1", L1 }, { "R1", R1 }, { "TRIANGLE", TRIANGLE }, { "CIRCLE", CIRCLE },
    { "CROSS", CROSS }, { "SQUARE", SQUARE },
};

typedef enum Kind { MISSION, GO, WALK, LEAP, USE, HEAL, SKIP, KILL, FIRE, HUNT, UNTIL, IF, WAIT, TAP, HOLD, PEACE, WAR, STAND, MARK, SAVE, AGAIN, ROAM, END } Kind;
static const char *const kinds[] = { "mission", "go", "walk", "jump", "use", "heal", "skip", "kill", "fire", "hunt", "until", "if", "wait", "tap", "hold", "peace", "war", "stand", "mark", "save", "again", "roam", "end" };

typedef struct Order {
    Kind kind;
    s32 line;
    s32 n[16];
    s32 count;
    char what[16]; /* a mission's name; V, C, T or G; won, lost */
    char op[3];
    s32 height; /* @H */
    char other[16]; /* else NAME */
    uint16_t buttons;
} Order;

static const char *plan_path;
static uint32_t now; /* the vertical blank the buttons are for */
static Order *plan;
static s32 order_count, order_at;
static uint32_t order_began;
static s32 order_step; /* what the order itself counts */
static u8 warlike = 1;
static s32 saved[2]; /* shots to keep: heavy, special */
static u8 kill_seen; /* whether the actor to kill was there */
static uint32_t kill_since;

static NavPath path;
static s32 path_at;
static uint32_t path_made;
static s32 path_x, path_z;
static uint32_t stuck_at;
static UnkStruct_80044610 jump_to;
static u8 jumped;
static s32 health_was;
static u8 path_ok;
static s32 lost; /* how often in a row there was no way */
static s32 mapped = -1;

static uint16_t held;
static uint32_t jump_until, free_until, free_buttons, moved_at;
static UnkStruct_80044610 moved_from;

static UnkStruct_8002AD58 *foe;
static s32 foe_id, foe_health;
static u8 standing;
static s32 weave;    /* standing, it steps aside and back every so many blanks */
static s32 reach = 0xB400;
static u32 variant; /* $BOT_VARIANT: another of the ways to play the same plan */
static uint32_t foe_since;
enum { SPARED = 64 };
static struct {
    s32 id;
    uint32_t until;
} spared[SPARED];

static void fail(const char *fmt, ...) __attribute__((format(printf, 1, 2), noreturn));
static void fail(const char *fmt, ...) {
    va_list ap;
    UnkStruct_80047088 *p = D_8009FA58[0];

    fflush(stdout);
    fprintf(stderr, "bot: blank %u, %s:%d: ", now, plan_path, order_at < order_count ? plan[order_at].line : 0);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    if (p != NULL && D_8009FA00 == PLAYING) {
        fprintf(stderr, " (at %d %d, health %d of %d)", p->unk0.unk28.unk4.unk24.unk0 >> 8,
                p->unk0.unk28.unk4.unk24.unk8 >> 8, p->unk0.unk1C, p->unk0.unk1E);
    }
    fputc('\n', stderr);
    exit(5);
}

static uint16_t button(const char *name) {
    size_t i;

    for (i = 0; i < sizeof(button_names) / sizeof(button_names[0]); i++) {
        if (strcmp(name, button_names[i].name) == 0) {
            return button_names[i].bit;
        }
    }
    return 0;
}

void bot_open(const char *file) {
    FILE *f = fopen(file, "r");
    char text[512];
    s32 line = 0;

    plan_path = file;
    reach = getenv("BOT_REACH") != NULL ? atoi(getenv("BOT_REACH")) << 8 : reach;
    variant = getenv("BOT_VARIANT") != NULL ? (u32) atoi(getenv("BOT_VARIANT")) : 0;
    if (f == NULL) {
        port_fatal("%s: %s\n", file, strerror(errno));
    }
    while (fgets(text, sizeof(text), f) != NULL) {
        Order o;
        char *word;
        size_t k;
        s32 least = 0, most = 0;

        line++;
        text[strcspn(text, "#\r\n")] = '\0';
        if ((word = strtok(text, " \t")) == NULL) {
            continue;
        }
        memset(&o, 0, sizeof(o));
        o.line = line;
        o.height = NAV_ANY;
        for (k = 0; k < sizeof(kinds) / sizeof(kinds[0]) && strcmp(kinds[k], word) != 0; k++) {
        }
        if (k == sizeof(kinds) / sizeof(kinds[0])) {
            port_fatal("%s:%d: no order \"%s\"\n", file, line, word);
        }
        o.kind = (Kind) k;
        switch (o.kind) {
        case MISSION: case END: case UNTIL: case IF: case MARK: case AGAIN:
            word = strtok(NULL, " \t");
            snprintf(o.what, sizeof(o.what), "%s", word ? word : "");
            least = most = o.kind == UNTIL || o.kind == IF ? 2 : 0;
            break;
        case HUNT:
            word = strtok(NULL, " \t");
            o.n[2] = word ? (s32) strtol(word, NULL, 0) : 0;
            word = strtok(NULL, " \t");
            snprintf(o.what, sizeof(o.what), "%s", word ? word : "");
            least = most = 2;
            break;
        case SAVE: least = most = 2; break;
        case STAND: most = 1; break;
        case GO: case WALK: case LEAP: case USE: least = 2; most = 3; break;
        case KILL: least = 1; most = 16; break;
        case FIRE: case SKIP: least = most = 1; break;
        case WAIT: case HOLD: case HEAL: case ROAM: least = most = 1; break;
        case TAP: most = 1; break;
        case PEACE: case WAR: break;
        }
        while ((word = strtok(NULL, " \t")) != NULL) {
            char *end;
            long n = strtol(word, &end, 0);

            if (strcmp(word, "else") == 0 && (word = strtok(NULL, " \t")) != NULL) {
                snprintf(o.other, sizeof(o.other), "%s", word);
            } else if (*word == '@') {
                o.height = (s32) strtol(word + 1, NULL, 0) << 8;
            } else if (*end == '\0' && o.count < 16) {
                o.n[o.count++] = (s32) n;
            } else if ((o.kind == TAP || o.kind == HOLD) && button(word)) {
                o.buttons |= button(word);
            } else if ((o.kind == UNTIL || o.kind == IF || o.kind == HUNT) && strlen(word) < sizeof(o.op) && !o.op[0]) {
                strcpy(o.op, word);
            } else {
                port_fatal("%s:%d: %s: %s?\n", file, line, kinds[o.kind], word);
            }
        }
        if (o.count < least || o.count > most || ((o.kind == TAP || o.kind == HOLD) && !o.buttons)) {
            port_fatal("%s:%d: %s: not what it takes\n", file, line, kinds[o.kind]);
        }
        plan = realloc(plan, (size_t) (order_count + 1) * sizeof(*plan));
        if (plan == NULL) {
            port_fatal("out of memory\n");
        }
        plan[order_count++] = o;
    }
    fclose(f);
}

static int in_mission(void) {
    return D_8009F9C4 == 0 && D_8009FA00 == PLAYING && D_8009FA58[0] != NULL && D_8009FA50 > 1;
}

static int holds(const Order *o) {
    s32 v = 0;

    switch (o->what[0]) {
    case 'V': v = ((const s32 *) D_8009FA94)[o->n[0]]; break;
    case 'C': v = *D_8009FA94->unkE4[o->n[0]]; break;
    case 'T': v = D_8009F9A4[o->n[0]] / 5; break;
    case 'G': v = D_8009FAD4[o->n[0]]; break;
    default: fail("%s: V, C, T or G", o->what);
    }
    return strcmp(o->op, "==") == 0 ? v == o->n[1] : strcmp(o->op, "!=") == 0 ? v != o->n[1]
         : strcmp(o->op, ">=") == 0 ? v >= o->n[1] : strcmp(o->op, "<=") == 0 ? v <= o->n[1]
         : strcmp(o->op, ">") == 0 ? v > o->n[1] : v < o->n[1];
}

static s32 distance(const UnkStruct_80044610 *a, const UnkStruct_80044610 *b) {
    return (s32) hypot(a->unk0 - b->unk0, a->unk8 - b->unk8);
}

/* The heading from one place to another, 4096 around. */
static s32 heading(const UnkStruct_80044610 *a, const UnkStruct_80044610 *b) {
    return (s32) lround(atan2(b->unk0 - a->unk0, b->unk8 - a->unk8) * 2048 / 3.14159265358979) & 0xFFF;
}

static s32 turn_to(const UnkStruct_80047088 *p, s32 want) {
    return (((want - p->unkB0) & 0xFFF) ^ 0x800) - 0x800;
}

/* ---- fighting ---- */

static int is_spared(s32 id) {
    s32 i;

    for (i = 0; i < SPARED; i++) {
        if (spared[i].id == id && spared[i].until > now) {
            return 1;
        }
    }
    return 0;
}

static void spare(s32 id, uint32_t blanks) {
    s32 i, oldest = 0;

    for (i = 0; i < SPARED; i++) {
        if (spared[i].id == id) {
            oldest = i;
            break;
        }
        if (spared[i].until < spared[oldest].until) {
            oldest = i;
        }
    }
    spared[oldest].id = id;
    spared[oldest].until = now + blanks;
}

static int can_be_hit(const UnkStruct_80047088 *p, const UnkStruct_8002AD58 *a) {
    return a->unk8 > 0 && a->unk18 != p->unk0.unk18 && !(a->unk24 & 0x20085) && a->unk1C >= 0;
}

/* The kinds that shoot. */
static int is_armed(s32 kind) {
    switch (kind) {
    case 5: case 6: case 8: case 9: case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x21:
    case 0x24: case 0x26:
        return 1;
    }
    return 0;
}

static int in_sight(const UnkStruct_80047088 *p, const UnkStruct_8002AD58 *a) {
    UnkStruct_80044610 eye = p->unk0.unk28.unk4.unk24;

    eye.unk4 += 0xA00;
    if (nav_sees(&eye, &a->unk28.unk34)) {
        return 1;
    }
    eye.unk4 += 0xE00;
    return nav_sees(&eye, &a->unk28.unk34);
}

static UnkStruct_8002AD58 *nearest_foe(const UnkStruct_80047088 *p, s32 range) {
    UnkStruct_8002AD58 *a, *best = NULL;

    for (a = D_8009FA40; a != NULL; a = a->unk0) {
        s32 d;

        if (!is_armed(a->unk16) || !can_be_hit(p, a) || is_spared(a->unk8)) {
            continue;
        }
        d = distance(&p->unk0.unk28.unk4.unk24, &a->unk28.unk34);
        if (d < range && in_sight(p, a)) {
            best = a;
            range = d;
        }
    }
    return best;
}

/* Faces it and shoots.  1 while that is what the pads are for. */
static uint16_t shoot(const UnkStruct_80047088 *p, const UnkStruct_8002AD58 *a) {
    const UnkStruct_800471C4 *own = p->unkAC;
    s32 turn = turn_to(p, heading(&p->unk0.unk28.unk4.unk24, &a->unk28.unk34));
    s32 d = distance(&p->unk0.unk28.unk4.unk24, &a->unk28.unk34);
    uint16_t b = 0;

    if (abs(turn) > 0x18) {
        b |= turn > 0 ? RIGHT : LEFT;
    }
    if (abs(turn) < 0x180) {
        if (own->unk6C != a && (now / THINK) % 4 == 0) {
            b |= TARGET;
        }
        b |= GUN;
        if (own->unk84[1] + own->unk84[4] > saved[0] && a->unk1C > 40) {
            b |= HEAVY;
        }
        if (own->unk84[2] + own->unk84[5] > saved[1] && a->unk1C > 150 && (now / THINK) % 8 == 0) {
            b |= SPECIAL;
        }
    }
    if (d < 0x18000 && (!standing || weave > 0)) { /* aside, one way or the other, but not off a roof; or up */
        const s32 first = (now / (standing ? (u32) weave : 90 + variant * 7)) & 1;
        const s32 step = standing ? 0x1800 : 0x3000;
        s32 i;

        for (i = 0; i < 2; i++) {
            const s32 left = first ^ i;
            const double angle = (p->unkB0 + (left ? -0x400 : 0x400)) * 3.14159265358979 / 2048;
            UnkStruct_80044610 side = p->unk0.unk28.unk4.unk24;

            side.unk0 += (s32) (sin(angle) * step);
            side.unk8 += (s32) (cos(angle) * step);
            if (nav_straight(&p->unk0.unk28.unk4.unk24, &side)) {
                b |= left ? JINK_LEFT : JINK_RIGHT;
                break;
            }
        }
        if (i == 2 && !standing && now % 90 < 20) {
            b |= JUMP;
        }
    }
    return b;
}

static uint16_t fight(const UnkStruct_80047088 *p, s32 range) {
    if (foe != NULL && (foe->unk8 != foe_id || !can_be_hit(p, foe) || !in_sight(p, foe) ||
                        distance(&p->unk0.unk28.unk4.unk24, &foe->unk28.unk34) > range + 0x4000)) {
        foe = NULL;
    }
    if (foe == NULL) {
        foe = nearest_foe(p, range);
        if (foe == NULL) {
            return 0;
        }
        foe_id = foe->unk8;
        foe_health = foe->unk1C;
        foe_since = now;
    }
    if (foe->unk1C < foe_health) {
        foe_health = foe->unk1C;
        foe_since = now;
    } else if (now - foe_since > 150) { /* (nothing gets there) */
        spare(foe->unk8, 3600);
        foe = NULL;
        return 0;
    }
    return shoot(p, foe);
}

/* ---- going ---- */

static uint16_t steer(const UnkStruct_80047088 *p, const UnkStruct_80044610 *to) {
    s32 turn = turn_to(p, heading(&p->unk0.unk28.unk4.unk24, to));
    uint16_t b = 0;

    if (abs(turn) > 0x20) {
        b |= turn > 0 ? RIGHT : LEFT;
    }
    if (abs(turn) < 0x200) {
        b |= UP;
    }
    return b;
}

/* 1 when it is there. */
static int go(const UnkStruct_80047088 *p, s32 x, s32 y, s32 z, s32 radius, uint16_t *buttons) {
    const UnkStruct_80044610 *at = &p->unk0.unk28.unk4.unk24;
    UnkStruct_8002AD58 *in_way;
    s32 k, last;

    if (abs(at->unk0 - x) <= radius && abs(at->unk8 - z) <= radius && (y == NAV_ANY || abs(at->unk4 - y) < 0x800)) {
        return 1;
    }
    if (jump_until > now) {
        const s32 ahead = abs(turn_to(p, heading(at, &jump_to)));

        *buttons |= jump_until - now > 40 ? JUMP : 0;
        /* (it goes on for a while, and what it jumps on may be small) */
        *buttons |= distance(at, &jump_to) > 0xC00 && ahead < 0x400 ? UP : distance(at, &jump_to) > 0x600 && ahead > 0x400 ? DOWN : 0;
        return 0;
    }
    if (jumped) {
        jumped = 0;
        if (abs(jump_to.unk4 - at->unk4) > 0x800) { /* (not that way again) */
            nav_avoid(jump_to.unk0, jump_to.unk8);
            nav_avoid(jump_to.unk0, jump_to.unk8);
            path.count = 0;
        }
    }
    if (free_until > now) {
        *buttons |= (uint16_t) free_buttons;
        return 0;
    }
    if (path.count == 0 || abs(path_x - x) > radius || abs(path_z - z) > radius || now - path_made > 600) {
        path_ok = (u8) nav_find(p, x, y, z, radius / 2 > 0x800 ? radius / 2 : 0x800, &path);
        path_at = 0;
        path_made = now;
        lost = path_ok ? 0 : lost + 1;
        if (lost == 25 && (plan[order_at].kind == GO || plan[order_at].kind == USE)) {
            fail("no way to %d %d", x >> 8, z >> 8);
        }
        path_x = x;
        path_z = z;
        port_log("bot: blank %u: from %d %d (0x%x) to %d %d: %d places%s\n", now, at->unk0 >> 8, at->unk8 >> 8,
                 at->unk4, x >> 8, z >> 8, path.count, path_ok ? "" : ", not all the way");
        if (getenv("BOT_MAP") != NULL && !path_ok && mapped != order_at) { /* (for whoever writes a plan) */
            mapped = order_at;
            nav_picture(getenv("BOT_MAP"), &path);
        }
        if (path.count == 0) {
            path.count = 1;
            path.at[0].unk0 = x;
            path.at[0].unk4 = at->unk4;
            path.at[0].unk8 = z;
            path.jump[0] = 0;
        }
        if (!path_ok && path.count == 1) {
            path_made -= 500;
        }
        moved_at = now;
        moved_from = *at;
    }
    /* the farthest place on it that it can go straight to */
    last = path_at + 24 < path.count ? path_at + 24 : path.count - 1;
    for (k = path_at + 1; k <= last && !path.jump[k]; k++) {
    }
    for (k--; k > path_at; k--) {
        if (nav_straight(at, &path.at[k])) {
            path_at = k;
            break;
        }
    }
    /* past a place it jumped or fell over */
    for (k = path_at + 1; k <= path_at + 3 && k < path.count && !path.jump[k]; k++) {
        if (hypot(path.at[k].unk0 - at->unk0, path.at[k].unk8 - at->unk8) < 0x1000 && abs(path.at[k].unk4 - at->unk4) < 0x300 &&
            abs(path.at[path_at].unk4 - at->unk4) > 0x600) {
            path_at = k;
        }
    }
    if (hypot(path.at[path_at].unk0 - at->unk0, path.at[path_at].unk8 - at->unk8) < 0x700 && path_at + 1 < path.count) {
        if (path.jump[path_at + 1]) {
            s32 turn = turn_to(p, heading(at, &path.at[path_at + 1]));

            if (abs(turn) > 0x40) {
                *buttons |= turn > 0 ? RIGHT : LEFT;
                return 0;
            }
            port_log("bot: blank %u: jumps at %d %d (0x%x) to %d %d (0x%x)\n", now, at->unk0 >> 8, at->unk8 >> 8, at->unk4,
                     path.at[path_at + 1].unk0 >> 8, path.at[path_at + 1].unk8 >> 8, path.at[path_at + 1].unk4);
            jump_until = now + 70;
            jump_to = path.at[path_at + 1];
            jumped = 1;
            *buttons |= UP | JUMP;
            path_at++;
            return 0;
        }
        path_at++;
    }
    *buttons |= steer(p, &path.at[path_at]);
    /* what can be shot out of the way */
    in_way = nav_blocker(path.at[path_at].unk0, path.at[path_at].unk4, path.at[path_at].unk8);
    if (in_way != NULL && in_way->unk8 > 0 && in_way->unk18 != p->unk0.unk18 && !(in_way->unk24 & 0x80)) {
        *buttons |= GUN;
        if (abs(turn_to(p, heading(at, &in_way->unk28.unk34))) < 0x200 &&
            distance(at, &in_way->unk28.unk34) - in_way->unk28.unk40 < 0x6000) {
            *buttons = shoot(p, in_way);
        }
    }
    if (hypot(moved_from.unk0 - at->unk0, moved_from.unk8 - at->unk8) > 0x800) {
        moved_from = *at;
        moved_at = now;
    } else if (now - moved_at > 120) {
        static s32 tries;
        static const uint16_t loose[4] = { DOWN | JINK_LEFT, UP | JUMP, DOWN | JINK_RIGHT, UP | JINK_LEFT };

        port_log("bot: blank %u: stuck at %d %d (0x%x), on the way to %d %d (0x%x)\n", now, at->unk0 >> 8,
                 at->unk8 >> 8, at->unk4, path.at[path_at].unk0 >> 8, path.at[path_at].unk8 >> 8, path.at[path_at].unk4);
        if (now - stuck_at < 600) { /* (another way first, then any) */
            nav_avoid(path.at[path_at].unk0, path.at[path_at].unk8);
            free_buttons = loose[tries++ & 3] | GUN;
            free_until = now + 40;
        }
        stuck_at = now;
        moved_at = now;
        path.count = 0;
    }
    return 0;
}

/* ---- what crates give (kind 0x20: 1ADB4's func_80030960) ---- */

static const UnkStruct_80030960 *crate;
static s32 skipped[8], skip_count; /* the plan's `skip`: their keys */
static s32 crate_id;
static uint32_t crate_until, crate_looked;

static int gives(const UnkStruct_8002AD58 *a, s32 what) {
    const UnkStruct_80030960 *c = (const UnkStruct_80030960 *) a;
    s32 i;

    for (i = 0; i < skip_count; i++) {
        if (a->unk14 == skipped[i]) {
            return 0;
        }
    }
    return a->unk8 > 0 && a->unk16 == 0x20 && (c->unkBD == 0 || c->unkBD == 2) && (c->unkB4 & what) && !(a->unk24 & 0x20) &&
           !is_spared(a->unk8);
}

/* The way to a crate when health or shots are short; 0: nothing to do there. */
static int supply(const UnkStruct_80047088 *p, s32 wanted, uint16_t *buttons) {
    const UnkStruct_80044610 *at = &p->unk0.unk28.unk4.unk24;
    const s32 health = p->unk0.unk1C * 100 / p->unk0.unk1E;
    s32 what = 0;

    if (crate != NULL && (crate->unk0.unk8 != crate_id || !gives(&crate->unk0, -1) || now > crate_until)) {
        if (crate->unk0.unk8 == crate_id && now > crate_until) {
            spare(crate_id, 6000);
        }
        crate = NULL;
        path.count = 0;
    }
    if (crate == NULL && now - crate_looked >= 120) {
        const UnkStruct_8002AD58 *a, *best = NULL;
        s32 range = health < 30 || wanted > 60 ? 0x100000 : 0x60000;

        crate_looked = now;
        what |= health < wanted ? 0x20000 : 0;
        what |= p->unkAC->unk84[1] + p->unkAC->unk84[4] < 20 ? 2 : 0;
        for (a = D_8009FA40; what && a != NULL; a = a->unk0) {
            if (gives(a, what)) {
                s32 d = distance(at, &a->unk28.unk34);

                if (d < range) {
                    static NavPath way;

                    if (nav_find(p, a->unk28.unk34.unk0, NAV_ANY, a->unk28.unk34.unk8, 0x1800, &way) && way.count * 0x1000 < range * 2) {
                        best = a;
                        range = d;
                    } else {
                        port_log("bot: blank %u: no way to crate %d at %d %d, %d places\n", now, a->unk14, a->unk28.unk34.unk0 >> 8,
                                 a->unk28.unk34.unk8 >> 8, way.count);
                        spare(a->unk8, 1200);
                    }
                }
            }
        }
        if (best != NULL) {
            crate = (const UnkStruct_80030960 *) best;
            crate_id = best->unk8;
            crate_until = now + 1800;
            path.count = 0;
            port_log("bot: blank %u: health %d, to crate %d at %d %d\n", now, p->unk0.unk1C, best->unk14,
                     best->unk28.unk34.unk0 >> 8, best->unk28.unk34.unk8 >> 8);
        }
    }
    if (crate == NULL) {
        return 0;
    }
    if (crate->unkBD == 2 && distance(at, &crate->unk0.unk28.unk34) < 0x3800) { /* (it gives when asked) */
        *buttons = steer(p, &crate->unk0.unk28.unk34) | (now % 20 < 8 ? ACTION : 0);
        return 1;
    }
    if (go(p, crate->unk0.unk28.unk34.unk0, NAV_ANY, crate->unk0.unk28.unk34.unk8, 0x1000, buttons)) {
        *buttons = crate->unkBD != 5 ? steer(p, &crate->unk0.unk28.unk34) : 0;
    }
    return 1;
}

static UnkStruct_8002AD58 *find_actor(s32 key) {
    UnkStruct_8002AD58 *a;

    for (a = D_8009FA40; a != NULL; a = a->unk0) {
        if (a->unk14 == key && a->unk8 > 0) {
            return a;
        }
    }
    return NULL;
}

static void next_order(void) {
    order_at++;
    order_began = now;
    order_step = 0;
    kill_seen = 0;
    lost = 0;
    kill_since = now;
    path.count = 0;
    foe = NULL;
    crate = NULL;
    if (order_at < order_count) {
        port_log("bot: blank %u: line %d, %s\n", now, plan[order_at].line, kinds[plan[order_at].kind]);
    }
}

/* An actor to go to next, any that stands on the map. */
static const UnkStruct_8002AD58 *somewhere(void) {
    static u32 seed;
    const UnkStruct_8002AD58 *a, *best = NULL;
    s32 n = 0;

    seed = seed == 0 ? variant + 1 : seed;
    for (a = D_8009FA40; a != NULL; a = a->unk0) {
        if (a->unk8 > 0 && a->unk28.unk34.unk0 > 0 && a->unk28.unk34.unk8 > 0) {
            seed = seed * 1103515245 + 12345;
            n++;
            best = (seed >> 16) % (u32) n == 0 ? a : best;
        }
    }
    return best;
}

static void go_on_from(const char *mark) {
    s32 i;

    for (i = 0; i < order_count && (plan[i].kind != MARK || strcmp(plan[i].what, mark) != 0); i++) {
    }
    if (i == order_count) {
        fail("no mark %s", mark);
    }
    order_at = i;
    next_order();
}

/* The order can't be done: on from the mark it names, if it does. */
static int otherwise(const Order *o) {
    static s32 times;

    if (!o->other[0]) {
        return 0;
    }
    if (++times > 20) {
        fail("that often?");
    }
    go_on_from(o->other);
    return 1;
}

static const char *again_at; /* the mark to go on from after a death */
static u8 was_dead;

static uint16_t follow_plan(void) {
    const Order *o;
    UnkStruct_80047088 *p;
    UnkStruct_8002AD58 *a;
    uint16_t b = 0, f;
    uint32_t t;
    int lose;

again:
    if (order_at == order_count) {
        printf("bot: %s: done at blank %u\n", plan_path, now);
        exit(0);
    }
    o = &plan[order_at];
    t = now - order_began;
    switch (o->kind) {
    case PEACE: case WAR: case STAND:
        warlike = o->kind != PEACE;
        standing = o->kind == STAND;
        weave = o->n[0];
        next_order();
        goto again;
    case SKIP:
        if (skip_count == sizeof(skipped) / sizeof(skipped[0])) {
            fail("skips too many");
        }
        skipped[skip_count++] = o->n[0];
        if (o->n[0] == 0) {
            skip_count = 0;
        }
        next_order();
        goto again;
    case SAVE:
        saved[0] = o->n[0];
        saved[1] = o->n[1];
        next_order();
        goto again;
    case AGAIN:
        again_at = o->what;
        next_order();
        goto again;
    case MARK:
        printf("bot: blank %u: mark %s\n", now, o->what);
        next_order();
        goto again;
    case WAIT:
        if (t == 0 && getenv("BOT_PROBE")) {
            int q[4];
            sscanf(getenv("BOT_PROBE"), "%d %d %d %d", q, q + 1, q + 2, q + 3);
            nav_probe(q[0] << 8, q[1] << 8, D_8009FA58[0]->unk0.unk28.unk4.unk24.unk4, q[2] << 8, q[3] << 8);
        }
        if (t >= (uint32_t) o->n[0]) {
            next_order();
            goto again;
        }
        return 0;
    case TAP: case HOLD:
        if (t < (uint32_t) (o->kind == TAP ? 4 : o->n[0])) {
            return o->buttons;
        }
        if (o->kind == TAP && t < (uint32_t) (4 + (o->count ? o->n[0] : 60))) {
            return 0;
        }
        next_order();
        goto again;
    case MISSION:
        if (in_mission() && D_8009FAA4 > 60) {
            if (strncmp(D_8009B300, o->what, strlen(o->what)) != 0) {
                fail("%s is played, not %s", D_8009B300, o->what);
            }
            nav_reset();
            printf("bot: blank %u: mark begun\n", now);
            port_log("bot: difficulty %d (0 hard, 1 normal, 2 easy)\n", D_8009FA94->unk8);
            next_order();
            goto again;
        }
        if (t > 20000) {
            fail("no mission: %d %d, clock %d", D_8009F9C4, D_8009FA00, D_8009FAA4);
        }
        return 0;
    case END:
        /* (D_8009FA94's unk10: 0 won, 1 lost, 14FA8's func_80025B7C; until then 1) */
        if (D_8009FA00 == PLAYING) {
            if (t > (strcmp(o->what, "lost") == 0 ? 60000 : 3600)) {
                if (again_at == NULL || strcmp(o->what, "lost") == 0) {
                    fail("the mission goes on");
                }
                go_on_from(again_at);
                goto again;
            }
            if (strcmp(o->what, "lost") == 0) { /* (it only waits for it) */
                return 0;
            }
            break;
        }
        if (order_step++ < 60) {
            return 0;
        }
        /* (a match's results: 14FA8's func_80028164) */
        lose = D_8009FA00 == SCORES ? D_8009FA94->unk40 == D_8009FA94->unk44 : D_8009FA94->unk10 != 0;
        if (lose != (strcmp(o->what, "lost") == 0)) {
            fail("the mission ended with %d", lose);
        }
        printf("bot: blank %u: %s %s\n", now, D_8009B300, o->what);
        next_order();
        goto again;
    case ROAM:
        if (t >= (uint32_t) o->n[0]) {
            next_order();
            goto again;
        }
        if (!in_mission() || D_8009FA58[0]->unk0.unk1C <= 0) {
            path.count = 0;
            return t % 100 < 4 && D_8009FA00 != PLAYING ? CROSS : 0;
        }
        break;
    default:
        break;
    }
    if (!in_mission()) { /* (won on the way, or not) */
        while (order_at < order_count && plan[order_at].kind != END) {
            order_at++;
        }
        if (order_at < order_count) {
            order_began = now;
            order_step = 0;
            goto again;
        }
    }
    if (!in_mission()) {
        fail("the mission is over (%d)", D_8009FA00);
    }
    if (t > 18000 && o->kind != ROAM) {
        fail("%s takes too long", kinds[o->kind]);
    }
    p = D_8009FA58[0];
    nav_begin(p);
    if (p->unk0.unk1C <= 0 || (p->unk0.unk24 & 0x1000000)) {
        if (again_at != NULL) {
            if (!was_dead) {
                port_log("bot: blank %u: dead\n", now);
            }
            was_dead = 1;
            return 0;
        }
        if (o->kind != ROAM && (o->kind != END || strcmp(o->what, "lost") != 0)) {
            fail("dead");
        }
        return 0;
    }
    if (was_dead) {
        was_dead = 0;
        go_on_from(again_at);
        goto again;
    }
    if (p->unk0.unk1C < health_was - 20) {
        port_log("bot: blank %u: hit for %d at %d %d, foe %d kind 0x%x\n", now, health_was - p->unk0.unk1C,
                 p->unk0.unk28.unk4.unk24.unk0 >> 8, p->unk0.unk28.unk4.unk24.unk8 >> 8, foe != NULL ? foe->unk14 : 0,
                 foe != NULL ? foe->unk16 : 0);
    }
    health_was = p->unk0.unk1C;
    if (t % 600 < THINK) {
        port_log("bot: blank %u: at %d %d (0x%x, kind %d%s) health %d, ammunition %d %d %d, points %d\n", now,
                 p->unk0.unk28.unk4.unk24.unk0 >> 8, p->unk0.unk28.unk4.unk24.unk8 >> 8, p->unk0.unk28.unk4.unk24.unk4,
                 nav_kind(&p->unk0.unk28.unk4.unk24), p->unkAC->unkAD ? ", hovering" : "", p->unk0.unk1C, p->unkAC->unk84[0], p->unkAC->unk84[1], p->unkAC->unk84[2], ((const s32 *) D_8009FA94)[25]);
    }
    if (getenv("BOT_WATCH") != NULL && t % 120 < THINK) { /* (for whoever writes a plan) */
        const s32 key = atoi(getenv("BOT_WATCH"));
        const UnkStruct_8002AD58 *w;

        for (w = D_8009FA40; w != NULL; w = w->unk0) {
            if (w->unk14 == key && w->unk8 > 0) {
                port_log("bot: blank %u: %d is at %d %d (0x%x), health %d, flags 0x%x\n", now, key, w->unk28.unk34.unk0 >> 8,
                         w->unk28.unk34.unk8 >> 8, w->unk28.unk34.unk4, w->unk1C, w->unk24);
            }
        }
    }
    if (p->unkAC->unkAD != 0 && p->unkAC->unkC0 == 0 && now % 180 < THINK) {
        return ACTION | TARGET; /* on its feet: it begins some missions hovering */
    }
    if (o->kind == IF) {
        if (!holds(o)) {
            next_order();
        }
        next_order();
        goto again;
    }
    if ((o->kind == UNTIL || o->kind == HUNT) && holds(o)) {
        next_order();
        goto again;
    }
    if (o->kind == LEAP) {
        const UnkStruct_80044610 *at = &p->unk0.unk28.unk4.unk24;
        const UnkStruct_80044610 to = { o->n[0] << 8, at->unk4, o->n[1] << 8 };
        s32 turn = turn_to(p, heading(at, &to));

        if (order_step == 0) {
            if (abs(turn) > 0x30) {
                return turn > 0 ? RIGHT : LEFT;
            }
            order_step = 1;
            order_began = now;
            t = 0;
        }
        if (t < 90) {
            return t < 30 ? UP | JUMP : distance(at, &to) > 0x600 ? UP : 0;
        }
        if (o->height == NAV_ANY || abs(at->unk4 - o->height) < 0x800 || !otherwise(o)) {
            next_order();
        }
        goto again;
    }
    if (o->kind == WALK) {
        const UnkStruct_80044610 *at = &p->unk0.unk28.unk4.unk24;
        const UnkStruct_80044610 to = { o->n[0] << 8, at->unk4, o->n[1] << 8 };

        if (distance(at, &to) > (o->count > 2 ? o->n[2] : 4) << 8) {
            if (t > 600 && otherwise(o)) {
                goto again;
            }
            return steer(p, &to);
        }
        next_order();
        goto again;
    }
    if (o->kind == FIRE) {
        a = find_actor(o->n[0]);
        if (a == NULL && t > 1200) {
            kill_seen = 1;
        }
        if (a == NULL && kill_seen) {
            next_order();
            goto again;
        }
        kill_seen |= a != NULL;
        if (a == NULL) {
            return 0;
        }
        return shoot(p, a);
    }
    if (crate == NULL || p->unk0.unk1C * 100 / p->unk0.unk1E > 35) {
        f = warlike ? fight(p, reach) : 0;
        if (f != 0) {
            moved_at = now;
            return f;
        }
    }
    if (supply(p, o->kind == HEAL ? o->n[0] : 60, &b)) {
        return b;
    }
    switch (o->kind) {
    case HEAL:
        if (t < 240) { /* (it looks for one each 120) */
            return 0;
        }
        next_order();
        goto again;
    case GO: case USE: {
        s32 r = (o->count > 2 ? o->n[2] : 32) << 8;

        if (order_step == 0) {
            if (!go(p, o->n[0] << 8, o->height, o->n[1] << 8, r, &b)) {
                if ((lost >= 3 || t > 2400) && otherwise(o)) {
                    goto again;
                }
                return b;
            }
            if (o->kind == USE) {
                order_step = 1;
                order_began = now;
                return ACTION;
            }
        } else if (t < 40) {
            return t % 20 < 8 ? ACTION : 0;
        }
        next_order();
        goto again;
    }
    case ROAM: {
        static UnkStruct_80044610 to;

        if (t < THINK || now - (uint32_t) order_step > 1500 || lost > 2) {
            a = (UnkStruct_8002AD58 *) somewhere();
            if (a == NULL) {
                return 0;
            }
            to = a->unk28.unk34;
            order_step = (s32) now;
            lost = 0;
            path.count = 0;
        }
        if (go(p, to.unk0, NAV_ANY, to.unk8, 0x3000, &b)) {
            order_step = (s32) now - 1500;
            return ACTION;
        }
        return b;
    }
    case KILL:
        while (order_step < o->count && find_actor(o->n[order_step]) == NULL && (kill_seen || now - kill_since > 1200)) {
            port_log("bot: blank %u: %d is gone%s\n", now, o->n[order_step], kill_seen ? "" : ", or never was");
            order_step++;
            kill_seen = 0;
            kill_since = now;
        }
        if (order_step == o->count) {
            next_order();
            goto again;
        }
        a = find_actor(o->n[order_step]);
        kill_seen |= a != NULL;
        /* fallthrough */
    case HUNT:
        if (o->kind == HUNT) {
            a = find_actor(o->n[2]);
        }
        if (a == NULL) {
            return 0;
        }
        if (distance(&p->unk0.unk28.unk4.unk24, &a->unk28.unk34) < 0x18000 && in_sight(p, a)) {
            return shoot(p, a);
        }
        if (go(p, a->unk28.unk34.unk0, NAV_ANY, a->unk28.unk34.unk8, 0x1000, &b)) {
            return shoot(p, a);
        }
        return b;
    default:
        return 0;
    }
}

/* The game's variables kept, and put back: what the bot asks the ground
   with writes what it finds there (550BC). */
static void keep(int back) {
    static u8 *kept;
    const PortGameVar *const *t;
    const PortGameVar *v;
    size_t n = 0;

    if (kept == NULL) {
        for (t = port_game_var_tables; *t; t++) {
            for (v = *t; v->addr; v++) {
                n += v->size;
            }
        }
        kept = malloc(n);
        if (kept == NULL) {
            port_fatal("out of memory\n");
        }
        port_log("bot: %zu bytes of variables\n", n);
        n = 0;
    }
    for (t = port_game_var_tables; *t; t++) {
        for (v = *t; v->addr; v++) {
            if (!back) {
                memcpy(kept + n, v->addr, v->size);
            } else if (memcmp(v->addr, kept + n, v->size) != 0) {
                memcpy(v->addr, kept + n, v->size);
            }
            n += v->size;
        }
    }
}

static uint16_t decide(uint32_t frame, uint16_t script) {
    now = frame;
    if (order_at < order_count && plan[order_at].kind == MISSION && !in_mission()) {
        (void) follow_plan(); /* (the way there is the script's) */
        return script;
    }
    if (now % THINK == 0) {
        PsxGte gte = *port_gte();

        keep(0);
        held = follow_plan();
        keep(1);
        *port_gte() = gte;
    }
    return held;
}

static uint16_t *decided; /* --bot-pads: each frame's */
static uint32_t decided_count;

uint16_t bot_decide(uint32_t frame) {
    if (frame >= decided_count) {
        decided_count = frame * 2 + 4096;
        decided = realloc(decided, decided_count * sizeof(*decided));
        if (decided == NULL) {
            port_fatal("out of memory\n");
        }
    }
    decided[frame] = decide(frame, host_input_script_at(frame));
    return decided[frame];
}

uint16_t bot_buttons(uint16_t script) {
    if (plan_path == NULL) {
        return script;
    }
    if (decided != NULL) {
        return port_vblanks + 1 < decided_count ? decided[port_vblanks + 1] : 0;
    }
    return decide(port_vblanks + 1, script);
}
