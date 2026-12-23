#!/usr/bin/env python3
"""The port's window, pace, keyboard and sound without a screen (make
port-window-check; docs/PORT.md, "Tests").  Everything runs on a virtual
display of its own (Xvfb), with SDL's sound
driver that writes to a file, and with a home directory of its own: the
user's display, sound device, settings and saves are never touched.

    port/tools/window_check.py --exe build/port-us/mechajudgela --disc DISC [--frames N] [--only NAME...]

Needs Xvfb and xdotool (in the PATH, or $XVFB and $XDOTOOL).  Checks:

  pace      the frames a second, and that the sound doesn't run dry (once
            at the start may be: the machine's first frames)
  between   a mission with pictures between its frames (--interpolate), on
            displays taken to be faster: the pace and the sound as above, how
            many there were, and the frame hashes a headless run's (only when
            asked for: OpenGL on the CPU may not keep the pace without them)
  same      a run in the window gives the frame hashes a headless one does,
            with either renderer and every picture option
  aspect    the attract loop into its first demo with a wide picture: the
            frame hashes and the game's state (--digest-log) are those of
            a run without, and the wide view was drawn
  keys      keys pressed (xdotool) reach the pad; the run recorded with
            --record-input, played again headless, gives the same hashes
  mouse     the keyboard and the mouse as a PC game has them (xdotool), in a
            mission: the mouse taken by the window, counts that turn the
            player by just so much, a step sideways, the menu and the mouse
            given back, a click on Continue; played again headless
  memory    --more-memory, --enhanced --fast-loads and the settings: every enhancement
            by default, who has the last word, that tests and recordings are
            exact, and the software renderer where OpenGL isn't a graphics card's
  disc      the disc remembered; a zip, damaged and wrong files refused,
            each with its reason
"""
import argparse
import math
import os
import random
import re
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
failed = []


def check(name, ok, what):
    print('%-5s %s: %s' % ('ok' if ok else 'FAIL', name, what), flush=True)
    if not ok:
        failed.append(name)


