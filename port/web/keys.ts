// The page's script (port/web/page.ts): what the keys and the mouse's
// buttons do, and the gamepads' note.

/* ---- the actions of the keyboard and the mouse (port/host/input.c's, --key
   ACTION=KEY with SDL's key names) ---- */
type KeyAction = 'FORWARD' | 'BACKWARD' | 'STRAFE_LEFT' | 'STRAFE_RIGHT' | 'TURN_LEFT' | 'TURN_RIGHT' | 'JUMP' | 'CROUCH' | 'WALK' |
              'GUN' | 'HEAVY' | 'SPECIAL' | 'TARGET' | 'TRANSFORM' | 'CAMERA' | 'MAP' | 'PAUSE' | 'ACTION';
type ActionMap = Record<KeyAction, string[]>;
const KEY_ACTIONS: [KeyAction, string][] =
  [['FORWARD', 'Forward'], ['BACKWARD', 'Backward'], ['STRAFE_LEFT', 'Step left'], ['STRAFE_RIGHT', 'Step right'],
   ['TURN_LEFT', 'Turn left'], ['TURN_RIGHT', 'Turn right'], ['JUMP', 'Jump (hovering: brake)'], ['CROUCH', 'Crouch'],
   ['WALK', 'Walk slowly'], ['GUN', 'Gun'], ['HEAVY', 'Heavy weapon'], ['SPECIAL', 'Special weapon'],
   ['ACTION', 'Action (use, recharge)'],
   ['TARGET', 'Next target'], ['TRANSFORM', 'Walker or hovercraft'], ['CAMERA', 'Camera'], ['MAP', 'Map'],
   ['PAUSE', 'Pause and menu']];
function defaultActs(): ActionMap {
  return { FORWARD: ['W', 'Up'], BACKWARD: ['S', 'Down'], STRAFE_LEFT: ['A'], STRAFE_RIGHT: ['D'], TURN_LEFT: ['Left'],
           TURN_RIGHT: ['Right'], JUMP: ['Space'], CROUCH: ['C'], WALK: ['Left Shift'], GUN: ['Mouse Left', '1'],
           HEAVY: ['Mouse Right', '2'], SPECIAL: ['Mouse Middle', '3'], ACTION: ['E'], TARGET: ['Q', 'Tab', 'Wheel Up', 'Wheel Down'],
           TRANSFORM: ['F'], CAMERA: ['V'], MAP: ['M'], PAUSE: ['P', 'Escape'] };
}
let acts = defaultActs();

/* ---- the keyboard as a pad (--controls pad, --key BUTTON=KEY) ---- */
type PadButton = 'UP' | 'DOWN' | 'LEFT' | 'RIGHT' | 'CROSS' | 'CIRCLE' | 'SQUARE' | 'TRIANGLE' |
                 'L1' | 'R1' | 'L2' | 'R2' | 'START' | 'SELECT';
type KeyMap = Record<PadButton, string[]>;
const BUTTONS: [PadButton, string][] =
  [['UP', 'Up'], ['DOWN', 'Down'], ['LEFT', 'Left'], ['RIGHT', 'Right'], ['CROSS', '✕ Cross'],
   ['CIRCLE', '○ Circle'], ['SQUARE', '□ Square'], ['TRIANGLE', '△ Triangle'],
   ['L1', 'L1'], ['R1', 'R1'], ['L2', 'L2'], ['R2', 'R2'], ['START', 'Start'], ['SELECT', 'Select']];
function defaultKeys(): KeyMap {
  return { UP: ['Up'], DOWN: ['Down'], LEFT: ['Left'], RIGHT: ['Right'], CROSS: ['X', 'Space'], CIRCLE: ['C'],
           SQUARE: ['Z'], TRIANGLE: ['S'], L1: ['Q'], R1: ['W'], L2: ['A'], R2: ['D'], START: ['Return'],
           SELECT: ['Right Shift', 'Backspace'] };
}
let keys = defaultKeys();
/* what was kept of either: whether there was anything */
function readKeys<T extends string>(name: string, of: [T, string][], into: Record<T, string[]>): boolean {
  try {
    const kept: unknown = JSON.parse(localStorage.getItem(name) || 'null');
    if (!kept || typeof kept !== 'object') return false;
    of.forEach(function (b) {
      const ks: unknown = Reflect.get(kept, b[0]);
      if (Array.isArray(ks)) into[b[0]] = ks.filter(function (k: unknown) { return typeof k === 'string'; }).slice(0, 4);
    });
    return true;
  } catch (e) { return false; /* (not JSON: the defaults) */ }
}
/* (kept before there was ACTION: E was the special weapon's by default, and is
   ACTION's now, unless the player had put it on something else) */
if (readKeys('mechajudgela.actions', KEY_ACTIONS, acts) &&
    !/"ACTION":/.test(localStorage.getItem('mechajudgela.actions') || '')) {
  if (acts.SPECIAL.length > 1) acts.SPECIAL = acts.SPECIAL.filter(function (k) { return k !== 'E'; });
  if (KEY_ACTIONS.some(function (a) { return a[0] !== 'ACTION' && acts[a[0]].includes('E'); })) acts.ACTION = [];
}
/* (who had set the pad's keys before there was anything else keeps them) */
if (readKeys('mechajudgela.keys', BUTTONS, keys) && localStorage.getItem('mechajudgela.controls') === null &&
    JSON.stringify(keys) !== JSON.stringify(defaultKeys())) setVal('controls', 'pad');
