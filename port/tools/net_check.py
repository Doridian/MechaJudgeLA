#!/usr/bin/env python3
"""An online match between two programs on this machine (docs/NETPLAY.md,
"The checks").

  net_check.py <version> [--port EXE] [--other EXE] [--only CHECK[,CHECK...]] [--keep DIR]

Each check starts a host and a guest, headless, on 127.0.0.1: over the
loopback's UDP, or where it says WebRTC over that, with a signaling server
of this check's own (signal_server.py, 127.0.0.1); no other machine is
spoken to.  Their pads are missions.py's, each player's its own machine's.  --other is the guest's
program where a check says so: another compiler's build of the same source.

  match      Crime War and Precinct Assault: both to the last frame, every
             frame's digest compared, both logs of the pads and of the state
             the same; and the same game as one machine plays with those pads
  link       the same over a link with latency, jitter, loss and doubled
             messages (--net-sim); the messages have to have been lost
  mixed      host and guest of different compilers, the guest with every
             enhancement and the first --more-memory and delay the host's
  paced      at the game's own pace, over a link as a good internet
             connection's: how often it waited is printed, not judged
  desync     the guest's game really changed at one frame (--test-nudge), a
             player's and the random numbers': both have to stop there, with
             exit status 4 and a report that names what differs
  leave      the guest stops early: the host has to say so and stop (5)
  lost       the guest is killed: the host has to say so and stop (1)
  refuse     a guest of another build: both have to refuse and say why (1);
             a guest with another version of the game
  rtc        match's games over WebRTC, one with --net-sim's bad link
  rtc-mixed  mixed's over WebRTC
  room       a third player with the code hears that there are two already;
             two guests don't take each other for the host; two hosts with a
             code; one who had the code and left; no server given (none may
             be built in), one that isn't there, one that goes away
"""
import argparse
import os
import re
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path

import view_check

ROOT = Path(__file__).resolve().parent.parent.parent
GOOD = "20,5,1,0"
BAD = "30,25,15,10"


class Server:
    """signal_server.py on a free port of 127.0.0.1, for as long as it is wanted."""

    def __enter__(self):
        self.process = subprocess.Popen([sys.executable, str(ROOT / "port/tools/signal_server.py"), "--port", "0"],
                                        stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, text=True)
        m = re.match(r"listening on (\d+)", self.process.stdout.readline())
        if not m:
            sys.exit("net_check.py: the signaling server didn't start")
        self.url = f"ws://127.0.0.1:{m[1]}"
        return self

    def __exit__(self, *_):
        self.stop()

    def stop(self):
        self.process.kill()
        self.process.wait()

    def link(self, code):
        return ["--net-server", self.url, "--net-code", code]


def loopback():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:  # a port that is free
        s.bind(("127.0.0.1", 0))
        return ["--net-loopback", str(s.getsockname()[1])]


