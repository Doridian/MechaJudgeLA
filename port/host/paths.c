/* MechaJudgeLA: the directories the platform keeps a user's files in
   (docs/PORT.md, "Files").  Linux: $XDG_DATA_HOME, $XDG_CONFIG_HOME and
   $XDG_CACHE_HOME, else ~/.local/share, ~/.config and ~/.cache, each with
   mechajudgela/; Windows: %APPDATA%\MechaJudgeLA, the cache in
   %LOCALAPPDATA%; macOS: ~/Library/Application Support/MechaJudgeLA, the
   cache in ~/Library/Caches.  From FutureTankSR's port/host/cards.c (the
   same author: NOTICES.md). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif

#include "host.h"

void host_make_dirs(const char *path) {
    char *buf = strdup(path);
    char *p;

    if (!buf) {
        return;
    }
    for (p = buf + (*buf != 0); *p; p++) {
        if (*p == '/' || *p == '\\') {
            char c = *p;

            *p = 0;
#ifdef _WIN32
            _mkdir(buf);
#else
            mkdir(buf, 0777);
#endif
            *p = c;
        }
    }
    free(buf);
}

char *host_path_in(char *dir, const char *name) {
    size_t n;
    char *p;

    if (!dir) {
        return NULL;
    }
    n = strlen(dir) + strlen(name) + 2;
    p = malloc(n);
    if (p) {
        snprintf(p, n, "%s/%s", dir, name);
    }
    free(dir);
    return p;
}

/* $var/ours, or $HOME/under/ours */
static char *user_dir(const char *var, const char *under, const char *ours) {
    const char *base = var ? getenv(var) : NULL;

    if (base && *base) {
        return host_path_in(strdup(base), ours);
    }
    base = under ? getenv("HOME") : NULL;
    if (base && *base) {
        return host_path_in(host_path_in(strdup(base), under), ours);
    }
    return NULL;
}

#if defined(_WIN32)
char *host_data_dir(void) { return user_dir("APPDATA", NULL, "MechaJudgeLA"); }
char *host_config_dir(void) { return host_data_dir(); }
char *host_cache_dir(void) { return user_dir("LOCALAPPDATA", NULL, "MechaJudgeLA"); }
#elif defined(__APPLE__)
char *host_data_dir(void) { return user_dir(NULL, "Library/Application Support", "MechaJudgeLA"); }
char *host_config_dir(void) { return host_data_dir(); }
char *host_cache_dir(void) { return user_dir(NULL, "Library/Caches", "MechaJudgeLA"); }
#else
char *host_data_dir(void) { return user_dir("XDG_DATA_HOME", ".local/share", "mechajudgela"); }
char *host_config_dir(void) { return user_dir("XDG_CONFIG_HOME", ".config", "mechajudgela"); }
char *host_cache_dir(void) { return user_dir("XDG_CACHE_HOME", ".cache", "mechajudgela"); }
#endif
