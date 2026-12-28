#!/usr/bin/env python3
"""The game's screen "Controller Options" (make port-controls-check;
docs/PORT.md, "The keyboard and the mouse"), headless: with a keyboard and a
mouse it has the player's actions and keys, with a pad the pad's picture.

    controls_check.py <version> [--port EXE] [--keep DIR]

The texts are read from what the GPU is fed (--gpulog): the letters are the
fonts' of the disc, and the actions' words the disc's texts (assets/disc/).
eu's in English and in French.

  keys    both pages: every action, and what is on it
  rebind  --key's changes (each key taken from the action that had it): another key, none, a sign's word, and four keys with
          long names, which take turns
  pad     the pad's picture: "Option: 1", each of its buttons' actions; the
          same pictures whatever --key says the keyboard has
  change  left and right leave the pad's buttons alone while the player has
          the keyboard; who takes the pad has its picture, and they change it
  state   the game's variables are the same in every frame, whatever is on the keys
"""
import argparse
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import assets  # noqa: E402
import mission  # noqa: E402
import mission_files  # noqa: E402

TEXTS = {"en": 1, "de": 2, "fr": 3}  # the number of each language's Ctrs file
FONT_CLUT = 0x1FF << 6 | 0x380 >> 4  # 3803C's func_80048BF8

# what presses get to the map's menu (a pad's or the keys'), and when it is there
WAY = {
    "us": ([], [300, 360, 420, 480, 540, 600, 660, 800, 1000, 1200, 1400], 1640),
    "eu": ([], [880, 960, 1040, 1120, 1200, 1280, 1360], 1500),
    "fr": ([800], [880, 960, 1040, 1120, 1200, 1280, 1360], 1500),
    "de": ([], [300, 360, 420, 480, 540, 600, 660, 800], 1100),
}
# the keys' names there, and as changed below
NAMES = {
    "en": ["Mouse", "Up Arrow", "Down Arrow", "Left Arrow", "Right Arrow", "Space", "Left Ctrl", "Left Shift", "Mouse Left",
           "Mouse Right", "Mouse Middle", "Wheel", "Right Shift", "Keypad Enter", "Left Bracket", "Semicolon"],
    "fr": ["Souris", "Fl\xe8che haut", "Fl\xe8che bas", "Fl\xe8che gauche", "Fl\xe8che droite", "Espace", "Ctrl gauche", "Maj gauche",
           "Souris gauche", "Souris droite", "Souris milieu", "Molette", "Maj droite", "Pav\xe9 Enter", "Crochet gauche",
           "Point-virgule"],
    "de": ["Maus", "Pfeil hoch", "Pfeil runter", "Pfeil links", "Pfeil rechts", "Leertaste", "Strg links", "Shift links", "Maus links",
           "Maus rechts", "Maus Mitte", "Mausrad", "Shift rechts", "Num Enter", "Klammer auf", "Semikolon"],
}
CHANGED = ["GUN=Right Shift", "GUN=Keypad Enter", "GUN=[", "GUN=Mouse Middle", "JUMP=E", "HEAVY=none", "MAP=;"]


class Disc:
    """The fonts and the texts that the menus have in a language."""

    def __init__(self, french, language):
        path = ROOT / "assets/disc/files" / ("CWF" if french else "CW") / "FE.MIS"
        m = mission.Mission.parse(path.read_bytes())
        ctx = mission_files.Context(assets.structs(), m)
        self.texts, self.glyphs = {}, {}
        top = 1
        for f in m.files:
            if f.kind == "Ctrs" and f.id == TEXTS[language]:
                self.texts = mission_files.extract_texts(f, ctx)[".yaml"]["texts"]
            elif f.kind == "Cfnt":
                font = mission_files.extract_font(f, ctx)[".yaml"]
                for c in font["characters"]:
                    at = (c["unk4"], c["unk6"] + top, c["unk2"], c["unk3"])
                    self.glyphs.setdefault(at, (chr(c["unk0"]), c["unk9"], c["unkA"], c["unk8"]))
                top += font["image"]["unk6"]


