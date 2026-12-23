// The page's script (port/web/page.ts), last part: the game started, and
// the page's own start (the kept disc).

/* ---- the game ---- */
function start(): void {
  if (started || !ready || !disc || disc.error) return;
  const d = disc, callMain = loaded(Module.callMain, 'callMain');
  started = true;
  /* the .cue into the program's files (/disc), the .bin files the
     browser's (port/host/web.c reads them a piece at a time) */
  const files: Record<string, DiscFile> = Module.discFiles = {};
  d.files.forEach(function (f) { files['/disc/' + f.name] = f; });
  let image = '/disc/' + d.files[0].name;
  if (d.cue) {
    FS.writeFile('/disc/' + d.cue, d.cueText || '');
    image = '/disc/' + d.cue;
  }
  const r = val('renderer');
  /* (what isn't the original's is named: the program's own default is every enhancement) */
  const args = ['--no-settings', '--no-dialogs', '--no-vsync', '--card1', CARD, '--original', '--renderer', r];
  if (r === 'gl') {
    args.push('--scale', val('scale'));
    if (val('aspect') !== '4:3') args.push('--aspect', val('aspect'));
    if (val('msaa') !== '0') args.push('--msaa', val('msaa'));
    if (on('perspective')) args.push('--perspective');
    if (on('nowobble')) args.push('--no-wobble');
    if (on('bilinear')) args.push('--bilinear');
    if (on('nodither')) args.push('--no-dither');
    if (on('interpolate')) args.push('--interpolate');
    if (val('view') !== 'split') args.push('--view', val('view'));
  }
  if (on('morememory')) args.push('--more-memory');
  if (on('fastloads')) args.push('--fast-loads');
  if (!on('sound')) args.push('--no-sound');
  if (val('keyboard') !== '1') args.push('--keyboard', val('keyboard'));
  if (!on('sticks')) args.push('--digital');
  if (!on('rumble')) args.push('--no-rumble');
  args.push(...keyArgs(), ...netArgs(), ...MORE, image);
  console.log('mechajudgela ' + args.join(' '));
  $('start').hidden = true;
  $('intro').hidden = true;
  $('full').hidden = !canFull();
  document.body.classList.add('playing');
  scrollTo(0, 0);
  showTouch();
  keepAwake();
  showStatus('');
  Module.canvas.focus();
  callMain(args);
  dispatchEvent(new Event('resize'));
}
$('play').onclick = start;
Module.canvas.addEventListener('click', function () { Module.canvas.focus(); });
Module.canvas.addEventListener('contextmenu', function (e) { e.preventDefault(); });
/* SDL takes the canvas's size from its CSS size on the window's resize
   events: any change of the canvas (full screen, the panel, the device
   turned) is passed on as one */
new ResizeObserver(function () { if (started) dispatchEvent(new Event('resize')); }).observe(Module.canvas);
/* full screen: the whole page's, so that its menu is there too.  Older
   Safaris have it under a name of their own; an iPhone's has none, but a
   page on the Home Screen has no bars (shell.html's meta tags) */
function fullFunction(on: Document | HTMLElement, names: string[]): (() => unknown) | null {
  for (const n of names) {
    const f: unknown = Reflect.get(on, n);
    if (typeof f === 'function') return function () { return f.call(on); };
  }
  return null;
}
function canFull(): boolean {
  return document.fullscreenEnabled || Reflect.get(document, 'webkitFullscreenEnabled') === true;
}
$('full').onclick = async function () {
  const root = document.documentElement;
  const isFull = document.fullscreenElement ?? Reflect.get(document, 'webkitFullscreenElement');
  const go = isFull ? fullFunction(document, ['exitFullscreen', 'webkitExitFullscreen']) :
    fullFunction(root, ['requestFullscreen', 'webkitRequestFullscreen']);
  try {
    if (go) await go();
    openMenu(false);
    Module.canvas.focus();
  } catch (e) { showStatus('Full screen: ' + reason(e)); }
};

/* ---- small screens and Apple's ---- */
(function () {
  const touches = navigator.maxTouchPoints > 0;
  /* (iPadOS calls itself a Mac) */
  const apple = /iPhone|iPad|iPod/.test(navigator.userAgent) || (/Macintosh/.test(navigator.userAgent) && touches);
  const home = Reflect.get(navigator, 'standalone') === true || matchMedia('(display-mode: standalone)').matches;
  /* (phones' file pickers grey out what they have no type for, as a .cue) */
  if (touches) ['pick', 'cardimport'].forEach(function (id) { input(id).removeAttribute('accept'); });
  if (apple && !home && !canFull()) $('homescreen').hidden = false;
})();

loadDisc().then(function (d) { showDisc(d); if (d) persist(false); }).catch(function (e: unknown) { showStatus('The browser\'s storage: ' + reason(e)); });
