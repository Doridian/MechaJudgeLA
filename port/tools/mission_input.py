#!/usr/bin/env python3
"""The pads' script for a mission of make port-check (docs/PORT.md, "Checking
the port against the emulator"), in tools/src/psx_run.c's format:

  mission_input.py VERSION MISSION
  mission_input.py --list            the missions
  mission_input.py --list-french     eu's others: fr-MISSION, menus-en
  mission_input.py --played VERSION MISSION fc.<v>.elf DIR
                                     whether psx_run's RAM images in DIR are of it

From power-on with blank memory cards, by the pads alone: the movies skipped,
the menus to Crime War or Precinct Assault with one player, the password that
opens every zone (67EB8's func_8007E8D8 makes them, func_8007EA78 reads
them), the zone, its briefing skipped, the weapons as they are; then driving,
turning and firing.  eu's in English; its missions in French are fr-MISSION,
and menus-en is tools/inputs/menus.eu.txt, which is in French, in English.
"""
import re
import subprocess
import sys
from pathlib import Path

# the zones in the map's order (67EB8's D_8009B724 and D_8009B72C)
CRIME_WAR = ["m2c", "m3a", "m3b", "ov", "m1a1", "un", "lax1", "m4a1"]
PRECINCT = ["conft", "slim", "hk", "ovmp", "joke"]
FRENCH = ["fr-" + name for name in CRIME_WAR + PRECINCT] + ["menus-en"]  # eu's
MENUS = Path(__file__).resolve().parents[2] / "tools/inputs/menus.eu.txt"

EVEN, ODD = "STCFGMBHRJDKLNQP", "EIARUYOL"  # D_8009C1AC, D_8009C1BC
PLAY = 4500  # frames of the mission
# from the mission's start: held, tapped, every how many frames
WALK = [
    (0, "-", "", 0),
    (200, "UP", "CROSS", 30),
    (500, "UP LEFT", "SQUARE", 30),
    (800, "UP", "CIRCLE", 40),
    (1100, "R1", "TRIANGLE", 50),
    (1400, "UP R1", "CROSS", 20),
    (1800, "UP L2", "SQUARE", 24),
    (2200, "UP RIGHT", "CROSS", 16),
    (2600, "DOWN L1", "CIRCLE", 32),
    (2900, "UP R2", "CROSS", 18),
    (3400, "-", "START", 100),  # (the pause's map, and back)
    (3600, "UP", "TRIANGLE", 60),
    (3700, "UP LEFT", "CROSS", 16),
    (4100, "UP R1", "SQUARE", 20),
]


def password(numbers):
    return "".join((ODD[(n + i) & 7] if i & 1 else EVEN[(n + i) & 15]) for i, n in enumerate(numbers))


# a new game's, and Crime War's eight zones open with Precinct Assault's four
# cities at level 10, which opens the fifth
NEW = password([0] * 10)
ALL = password([8, 0, 8, 2, 10, 4, 10, 0, 2, 0])


class Script:
    def __init__(self):
        self.lines = []
        self.at = 0

    def tap(self, button, after=80):
        self.lines += [f"{self.at} {button}", f"{self.at + 4} -"]
        self.at += after

    def every(self, button, n, frames):
        self.lines += [f"{self.at} - every {n} {button}", f"{self.at + frames} -"]
        self.at += frames

    def note(self, text):
        self.lines.append("# " + text)


    def to_title(self, version, french=False):
        """From power-on to the main menu, whose first line is Crime War with one player."""
        self.at = 800
        if version == "eu":
            self.note("French" if french else "English")
            if french:
                self.at -= 40  # (the same frame for both)
                self.tap("DOWN", 40)
            self.tap("CROSS", 200)
        self.note("the movies, the title")
        self.every("START", 60, 700)
        self.at += 200

    def crime_war(self):
        """From that line to the menu beside the map."""
        # (its movie, skipped, is a short one: a wait longer than us's would be a tap too many)
        for _ in range(3):
            self.tap("CROSS", 160)
        self.at += 200

    def password(self, old, new):
        """The password entered, from the menu beside the map, its first line on; `old` is what is there."""
        for _ in range(4):
            self.tap("DOWN", 40)
        self.tap("CROSS", 120)
        for i, (a, b) in enumerate(zip(old, new)):
            if i:
                self.tap("RIGHT", 12)
            n = (ord(b) - ord(a)) % 26
            for _ in range(min(n, 26 - n)):
                self.tap("DOWN" if n < 13 else "UP", 10)
        self.tap("CROSS", 120)


