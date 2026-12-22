#!/usr/bin/env python3
"""What psx_run is to trace for the port's --timing (make port-check).

    mechajudgela --timing-hooks | port_hooks.py VERSION fc.<v>.elf mechajudgela SKIP PORT_OBJECT...

Reads the port's lines SYMBOL NAME FLAGS, finds the symbols in the link and
writes $PSX_RUN_HOOKS's lines: ADDR NAME FLAGS; `fn ADDR END` for each function
of the objects src/ has in C that is in the port's objects of them too (the
port counts those; the ones only the port has go to the file SKIP, for its
--timing-skip: OFFSET NAME, from host_timing_load); and `callers LO
HI`, the game's own code (objects.<v>.txt: from the first object to the
libraries'), whose calls are the ones traced; and `regs LO HI`, the SPU's
voices' registers (the port's libspu counts its writes there too).
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main():
    version, elf, port, skip, *port_objects = sys.argv[1:]
    out = subprocess.run(["nm", *port_objects], capture_output=True, text=True, check=True)
    # (a copy GCC made of one, f.part.0, f.constprop.0: f)
    ours = {m.group(1) for m in re.finditer(r" [tT] (\w+)", out.stdout)}
    out = subprocess.run(["nm", elf], capture_output=True, text=True, check=True)
    addr = {}
    for line in out.stdout.splitlines():
        parts = line.split()
        if len(parts) == 3:
            addr[parts[2]] = (int(parts[0], 16) & 0xFFFFFFFF, parts[1])
    for line in sys.stdin:
        symbol, name, flags = line.split()
        base, _, offset = symbol.partition("+")
        if base not in addr:
            sys.exit(f"port_hooks.py: no symbol {base} in {elf}")
        print(f"{addr[base][0] + int(offset or '0', 16):08x}", name, flags)
    objects = []
    for line in (ROOT / f"objects.{version}.txt").read_text().splitlines():
        parts = line.split()
        if len(parts) >= 2 and not line.startswith("#"):
            objects.append((parts[0], int(parts[1], 16)))
    end = next(a for name, a in objects if name.startswith("lib"))
    in_c = [(a, objects[i + 1][1]) for i, (name, a) in enumerate(objects)
            if a < end and (ROOT / "src" / f"{name}.c").exists()]
    theirs = {name for name, (value, kind) in addr.items() if kind in "tT" and any(a <= value < b for a, b in in_c)}
    starts = sorted({value for name, (value, kind) in addr.items() if kind in "tT" and not name.startswith(".")})
    for value in sorted({addr[name][0] for name in theirs & ours}):
        print(f"fn {value:08x} {starts[starts.index(value) + 1]:08x}")
    out = subprocess.run(["nm", port], capture_output=True, text=True, check=True)
    at = {}
    for value, name in re.findall(r"^(\w+) [tT] (\w+)", out.stdout, re.M):
        at.setdefault(name, []).append(int(value, 16))
    base = at["host_timing_load"][0]
    Path(skip).write_text("".join(f"{value - base} {name}\n" for name in sorted(ours - theirs) for value in at.get(name, [])))
    print("regs 1f801c00 1f801d80")
    print("callers", f"{objects[0][1]:08x}", f"{end:08x}")


if __name__ == "__main__":
    main()
