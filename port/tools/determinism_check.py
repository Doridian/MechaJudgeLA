#!/usr/bin/env python3
"""That the port plays the same game on every machine given the same pads
(docs/NETPLAY.md, "Deterministic").

  determinism_check.py <version> --gcc EXE --clang EXE --node JS [--only SCRIPT[,SCRIPT...]] [-j N] [--keep DIR]

Each script is played by the gcc build as it is, and then by others.  Every
frame has to have the same digest (--state-log: the game's variables, the
random numbers, the GTE, the heap, the players) and picture (--hash), the
sound has to be the same (--wav, but for one player's view, who hears
their own), and between the 64-bit builds all of the game's memory too, the
actors in the heap and VRAM with it (--memory-log):

  again      another run: other addresses, and memory that malloc gives out filled
  stalled    held up at random, up to 30 ms at a time (--test-stall)
  paced      at the game's own pace, with the sound made (the first frames only)
  clang      clang's build
  wasm32     the WebAssembly build under node: 32-bit pointers, another libc
  enhanced   every enhancement but --more-memory, one player's view

and the same with --more-memory, against the gcc build with it.  Then, so that
the check is seen to work: the state changed at one frame on purpose has to
be found at that frame, and --more-memory has to be another game somewhere.

What the game and the libraries take from the host is checked by name too:
nothing that tells the time, the machine or the user (ALLOWED).
"""
import argparse
import hashlib
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import missions
import view_check

ROOT = Path(__file__).resolve().parent.parent.parent
SCRIPTS = {"cw": (8000, 1), "pa": (8000, 3), "attract": (missions.ATTRACT, None)}
PACED = 1500

# libc's and libm's functions that are the same everywhere for what the game
# gives them (libm's here are exact in IEEE 754)
ALLOWED = set("""memcpy memmove memset memcmp memchr bcmp strcpy stpcpy strcat strcmp strncmp strncpy strlen strchr
    strrchr strstr toupper tolower strcasecmp strncasecmp sprintf vsprintf snprintf vsnprintf abs malloc calloc realloc
    free strtol abort __stack_chk_fail __ctype_b_loc __ctype_tolower_loc __ctype_toupper_loc
    sqrt floor floorf ceilf nearbyint lround""".split())
# what only the host's side of a file uses: the logs and the errors
LOGS = set("""printf fprintf fputc fputs fopen fclose fflush fscanf feof sscanf fwrite stderr stdout exit
    __errno_location strerror __isoc99_fscanf __isoc99_sscanf __isoc23_fscanf __isoc23_sscanf atexit getc""".split())
# libm's functions that hosts may round differently, by file
KNOWN = {
    # the drive's seek times, which the port doesn't use (port_drive_timing: nothing sets it)
    "libcd.c.o": {"log"},
    # tables of whole numbers, no value nearer to a tie than 1/2000, 1/1000 and 7/100; ratan2's is the executable's
    "libgte.c.o": {"sin", "atan"},
    "spu.c.o": {"sin", "cos"},
    "mdec.c.o": {"cos"},
    # resampling for the ear, after the SPU
    "resample.c.o": {"sin"},
    "xa.c.o": {"sin"},
}


def imports(build):
    """What the game's objects and the libraries want that none of them (nor the host's own files) has."""
    objects = [p for p in build.glob("CMakeFiles/**/*.o")
               if re.search(r"/(game|psyq|psx_(gte|gpu|spu|mdec|xa))\.dir/", str(p))]
    if len(objects) < 60:
        return [f"only {len(objects)} objects in {build}"]
    host = [p for p in build.glob("CMakeFiles/**/*.o") if re.search(r"/(mechajudgela|port_host)\.dir/", str(p))]
    own, wanted = set(), {}
    for files, want in ((objects, True), (host, False)):
        for f in files:
            for line in subprocess.run(["nm", str(f)], capture_output=True, text=True, check=True).stdout.splitlines():
                kind, name = line.split()[-2:]
                if kind == "U":
                    if want:
                        wanted.setdefault(name, set()).add(f.name)
                elif kind.isupper() or kind in "wv":
                    own.add(name)
    bad = []
    for name, files in sorted(wanted.items()):
        plain = re.sub(r"^__(\w+)_chk$", r"\1", name)
        if name in own or plain in ALLOWED or name in LOGS or name.startswith("_GLOBAL_"):
            continue
        left = sorted(f for f in files if name not in KNOWN.get(f, ()))
        if left:
            bad.append(f"{name} ({', '.join(left)})")
    return bad


