#!/usr/bin/env python3
"""What the PlayStation has in the memory the game reads and never set, for
the port's --unset (docs/PORT.md, "What was never set"): from a trace of the
emulator's run (tools/src/psx_run.c).

  port_unset.py hooks fc.<v>.elf            the lines the trace's hooks need
  port_unset.py values fc.<v>.elf TRACE OUT

Used by port_demos.py and make port-check.
"""
import bisect
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import assets  # noqa: E402
import demo_play  # noqa: E402
import shift_check  # noqa: E402


def signed(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


def field(s, struct, *names):
    return demo_play.offset(s, struct, *names)


def hooks(sym):
    """What psx_run is to trace for them ($PSX_RUN_HOOKS's lines)."""
    lines = [("func_800197A8", "seed", "E"), ("func_80056924", "cameras", "E"), ("func_8004F330", "path", "R@4x16"),
             ("func_800579D4", "player", "R@4x48"), ("func_8002AF94", "turner", "R@5x88"),
             ("func_8002A5F4", "actor", "R@4x36")]
    return "".join(f"{sym[f]:x} {name} Q{flags}\n" for f, name, flags in lines)


def values(s, sym, trace, path):
    """The lines for --unset, from the trace of the emulator's run."""
    walk, player, turner = "UnkStruct_8005027C", "UnkStruct_80047088", "UnkStruct_8002C3F0"
    starts = sorted(a for name, a in sym.items() if name.startswith("func_"))
    start = sym["func_80050E0C"]
    end = starts[bisect.bisect_right(starts, start)]
    lines, seed, new = [], 0, False

    def at(words, offset, bits):
        return signed(words[offset // 4] >> (offset % 4 * 8), bits)

    for line in trace.read_text().splitlines():
        _, kind, name, *rest = line.split()
        if kind == "E" and name == "seed":
            seed = int(rest[0])
        elif kind == "E" and name == "cameras":
            lines.append(f"frames {seed}")
        elif kind == "R" and name == "path":
            new = start <= int(rest[1], 16) < end
        elif kind == "M":
            words = [int(w) & 0xFFFFFFFF for w in rest[1:]]
            if name == "path" and new:
                lines.append(f"path3A {at(words, field(s, walk, 'unk3A'), 16)}")
                lines.append(f"path2E {at(words, field(s, walk, 'unk2E'), 16)}")
            elif name == "player":
                lines.append(f"halves {at(words, field(s, player, 'unkB7'), 8)}")
            elif name == "actor":
                lines.append(f"hit {at(words, field(s, 'UnkStruct_8002AD58', 'unk8C'), 32)}")
            elif name == "turner":
                lines.append(f"turn {at(words, field(s, turner, 'unk15C'), 16)}")
    path.write_text("\n".join(lines) + "\n")


def main():
    what, elf, *rest = sys.argv[1:]
    sym = shift_check.symbols(Path(elf))
    if what == "hooks":
        sys.stdout.write(hooks(sym))
    else:
        values(assets.structs(), sym, Path(rest[0]), Path(rest[1]))


if __name__ == "__main__":
    main()
