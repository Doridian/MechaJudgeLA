#!/usr/bin/env node
// The port in the browser, checked without a screen (make web-test;
// docs/PORT.md, "In the browser"): headless Chromium, Firefox or WebKit
// (Safari's engine), muted, with a profile
// of its own that is thrown away.  The disc goes nowhere but there.  After
// FutureTankSR's port/tools/web_check.mts (the same author: NOTICES.md).
//
//   node port/tools/web_check.mts --version us --page build/web-us/site
//        --node build/web-node-us/mechajudgela.js --native build/port-us/mechajudgela
//        --disc DISC.cue [--zip DISC.zip] [--work DIR] [--only NAME,...]
//        [--browser chromium|firefox|webkit]
//
// Needs playwright-core (`npm ci` in the repository's root) and Chromium
// ($CHROMIUM, or chromium in the PATH), or $FIREFOX or $WEBKIT and what goes
// with them (web_browsers.sh).  What can't be checked is NOT RUN, never ok.  Checks:
//
//   node      node's build gives the native one's picture hashes and sound,
//             over a walk through the menus (tools/inputs/menus.<v>.txt)
//   disc      the disc given as .cue and .bin, as .bin, as the zip; kept over a visit;
//             wrong and damaged files refused, each with its reason
//   defaults  what the settings are for somebody new, with WebGL 2 on the graphics
//             chip, without, on a phone; for somebody who chose something before
//             they were the enhancements; and what the program is given
//   loads     a mission's loads with --fast-loads: the native hashes, and how long
//             each takes at the game's own pace, with it and without
//   same      the page gives the native hashes over the walk: both renderers,
//             and every enhancement; and WebGL's picture compared with the
//             software renderer's (the hashes are always the latter's)
//   mission   the same for a mission played (port/tests/inputs/mission1.<v>.txt):
//             node's build, and the page with both renderers; and node's and
//             the page without the PlayStation's memory limits (--more-memory);
//             and 16:9, with a wide picture in most of the mission's frames
//   view      a match of two with each player's view alone (--view): the
//             hashes the native build has for the split screen
//   wide      a demo of the attract loop 16:9: the native hashes, and the sides drawn
//   pace      the frames a second, and that the sound's queue doesn't run dry
//   between   the frames a second with the pictures between them (--interpolate)
//             in a mission, and how many there are: only when asked for, as a
//             mission in WebGL on the CPU may not keep its pace without them either
//   keys      the keyboard, a game controller (a made-up one) and the on-screen
//             buttons reach the game's pads
//   mouse     the keyboard and the mouse as a PC game has them: the mouse taken
//             and turning the player by just what it moved, a step sideways,
//             the menu and the mouse back when the browser lets it go, a
//             click that takes it again; the page's table of keys
//   phone     the page and the on-screen controls on small screens, both ways
//             round: each control, two thumbs, a sliding one; nothing scrolls;
//             the page's menu over the game
//   away      the page hidden and back, the sound with it; WebGL's memory taken
//             away and given back
//   slow      a machine that can't keep up: the picture made to cost less, a
//             step at a time; and one that can: left alone
//   memory    the browser's memory at its highest, taking the disc and playing
//   storage   a browser that keeps nothing: played from the picked file
//   full      full screen and back
//   card      a game saved on the page's memory card as the native build saves
//             it, kept over a visit; another card put in while playing
//   net       online matches over WebRTC on this machine, with a signaling
//             server of the check's own: the native build and the page, both
//             ways round, and two pages: the pads and the state's digests the
//             same; the page's Host, Join, link and Leave, what it says of
//             the other player (paused, left, found but not to be reached),
//             and no match without a server; a page in the
//             background, one that stands still for 6 seconds and for 20; and
//             Firefox or WebKit against Chromium
import { spawn, spawnSync } from 'node:child_process';
import type { ChildProcess } from 'node:child_process';
import fs from 'node:fs';
import http from 'node:http';
import os from 'node:os';
import path from 'node:path';
import * as bundled from 'playwright-core';
import type { BrowserContext, CDPSession, Page } from 'playwright-core';

const opt: Record<string, string> = { version: 'us', browser: 'chromium', work: 'build/web-check', secs: '12' };
for (let i = 2; i < process.argv.length; i += 2) opt[process.argv[i].replace(/^--/, '')] = process.argv[i + 1];
type Engine = 'chromium' | 'firefox' | 'webkit';
const ENGINES: Record<Engine, string> = { chromium: 'Chromium', firefox: 'Firefox', webkit: 'WebKit' };
function engine(name: string): Engine {
  if (name === 'chromium' || name === 'firefox' || name === 'webkit') return name;
  console.error(`web_check.mts: --browser ${name}: chromium, firefox or webkit`);
  process.exit(2);
}
const E = engine(opt.browser);
/* an option that must be given */
function given(name: string): string {
  if (!(name in opt)) {
    console.error(`web_check.mts: --${name} is missing (see the top of this file)`);
    process.exit(2);
  }
  return opt[name];
}
/* what must be there */
function there<T>(v: T | null | undefined, what: string): T {
  if (v === null || v === undefined) throw new Error('web_check.mts: no ' + what);
  return v;
}
const V = opt.version, RATE = V === 'us' ? 59.94 : 50;
/* the browser's program; '' when it isn't there */
function browserProgram(): string {
  const given = { chromium: process.env.CHROMIUM, firefox: process.env.FIREFOX, webkit: process.env.WEBKIT }[E];
  if (given || E !== 'chromium') return given ?? '';
  return spawnSync('sh', ['-c', 'readlink -f "$(command -v chromium)"'], { encoding: 'utf8' }).stdout.trim();
}
const program = browserProgram();
if (!program || !fs.existsSync(program)) {
  console.log(`NOT RUN  ${ENGINES[E]}: it isn't here` + (E === 'chromium' ? ' ($CHROMIUM, or chromium in the PATH)' :
              ` ($${E.toUpperCase()}: docs/PORT.md, "Firefox and Safari")`));
  process.exit(0);
}
const only = (opt.only ?? (E === 'chromium' ? 'node,' : '') + 'disc,defaults,same,mission,loads,view,wide,pace,keys,mouse,phone,away,slow,memory,storage,full,card,net').split(',');
const work = path.resolve(opt.work);
fs.rmSync(work, { recursive: true, force: true });
fs.mkdirSync(work, { recursive: true });
let failed = 0;
function check(name: string, ok: boolean, what: string): void {
  console.log(`${ok ? 'ok   ' : 'FAIL '} ${name}: ${what}`);
  if (!ok) failed++;
}

