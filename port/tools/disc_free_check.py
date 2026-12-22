#!/usr/bin/env python3
"""That a built port carries none of the disc's data (docs/PORT.md, "What a
build carries").

    port/tools/disc_free_check.py --version V FILE_OR_DIR...

Needs V's extract and build.  Each FILE (every file under a directory) is
searched whole for runs of the bytes of every file of the disc's data track.
A run counts at 32 bytes or more with 6 or more different values in it, and
not a counting table.  Any run of a file but the executable fails.

The executable's are told apart by where the port has them from:

- what src/ and include/ write out (the game's own tables and texts, typed as
  C as part of the decompilation) is compiled into the port as it is into
  the PlayStation build: it is looked up in that build's objects
  (build/<v>/src/*.c.o), counted, and passes;
- anything else fails: the port's build must not take it from the
  executable (port/tools/exe_data.py leaves it to port/host/exefill.c, which
  reads the player's disc).

From FutureTankSR's port/tools/disc_free_check.py, after Fuse64's (the same
author: NOTICES.md)."""
import argparse
import glob
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
EXE = {'us': 'SLUS_007.39', 'eu': 'SLES_014.49', 'de': 'SLES_014.82'}
WINDOW = 32
DISTINCT = 6


def says_something(b):
    """not a fill, nor a progression in bytes, halfwords or words"""
    return len(set(b)) >= DISTINCT and all(
        len({(b[i + k] - b[i]) & 0xFF for i in range(len(b) - k)}) >= DISTINCT for k in (1, 2, 4))


def files_of(paths):
    for p in paths:
        if os.path.isdir(p):
            for base, _, names in os.walk(p):
                for n in sorted(names):
                    yield os.path.join(base, n)
        else:
            yield p


def runs(data, index, src):
    """(where in src, where in data, how long) of what they share: src looked
    up every half window, so that any run of a window and a half is found"""
    end = 0
    for j in range(0, len(src) - WINDOW + 1, WINDOW // 2):
        if j < end:
            continue
        win = src[j:j + WINDOW]
        at = index.get(win)
        if at is None or not says_something(win):
            continue
        a, b = j, at
        while a > 0 and b > 0 and src[a - 1] == data[b - 1]:
            a, b = a - 1, b - 1
        end, e = j + WINDOW, at + WINDOW
        while end < len(src) and e < len(data) and src[end] == data[e]:
            end, e = end + 1, e + 1
        yield a, b, end - a


def pieces(run, compiled):
    """whether the run is made of pieces of the C's objects, of 8 bytes at
    least but for the last: it may go over several of the C's variables"""
    at = 0
    while at < len(run):
        n = min(8, len(run) - at)
        if run[at:at + n] not in compiled:
            return False
        while at + n < len(run) and run[at:at + n + 1] in compiled:
            n += 1
        at += n
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--version', required=True, choices=sorted(EXE))
    ap.add_argument('paths', nargs='+')
    a = ap.parse_args()
    disc = os.path.join(ROOT, 'assets', 'disc', 'files')
    objects = sorted(glob.glob(os.path.join(ROOT, 'build', a.version, 'src', '*.c.o')))
    if not os.path.exists(os.path.join(disc, EXE[a.version])) or not objects:
        sys.exit('disc_free_check.py: needs the extract and the build (make VERSION=%s extract, then make)' % a.version)
    compiled = b'\0'.join(open(o, 'rb').read() for o in objects)
    sources = [(os.path.relpath(p, disc), open(p, 'rb').read()) for p in files_of([disc])]
    bad = 0
    for path in files_of(a.paths):
        data = open(path, 'rb').read()
        index = {}
        for i in range(len(data) - WINDOW + 1):
            index.setdefault(data[i:i + WINDOW], i)
        ours = 0
        for name, src in sources:
            for at, where, n in runs(data, index, src):
                if name == EXE[a.version] and pieces(src[at:at + n], compiled):
                    ours += n
                    continue
                bad += 1
                if bad <= 40:
                    print('disc_free_check.py: %s+0x%X: %d bytes of %s+0x%X' % (os.path.relpath(path), where, n, name, at))
        print('disc_free_check.py: %s: %d bytes searched for %d files of the disc; %d bytes the game\'s C itself writes out'
              % (os.path.relpath(path), len(data), len(sources), ours))
    if bad:
        sys.exit('disc_free_check.py: %d runs of the disc\'s data' % bad)
    print('disc_free_check.py: none of the disc\'s data')


if __name__ == '__main__':
    main()
