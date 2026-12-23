/* Included first by every C file of the game (docs/DECOMPILING.md). */
#ifndef COMMON_H
#define COMMON_H

/* The R3000A's types: char 8, short 16, int and long 32 bits, pointers
   32 bits; the compiler has `long long` too (64 bits, in pairs of
   registers).  (Upstream's include/game/types.h has the same typedefs for
   its units in src/game/; it goes when they are moved into objects.) */
#ifndef FUTURE_COP_GAME_TYPES_H
#define FUTURE_COP_GAME_TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
#endif
typedef signed long long s64;
typedef unsigned long long u64;
/* No FPU: float and double would be Psy-Q's software routines. */
typedef float f32;
typedef double f64;

#ifndef NULL
#define NULL ((void *) 0)
#endif

/* An integer as wide as a pointer, for the arithmetic the game does on
   addresses (alignment, distances) and the words that may hold one: u32
   and s32 on the PlayStation (the same types, so the same code), the
   host's uintptr_t and intptr_t on the port, where a pointer may not fit
   in 32 bits. */
#ifdef TARGET_PC
#include <stdint.h>
/* A loop that waits for what an interrupt changes (a counter the vertical
   blank's callback steps, a drive's sector) calls this on the port, which
   has no interrupts: it runs the next vertical blank (port/psyq/libetc.c). */
void port_idle(void);
/* The same in a wait that gives up after `timeout` turns, of which the
   PlayStation makes `turns` in a vertical blank's time. */
s32 port_idle_turns(s32 timeout, s32 turns);
/* A turn of a wait for the disc.  With port_fast_loads (--fast-loads) the
   drive's next sector is there at once, no vertical blank between. */
extern int port_fast_loads;
void port_idle_disc(void);
/* (--load-stats: a mission's load, from its choice to its first frame) */
void port_load_stats(const char *name);
#define port_idle_until(timeout, turns) ((timeout) = port_idle_turns(timeout, turns))
/* The columns past each side of the screen while a view is built for the
   port's wide picture, else 0; and where the HUD's primitives start and end
   (port/include/wide.h). */
extern s32 port_wide;
void port_wide_hud(s32 on);
/* 1 while a view of a game of two is built over the whole screen for the
   port (--view), as a game of one player has it, else 0; and what places a
   player's HUD in it: the second's is where the first's is. */
extern s32 port_full;
#define HUD_SIDE(player) (port_full ? 0 : (player))
/* For the port's pictures between the frames (port/include/interp.h), and
   nothing else: the model or effect that what is projected from here on is
   of, the same address in each frame (port_object_once(): the next call
   alone), NULL: nothing known; and that the primitives from here on, until something is projected, are the 2D's. */
extern s32 port_interp;
void port_interp_object(const void *object, s32 calls);
void port_interp_flat(void);
#define port_object(object) (port_interp ? port_interp_object(object, 0) : (void) 0)
#define port_object_once(object) (port_interp ? port_interp_object(object, 1) : (void) 0)
#define port_flat() (port_interp ? port_interp_flat() : (void) 0)
/* A match online (port/include/port_match.h): each player's own volumes, in
   the player's menu, and what the game itself takes the volume for. */
s32 port_match_set(s32 which, s32 value);
s32 port_match_get(s32 which, s32 game);
s32 port_match_shared(s32 volume);
/* which of these a voice of the SPU's plays (until 356F8 gives it out
   again: the sounds), and a movie's, as this machine's player has it */
enum { PORT_SOUNDS, PORT_MUSIC, PORT_VOICES, PORT_STEREO, PORT_VOLUMES };
void port_ear_kind(s32 voice, s32 kind);
s32 port_movie_volume(s32 volume);
/* What the game does once a drawn frame, whatever its length: the port
   draws more of them than the PlayStation did, which drew some 25 a second
   (docs/PORT.md, "What goes by frames"; port/standins/port_game.c).
   PER_FRAME(x) is this frame's share of x a console's frame: those of one
   add up to x, and PER_FRAME(1) is 1 in the frame that ends it, else 0.
   FRAME_LENGTH(dt) is a console's frame's length, FRAME_ELAPSED(dt) that in
   the frame that ends one, else 0: for a clock that only a drawn frame can
   see run out.  FRAME_COUNT counts them.  With --timing and in a demo each
   frame is one of the console's: x, 1, dt, dt and D_8009FA50. */
s32 port_per_frame(s32 x);
s32 port_frame_length(s32 dt);
#define PER_FRAME(x) port_per_frame(x)
#define FRAME_LENGTH(dt) port_frame_length(dt)
#define FRAME_ELAPSED(dt) (port_per_frame(1) ? port_frame_length(dt) : 0)
extern s32 port_frame_count;
#define FRAME_COUNT port_frame_count
/* x was `from` and a frame of the console's makes it `to`, keeping n / d of
   what it was away from where it goes: how far it gets in this frame. */
s32 port_frame_ease(s32 from, s32 to, s32 n, s32 d);
/* A mission is loaded: up to its first frame everything is as there. */
void port_frame_reset(void);
/* A text the game writes into: string literals are read-only on the host. */
#define TEXT(s) ((u8[]) { s })
/* The game's two clocks, which the vertical blank's callback steps
   (D_8009FA2C 0, D_8009FA60 1), are read through here on the port, so that
   make port-check's build (PORT_TIMING) can bring each read to when the
   emulator's came (port/host/timing.c); otherwise it is the variable. */
#ifdef PORT_TIMING
volatile int32_t *port_clock(volatile int32_t *clock, int which);
#define PORT_CLOCK(clock, which) (*port_clock(&(clock), which))
/* Before a store to a word that the vertical blank's callback reads or sets
   too (119FC's voices asked for, the picture to show, D_8009FA3C), or a load
   of one that an interrupt fills (the pads' buttons, EB18): the callback
   comes on the side of it that the emulator's came on. */
