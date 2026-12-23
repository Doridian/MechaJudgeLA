# Notices

This project's own code is licensed under the GNU Affero General Public
License, version 3 or later: see [LICENSE](LICENSE).

Nothing of the game's data is in the repository: the player gives their
own disc. Nothing of Sony's is here either. This project's license does
not cover Future Cop: L.A.P.D. game data, generated retail code,
artwork, names, or trademarks.

| Component | Where it is | Terms |
| --- | --- | --- |
| TheGh0stShip's [Future-Cop-L.A.P.D-PS1](https://github.com/TheGh0stShip/Future-Cop-L.A.P.D-PS1), which this repository is a fork of: the tools, tests, configs, analysis, docs (RESEARCH, OFFLINE_DECOMP), the Makefile and the matching C it brought | throughout; its history is this repository's up to commit `738b3ad` | MIT, below |
| FutureTankSR (a port of Steel Reign), DozerEncore and Fuse64: the project's structure, rules and plans | CLAUDE.md, docs/ROADMAP.md, the disc check in the Makefile | AGPL-3.0, same author |
| FutureTankSR's port (`port/`): the CMake build, the GTE, GPU (the software and the OpenGL renderer), SPU, MDEC and XA, the Psy-Q libraries over them, the host and `exe_data.py`; its window, screenshots, keys and frame hash go back to Fuse64; the check against the emulator (`port/host/timing.c`, `digest.c`, `port/tools/port_check.c`, `game_vars.py`, `ram_compare.py`) | `port/`, adapted to this game's libraries | AGPL-3.0, same author |
| FutureTankSR's pictures between the frames, after DozerEncore's: the moves in the camera's space, the frame's primitives drawn again, the rules for what doesn't pair | `port/host/interp.c`, `port/gpu/gl_wide.c`'s tape, `port/host/pace.c` | AGPL-3.0, same author |
| FutureTankSR's page: the browser's side of the host, the page and its script (the on-screen controls among them), their build and test, and the check for the disc's data (the worklet and the check go back to Fuse64 and DozerEncore) | `port/web/`, `port/host/web.c`, `web_sound.c`, `web_lib.ts`, `audio_lib.ts`, `port/tools/web_check.mts`, `disc_free_check.py` | AGPL-3.0, same author |
| FutureTankSR's packages: the workflow, the AppImage's script and container, the snapshot, the cross-compiling files, the Info.plist and README | `.github/workflows/build.yml`, `port/tools/appimage.py`, `ci/`, `snapshot.py`, `make_icon.py`, `cross-*.cmake`, `port/res/` | AGPL-3.0, same author |
| FutureTankSR's online matches (after Fuse64's): the lockstep session, the transport (WebRTC, natively and in the page, and the matchbox client), the signaling server for tests, the page's side, and the design of the match around it | `port/net/`, `port/web/net.ts`, `port/tools/signal_server.py` | AGPL-3.0, same author |
| libdatachannel (optional: online matches, natively) with libjuice | linked from the system, or fetched by CMake and linked in (`PORT_NETPLAY=FETCH`, the packages); its C header's declarations in `port/net/web/rtc/rtc.h`; else not in the repository | MPL-2.0 |
| usrsctp, plog (libdatachannel's) | in the packages, with it; not in the repository | BSD-3-Clause, MIT |
| OpenSSL 3 (libdatachannel's) | linked from the system, or into the packages; not in the repository | Apache-2.0 |
| matchbox (the signaling server's protocol) | spoken, no code of it here | MIT / Apache-2.0 |
| SDL2 (optional: the port's window, sound and input) | linked from the system, or Emscripten's port of it in the page; in the packages, with its licence; not in the repository | zlib |
| Emscripten (the page's build: its runtime is in the page's module) | installed by the builder, not in the repository | MIT / NCSA |
| TypeScript, Playwright, @types/node (the page's compiler and test) | installed by `npm ci` into `node_modules/`, not in the repository | Apache-2.0, Apache-2.0, MIT |
| libepoxy (optional: the port's OpenGL renderer) | linked from the system; in the Linux and Windows packages, with its licence; not in the repository | MIT |
| The libraries Ubuntu's SDL2 needs (X11, Wayland, PulseAudio, ...) | in the AppImages, each with Ubuntu's `copyright` file in `usr/share/doc`; not in the repository | their own licenses |
| Mednafen 1.32.1's GPU (`make port-exceptions`: a third opinion on the renderer) | downloaded by `tools/get_gpu_oracle.sh` into `build/`, not in the repository and no part of the port | GPL-2.0-or-later |
| FutureTankSR's `gpu_oracle.c`, `gpu_oracle_mednafen.cpp`, `mednafen_shim/`, `get_av_oracles.sh` | `tools/src/`, `tools/get_gpu_oracle.sh` | AGPL-3.0, same author |
| GCC 2.7.2 / 2.8.x PSX builds (decompals/old-gcc), maspsx, GNU binutils | downloaded by `tools/bootstrap_toolchain.sh` into `.toolchain/`, not in the repository | their own licenses |
| splat and its Python dependencies | installed into `.venv/` by `make setup` | their own licenses |
| psxrecomp (optional analysis submodule) | `psxrecomp/`, when checked out | its own license, at `psxrecomp/LICENSE` |

## Future-Cop-L.A.P.D-PS1

```
MIT License

Copyright (c) 2026 Future Cop: L.A.P.D. decompilation contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```
