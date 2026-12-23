// The page's script (port/web/page.ts): a machine that can't keep up.
//
// The program keeps the game's pace whatever happens and leaves out
// pictures that would come too late (port/host/pace.c).  When it has to
// leave out many for some seconds, the picture is made to cost less, a step
// at a time (web_lighter: port/host/video_gl.c), for the rest of this run:
// the settings stay as they are.  Pictures between the frames leave
// themselves out.

const LIGHTER = ['', 'the resolution is 2x now, its edges not smoothed', 'the picture is 4:3 now', 'the resolution is the PlayStation\'s now'];
const SLOW_SECONDS = 5;            /* so many more than good ones */
(function () {
  let frames = 0, left = 0, at = 0, waited = 0, slow = 0, told = false;
  setInterval(function () {
    if (!started || !Module._web_frames || !Module._web_skipped) return;
    /* (a controller's button: these hands aren't on the screen) */
    if (hands === 'touch' && navigator.getGamepads &&
        navigator.getGamepads().some(function (g) { return g?.buttons.some(function (b) { return b.pressed; }); })) setHands('other');
    const f = Module._web_frames(), s = Module._web_skipped(), t = performance.now(),
          w = (Module._web_waited_ms?.() ?? 0) + (Module.netWaited ?? 0);
    const df = f - frames, ds = s - left, dt = t - at, dw = w - waited;
    frames = f; left = s; at = t; waited = w;
    if (Module.held || document.hidden || dt > 2000 || df <= 0 || MORE.includes('--fast')) { slow = 0; return; }
    const rate = loading === 'us' ? 59.94 : 50;
    /* (in a match a frame may be late because of the other player's machine: this one's work counts alone) */
    const busy = (dt - dw) / dt;
    /* (a display of 30 pictures a second, as a phone's that saves its battery, leaves some out too: with the
       processor idle, only more than that is the graphics chip not keeping up) */
    const late = netPlaying() ? busy > 0.9 : ds > (busy > 0.6 ? 0.15 : 0.3) * df || df < 0.9 * rate * dt / 1000;
    slow = Math.max(0, slow + (late ? 1 : -1));
    if (slow < SLOW_SECONDS) return;
    slow = 0;
    const step = Module._web_lighter?.() ?? 0;
    if (step) say('Too slow here for this picture: ' + LIGHTER[step]);
    else if (!told) {
      told = true;
      say('This device is too slow for the game: pictures are left out, and the sound may break up');
    }
  }, 1000);
})();