const here = path.dirname(new URL(import.meta.url).pathname);
/* a walk: its script, its frames, and what the native build gives */
interface Walk { name: string; file: string; text: string; frames: number; native: string; options: string[] }
function script(name: string, dir = '../../tools/inputs'): Walk {
  const file = path.resolve(here, dir, `${name}.${V}.txt`), text = fs.readFileSync(file, 'utf8');
  return { name, file, text, frames: Number(there(/^# length: (\d+)/m.exec(text), 'length in ' + file)[1]), native: '', options: [] };
}
const menus = script('menus');
const disc = path.resolve(given('disc'));
const bin = path.join(path.dirname(disc), there(fs.readdirSync(path.dirname(disc)).find(f => f.endsWith('.bin')), '.bin beside ' + disc));
const nativeProgram = path.resolve(given('native')), site = path.resolve(given('page'));

// ---- the native build, and node's
function run(cmd: string, args: string[]): string {
  const r = spawnSync(cmd, args, { encoding: 'utf8', maxBuffer: 1 << 28 });
  if (r.status !== 0) console.log(r.stderr.split('\n').slice(-15).join('\n'));
  return r.stdout;
}
const args = (w: Walk, wav: string): string[] =>
  ['--headless', '--hash', '--frames', String(w.frames), '--input', w.file, '--wav', path.join(work, wav), ...w.options, disc];
function native(w: Walk): void {
  w.native = run(nativeProgram, args(w, 'native.wav'));
  check('native', w.native.split('\n').length === w.frames + 1,
        `${w.name}: ${w.frames} frames, ${new Set(w.native.split('\n').map(l => l.split(' ')[1])).size} different pictures`);
}
/* node's build, just after native(w) */
function node(w: Walk): void {
  const got = run(process.execPath, [path.resolve(given('node')), ...args(w, 'node.wav')]);
  check('node', got === w.native, `${w.name}: the native pictures`);
  check('node', fs.readFileSync(path.join(work, 'node.wav')).equals(fs.readFileSync(path.join(work, 'native.wav'))),
        `${w.name}: the native sound`);
}
native(menus);
if (only.includes('node')) node(menus);
/* (the port's own: tools/inputs/mission1 is timed for a PlayStation's
   loading, and pauses the port's game) */
const mission = script('mission1', '../tests/inputs');
const WIDE = 2000;   /* the fewest wide pictures of its some 5,000 frames */
if (only.includes('mission')) {
  native(mission);
  if (E === 'chromium') node(mission);
}
/* (and that WebAssembly has the memory for it) */
const crowd: Walk = { ...mission, name: 'mission1 with --more-memory', options: ['--more-memory'] };
if (only.includes('mission')) {
  native(crowd);
  if (E === 'chromium') node(crowd);
}

const quick: Walk = { ...mission, name: 'mission1 with --fast-loads', options: ['--fast-loads'] };
if (only.includes('loads')) {
  native(quick);
  if (E === 'chromium') node(quick);
}

// ---- the page
const types: Record<string, string | undefined> = { '.html': 'text/html', '.js': 'text/javascript', '.wasm': 'application/wasm' };
const srv = http.createServer((q, r) => {
  const p = new URL(q.url || '/', 'http://x').pathname;
  fs.readFile(path.join(site, path.normalize(p === '/' ? '/index.html' : p)), (e, d) => {
    r.writeHead(e ? 404 : 200, { 'Content-Type': types[path.extname(p)] || 'text/html', 'Cache-Control': 'no-store' });
    r.end(e ? '' : d);
  });
});
const profile = path.join(work, 'profile');
/* (Playwright and a Firefox or WebKit of its own speak a protocol that
   changes between its releases: $PLAYWRIGHT_CORE is the one they came with) */
const playwright: typeof bundled = process.env.PLAYWRIGHT_CORE && E !== 'chromium' ?
  await import(path.join(process.env.PLAYWRIGHT_CORE, 'index.mjs')) : bundled;
let ctx: BrowserContext | null = null, port = 0;
let hashes: string[] = [], log: string[] = [], pads: string[] = [], errors: string[] = [];

/* no sound out of this machine: Chromium has a switch for it, the others get a
   PulseAudio of the check's own ($PULSEAUDIO, the program) whose one device
   throws it away, or no device at all, and then the sound isn't checked.
   And OpenGL on the CPU, unless WEB_CHECK_GPU=1 */
const quiet: Record<string, string> = {};
for (const k in process.env) quiet[k] = process.env[k] ?? '';
let soundServer: ChildProcess | null = null;
if (E !== 'chromium') {
  /* (a socket's path is short: not in the work directory) */
  const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mj-sound-')), socket = path.join(dir, 'native');
  const alsa = path.join(dir, 'asound.conf');
  fs.writeFileSync(alsa, 'pcm.!default { type null }\nctl.!default { type null }\n');
  Object.assign(quiet, { ALSA_CONFIG_PATH: alsa, PULSE_SERVER: 'unix:' + socket, PIPEWIRE_REMOTE: path.join(dir, 'none'),
                         GST_REGISTRY: path.join(dir, 'gst') });
  if (process.env.WEB_CHECK_GPU !== '1') Object.assign(quiet, { LIBGL_ALWAYS_SOFTWARE: '1', LP_NUM_THREADS: '2' });
  quiet.LD_LIBRARY_PATH = E === 'firefox' ? process.env.WEB_CHECK_LIBS ?? '' : '';
  if (process.env.PULSEAUDIO) {
    soundServer = spawn(process.env.PULSEAUDIO, ['-n', '--daemonize=no', '--use-pid-file=no', '--exit-idle-time=-1', '--disable-shm=yes',
      '-L', `module-native-protocol-unix socket=${socket} auth-anonymous=1`, '-L', 'module-null-sink rate=48000'],
      { stdio: 'ignore', env: { ...quiet, HOME: dir, XDG_RUNTIME_DIR: dir, XDG_CONFIG_HOME: dir, PULSE_STATE_PATH: dir, PULSE_RUNTIME_PATH: dir, LD_LIBRARY_PATH: '',
                                 DBUS_SESSION_BUS_ADDRESS: 'unix:path=' + path.join(dir, 'none') } });   /* (not the desktop's: its name is taken there, and it would end) */
    for (let n = 0; n < 100 && !fs.existsSync(socket); n++) await new Promise(ok => setTimeout(ok, 50));
    await new Promise(ok => setTimeout(ok, 500));
    if (soundServer.exitCode !== null) {
      console.log('FAIL  sound: $PULSEAUDIO ended by itself');
      process.exit(1);
    }
  }
  process.on('exit', () => { soundServer?.kill(); fs.rmSync(dir, { recursive: true, force: true }); });
}
const CHROMIUM_ARGS = ['--mute-audio', '--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'];
/* A browser gives a page's own addresses to the other player as names (.local), which the other's machine asks the
   network for (multicast DNS).  Not every machine can: bengalfox can't, and then two pages there never connect.
   That is the machine's and not the page's, so the matches' browsers give their addresses as they are.  (Of several
   --disable-features the last counts: this replaces Playwright's, for the matches alone) */
const OPEN_ADDRESSES = '--disable-features=WebRtcHideLocalIpsWithMdns';
const silent = E !== 'chromium' && !soundServer;   /* nothing to hear with */
if (silent) console.log('NOT RUN  sound: no $PULSEAUDIO, so nothing says whether it plays');

/* small: a phone's screen, touched (Firefox has no such mode, but touches) */
async function browser(small = false, addresses = false): Promise<Page> {
  if (ctx) await ctx.close();
  // (a profile's cache may be large; the disc is in it)
  ctx = await playwright[E].launchPersistentContext(profile, {
    executablePath: program, headless: true, acceptDownloads: true, env: quiet,
    viewport: small ? { width: 844, height: 390 } : { width: 1280, height: 800 },
    ...(small ? { hasTouch: true, deviceScaleFactor: 2, isMobile: E === 'firefox' ? undefined : true } : {}),
    args: E === 'chromium' ? [...CHROMIUM_ARGS, ...(addresses ? [OPEN_ADDRESSES] : [])] : [],
    firefoxUserPrefs: E === 'firefox' ? { 'webgl.force-enabled': true, 'media.volume_scale': '0.0', 'media.peerconnection.ice.obfuscate_host_addresses': false } : undefined });
  // the pictures' hashes are the console's lines, and the pads' (--record-input /dev/stdout)
  const page = ctx.pages()[0] || await ctx.newPage();
  page.on('console', m => {
    const t = m.text();
    if (/^\d+ [0-9a-f]{8}$/.test(t)) hashes.push(t);
    else if (/^\d+ (-|2:-|(2:)?[A-Z])/.test(t)) pads.push(t);
    else log.push(t);
  });
  page.on('pageerror', e => errors.push(e.message));
  // WebGL 2 said to be a graphics chip's (?gpu=1): the check's is the CPU's
  await page.addInitScript(() => {
    if (!new URLSearchParams(location.search).has('gpu')) return;
    const context: (this: HTMLCanvasElement, kind: string, options?: object) => unknown = Reflect.get(HTMLCanvasElement.prototype, 'getContext');
    Reflect.set(HTMLCanvasElement.prototype, 'getContext', function (this: HTMLCanvasElement, kind: string, options?: object) {
      return context.call(this, kind, { ...options, failIfMajorPerformanceCaveat: false });
    });
    const parameter: (this: WebGL2RenderingContext, what: number) => unknown = Reflect.get(WebGL2RenderingContext.prototype, 'getParameter');
    Reflect.set(WebGL2RenderingContext.prototype, 'getParameter', function (this: WebGL2RenderingContext, what: number) {
      return what === 0x9246 || what === 0x1F01 ? 'a chip of the check\'s' : parameter.call(this, what);
    });
  });
  // a display of ?hz= a second
  await page.addInitScript(() => {
    const ms = 1000 / Number(new URLSearchParams(location.search).get('hz') ?? 0);
    if (!Number.isFinite(ms)) return;
    let next = 0;
    window.requestAnimationFrame = f => {
      const t = performance.now();
      next = Math.max(next + ms, t);
      return window.setTimeout(() => { f(performance.now()); }, next - t);
    };
  });
  // a page that goes away (window.__away(true)) as a browser's tab does: hidden, and without
  // animation frames, its timers held to one a second; and a machine too slow by window.__load ms in each of them
  await ctx.addInitScript(() => {
    let away = false;
    const real = Object.getOwnPropertyDescriptor(Document.prototype, 'hidden')?.get;
    const hidden = (): boolean => away || Boolean(real?.call(document));
    Object.defineProperty(document, 'hidden', { get: hidden });
    Object.defineProperty(document, 'visibilityState', { get: () => hidden() ? 'hidden' : 'visible' });
    const frame = window.requestAnimationFrame.bind(window), late: FrameRequestCallback[] = [];
    window.__load = 0;
    const timer = window.setTimeout.bind(window);
    window.setTimeout = ((f: () => void, ms?: number) => timer(f, away ? Math.max(ms ?? 0, 1000) : ms)) as typeof window.setTimeout;
    window.requestAnimationFrame = f => away ? late.push(f) : frame(t => {
      for (const end = performance.now() + window.__load; performance.now() < end;) { /* busy */ }
      f(t);
    });
    window.__away = on => {
      away = on;
      document.dispatchEvent(new Event('visibilitychange'));
      if (!on) late.splice(0).forEach(f => { window.requestAnimationFrame(f); });
    };
  });
  // a controller of the test's own, plugged in by window.__plug()
  await page.addInitScript(() => {
    const b: GamepadButton[] = Array.from({ length: 17 }, () => ({ pressed: false, touched: false, value: 0 }));
    const pad: Gamepad & { timestamp: number } = { id: 'a test pad (STANDARD GAMEPAD)', index: 0, connected: true, mapping: 'standard', axes: [0, 0, 0, 0],
                  buttons: b, timestamp: 1, vibrationActuator: {
                    playEffect: () => Promise.resolve('complete'), reset: () => Promise.resolve('complete') } };
    let there = false;
    navigator.getGamepads = () => there ? [pad, null, null, null] : [null, null, null, null];
    window.__plug = () => { there = true; dispatchEvent(Object.assign(new Event('gamepadconnected'), { gamepad: pad })); };
    window.__press = (i, on) => { b[i] = { pressed: on, touched: on, value: on ? 1 : 0 }; pad.timestamp++; };
  });
  return page;
}

const statusIs = (re: RegExp, ms = 120000) => page.waitForFunction(
  r => new RegExp(r).test(statusEl.textContent ?? ''), re.source, { timeout: ms, polling: 100 })
  .catch(async e => { throw new Error(`the page says "${await status()}": ${[...errors, ...log.slice(-10)].join('\n')}\n${e.message}`); });
const text = async (id: string): Promise<string> => await page.textContent(id) ?? '';
const status = () => text('#status');
async function open(args = '', more = ''): Promise<void> {
  hashes = []; log = []; pads = []; errors = [];
  await page.goto(`http://127.0.0.1:${port}/` + (args ? '?args=' + encodeURIComponent(args) + more : ''));
  await statusIs(/Ready|Choose|isn't|This page/);
}
async function set(values: Record<string, string>): Promise<void> {
  await page.evaluate(v => { for (const k in v) { setVal(k, v[k]); keepVal(k); } greyOut(); }, values);
}
async function give(files: string[]): Promise<string> {
  await page.setInputFiles('#pick', files);
  await page.waitForTimeout(200);
  await statusIs(/Ready|isn't|not a|no \.cue|another game|names|This page|not one/);
  return await status();
}
async function until(what: () => boolean | Promise<boolean>, ms: number): Promise<boolean> {
  const t = Date.now();
  while (!await what()) {
    if (Date.now() - t > ms) return false;
    await page.waitForTimeout(50);
  }
  return true;
}

function finish(): never {
  fs.rmSync(profile, { recursive: true, force: true });
  for (const f of ['native.wav', 'node.wav', 'junk.bin', 'other.zip']) fs.rmSync(path.join(work, f), { force: true });
  if (failed) console.log(`web_check.mts: ${failed} failed`);
  process.exit(failed ? 1 : 0);
}
if (only.every(n => n === 'node')) finish();

await new Promise<void>(ok => srv.listen(0, '127.0.0.1', ok));
const at = srv.address();
port = at && typeof at === 'object' ? at.port : 0;
let page = await browser();
await open();

if (only.includes('disc')) {
  const junk = path.join(work, 'junk.bin');
  fs.writeFileSync(junk, Buffer.alloc(100000));
  check('disc', /not a PlayStation/.test(await give([junk])), await status());
  const zip = path.join(work, 'other.zip');
  fs.writeFileSync(zip, Buffer.alloc(5000));
  check('disc', /not a zip/.test(await give([zip])), await status());
  check('disc', /choose it too/.test(await give([disc])), await status());
  const damaged = path.join(work, 'damaged.bin');
  fs.copyFileSync(bin, damaged);
  const f = fs.openSync(damaged, 'r+');
  fs.writeSync(f, 'x', 200 << 20);
  fs.closeSync(f);
  check('disc', /isn't the original/.test(await give([damaged])) && await page.isHidden('#play'), await status());
  await open('--any-disc');
  check('disc', /Ready/.test(await status()), 'the damaged one with --any-disc');
  fs.unlinkSync(damaged);
  await open();
  check('disc', /isn't the original/.test(await status()) && await page.isHidden('#play'), 'and refused again without');
  check('disc', /Ready/.test(await give([bin])), 'the .bin alone');
  if (opt.zip) check('disc', /Ready/.test(await give([opt.zip])), 'the zip');
  await page.click('#forget');
  await statusIs(/Choose/);
}
check('disc', /Ready/.test(await give([disc, bin])), 'the .cue and .bin: ' + await text('#disc'));
page = await browser();
await open();
check('disc', /Ready/.test(await status()) && await page.isVisible('#play'), 'kept for the next visit');

const original = { renderer: 'soft', scale: '1', aspect: '4:3', msaa: '0', perspective: '0', nowobble: '0', bilinear: '0',
                   nodither: '0', interpolate: '0', view: 'split', morememory: '0', fastloads: '0' };

const OLD = Object.fromEntries(Object.entries(original).filter(([k]) => k !== 'fastloads'));
if (only.includes('defaults')) {
  /* what the page has and what the program gets, of the enhancements, with `kept` in the browser's storage */
  const chosen = async (kept: Record<string, string>, gpu: boolean, act = ''): Promise<string> => {
    await page.evaluate(k => {
      for (const id of Object.keys(localStorage)) if (id.startsWith('mechajudgela.')) localStorage.removeItem(id);
      for (const id in k) localStorage.setItem('mechajudgela.' + id, k[id]);
    }, kept);
    await open('--frames 5', gpu ? '&gpu=1' : '');
    if (act) await page.evaluate(id => { document.getElementById(id)?.click(); }, act);
    await page.click('#play');
    await until(() => log.some(l => /^mechajudgela /.test(l)), 20000);
    return (/--original (.*?) (?:--no-sound|--controls|--keyboard|--key|--frames)/.exec(log.find(l => /^mechajudgela /.test(l)) ?? '') ?? ['', 'nothing'])[1];
  };
  const PICTURE = '--perspective --no-wobble --bilinear --no-dither';
  const ALL = `--renderer gl --scale 0 --aspect window --msaa 4 ${PICTURE} --interpolate --more-memory --fast-loads`;
  const SOFT = '--renderer soft --more-memory --fast-loads', SMALL = `--renderer gl --scale 2 --aspect window ${PICTURE} --fast-loads`;
  const cases: [string, Record<string, string>, boolean, string, string][] = [
    ['somebody new: every enhancement', {}, true, '', ALL],
    /* (WebKit has one name for every renderer, "Apple GPU": the page can't tell) */
    ['somebody new, WebGL 2 on the CPU: ' + (E === 'webkit' ? 'not known in WebKit' : 'the software renderer'), {}, false, '', E === 'webkit' ? ALL : SOFT],
    ['"The original"', {}, true, 'original', '--renderer soft'],
    ['"The original" of before there were fast loads', OLD, true, '', '--renderer soft'],
    ['a choice of before: the software renderer', { renderer: 'soft' }, true, '', SOFT],
    ['choices of before: 2x, no edges smoothed, the memory limits', { renderer: 'gl', scale: '2', msaa: '0', morememory: '0' }, true, '',
     `--renderer gl --scale 2 --aspect window ${PICTURE} --interpolate --fast-loads`],
    ['"All to their defaults"', original, true, 'resetall', ALL],
  ];
  for (const [what, kept, gpu, act, want] of cases) {
    const got = await chosen(kept, gpu, act);
    check('defaults', got === want, what + (got === want ? '' : `: ${got}, not ${want}`));
  }
  if (E !== 'firefox') {
    page = await browser(true);
    await open();
    const got = await chosen({}, true);
    check('defaults', got === SMALL, 'somebody new with a phone: the lighter ones' + (got === SMALL ? '' : `: ${got}`));
    page = await browser();
    await open();
  }
  await page.evaluate(() => { for (const id of Object.keys(localStorage)) if (id.startsWith('mechajudgela.')) localStorage.removeItem(id); });
}

// ---- a walk, as the native build's
async function hashed(w: Walk, settings: Record<string, string>, args: string, what: string): Promise<void> {
  await open(`--card1 blank --hash --fast --frames ${w.frames} --input /walk.txt ${args}`.trim());
  await set(settings);
  await page.evaluate(t => FS.writeFile('/walk.txt', t), w.text);
  await page.click('#play');
  /* (however slow WebGL on a busy CPU is: until two minutes bring no picture) */
  for (let n = -1; hashes.length > n && hashes.length < w.frames && !errors.length;) {
    n = hashes.length;
    await until(() => hashes.length >= w.frames || errors.length > 0, 120000);
  }
  const got = hashes.join('\n') + '\n';
  let at = 0;
  if (got !== w.native) at = w.native.split('\n').findIndex((l, i) => l !== hashes[i]) + 1;
  check('same', got === w.native, `${w.name}, ${what}: ${hashes.length} pictures` +
        (at > hashes.length ? ', and then no more' : at ? `, the first that differs: ${at}` : '') +
        errors.map(e => '\n      ' + e).join(''));
}
/* and WebGL's own picture beside the software renderer's (the 4:3 part of a
   wide one); at least so many of them wide */
async function hashedGl(w: Walk, settings: Record<string, string> = {}, what = 'WebGL 2', least = 0): Promise<void> {
  await hashed(w, { renderer: 'gl', aspect: '4:3', ...settings }, '--gl-check', what);
  await page.evaluate(() => loaded(Module._web_gl_check, 'web_gl_check')());
  await page.waitForTimeout(300);
  const said = log.find(l => /^gl-check: /.test(l)) ?? 'gl-check: no report';
  const counts = /^gl-check: (\d+) frames compared, (\d+) differ, (\d+) pixels in all \(most in frame \d+: (\d+)\)/.exec(said);
  check('same', counts !== null && Number(counts[1]) >= w.frames - 1 && Number(counts[4]) <= 64, `${w.name}, ${said}`);
  const wide = Number(/^wide: (\d+) views/.exec(log.find(l => /^wide: /.test(l)) ?? '')?.[1] ?? -1);
  /* (a view of its own is built for a wide picture, and for one player's of two) */
  const own = (settings.aspect ?? '4:3') !== '4:3' || (settings.view ?? 'split') !== 'split';
  check('same', own ? wide >= least : wide === 0, `${w.name}, ${what}: ${wide} views built` + (least ? `, at least ${least} wanted` : ''));
}
/* how much of a wide picture isn't black in what 4:3 doesn't have (the
   picture 16:9, in the middle; the outer tenth of each side) */
async function lit(png: Buffer): Promise<number> {
  return await page.evaluate(async b64 => {
    const img = new Image();
    img.src = 'data:image/png;base64,' + b64;
    await img.decode();
    const c = new OffscreenCanvas(img.width, img.height).getContext('2d');
    if (!c) throw new Error('no 2D canvas');
    c.drawImage(img, 0, 0);
    const w = Math.min(img.width, Math.floor(img.height * 16 / 9)), h = Math.floor(w * 9 / 16), t = Math.floor(w / 10);
    const x = Math.floor((img.width - w) / 2), y = Math.floor((img.height - h) / 2);
    let n = 0, all = 0;
    for (const at of [x, x + w - t]) {
      const px = c.getImageData(at, y, t, h).data;
      for (let i = 0; i < px.length; i += 4, all++) if (px[i] + px[i + 1] + px[i + 2] > 24) n++;
    }
    return n / all;
  }, png.toString('base64'));
}
// ---- online matches (docs/NETPLAY.md)
interface Player { log: string[]; wait: (re: RegExp, ms?: number) => Promise<boolean>; pads: () => Promise<string>; end: () => Promise<void> }
/* until a line of its log is that, or it can't come any more */
function waiting(log: string[], over: () => boolean): (re: RegExp, ms?: number) => Promise<boolean> {
  return (re, ms = 240000) => until(() => log.some(l => re.test(l)) || over(), ms).then(() => log.some(l => re.test(l)));
}
function nativePlayer(role: string, name: string, options: string[]): Player {
  const out = path.join(work, name + '.net'), log: string[] = [];
  const p = spawn(nativeProgram, ['--headless', '--no-sound', '--netplay', role, '--net-log', out, ...options, disc], { stdio: ['ignore', 'ignore', 'pipe'] });
  let over = false;
  p.on('exit', () => { over = true; });
  let rest = '';
  p.stderr.on('data', (d: Buffer) => { const l = (rest + d.toString()).split('\n'); rest = l.pop() ?? ''; log.push(...l); });
  return { log, wait: waiting(log, () => over), pads: async () => fs.readFileSync(out, 'utf8'),
           end: async () => { if (!over) p.kill(); await until(() => over, 5000); } };
}
/* a page of its own beside the others, at `address`; press: Host or Join */
async function pagePlayer(address: string, walk: string, press: '#nethost' | '#netjoin', fields: Record<string, string>,
                          where = there<BrowserContext>(ctx, 'browser')): Promise<Player & { page: Page }> {
  const tab = await where.newPage(), log: string[] = [];
  tab.on('console', m => log.push(m.text()));
  tab.on('pageerror', e => {
    /* (WebKit's word for a message to a player who has just closed the connection: it isn't thrown at the page) */
    if (E === 'webkit' && /^Error sending binary data through RTCDataChannel/.test(e.message)) return;
    log.push('ERROR ' + e.message);
    errors.push(e.message);
  });
  await tab.goto(address);
  await tab.waitForFunction(() => /Ready/.test(statusEl.textContent ?? ''), null, { timeout: 120000 });
  await tab.evaluate(t => FS.writeFile('/walk.txt', t), walk);
  if (await tab.locator('#net[open]').count() === 0) await tab.click('#net summary');
  for (const k in fields) await tab.fill(k, fields[k]);
  await tab.click(press);
  return { log, page: tab, wait: waiting(log, () => log.some(l => /^(ERROR|mechajudgela: )/.test(l))),
           pads: () => tab.evaluate(() => new TextDecoder().decode(FS.readFile('/net.txt'))), end: () => tab.close() };
}
async function online(): Promise<void> {
  const FRAMES = 3600, walk = run('python3', [path.join(here, 'view_check.py'), V, '--script', 'cw2']);
  fs.writeFileSync(path.join(work, 'net.txt'), walk);
  const server = spawn('python3', [path.join(here, 'signal_server.py'), '--port', '0'], { stdio: ['ignore', 'pipe', 'ignore'] });
  const url = await new Promise<string>(ok => server.stdout.once('data', (d: Buffer) =>
    ok('ws://127.0.0.1:' + there(/^listening on (\d+)/.exec(d.toString()), 'signaling server')[1])));
  const args = `--frames ${FRAMES} --input /walk.txt --net-log /net.txt --fast --no-sound`;
  const at = (extra = '', options = args) => `http://127.0.0.1:${port}/?args=${encodeURIComponent(options)}${extra}`;
  const own = (code: string) => ['--frames', String(FRAMES), '--input', path.join(work, 'net.txt'), '--net-server', url, '--net-code', code];
  async function match(what: string, host: Player, guest: Player): Promise<void> {
    const done = new RegExp(`^${FRAMES} frames$`), ok = await host.wait(done) && await guest.wait(done);
    const a = ok ? await host.pads() : '', b = ok ? await guest.pads() : '';
    const compared = [host, guest].map(p => /(\d+) digests compared/.exec(p.log.find(l => /digests compared/.test(l)) ?? '')?.[1]);
    const played = [host, guest].every(p => p.log.some(l => /a mission begins/.test(l)));
    check('net', ok && played && a === b && a.split('\n').length === FRAMES + 1 && compared.every(n => n === String(FRAMES)),
          `${what}: ${compared.join(' and ')} digests compared, the pads ${a === b ? 'the same' : 'differ'}` +
          (ok ? '' : [host, guest].map(p => '\n      ' + p.log.slice(-6).join('\n      ')).join('\n      --')));
    await guest.end();
    await host.end();
  }
  await match('a native host, the guest in the page', nativePlayer('host', 'net-host', own('NTVEH')),
              await pagePlayer(at(), walk, '#netjoin', { '#netserver': url, '#netroom': 'ntveh' }));
  const inPage = await pagePlayer(at(), walk, '#nethost', { '#netserver': url, '#netroom': 'PAGEH' });
  await match('the host in the page, a native guest', inPage, nativePlayer('join', 'net-join', own('PAGEH')));
  /* a browser beside this one, Chromium (two tabs of one window aren't both in front, and the one behind gets few
     animation frames).  WebKit has no setting for its addresses, and its Linux build can't look up another page's
     name (Safari has Bonjour): its other player is in Chromium, whose address it is given */
  const chromium = E === 'chromium' ? program : process.env.CHROMIUM ?? spawnSync('sh', ['-c', 'readlink -f "$(command -v chromium)"'], { encoding: 'utf8' }).stdout.trim();
  let other: BrowserContext | undefined;
  if (chromium) {
    other = await bundled.chromium.launchPersistentContext(path.join(work, 'profile-chromium'), { executablePath: chromium, headless: true,
      args: [...CHROMIUM_ARGS, OPEN_ADDRESSES] });
    const first = other.pages()[0] ?? await other.newPage();
    await first.goto(`http://127.0.0.1:${port}/`);
    await first.waitForFunction(() => /Choose/.test(statusEl.textContent ?? ''), null, { timeout: 60000 });
    await first.setInputFiles('#pick', [disc, bin]);
    await first.waitForFunction(() => /Ready/.test(statusEl.textContent ?? ''), null, { timeout: 120000 });
  } else console.log("NOT RUN  net: a match with Chromium, which isn't here, and one page in the background");
  if (E === 'webkit') console.log('NOT RUN  net: two pages in WebKit, which find each other in Safari alone' + (other ? ': the second is in Chromium' : ''));
  const second = E === 'webkit' ? other : undefined, two = E !== 'webkit' || !!other;
  /* two pages: the code the page makes, the link it gives */
  const link = async (p: { page: Page }): Promise<string> => {
    await p.page.waitForSelector('#netlink:not([hidden])');
    return there(/http:\S+/.exec(await p.page.textContent('#netlink') ?? ''), 'link for player 2')[0];
  };
  const more = args.replace(String(FRAMES), '1000000');
  /* two who are in the room and have no way to each other (only a TURN server that isn't there; its port isn't a low
     one, which Firefox refuses): told so, and not that there is nobody; and one can still leave */
  const nowhere = more + ' --net-relay --net-ice turn:u:p@127.0.0.1:47809', found = /was found, but can't be reached directly/;
  const far = [await pagePlayer(at('', nowhere), walk, '#nethost', { '#netserver': url, '#netroom': 'FARAWAY' })];
  await far[0].page.waitForTimeout(25000);
  const lonely = await far[0].page.textContent('#status') ?? '';
  far.push(await pagePlayer(at('', nowhere), walk, '#netjoin', { '#netserver': url, '#netroom': 'FARAWAY' }));
  const read = [await far[0].wait(found, 60000), await far[1].wait(found, 60000)];
  check('net', /Waiting for the other player/.test(lonely) && read.every(r => r) && found.test(await far[0].page.textContent('#status') ?? ''),
        `alone for 25 seconds: "${lonely}"; with one who can't be reached: "${await far[0].page.textContent('#status')}"` +
        (read.every(r => r) ? '' : `; read: ${read.join(', ')}` + far.map(p => '\n      ' + p.log.slice(-8).join('\n      ')).join('\n      --')));
  await far[0].page.click('#netleave');
  await far[0].page.waitForFunction(() => /Ready/.test(statusEl.textContent ?? '') && !started, null, { timeout: 60000 });
  for (const p of far) await p.end();
  if (two) {
    const one = await pagePlayer(at(), walk, '#nethost', { '#netserver': url, '#netroom': '' });
    const given = await link(one);
    const joins = await pagePlayer(given + '&args=' + encodeURIComponent(args), walk, '#netjoin', {}, second);
    await match('two pages, by the link (' + new URL(given).search + ')', one, joins);
    /* a pause, and the guest gone: the host reads both, and is in the menu */
    const pausing = walk.split('\n').filter(l => /^\d/.test(l) && Number(l.split(' ')[0]) < 3000).join('\n') + '\n3000 -\n3100 2:START\n3104 -\n';
    const stays = await pagePlayer(at('', more), pausing, '#nethost', { '#netserver': url, '#netroom': '' });
    const goes = await pagePlayer(await link(stays) + '&args=' + encodeURIComponent(more), pausing, '#netjoin', {}, second);
    check('net', await stays.wait(/The other player paused the game/) &&
          /The other player paused the game/.test(await stays.page.textContent('#status') ?? ''), 'the page says who paused');
    await stays.page.screenshot({ path: path.join(work, 'page-net-paused.png') });
    await goes.page.click('#netleave');
    check('net', await stays.wait(/online match: over, and in the menu/, 60000) &&
          /The other player left/.test(await stays.page.textContent('#status') ?? ''), 'and who left; the game goes on in its menu');
    await goes.page.waitForFunction(() => /Ready/.test(statusEl.textContent ?? '') && !started, null, { timeout: 60000 });
    check('net', new URL(goes.page.url()).search === '', 'the page of the one who left starts over');
    await goes.end();
    await stays.end();
  }
  if (other) {
    if (E !== 'chromium') {
      const h1 = await pagePlayer(at(), walk, '#nethost', { '#netserver': url, '#netroom': '' });
      await match(`${ENGINES[E]} the host, Chromium the guest`, h1, await pagePlayer(await link(h1) + '&args=' + encodeURIComponent(args), walk, '#netjoin', {}, other));
      const h2 = await pagePlayer(at(), walk, '#nethost', { '#netserver': url, '#netroom': '' }, other);
      await match(`Chromium the host, ${ENGINES[E]} the guest`, h2, await pagePlayer(await link(h2) + '&args=' + encodeURIComponent(args), walk, '#netjoin', {}));
    }
    /* a page in the background plays on; one that stands still is waited for, for ten seconds */
    const real = more.replace(' --fast', '');
    const here1 = await pagePlayer(at('', real), walk, '#nethost', { '#netserver': url, '#netroom': '' }, other);
    const away = await pagePlayer(await link(here1) + '&args=' + encodeURIComponent(real), walk, '#netjoin', {});
    const frame = (p: { page: Page }): Promise<number> => p.page.evaluate(() => Module._web_frames?.() ?? 0);
    const still = (ms: number): void => { away.page.evaluate(n => { for (const end = performance.now() + n; performance.now() < end;) { /* the browser stops it */ } }, ms).catch(() => { /* (closed) */ }); };
    await until(async () => await frame(away) > 300, 60000);
    await away.page.evaluate(() => { window.__away(true); });
    await here1.page.waitForTimeout(1000);
    let from = await frame(here1);
    await here1.page.waitForTimeout(14000);
    const rate = (await frame(here1) - from) / 14;
    check('net', rate > 0.8 * RATE, `one page in the background for 15 seconds: the match goes on, ${rate.toFixed(1)} frames a second`);
    await away.page.evaluate(() => { window.__away(false); });
    still(6000);
    await here1.page.waitForTimeout(9000);
    from = await frame(here1);
    await here1.page.waitForTimeout(3000);
    check('net', await frame(here1) - from > 2 * RATE && !here1.log.some(l => /online match: over/.test(l)), 'one page stopped for 6 seconds: waited for, and on it goes');
    still(20000);
    check('net', await here1.wait(/online match: over, and in the menu/, 60000), 'stopped for longer than ten: ' + await here1.page.textContent('#status'));
    const told = await away.page.waitForFunction(() => /left|gone|lost|over/i.test(statusEl.textContent ?? ''), null, { timeout: 60000 }).then(() => true, () => false);
    check('net', told, 'and the one that was stopped is told: ' + await away.page.textContent('#status'));
    await away.end();
    await here1.end();
    await other.close();
  }
  /* what can't be */
  const none = await pagePlayer(at(), walk, '#nethost', { '#netserver': 'none' });
  check('net', /the server is ws:\/\/HOST:PORT or wss:\/\/HOST/.test(await none.page.textContent('#status') ?? '') &&
        !await none.page.evaluate(() => started), 'no server: ' + await none.page.textContent('#status'));
  await none.end();
  server.kill();
  const lost = await pagePlayer(at(), walk, '#netjoin', { '#netserver': url, '#netroom': 'ABCD' });
  check('net', await lost.wait(/^mechajudgela: online match: the signaling server ws/, 60000), 'a server that isn\'t there: ' + await lost.page.textContent('#status'));
  await lost.end();
}

/* how much of the picture isn't black */
async function share(): Promise<number> {
  const png = await page.locator('#canvas').screenshot();
  return await page.evaluate(async b64 => {
    const img = new Image();
    img.src = 'data:image/png;base64,' + b64;
    await img.decode();
    const c = document.createElement('canvas'), w = c.width = img.width, h = c.height = img.height, g = c.getContext('2d');
    if (!g) throw new Error('no 2D canvas');
    g.drawImage(img, 0, 0);
    /* (away from the controls and the sides: the middle, 4:3) */
    const pw = Math.floor(h / 3), px = g.getImageData(Math.floor((w - pw) / 2), Math.floor(h * 0.3), pw, Math.floor(h * 0.4)).data;
    let n = 0;
    for (let i = 0; i < px.length; i += 4) if (px[i] + px[i + 1] + px[i + 2] > 24) n++;
    return n / (px.length / 4);
  }, png.toString('base64'));
}
/* how light a picture is, 0 to 255 */
async function bright(png: Buffer): Promise<number> {
  return await page.evaluate(async b64 => {
    const img = new Image();
    img.src = 'data:image/png;base64,' + b64;
    await img.decode();
    const c = document.createElement('canvas'), w = c.width = img.width, h = c.height = img.height, g = c.getContext('2d');
    if (!g) throw new Error('no 2D canvas');
    g.drawImage(img, 0, 0);
    const px = g.getImageData(0, 0, w, h).data;
    let sum = 0;
    for (let i = 0; i < px.length; i += 4) sum += px[i] + px[i + 1] + px[i + 2];
    return sum / (3 * w * h);
  }, png.toString('base64'));
}
/* the memory of the browser's processes, MB, without the files they map (Linux's count, what they share divided) */
function memory(): number {
  const parent = new Map<number, number>(), ours = new Set<number>();
  for (const d of fs.readdirSync('/proc')) {
    if (!/^\d+$/.test(d)) continue;
    try {
      parent.set(Number(d), Number(fs.readFileSync(`/proc/${d}/stat`, 'utf8').replace(/^.*\) /, '').split(' ')[1]));
      if (fs.readFileSync(`/proc/${d}/cmdline`, 'utf8').includes(profile)) ours.add(Number(d));
    } catch { /* (ended meanwhile) */ }
  }
  for (let more = true; more;) {
    more = false;
    for (const [p, q] of parent) if (ours.has(q) && !ours.has(p)) { ours.add(p); more = true; }
  }
  let kb = 0;
  for (const p of ours) {
    try {
      for (const m of fs.readFileSync(`/proc/${p}/smaps_rollup`, 'utf8').matchAll(/^Pss_(?:Anon|Shmem):\s+(\d+)/gm)) kb += Number(m[1]);
    } catch { /* (ended meanwhile) */ }
  }
  return kb / 1024;
}

if (only.includes('same')) {
  await hashed(menus, original, '', 'the software renderer');
  await hashedGl(menus);
  await page.click('#opensettings');
  await page.click('#enhanced');
  await set({ fastloads: '0' });                             /* (the native hashes are the drive's pace) */
  await page.setViewportSize({ width: 640, height: 480 });   /* (--scale 0 is the window's: less to draw) */
  await hashed(menus, {}, '', 'every enhancement');
  await page.setViewportSize({ width: 1280, height: 800 });
  check('same', log.some(l => /^mechajudgela .*--scale 0 --aspect window --msaa 4.*--more-memory/.test(l)), 'the settings\' options given to the program');
  await page.evaluate(() => preset(ORIGINAL));
}

if (only.includes('mission')) {
  await hashed(mission, original, '', 'the software renderer');
  await hashedGl(mission);
  await hashedGl(mission, { aspect: '16:9' }, 'WebGL 2, 16:9', WIDE);
  await hashed(crowd, { ...original, morememory: '1' }, '', 'the software renderer');
  const memory = await page.evaluate(() => HEAPU8.length) / (1 << 20);
  check('same', log.some(l => /^mechajudgela .*--more-memory/.test(l)), `the settings' --more-memory given to the program: ${memory.toFixed(0)} MB`);
}

if (only.includes('loads')) {
  await hashed(quick, { ...original, fastloads: '1' }, '', 'the software renderer');
  /* at the game's own pace, as far as the mission's first frames */
  const lines = mission.text.split('\n').filter(l => !/^\d/.test(l) || Number(l.split(/\s+/)[0]) < 2300);
  for (const fastloads of ['0', '1']) {
    await open('--card1 blank --load-stats --input /walk.txt');
    await set({ ...original, fastloads });
    await page.evaluate(t => FS.writeFile('/walk.txt', t), lines.join('\n') + '\n');
    await page.click('#play');
    await until(() => log.filter(l => /^load: /.test(l)).length > 1, 90000);
    const loads = log.filter(l => /^load: /.test(l)), times = loads.map(l => Number(/([\d.]+) ms/.exec(l)?.[1] ?? NaN));
    check('loads', loads.length > 1 && (fastloads === '1' ? times.every(t => t < 1000) : times.every(t => t > 1500)),
          (fastloads === '1' ? 'fast: ' : 'at the drive\'s pace: ') + loads.map(l => l.slice(6)).join('; '));
  }
}

if (only.includes('view')) {
  /* (up to the first player's map and menu, over and closed) */
  const file = path.join(work, 'match.txt');
  const match: Walk = { name: 'a match of two', file, frames: 5500, native: '', options: [],
                        text: run('python3', [path.join(here, 'view_check.py'), V, '--script', 'pa2']) };
  fs.writeFileSync(file, match.text);
  native(match);
  for (const view of ['1', '2']) {
    await hashedGl(match, { ...original, renderer: 'gl', view }, `player ${view}'s view`);
    const built = /^wide: (\d+) views/.exec(log.find(l => /^wide: /.test(l)) ?? '');
    check('view', Number(built?.[1] ?? 0) > 1000 && log.some(l => l.startsWith('mechajudgela ') && l.includes(` --view ${view} `)),
          `player ${view}'s: ${built?.[1] ?? 'no'} views built`);
    await page.screenshot({ path: path.join(work, `page-view${view}.png`) });
  }
  await set(original);
}

/* the attract loop's first demo, in the middle of play */
if (only.includes('wide')) {
  const demo: Walk = { ...script('attract'), frames: V === 'us' ? 9500 : 8500 };
  demo.native = run(nativeProgram, ['--headless', '--hash', '--frames', String(demo.frames), '--input', demo.file, disc]);
  await hashed(demo, { ...original, renderer: 'gl', aspect: '16:9' }, '', 'WebGL 2, 16:9');
  await page.waitForTimeout(300);
  const sides = await lit(await page.locator('#canvas').screenshot({ path: path.join(work, 'page-wide.png') }));
  check('wide', sides > 0.5, `the picture's sides beyond 4:3 drawn (${(100 * sides).toFixed(0)}% of them lit)`);
}

if (only.includes('pace')) {
  for (const renderer of ['soft', 'gl']) {
    await open();
    await set({ ...original, renderer });
    await page.click('#play');
    await page.waitForTimeout(4000);
    const at = () => page.evaluate(() => ({ f: loaded(Module._web_frames, 'web_frames')(), t: performance.now(),
                                            a: { ...loaded(Module.audioStats, 'audioStats') }, s: Module.audioContext?.state,
                                            w: loaded(Module._web_waited_ms, 'web_waited_ms')() }));
    const a = await at();
    await page.waitForTimeout(Number(opt.secs) * 1000);
    const b = await at();
    const rate = (b.f - a.f) / (b.t - a.t) * 1000, dry = b.a.underruns - a.a.underruns;
    check('pace', Math.abs(rate - RATE) < RATE * 0.012 && (silent || (b.s === 'running' && dry <= 1 && b.a.peak > 0)),
          `${renderer}: ${rate.toFixed(2)} frames a second, the game busy ${(100 - 100 * (b.w - a.w) / (b.t - a.t)).toFixed(0)}%; ` +
          `sound ${b.s}, ${((b.a.written - a.a.written) / (b.t - a.t) * 1000).toFixed(0)} samples a second, run dry ${dry} times, loudest ${b.a.peak.toFixed(3)}`);
    await page.screenshot({ path: path.join(work, `page-${renderer}.png`) });
  }
}

/* a mission played on a display faster than the game: 120 Hz made up of
   timers for us (Chromium's is 60 Hz here), Chromium's own for eu and de */
if (only.includes('between')) {
  const hz = V === 'us' ? 120 : 60, from = 2800, times = 3;
  for (let n = 1; ; n++) {
    /* (a time is the machine's too: tried again when others keep it busy) */
    await open(`--card1 blank --input /walk.txt`, V === 'us' ? `&hz=${hz}` : '');
    await set({ ...original, renderer: 'gl', interpolate: '1' });
    await page.evaluate(t => FS.writeFile('/walk.txt', t), mission.text);
    await page.click('#play');
    const at = () => page.evaluate(() => ({ f: loaded(Module._web_frames, 'web_frames')(), t: performance.now(),
                                            n: loaded(Module._web_between, 'web_between')(),
                                            dry: loaded(Module.audioStats, 'audioStats').underruns }));
    await page.waitForTimeout(4000);
    let a = await at();
    for (; a.f < from && !errors.length; a = await at()) await page.waitForTimeout(500);
    await page.waitForTimeout(Number(opt.secs) * 1000);
    const b = await at(), s = (b.t - a.t) / 1000, rate = (b.f - a.f) / s, more = (b.n - a.n) / s;
    /* (WebGL on the CPU leaves out the pictures it has no time for: how many come is ctest's `pace`'s to say) */
    const ok = Math.abs(rate - RATE) < RATE * 0.012 && more > 0 && b.dry - a.dry <= 1 && !errors.length;
    if (!ok && n < times) continue;
    check('between', ok, `a mission at ${hz} Hz: ${rate.toFixed(2)} frames a second, ${more.toFixed(1)} pictures between them, ` +
          `sound run dry ${b.dry - a.dry} times${n > 1 ? ` (time ${n})` : ''}` + errors.map(e => '\n      ' + e).join(''));
    await page.screenshot({ path: path.join(work, 'page-between.png') });
    break;
  }
}

if (only.includes('keys')) {
  await open('--record-input /dev/stdout');
  await set({ ...original, touchmode: 'on', controls: 'pad' });
  await page.click('#play');
  await page.waitForTimeout(1500);
  const pressed = () => pads.map(l => l.replace(/^\d+ /, '')).filter(l => !/^-?$/.test(l) && l !== '- 2:-');
  for (const k of ['Enter', 'x', 'ArrowUp', 'q', 'Shift']) {
    await page.keyboard.down(k === 'Shift' ? 'ShiftRight' : k);
    await page.waitForTimeout(120);
    await page.keyboard.up(k === 'Shift' ? 'ShiftRight' : k);
    await page.waitForTimeout(120);
  }
  check('keys', pressed().join(' ') === 'START CROSS UP L1 SELECT', 'the keyboard: ' + pressed().join(' '));
  pads = [];
  for (const b of ['JUMP', 'MAP']) {
    const box = there(await page.locator(`#touch [data-a="${b}"]`).boundingBox(), 'on-screen ' + b);
    await page.mouse.move(box.x + box.width / 2, box.y + box.height / 2);
    await page.mouse.down();
    await page.waitForTimeout(120);
    await page.mouse.up();
    await page.waitForTimeout(120);
  }
  check('keys', pressed().join(' ') === 'TRIANGLE START', 'the on-screen buttons JUMP and MAP: ' + pressed().join(' '));
  pads = [];
  await page.evaluate(() => window.__plug());
  await page.waitForTimeout(300);
  for (const i of [0, 3, 4, 7, 12]) {
    await page.evaluate(i => window.__press(i, true), i);
    await page.waitForTimeout(120);
    await page.evaluate(i => window.__press(i, false), i);
    await page.waitForTimeout(120);
  }
  const got = pressed().map(l => l.split(' ')).filter(l => !/=/.test(l[0]));
  check('keys', got.map(l => l[0]).join(' ') === 'CROSS TRIANGLE L1 R2 UP' && got.every(l => /RX=\d+/.test(l.join(' '))),
        'a game controller, analog: ' + got.map(l => l[0]).join(' '));
  check('keys', errors.length === 0, 'no error in the page' + errors.map(e => '\n      ' + e).join(''));
  await set({ touchmode: 'auto', controls: 'keys' });
}

/* a mission as far as `frames` (it begins at 2050 in us, at 2626 in eu and de),
   and then nothing pressed but by the check */
const PLAYING = V === 'us' ? 2300 : 2750;
async function inMission(settings: Record<string, string>, options = '', frames = PLAYING): Promise<void> {
  const lines = mission.text.split('\n').filter(l => !/^\d/.test(l) || Number(l.split(/\s+/)[0]) < frames);
  await open(`--card1 blank --input /walk.txt ${options}`.trim());
  await set({ ...original, ...settings });
  await page.evaluate(t => FS.writeFile('/walk.txt', t), lines.join('\n') + `\n${frames} -\n`);
  await page.click('#play');
  await page.waitForFunction(n => loaded(Module._web_frames, 'web_frames')() > n, frames + 30, { timeout: 180000 });
}
const frames = () => page.evaluate(() => loaded(Module._web_frames, 'web_frames')());
const about = (n: number) => page.waitForTimeout(n);

if (only.includes('mouse')) {
  /* the first player as --game-log's last line has it (port/standins/port_game.c) */
  interface At { x: number; z: number; heading: number; view: number; menu: boolean; line: string }
  const where = async (): Promise<At> => {
    const line = await page.evaluate(() => new TextDecoder().decode(FS.readFile('/game.log').slice(-600)).trim().split('\n').pop() ?? '');
    const f = line.split(' '), k = (/keys0=(\S+)/.exec(line)?.[1] ?? '').split(',').map(Number);
    return { x: (parseInt(f[11], 16) | 0) / 65536, z: (parseInt(f[13], 16) | 0) / 65536, heading: parseInt(f[14], 16) & 0xFFF, view: k[0],
             menu: k[4] !== -1, line };
  };
  const turned = (a: number, b: number) => ((b - a + 2048 & 0xFFF) - 2048);
  const locked = () => page.evaluate(() => document.pointerLockElement === Module.canvas);
  await inMission({ controls: 'keys' }, '--game-log /game.log');
  const box = there(await page.locator('#canvas').boundingBox(), '#canvas');
  const cx = box.x + box.width / 2, cy = box.y + box.height / 2;
  await page.mouse.move(cx, cy);
  await page.keyboard.press('KeyZ', { delay: 60 });
  /* (WebKit gives it in the key's own event alone, and the game asks in the
     frame after the first one: the page says so, and the second takes it) */
  if (E === 'webkit') {
    check('mouse', await until(() => page.isVisible('#said'), 5000) && !await locked(), 'the first key doesn\'t yet: ' + await text('#said'));
    await page.keyboard.press('KeyZ', { delay: 60 });
  }
  check('mouse', await until(locked, 5000), `the ${E === 'webkit' ? 'second' : 'first'} key takes the mouse for the game`);
  await about(500);
  let a = await where();
  /* (a real mouse's movement is what these events say.  Playwright's mouse has
     none in WebKit, and in Firefox, which puts a real one back in the middle
     after each, what a version makes of it: there the events are made here) */
  for (let i = 1; i <= 40; i++) {
    if (E !== 'chromium') await page.evaluate(() => Module.canvas.dispatchEvent(new MouseEvent('mousemove', { movementX: 5, movementY: 0, bubbles: true })));
    else await page.mouse.move(cx + 5 * i, cy);
    await about(10);
  }
  await about(300);
  let b = await where();
  /* 200 counts of 10/16 at 100 per cent */
  check('mouse', Math.abs(turned(a.heading, b.heading) - 125) <= 1, `200 counts to the right turn it by ${turned(a.heading, b.heading)} (125) of 4096`);
  await about(300);
  check('mouse', (await where()).heading === b.heading, 'and no further');
  a = await where();
  await page.keyboard.down('KeyD');
  await about(700);
  await page.keyboard.up('KeyD');
  await about(200);
  b = await where();
  /* (a heading of 0 looks along z, 1024 along x) */
  const h = b.heading * Math.PI / 2048, dx = b.x - a.x, dz = b.z - a.z;
  const ahead = dx * Math.sin(h) + dz * Math.cos(h), side = dx * Math.cos(h) - dz * Math.sin(h);
  check('mouse', a.heading === b.heading && Math.abs(side) > 0.1 && Math.abs(ahead) < Math.abs(side) / 5,
        `D goes sideways: ${side.toFixed(2)}, ahead ${ahead.toFixed(2)}, turned ${turned(a.heading, b.heading)}`);
  /* (as at a player's Escape, which the browser keeps to itself) */
  await page.evaluate(() => { document.exitPointerLock(); });
  check('mouse', await until(async () => (await where()).menu, 5000), 'the browser takes the mouse back: the menu');
  check('mouse', !await locked(), 'and the mouse is the page\'s');
  await page.screenshot({ path: path.join(work, 'page-mouse-menu.png') });
  /* its first line, Continue, clicked */
  await about(1500);
  await page.mouse.move(cx - box.height * 0.1, box.y + box.height * 88 / 240, { steps: 4 });
  await about(100);
  await page.mouse.down(); await about(80); await page.mouse.up();
  const closed = await until(async () => !(await where()).menu, 5000);
  await about(300);
  if (!await locked()) { await page.mouse.down(); await about(80); await page.mouse.up(); }
  check('mouse', closed && await until(locked, 5000), 'a click on Continue closes it, and the mouse is the game\'s again');
  await page.keyboard.press('Escape', { delay: 60 });
  check('mouse', await until(async () => (await where()).menu, 5000) && await until(async () => !await locked(), 5000), 'a page that hears of Escape: the menu, once');
  await about(1000);
  check('mouse', (await where()).menu, 'and it stays');
  check('mouse', errors.length === 0, 'no error in the page' + errors.map(e => '\n      ' + e).join(''));
  /* the table of keys: set by a button of the mouse, and one key for one thing */
  await open();
  await page.click('#opensettings');
  await page.click('#keytable tr:nth-child(7) button');                /* Jump: Set */
  await page.keyboard.press('KeyE');
  await page.click('#keytable tr:nth-child(12) button:nth-child(2)');  /* Special: Add */
  await page.mouse.click(700, 60, { button: 'right' });
  const given = await page.evaluate(() => keyArgs().join(' '));
  check('mouse', given === '--controls keys --key JUMP=E --key HEAVY=2 --key SPECIAL=Mouse Middle --key SPECIAL=3 --key SPECIAL=Mouse Right --key ACTION=none --mouse-speed 100',
        'the table of keys: ' + given);
  await page.screenshot({ path: path.join(work, 'page-mouse-settings.png') });
  await page.click('#keyreset');
  await page.click('#settings button[value=close]');
  /* keys kept by a page from before ACTION: E is its, unless the player gave it to something else */
  for (const [jump, want] of [['Space', 'Mouse Middle,3 / E'], ['E', 'Mouse Middle,3 / ']]) {
    await page.evaluate(j => localStorage.setItem('mechajudgela.actions', JSON.stringify(
      { JUMP: [j], SPECIAL: j === 'E' ? ['Mouse Middle', '3'] : ['E', 'Mouse Middle', '3'] })), jump);
    await open();
    const has = await page.evaluate(() => acts.SPECIAL.join() + ' / ' + acts.ACTION.join());
    check('mouse', has === want, `kept keys without ACTION, jump on ${jump}: ${has}`);
  }
  await page.evaluate(() => localStorage.removeItem('mechajudgela.actions'));
}

/* fingers on the screen: Chromium's own touches; elsewhere the events a touch gives */
interface Point { x: number; y: number; id: number }
let down: Point[] = [], touches: CDPSession | null = null, touchesOf: Page | null = null;
async function fingers(now: Point[]): Promise<void> {
  if (E === 'chromium') {
    if (touchesOf !== page) { touches = await there<BrowserContext>(ctx, 'browser').newCDPSession(page); touchesOf = page; }
    const type = !now.length ? 'touchEnd' : now.length > down.length ? 'touchStart' : 'touchMove';
    await there(touches, 'CDP session').send('Input.dispatchTouchEvent', { type, touchPoints: now });
  } else {
    await page.evaluate(([was, now]) => {
      function send(type: string, p: { x: number; y: number; id: number }): void {
        (document.elementFromPoint(p.x, p.y) ?? document.body).dispatchEvent(new PointerEvent(type,
          { pointerId: p.id + 100, pointerType: 'touch', clientX: p.x, clientY: p.y, bubbles: true, cancelable: true }));
      }
      for (const p of was) if (!now.some(q => q.id === p.id)) send('pointerup', p);
      for (const p of now) send(was.some(q => q.id === p.id) ? 'pointermove' : 'pointerdown', p);
    }, [down, now]);
  }
  down = now;
  await about(120);
}
async function middle(action: string, id: number): Promise<Point> {
  const b = there(await page.locator(`#touch [data-a="${action}"]`).boundingBox(), 'on-screen ' + action);
  return { x: b.x + b.width / 2, y: b.y + b.height / 2, id };
}
const pressedNow = async (): Promise<string> => {
  const bits = await page.evaluate(() => Module.touchButtons);
  return ['SELECT', 'L3', 'R3', 'START', 'UP', 'RIGHT', 'DOWN', 'LEFT', 'L2', 'R2', 'L1', 'R1', 'TRIANGLE', 'CIRCLE', 'CROSS', 'SQUARE']
    .filter((_, i) => bits & 1 << i).join(' ');
};

if (only.includes('phone')) {
  page = await browser(true);
  await open();
  for (const [w, h] of [[844, 390], [390, 844], [320, 568]]) {
    await page.setViewportSize({ width: w, height: h });
    await about(200);
    const wide = await page.evaluate(() => document.documentElement.scrollWidth - innerWidth);
    await page.locator('#play').scrollIntoViewIfNeeded();
    const b = there(await page.locator('#play').boundingBox(), 'Play');
    check('phone', wide <= 0 && b.x >= 0 && b.x + b.width <= w && b.height >= 32, `the page on ${w}x${h}: ${wide} pixels too wide, Play ${b.width.toFixed(0)}x${b.height.toFixed(0)}`);
    await page.screenshot({ path: path.join(work, `phone-start-${w}x${h}.png`) });
  }
  await page.setViewportSize({ width: 844, height: 390 });
  await inMission({});
  check('phone', await page.isVisible('#touch') && await page.isHidden('#panel'), 'touched, the controls are there and the page\'s panel is not');
  /* each control by itself, two thumbs, a thumb sliding, one between two buttons */
  const want: Record<string, string> = { FORWARD: 'UP', BACK: 'DOWN', LEFT: 'LEFT', RIGHT: 'RIGHT', JINK_LEFT: 'L2', JINK_RIGHT: 'R2', GUN: 'SQUARE',
    HEAVY: 'CROSS', SPECIAL: 'CIRCLE', JUMP: 'TRIANGLE', TARGET: 'R1', ACTION: 'L1', TRANSFORM: 'L1 R1', CAMERA: 'SELECT', MAP: 'START' };
  for (const [w, h] of [[844, 390], [390, 844], [320, 568], [1024, 768]]) {
    await page.setViewportSize({ width: w, height: h });
    await about(400);
    const wrong: string[] = [];
    for (const a in want) {
      if (a === 'MAP' && w !== 844) continue;          /* (each press stops or resumes the game) */
      const p = await middle(a, 0);
      if (p.x < 0 || p.y < 0 || p.x > w || p.y > h) wrong.push(a + ' off the screen');
      await fingers([p]);
      const got = await pressedNow();
      if (got !== want[a]) wrong.push(`${a}: ${got}`);
      await fingers([]);
      if (a === 'MAP') { await fingers([p]); await fingers([]); }
    }
    check('phone', wrong.length === 0, `each control on ${w}x${h}` + (wrong.length ? ': ' + wrong.join(', ') : ''));
    const picture = there(await page.locator('#canvas').boundingBox(), 'canvas'), ring = await middle('FORWARD', 0);
    check('phone', w > h || picture.y + picture.height < ring.y, `the picture on ${w}x${h}: ${picture.width.toFixed(0)}x${picture.height.toFixed(0)}` + (w > h ? '' : ', the controls below it'));
    await page.screenshot({ path: path.join(work, `phone-play-${w}x${h}.png`) });
  }
  await page.setViewportSize({ width: 844, height: 390 });
  await about(400);
  const f = await middle('FORWARD', 0), jink = await middle('JINK_LEFT', 0), gun = await middle('GUN', 1), heavy = await middle('HEAVY', 1);
  const steps: string[] = [];
  const now = async (p: Point[]): Promise<void> => { await fingers(p); steps.push(await pressedNow() || '-'); };
  await now([f]);
  await now([f, gun]);
  await now([f, { x: (gun.x + heavy.x) / 2, y: (gun.y + heavy.y) / 2, id: 1 }]);
  await now([{ x: jink.x, y: f.y, id: 0 }, heavy]);
  await now([]);
  check('phone', steps.join(', ') === 'UP, UP SQUARE, UP CROSS SQUARE, UP L2 CROSS, -', 'two thumbs: ' + steps.join(', '));
  await fingers([f]);
  await page.setViewportSize({ width: 390, height: 844 });
  await about(400);
  check('phone', await pressedNow() === '', 'the device turned lets go of what was held');
  down = [f];
  await fingers([]);
  /* nothing scrolls or zooms */
  const place = () => page.evaluate(() => `${scrollX} ${scrollY} ${(visualViewport?.scale ?? 1).toFixed(2)}`);
  const before = await place();
  for (let y = 600; y > 200; y -= 100) await fingers([{ x: 200, y, id: 0 }]);
  await fingers([]);
  for (let d = 20; d < 120; d += 20) await fingers([{ x: 195 - d, y: 420, id: 0 }, { x: 195 + d, y: 420, id: 1 }]);
  await fingers([]);
  check('phone', await place() === before && before === '0 0 1.00', `after a swipe and two fingers apart: ${await place()}`);
  /* the page's menu over the game, which waits */
  await page.tap('[data-page=menu]');
  await about(300);
  const a = await frames();
  await about(600);
  const b = await frames();
  check('phone', a === b && await page.isVisible('#opensettings') && await page.isVisible('#goon'), `the menu holds the game (${b - a} frames meanwhile)`);
  await page.screenshot({ path: path.join(work, 'phone-menu.png') });
  await page.tap('#opensettings');
  const box = there(await page.locator('#settings').boundingBox(), 'settings');
  const over = await page.evaluate(() => {
    const d = document.querySelector('#settings'), edge = d?.getBoundingClientRect().right ?? 0;
    return [...d?.querySelectorAll('button, select, input, span') ?? []].filter(e => e.getBoundingClientRect().right > edge).map(e => e.id || (e.textContent ?? '').slice(0, 20));
  });
  check('phone', box.x >= 0 && box.x + box.width <= 390 && !over.length, `the settings are ${box.width.toFixed(0)} wide` + (over.length ? ', and past their edge: ' + over.join(', ') : ''));
  /* (as painted: a browser's own light control under the page's light letters) */
  const same: string[] = [];
  for (const id of ['renderer', 'touchmode', 'touchpads']) if (await bright(await page.locator('#' + id).screenshot()) > 100) same.push(id);
  check('phone', !same.length, 'every choice can be read' + (same.length ? ', but not ' + same.join(', ') : ''));
  await page.screenshot({ path: path.join(work, 'phone-settings.png') });
  await page.tap('#settings button[value=close]');
  await page.tap('#goon');
  await about(600);
  check('phone', await frames() > b + 20, 'and Go on lets it');
  /* a key: the controls go; a finger: they are back */
  await page.keyboard.press('KeyM');
  const gone = await page.isHidden('#touch') && await page.isVisible('#panel');
  await page.touchscreen.tap(195, 200);
  check('phone', gone && await page.isVisible('#touch'), 'a key takes the controls away, a finger brings them back');
  /* both pads side by side, and one that 1|2 gives to pad 2 */
  await page.setViewportSize({ width: 1180, height: 820 });
  const both = () => page.evaluate(() => `${Module.touchButtons.toString(16)} ${Module.touchButtons2.toString(16)}`);
  const nth = async (a: string, i: number): Promise<Point> => {
    const b = there(await page.locator(`#touch [data-a="${a}"]`).nth(i).boundingBox(), a);
    return { x: b.x + b.width / 2, y: b.y + b.height / 2, id: i };
  };
  await inMission({ touchpads: 'two' }, '', 60);
  await fingers([await nth('GUN', 0)]);
  await fingers([await nth('GUN', 0), await nth('FORWARD', 1)]);
  const side = await both();
  await fingers([]);
  await inMission({ touchpads: 'switch' }, '', 60);
  await fingers([await nth('GUN', 0)]);
  const first = await both();
  await fingers([]);
  await page.locator('#touch .page:not([data-page=menu])').tap();
  await fingers([await nth('GUN', 0)]);
  const then = await both();
  await fingers([]);
  check('phone', side === '8000 10' && first === '8000 0' && then === '0 8000', `two pads side by side: ${side}; one, before and after 1|2: ${first}, ${then}`);
  await set({ touchpads: 'one' });
  check('phone', errors.length === 0, 'no error in the page' + errors.map(e => '\n      ' + e).join(''));
}

if (only.includes('away')) {
  page = await browser(true);
  for (const renderer of ['soft', 'gl']) {
    await inMission({ renderer });
    check('away', silent || await until(() => page.evaluate(() => Module.audioContext?.state === 'running'), 5000), `${renderer}: the sound is on before`);
    await page.evaluate(() => { window.__away(true); });
    await about(300);
    const a = await frames();
    await about(1500);
    const b = await frames(), quietNow = await page.evaluate(() => Module.audioContext?.state);
    check('away', a === b && (silent || quietNow === 'suspended'), `${renderer}: hidden, the game stops (${b - a} frames in 1.5 s), sound ${quietNow}`);
    await page.evaluate(() => { window.__away(false); });
    await about(500);
    check('away', await page.isVisible('#away') && await frames() === b, `${renderer}: back, it waits for a finger`);
    await page.tap('#away');
    await about(1500);
    const c = await frames(), since = Date.now() - 1500;
    const heard = await until(() => page.evaluate(() => Module.audioContext?.state === 'running'), 5000);
    check('away', c - b > RATE && c - b < 2 * RATE && (silent || heard), `${renderer}: and goes on at its pace (${c - b} frames in 1.5 s), ` +
          (heard ? `the sound too within ${((Date.now() - since) / 1000).toFixed(1)} s` : 'without its sound'));
    /* the browser takes WebGL's memory, and gives it back */
    /* (WebKit shows the last picture meanwhile, so black says nothing: whether it moves again does) */
    const isLost = () => page.evaluate(() => (Module.canvas.getContext('webgl2') ?? Module.canvas.getContext('webgl'))?.isContextLost());
    const moves = async (): Promise<boolean> => {
      const first = await page.locator('#canvas').screenshot();
      return await until(async () => !first.equals(await page.locator('#canvas').screenshot()), 1500);
    };
    const before = [await share() > 0.5, await moves(), await isLost()];
    await page.evaluate(() => {
      const gl = Module.canvas.getContext('webgl2') ?? Module.canvas.getContext('webgl'), x = gl?.getExtension('WEBGL_lose_context');
      window.__context = () => { x?.restoreContext(); };
      x?.loseContext();
    });
    await about(700);
    const meanwhile = await isLost();
    await page.evaluate(() => { window.__context(); });
    await about(1500);
    const after = [await share() > 0.5, await moves(), await isLost()];
    check('away', `${before}; ${meanwhile}; ${after}` === 'true,true,false; true; true,true,false', `${renderer}: WebGL's memory taken and given back: ` +
          `drawn, moving, lost: before ${before.join(', ')}; meanwhile ${meanwhile}; after ${after.join(', ')}`);
    await page.screenshot({ path: path.join(work, `page-again-${renderer}.png`) });
    check('away', errors.length === 0, `${renderer}: no error in the page` + errors.map(e => '\n      ' + e).join(''));
  }
}

if (only.includes('slow')) {
  page = await browser();
  await inMission({ renderer: 'gl', scale: '4', msaa: '4', aspect: '16:9' }, '', 60);
  const said: string[] = [];
  await page.evaluate(() => { window.__load = 70; });
  for (const re of [/2x now/, /4:3 now/, /PlayStation's now/, /too slow for the game/]) {
    const ok = await page.waitForFunction(r => new RegExp(r).test(statusEl.textContent ?? ''), re.source, { timeout: 60000, polling: 200 }).then(() => true, () => false);
    said.push(ok ? await status() : `(never ${re.source})`);
  }
  await page.evaluate(() => { window.__load = 0; });
  await about(3000);
  const a = await frames();
  await about(4000);
  const rate = (await frames() - a) / 4, made = log.filter(l => /^OpenGL: made again/.test(l)).map(l => l.replace(/^.*again; /, ''));
  check('slow', !said.some(l => l.startsWith('(')) && made.join('; ') === 'scale 2, msaa 0; scale 2, msaa 0; scale 1, msaa 0', `70 ms lost in each picture: ${said.join('; ')} (${made.join('; ')})`);
  check('slow', Math.abs(rate - RATE) < 3 && await page.evaluate(() => val('scale') + val('msaa') + val('aspect')) === '4416:9' && errors.length === 0,
        `and then ${rate.toFixed(1)} frames a second, the settings as they were`);
  await page.screenshot({ path: path.join(work, 'page-lighter.png') });
  /* and one that keeps up is left alone */
  await inMission({ renderer: 'gl' }, '', 60);
  await about(10000);
  check('slow', !log.some(l => /made again/.test(l)), 'a machine that keeps up: nothing taken away');
  /* nor is a display of 30 pictures a second, a phone's that saves its battery */
  await open('--card1 blank', '&hz=30');
  await set({ ...original, renderer: 'gl', scale: '2' });
  await page.click('#play');
  await about(3000);
  const f30 = await frames();
  await about(20000);
  const r30 = (await frames() - f30) / 20;
  check('slow', Math.abs(r30 - RATE) < 2 && !log.some(l => /made again/.test(l)), `a display of 30 pictures a second: ${r30.toFixed(1)} frames a second, nothing taken away`);
}

if (only.includes('memory')) {
  page = await browser();
  await open();
  const start = memory(), whole = fs.statSync(bin).size / (1 << 20);
  let most = start;
  const watch = setInterval(() => { most = Math.max(most, memory()); }, 150);
  for (const [what, files] of [['the .bin', [bin]], ...(opt.zip ? [['the zip', [opt.zip]]] : [])] as [string, string[]][]) {
    most = memory();
    const ready = /Ready/.test(await give(files));
    check('memory', ready && most - start < 0.75 * whole, `${what} of ${whole.toFixed(0)} MB kept and checked: ${most.toFixed(0)} MB at most, ${start.toFixed(0)} before`);
  }
  most = memory();
  await inMission({});
  const heap = await page.evaluate(() => ({ heap: HEAPU8.length / (1 << 20), disc: [...(Module.discCache?.values() ?? [])].reduce((a, b) => a + b.length, 0) / (1 << 20) }));
  clearInterval(watch);
  check('memory', heap.disc <= 25 && heap.heap <= 256, `a mission: the program ${heap.heap.toFixed(0)} MB, the disc's pieces ${heap.disc.toFixed(0)} MB; the browser ${most.toFixed(0)} MB at most`);
}

if (only.includes('storage')) {
  /* a browser that keeps nothing (its storage full; a private window): the picked files are played */
  page = await browser();
  await open();
  await page.click('#forget');
  await statusIs(/Choose/);
  await page.evaluate(() => {
    IDBObjectStore.prototype.put = function () { throw new DOMException('no room', 'QuotaExceededError'); };
  });
  check('storage', /Ready/.test(await give([disc, bin])) && /Not kept/.test(await text('#disc')), 'no room: ' + await text('#disc'));
  await page.click('#play');
  await about(2000);
  check('storage', await frames() > 60 && errors.length === 0, 'and it plays from the picked file');
  if (opt.zip) {
    await open();
    await page.evaluate(() => {
      IDBObjectStore.prototype.put = function () { throw new DOMException('no room', 'QuotaExceededError'); };
    });
    await page.setInputFiles('#pick', [opt.zip]);
    await statusIs(/doesn't keep/);
    check('storage', /unpack it/.test(await status()), await status());
  }
  await open();
  await give([disc, bin]);
}

if (only.includes('full')) {
  page = await browser();
  await open();
  await page.click('#play');
  await about(1000);
  await page.click('#full');
  await about(1000);
  const full = await page.evaluate(() => !!(document.fullscreenElement ?? Reflect.get(document, 'webkitFullscreenElement')));
  const box = there(await page.locator('#canvas').boundingBox(), 'canvas'), before = await frames();
  await about(1000);
  check('full', full && box.width > 1000 && await frames() - before > 40, `full screen, the picture ${box.width.toFixed(0)}x${box.height.toFixed(0)}, the game goes on`);
  await page.click('#full');
  await about(800);
  check('full', !await page.evaluate(() => !!(document.fullscreenElement ?? Reflect.get(document, 'webkitFullscreenElement'))), 'and back');
}

if (['phone', 'away'].some(n => only.includes(n))) page = await browser();

if (only.includes('card')) {
  const readCard = (): Promise<number[] | null> => page.evaluate(() => { try { return Array.from(FS.readFile('/save/card1.mcd')); } catch (e) { return null; } });
  // the walk up to the menu's list of saves, then a slot and its name taken
  const lines = menus.text.slice(menus.text.indexOf('# Save')).split('\n');
  const at = +lines[3].split(' ')[0];
  const saving = menus.text.slice(0, menus.text.indexOf('# Save')) + lines.slice(0, 5).join('\n') + '\n' +
    [240, 480].map(k => `${at + k} CROSS\n${at + k + 10} -\n`).join('');
  fs.writeFileSync(path.join(work, 'save.txt'), saving);
  const theirs = path.join(work, 'native.mcd'), n = at + 800;
  run(nativeProgram, ['--headless', '--frames', String(n), '--input', path.join(work, 'save.txt'), '--card1', theirs, disc]);
  const want = fs.readFileSync(theirs);
  check('card', want.includes('FCOPLAPD'), 'the native build saves a game');
  await open(`--fast --frames ${n} --input /save.txt`);
  await set(original);
  await page.evaluate(t => { try { FS.unlink('/save/card1.mcd'); } catch (e) { } FS.writeFile('/save.txt', t); }, saving);
  await page.click('#play');
  await until(() => log.some(l => l === `${n} frames`) || errors.length > 0, 600000);
  await page.waitForTimeout(1500);
  const made = there(await readCard(), 'card in the page');
  check('card', want.equals(Buffer.from(made)), 'the page saves the same card' + errors.map(e => '\n      ' + e).join(''));
  page = await browser();
  await open();
  check('card', want.equals(Buffer.from(await readCard() || [])), 'kept for the next visit');
  await page.click('#play');
  await page.waitForTimeout(3000);
  // a card of the test's own, given while playing: the page keeps it
  const mine = Buffer.from(made);
  mine.fill('MechaJudgeLA', 0x1E000, 0x1F000);
  fs.writeFileSync(path.join(work, 'card.mcd'), mine);
  await page.setInputFiles('#cardimport', path.join(work, 'card.mcd'));
  await page.waitForTimeout(2000);
  check('card', log.some(l => /card 1 put in/.test(l)), 'one loaded while playing, put in');
  page = await browser();
  await open();
  check('card', Buffer.from(await readCard() || []).equals(mine), 'and kept');
  await page.click('#opensettings');
  const [d] = await Promise.all([page.waitForEvent('download'), page.click('#cardexport')]);
  await d.saveAs(path.join(work, 'out.mcd'));
  check('card', fs.readFileSync(path.join(work, 'out.mcd')).equals(mine), 'downloaded');
}
if (only.includes('net')) {
  if (spawnSync(nativeProgram, ['--net-selftest']).status === 0) {
    page = await browser(false, true);
    await online();
  }
  else console.log('SKIP  net: NOT RUN, as the native build has no WebRTC (docs/PORT.md, PORT_NETPLAY)');
}
await there<BrowserContext>(ctx, 'browser').close();
srv.close();
finish();
