// The page's script (port/web/page.ts): the page going away and coming
// back (another tab, another app, the screen locked), its menu over the
// game, the sound's and the picture's being taken away by the browser, the
// screen kept on.
//
// A game of this machine alone is held while the page is hidden or its menu
// is open: the program stops at the next frame (port/host/web.c's
// host_web_breathe) and knows nothing of it.  An online match isn't, as the
// other player's would stop too: it goes on as far as the browser lets it,
// and after ten seconds without a word the other's says that this one is
// gone (docs/NETPLAY.md).

const holding = new Set<string>();
function hold(why: string, on: boolean): void {
  if (on) holding.add(why); else holding.delete(why);
  const now = started && holding.size > 0 && !netPlaying();
  if (now === (Module.held ?? false)) return;
  Module.held = now;
  letGoOfTouch();
  const ac = gameAudio();
  if (now) { if (ac && ac.state === 'running') ac.suspend().catch(function () { /* (closed) */ }); }
  else {
    resumeAudio();
    Module.letGo?.();
  }
}

/* ---- the sound: the browser may start it suspended until the player's
   input (its autoplay rules), and iOS interrupts it for a call or another
   app.  Any key, click or touch resumes it; a touch counts for Safari when
   it ends ---- */
function gameAudio(): AudioContext | undefined { return Module.audioContext || Module.SDL2?.audioContext; }
function resumeAudio(): void {
  const ac = gameAudio();
  if (ac && !Module.held && ac.state !== 'running' && ac.state !== 'closed')
    ac.resume().catch(function () { /* (not yet: the next touch, or no device) */ });
}
['keydown', 'pointerdown', 'pointerup', 'touchend', 'click'].forEach(function (e) { addEventListener(e, resumeAudio, true); });
/* an iPhone's sound is a game's, not a ringtone's: heard with the ring switch off */
(function () {
  const session: unknown = Reflect.get(navigator, 'audioSession');
  if (typeof session === 'object' && session !== null) {
    try { Reflect.set(session, 'type', 'playback'); } catch (e) { /* (an older one) */ }
  }
})();

/* ---- the screen kept on while the game goes on (a controller's buttons
   aren't the screen's touches) ---- */
let awake: WakeLockSentinel | null = null;
function keepAwake(): void {
  if (!started || document.hidden || !('wakeLock' in navigator) || (awake && !awake.released)) return;
  navigator.wakeLock.request('screen').then(function (w) { awake = w; }).catch(function () { /* (the battery is low: as it likes) */ });
}

/* ---- timers for a hidden page in a match: its own are held to one a
   second, a worker's aren't ---- */
interface TimerScope {
  onmessage: ((e: MessageEvent<{ id: number; ms: number }>) => void) | null;
  postMessage(id: number): void;
  setTimeout(f: () => void, ms: number): number;
}
let timers: Worker | null = null;
function hiddenTimers(): void {
  if (timers) return;
  const src = '(' + (function (g: TimerScope) {
    g.onmessage = function (e) { g.setTimeout(function () { g.postMessage(e.data.id); }, e.data.ms); };
  }).toString() + ')(self);';
  try { timers = new Worker(URL.createObjectURL(new Blob([src], { type: 'text/javascript' }))); }
  catch (e) { return; }                                   /* (the page's own, then) */
  const waiting = new Map<number, () => void>(), w = timers;
  let n = 0;
  w.onmessage = function (e: MessageEvent<number>) {
    const f = waiting.get(e.data);
    waiting.delete(e.data);
    f?.();
  };
  Module.later = function (f, ms) { waiting.set(++n, f); w.postMessage({ id: n, ms: ms }); };
}

/* ---- away and back ---- */
document.addEventListener('visibilitychange', function () {
  if (!started) return;
  letGoOfTouch();
  if (document.hidden) {
    hold('away', true);
    return;
  }
  keepAwake();
  /* (a finger's tap: whoever comes back has to be ready, and iOS wants one for the sound) */
  if (Module.held && hands === 'touch') $('away').hidden = false;
  else hold('away', false);
  resumeAudio();
});
addEventListener('blur', function () { if (started) letGoOfTouch(); });
$('away').onclick = function () {
  $('away').hidden = true;
  hold('away', false);
};

/* ---- the page's menu, over the game on a small screen ---- */
function openMenu(on: boolean): void {
  document.body.classList.toggle('menu', on);
  $('goon').hidden = !on;
  hold('menu', on);
}
$('goon').onclick = function () { openMenu(false); };

/* a line of the page's own over the picture, where its status can't be seen */
let sayTimer = 0;
function say(s: string): void {
  showStatus(s);
  const el = $('said');
  el.textContent = s;
  el.hidden = !s || !document.body.classList.contains('touching');
  clearTimeout(sayTimer);
  sayTimer = setTimeout(function () { el.hidden = true; }, 6000);
}

/* ---- WebGL's memory, which a phone takes from a page in the background:
   given back empty, and the program draws everything into it anew ---- */
let lostTimer = 0;
Module.canvas.addEventListener('webglcontextlost', function (e) {
  if (!started) return;
  e.preventDefault();                                     /* (it is to be given back) */
  clearTimeout(lostTimer);
  lostTimer = setTimeout(function () {
    say('The browser took the picture\'s memory away and doesn\'t give it back: reload the page (what is saved is kept)');
  }, 8000);
});
Module.canvas.addEventListener('webglcontextrestored', function () {
  clearTimeout(lostTimer);
  if (started) loaded(Module._web_picture_lost, 'web_picture_lost')();
});
