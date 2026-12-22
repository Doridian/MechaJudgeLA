#!/usr/bin/env python3
"""How fast what the game does by drawn frames goes in the port, and that it
is as on a console (docs/PORT.md, "What goes by frames").

  frame_rates.py <version> [--port EXE] [--broken] [--keep DIR] [-j N]

Each play is run three times, the same but for the frames: as the port has them;
with --test-frames 0, where each of the port's 60 (50) frames a second does
what one of the console's did; and with --test-frames 12 (17: two players),
frames as long as a console's, which is what the same code gives there.  gdb
reads the game's variables in each frame and counts calls.  A rate passes when
the port's is the console's to the share in RATES; --broken takes the second
run for the port's, which has to fail.
"""
import argparse
import json
import math
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import missions

ROOT = Path(__file__).resolve().parent.parent.parent


# a play: the mission, its players, the weapons (D_8009FA94's unk28; None: its
# own), the pads from frame 2600 on (None: missions.py's walk), the clock at
# which it ends.  The mission is chosen by gdb, as in missions.py; `drop` lifts a
# helicopter up at the start, level, which then comes down.
PLAYS = {
    "walk": ("m1a1", 1, None, None, 9000),
    "walk-two": ("m1a1", 2, None, None, 9000),
    "turn": ("m1a1", 1, None, "LEFT, for 19 of 37 frames", 12000),
    "gun": ("m1a1", 1, (0, 16, 32), "SQUARE", 9000),
    "gun-two": ("m1a1", 2, (0, 16, 32), "SQUARE 2:SQUARE", 9000),
    "laser": ("m1a1", 1, (1, 16, 32), "SQUARE", 9000),
    "arc": ("m1a1", 1, (3, 16, 32), "SQUARE", 9000),
    "shield": ("m1a1", 1, (5, 16, 32), "SQUARE", 9000),
    "sparks": ("m3a", 1, None, None, 9000),
    "helicopter": ("conft", 1, None, None, 24000),
    "drop": ("conft", 1, None, "-", 3000),
}
GDB = r'''
import gdb, json
setup = json.loads(%(setup)r)
gdb.execute("set pagination off"); gdb.execute("set confirm off")
ev = gdb.parse_and_eval
rows, calls, on = [], {}, [0]

def num(s):
    return int(ev(s))

class Start(gdb.Breakpoint):
    def stop(self):
        if num("other") == 0:
            gdb.execute('set var D_8009B300 = "%%s.mis"' %% setup["mission"])
            for i, w in enumerate(setup["weapons"] or []):
                gdb.execute("set var D_8009FA94->unk28[%%d] = %%d" %% (i, w))
        return False

class Count(gdb.Breakpoint):
    def stop(self):
        if on[0]:
            calls[self.location] = calls.get(self.location, 0) + 1
        return False

HELI = "((UnkStruct_80032F3C *) %%d)"

def helicopter():
    a = ev("D_8009FA40")
    while int(a):
        if int(a["unk16"]) in (9, 0x25) and int(a["unk8"]):
            return int(a)
        a = a["unk0"]
    return 0

class Frame(gdb.Breakpoint):
    heli = 0
    def stop(self):
        t = num("D_8009FAA4")
        if num("D_8009FA58[0]") == 0:
            return False
        if t >= 1500 and not on[0]:
            on[0] = 1
            self.heli = helicopter()
            if setup["drop"] and self.heli:
                for field in ("unk0.unk28.unk4.unk24.unk4 += 0x8000", "unk0.unk78.unk4 = 0", "unkE8.unk4 = 0"):
                    gdb.execute("set var ((UnkStruct_80032F3C *) %%d)->%%s" %% (self.heli, field))
        if not on[0]:
            return False
        p = ev("D_8009FA58[0]"); q = p["unkAC"]
        shields = [int(ev("D_800A22F0")[i]) and int(ev("D_800A22F0")[i]["unk1AE"]) for i in range(4)]
        row = {"t": t, "dt": num("D_8009F9FC"), "yaw": int(p["unkBE"]), "pitch": int(p["unkC0"]),
               "ammo": [int(q["unk84"][i]) + int(q["unk84"][3 + i]) for i in range(3)], "hover": int(q["unkC2"]),
               "flash": sum(shields), "heading": int(p["unkB0"])}
        if self.heli:
            h = ev(HELI %% self.heli)
            m = h["unk0"]["unk28"]["unk4"]
            row["heli"] = [int(m["unk24"]["unk0"]), int(m["unk24"]["unk4"]), int(m["unk24"]["unk8"]), int(h["unk0"]["unk78"]["unk4"]),
                           int(h["unkE8"]["unk0"]), int(h["unkE8"]["unk8"])]
        rows.append(row)
        if t > setup["end"]:
            json.dump({"rows": rows, "calls": calls}, open(setup["out"], "w"))
            gdb.execute("kill")
            return True
        return False

Start("func_800287F4")
Frame("func_8004DB74")
for f in setup["count"]:
    Count(f)
gdb.execute("run " + setup["args"])
gdb.execute("quit")
'''
COUNT = ["func_80062614", "func_80070E48", "func_80042864"]