void port_step(void);
#else
#define PORT_CLOCK(clock, which) clock
#define port_step()
#endif
#else
#define port_step()
#define port_idle()
#define port_idle_disc()
#define port_idle_until(timeout, turns)
#define port_wide 0
#define port_wide_hud(on)
#define port_full 0
#define HUD_SIDE(player) (player)
#define port_object(object)
#define port_object_once(object)
#define port_flat()
#define port_match_set(which, value) 0
#define port_match_get(which, game) (game)
#define port_match_shared(volume) (volume)
#define port_ear_kind(voice, kind)
#define port_movie_volume(volume) (volume)
#define PER_FRAME(x) (x)
#define FRAME_LENGTH(dt) (dt)
#define FRAME_ELAPSED(dt) (dt)
#define FRAME_COUNT D_8009FA50
#define port_frame_reset()
#define TEXT(s) s
typedef u32 uintptr_t;
typedef s32 intptr_t;
#endif

/* The scratchpad, the R3000A's 1 KB of fast RAM at 0x1F800000: an array
   of the port's own. */
#ifdef TARGET_PC
extern s64 port_scratchpad[0x80];
#define SCRATCHPAD ((void *) port_scratchpad)
#else
#define SCRATCHPAD ((s32 *) 0x1F800000)
#endif

/* The version being built: exactly one is 1.  The C is us's; eu's and
   de's differences are `#if VERSION_EU` / `#if VERSION_DE`
   (docs/DECOMPILING.md, "Versions"). */
#ifndef VERSION_US
#define VERSION_US 0
#endif
#ifndef VERSION_EU
#define VERSION_EU 0
#endif
#ifndef VERSION_DE
#define VERSION_DE 0
#endif
#if VERSION_US + VERSION_EU + VERSION_DE != 1
#error "build with -DVERSION_US=1, -DVERSION_EU=1 or -DVERSION_DE=1"
#endif

/* A function still in asm: splat writes asm/nonmatchings/<object>/<name>.s
   for each one a C file names here.  GCC 2.7.2 puts every function after
   the file's data and after top-level asm, so each is wrapped in a
   function maspsx drops, keeping only the `# maspsx-keep` lines in place
   (maspsx's README, "INCLUDE_ASM reordering workaround hack"). */
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(TARGET_PC)
#define INCLUDE_ASM(FOLDER, NAME) \
    void __maspsx_include_asm_hack_##NAME(void) { \
        __asm__( \
            ".text # maspsx-keep\n" \
            "\t.align\t2 # maspsx-keep\n" \
            "\t.set noreorder # maspsx-keep\n" \
            "\t.set noat # maspsx-keep\n" \
            ".include \"" FOLDER "/" #NAME ".s\" # maspsx-keep\n" \
            "\t.set reorder # maspsx-keep\n" \
            "\t.set at # maspsx-keep\n" \
        ); \
    }
#else
#define INCLUDE_ASM(FOLDER, NAME)
#endif

/* The variables without an initializer (docs/DECOMPILING.md, "Data"):
   - BSS: of the object's own .sbss or .bss, which GCC gives a `static` only
     (the original's others are commons).  Other objects may use it all the
     same, `extern` in the object's header: maspsx makes every .bss symbol
     global, and BSS_GLOBAL(name) one of the .sbss.
   - COMMON: another object's, which this one reaches through $gp: a common
     of the same name, which the link joins to the owner's.
   The port has them as C does: defined once, `extern` elsewhere. */
#if defined(TARGET_PC)
#define BSS
#define BSS_GLOBAL(name)
#define COMMON extern
#elif defined(M2CTX) || defined(PERMUTER)
#define BSS
#define BSS_GLOBAL(name)
#define COMMON
#else
#define BSS static
#define BSS_GLOBAL(name) __asm__(".globl " #name)
#define COMMON
#endif

#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* A field's place in its struct: what comes before the array a block's size
   is counted for (GCC 2.7.2 has no __builtin_offsetof). */
#ifdef TARGET_PC
#define OFFSETOF(type, field) __builtin_offsetof(type, field)
#else
#define OFFSETOF(type, field) ((u32) &((type *) 0)->field)
#endif

/* After every struct of the game's: fails to compile if a field moved.
   The sizes are the PlayStation's, with 4-byte pointers: the port
   (TARGET_PC) doesn't check them. */
#if defined(TARGET_PC)
/* (the size there is kept: PSX_SIZEOF) */
#define SIZE_CHECK(type, size) enum { psx_size_##type = (size) }
#define PSX_SIZEOF(type) ((s32) psx_size_##type)
#else
#define SIZE_CHECK(type, size) \
    typedef char SIZE_CHECK_##type[(sizeof(type) == (size)) ? 1 : -1]
#endif

/* A symbol's name in an asm label (`__asm__(ASM_NAME("D_8009F214"))`):
   the C's name as the object file has it, which on macOS (Mach-O) begins
   with an underscore. */
#if defined(TARGET_PC)
#define ASM_NAME_STR_(x) #x
#define ASM_NAME_STR(x) ASM_NAME_STR_(x)
#define ASM_NAME(name) ASM_NAME_STR(__USER_LABEL_PREFIX__) name
#else
#define ASM_NAME(name) name
#endif

/* How many of something there can be: the PlayStation's number, or, on the
   port without its memory limits (--more-memory), `more`. */
#ifdef TARGET_PC
extern int port_more_memory;
#define LIMIT(n, more) (port_more_memory ? (more) : (n))
#else
#define LIMIT(n, more) (n)
#endif

#endif /* COMMON_H */