def first_difference(a, b):
    a, b = a.read_text().splitlines(), b.read_text().splitlines()
    for x, y in zip(a, b):
        if x != y:
            return int(x.split()[0])
    return None if len(a) == len(b) else min(len(a), len(b)) + 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--gcc", type=Path, required=True)
    ap.add_argument("--clang", type=Path, required=True)
    ap.add_argument("--node", type=Path, required=True, help="the build for node (its .js)")
    ap.add_argument("--only", default=",".join(SCRIPTS))
    ap.add_argument("-j", type=int, default=6)
    ap.add_argument("--keep", type=Path)
    a = ap.parse_args()
    cue = ROOT / f"build/{a.version}/fc.{a.version}.cue"
    bad = []

    def say(name, good, text):
        print(f"{a.version} {name}: {'ok' if good else 'FAILED'}: {text}", flush=True)
        if not good:
            bad.append(name)

    for exe, what in ((a.gcc, "GCC"), (a.clang, "clang")):
        comment = subprocess.run(["readelf", "-p", ".comment", str(exe)], capture_output=True, text=True).stdout
        compiled = (exe.parent / "CMakeFiles").glob("*/CMakeCCompiler.cmake")
        ident = "".join(re.findall(r'CMAKE_C_COMPILER_ID "(\w+)"', "".join(p.read_text() for p in compiled)))
        if ident.lower() != {"GCC": "gnu", "clang": "clang"}[what]:
            say("compilers", False, f"{exe} isn't {what}'s ({ident or comment})")
    for exe in (a.gcc, a.clang):
        left = imports(exe.parent)
        say(f"imports of {exe.parent.name}", not left, ", ".join(left) or "nothing of the host's clock or identity")

    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = a.keep.resolve() if a.keep else Path(d)
        tmp.mkdir(parents=True, exist_ok=True)

        def run(script, name, exe, *options, frames=None, env=None):
            out = tmp / f"{script}.{name}.state"
            out.unlink(missing_ok=True)
            pads = ROOT / f"tools/inputs/attract.{a.version}.txt"
            if SCRIPTS[script][1] is not None:
                pads = tmp / f"{script}.txt"
            command = (["node"] if exe.suffix == ".js" else []) + [str(exe)]
            more = {}
            if exe.suffix != ".js":
                more["memory"] = tmp / f"{script}.{name}.memory"
                options += ("--memory-log", str(more["memory"]))
            if "--view" not in options and not frames:
                more["wav"] = tmp / f"{script}.{name}.wav"
                options += ("--wav", str(more["wav"]))
            more["hash"] = tmp / f"{script}.{name}.hash"
            with open(tmp / f"{script}.{name}.log", "w") as log, open(more["hash"], "w") as pictures:
                code = subprocess.run(["nice", "-n", "10"] + command + ["--headless", "--no-settings", "--frames",
                                      str(frames or SCRIPTS[script][0]), "--input", str(pads), "--card1", "blank",
                                      "--hash", "--state-log", str(out), *options, str(cue)],
                                      stdin=subprocess.DEVNULL, stdout=pictures, stderr=log, env=dict(os.environ, **(env or {})),
                                      timeout=3600).returncode
            if "wav" in more:  # (large: only its sum is kept)
                sound = more.pop("wav")
                if sound.exists():
                    with open(sound, "rb") as f:
                        more["sound"] = hashlib.file_digest(f, "sha1").hexdigest()
                    sound.unlink()
            return code, out, more

        view = ["--enhanced", "--no-more-memory", "--scale", "2", "--view", "2", "--aspect", "16:9"]
        more = ["--more-memory"]
        fast = ["--more-memory", "--fast-loads"]
        jobs = []
        for script in a.only.split(","):
            frames, item = SCRIPTS[script]
            if item is not None:
                (tmp / f"{script}.txt").write_text(view_check.match(a.version, item, 2))
            jobs += [
                (script, "base", None, a.gcc, [], {}),
                (script, "again", "base", a.gcc, [], {"env": {"MALLOC_PERTURB_": "165"}}),
                (script, "stalled", "base", a.gcc, ["--test-stall", "30"], {}),
                (script, "paced", "base", a.gcc, ["--pace"], {"frames": PACED}),
                (script, "clang", "base", a.clang, [], {}),
                (script, "wasm32", "base", a.node, [], {}),
                (script, "enhanced", "base", a.gcc, view, {}),
                (script, "more", None, a.gcc, more, {}),
                (script, "more-clang", "more", a.clang, more, {}),
                (script, "more-wasm32", "more", a.node, more, {}),
                (script, "fast", None, a.gcc, fast, {}),
                (script, "fast-again", "fast", a.gcc, fast, {"env": {"MALLOC_PERTURB_": "165"}}),
                (script, "fast-stalled", "fast", a.gcc, fast + ["--test-stall", "30"], {}),
                (script, "fast-clang", "fast", a.clang, fast, {}),
                (script, "fast-wasm32", "fast", a.node, fast, {}),
                (script, "more-enhanced", "more", a.gcc, ["--enhanced", "--scale", "2", "--view", "1"] + more, {}),
            ]
            if item is not None:
                jobs += [(script, f"nudged-{w}", "base", a.gcc, ["--test-nudge", f"{at},{w}"], {})
                         for w, at in (("rand", 3000), ("player", 4000))]
        with ThreadPoolExecutor(a.j) as pool:
            done = {j[:2]: r for j, r in zip(jobs, pool.map(lambda j: run(j[0], j[1], j[3], *j[4], **j[5]), jobs))}
        others = 0
        for script, name, against, _, options, kw in jobs:
            code, out, more = done[script, name]
            frames = kw.get("frames") or SCRIPTS[script][0]
            text = out.read_text() if out.exists() else ""
            if code != 0 or text.count("\n") != frames:
                say(f"{script} {name}", False, f"exit status {code}, {text.count(chr(10))} of {frames} frames")
                continue
            if against is None:
                say(f"{script} {name}", len(set(x.split()[1] for x in text.splitlines())) > frames // 4,
                    f"{frames} frames")
                if name == "more" and first_difference(done[script, "base"][1], out) is not None:
                    others += 1
                continue
            _, base, first = done[script, against]

            def differs(a, b):
                if "frames" in kw:
                    short = tmp / f"{script}.{against}.short"
                    short.write_text("".join(a.read_text().splitlines(True)[:frames]))
                    a = short
                return first_difference(a, b)
            at = differs(base, out)
            if name.startswith("nudged"):
                want = int(options[1].split(",")[0])
                also = differs(first["memory"], more["memory"])
                # (rand()'s seed is the library's, and no match asks it for a number)
                say(f"{script} {name}", at == want and (also == want or name == "nudged-rand"),
                    f"changed at frame {want}, found at {at}, in the memory at {also}")
                continue
            again = ""
            if name != "paced" and "memory" in more and differs(first["memory"], more["memory"]) is not None \
                    and at is None and differs(first["hash"], more["hash"]) is None:
                # --memory-log knows an address of the heap by its value alone, and the
                # heap is somewhere else in each run: some of the game's data (2000 to
                # 3000 values in 8000 frames) looks like one about once in 1000 runs.
                # Both again, then: what is really different is so again, and one of the
                # first two has to be what both are now.
                pair = [j for j in jobs if j[0] == script and j[1] in (against, name)]
                with ThreadPoolExecutor(2) as pool:
                    second = list(pool.map(lambda j: run(j[0], j[1] + "-2", j[3], *j[4], **j[5]), pair))
                same = [first_difference(x[2]["memory"], y) is None for x in second for y in (first["memory"], more["memory"])]
                if all(x[0] == 0 for x in second) and (same[0] and same[2] or same[1] and same[3]):
                    at = differs(first["memory"], more["memory"])
                    again = f" (at frame {at} data looked like an address; run again, both are the same)"
                    more = {k: v for k, v in more.items() if k != "memory"}
                at = None
            wrong = [f"another state than {against}'s from frame {at} on"] if at is not None else []
            compared = ["state"]
            for kind, what in (("hash", "picture"), ("memory", "memory")):
                if kind in more:
                    compared.append(what)
                    at = differs(first[kind], more[kind])
                    if at is not None:
                        wrong.append(f"another {what} from frame {at} on")
            if "sound" in more:
                compared.append("sound")
                if more["sound"] != first["sound"]:
                    wrong.append("another sound")
            say(f"{script} {name}", not wrong, "; ".join(wrong) or f"{frames} frames as {against}: {', '.join(compared)}{again}")
        say("more-memory", others > 0, f"another game than without in {others} of the scripts")
    print(f"{a.version}: " + (f"FAILED: {', '.join(bad)}" if bad else "all the same"))
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
