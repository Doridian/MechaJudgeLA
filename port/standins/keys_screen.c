/* MechaJudgeLA: what the game's controller screen (67EB8's func_8007C0F8)
   says to a player with a keyboard and a mouse (docs/PORT.md, "The keyboard
   and the mouse"): the actions in the game's own words, from the disc's texts,
   and the keys that do them (port/host/input.c), named in the language that
   the game is in. */
#include "common.h"
#include "3803C.h"
#include "78EC8.h"
#include "psyq/libc.h"
#include "port_controls.h"

enum { ENGLISH, FRENCH, GERMAN, LANGUAGES };

static s32 language(void) {
#if VERSION_US
    return ENGLISH;
#elif VERSION_EU
    return D_800A0188_eu == 4 ? ENGLISH : FRENCH;
#else
    return GERMAN;
#endif
}

/* ---- the actions ----
   The numbers of the texts are those of the controller's picture (67EB8's
   D_8009BF9C), the hovercraft's where they do for both, or of the lines under
   it that say what two buttons do together ("Crouch = Jump + Action"). */
enum {
    WHOLE,
    BEFORE_EQUALS, /* "Crouch" */
    BEFORE_SLASH,  /* "Map / Pause": what a pad has on one button */
    AFTER_SLASH
};

typedef struct Action {
    u32 bit;
    u16 text;
    u16 other; /* what it is to the hovercraft, if that is something else */
    u8 part;
    u8 page;
} Action;

static const Action actions[PORT_KEYS_LINES] = {
    { KEYS_FORWARD, 4800, 0, WHOLE, 0 },
    { KEYS_BACKWARD, 4810, 0, WHOLE, 0 },
    { KEYS_STRAFE_LEFT, 4700, 0, WHOLE, 0 },
    { KEYS_STRAFE_RIGHT, 4710, 0, WHOLE, 0 },
    { KEYS_TURN_LEFT, 4610, 0, WHOLE, 0 },
    { KEYS_TURN_RIGHT, 4630, 0, WHOLE, 0 },
    { KEYS_JUMP, 4640, 4820, WHOLE, 0 },
    { KEYS_CROUCH, 4755, 0, BEFORE_EQUALS, 0 },
    { KEYS_WALK, 4740, 0, BEFORE_EQUALS, 0 },
    { KEYS_GUN, 4670, 0, WHOLE, 1 },
    { KEYS_HEAVY, 4660, 0, WHOLE, 1 },
    { KEYS_SPECIAL, 4650, 0, WHOLE, 1 },
    { KEYS_ACTION, 4680, 0, WHOLE, 1 },
    { KEYS_TARGET, 4690, 0, WHOLE, 1 },
    { KEYS_TRANSFORM, 4760, 0, BEFORE_EQUALS, 1 },
    { KEYS_CAMERA, 4720, 0, WHOLE, 1 },
    { KEYS_MAP, 4730, 0, BEFORE_SLASH, 1 },
    { KEYS_PAUSE, 4730, 0, AFTER_SLASH, 1 },
};

/* `text` behind what is in `out` already */
static void put(char *out, s32 size, const char *text) {
    s32 n = strlen(out);

    while (*text != 0 && n < size - 1) {
        out[n++] = *text++;
    }
    out[n] = 0;
}

/* (behind it, too) */
static void action_text(char *out, s32 size, s32 id, s32 part) {
    const char *text = func_80089914(id);
    const char *end;
    const char *at;
    s32 n;

    if (text == NULL) {
        text = "?";
    }
    end = text + strlen(text);
    at = part == WHOLE ? NULL : strchr(text, part == BEFORE_EQUALS ? '=' : '/');
    if (at != NULL && part == AFTER_SLASH) {
        text = at + 1;
    } else if (at != NULL) {
        end = at;
    }
    while (*text == ' ') {
        text++;
    }
    while (end > text && end[-1] == ' ') {
        end--;
    }
    n = strlen(out);
    while (text < end && n < size - 1) {
        out[n++] = *text++;
    }
    out[n] = 0;
}

/* ---- the keys' names ----
   SDL's, in the game's language and in its fonts' letters (Latin-1), which
   have the pad's signs in some places ('#', '*', '~', '^', '$', '+'; 3803C)
   and not every other one: so a sign is a word.  ENTER and ESC are as in the
   menus' texts (port_controls_text()). */
