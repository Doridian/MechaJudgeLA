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
  mixed      host and guest of different compilers and settings, twice: the
             loads and the delay the host's, and --more-memory only if both have it
  paced      at the game's own pace, over a link as a good internet
             connection's: how often it waited is printed, not judged
  desync     the guest's game really changed at one frame (--test-nudge), a
             player's and the random numbers': both have to stop there, with
             exit status 4 and a report that names what differs
  leave      the guest's program ends early: the host's player reads so and
             goes on alone in the menu, with their own memory card again
  lost       the guest's is killed: the same, 10 seconds later
  mouse      a player with a keyboard and a mouse against one with a pad, and
             two of them: turning, walking, shooting, the menu and a click
             on its Continue; both machines and one alone play the same
  pause      each player's menu stops the game for both, and the other reads
             who it was; Precinct Assault's map stops nobody
  quit       each player quits from that menu: both are back in the game's
             menu, still together, and the other reads who it was
  again      the match's end (--test-nudge): it is played again once both
             want it, and not if one doesn't
  unplugged  a controller taken out stops the game for both until it is back
  volume     a player's volumes at 0 are silence on their machine alone
  menus      the guest presses everything while the host is slow to choose:
             nothing is chosen
  refuse     a guest of another build: both have to refuse and say why (1);
             a guest with another version of the game
  rtc        match's games over WebRTC, one with --net-sim's bad link
  rtc-mixed  mixed's over WebRTC
  room       a third player with the code hears that there are two already;
             two guests don't take each other for the host; two hosts with a
             code; one who had the code and left; a guest who comes late; no server given (none may
             be built in), one that isn't there, one that goes away
  unreached  a player who is in the room but can't be connected to: both read
             so, not before there is one; another who comes can play
