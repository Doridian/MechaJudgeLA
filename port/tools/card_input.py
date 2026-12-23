#!/usr/bin/env python3
"""The pads' scripts and the cards for the memory card's part of make
port-check (docs/PORT.md, "The memory card"), in tools/src/psx_run.c's format:

  card_input.py VERSION SCRIPT
  card_input.py --list               the scripts, in the order to run them
  card_input.py --card VERSION SCRIPT FILE [LEFT]
                                     makes the card SCRIPT starts with (its "# card:" line), from
                                     LEFT if it is one another script left; an equal FILE stays
  card_input.py --played VERSION SCRIPT fc.<v>.elf DIR
                                     whether the game was where the script says (psx_run's RAM
                                     images in DIR/ram), and whether the emulator's card and the
                                     port's (DIR/emu.mcd, port.mcd) are the same afterwards, with
                                     the games they should have

From power-on, by the pads alone, in the game's own menus.  A script's head:

  # card: KIND            `none` (none in the slot), a kind of make_card(), or
                          `after SCRIPT`: what that one left, the emulator's
                          card for the port and the port's for the emulator
  # card-events: F,out... the card taken out or put in at a frame
  # at F: FIELD=VALUE...  the menu's fields (67EB8's UnkStruct_8009F92C) there, or a variable's first byte
  # games: NAME,...       the names of the games on the card at the end
"""
import subprocess
import sys
from pathlib import Path

import mission_input
from mission_input import ALL, NEW, Script

ROOT = Path(__file__).resolve().parent.parent.parent
CARD, FRAME, BLOCK = 128 * 1024, 128, 8192
# the game's file on the card (67EB8's SAVE_NAME)
SAVE = {"us": b"BASLUS-00739FCOPLAPD", "eu": b"BESLES-01449FCOPLAPD", "de": b"BESLES-01482FCOPLAPD"}
# _card_clear() writes this frame from address 0, the kernel's memory: the port
# leaves it (port/psyq/libcard.c)
CLEARED = 0x3F
GAMES, GAME, NAME = 0x218, 0x70, 4  # in the file: UnkStruct_80080B70's array, its size, a game's name

# what the menu says (func_80080038): its state, unk200, and why
CHECKING, NOT_FOUND, READY = "unk200=1", "unk200=0", "unk200=2 unk201=0"
EMPTY = READY + " unk205=0 unk206=0"   # "No save game found"
LOADED = READY + " unk205=1"
SAVED = READY + " unk942=14240"
FULL = "unk200=2 unk206=1"
DAMAGED = "unk200=2 unk205=2"
FORMAT, NOT_FORMATTED, OVERWRITE = "unk200=3 unk201=0", "unk200=4", "unk200=5"


def checksum(frame):
    x = 0
    for b in frame[: FRAME - 1]:
        x ^= b
    return x


def blank():
    """A formatted card, as port/host/cards.c and the emulator make one."""
    card = bytearray(CARD)
    card[:2] = b"MC"
    for i in range(1, 16):
        card[i * FRAME] = 0xA0
        card[i * FRAME + 8 : i * FRAME + 10] = b"\xFF\xFF"
    for i in range(16, 36):
        card[i * FRAME : i * FRAME + 4] = b"\xFF" * 4
        card[i * FRAME + 8 : i * FRAME + 10] = b"\xFF\xFF"
    for i in range(36):
        card[i * FRAME + FRAME - 1] = checksum(card[i * FRAME :])
    return card


def add_file(card, block, name):
    """Another game's file of one block, made up."""
    entry = bytearray(FRAME)
    entry[0] = 0x51
    entry[4:8] = BLOCK.to_bytes(4, "little")
    entry[8:10] = b"\xFF\xFF"
    entry[10 : 10 + len(name)] = name
    entry[FRAME - 1] = checksum(entry)
    card[block * FRAME : (block + 1) * FRAME] = entry
    card[block * BLOCK : (block + 1) * BLOCK] = bytes((k * 7 + block) & 0xFF for k in range(BLOCK))
    card[block * BLOCK : block * BLOCK + 4] = b"SC\x11\x01"