function saveKeys(): void {
  localStorage.setItem('mechajudgela.keys', JSON.stringify(keys));
  localStorage.setItem('mechajudgela.actions', JSON.stringify(acts));
  drawKeys();
}
const SIDED: Record<string, string> = { Shift: 'Shift', Control: 'Ctrl', Alt: 'Alt', Meta: 'GUI' };
const NAMED: Record<string, string | undefined> =
  { Space: 'Space', Enter: 'Return', Backspace: 'Backspace', Tab: 'Tab', Comma: ',', Period: '.', Slash: '/',
    Semicolon: ';', Quote: '\'', BracketLeft: '[', BracketRight: ']', Backslash: '\\', Minus: '-', Equal: '=',
    Backquote: '`', Home: 'Home', End: 'End', PageUp: 'PageUp', PageDown: 'PageDown', Insert: 'Insert',
    Delete: 'Delete', NumpadEnter: 'Keypad Enter', NumpadAdd: 'Keypad +', NumpadSubtract: 'Keypad -',
    NumpadMultiply: 'Keypad *', NumpadDivide: 'Keypad /', NumpadDecimal: 'Keypad .', CapsLock: 'CapsLock' };
/* a key's DOM code as SDL names its scancode (SDL_GetScancodeFromName) */
function sdlName(code: string): string | null {
  let m: RegExpExecArray | null;
  if ((m = /^Key([A-Z])$/.exec(code))) return m[1];
  if ((m = /^Digit(\d)$/.exec(code))) return m[1];
  if ((m = /^Numpad(\d)$/.exec(code))) return 'Keypad ' + m[1];
  if ((m = /^F(\d+)$/.exec(code))) return code;
  if ((m = /^Arrow(Up|Down|Left|Right)$/.exec(code))) return m[1];
  if ((m = /^(Shift|Control|Alt|Meta)(Left|Right)$/.exec(code)))
    return m[2] + ' ' + SIDED[m[1]];
  return NAMED[code] || null;
}
/* and what the player's own keyboard has on it, where the browser says so:
   the keys go by their place (W is an AZERTY keyboard's Z) */
const layout = new Map<string, string>();
interface LayoutMap { forEach(f: (key: string, code: string) => void): void }
interface LayoutKeyboard { getLayoutMap(): Promise<LayoutMap> }
function isLayoutKeyboard(k: unknown): k is LayoutKeyboard {
  return typeof k === 'object' && k !== null && typeof Reflect.get(k, 'getLayoutMap') === 'function';
}
(function () {
  const k: unknown = Reflect.get(navigator, 'keyboard');
  if (!isLayoutKeyboard(k)) return;
  k.getLayoutMap().then(function (m) {
    m.forEach(function (key, code) {
      const n = sdlName(code);
      if (n && key.trim()) layout.set(n, key.toUpperCase());
    });
    drawKeys();
  }).catch(function () { /* (not allowed: a US keyboard's names) */ });
})();
Module.keyName = function (us) { return layout.get(us); };
const SHOWN: Record<string, string | undefined> =
  { 'Mouse Left': 'left button', 'Mouse Right': 'right button', 'Mouse Middle': 'middle button', 'Mouse 4': 'fourth button',
    'Mouse 5': 'fifth button', 'Wheel Up': 'wheel up', 'Wheel Down': 'wheel down', Return: 'Enter', Up: '↑', Down: '↓',
    Left: '←', Right: '→' };
function keyName(k: string): string { return layout.get(k) ?? SHOWN[k] ?? k; }