def play(port, cue, tmp, version, name, mode):
    mission, players, weapons, pads, end = PLAYS[name]
    tag = f"{name}.{mode}"
    lines = missions.script(version, False, 2 * (mission in missions.PRECINCT) + players - 1, players, "play").splitlines()
    if pads is not None:
        held, taps, _ = pads.partition(", ")
        lines = lines[:-len(missions.WALK)] + [f"2600 {held}"]
        for at in range(2600, 5000, 37) if taps else ():
            lines += [f"{at + 19} -", f"{at + 37} {held}"]
    (tmp / f"{tag}.txt").write_text("\n".join(lines) + "\n")
    frames = {"port": "", "each": "--test-frames 0", "console": f"--test-frames {17 if players == 2 else 12}"}[mode]
    setup = {"mission": mission, "weapons": weapons, "drop": name == "drop", "end": end, "out": str(tmp / f"{tag}.json"), "count": COUNT,
             "args": f"--no-settings --any-disc -q --headless --no-sound --frames 30000 {frames} --input {tmp / tag}.txt "
                     f"--card1 blank --card2 blank '{cue}'"}
    (tmp / f"{tag}.py").write_text(GDB % {"setup": json.dumps(setup)})
    r = subprocess.run(["nice", "-n", "10", "gdb", "-q", "-batch", "-x", str(tmp / f"{tag}.py"), str(port)],
                       stdin=subprocess.DEVNULL, capture_output=True, text=True, env=dict(os.environ, DEBUGINFOD_URLS=""),
                       timeout=1800)
    out = tmp / f"{tag}.json"
    if not out.exists():
        sys.exit(f"{tag}: no result\n{r.stdout[-2000:]}{r.stderr[-2000:]}")
    return json.loads(out.read_text())


# ---- the rates: of a play's frames, `r`, its calls `c` and its seconds `s` ----

def shots(r, c, s):
    return (r[0]["ammo"][0] - r[-1]["ammo"][0]) / s


def turning(key):
    """The most it turns in some 60 of the clock's 300 a second."""
    def rate(r, c, s):
        most = first = 0
        for row in r:
            while row["t"] - r[first + 1]["t"] >= 60 if first + 1 < len(r) else False:
                first += 1
            if row["t"] - r[first]["t"] >= 60:
                most = max(most, abs(row[key] - r[first][key]) / (row["t"] - r[first]["t"]))
        return most * 300
    return rate


def heading(r, c, s):
    return sum(abs((b["heading"] - a["heading"] + 0x800 & 0xFFF) - 0x800) for a, b in zip(r, r[1:])) / s


def flash(r, c, s):
    """How fast a shield's flash runs out, while it does."""
    down = [(a["flash"] - b["flash"], b["t"] - a["t"]) for a, b in zip(r, r[1:]) if a["flash"] > 0 and b["flash"] <= a["flash"]]
    return 300 * sum(x for x, _ in down) / sum(x for _, x in down) if down else 0


def lean(r, c, s):
    return sum(math.hypot(*x["heli"][4:6]) for x in r) / len(r)


def climb(r, c, s):
    """How far it has come down 150 of the clock after it was lifted."""
    end = r[0]["t"] + 150
    a, b = next((a, b) for a, b in zip(r, r[1:]) if b["t"] >= end)
    at = a["heli"][1] + (b["heli"][1] - a["heli"][1]) * (end - a["t"]) / (b["t"] - a["t"])
    return r[0]["heli"][1] - at


def calls(name):
    return lambda r, c, s: c.get(name, 0) / s


# what, the play, how it is measured, how near to the console's it has to be
RATES = [
    ("the guns' turning, sideways", "walk", turning("yaw"), 0.06),
    ("the guns' turning, up and down", "walk", turning("pitch"), 0.06),
    ("the walker's turning, tapped", "turn", heading, 0.06),
    ("the main gun's shots", "gun", shots, 0.03),
    ("the main gun's shots, two players", "gun-two", shots, 0.03),
    ("the laser's shots", "laser", shots, 0.03),
    ("the arc gun's shots", "arc", shots, 0.03),
    ("a shield's flash running out", "shield", flash, 0.1),
    ("contacts looked for", "walk", calls("func_80062614"), 0.03),
    ("contacts looked for, two players", "walk-two", calls("func_80062614"), 0.03),
    ("particles' colours stepped", "sparks", calls("func_80042864"), 0.1),
    ("a helicopter's lean", "helicopter", lean, 0.1),
    ("a helicopter's way down in 0.5 s", "drop", climb, 0.1),
]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("version", choices=("us", "eu", "de"))
    p.add_argument("--port", type=Path)
    p.add_argument("--broken", action="store_true")
    p.add_argument("--keep", type=Path)
    p.add_argument("-j", type=int, default=6)
    a = p.parse_args()
    port = a.port or ROOT / f"build/port-{a.version}/mechajudgela"
    cue = next((ROOT / "disc" / a.version).glob("*.cue"))
    bad = 0
    with tempfile.TemporaryDirectory() as tmp, ThreadPoolExecutor(a.j) as ex:
        if a.keep:
            a.keep.mkdir(parents=True, exist_ok=True)
        where = (a.keep or Path(tmp)).absolute()
        runs = {(n, m): ex.submit(play, port.absolute(), cue, where, a.version, n, m) for n in PLAYS for m in ("port", "each", "console")}
        print(f"{a.version}: {'':34}{'each frame':>11}{'the port':>11}{'a console':>11}")
        for what, name, rate, near in RATES:
            got = []
            for mode in ("each", "port", "console"):
                d = runs[name, mode].result()
                r = d["rows"]
                got.append(rate(r, d["calls"], (r[-1]["t"] - r[0]["t"]) / 300))
            each, ours, console = got
            ok = console > 0 and abs((each if a.broken else ours) / console - 1) <= near
            bad += not ok
            print(f"{a.version}: {what:34}{each:11.1f}{ours:11.1f}{console:11.1f}{'' if ok else '  FAIL'}", flush=True)
    print(f"{a.version}: {len(RATES) - bad} of {len(RATES)} at the console's rate")
    return bad != 0


if __name__ == "__main__":
    sys.exit(main())