class Display:
    """an Xvfb of its own, and the environment of what runs on it"""

    def __init__(self, xvfb, work):
        # (a number of its own, with X's lock file, which -displayfd alone
        # doesn't take)
        for n in random.sample(range(100, 1000), 10):
            r, w = os.pipe()
            self.p = subprocess.Popen([xvfb, ':%d' % n, '-displayfd', str(w), '-screen', '0', '1280x800x24',
                                       '-nolisten', 'tcp'], pass_fds=[w], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            os.close(w)
            # up to the newline, written apart: Xvfb dies if the pipe is
            # closed before it
            up = b''
            while not up.endswith(b'\n'):
                c = os.read(r, 16)
                if not c:
                    break
                up += c
            os.close(r)
            if up.endswith(b'\n') and self.p.poll() is None:
                break
            self.p.terminate()
            self.p.wait()
        else:
            sys.exit('window_check.py: Xvfb doesn\'t start')
        home = os.path.join(work, 'home')
        os.makedirs(home, exist_ok=True)
        # nothing of the user's session: no Wayland, no D-Bus, no PATH with dialogs
        self.env = {'DISPLAY': ':%d' % n, 'HOME': home, 'PATH': os.path.join(work, 'bin'), 'LANG': 'C.UTF-8',
                    'SDL_VIDEODRIVER': 'x11', 'SDL_VIDEO_DRIVER': 'x11', 'SDL_AUDIODRIVER': 'disk',
                    'SDL_AUDIO_DRIVER': 'disk', 'SDL_DISKAUDIOFILE': os.path.join(work, 'sound.raw'),
                    'SDL_AUDIO_DISK_OUTPUT_FILE': os.path.join(work, 'sound.raw'), 'LIBGL_ALWAYS_SOFTWARE': '1',
                    # (else SDL's D-Bus starts a session's daemons on this display)
                    'DBUS_SESSION_BUS_ADDRESS': 'unix:path=' + os.path.join(work, 'no-bus'), 'XDG_RUNTIME_DIR': work}
        for k in ('LD_LIBRARY_PATH', 'LIBGL_DRIVERS_PATH', '__EGL_VENDOR_LIBRARY_DIRS'):
            if k in os.environ:
                self.env[k] = os.environ[k]

    def __enter__(self):
        return self

    def __exit__(self, *a):
        self.p.terminate()
        self.p.wait()


class Player:
    """the first player as --game-log's last line has it (port/standins/port_game.c)"""

    def __init__(self, log):
        with open(log, 'rb') as f:
            f.seek(max(0, os.path.getsize(log) - 2000))
            lines = f.read().decode().split('\n')[:-1]
        f = lines[-1].split() if lines else []
        m = re.search(r'keys0=(-?\d+),(-?\d+),(-?\d+),(-?\d+),(-?\d+)', lines[-1]) if lines else None
        self.frame = int(f[2]) if f else 0
        self.there = m is not None
        if m:
            self.x, _, self.z = (((int(v, 16) ^ 0x80000000) - 0x80000000) / 65536 for v in f[11:14])
            self.heading, self.tilt, self.menu = int(f[14], 16) & 0xFFF, int(m.group(2)), m.group(5) != '-1'


def mouse(xvfb, xdotool, work, exe, disc, mission):
    rec, shots, log = (os.path.join(work, n) for n in ('mouse.txt', 'mouse.hash', 'mouse.log'))
    script = os.path.join(work, 'to-mission.txt')
    until = 2300
    with open(script, 'w') as f:
        for l in open(mission):
            if l[0] in '#\n' or int(l.split()[0]) < until:
                f.write(l)
        f.write('%d -\n' % until)
    with Display(xvfb, work) as d:
        with open(shots, 'w') as o:
            p = subprocess.Popen([exe, '--no-dialogs', '--no-settings', '--card1', 'none', '--hash', '--input', script,
                                  '--record-input', rec, '--game-log', log, '--frames', '4200', disc],
                                 env=d.env, stdout=o, stderr=subprocess.DEVNULL)

        def x(*args):
            return subprocess.run([xdotool, *args], env=d.env, capture_output=True, text=True).stdout.strip()

        def at(what, seconds=5):
            end = time.time() + seconds
            while True:
                now = Player(log) if os.path.exists(log) else None
                if now and what(now):
                    return now, True
                if time.time() > end or p.poll() is not None:
                    return now, False
                time.sleep(0.03)

        def pointer():
            return tuple(int(v) for v in re.findall(r'[xy]:(\d+)', x('getmouselocation')))

        def turned(b, c):
            return (c - b + 2048 & 0xFFF) - 2048

        win = x('search', '--sync', '--name', 'MechaJudgeLA').split('\n')[0]
        x('windowfocus', win)
        x('mousemove', '--window', win, '300', '200')
        end = time.time() + 120
        while time.time() < end and p.poll() is None and (not os.path.exists(log) or Player(log).frame < until + 20):
            time.sleep(0.2)
        x('key', 'x') # (does nothing, but says who plays)
        time.sleep(0.4)
        b, there = at(lambda q: q.there)
        for _ in range(40):
            x('mousemove_relative', '--', '5', '0')
        time.sleep(0.3)
        c, _ = at(lambda q: True)
        check('mouse', there and abs(turned(b.heading, c.heading) - 125) <= 1,
              '200 counts to the right turn it by %s (125) of 4096' % (there and turned(b.heading, c.heading)))
        time.sleep(0.3)
        e, _ = at(lambda q: True)
        check('mouse', e.heading == c.heading, 'and no further')
        for _ in range(20):
            x('mousemove_relative', '--', '0', '-5')
        time.sleep(0.6)
        e, _ = at(lambda q: True)
        check('mouse', e.tilt < c.tilt and e.heading == c.heading, 'up: the view looks up, %s to %s' % (c.tilt, e.tilt))
        # a heading of 0 looks along z, 1024 along x
        b = e
        x('keydown', 'd')
        time.sleep(0.7)
        x('keyup', 'd')
        time.sleep(0.2)
        c, _ = at(lambda q: True)
        h = c.heading * math.pi / 2048
        ahead = (c.x - b.x) * math.sin(h) + (c.z - b.z) * math.cos(h)
        side = (c.x - b.x) * math.cos(h) - (c.z - b.z) * math.sin(h)
        check('mouse', c.heading == b.heading and side > 0.1 and abs(ahead) < side / 5,
              'D goes to the right: %.2f, ahead %.2f, turned %d' % (side, ahead, turned(b.heading, c.heading)))
        x('key', 'Escape')
        _, menu = at(lambda q: q.menu)
        check('mouse', menu, 'Escape opens the menu')
        time.sleep(0.8)
        b, _ = at(lambda q: True)
        # (seen to say nothing once, on a busy machine)
        for _ in range(10):
            r = subprocess.run([xdotool, 'getwindowgeometry', '--shell', win], env=d.env, capture_output=True, text=True)
            size = dict(l.split('=') for l in r.stdout.split('\n') if '=' in l)
            if 'HEIGHT' in size:
                break
            print('      xdotool getwindowgeometry: %d, %r' % (r.returncode, r.stderr), flush=True)
            time.sleep(0.5)
        else:
            check('mouse', False, 'the window has no size (the program: %s)' % p.poll())
            p.kill()
            p.wait()
            return
        w, tall = int(size['WIDTH']), int(size['HEIGHT'])
        # Continue: the first line, 88 of 240 down (as large as the window at 4:3)
        px, py = w // 2 - tall // 10, tall * 88 // 240
        x('mousemove', '--window', win, str(px), str(py))
        time.sleep(0.2)
        free = pointer()
        check('mouse', free == (int(size['X']) + px, int(size['Y']) + py) and at(lambda q: True)[0].heading == b.heading,
              'the pointer is free there, and turns nobody: at %d,%d' % free)
        x('click', '1')
        _, closed = at(lambda q: not q.menu)
        time.sleep(0.3)
        b, _ = at(lambda q: True)
        x('mousemove_relative', '--', '-40', '0')
        time.sleep(0.3)
        c, _ = at(lambda q: True)
        check('mouse', closed and abs(turned(b.heading, c.heading) + 25) <= 1,
              'a click on Continue goes on, and the mouse turns again: %d (-25)' % turned(b.heading, c.heading))
        code = p.wait(timeout=90)
    again = subprocess.run([exe, '--no-dialogs', '--no-settings', '--card1', 'none', '--headless', '--hash', '--input', rec,
                            '--frames', '4200', disc], env=d.env, capture_output=True, text=True, timeout=240).stdout
    check('mouse', code == 0 and again == open(shots).read() and len(again) > 0, 'recorded, and played again headless: the same frames')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--exe', required=True)
    ap.add_argument('--disc', required=True)
    ap.add_argument('--zip', help='the zip the disc came in')
    ap.add_argument('--attract', help='tools/inputs/attract.<v>.txt')
    ap.add_argument('--mission', help='port/tests/inputs/mission1.<v>.txt')
    ap.add_argument('--work', default=os.path.join(ROOT, 'build', 'window-check'))
    ap.add_argument('--frames', type=int, default=600)
    ap.add_argument('--rate', type=float, default=59.94, help='the game\'s frames a second')
    ap.add_argument('--only', nargs='*', default=['pace', 'same', 'aspect', 'keys', 'mouse', 'memory', 'disc'])
    a = ap.parse_args()
    xvfb = os.environ.get('XVFB') or shutil.which('Xvfb')
    xdotool = os.environ.get('XDOTOOL') or shutil.which('xdotool')
    if not xvfb or not xdotool:
        print('window_check.py: skipped: no Xvfb or no xdotool')
        return
    work = os.path.abspath(a.work)
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(os.path.join(work, 'bin'))
    exe, disc = os.path.abspath(a.exe), os.path.abspath(a.disc)
    script = os.path.join(work, 'menu.txt')
    open(script, 'w').write('0 -\n420 START\n424 -\n560 START\n564 -\n')

    def run(d, *opts, disc=disc, timeout=120, env=None):
        r = subprocess.run([exe, '--no-dialogs', '--no-settings', *opts] + ([disc] if disc else []),
                           env=env or d.env, capture_output=True, text=True, timeout=timeout)
        return r

    if 'pace' in a.only:
        # (Xvfb says 60 Hz whatever it is asked for: other rates are
        # port/tests/test_pace.c's.  The sound's file takes 441 samples each 10 ms)
        # (the plain picture: the default one is for a graphics card, not this display's software OpenGL)
        for o in (['--renderer', 'soft'], ['--original', '--renderer', 'gl'], ['--no-vsync']):
            # (a time is the machine's too: tried again when others keep it busy)
            for _ in range(3):
                with Display(xvfb, work) as d:
                    r = run(d, *o, '--pace-stats', '--sound-buffer', '441', '--frames', str(a.frames))
                m = re.search(r'pace: (\d+) frames, ([\d.]+) a second.*longest ([\d.]+), frame (\d+)\).*', r.stderr)
                s = re.search(r'sound: .*run dry (\d+) times, (\d+)', r.stderr)
                ok = r.returncode == 0 and m and s
                if ok:
                    n, rate, longest, at = int(m.group(1)), float(m.group(2)), float(m.group(3)) / 1e3, int(m.group(4))
                    # the first pictures (Mesa's software OpenGL compiles its
                    # shaders at them) may take long: the rate is without that one
                    if at < 60:
                        rate = (n - 1) / (n / rate - longest)
                    ok = abs(rate - a.rate) < a.rate * 0.012 and int(s.group(1)) <= 1 and s.group(2) == '0'
                if ok:
                    break
            check('pace', ok, ' '.join(o) + ': ' + (m.group(0) + '\n      ' + s.group(0) if m and s else r.stderr))

    if 'between' in a.only and a.mission:
        # (the display taken to be faster than the game: nothing here waits for a refresh)
        frames = 3600
        base = ['--input', os.path.abspath(a.mission), '--card1', 'blank', '--card2', 'blank', '--hash', '--frames', str(frames)]
        with Display(xvfb, work) as d:
            want = run(d, '--headless', *base).stdout
        for hz in (2 * round(a.rate), 60 if a.rate < 55 else 90, 144):
            for _ in range(3): # (as above)
                with Display(xvfb, work) as d:
                    r = run(d, '--interpolate', '--test-hz', '%g' % hz, '--pace-stats', '--sound-buffer', '441', *base, timeout=300)
                m = re.search(r'pace: (\d+) frames, ([\d.]+) a second.*longest ([\d.]+), frame (\d+)\).* (\d+) between', r.stderr)
                s = re.search(r'sound: .*run dry (\d+) times, (\d+)', r.stderr)
                ok = r.returncode == 0 and m and s and r.stdout == want
                if not ok or (abs(float(m.group(2)) - a.rate) < a.rate * 0.012 and int(s.group(1)) <= 1 and int(m.group(5)) > 0):
                    break
                ok = False
            check('between', ok, '%g Hz (OpenGL on the CPU leaves out what it has no time for; how many come is the test pace\'s): ' % hz + (m.group(0) + '\n      ' + s.group(0) if m and s else r.stderr)
                  + ('' if r.stdout == want else '\n      the hashes differ'))

    if 'same' in a.only:
        with Display(xvfb, work) as d:
            base = ['--hash', '--input', script, '--frames', str(a.frames)]
            want = run(d, '--headless', *base).stdout
            check('same', want.count('\n') == a.frames, 'headless, %d frames' % want.count('\n'))
            for o in (['--renderer', 'soft'], ['--renderer', 'gl'], ['--fullscreen', '--scale', '0'],
                      ['--scale', '3', '--msaa', '4', '--perspective', '--no-wobble', '--bilinear', '--no-dither'], ['--enhanced']):
                r = run(d, '--fast', *base, *o)
                check('same', r.stdout == want, 'window, ' + ' '.join(o))

    if 'aspect' in a.only and a.attract:
        def digest(f):
            return open(os.path.join(work, f), 'rb').read()

        with Display(xvfb, work) as d:
            base = ['--hash', '--input', os.path.abspath(a.attract), '--frames', '10000']
            dig = os.path.join(work, 'got.dig')
            for o in (['--aspect', '16:9'], ['--enhanced', '--no-more-memory', '--scale', '1', '--msaa', '1'],
                      ['--aspect', '16:9', '--more-memory']):
                want = run(d, '--headless', *base, '--digest-log', os.path.join(work, 'want.dig'),
                           *(['--more-memory'] if '--more-memory' in o else []), timeout=600).stdout
                p = subprocess.Popen([exe, '--no-dialogs', '--no-settings', '--fast', *base, '--pace-stats', '--digest-log',
                                      dig, *o, disc], env=d.env, stdout=open(os.path.join(work, 'aspect.hash'), 'w'),
                                     stderr=open(os.path.join(work, 'aspect.log'), 'w'))
                sizes = 0
                if o[0] == '--enhanced': # (the picture's shape the window's: it changes all along)
                    win = subprocess.run([xdotool, 'search', '--sync', '--name', 'MechaJudgeLA'], env=d.env,
                                         capture_output=True, text=True).stdout.split('\n')[0]
                    while p.poll() is None:
                        w, h = ((1280, 540), (640, 480), (1280, 720), (500, 700))[sizes % 4]
                        subprocess.run([xdotool, 'windowsize', win, str(w), str(h)], env=d.env, capture_output=True)
                        sizes += 1
                        time.sleep(0.7)
                p.wait(timeout=600)
                m = re.search(r'wide: (\d+) views', digest('aspect.log').decode())
                check('aspect', digest('aspect.hash').decode() == want and digest('got.dig') == digest('want.dig') and m
                      and int(m.group(1)) > 100,
                      'window, %s: %s' % (' '.join(o), m.group(0) + (', %d sizes' % sizes if sizes else '') if m else 'no wide view'))

    if 'keys' in a.only:
        rec, shots = os.path.join(work, 'rec.txt'), os.path.join(work, 'keys.hash')
        with Display(xvfb, work) as d:
            with open(shots, 'w') as o:
                p = subprocess.Popen([exe, '--no-dialogs', '--no-settings', '--controls', 'pad', '--key', 'L1=Left Shift', '--hash',
                                      '--record-input', rec, '--frames', '900', disc], env=d.env, stdout=o,
                                     stderr=subprocess.DEVNULL)

            def x(*args):
                return subprocess.run([xdotool, *args], env=d.env, capture_output=True, text=True).stdout.strip()

            win = x('search', '--sync', '--name', 'MechaJudgeLA').split('\n')[0]
            x('windowfocus', win)
            time.sleep(3)
            keys = [('Return', 'START'), ('x', 'CROSS'), ('Up', 'UP'), ('Left', 'LEFT'), ('q', None),
                    ('shift', 'L1'), ('z', 'SQUARE'), ('Return', 'START')]
            for k, b in keys:
                x('keydown', k)
                time.sleep(0.15)
                x('keyup', k)
                time.sleep(0.25)
            x('keydown', 'alt', 'key', 'Return', 'keyup', 'alt') # (fullscreen: not a START)
            p.wait(timeout=60)
            pressed = [l.split()[1:] for l in open(rec) if not l.rstrip().endswith('-')]
            want = [[b] for k, b in keys if b]
            check('keys', pressed == want, 'pressed %s' % ' '.join('+'.join(q) for q in pressed))
            again = run(d, '--headless', '--hash', '--input', rec, '--frames', '900').stdout
            check('keys', again == open(shots).read() and len(again) > 0, 'played again headless: the same frames')

    if 'mouse' in a.only and a.mission:
        mouse(xvfb, xdotool, work, exe, disc, a.mission)

    if 'memory' in a.only:
        conf = os.path.join(work, 'settings.txt')
        lifted, hashed = 'memory: without', ['--hash']
        fast = 'loads: as fast'
        with Display(xvfb, work) as d:
            # (the renderer that nobody asked for: this display's OpenGL is the processor's, or there is none)
            for opts, env, want in (([], {}, "OpenGL here is the processor's"), (['--original'], {}, None),
                                    (['--renderer', 'gl'], {}, 'OpenGL: '), (['--enhanced', '--scale', '1'], {}, 'OpenGL: '),
                                    ([], {'SDL_OPENGL_LIBRARY': '/none.so', 'SDL_VIDEO_GL_DRIVER': '/none.so'}, 'no OpenGL 3.3 here')):
                r = subprocess.run([exe, '--no-dialogs', '--any-disc', '--fast', '--no-settings', '--frames', '3', *opts, disc],
                                   env=dict(d.env, **env), capture_output=True, text=True, timeout=60)
                shown = "software renderer's picture is shown" in r.stderr
                check('memory', r.returncode == 0 and shown == bool(want and want != 'OpenGL: ') and
                      (want in r.stderr if want else 'OpenGL' not in r.stderr),
                      '%s%s: %s' % (' '.join(opts) or 'no option', ', no OpenGL' if env else '',
                                    'the software renderer, with a word' if shown else (want or 'the software renderer').strip(': ')))
            for lines, opts, want in (
                    ('', [], 1), ('', ['--original'], 0), ('', ['--original', '--more-memory'], 1), ('', ['--enhanced'], 1),
                    ('', ['--no-more-memory'], 0), ('no-more-memory', [], 0), ('original', [], 0),
                    ('original\nmore-memory', [], 1), ('original', ['--enhanced'], 1), ('scale 2', [], 1),
                    ('', ['--enhanced', '--no-more-memory'], 0), ('more-memory', [], 1), ('enhanced', [], 1),
                    ('enhanced\nno-more-memory', [], 0), ('enhanced', ['--original'], 0),
                    ('more-memory', ['--no-more-memory'], 0),
                    ('enhanced', hashed, 0), ('more-memory', ['--input', script], 0),
                    ('more-memory', ['--record-input', os.path.join(work, 'r.txt')], 0),
                    ('enhanced', ['--headless'], 0), ('', ['--enhanced', *hashed], 0),
                    ('', ['--more-memory', *hashed], 1), ('', ['--headless', '--more-memory'], 1)):
                open(conf, 'w').write(lines + '\n')
                r = subprocess.run([exe, '--no-dialogs', '--any-disc', '--fast', '--settings', conf, '--frames', '3', *opts, disc],
                                   env=d.env, capture_output=True, text=True, timeout=60)
                # (--fast-loads goes as --more-memory does, but where that is named by itself)
                alone = 'more-memory' in lines + ' '.join(opts)
                check('memory', r.returncode == 0 and 'memory: ' in r.stderr and (lifted in r.stderr) == bool(want)
                      and (alone or (fast in r.stderr) == bool(want)),
                      '%s; settings: %s: %s' % (' '.join(opts) or 'no option', lines.replace('\n', ', ') or 'none',
                                                'lifted' if want else 'exact') + ('' if r.returncode == 0 else r.stderr))

            for lines, opts, want in (('no-fast-loads', [], 0), ('no-fast-loads', ['--fast-loads'], 1), ('original\nfast-loads', [], 1),
                                      ('', ['--fast-loads', *hashed], 1), ('fast-loads', hashed, 0)):
                open(conf, 'w').write(lines + '\n')
                r = subprocess.run([exe, '--no-dialogs', '--any-disc', '--fast', '--settings', conf, '--frames', '3', *opts, disc],
                                   env=d.env, capture_output=True, text=True, timeout=60)
                check('memory', r.returncode == 0 and 'loads: ' in r.stderr and (fast in r.stderr) == bool(want),
                      '%s; settings: %s: loads %s' % (' '.join(opts) or 'no option', lines.replace('\n', ', ') or 'none',
                                                      'fast' if want else "at the drive's pace"))

    if 'disc' in a.only:
        with Display(xvfb, work) as d:
            shutil.rmtree(d.env['HOME'])
            os.makedirs(d.env['HOME'])
            r = run(d, '--frames', '5')
            check('disc', r.returncode == 0 and 'checking' in r.stderr, 'given, its sha1 checked')
            r = run(d, '--frames', '5', disc=None)
            check('disc', r.returncode == 0 and 'played last' in r.stderr and 'checking' not in r.stderr, 'remembered')
            bad = os.path.join(work, 'other.zip')
            open(bad, 'wb').write(b'PK' + bytes(5000))
            iso = os.path.join(work, 'game.iso')
            open(iso, 'wb').write(bytes(32769) + b'CD001' + bytes(9000))
            dam = os.path.join(work, 'damaged.bin')
            b = disc if disc.endswith('.bin') else os.path.join(os.path.dirname(disc), next(
                f for f in os.listdir(os.path.dirname(disc)) if f.endswith('.bin')))
            shutil.copyfile(b, dam)
            with open(dam, 'r+b') as f:
                f.seek(200 << 20)
                f.write(b'x')
            for f, why in ((os.path.join(work, 'none.cue'), "can't open"), (bad, "isn't a zip"), (iso, 'an .iso'),
                           (dam, "isn't the original disc")):
                r = run(d, '--frames', '5', disc=f)
                check('disc', r.returncode == 1 and why in r.stderr, r.stderr.strip().split('\n')[-1])
            r = run(d, '--frames', '5', '--any-disc', disc=dam)
            check('disc', r.returncode == 0, 'the damaged one with --any-disc')
            os.remove(dam)
            if a.zip:
                r = run(d, '--frames', '5', disc=os.path.abspath(a.zip))
                check('disc', r.returncode == 0 and 'unpacking' in r.stderr, 'the zip, unpacked')
                r = run(d, '--frames', '5', disc=os.path.abspath(a.zip))
                check('disc', r.returncode == 0 and 'unpacking' not in r.stderr, 'the zip again, as it was unpacked')
            # a dialog (a zenity of the test's own)
            home2 = dict(d.env, HOME=os.path.join(work, 'home2'))
            z = os.path.join(work, 'bin', 'zenity')
            open(z, 'w').write('#!%s\necho "%s"\n' % (shutil.which('sh'), disc))
            os.chmod(z, 0o755)
            r = subprocess.run([exe, '--no-settings', '--frames', '5'], env=home2, capture_output=True, text=True,
                               timeout=60)
            check('disc', r.returncode == 0, 'picked in the file dialog')
    shutil.rmtree(os.path.join(work, 'home'), ignore_errors=True)
    shutil.rmtree(os.path.join(work, 'home2'), ignore_errors=True)
    if failed:
        sys.exit('window_check.py: %d failed' % len(failed))


if __name__ == '__main__':
    main()