def frames(log):
    """Each frame's number and what was drawn in it (GP0's words)."""
    words = []
    with open(log, "rb") as f:
        while head := f.read(4):
            n = struct.unpack("<I", head)[0]
            kind, n = n >> 24, n & 0xFFFFFF
            data = f.read(4 * n)
            if kind == 0:
                words.append(data)
            elif kind == 3:
                yield struct.unpack("<I", data[:4])[0], b"".join(words)
                words = []


def lines(disc, gp0):
    """The texts drawn, as (x, y, text), in the order of the screen."""
    w = struct.unpack(f"<{len(gp0) // 4}I", gp0)
    out = []
    i = 0
    while i + 3 < len(w):
        g = None
        if w[i] >> 24 == 0x64 and w[i + 2] >> 16 == FONT_CLUT:
            g = disc.glyphs.get((w[i + 2] & 0xFF, w[i + 2] >> 8 & 0xFF, w[i + 3] & 0xFFFF, w[i + 3] >> 16))
        if g is None:
            i += 1
            continue
        x, y = struct.unpack("<hh", struct.pack("<I", w[i + 1]))
        x, y = x - g[1], y - g[2]
        if out and out[-1][3] == x and out[-1][1] == y:
            out[-1][2] += g[0]
            out[-1][3] += g[3]
        else:
            out.append([x, y, g[0], x + g[3]])
        i += 4
    return sorted((y, x, text) for x, y, text, _ in out)