def menus_en():
    """menus.eu.txt without its choice of French."""
    french = "800 DOWN\n810 -\n"
    text = MENUS.read_text()
    if text.count(french) != 1:
        sys.exit(f"{MENUS}: where is French chosen?")
    return text.replace(french, "").replace("its language menu, French", "its language menu, English")


def script(version, name):
    if name == "menus-en":
        return menus_en()
    s = Script()
    french = name.startswith("fr-")
    mission = name.removeprefix("fr-")
    pa = mission in PRECINCT
    zone = (PRECINCT if pa else CRIME_WAR).index(mission)
    s.to_title(version, french)
    s.note("Precinct Assault" if pa else "Crime War")
    if pa:
        s.tap("DOWN")
        s.tap("DOWN")
        # its movie, skipped (de's can't be in its first seconds); its prices; the options
        s.tap("CROSS", 640)
        for _ in range(3):
            s.tap("CROSS", 320)
    else:
        s.crime_war()
    s.note("the password")
    s.password(NEW, ALL)
    s.note("the zone")
    for _ in range(4):
        s.tap("UP", 40)
    s.tap("CROSS")
    last = 0 if pa else len(CRIME_WAR) - 1  # (where the cursor is)
    for _ in range(abs(zone - last)):
        s.tap("DOWN" if zone > last else "UP", 40)
    s.tap("CROSS")
    s.note("the briefing, the weapons, loading")
    for _ in range(10):
        s.tap("CROSS", 80)
    start = s.at + 200
    s.note("the mission")
    for at, held, tapped, n in WALK:
        s.lines.append(f"{start + at} {held}" + (f" every {n} {tapped}" if tapped else ""))
    end = start + PLAY
    head = [f"# mission_input.py {version} {name}", f"# length: {end}",
            "# frames: " + ",".join(str(f) for f in range(start, end, 500))]
    return "\n".join(head + s.lines) + "\n"


def played(version, name, elf, directory):
    """Whether the game's RAM at each checkpoint has the mission's name (D_8009B300)
    and, eu's, the language (D_800A0188_eu: 3 is French, 4 English)."""
    out = subprocess.run(["nm", elf], capture_output=True, text=True, check=True).stdout
    symbols = {line.split()[2]: int(line.split()[0], 16) & 0x1FFFFF for line in out.splitlines() if len(line.split()) == 3}
    frames = re.search(r"# frames: (.*)", script(version, name))[1].split(",")
    images = [(Path(directory) / f"{frame}.ram").read_bytes() for frame in frames]
    if version == "eu":
        at, want = symbols["D_800A0188_eu"], 3 if name.startswith("fr-") else 4
        if name == "menus-en":  # (its first checkpoints are before the choice)
            images = [image for frame, image in zip(frames, images) if int(frame) > 1000]
        languages = {image[at] for image in images}
        if languages != {want}:
            sys.exit(f"the game's language was {languages}, not {want}")
    if name == "menus-en":
        print(f"menus-en: in English at all {len(images)} checkpoints after the choice")
        return
    mission, at = name.removeprefix("fr-"), symbols["D_8009B300"]
    names = [image[at : at + 20].split(b"\0")[0].decode("latin-1") for image in images]
    if any(name != mission + ".mis" for name in names):
        sys.exit(f"the game wasn't in {mission} at the checkpoints: {' '.join(names)}")
    print(f"{mission}.mis at all {len(names)} checkpoints" + (", in French" if name.startswith("fr-") else ""))


def main():
    if len(sys.argv) == 6 and sys.argv[1] == "--played":
        played(*sys.argv[2:])
        return
    if sys.argv[1:] == ["--list"]:
        print(*CRIME_WAR, *PRECINCT)
        return
    if sys.argv[1:] == ["--list-french"]:
        print(*FRENCH)
        return
    names = CRIME_WAR + PRECINCT + (FRENCH if sys.argv[1:2] == ["eu"] else [])
    if len(sys.argv) != 3 or sys.argv[1] not in ("us", "eu", "de") or sys.argv[2] not in names:
        sys.exit(__doc__)
    sys.stdout.write(script(*sys.argv[1:]))


if __name__ == "__main__":
    main()
