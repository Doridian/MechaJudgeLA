#!/usr/bin/env python3
"""That a built port carries none of the disc's data (docs/PORT.md, "What a
build carries").

    port/tools/disc_free_check.py --version V FILE_OR_DIR...
    port/tools/disc_free_check.py --package DIR_OR_ZIP...
    port/tools/disc_free_check.py --version V --snapshot DIR

The first needs V's extract and build; the others need no disc, so CI runs
them (docs/PORT.md, "Packages").

--package: what is in a package before it is one (an AppImage's AppDir, the
.app, the page's site) or a .zip: only the files a package has, by their
names, none larger than a program could be, and in none of them what the
disc's executable, missions, movies, SYSTEM.CNF or raw sectors begin with or
always have.  (The loading screens and the demo recordings have nothing of
that kind: they are only kept out by their names, and by the first check.)

--snapshot: port/snapshot/V: symbols.txt is names, addresses and sizes,
exe.json's answers booleans, addresses and one checksum, nothing else.

The first check:  Each FILE (every file under a directory) is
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
import json
import os
import re
import sys
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
EXE = {'us': 'SLUS_007.39', 'eu': 'SLES_014.49', 'de': 'SLES_014.82'}
WINDOW = 32
DISTINCT = 6


# a package's files (port/tools/appimage.py, .github/workflows/build.yml)
PROGRAM = re.compile(r'(^|/)mechajudgela(-(eu|de))?(\.exe)?$')
PACKAGE = re.compile(
    r'(^|/)(index\.html|mechajudgela-(us|eu|de)\.(js|wasm)'                     # the page
    r'|LICENSE|NOTICES\.md|README\.txt|copyright|licenses/[\w.+-]+(/[\w.+-]+)*'  # what goes with it
    r'|AppRun|\.DirIcon|mechajudgela\.(desktop|png|icns)|lib[\w.+-]+\.so[.\d]*'  # an AppImage
    r'|Info\.plist|PkgInfo|_CodeSignature/CodeResources|Applications)$')        # a .app, in its .dmg
LARGEST = 32 << 20
# what the disc's files begin with or always have, none of it in a program
# of the port's (which knows these names as numbers, or without the rest)
MARKS = (
    (b'PS-X EXE', "a PlayStation executable's header"),
    (b'Sony Computer Entertainment', "Sony's libraries or licence"),
    (b'COHS\x3C\0\0\0', "a mission's chunk (SHOC)"),
    (b'LRTC\x18\0\0\0', "a mission's head (CTRL)"),
    (b'VLC0\0\0\x01\xC8', 'a movie'),
    (b'BOOT = cdrom:', 'SYSTEM.CNF'),
)
SYNC = b'\0' + b'\xFF' * 10 + b'\0'


def package_files(path):
    """(name in the package, its bytes, or a link's target) of a directory's
    or a .zip's files"""
    if os.path.isfile(path):
        with zipfile.ZipFile(path) as z:
            for i in z.infolist():
                if not i.is_dir():
                    yield i.filename, z.read(i)
        return
    for base, dirs, names in os.walk(path):
        for n in sorted(names + [d for d in dirs if os.path.islink(os.path.join(base, d))]):
            p = os.path.join(base, n)
            yield os.path.relpath(p, path).replace(os.sep, '/'), b'' if os.path.islink(p) else open(p, 'rb').read()


def check_package(path):
    problems = []
    programs = files = 0
    for name, data in package_files(path):
        files += 1
        programs += bool(PROGRAM.search(name) or name.endswith('.wasm'))
        if not PROGRAM.search(name) and not PACKAGE.search(name):
            problems.append('%s: not a file a package has' % name)
        if len(data) > LARGEST:
            problems.append('%s: %d bytes, more than anything in a package' % (name, len(data)))
        problems += ['%s: %s, at 0x%X' % (name, what, data.find(m)) for m, what in MARKS if m in data]
        at = data.find(SYNC)
        while at >= 0:
            if data[at + 2352:at + 2364] == SYNC:
                problems.append("%s: a disc's raw sectors, at 0x%X" % (name, at))
                break
            at = data.find(SYNC, at + 1)
    if not programs:
        problems.append('no program in it: not a package')
    for p in problems[:40]:
        print('disc_free_check.py: %s: %s' % (path, p))
    if problems:
        sys.exit('disc_free_check.py: %s: %d problems' % (path, len(problems)))
    print("disc_free_check.py: %s: %d files, %d programs: a package's, without a mark of the disc's" % (path, files, programs))


def check_snapshot(path, version):
    """raises ValueError for anything but what port/tools/snapshot.py writes"""
    def want(ok, what):
        if not ok:
            raise ValueError(what)

    with open(os.path.join(path, 'symbols.txt')) as f:
        symbols = [line for line in f.read().splitlines() if not line.startswith('#')]
    for line in symbols:
        want(re.match(r'^[0-9a-f]{8} [0-9a-f]{8} [TD] [A-Za-z_]\w*$', line), 'symbols.txt: %r' % line[:60])
    with open(os.path.join(path, 'exe.json')) as f:
        facts = json.load(f)
    want(set(facts) == {'about', 'version', 'nonzero', 'words', 'fill'}, 'exe.json: its keys')
    want(facts['version'] == version, "exe.json: another version's")
    for k, v in facts['nonzero'].items():
        want(re.match(r'^[0-9A-F]+\+[0-9A-F]+$', k) and v in (0, 1), 'exe.json: nonzero %r: %r' % (k, v))
    for k, v in facts['words'].items():
        want(re.match(r'^[0-9A-F]+$', k) and re.match(r'^(0{8}|80[01][0-9A-F]{5})$', v),
             'exe.json: the word at %r isn\'t an address: %r' % (k, v))
    fill = facts['fill']
    want(set(fill) == {'fnv', 'runs'} and re.match(r'^[0-9A-F]{8}$', fill['fnv']) and
         all(len(r) == 2 and all(isinstance(n, int) for n in r) for r in fill['runs']), 'exe.json: fill')
    print('disc_free_check.py: %s: %d symbols, %d booleans, %d addresses, one checksum: no data'
          % (os.path.relpath(path), len(symbols), len(facts['nonzero']), len(facts['words'])))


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
    least but for the last, and up to 7 bytes before the first: it may go
    over several of the C's variables, and what is beside them may be the
    same by chance"""
    return any(pieces_from(run, at, compiled) for at in range(min(8, len(run))))


def pieces_from(run, at, compiled):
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
    ap.add_argument('--version', choices=sorted(EXE))
    ap.add_argument('--snapshot', metavar='DIR')
    ap.add_argument('--package', nargs='+', metavar='DIR_OR_ZIP', default=[])
    ap.add_argument('paths', nargs='*')
    a = ap.parse_args()
    if not a.version and (a.paths or a.snapshot) or not (a.paths or a.snapshot or a.package):
        ap.error('--package DIR_OR_ZIP..., or --version V with files or --snapshot DIR')
    for p in a.package:
        check_package(p)
    if a.snapshot:
        try:
            check_snapshot(a.snapshot, a.version)
        except (OSError, ValueError) as e:
            sys.exit('disc_free_check.py: %s: %s' % (a.snapshot, e))
    if not a.paths:
        return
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