def table(drawn):
    """The page's rows: {action: keys}; the smaller letters are a line higher."""
    rows = {}
    for y, x, text in drawn:
        if 66 <= y <= 190 and x == 40:
            rows[text] = " ".join(t for v, u, t in drawn if u > x and v in (y, y - 1))
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("--keep", type=Path, help="keep the runs here (else in build/, and deleted)")
    a = ap.parse_args()
    v = a.version
    port = (a.port or ROOT / f"build/port-{v}/mechajudgela").resolve()
    cue = ROOT / f"build/{v}/fc.{v}.cue"
    failed = []

    def run(tmp, way, name, presses, *options, pad=False, log=True):
        """The game with these presses in the screen, one every 40 frames: the
        first of its frames, each one's texts, and the frames' digests."""
        down, ok, menu = WAY[way]
        idle, d, u, c = ("-", "DOWN", "UP", "CROSS") if pad else ("KEYS", "k:DOWN", "k:UP", "k:ENTER")
        script = [(f, d) for f in down] + [(f, "START" if pad and way == "us" and f < 700 else c) for f in ok]
        script += [(menu, d), (menu + 60, c), (menu + 120, u), (menu + 180, c)]
        first = menu + 220
        text = f"0 {idle}\n" + "".join(f"{f} {b}\n{f + 4} {idle}\n" for f, b in script)
        for i, b in enumerate(presses):
            text += f"{first + 40 * (i + 1)} {b}\n{first + 40 * (i + 1) + 4} {'-' if ':' not in b else 'KEYS'}\n"
        last = first + 40 * len(presses) + 270
        base = tmp / f"{way}-{name}"
        (tmp / f"{way}-{name}.txt").write_text(text)
        args = ["nice", "-n", "10", str(port), "--headless", "-q", "--no-settings", "--card1", "none", "--frames", str(last), "--input",
                f"{base}.txt", "--digest-log", f"{base}.digest", *options, str(cue)]
        if log:
            args[-1:-1] = ["--gpulog", f"{base}.gpu"]
        subprocess.run(args, check=True, stdout=subprocess.DEVNULL)
        digests = [line.split() for line in Path(f"{base}.digest").read_text().splitlines() if re.match(r"\d", line)]
        shown = {}
        if log:
            shown = {f: lines(disc, gp0) for f, gp0 in frames(f"{base}.gpu") if f >= first}
            if not a.keep:
                Path(f"{base}.gpu").unlink()
        return first, shown, digests

    def say(way, name, wrong):
        print(f"{way} {name}: " + ("ok" if not wrong else "FAILED: " + "; ".join(wrong[:4])), flush=True)
        if wrong:
            failed.append(name)

    def compare(want, got):
        return [f"{k!r}: {got.get(k)!r}, not {t!r}" for k, t in want.items() if got.get(k) != t] + \
               [f"{k!r} is there" for k in got if k not in want]

    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = a.keep or Path(d)
        tmp.mkdir(parents=True, exist_ok=True)
        for way in ("eu", "fr") if v == "eu" else (v,):
            language = {"us": "en", "eu": "en"}.get(way, way)
            disc = Disc(way == "fr", language)
            t = disc.texts
            (mouse, up, down, left, right, space, ctrl, shift, m1, m2, m3, wheel, rshift, enter, bracket, semicolon) = NAMES[language]

            def before(i, sign):
                return t[i].split(sign)[0].strip()

            moving = {t[4800]: f"W, {up}", t[4810]: f"S, {down}", t[4700]: "A", t[4710]: "D", t[4610]: f"{mouse}, {left}",
                      t[4630]: f"{mouse}, {right}", f"{t[4640]} / {t[4820]}": space, before(4755, "="): f"C, {ctrl}",
                      before(4740, "="): shift}
            rest = {t[4670]: f"{m1}, 1", t[4660]: f"{m2}, 2", t[4650]: f"{m3}, 3", t[4680]: "E", t[4690]: f"Q, Tab, {wheel}",
                    before(4760, "="): "F", t[4720]: "V", before(4730, "/"): "M", t[4730].split("/")[1].strip(): "P, Esc"}

            first, shown, plain = run(tmp, way, "keys", ["k:DOWN"])
            say(way, "keys", compare(moving, table(shown[first + 30])) + compare(rest, table(shown[first + 80])))

            first, shown, other = run(tmp, way, "rebind", ["k:DOWN"], *(x for k in CHANGED for x in ("--key", k)))
            moving[f"{t[4640]} / {t[4820]}"] = "E"
            rest.update({t[4660]: "-", t[4650]: "3", t[4680]: "-", before(4730, "/"): semicolon})
            gun = rest.pop(t[4670])
            page = table(shown[first + 80])
            page.pop(t[4670], None)
            wrong = compare(moving, table(shown[first + 30])) + compare(rest, page)
            seen = {table(s).get(t[4670], "") for f, s in shown.items() if f >= first + 60}
            if {k for s in seen for k in s.rstrip(",").split(", ")} != {rshift, enter, bracket, m3}:
                wrong.append(f"{gun!r} changed: {sorted(seen)}")
            over = [x for s in shown.values() for y, x, text in s if 66 <= y <= 190 and x + 4 * len(text) > 288]
            say(way, "rebind", wrong + (["a text that goes over the edge"] if over else []))

            same = [x[0] for x, y in zip(plain, other) if x[2] != y[2]]
            say(way, "state", [f"{len(same)} frames differ, the first {same[0]}"] if same else
                [] if len(plain) == len(other) > first else ["frames are missing"])

            first, shown, _ = run(tmp, way, "pad", ["DOWN"], pad=True)
            option = t[4850]
            wrong = []
            for at, want in ((first + 30, (4600, 4610, 4620, 4630, 4640, 4650, 4660, 4670, 4680, 4690, 4700, 4710, 4720, 4730, 4740,
                                           4755, 4760)), (first + 80, (4800, 4810, 4820, 4680, 4730, 4760))):
                there = [text.strip() for _, _, text in shown[at]]
                wrong += [f"{w!r} isn't there" for w in [option + "1", *(t[i] for i in want)] if w not in there]
            pictures = [run(tmp, way, f"pad{i}", ["DOWN"], *o, pad=True, log=False)[2]
                        for i, o in enumerate(([], ["--controls", "pad"], ["--key", "JUMP=E"]))]
            say(way, "pad", wrong + ([] if pictures[0] == pictures[1] == pictures[2] else ["the pictures depend on the keys"]))

            first, shown, _ = run(tmp, way, "change", ["k:RIGHT", "SELECT", "RIGHT"])
            at = [[text.strip() for _, _, text in shown[first + n]] for n in (76, 116, 156)]
            wrong = [] if t[4800] in at[0] and option + "1" not in at[0] else ["not the keys' screen at first"]
            wrong += [f"the pad: not {n}" for n, there in zip("12", at[1:]) if option + n not in there]
            say(way, "change", wrong)
    if failed:
        sys.exit(1)


if __name__ == "__main__":
    main()