"""
import argparse
import os
import random
import re
import socket
import struct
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


def loudest(wav, frames, first, last):
    """The loudest sample of the vertical blanks first to last, of so many."""
    data = wav.read_bytes()[44:]
    at = [len(data) * f // frames // 4 * 4 for f in (first, last)]
    return max(abs(v[0]) for v in struct.iter_unpack("<h", data[at[0]:at[1]]))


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

    def ends(self, name, script, events, frames, host=(), join=(), wavs=()):
        """A match with `script`'s pads up to frame 4900, where the mission is
        well under way, and then `events`: (frame, what both scripts have), a
        button for 4 frames, or more given a third.  What each player read,
        and the pads and the state of both the same."""
        text = [l for l in (self.tmp / f"{script}.txt").read_text().splitlines()
                if l and l[0] != "#" and int(l.split()[0]) < 4900]
        text.append("4900 -")
        for at, what, *n in events:
            text += [f"{at} {what}", f"{at + (n[0] if n else 4)} -"]
        (self.tmp / f"{name}.txt").write_text("\n".join(text) + "\n")
        codes, logs = self.play(name, name, frames, ["--record-input", str(self.tmp / f"{name}.pads"), *host, *wavs[:2]],
                                [*join, *wavs[2:]])
        bad = self.same(name, frames, codes, logs)
        if not bad and not self.alone(name, frames, host):
            bad.append("one machine with the same pads plays another game")
        return bad, [self.told(log) for log in logs]

    @staticmethod
    def told(log):
        return [(int(m[1]), m[2]) for m in re.finditer(r"online match: \(frame (\d+)\) (.*)", log)]

    @staticmethod
    def expect(bad, told, who, text, first, last, there=True):
        """Whether that player read it between two frames."""
        at = [f for f, t in told[who] if t == text and first <= f <= last]
        if bool(at) != there:
            bad.append(f"player {who + 1} {'never' if there else 'wrongly'} read {text!r} in {first}-{last}: {told[who]}")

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
            return bad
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
                               str(frames), "--input", str(self.tmp / f"{name}.pads"), "--card1", "blank", "--match-rules",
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

    @staticmethod
    def hands(seed):
        """A mouse player's 2100 frames from 4900 on, with the menu at 6000: (frame, what)."""
        rng, at, out = random.Random(seed), 4900, []
        walk = ["k:FORWARD", "k:BACKWARD", "k:STRAFE_LEFT", "k:STRAFE_RIGHT"]
        rest = ["k:JUMP", "k:GUN", "k:HEAVY", "k:SPECIAL", "k:TARGET", "k:CROUCH", "k:WALK", "k:TURN_LEFT", "k:ACTION"]
        while at < 7000:
            if not 6000 <= at < 6100:
                held = rng.sample(walk, rng.randint(0, 2)) + rng.sample(rest, rng.randint(0, 2))
                held += ["k:TRANSFORM"] if rng.random() < 0.05 else []
                out.append((at, " ".join([f"LOOK={rng.randint(-400, 400)},{rng.randint(-60, 60)}"] + held)))
            at += rng.randint(3, 20)
        return [e for e in out if not 5990 <= e[0] < 6100]

    def mouse(self):
        menu = [(5990, "KEYS"), (6000, "k:PAUSE"), (6004, "KEYS"), (6050, "POINT=125,88"), (6060, "POINT=125,88 k:CLICK"),
                (6064, "POINT=125,88"), (6090, "KEYS")]
        for name, script, mice in (("mouse-pad", "cw", (0,)), ("mouse-both", "pa", (0, 1))):
            frames = 7500
            text = [l for l in (self.tmp / f"{script}.txt").read_text().splitlines() if l and int(l.split()[0]) < 4900]
            pad = [(4900 + 90 * i, w) for i, w in enumerate(["UP", "UP LEFT SQUARE", "DOWN", "UP R2 CROSS", "RIGHT"] * 5)
                   if not 5990 <= 4900 + 90 * i < 6100]
            hands = [self.hands(1) + menu, self.hands(2) + [(5990, "KEYS")] if 1 in mice else pad + [(5990, "-")]]
            now = ["-", "-"]
            for at in sorted({at for h in hands for at, _ in h}):
                now = [dict(h).get(at, now[i]) for i, h in enumerate(hands)]
                text.append(f"{at} {now[0]} " + " ".join("2:" + w for w in now[1].split()))
            (self.tmp / f"{name}.txt").write_text("\n".join(text) + "\n")
            sim = ["--net-sim", GOOD]
            codes, logs = self.play(name, name, frames, ["--record-input", str(self.tmp / f"{name}.pads"),
                                                        "--game-log", str(self.tmp / f"{name}.game"), *sim], sim)
            bad = self.same(name, frames, codes, logs)
            if not bad:
                turned = [{l.split()[14 + 5 * i] for l in (self.tmp / f"{name}.game").read_text().splitlines()[-1500:]}
                          for i in range(2)]
                if min(len(turned[i]) for i in mice) < 300:
                    bad.append(f"the players turned to {[len(t) for t in turned]} headings only")
                if not any(t == "The other player paused the game" for f, t in self.told(logs[1]) if 6000 <= f < 6060):
                    bad.append(f"the guest never read of the menu: {self.told(logs[1])}")
                if not self.alone(name, frames):
                    bad.append("one machine with the same pads plays another game")
            self.say(name, not bad, "; ".join(bad) or f"{frames} frames the same on both and on one machine; "
                     f"{len(turned[0])} and {len(turned[1])} headings")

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
        picture = ["--enhanced", "--scale", "2", "--view", "2", "--aspect", "16:9", "--net-delay", "1"]
        lifted, exact = "memory: without the PlayStation's limits", "memory: the PlayStation's limits"
        fast, drive = "loads: as fast as they can be", "loads: at the PlayStation's drive's pace"
        for what, host, guest, wants in (
                ("fast", ["--more-memory", "--fast-loads"], picture + ["--more-memory", "--no-fast-loads"], (lifted, fast)),
                ("drive", ["--more-memory", "--no-fast-loads"], picture + ["--no-more-memory", "--fast-loads"], (exact, drive))):
            codes, logs = self.play(name, "pa", frames, host + ["--net-delay", "5"], guest,
                                    (self.port, self.other), link=link)
            bad = self.same(name, frames, codes, logs)
            for log in logs:
                bad += [f"no '{want}'" for want in (*wants, "input delay 5") if want not in log]
            self.say(f"{name}-{what}", not bad, "; ".join(bad) or f"{frames} frames the same; {'; '.join(wants)}")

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

    def left(self, name, word, slack, **how):
        """The guest is gone at some frame: the host goes on alone."""
        card = self.tmp / f"{name}.mcd"
        card.unlink(missing_ok=True)
        subprocess.run([str(self.port), "--headless", "--no-sound", "-q", "--frames", "2", "--card1", str(card), str(self.cue)],
                       stdin=subprocess.DEVNULL, check=True)
        was = card.read_bytes()
        t0 = time.time()
        codes, logs = self.play(name, "cw", 12000, ["--card1", str(card)], timeout=300, **how)
        told, bad = self.told(logs[0]), []
        gone = [f for f, t in told if t == word]
        menu = re.search(r"over, and in the menu at frame (\d+)", logs[0])
        if codes[0] != 0 or "12000 frames" not in logs[0]:
            bad.append(f"the host didn't go on: {codes[0]}, {logs[0][-300:]!r}")
        if not gone or not menu or not 0 <= int(menu[1]) - gone[0] <= slack:
            bad.append(f"the host wasn't told and in the menu soon after: {told}, {menu and menu[0]}")
        if f"card 1 put in ({card})" not in logs[0] and f"card 1: {card}" not in logs[0]:
            bad.append("the host's own card isn't back")
        if card.read_bytes() != was:
            bad.append("the host's card was written")
        self.say(name, not bad, "; ".join(bad) or f"{word!r} at frame {gone[0]}, in the menu at {menu[1]}, "
                 f"on to frame 12000 ({time.time() - t0:.0f} s)")

    def leave(self):
        self.left("leave", "The other player left", 30, join_frames=5000)
        self.left("leave-loading", "The other player left", 2000, join_frames=1900)

    def lost(self):
        self.left("lost", "The connection to the other player is lost", 30, kill_at=5000)

    def pause(self):
        other = "The other player paused the game"
        # player 1's START, then player 2's; in Precinct Assault START is the map, and SELECT in it the menu
        bad, told = self.ends("pause-cw", "cw", [(5000, "START"), (5100, "START"), (5200, "2:START"), (5300, "2:START"),
                                                 (5400, "UP 2:UP", 300)], 6000)
        self.expect(bad, told, 1, other, 5000, 5100)
        self.expect(bad, told, 0, other, 5200, 5300)
        for who, first in ((0, 5000), (1, 5200)):
            self.expect(bad, told, who, other, first, first + 100, False)
        self.say("pause-cw", not bad, "; ".join(bad) or "each stops it for both, and the other reads who")
        bad, told = self.ends("pause-pa", "pa", [(5000, "START"), (5100, "SELECT"), (5200, "TRIANGLE"), (5300, "START"),
                                                 (5400, "2:START"), (5500, "2:SELECT"), (5600, "2:TRIANGLE"),
                                                 (5700, "2:START")], 6000)
        self.expect(bad, told, 1, other, 5000, 5099, False)
        self.expect(bad, told, 1, other, 5100, 5200)
        self.expect(bad, told, 0, other, 5400, 5499, False)
        self.expect(bad, told, 0, other, 5500, 5600)
        self.say("pause-pa", not bad, "; ".join(bad) or "the map stops nobody, the menu both, and the other reads who")

    def quit(self):
        for script in ("cw", "pa"):
            for who, pad in ((0, ""), (1, "2:")):
                name = f"quit-{script}{who + 1}"
                steps = ("START", "SELECT", "UP", "CROSS", "RIGHT", "CROSS")
                bad, told = self.ends(name, script, [(5000 + 50 * i, pad + b) for i, b in enumerate(steps)], 7000)
                self.expect(bad, told, 1 - who, "The other player quit the match", 5250, 5270)
                self.expect(bad, told, who, "The other player quit the match", 0, 7000, False)
                for p in (0, 1):
                    self.expect(bad, told, p, "the menu", 5250, 5300)
                self.say(name, not bad, "; ".join(bad) or f"player {who + 1} quits: both in the menu, the other told")

    def again(self):
        end = ["--test-nudge", "5000,over"]
        for script in ("cw", "pa"):
            for who, pads in ((0, ("", "2:")), (1, ("2:", ""))):
                name = f"again-{script}{who + 1}"
                bad, told = self.ends(name, script, [(6000, pads[0] + "START"), (6400, pads[1] + "START")], 9000, end, end)
                self.expect(bad, told, who, "Waiting for the other player's choice", 6000, 6020)
                self.expect(bad, told, 1 - who, "The other player wants to play again", 6000, 6020)
                for p in (0, 1):
                    self.expect(bad, told, p, "a mission begins", 6000, 6399, False)
                    self.expect(bad, told, p, "a mission begins", 6400, 9000)
                    self.expect(bad, told, p, "the menu", 5000, 9000, False)
                self.say(name, not bad, "; ".join(bad) or "played again once both had asked for it")
            name = f"not-again-{script}"
            bad, told = self.ends(name, script, [(6000, "START"), (6400, "2:SELECT")], 7000, end, end)
            self.expect(bad, told, 0, "The other player quit the match", 6400, 6420)
            for p in (0, 1):
                self.expect(bad, told, p, "the menu", 6400, 6420)
            self.say(name, not bad, "; ".join(bad) or "one asks for it, the other quits: both in the menu")

    def unplugged(self):
        for script in ("cw", "pa"):
            name = f"unplugged-{script}"
            game = self.tmp / f"{name}.game"
            bad, told = self.ends(name, script, [(5000, "UP 2:UNPLUGGED", 400), (5500, "UNPLUGGED 2:UP", 400),
                                                 (6000, "UP 2:UP", 400)], 6600, ["--game-log", str(game)])
            other, own = "The other player's controller is unplugged", "Your controller is unplugged: plug it in, or press a key"
            for who, first in ((0, 5000), (1, 5500)):
                self.expect(bad, told, who, other, first, first + 20)
                self.expect(bad, told, 1 - who, own, first, first + 20)
            places = {}
            for line in game.read_text().splitlines():
                f = line.split()
                places[int(f[2])] = (f[-10:-7], f[-5:-2])
            for first, last, moves in ((5020, 5390, False), (5520, 5890, False), (6040, 6390, True)):
                many = len({str(v) for k, v in places.items() if first <= k <= last})
                if (many > 1) != moves:
                    bad.append(f"the players were at {many} places in the frames {first} to {last}")
            self.say(name, not bad, "; ".join(bad) or "the game stands still for both until it is back")

    def volume(self):
        for who, pad in ((0, ""), (1, "2:")):
            name = f"volume-{who + 1}"
            wavs = [self.tmp / f"{name}.{role}.wav" for role in ("host", "join")]
            events = [(5000, pad + "START"), (5050, pad + "SELECT")]
            for i in range(3):
                events += [(5100 + 150 * i, pad + "DOWN"), (5130 + 150 * i, pad + "LEFT", 100)]
            events += [(5600, pad + "TRIANGLE"), (5650, pad + "START"), (5700, "UP 2:UP R1 2:R1", 700)]
            bad, _ = self.ends(name, "cw", events, 6500, wavs=["--wav", str(wavs[0]), "--wav", str(wavs[1])])
            loud = [[loudest(w, 6500, first, last) for first, last in ((4000, 4900), (5800, 6400))] for w in wavs]
            if min(loud[0][0], loud[1][0], loud[1 - who][1]) < 1000 or loud[who][1] != 0:
                bad.append(f"the loudest samples before and after: {loud}")
            self.say(name, not bad, "; ".join(bad) or f"silent for player {who + 1} alone (the other's loudest {loud[1 - who][1]})")

    def menus(self):
        script = self.tmp / "menus-guest.txt"
        (self.tmp / "menus.txt").write_text("300 - every 60 START\n900 -\n")
        (self.tmp / "menus-still.txt").write_text("1 - 2:-\n303 - 2:- every 60 START 2:-\n903 - 2:-\n")  # (3 frames later: the delay)
        script.write_text("300 -\n1000 2:DOWN every 30 2:CROSS\n1500 2:RIGHT every 20 2:START\n2000 2:UP every 26 2:TRIANGLE\n"
                          "2500 2:LEFT every 40 2:CROSS\n3000 2:-\n")
        codes, logs = self.play("menus", "menus", 3000, ["--record-input", str(self.tmp / "menus.pads")],
                                ["--input", str(script)])
        bad = self.same("menus", 3000, codes, logs)
        told = [self.told(log) for log in logs]
        for who in (0, 1):
            self.expect(bad, told, who, "the menu is left", 0, 3000, False)
        still = subprocess.run([str(self.port), "--headless", "--no-sound", "-q", "--frames", "3000", "--input",
                                str(self.tmp / "menus-still.txt"), "--card1", "blank", "--state-log",
                                str(self.tmp / "menus.still"), str(self.cue)], stdin=subprocess.DEVNULL).returncode
        if still != 0 or (self.tmp / "menus.still").read_text() != self.path("menus", "host", "state").read_text():
            bad.append("the game isn't the one in which the guest presses nothing")
        self.say("menus", not bad, "; ".join(bad) or "nothing the guest pressed did anything")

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
        self.words("bad-server", self.one("bad-server", "host", ["--net-server", "none", "--net-code", "ABCD"]), 1,
                   "--net-server none: ws://HOST:PORT or wss://HOST")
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
            link = server.link("LATER")
            host = self.one("late-guest", "host", link, 1000000)
            time.sleep(13)  # (longer than the silence that ends a match)
            guest = self.one("late-guest", "join", link, 1000000)
            self.say("late-guest", self.said("late-guest", "host", "it begins") and self.said("late-guest", "join", "it begins"),
                     "a host who has waited for 13 seconds")
            for p in (host, guest):
                p.kill()
                p.wait()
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

    def unreached(self):
        words, waits = "The other player was found, but can't be reached directly", "Waiting for the other player the code"
        with Server() as server:
            # both only through a TURN server that isn't there: neither has an address to give
            nowhere = ["--net-relay", "--net-ice", "turn:u:p@127.0.0.1:9"]
            link = server.link("AFAR")
            host = self.one("unreached", "host", link, 1000000, nowhere)
            alone = self.said("unreached", "host", waits) and not self.said("unreached", "host", words, 25)
            far = self.one("unreached", "join", link, 1000000, nowhere)
            both = self.said("unreached", "host", words, 60) and self.said("unreached", "join", words, 60)
            self.say("unreached", alone and both and host.poll() is None and far.poll() is None,
                     "both read so, and wait on; the host alone just waited")
            for p in (host, far):
                p.kill()
                p.wait()
            # one in the room who never answers, and goes; then a player
            link = server.link("SILENT")
            host = self.one("silent", "host", link, 1000000)
            self.said("silent", "host", waits)
            time.sleep(1)
            port = int(server.url.rsplit(":", 1)[1])
            with socket.create_connection(("127.0.0.1", port)) as s:
                s.sendall(b"GET /mechajudgela-SILENT HTTP/1.1\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
                          b"Sec-WebSocket-Key: c2lsZW50\r\nSec-WebSocket-Version: 13\r\n\r\n")
                read = self.said("silent", "host", words, 60)
            end = time.time() + 20
            log = self.path("silent", "host", "log")
            while time.time() < end and log.read_text(errors="replace").count(waits) < 2:
                time.sleep(0.05)
            back = log.read_text(errors="replace").count(waits) == 2
            near = self.one("reached", "join", link, 1000000)
            begun = self.said("silent", "host", "it begins") and self.said("reached", "join", "it begins")
            self.say("reached", read and back and begun,
                     "one who doesn't answer is found and not reached; gone, the host waits again; another can play")
            for p in (host, near):
                p.kill()
                p.wait()


ALL = ["match", "link", "mixed", "mouse", "paced", "desync", "leave", "lost", "refuse", "pause", "quit", "again",
       "unplugged", "volume", "menus", "rtc", "rtc-mixed", "room", "unreached"]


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
        rtc = subprocess.run([str(a.port), "--net-selftest"], capture_output=True).returncode == 0
        skipped = []
        for name in a.only.split(","):
            if name not in ALL:
                ap.error(f"no check {name}")
            if name in ("rtc", "rtc-mixed", "room", "unreached") and not rtc:
                skipped.append(name)
                continue
            getattr(check, name.replace("-", "_"))()
    if skipped:
        print(f"{a.version}: NOT RUN, as this build has no WebRTC (docs/PORT.md, PORT_NETPLAY): {', '.join(skipped)}")
    print(f"{a.version}: " + (f"FAILED: {', '.join(check.failed)}" if check.failed else "all through"))
    sys.exit(bool(check.failed))


if __name__ == "__main__":
    main()