def make_card(kind, version, left=None):
    card = blank()
    if kind == "blank":
        pass
    elif kind == "unformatted":
        card = bytearray(b"\xFF" * CARD)
    elif kind in ("full", "foreign"):  # (foreign: with room, and gaps)
        for block in range(1, 16) if kind == "full" else (1, 2, 4, 9):
            add_file(card, block, b"BESLES-9%04dMADEUP%02d" % (block, block))
    elif kind.startswith("damaged"):  # what a script left, a byte of its first game changed
        card = bytearray(left)
        card[find_save(card, version) * BLOCK + GAMES + NAME + 1] ^= 1
    elif kind.startswith("after"):
        card = bytearray(left)
    else:
        sys.exit(f"no card '{kind}'")
    return bytes(card)


def find_save(card, version):
    for block in range(1, 16):
        entry = card[block * FRAME : (block + 1) * FRAME]
        if entry[0] == 0x51 and entry[10:30].split(b"\0")[0] == SAVE[version]:
            return block
    return 0


def games(card, version):
    """The names of the games in the game's file, None without it."""
    block = find_save(card, version)
    if not block:
        return None
    file = block * BLOCK
    names = [card[file + GAMES + i * GAME + NAME :][:0x18].split(b"\0")[0].decode("latin-1") for i in range(10)]
    return [n for n in names if n]


class Card(Script):
    def __init__(self, card, events=()):
        super().__init__()
        self.card, self.events, self.expect, self.names = card, list(events), [], None

    def shows(self, *fields):
        """What the menu's fields are here (before the next button)."""
        self.expect.append((self.at - 20, " ".join(fields)))

    def event(self, what):
        self.events.append(f"{self.at},{what}")

    def load_menu(self, again=False):
        self.note("load a game")
        if not again:  # (else the cursor is there)
            self.tap("UP")
        self.tap("CROSS", 440)

    def save_menu(self):
        self.note("the menu beside the map: save")
        for _ in range(3):
            self.tap("DOWN", 40)
        self.tap("CROSS", 440)

    def text(self, version, name):
        end = self.at + 60
        head = [f"# card_input.py {version} {name}", f"# length: {end}",
                "# frames: " + ",".join(str(f) for f, _ in self.expect), f"# card: {self.card}"]
        if self.events:
            head.append("# card-events: " + " ".join(self.events))
        head += [f"# at {f}: {what}" for f, what in self.expect]
        if self.names is not None:
            head.append("# games: " + ",".join(self.names))
        return "\n".join(head + self.lines) + "\n"


def card_save(version):
    """A blank card: nothing to load, then three games saved, one over another; and loaded."""
    s = Card("blank")
    s.to_title(version)
    s.load_menu()
    s.shows(EMPTY)
    s.tap("TRIANGLE", 160)
    s.tap("DOWN")
    s.crime_war()
    s.save_menu()
    s.shows(EMPTY)
    s.note("the first place, the name as it is")
    s.tap("CROSS", 100)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.note("the third, another name")
    s.tap("DOWN", 40)
    s.tap("DOWN", 40)
    s.tap("CROSS", 100)
    s.tap("UP", 40)
    s.tap("RIGHT", 40)
    s.tap("DOWN", 40)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.note("over it: no, then yes")
    s.tap("CROSS", 120)
    s.shows(OVERWRITE)
    s.tap("CROSS", 120)
    s.tap("CROSS", 120)
    s.shows(OVERWRITE)
    s.tap("UP", 60)
    s.tap("CROSS", 100)
    s.tap("UP", 40)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.note("back, every zone opened, and saved in the last place")
    s.tap("TRIANGLE", 160)
    for _ in range(3):
        s.tap("UP", 40)
    s.password(NEW, ALL)
    s.tap("UP", 40)
    s.tap("CROSS", 440)
    s.tap("UP", 40)
    s.tap("CROSS", 100)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.note("to the main menu, and the first one loaded")
    s.tap("TRIANGLE", 160)
    s.tap("TRIANGLE", 160)
    s.load_menu()
    s.shows(LOADED)
    s.tap("CROSS", 300)
    s.names = ["Zone1", "Xpne1", "Zone8"]
    return s