class Check:
    def __init__(self, a, tmp):
        self.version, self.port, self.other, self.tmp = a.version, a.port, a.other, tmp
        self.cue = ROOT / f"build/{a.version}/fc.{a.version}.cue"
        self.failed = []
        for name, item in (("cw", 1), ("pa", 3)):
            (tmp / f"{name}.txt").write_text(view_check.match(a.version, item, 2))

    def say(self, name, good, text):
        print(f"{self.version} {name}: {'ok' if good else 'FAILED'}: {text}", flush=True)
        if not good:
            self.failed.append(name)

    def path(self, name, role, kind):
        return self.tmp / f"{name}.{role}.{kind}"

    def start(self, name, role, script, frames, link, exe, extra):
        args = [str(exe), "--headless", "--no-sound", "--frames", str(frames), "--input", str(self.tmp / f"{script}.txt"),
                "--netplay", role, *link, "--net-log", str(self.path(name, role, "net")),
                "--state-log", str(self.path(name, role, "state")), "--net-report", str(self.path(name, role, "report")),
                *extra, str(self.cue)]
        out = open(self.path(name, role, "log"), "w")
        return subprocess.Popen(["nice", "-n", "10"] + args, stdin=subprocess.DEVNULL, stdout=out,
                                stderr=subprocess.STDOUT)

    def play(self, name, script, frames, host=(), join=(), exes=None, join_frames=None, kill_at=None, timeout=900,
             link=None):
        link = link or loopback()
        for role in ("host", "join"):
            for kind in ("net", "state", "report", "log"):
                self.path(name, role, kind).unlink(missing_ok=True)
        exes = exes or (self.port, self.port)
        both = [self.start(name, "host", script, frames, link, exes[0], host),
                self.start(name, "join", script, join_frames or frames, link, exes[1], join)]
        codes = []
        try:
            if kill_at:
                log = self.path(name, "join", "net")
                end = time.time() + timeout
                while time.time() < end and both[1].poll() is None and \
                        not (log.exists() and log.read_bytes().count(b"\n") >= kill_at):
                    time.sleep(0.02)
                both[1].kill()
            for p in both:
                codes.append(p.wait(timeout))
        except subprocess.TimeoutExpired:
            codes.append("no end")
        finally:
            for p in both:
                if p.poll() is None:
                    p.kill()
                p.wait()
        return codes, [self.path(name, role, "log").read_text(errors="replace") for role in ("host", "join")]

    def same(self, name, frames, codes, logs):
        """What is wrong with a match that should have gone through."""
        bad = []
        if codes != [0, 0]:
            bad.append(f"exit statuses {codes}: {logs[0][-300:]!r} {logs[1][-300:]!r}")
        for role, log in zip(("host", "join"), logs):
            m = re.search(r"online match: (\d+) digests compared", log)
            if not m or int(m[1]) != frames:
                bad.append(f"{role}: {m[1] if m else 'no'} digests compared, not {frames}")
        for kind in ("net", "state"):
            a, b = (self.path(name, role, kind).read_text() for role in ("host", "join"))
            if a != b or a.count("\n") != frames:
                bad.append(f"the two .{kind} logs differ, or not {frames} frames")
        return bad

    def alone(self, name, frames, extra=()):
        """The match's pads played on one machine: is it the same game?"""
        out = self.tmp / f"{name}.alone.state"
        code = subprocess.run(["nice", "-n", "10", str(self.port), "--headless", "--no-sound", "-q", "--frames",
                               str(frames), "--input", str(self.tmp / f"{name}.pads"), "--card1", "blank",
                               "--state-log", str(out), *extra, str(self.cue)], stdin=subprocess.DEVNULL,
                              timeout=900).returncode
        return code == 0 and out.read_text() == self.path(name, "host", "state").read_text()

    def in_match(self, name):
        """The frames in which both players were there and had moved (--game-log)."""
        moved = set()
        for line in (self.tmp / f"{name}.game").read_text().splitlines():
            f = line.split()
            moved.add((tuple(f[-10:-7]), tuple(f[-5:-2])))
        return len({m[0] for m in moved}), len({m[1] for m in moved})

    # ---- the checks ----

    def match(self):
        self.games("match", None)

    def games(self, what, server):
        for script in ("cw", "pa"):
            name, frames = f"{what}-{script}", 8000
            sim = ["--net-sim", BAD] if server and script == "pa" else []
            codes, logs = self.play(name, script, frames, ["--record-input", str(self.tmp / f"{name}.pads"),
                                                          "--game-log", str(self.tmp / f"{name}.game"), *sim], sim,
                                    link=server and server.link(script + "42"))
            bad = self.same(name, frames, codes, logs)
            if not bad:
                places = self.in_match(name)
                if min(places) < 200:
                    bad.append(f"the players were at {places} places only: no match was played")
                if not self.alone(name, frames):
                    bad.append("one machine with the same pads plays another game")
            self.say(name, not bad, "; ".join(bad) or f"{frames} frames the same on both and on one machine; the "
                     f"players at {places[0]} and {places[1]} places")

    def link(self):
        for script in ("cw", "pa"):
            name, frames = f"link-{script}", 4500
            sim = ["--net-sim", BAD]
            codes, logs = self.play(name, script, frames, sim, sim)
            bad = self.same(name, frames, codes, logs)
            lost = [int(m[1]) if (m := re.search(r"(\d+) lost on purpose", log)) else 0 for log in logs]
            if min(lost) < 100:
                bad.append(f"only {lost} messages lost: the link wasn't bad")
            self.say(name, not bad, "; ".join(bad) or f"{frames} frames the same, {lost[0]} and {lost[1]} messages lost")

    def rtc(self):
        with Server() as server:
            self.games("rtc", server)

    def rtc_mixed(self):
        with Server() as server:
            self.mixed("rtc-mixed", server.link("MIXED"))

    def mixed(self, name="mixed", link=None):
        if not self.other:
            self.say(name, False, "needs --other")
            return
        frames = 6000
        codes, logs = self.play(name, "pa", frames, ["--more-memory", "--net-delay", "5"],
                                ["--enhanced", "--scale", "2", "--view", "2", "--aspect", "16:9", "--net-delay", "1"],
                                (self.port, self.other), link=link)
        bad = self.same(name, frames, codes, logs)
        for log in logs:
            if "memory: without the PlayStation's limits" not in log or "input delay 5" not in log:
                bad.append("the host's choices weren't both players'")
        self.say(name, not bad, "; ".join(bad) or f"{frames} frames the same")

    def paced(self):
        name, frames = "paced", 1800
        sim = ["--net-sim", GOOD, "--pace"]
        t0 = time.time()
        codes, logs = self.play(name, "cw", frames, sim, sim)
        bad = self.same(name, frames, codes, logs)
        m = re.search(r"\d+ frames waited for \([^)]*\)", logs[0])
        self.say(name, not bad, "; ".join(bad) or f"{frames} frames in {time.time() - t0:.1f} s ({GOOD}); {m[0]}")

    def desync(self):
        for what, at, part in (("player", 3500, "player 1:"), ("rand", 3000, "rand()'s seed:")):
            name = f"desync-{what}"
            sim = ["--net-sim", GOOD]
            codes, logs = self.play(name, "cw", 4500, sim, sim + ["--test-nudge", f"{at},{what}"])
            bad = [] if codes == [4, 4] else [f"exit statuses {codes}, not 4 and 4"]
            for role, log in zip(("host", "join"), logs):
                report = self.path(name, role, "report")
                text = report.read_text() if report.exists() else ""
                if f"the state before frame {at - 1}\n" not in text or f"  {part}" not in text:
                    bad.append(f"{role}'s report doesn't have frame {at - 1} and {part!r}: {text[:400]!r}")
                if f"games differ from frame {at - 1} on" not in log:
                    bad.append(f"{role} doesn't say so")
            self.say(name, not bad, "; ".join(bad) or f"both stopped, at frame {at - 1}, and name {part[:-1]}")

    def leave(self):
        codes, logs = self.play("leave", "cw", 4000, join_frames=2000)
        good = codes == [5, 0] and "the other player left" in logs[0]
        self.say("leave", good, f"exit statuses {codes}")

    def lost(self):
        t0 = time.time()
        codes, logs = self.play("lost", "cw", 100000, kill_at=1500, timeout=120)
        good = codes == [1, -9] and "the connection to the other player is lost" in logs[0]
        self.say("lost", good, f"exit statuses {codes}, after {time.time() - t0:.0f} s")

    def refuse(self):
        data = self.port.read_bytes()
        ident = re.search(r'"([0-9a-f]{40})"', (self.port.parent / "gen/build_id.h").read_text())[1]
        if data.count(ident.encode()) < 1:
            self.say("refuse", False, "the program hasn't its build's identity")
            return
        exe = self.tmp / "other-build"
        exe.write_bytes(data.replace(ident.encode(), b"0" * 40))
        exe.chmod(0o755)
        codes, logs = self.play("refuse", "cw", 1000, exes=(self.port, exe), timeout=60)
        good = codes == [1, 1] and all("another build of MechaJudgeLA" in log for log in logs)
        self.say("refuse", good, f"exit statuses {codes}: {logs[0].splitlines()[-1]}")


        self.version_refused()

    def version_refused(self):
        """(a guest made here: its hello has another version's name)"""
        link = loopback()
        p = self.start("version", "host", "cw", 1000, link, self.port, [])
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
            s.settimeout(0.1)
            s.connect(("127.0.0.1", int(link[1])))
            hello = bytearray(48)
            hello[:4], hello[5], hello[8:10] = b"MJHI", 1, b"zz"
            for _ in range(300):
                if p.poll() is not None:
                    break
                try:
                    s.send(hello)
                    s.recv(2048)
                except OSError:  # (it isn't there yet, or said nothing)
                    time.sleep(0.05)
        if p.poll() is None:
            p.kill()
        code = p.wait()
        log = self.path("version", "host", "log").read_text(errors="replace")
        self.say("version", code == 1 and f"theirs is zz, yours is {self.version}" in log,
                 f"exit status {code}: {log.splitlines()[-1]}")

    def words(self, name, p, code, *words):
        """Whether the program p ends with that status, having said the words."""
        try:
            got = p.wait(60)
        except subprocess.TimeoutExpired:
            p.kill()
            got = p.wait()
        log = self.path(name, p.role, "log").read_text(errors="replace")
        good = got == code and all(w in log for w in words)
        self.say(name, good, f"exit status {got}: {log.splitlines()[-1] if log else 'nothing said'}")
        return good

    def one(self, name, role, link, frames=1000, extra=()):
        p = self.start(name, role, "cw", frames, link, self.port, list(extra))
        p.role = role
        return p

    def said(self, name, role, text, timeout=30):
        end = time.time() + timeout
        while time.time() < end:
            if text in self.path(name, role, "log").read_text(errors="replace"):
                return True
            time.sleep(0.05)
        return False

    def room(self):
        self.words("no-server", self.one("no-server", "host", ["--net-code", "ABCD"]), 1,
                   "no signaling server is set, and none is built in")
        with Server() as server:
            link = server.link("ROOM3")
            self.words("no-code", self.one("no-code", "join", link[:2]), 1, "--net-code CODE")
            # two guests, and no host: each waits.  One leaves; then the host comes
            early = self.one("early", "join", link, 1000000)
            guest = self.one("full-guest", "join", link, 1000000)
            time.sleep(2)
            waits = guest.poll() is None and early.poll() is None
            early.kill()
            early.wait()
            host = self.one("full-host", "host", link, 1000000)
            begun = self.said("full-host", "host", "it begins") and self.said("full-guest", "join", "it begins")
            self.say("two-guests", waits and begun, "they wait for the host; one goes, and the other plays")
            self.words("full", self.one("full", "join", link), 1, "has two players already")
            self.words("two-hosts", self.one("two-hosts", "host", link), 1, "two players already")
            time.sleep(1)
            self.say("full-match", host.poll() is None and guest.poll() is None, "the match goes on")
            # (nothing of a match goes through the server)
            server.stop()
            n = self.path("full-host", "host", "net").stat().st_size
            time.sleep(1)
            more = self.path("full-host", "host", "net").stat().st_size
            self.say("server-gone", host.poll() is None and guest.poll() is None and more > n, "the match goes on")
            for p in (host, guest):
                p.kill()
                p.wait()
            self.words("not-there", self.one("not-there", "join", link), 1, "the signaling server ws://127.0.0.1:")
        with Server() as server:
            host = self.one("server-left", "host", server.link("ALONE"))
            self.said("server-left", "host", "the code")
            time.sleep(1)
            server.stop()
            self.words("server-left", host, 1, "the signaling server ws://127.0.0.1:")
            host.wait()
        with Server() as server:
            link = server.link("TWICE")
            hosts = [self.one(f"hosts-{i}", "host", link) for i in (1, 2)]
            for i, p in enumerate(hosts, 1):
                self.words(f"hosts-{i}", p, 1, "somebody hosts with this code already")


ALL = ["match", "link", "mixed", "paced", "desync", "leave", "lost", "refuse", "rtc", "rtc-mixed", "room"]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("version", choices=["us", "eu", "de"])
    ap.add_argument("--port", type=Path, help="the port's executable")
    ap.add_argument("--other", type=Path, help="another compiler's")
    ap.add_argument("--only", default=",".join(ALL))
    ap.add_argument("--keep", type=Path, help="keep the runs' files in this directory")
    a = ap.parse_args()
    a.port = (a.port or ROOT / f"build/port-{a.version}/mechajudgela").resolve()
    a.other = a.other and a.other.resolve()
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as d:
        tmp = a.keep.resolve() if a.keep else Path(d)
        tmp.mkdir(parents=True, exist_ok=True)
        check = Check(a, tmp)
        for name in a.only.split(","):
            if name not in ALL:
                ap.error(f"no check {name}")
            getattr(check, name.replace("-", "_"))()
    print(f"{a.version}: " + (f"FAILED: {', '.join(check.failed)}" if check.failed else "all through"))
    sys.exit(bool(check.failed))


if __name__ == "__main__":
    main()
