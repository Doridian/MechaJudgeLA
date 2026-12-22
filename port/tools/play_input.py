#!/usr/bin/env python3
"""The pads' script for a game played to its end, or by two (docs/PORT.md,
"Checking the port against the emulator"), in tools/src/psx_run.c's format:

  play_input.py VERSION SCRIPT
  play_input.py --list            the scripts
  play_input.py --played VERSION SCRIPT fc.<v>.elf DIR
                                  whether the game was where the script says:
                                  psx_run's RAM images in DIR

By the pads alone, as mission_input.py's.
"""
import subprocess
import sys
from pathlib import Path

import mission_input
from mission_input import Script


# from the start, over and over: held, tapped, every how many frames; each player's
DRIVE = [
    (0, "UP", "CROSS", 30),
    (260, "UP LEFT", "SQUARE", 30),
    (500, "UP", "CIRCLE", 40),
    (760, "UP R1", "CROSS", 20),
    (1000, "UP L2", "SQUARE", 24),
    (1300, "UP RIGHT", "CROSS", 16),
    (1600, "DOWN L1", "CIRCLE", 32),
    (1800, "UP R2", "CROSS", 18),
    (2100, "UP", "TRIANGLE", 60),
    (2260, "UP R1", "SQUARE", 20),
]
ROUND = 2600
PLAYING, SCORES = 4, 13  # D_8009FA00 (14FA8)


class Play(Script):
    def __init__(self):
        super().__init__()
        self.checks = []

    def tap(self, button, after=80):
        """Held for 8 frames: a mission's frame can take more than Script's 4."""
        self.lines += [f"{self.at} {button}", f"{self.at + 8} -"]
        self.at += after

    def shows(self, **values):
        """A checkpoint, before the next tap: variables, and `lost`: whether D_8009FA94 says that
        the first player has (14FA8's func_80028164)."""
        self.checks.append((self.at - 5, values))

    def drive(self, frames, second=0):
        """`second`: the second player's turn in DRIVE is so much later (0: there is none)."""
        turns = []
        for player, late in ((1, 0),) + (((2, second),) if second else ()):
            now = [(at - late) for at, *_ in DRIVE]
            for base in range(0, frames + late + ROUND, ROUND):
                for at, (_, held, tapped, n) in zip(now, DRIVE):
                    if base + at < frames:
                        turns.append((max(base + at, 0), player, held, tapped, n))
        turns.sort(key=lambda t: t[:2])
        state = {}
        lines = {}
        for at, player, held, tapped, n in turns:
            state[player] = (held, tapped, n)
            # (one "every" a line: the first player's; the second's buttons with it)
            buttons = [("2:" if p == 2 else "") + b for p in sorted(state) for b in state[p][0].split()]
            taps = [("2:" if p == 2 else "") + b for p in sorted(state) for b in state[p][1].split()]
            lines[at] = f"{self.at + at} {' '.join(buttons)} every {state[1][2] if 1 in state else n} {' '.join(taps)}"
        self.lines += [lines[at] for at in sorted(lines)] + [f"{self.at + frames} -"]
        self.at += frames

def two(version, item, name, rounds=5):
    """Two players, through the menus: the main menu's line `item`; the first zone."""
    s = Play()
    s.to_title(version)
    s.note("two players")
    for _ in range(item):
        s.tap("DOWN")
    if item == 1:
        for _ in range(3):
            s.tap("CROSS", 160)
        s.at += 200
    else:
        s.tap("CROSS", 640)
        for _ in range(3):
            s.tap("CROSS", 320)
    s.note("both ready, the zone, its briefing, the weapons, loading")
    for _ in range(9):
        s.tap("CROSS 2:CROSS", 100)
    s.at += 500
    s.note("played")
    for _ in range(rounds):
        s.shows(D_8009B300=name, D_8009FA0C=2, D_8009FA00=PLAYING)
        s.drive(2600, 900)
    s.shows(D_8009B300=name, D_8009FA0C=2, D_8009FA00=PLAYING)
    return s


def two_crime_war(version):
    """Crime War, two players: Griffith Park, 13000 frames of it."""
    return two(version, 1, "m2c.mis")


def two_precinct(version):
    """Precinct Assault, two players: the first city, 13000 frames of it."""
    return two(version, 3, "conft.mis")


SCRIPTS = {"play-two-crime-war": two_crime_war, "play-two-precinct": two_precinct}


def script(version, name):
    s = SCRIPTS[name](version)
    head = [f"# play_input.py {version} {name}: " + SCRIPTS[name].__doc__.splitlines()[0], f"# length: {s.at}",
            "# frames: " + ",".join(str(frame) for frame, _ in s.checks)]
    return "\n".join(head + s.lines) + "\n", s.checks


def word(ram, at):
    return int.from_bytes(ram[at : at + 4], "little", signed=True)


def played(version, name, elf, directory):
    sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
    import assets
    import demo_play

    structs = assets.structs()
    nm = subprocess.run(["nm", elf], capture_output=True, text=True, check=True).stdout
    symbols = {line.split()[2]: int(line.split()[0], 16) & 0x1FFFFF for line in nm.splitlines() if len(line.split()) == 3}
    wrong = []
    checks = script(version, name)[1]
    for frame, values in checks:
        ram = (Path(directory) / f"{frame}.ram").read_bytes()
        for what, value in values.items():
            at = symbols.get(what)
            if what == "lost":
                own = word(ram, symbols["D_8009FA94"]) & 0x1FFFFF
                loser, first = (word(ram, own + demo_play.offset(structs, "UnkStruct_8009FA94", f)) for f in ("unk40", "unk44"))
                is_ = int(loser == first)
            elif isinstance(value, str):
                is_ = ram[at : at + 20].split(b"\0")[0].decode("latin-1")
            else:
                is_ = word(ram, at)
            if is_ != value:
                wrong.append(f"frame {frame}: {what} is {is_}, not {value}")
    if wrong:
        sys.exit("\n".join(wrong))
    print(f"{name}: at all {len(checks)} checkpoints where it should be")


def main():
    if len(sys.argv) == 6 and sys.argv[1] == "--played":
        played(*sys.argv[2:])
        return
    if sys.argv[1:] == ["--list"]:
        print(*SCRIPTS)
        return
    if len(sys.argv) != 3 or sys.argv[1] not in ("us", "eu", "de") or sys.argv[2] not in SCRIPTS:
        sys.exit(__doc__)
    sys.stdout.write(script(*sys.argv[1:])[0])


if __name__ == "__main__":
    main()
