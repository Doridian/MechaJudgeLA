MechaJudgeLA
============

MechaJudgeLA is a port of Future Cop: L.A.P.D. (Electronic Arts,
PlayStation, 1998), built from the game's decompilation:
https://github.com/Doridian/MechaJudgeLA

Nothing of the disc is in this package. You need your own copy, as an image:
Redump's .zip as it is, or its .cue and .bin together. All three releases
play:

  American  SLUS-00739
  European  SLES-01449 (English and French)
  German    SLES-01482

Starting it
-----------

Start mechajudgela (mechajudgela.exe on Windows, the app on macOS, the
AppImage on Linux). The first time, it asks for the disc (or opens a window
to drop it on, where there is no file dialog), and remembers it for the next.
Keep the files of the package together: mechajudgela is the American
release's program, mechajudgela-eu and mechajudgela-de are the other two's,
and it starts the one your disc needs.

From a terminal, or to play another disc:

  mechajudgela "Future Cop - L.A.P.D. (USA).zip"
  mechajudgela --original      (the game as it was: without this, every
                                enhancement is on)
  mechajudgela --help

Controls
--------

  the mouse          turn and aim
  W A S D            walk, and step to the sides
  Space              jump (the hovercraft: brake)
  C, left Ctrl       crouch
  left Shift         walk slowly
  left button, 1     gun
  right button, 2    heavy weapon
  middle button, 3   special weapon
  E                  action: use a recharge station, a control
  Q, Tab, the wheel  next target
  F                  change between walker and hovercraft
  V, M               camera, map
  P, Escape          pause
  F11                full screen

The menus take the mouse too, or the arrows, Enter and Escape. The game's own
screen "Controller Options" shows the keys as they are set now.

  mechajudgela --key JUMP=E          (another key; --list-keys has them all)
  mechajudgela --mouse-speed 150     (in per cent; --invert-mouse)
  mechajudgela --controls pad        (the keyboard as the PlayStation's
                                      controller)

Game controllers work too: the game takes whichever was used last.

Online matches
--------------

Two players, each with a disc of the same release and the same version of
MechaJudgeLA. The host is told a code, and the other player joins with it:

  mechajudgela --netplay host
  mechajudgela --netplay join --net-code CODE

A server, netplay.doridian.net, introduces the two; the match itself goes
directly between them, so each learns the other's address (--net-server
names another server).

The host chooses in the menus. Either player's pause stops both.

Files
-----

The memory card (card1.mcd, which emulators read too), the options
(settings.txt) and a zip's disc unpacked are in

  Windows  %APPDATA%\MechaJudgeLA, %LOCALAPPDATA%\MechaJudgeLA (the disc)
  macOS    ~/Library/Application Support/MechaJudgeLA, ~/Library/Caches/MechaJudgeLA
  Linux    ~/.local/share, ~/.config and ~/.cache, each in mechajudgela

macOS: the app is signed ad hoc, not notarized. If it is refused the first
time, allow it in System Settings, Privacy & Security.

Licences
--------

MechaJudgeLA is free software under the GNU Affero General Public License,
version 3 or later (LICENSE). NOTICES.md says what it is adapted from, and
the libraries it links (SDL2, libepoxy, libdatachannel, OpenSSL); their
licences are beside it.
Future Cop: L.A.P.D. is Electronic Arts'. This project isn't connected with
them.
