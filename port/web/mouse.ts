// The page's script (port/web/page.ts): the mouse for the game alone while a
// mission is played (Pointer Lock), given back in menus.  The program says
// when (port/host/input.c); the browser may refuse until the player clicks or
// presses a key, and lets it go when they press Escape, a key the page
// then never hears of: the program is told, and opens the game's menu.

(function () {
  let wanted = false;
  let hinted = false;
  const canvas = Module.canvas;
  const locked = function () { return document.pointerLockElement === canvas; };
  const said = $('said');
  function hint(on: boolean): void {
    if (on === hinted) return;
    hinted = on;
    said.hidden = !on;
    said.textContent = on ? 'Click the picture for the mouse' : '';
  }
  /* (older browsers return nothing in place of a Promise, and know no options) */
  function lock(options?: PointerLockOptions): Promise<unknown> {
    const asked: unknown = canvas.requestPointerLock(options);
    return Promise.resolve(asked);
  }
  function ask(): void {
    if (typeof canvas.requestPointerLock !== 'function') return;
    /* the mouse's own movement, without the system's acceleration, where there is that */
    lock({ unadjustedMovement: true }).catch(function (e: unknown) {
      if (e instanceof DOMException && e.name === 'NotSupportedError') return lock();
      throw e;
    }).catch(function () { hint(wanted && !locked()); });
  }
  Module.captureMouse = function (on) {
    if (on === wanted) return;
    wanted = on;
    if (on) ask();
    else {
      hint(false);
      if (locked()) document.exitPointerLock();
    }
  };
  Module.captureAgain = function () {
    if (!wanted || locked()) return false;
    ask();
    return true;
  };
  addEventListener('keydown', function (e) {
    if (e.target === canvas && e.code !== 'Escape' && !e.repeat) Module.captureAgain?.();
  }, true);
  document.addEventListener('pointerlockerror', function () { hint(wanted && !locked()); });
  document.addEventListener('pointerlockchange', function () {
    hint(false);
    if (locked()) {
      if (!wanted) document.exitPointerLock();             /* (the menu came meanwhile) */
    } else if (wanted) {
      wanted = false;
      Module._web_mouse_lost?.(document.hasFocus() && !document.hidden ? 1 : 0);
    }
  });
  document.addEventListener('mousemove', function (e) {
    if (locked()) Module._web_mouse_moved?.(e.movementX, e.movementY);
  });
})();
