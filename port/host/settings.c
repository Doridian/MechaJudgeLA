/* MechaJudgeLA: the settings (docs/PORT.md, "Settings"): a text file of the
   command line's own options, one a line without their dashes ("scale 4",
   "no-wobble", "key CROSS=Space"), # for comments.  A window's run reads
   settings.txt in the user's configuration directory before the command
   line, which so has the last word.  The first run writes one that is all
   comments, so that there is something to edit. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "host.h"

static const char template[] =
    "# MechaJudgeLA's settings: the command line's options without their dashes,\n"
    "# one a line. Take a line's # off to use it; mechajudgela --help has them all.\n"
    "\n"
    "# Every enhancement is on. The game as it was on the PlayStation:\n"
    "#original         # (a line after it, as \"scale 4\", puts one on again)\n"
    "# Or one of them off:\n"
    "#no-more-memory   # the PlayStation's memory limits; without them the game may go otherwise\n"
    "                  # than the original\n"
    "#no-fast-loads    # loads that take as long as the PlayStation's, with their screens\n"
    "#renderer soft    # the PlayStation's picture, by the processor: none of those below\n"
    "#scale 2          # the picture's resolution, times the PlayStation's (0: the window's)\n"
    "#aspect 4:3       # not wide in missions with one player (or 16:9, ...; window: its shape)\n"
    "#msaa 0           # edges not smoothed (or 2, 4, 8)\n"
    "#no-perspective   # textures with the PlayStation's warping\n"
    "#wobble           # corners on the nearest whole pixel\n"
    "#dither           # the PlayStation's dither pattern, not smooth shades\n"
    "#no-bilinear      # textures not smoothed\n"
    "#no-interpolate   # no pictures between the game's frames, on displays above 60 Hz\n"
    "\n"
    "#fullscreen\n"
    "#view 1           # matches of two: player 1's (or 2's) view alone, not the split screen\n"
    "#volume 80\n"
    "#key CROSS=Space  # a button's key: the first line for a button replaces its\n"
    "#key CROSS=X      # keys, more add to them\n"
    "#no-rumble\n"
    "#net-server wss://HOST   # online matches: another signaling server, the same for both players\n"
    "#net-ice stun:HOST:PORT  #   and a STUN or TURN server, where a direct way isn't found\n";

char **host_settings_read(const char *path, int *argc) {
    char *own = NULL;
    char **args = NULL;
    char line[2048];
    int n = 0;
    FILE *f;

    *argc = 0;
    if (!path) {
        own = host_path_in(host_config_dir(), "settings.txt");
        if (!own) {
            return NULL;
        }
    }
    f = fopen(own ? own : path, "r");
    if (!f) {
        if (path) {
            port_fatal("can't read %s\n", path);
        }
        host_make_dirs(own);
        f = fopen(own, "w");
        if (f) {
            fputs(template, f);
            fclose(f);
        }
        free(own);
        return NULL;
    }
    while (fgets(line, sizeof(line), f)) {
        char *p = line + strspn(line, " \t"), *e, *v;

        /* (a comment: a # at the line's start or after a blank) */
        for (e = p; *e && *e != '\n' && *e != '\r'; e++) {
            if (*e == '#' && (e == p || e[-1] == ' ' || e[-1] == '\t')) {
                break;
            }
        }
        while (e > p && (e[-1] == ' ' || e[-1] == '\t')) {
            e--;
        }
        *e = '\0';
        if (!*p) {
            continue;
        }
        v = p + strcspn(p, " \t");
        if (*v) {
            *v++ = '\0';
            v += strspn(v, " \t");
        }
        args = realloc(args, sizeof(*args) * (size_t) (n + 2));
        if (!args || !(args[n] = malloc(strlen(p) + 3))) {
            port_fatal("out of memory\n");
        }
        sprintf(args[n++], "--%s", p);
        if (*v) {
            args[n++] = strdup(v);
        }
    }
    fclose(f);
    free(own);
    *argc = n;
    return args;
}
