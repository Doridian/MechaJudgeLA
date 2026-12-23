#!/usr/bin/env python3
"""The port's loads with --fast-loads and without (make port-loads-check;
docs/PORT.md, "Fast loads").  Headless, and nothing of the user's is touched.

    loads_check.py <version> [--port EXE] [-j N]

  attract   the attract loop's nine loads: no frame with, over eighty each
            without, and the demos as long with as without
  legal     START ends the legal text, once the cards have been looked at
  held      the cross held on after it chose the mission does nothing there
            until it has been let go
  card-...  games saved and loaded: the card has the games it should
"""
import argparse
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import card_input

ROOT = Path(__file__).resolve().parent.parent.parent
FIRST = 250  # how many of the mission's frames are compared


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("-j", type=int, default=2)
    a = ap.parse_args()
    v = a.version
    port = (a.port or ROOT / f"build/port-{v}/mechajudgela").resolve()
    cue = ROOT / f"build/{v}/fc.{v}.cue"
    failed = []

    def say(name, good, text):
        print(f"{v} {name}: {'ok' if good else 'FAILED'}: {text}", flush=True)
        if not good:
            failed.append(name)

    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = Path(d)

        def run(name, pads, frames, *options):
            """The loads (name, frames, the first), the pictures' hashes, the exit status."""
            (tmp / f"{name}.txt").write_text(pads)
            r = subprocess.run(["nice", "-n", "10", str(port), "--headless", "--no-settings", "--load-stats", "--hash", "--frames", str(frames),
                                "--input", str(tmp / f"{name}.txt"), "--card2", "none", *options, str(cue)],
                               capture_output=True, text=True, timeout=1800)
            loads = [(m[0], int(m[1]), int(m[2])) for m in re.findall(r"load: (\S+), (\d+) frames from frame (\d+)", r.stderr)]
            return loads, [line.split()[1] for line in r.stdout.splitlines()], r.returncode

        def attract():
            pads = (ROOT / f"tools/inputs/attract.{v}.txt").read_text()
            with ThreadPoolExecutor(a.j) as pool:
                (slow, _, c1), (fast, _, c2) = pool.map(
                    lambda o: run("attract" + o, pads, 36000, o, "--card1", "blank"), ("--no-fast-loads", "--fast-loads"))

            n = min(len(slow), len(fast))  # (without the drive's time there may be room for one more)
            slow, fast = slow[:n], fast[:n]

            def between(loads):
                return [y[2] - x[2] - x[1] for x, y in zip(loads, loads[1:]) if x[0] != "FE.mis"]
            good = c1 == c2 == 0 and [x[0] for x in slow] == [x[0] for x in fast] and len(slow) >= 9
            good = good and all(x[1] > 80 for x in slow) and all(x[1] == 0 for x in fast) and between(slow) == between(fast)
            say("attract", good, f"{len(fast)} loads of {max((x[1] for x in fast), default=-1)} frames at most, "
                f"{min((x[1] for x in slow), default=-1)} to {max((x[1] for x in slow), default=-1)} at the drive's pace; "
                f"the demos' lengths {between(fast)}, {between(slow)}")

        def legal():
            seen = {}
            for key, pads in (("START", "20 START\n30 -\n"), ("nothing", "0 -\n")):
                _, shown, _ = run("legal", pads, 500, "--fast-loads", "--card1", "blank")
                seen[key] = next((i + 1 for i in range(5, len(shown)) if shown[i] != shown[5]), 0)
            say("legal", 0 < seen["START"] < 100 and 250 < seen["nothing"] < 400,
                f"the text goes at frame {seen['START']} with START, at {seen['nothing']} without")

        def held():
            pads = (ROOT / f"port/tests/inputs/mission1.{v}.txt").read_text()
            first = [x for x in run("held", pads, 3500, "--fast-loads", "--card1", "blank")[0] if x[0] != "FE.mis"][0][2]
            menus = "".join(x + "\n" for x in pads.splitlines() if x[:1].isdigit() and int(x.split()[0]) < first)
            shown = {}
            for name, after in (("let go", f"{first + 2} -\n"), ("held", f"{first + 1} CROSS\n{first + FIRST + 20} -\n"),
                                ("pressed anew", f"{first + 2} -\n{first + 40} CROSS\n{first + FIRST + 20} -\n")):
                loads, hashes, _ = run("held", menus + after, first + FIRST, "--fast-loads", "--card1", "blank")
                shown[name] = hashes[first + 2:] if loads and loads[-1][2] == first else [name]
            say("held", shown["let go"] == shown["held"] != shown["pressed anew"] and len(shown["held"]) > 200,
                f"{len(shown['held'])} frames from the mission's first at {first} on "
                f"{'the same' if shown['let go'] == shown['held'] else 'not the same'} with the cross held and let go")

        def cards():
            left = None
            for name in ("card-save", "card-load"):
                pads = card_input.script(v, name)
                card, frames = tmp / f"{name}.mcd", int(card_input.head(pads, "length")[0])
                subprocess.run([sys.executable, str(ROOT / "port/tools/card_input.py"), "--card", v, name, str(card),
                                *([str(left)] if left else [])], check=True)
                loads, _, code = run(name, pads, frames, "--fast-loads", "--card1", str(card))
                has, want = card_input.games(card.read_bytes(), v), card_input.head(pads, "games")[0].split(",")
                say(name, code == 0 and has == want, f"the card has the games {has}, to have {want}; loads: {', '.join(x[0] for x in loads)}")
                left = card

        for check in (attract, legal, held, cards):
            check()
    sys.exit(bool(failed))


if __name__ == "__main__":
    main()