static const struct {
    const char *name;
    const char *text[LANGUAGES];
} words[] = {
    { "Mouse", { "Mouse", "Souris", "Maus" } },
    { "Mouse Left", { "Mouse Left", "Souris gauche", "Maus links" } },
    { "Mouse Right", { "Mouse Right", "Souris droite", "Maus rechts" } },
    { "Mouse Middle", { "Mouse Middle", "Souris milieu", "Maus Mitte" } },
    { "Mouse 4", { "Mouse 4", "Souris 4", "Maus 4" } },
    { "Mouse 5", { "Mouse 5", "Souris 5", "Maus 5" } },
    { "Wheel", { "Wheel", "Molette", "Mausrad" } },
    { "Wheel Up", { "Wheel Up", "Molette haut", "Mausrad hoch" } },
    { "Wheel Down", { "Wheel Down", "Molette bas", "Mausrad runter" } },
    { "Up", { "Up Arrow", "Fl\xE8" "che haut", "Pfeil hoch" } },
    { "Down", { "Down Arrow", "Fl\xE8" "che bas", "Pfeil runter" } },
    { "Left", { "Left Arrow", "Fl\xE8" "che gauche", "Pfeil links" } },
    { "Right", { "Right Arrow", "Fl\xE8" "che droite", "Pfeil rechts" } },
    { "Space", { "Space", "Espace", "Leertaste" } },
    { "Return", { "Enter", "Enter", "Enter" } },
    { "Escape", { "Esc", "Esc", "Esc" } },
    { "Left Shift", { "Left Shift", "Maj gauche", "Shift links" } },
    { "Right Shift", { "Right Shift", "Maj droite", "Shift rechts" } },
    { "Left Ctrl", { "Left Ctrl", "Ctrl gauche", "Strg links" } },
    { "Right Ctrl", { "Right Ctrl", "Ctrl droite", "Strg rechts" } },
    { "Left Alt", { "Left Alt", "Alt gauche", "Alt links" } },
    { "Right Alt", { "Right Alt", "Alt droite", "Alt rechts" } },
    { "CapsLock", { "Caps Lock", "Verr Maj", "Feststelltaste" } },
    { "Insert", { "Insert", "Inser", "Einfg" } },
    { "Delete", { "Delete", "Suppr", "Entf" } },
    { "Home", { "Home", "D\xE9" "but", "Pos1" } },
    { "End", { "End", "Fin", "Ende" } },
    { "PageUp", { "Page Up", "Page haut", "Bild hoch" } },
    { "PageDown", { "Page Down", "Page bas", "Bild runter" } },
    { ",", { "Comma", "Virgule", "Komma" } },
    { ".", { "Period", "Point", "Punkt" } },
    { "/", { "Slash", "Barre", "Schr\xE4" "gstrich" } },
    { "\\", { "Backslash", "Antislash", "Backslash" } },
    { ";", { "Semicolon", "Point-virgule", "Semikolon" } },
    { ":", { "Colon", "Deux-points", "Doppelpunkt" } },
    { "!", { "Exclamation", "Exclamation", "Ausrufezeichen" } },
    { "'", { "Apostrophe", "Apostrophe", "Apostroph" } },
    { "[", { "Left Bracket", "Crochet gauche", "Klammer auf" } },
    { "]", { "Right Bracket", "Crochet droit", "Klammer zu" } },
    { ")", { "Parenthesis", "Parenth\xE8" "se", "Runde Klammer" } },
    { "-", { "Minus", "Moins", "Minus" } },
    { "+", { "Plus", "Plus", "Plus" } },
    { "=", { "Equals", "Egal", "Gleich" } },
    { "*", { "Asterisk", "Ast\xE9" "risque", "Stern" } },
    { "#", { "Hash", "Di\xE8" "se", "Raute" } },
    { "$", { "Dollar", "Dollar", "Dollar" } },
    { "<", { "Less Than", "Inf\xE9" "rieur", "Kleiner" } },
    { "^", { "Circumflex", "Circonflexe", "Zirkumflex" } },
    { "`", { "Backquote", "Accent grave", "Gravis" } },
    { "\xB4", { "Acute", "Accent aigu", "Akut" } },
};

static const char *word(const char *name, s32 lang) {
    u32 i;

    for (i = 0; i < ARRAY_COUNT(words); i++) {
        if (strcmp(words[i].name, name) == 0) {
            return words[i].text[lang];
        }
    }
    return NULL;
}