def card_load(version):
    """The card that card-save left in the other of the two: its last game loaded, and saved again."""
    s = Card("after card-save")
    s.to_title(version)
    s.load_menu()
    s.shows(LOADED)
    s.tap("UP", 40)
    s.tap("CROSS", 300)
    s.shows("D_8009F458=8")  # (the zones opened)
    s.save_menu()
    s.shows(LOADED)
    s.tap("DOWN", 40)
    s.tap("CROSS", 100)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.names = ["Zone1", "Zone8", "Xpne1", "Zone8"]
    return s


def card_format(version):
    """A card that isn't formatted: left so, then formatted, and a game saved."""
    s = Card("unformatted")
    s.to_title(version)
    s.load_menu()
    s.shows(FORMAT)
    s.note("no")
    s.tap("CROSS", 160)
    s.shows(NOT_FORMATTED)
    s.tap("TRIANGLE", 160)
    s.load_menu(again=True)
    s.shows(FORMAT)
    s.note("yes")
    s.tap("UP", 60)
    s.tap("CROSS", 700)
    s.shows(EMPTY)
    s.tap("TRIANGLE", 160)
    s.tap("DOWN")
    s.crime_war()
    s.save_menu()
    s.shows(EMPTY)
    s.tap("CROSS", 100)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.names = ["Zone1"]
    return s


def card_full(version):
    """Fifteen files of other games': nothing to load, no room to save."""
    s = Card("full")
    s.to_title(version)
    s.load_menu()
    s.shows(FULL)
    s.tap("TRIANGLE", 160)
    s.tap("DOWN")
    s.crime_war()
    s.save_menu()
    s.shows(FULL)
    s.tap("CROSS", 200)
    s.shows(FULL)
    return s


def card_foreign(version):
    """Other games' files with gaps between: a game saved in the first."""
    s = Card("foreign")
    s.to_title(version)
    s.load_menu()
    s.shows(EMPTY)
    s.tap("TRIANGLE", 160)
    s.tap("DOWN")
    s.crime_war()
    s.save_menu()
    s.shows(EMPTY)
    s.tap("CROSS", 100)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.names = ["Zone1"]
    return s


def card_none(version):
    s = Card("none")
    s.to_title(version)
    s.load_menu()
    s.shows(NOT_FOUND)
    s.tap("TRIANGLE", 160)
    s.tap("DOWN")
    s.crime_war()
    s.save_menu()
    s.shows(NOT_FOUND)
    s.tap("TRIANGLE", 160)
    return s


def card_pulled(version):
    """The card taken out and put back: with its menu open, and while a game is written."""
    s = Card("blank")
    s.to_title(version)
    s.load_menu()
    s.shows(EMPTY)
    s.event("out")
    s.at += 200
    s.shows(NOT_FOUND)
    s.event("in")
    s.at += 400
    s.shows(EMPTY)
    s.tap("TRIANGLE", 160)
    s.tap("DOWN")
    s.crime_war()
    s.save_menu()
    s.tap("CROSS", 100)
    s.tap("CROSS", 440)
    s.shows(SAVED)
    s.note("the second game, half written")
    s.tap("DOWN", 40)
    s.tap("CROSS", 100)
    s.tap("CROSS", 40)
    s.event("out")
    s.at += 300
    s.shows(NOT_FOUND)
    s.event("in")
    s.at += 440
    s.shows(READY)
    s.names = ["Zone1", "Zone1"]  # (its frame was written by then)
    return s


