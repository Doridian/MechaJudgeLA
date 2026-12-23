// The page's script (port/web/page.ts): the touch controls.
//
// From FutureTankSR's port/web/touch.ts (the same author: NOTICES.md), whose
// buttons were a pad's.  These are what Future Cop does with them, as its
// own controller screen calls it (Options, "View or change controller
// options"), each with the pad's sign the menus' texts speak of:
//
//   left thumb    forward, back, turning, and jinking past the ring's sides
//   right thumb   the gun, the heavy and the special weapon, jump
//   above         action, transform, the next target; the camera, the map
//
// The button that does each is asked of the program (web_pad_button), so
// another of the game's controller options changes nothing here but the
// signs.  Any number of fingers: each presses what is under it, two buttons
// between two, and slides from one to the next.  port/host/web.c reads
// Module.touchButtons and touchButtons2 each vertical blank;
// Module.touchPad2 says that pad 2 is connected.

const PAD: Record<PadButton, number> =
  { SELECT: 1, START: 8, UP: 16, RIGHT: 32, DOWN: 64, LEFT: 128, L2: 256, R2: 512, L1: 1024, R1: 2048,
    TRIANGLE: 4096, CIRCLE: 8192, CROSS: 16384, SQUARE: 32768 };
const SIGN: Record<PadButton, string> =
  { SELECT: 'SELECT', START: 'START', UP: '▲', RIGHT: '▶', DOWN: '▼', LEFT: '◀', L2: 'L2', R2: 'R2', L1: 'L1', R1: 'R1',
    TRIANGLE: '△', CIRCLE: '○', CROSS: '✕', SQUARE: '□' };
/* the game's actions: web_pad_button()'s number, and the button of the
   game's first option (until the game has set its own) */
type Action = 'FORWARD' | 'BACK' | 'LEFT' | 'RIGHT' | 'GUN' | 'HEAVY' | 'SPECIAL' | 'JUMP' | 'TARGET' | 'ACTION' |
              'JINK_LEFT' | 'JINK_RIGHT' | 'CAMERA' | 'MAP';
const ACTIONS: Record<Action, [number, PadButton]> =
  { FORWARD: [0, 'UP'], BACK: [1, 'DOWN'], LEFT: [2, 'LEFT'], RIGHT: [3, 'RIGHT'], GUN: [4, 'SQUARE'], HEAVY: [5, 'CROSS'],
    SPECIAL: [6, 'CIRCLE'], JUMP: [7, 'TRIANGLE'], TARGET: [8, 'R1'], ACTION: [9, 'L1'], JINK_LEFT: [10, 'L2'],
    JINK_RIGHT: [11, 'R2'], CAMERA: [12, 'SELECT'], MAP: [13, 'START'] };
