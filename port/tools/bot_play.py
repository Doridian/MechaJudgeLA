#!/usr/bin/env python3
"""A plan played by the bot, and its pads written down (docs/PORT.md,
"Missions played to their ends").

  bot_play.py PLAN OUT [--own] [--port EXE] [--keep DIR] [port options...]

PLAN is port/tools/bot/plans/NAME.txt (its orders: port/tools/bot/bot.c),
with the script that walks the menus to its mission in a line
"# start: MISSION" (mission_input.py's).  OUT is a script for --input, the
emulator (tools/src/psx_run.c) and make port-check, without a bot.

The game's timing depends on what is played and the pads on the timing, so
the pads for the emulator are found with it: the port follows the
emulator's run (--timing) a frame behind, and the bot, which reads the
port's variables, says the pads for the emulator's next frame.  With --own
it is the port's own timing: much faster, but pads that fit nothing else.

The build is the port's with -DPORT_BOT=ON and -DPORT_TIMING=ON
(make port-bot).
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import assets  # noqa: E402
import mission_input  # noqa: E402
import port_unset  # noqa: E402
import shift_check  # noqa: E402

VERSION = "us"
CORE = ROOT / "build/tools/pcsx_rearmed/pcsx_rearmed_libretro.so"
RUN = ROOT / "build/tools/psx_run"
EVERY = 1000  # frames between two checkpoints (port-ram-check)


class Menus(mission_input.Script):
    """The menus, with the skill set to easy where the plan says so."""
    EASIER = 0
    WAITS = (160, 160, 160)

    def crime_war(self):
        for i, wait in enumerate(self.WAITS):
            if i == 2 and self.EASIER:
                for button in ("UP", "LEFT", "DOWN"):
                    self.tap(button, 40)
            self.tap("CROSS", wait)
        self.at += 200


class OwnMenus(Menus):
    """The same on the port's own timing, where the movie before them is longer."""
    WAITS = (400, 400, 300)


def start(plan, own):
    """The menus' part of the pads: mission_input.py's up to the mission."""
    m = re.search(r"^# start: *(\S+)( easy)?", plan.read_text(), re.M)
    if not m:
        sys.exit(f"{plan}: no '# start: MISSION [easy]'")
    mission_input.Script = OwnMenus if own else Menus
    Menus.EASIER = 1 if m[2] else 0
    return mission_input.script(VERSION, m[1]).split("# the mission\n")[0]


def written(name, pads, log):
    """OUT's text: the pads, with the lines the Makefile reads."""
    lines = [line for line in pads.splitlines() if line.strip()]
    end = int(re.search(r"done at blank (\d+)", log)[1])
    marks = {name: int(at) for at, name in re.findall(r"^bot: blank (\d+): mark (\S+)$", log, re.M)}
    first = marks.get("begun", EVERY)
    # (the moments the plan marks, and between them)
    frames = sorted({*range(first, end - 100, EVERY), *(f for f in marks.values() if f < end - 100)})
    note = [f"# {line[5:]}" for line in log.splitlines() if re.match(r"bot: blank \d+: (mark|won|lost)", line)]
    return "\n".join([f"# {name}: port/tools/bot_play.py's (make port-bot-play): what the bot pressed",
                      f"# length: {end}", "# frames: " + ",".join(map(str, frames)), *note, *lines]) + "\n"


def make_hooks(port, elf, tmp):
    """What psx_run traces, and the functions only this build has (as the Makefile's PORT_HOOKS)."""
    hooks, skip = tmp / "hooks.txt", tmp / "skip.txt"
    names = subprocess.run([port, "--timing-hooks"], capture_output=True, check=True).stdout
    objects = port.parent / "CMakeFiles/game.dir/gen/vars"
    ours = [objects / f"{c.stem}.c.o" for c in sorted((ROOT / "src").glob("*.c"))]
    lines = subprocess.run([sys.executable, ROOT / "tools/port_hooks.py", VERSION, elf, port, skip, *ours], input=names,
                           capture_output=True, check=True).stdout
    hooks.write_text(lines.decode() + port_unset.hooks(shift_check.symbols(elf)))
    return hooks, skip


def lockstep(port, args, tmp, elf, hooks, skip):
    """The two run, the port a frame behind: the port's output."""
    trace_r, trace_w = os.pipe()  # psx_run's trace, for us
    port_r, port_w = os.pipe()  # the same with --unset's values, for the port
    pads_r, pads_w = os.pipe()  # the port's pads, for psx_run
    env = dict(os.environ, PSX_RUN_MDEC="1", PSX_RUN_TRACE=f"/dev/fd/{trace_w}", PSX_RUN_HOOKS=str(hooks),
               PSX_RUN_LIVE=f"/dev/fd/{pads_r}")
    emulator = subprocess.Popen(["nice", "-n", "10", str(RUN), str(CORE), str(ROOT / f"build/{VERSION}/fc.{VERSION}.cue"),
                                 str(tmp), "1"], env=env, pass_fds=(trace_w, pads_r), stdout=subprocess.DEVNULL)
    out = open(tmp / "port.log", "w+")
    player = subprocess.Popen(["nice", "-n", "10", str(port), "--timing", f"/dev/fd/{port_r}", "--timing-skip", str(skip),
                               "--bot-pads", f"/dev/fd/{pads_w}", *args], pass_fds=(port_r, pads_w), stdout=out,
                              stderr=subprocess.STDOUT)
    for fd in (trace_w, pads_r, port_r, pads_w):
        os.close(fd)
    values = port_unset.Values(assets.structs(), shift_check.symbols(elf))
    try:
        with open(trace_r) as trace, open(port_w, "w") as to:
            for line in trace:
                to.write(line)
                if line == "F\n":
                    to.flush()
                else:
                    for v in values.feed(line):
                        to.write(f"U {v}\n")
    except BrokenPipeError:
        pass  # (the port is done)
    player.wait()
    emulator.wait()
    out.seek(0)
    return player.returncode, out.read()


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("plan", type=Path)
    ap.add_argument("out", type=Path)
    ap.add_argument("--own", action="store_true", help="the port's own timing, no emulator")
    ap.add_argument("--port", type=Path, default=ROOT / f"build/port-bot-{VERSION}/mechajudgela")
    ap.add_argument("--keep", type=Path, help="the runs' files stay in this directory")
    a, more = ap.parse_known_args()
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = (a.keep or Path(d)).resolve()
        tmp.mkdir(parents=True, exist_ok=True)
        (tmp / "menus.txt").write_text(start(a.plan, a.own))
        args = ["--headless", "--no-sound", "--bot", str(a.plan), "--input", str(tmp / "menus.txt"), "--record-input",
                str(tmp / "pads.txt"), *more, *map(str, sorted((ROOT / "disc" / VERSION).glob("*.cue")))]
        if a.own:
            with open(tmp / "port.log", "w+") as out:
                status = subprocess.run(["nice", "-n", "10", str(a.port), *args], stdout=out, stderr=subprocess.STDOUT).returncode
                out.seek(0)
                log = out.read()
        else:
            elf = ROOT / f"build/{VERSION}/fc.{VERSION}.elf"
            hooks, skip = make_hooks(a.port, elf, tmp)
            status, log = lockstep(a.port, args, tmp, elf, hooks, skip)
        for line in log.splitlines():
            if line.startswith(("bot:", "timing:")) or status:
                print(line)
        if status:
            sys.exit(f"{a.plan}: the run ended with {status}")
        a.out.write_text(written(a.plan.stem, (tmp / "pads.txt").read_text(), log))


if __name__ == "__main__":
    main()