/* The one character that `name` (UTF-8) is, as Latin-1, a letter as the fonts
   have it; 0: it is none. */
static s32 one_letter(const char *name) {
    /* (the fonts' beside ASCII; their capitals are only the first three) */
    static const u8 there[] = "\xC4\xD6\xDC\xDF\xE0\xE2\xE4\xE7\xE8\xE9\xEA\xEF\xF4\xF6\xFC\xB4";
    const u8 *s = (const u8 *) name;
    s32 c = s[0];
    s32 i;

    if (c >= 0xC2 && c <= 0xC3 && (s[1] & 0xC0) == 0x80) {
        c = (c & 3) << 6 | (s[1] & 0x3F);
        s++;
    }
    if (c == 0 || s[1] != 0) {
        return 0;
    }
    if (c >= 'a' && c <= 'z') {
        return c - 32;
    }
    if (c > ' ' && c < 0x7F) {
        return c;
    }
    if (c == 0xE4 || c == 0xF6 || c == 0xFC) {
        c -= 0x20;
    } else if (c >= 0xC0 && c < 0xDF && c != 0xC4 && c != 0xD6 && c != 0xDC) {
        c += 0x20;
    }
    for (i = 0; there[i] != 0; i++) {
        if (there[i] == c) {
            return c;
        }
    }
    return 0;
}

static s32 is_letter(s32 c) {
    return (c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0xFF);
}

/* The name of a key that is `us` on a US keyboard and `own` on this one. */
static void key_text(char *out, s32 size, const char *us, const char *own, s32 lang) {
    static const char *const keypad[LANGUAGES] = { "Keypad ", "Pav\xE9 ", "Num " };
    const char *found;
    char letter[2] = { 0, 0 };

    out[0] = 0;
    if (strncmp(us, "Keypad ", 7) == 0) {
        put(out, size, keypad[lang]);
        us += 7;
        own = us;
    }
    /* (a digit's key has the digit on it on every keyboard, whatever else) */
    if (!(us[0] >= '0' && us[0] <= '9' && us[1] == 0)) {
        letter[0] = one_letter(own);
        if (is_letter((u8) letter[0])) {
            put(out, size, letter);
            return;
        }
        if (letter[0] != 0 && (found = word(letter, lang)) != NULL) {
            put(out, size, found);
            return;
        }
    }
    found = word(us, lang);
    put(out, size, found != NULL ? found : us);
    for (; *out != 0; out++) { /* (SDL has a hundred more, in ASCII) */
        if (strchr("#$*+^_~\"&;<=>@[\\]`{|}", *out) != NULL) {
            *out = ' ';
        }
    }
}

s32 port_controls_keys(s32 player, PortKeysLine lines[PORT_KEYS_LINES]) {
    char us[PORT_KEY_NAME];
    char own[PORT_KEY_NAME];
    const s32 lang = language();
    s32 i, k, n, there, wheel;

    for (i = 0; i < PORT_KEYS_LINES; i++) {
        const Action *a = &actions[i];
        PortKeysLine *line = &lines[i];

        line->page = a->page;
        line->count = 0;
        line->action[0] = 0;
        action_text(line->action, sizeof(line->action), a->text, a->part);
        if (a->other != 0) {
            put(line->action, sizeof(line->action), " / ");
            action_text(line->action, sizeof(line->action), a->other, WHOLE);
        }
        if (a->bit & (KEYS_TURN_LEFT | KEYS_TURN_RIGHT)) {
            key_text(line->key[line->count++], sizeof(line->key[0]), "Mouse", "Mouse", lang);
        }
        wheel = 0;
        for (n = 0; line->count < PORT_KEYS_EACH && (there = port_key_name(player, a->bit, n, us, own)) != 0; n++) {
            if (there < 0) {
                return 0;
            }
            if (strncmp(us, "Wheel ", 6) == 0 && wheel++ != 0) { /* (up and down: the wheel) */
                for (k = 0; k < line->count; k++) {
                    if (strncmp(line->key[k], word("Wheel", lang), strlen(word("Wheel", lang))) == 0) {
                        key_text(line->key[k], sizeof(line->key[0]), "Wheel", "Wheel", lang);
                    }
                }
                continue;
            }
            key_text(line->key[line->count++], sizeof(line->key[0]), us, own, lang);
        }
        if (line->count == 0) {
            strcpy(line->key[line->count++], "-");
        }
    }
    return PORT_KEYS_LINES;
}