let touchPad = 0;      /* the pad that one pad's controls are (the 1|2 button) */
/* what was used last: the controls are there for fingers only */
let hands: 'touch' | 'other' = 'matchMedia' in window && matchMedia('(pointer: coarse)').matches ? 'touch' : 'other';
let showTouch: () => void;
let letGoOfTouch: () => void;
(function () {
  const T = $('touch');
  /* a button: its middle and radius (from its group's top left corner; w: half its width), what it does */
  interface Button { el: HTMLElement; sign: HTMLElement; x: number; y: number; r: number; w: number; does: Action[] }
  /* one pad's controls: the ring on the left, the buttons */
  interface Pad { p: number; ring: { el: HTMLElement; x: number; y: number; r: number; marks: [HTMLElement, Action][] }; buttons: Button[] }
  let pads: Pad[] = [];
  /* a finger: where it is, and on which pad's ring or buttons it began */
  interface Finger { pad: Pad; ring: boolean; x: number; y: number }
  const fingers = new Map<number, Finger>();

  function bitOf(p: number, a: Action): number {
    const [n, usual] = ACTIONS[a];
    return (started && Module._web_pad_button ? Module._web_pad_button(p, n) : 0) || PAD[usual];
  }
  function signOf(p: number, a: Action): string {
    const bit = bitOf(p, a), b = BUTTONS.find(function (b) { return PAD[b[0]] === bit; });
    return b ? SIGN[b[0]] : '';
  }
  function add(parent: HTMLElement, cls: string, text = ''): HTMLElement {
    const d = document.createElement('div');
    d.className = cls;
    d.textContent = text;
    parent.appendChild(d);
    return d;
  }
  function place(el: HTMLElement, x: number, y: number, w: number, h: number): void {
    el.style.cssText = 'left:' + (x - w / 2) + 'px;top:' + (y - h / 2) + 'px;width:' + w + 'px;height:' + h + 'px;';
  }

  /* the middle of the row the camera, the map and the menu are in: at the
     top, or under the picture where that leaves the room (shell.html: on a
     screen higher than wide the picture is at the top, 75vw or 60% high) */
  function rowAt(W: number, H: number, k: number): number {
    const under = Math.min(0.75 * innerWidth, 0.6 * H);
    return (H > innerWidth && H - under > 370 * k ? under : 0) + 15 * k + 6;
  }
  /* one pad's controls in `box`, W by H */
  function pad(box: HTMLElement, p: number, W: number, H: number): Pad {
    const k = Math.min(1.2, W / 470, H / 300);
    /* (a tablet is held by its sides, not by its corners) */
    const up = Math.max(0, H - 420) * 0.25, y0 = H - 100 * k - up;
    const R = 62 * k, rx = 2.05 * R, D = 60 * k, r = 33 * k, bx = W - D - r - 14 * k;
    const made: Pad = { p: p, ring: { el: add(box, 'zone'), x: rx, y: y0, r: R, marks: [] }, buttons: [] };
    place(made.ring.el, rx, y0, 4.1 * R, 3.1 * R);
    place(add(box, 'ring'), rx, y0, 2 * R, 2 * R);
    const marks: [Action, number, number, string][] =
      [['FORWARD', 0, -0.68, '▲'], ['BACK', 0, 0.68, '▼'], ['LEFT', -0.68, 0, '↺'], ['RIGHT', 0.68, 0, '↻'],
       ['JINK_LEFT', -1.55, 0, '◀ JINK'], ['JINK_RIGHT', 1.55, 0, 'JINK ▶']];
    marks.forEach(function (m) {
      const jink = Math.abs(m[1]) > 1, el = add(box, jink ? 'mark jink' : 'mark', m[3]);
      place(el, rx + m[1] * R, y0 + m[2] * R, (jink ? 0.8 : 0.6) * R, (jink ? 1.3 : 0.6) * R);
      el.style.fontSize = (jink ? 11 : 20) * k + 'px';
      el.dataset.a = m[0];
      made.ring.marks.push([el, m[0]]);
    });
    function button(name: string, label: string, does: Action[], x: number, y: number, r: number, w = r): void {
      const el = add(box, w > r ? 'tb wide' : 'tb'), word = add(el, 'word', label), sign = add(el, 'sign');
      place(el, x, y, 2 * w, 2 * r);
      word.style.fontSize = Math.max(8, (w > r ? 0.65 : 0.33) * r) + 'px';
      sign.style.fontSize = Math.max(8, 0.42 * r) + 'px';
      el.dataset.a = name;
      made.buttons.push({ el: el, sign: sign, x: x, y: y, r: r, w: w, does: does });
    }
    button('JUMP', 'JUMP', ['JUMP'], bx, y0 - D, r);
    button('HEAVY', 'HEAVY', ['HEAVY'], bx, y0 + D, r);
    button('GUN', 'GUN', ['GUN'], bx - D, y0, r);
    button('SPECIAL', 'SPECIAL', ['SPECIAL'], bx + D, y0, r);
    /* above: on a high screen (the picture over the controls, a tablet) near the thumbs, else at the top */
    const s = 23 * k, ty = Math.max(s + 6, y0 - 1.9 * R - s);
    button('ACTION', 'ACTION', ['ACTION'], 14 * k + s, ty, s);
    button('TRANSFORM', 'TRANSF.', ['ACTION', 'TARGET'], 26 * k + 3 * s, ty, s);
    button('TARGET', 'TARGET', ['TARGET'], W - 14 * k - s, ty, s);
    const m = 15 * k, my = rowAt(W, H, k);
    button('CAMERA', 'CAMERA', ['CAMERA'], W / 2 - 31 * k, my, m, 28 * k);
    button('MAP', 'MAP', ['MAP'], W / 2 + 31 * k, my, m, 28 * k);
    return made;
  }

  function build(): void {
    T.textContent = '';
    fingers.clear();
    const how = select('touchpads').value, W = T.clientWidth, H = T.clientHeight;
    if (how === 'two') {
      pads = [0, 1].map(function (p) {
        const h = add(T, 'half');
        add(h, 'who', 'PAD ' + (p + 1));
        return pad(h, p, W / 2, H);
      });
    } else {
      pads = [pad(T, how === 'switch' ? touchPad : 0, W, H)];
    }
    /* the page's own: its menu, and the other pad */
    const k = Math.min(1.2, W / 470, H / 300);
    const menu = add(T, 'tb page', '☰');
    menu.dataset.page = 'menu';
    place(menu, W - 92 * k, rowAt(W, H, k), 32 * k, 30 * k);
    if (how === 'switch') {
      const other = add(T, 'tb page', touchPad ? '2|1' : '1|2');
      other.dataset.page = 'pad';
      place(other, 162 * k, rowAt(W, H, k), 34 * k, 30 * k);
    }
    update();
  }

  /* what a finger presses */
  function under(f: Finger): Action[] {
    const out: Action[] = [];
    if (f.ring) {
      const R = f.pad.ring, x = (f.x - R.x) / R.r, y = (f.y - R.y) / R.r, side = Math.abs(x) > 1.15;
      if (Math.hypot(x, y) < 0.22) return out;
      /* eight ways, each an eighth of the circle; past the ring's sides it jinks in place of turning */
      const steep = Math.abs(y) > Math.abs(x) * 0.4142, flat = Math.abs(x) > Math.abs(y) * 0.4142;
      if (side ? Math.abs(y) > 0.5 : steep) out.push(y < 0 ? 'FORWARD' : 'BACK');
      if (side) out.push(x < 0 ? 'JINK_LEFT' : 'JINK_RIGHT');
      else if (flat) out.push(x < 0 ? 'LEFT' : 'RIGHT');
      return out;
    }
    f.pad.buttons.forEach(function (b) {
      if (Math.hypot((f.x - b.x) / b.w, (f.y - b.y) / b.r) <= 1.3) out.push(...b.does);
    });
    return out;
  }
  function update(): void {
    const bits = [0, 0], held = pads.map(function () { return new Set<Action>(); });
    fingers.forEach(function (f) {
      under(f).forEach(function (a) {
        bits[f.pad.p] |= bitOf(f.pad.p, a);
        held[pads.indexOf(f.pad)]?.add(a);
      });
    });
    Module.touchButtons = bits[0];
    Module.touchButtons2 = bits[1];
    const how = select('touchpads').value;
    Module.touchPad2 = !T.hidden && (how === 'two' || how === 'switch') ? 1 : 0;
    pads.forEach(function (p, i) {
      const h = held[i];
      p.ring.marks.forEach(function (m) { m[0].classList.toggle('on', h.has(m[1])); });
      p.buttons.forEach(function (b) {
        b.el.classList.toggle('on', b.does.every(function (a) { return h.has(a); }));
        const s = b.does.map(function (a) { return signOf(p.p, a); }).join('+');
        if (b.sign.textContent !== s) b.sign.textContent = s;
      });
    });
  }
  /* where an event is in pad i's box */
  function local(i: number, e: PointerEvent): { x: number; y: number } {
    const b = (T.querySelectorAll('.half')[i] ?? T).getBoundingClientRect();
    return { x: e.clientX - b.left, y: e.clientY - b.top };
  }

  /* (the controls lie over the picture and let through what isn't near
     one: every touch on the page's stage comes here) */
  $('stage').addEventListener('pointerdown', function (e) {
    if (T.hidden || document.body.classList.contains('menu')) return;
    if (e.target instanceof HTMLElement && e.target.dataset.page) {
      e.preventDefault();
      if (e.target.dataset.page === 'menu') openMenu(true);
      else { touchPad ^= 1; build(); }
      return;
    }
    for (let i = 0; i < pads.length; i++) {
      const p = pads[i], at = local(i, e), R = p.ring;
      const f: Finger = { pad: p, ring: Math.abs(at.x - R.x) < 2.05 * R.r && Math.abs(at.y - R.y) < 1.55 * R.r, x: at.x, y: at.y };
      if (!f.ring && !under(f).length) continue;
      e.preventDefault();
      fingers.set(e.pointerId, f);
      update();
      return;
    }
  });
  /* (a touch's pointer is captured by the element it went down on: its
     moves come here all the same, as they rise to the window) */
  addEventListener('pointermove', function (e) {
    const f = fingers.get(e.pointerId);
    if (!f) return;
    const at = local(pads.indexOf(f.pad), e);
    f.x = at.x; f.y = at.y;
    update();
  });
  function up(e: PointerEvent): void { if (fingers.delete(e.pointerId)) update(); }
  (['pointerup', 'pointercancel'] as const).forEach(function (n) { addEventListener(n, up); });
  letGoOfTouch = function () { fingers.clear(); update(); };

  /* no scrolling, zooming, magnifying or selecting while the game is
     played (touch-action does most of it; Safari zooms by a double tap or
     two fingers without asking it) */
  (['touchstart', 'touchmove'] as const).forEach(function (n) {
    $('stage').addEventListener(n, function (e) {
      const on = e.target;
      if (started && e.cancelable && !(on instanceof Element && on.closest('button'))) e.preventDefault();
    }, { passive: false });
  });
  ['gesturestart', 'gesturechange', 'dblclick'].forEach(function (n) {
    addEventListener(n, function (e) { if (started) e.preventDefault(); }, { passive: false });
  });

  /* which hands: a finger shows the controls, a key or a controller's button
     takes them away (away.ts looks at the controllers) */
  addEventListener('pointerdown', function (e) { if (e.pointerType === 'touch') setHands('touch'); }, true);
  addEventListener('keydown', function (e) {
    if (started && !(e.target instanceof HTMLInputElement)) setHands('other');
  }, true);

  let shown = '';
  showTouch = function () {
    const m = select('touchmode').value;
    T.hidden = !started || m === 'off' || (m === 'auto' && hands !== 'touch');
    document.body.classList.toggle('touching', !T.hidden);
    Module.touchShown = !T.hidden;
    const now = T.hidden ? '' : select('touchpads').value + ':' + T.clientWidth + 'x' + T.clientHeight;
    if (now !== shown) {
      shown = now;
      if (T.hidden) { pads = []; fingers.clear(); } else build();
    }
    update();
  };
  /* (another shape: the device turned, the browser's bars gone) */
  new ResizeObserver(function () { showTouch(); }).observe(T);
  addEventListener('resize', function () { showTouch(); });
})();
function setHands(h: 'touch' | 'other'): void {
  if (h === hands) return;
  hands = h;
  showTouch();
}