def card_damaged(version):
    """The game's file with a byte of its first game changed: it is neither loaded nor saved to."""
    s = Card("damaged after card-save")
    s.to_title(version)
    s.load_menu()
    s.shows(DAMAGED)
    s.tap("TRIANGLE", 160)
    s.tap("DOWN")
    s.crime_war()
    s.save_menu()
    s.shows(DAMAGED)
    s.note("no place can be chosen")
    s.tap("CROSS", 100)
    s.tap("CROSS", 440)
    s.shows(DAMAGED)
    s.names = ["Znne1", "Xpne1", "Zone8"]
    return s


SCRIPTS = {"card-save": card_save, "card-load": card_load, "card-format": card_format, "card-full": card_full,
           "card-foreign": card_foreign, "card-none": card_none, "card-pulled": card_pulled,
           "card-damaged": card_damaged}


def script(version, name):
    if name not in SCRIPTS:  # (the bot's, that says which card it has)
        return (ROOT / f"tools/inputs/{name}.{version}.txt").read_text()
    return SCRIPTS[name](version).text(version, name)


def head(text, key):
    return [line[len(key) + 4 :] for line in text.splitlines() if line.startswith(f"# {key}: ")]


def played(version, name, elf, directory):
    sys.path.insert(0, str(ROOT / "tools"))
    import assets
    import demo_play

    text, directory = script(version, name), Path(directory)
    card = head(text, "card") != ["none"]
    nm = subprocess.run(["nm", elf], capture_output=True, text=True, check=True).stdout
    symbols = {line.split()[2]: int(line.split()[0], 16) & 0x1FFFFF for line in nm.splitlines() if len(line.split()) == 3}
    pointer = symbols["D_8009F92C"]
    structs, wrong = assets.structs(), []
    wants = [line[5:].split(": ", 1) for line in text.splitlines() if line.startswith("# at ")]
    for frame, fields in wants:
        image = (directory / "ram" / f"{frame}.ram").read_bytes()
        menu = int.from_bytes(image[pointer : pointer + 4], "little") & 0x1FFFFF
        for field in fields.split():
            what, value = field.split("=")
            size = 2 if what == "unk942" else 1
            at = symbols[what] if what in symbols else menu + demo_play.offset(structs, "UnkStruct_8009F92C", what)
            has = int.from_bytes(image[at : at + size], "little")
            if has != int(value):
                wrong.append(f"frame {frame}: {what} is {has}, not {value}")
    if card:
        cards = [(directory / f).read_bytes() for f in ("emu.mcd", "port.mcd")]
        for frame in range(CARD // FRAME):
            a, b = (c[frame * FRAME : (frame + 1) * FRAME] for c in cards)
            if a != b and frame != CLEARED:
                wrong.append(f"the cards' frame 0x{frame:X} differs")
        want = head(text, "games")
        has = games(cards[0], version)
        if (want[0].split(",") if want else None) != has:
            wrong.append(f"the card has the games {has}, not {want}")
    if wrong:
        sys.exit("\n".join(wrong[:20]))
    print(f"{name}: at all {len(wants)} checkpoints where it should be"
          + ("" if not card else f"; the two cards the same, with the games {games(cards[0], version)}"))


def main():
    a = sys.argv[1:]
    if a == ["--list"]:
        print(*SCRIPTS)
    elif len(a) == 5 and a[0] == "--played":
        played(*a[1:])
    elif len(a) in (4, 5) and a[0] == "--card":
        kind = head(script(*a[1:3]), "card")[0]
        card = make_card(kind, a[1], Path(a[4]).read_bytes() if len(a) == 5 else None)
        if not Path(a[3]).exists() or Path(a[3]).read_bytes() != card:
            Path(a[3]).write_bytes(card)
    elif len(a) == 2 and a[0] in SAVE and a[1] in SCRIPTS:
        sys.stdout.write(script(*a))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