/* ---- the table of either ---- */
let capture: { id: string; add: boolean } | null = null;   /* waiting for a key */
function ofPc(): boolean { return val('controls') === 'keys'; }
interface Bound { id: string; label: string; keys: string[]; set(to: string[]): void }
function bounds(): Bound[] {
  if (ofPc()) return KEY_ACTIONS.map(function (a) { return { id: a[0], label: a[1], keys: acts[a[0]], set: function (to) { acts[a[0]] = to; } }; });
  return BUTTONS.map(function (b) { return { id: b[0], label: b[1], keys: keys[b[0]], set: function (to) { keys[b[0]] = to; } }; });
}
function drawKeys(): void {
  const t = element('keytable', HTMLTableElement);
  t.textContent = '';
  bounds().forEach(function (b) {
    const tr = t.insertRow(), name = tr.insertCell(), ks = tr.insertCell(), act = tr.insertCell();
    name.textContent = b.label;
    if (capture && capture.id === b.id) ks.innerHTML = '<i>' + (ofPc() ? 'press a key, a mouse button, or turn the wheel...' : 'press a key...') + '</i>';
    else b.keys.forEach(function (k) {
      const s = document.createElement('span');
      s.className = 'kbd';
      s.textContent = keyName(k);
      ks.appendChild(s);
    });
    const ways: [string, boolean][] = [['Set', false], ['Add', true]];
    ways.forEach(function (a) {
      const bt = document.createElement('button');
      bt.type = 'button';
      bt.className = 'quiet small' + (capture && capture.id === b.id && capture.add === a[1] ? ' capturing' : '');
      bt.textContent = a[0];
      bt.disabled = a[1] && b.keys.length >= 4;
      bt.onclick = function () { capture = { id: b.id, add: a[1] }; drawKeys(); };
      act.appendChild(bt);
    });
  });
  $('orbutton').textContent = ofPc() ? ' or a mouse button' : '';
  keyHint();
}
/* the key (or button) for what waits for one; it is taken from any other */
function captured(n: string): void {
  const c = capture;
  if (!c) return;
  bounds().forEach(function (b) {
    if (b.id !== c.id) { if (b.keys.includes(n)) b.set(b.keys.filter(function (k) { return k !== n; })); }
    else if (!c.add) b.set([n]);
    else if (!b.keys.includes(n)) b.set(b.keys.concat(n));
  });
  capture = null;
  saveKeys();
}
addEventListener('keydown', function (e) {
  if (!capture) return;
  e.preventDefault();
  e.stopImmediatePropagation();
  if (e.code === 'Escape') { capture = null; drawKeys(); return; }
  const n = sdlName(e.code);
  if (!n) { showStatus('That key (' + e.code + ') can\'t be bound.'); return; }
  captured(n);
}, true);
/* (a click on the settings' own buttons is that) */
addEventListener('mousedown', function (e) {
  const n = ['Mouse Left', 'Mouse Middle', 'Mouse Right', 'Mouse 4', 'Mouse 5'][e.button];
  if (!capture || !ofPc() || !n || (e.target instanceof Element && e.target.closest('button, select, input'))) return;
  e.preventDefault();
  captured(n);
}, true);
addEventListener('wheel', function (e) {
  if (!capture || !ofPc() || e.deltaY === 0) return;
  e.preventDefault();
  captured(e.deltaY < 0 ? 'Wheel Up' : 'Wheel Down');
}, { capture: true, passive: false });
element('settings', HTMLDialogElement).addEventListener('contextmenu', function (e) { if (ofPc()) e.preventDefault(); });
$('keyreset').onclick = function () {
  if (ofPc()) acts = defaultActs(); else keys = defaultKeys();
  capture = null;
  saveKeys();
};
function keyHint(): void {
  if (ofPc()) {
    const k = function (a: KeyAction) { return acts[a].map(keyName).join('/') || '(none)'; };
    $('keys').textContent = 'The mouse turns; ' + [k('FORWARD'), k('STRAFE_LEFT'), k('BACKWARD'), k('STRAFE_RIGHT')].join(' ') +
      ' walk; jump ' + k('JUMP') + ', crouch ' + k('CROUCH') + ', gun ' + k('GUN') + ', heavy ' + k('HEAVY') + ', special ' +
      k('SPECIAL') + ', action ' + k('ACTION') + ', next target ' + k('TARGET') + ', walker or hovercraft ' + k('TRANSFORM') + ', camera ' + k('CAMERA') +
      ', map ' + k('MAP') + ', menu ' + k('PAUSE') + '; gamepads too (Settings, Controls).';
    return;
  }
  const k = function (b: PadButton) { return keys[b].map(keyName).join('/') || '(none)'; };
  $('keys').textContent = 'Arrows: ' + [k('UP'), k('LEFT'), k('DOWN'), k('RIGHT')].join(' ') + ', ✕ ' + k('CROSS') +
    ', ○ ' + k('CIRCLE') + ', □ ' + k('SQUARE') + ', △ ' + k('TRIANGLE') + ', L1 R1 L2 R2 ' +
    [k('L1'), k('R1'), k('L2'), k('R2')].join(' ') + ', Start ' + k('START') + ', Select ' + k('SELECT') +
    '; gamepads too (Settings, Controls).  Click the picture for the keyboard.';
}
/* the program's options: what isn't the default */
function keyArgs(): string[] {
  const out = ['--controls', ofPc() ? 'keys' : 'pad'], d: Record<string, string[]> = ofPc() ? defaultActs() : defaultKeys();
  bounds().forEach(function (b) {
    if (b.keys.join('|') === d[b.id].join('|')) return;
    if (!b.keys.length) out.push('--key', b.id + '=none');
    b.keys.forEach(function (k) { out.push('--key', b.id + '=' + k); });
  });
  if (ofPc()) {
    out.push('--mouse-speed', val('mousespeed'));
    if (on('invertmouse')) out.push('--invert-mouse');
  }
  return out;
}
drawKeys();
greyOut();
addEventListener('gamepadconnected', function () {
  const g = navigator.getGamepads ? navigator.getGamepads().filter(function (p) { return p !== null; }) : [];
  $('padlist').textContent = '  Connected: ' + g.map(function (p) { return p.id.replace(/\s*\(.*$/, ''); }).join(', ') + '.';
});
