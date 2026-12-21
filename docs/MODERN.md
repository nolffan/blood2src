# The modern build

`BLOOD2SRC_MODERN` is the project's define for everything that departs
from the retail game: bug fixes (`RETAIL_BUGS.md`), new features, and
open-source middleware in place of the proprietary libraries. It is set
only in the modern build (`make modern`, `make modern-debug`;
`build/variant.sh`, when package 3 adds them), never in the legacy build,
which stays the retail game as far as it can be rebuilt and is the only
build `make progress` scores. Every change goes behind
`#ifdef BLOOD2SRC_MODERN` with the retail code kept, unchanged, in the
`#else`. (`BLOOD2SRC_DEBUG` is the debug builds' logging and checks,
independent of it.)

This file is the inventory: what the modern build changes, what it could
change next, and what was looked at and left alone, and why. It follows
nolfsrc's modern build (`NOLFSRC_MODERN`) in its rules. Blood II's engine
is older than NOLF's (LithTech 1.0), so few of nolfsrc's changes carry
over as they are; the ideas do.

## Rules for this work

* **Reimplement, never copy.** Fan fixes and patches are a good source for
  *what* is wrong and *why*; their code is not copied here. The same goes
  for nolfsrc's fixes: the idea can carry over, but each change is made and
  checked here.
* **The original compiler.** The modern build uses the legacy build's
  toolchain (Visual C++ 5.0: `progress/COMPILERS.md`).
* **No disc check.** The modern build drops the launcher's and the game's
  disc checks.
* **Portable.** Nothing is written to the registry or to `APPDATA`:
  settings and saved games go beside the executable.

## Planned

To bring in once the game runs (each checked against Blood II's code
first; `docs/PLAN.md`, package 9):

* widescreen support with modern resolutions: menus, HUD and field of view
  at any aspect ratio, with an option to keep the cinematics at 4:3;
* borderless window fullscreen mode;
* an unlocked frame rate (above 60 fps), with limits of 60, 120, 144, 240
  and unlimited, and no effect on physics or animation, in multiplayer
  too;
* a field-of-view setting;
* up to 16x anisotropic filtering and up to 8x antialiasing (a modern
  renderer in place of `D3D.REN`'s Direct3D 6);
* raw mouse input;
* controllers through XInput, in place of DirectInput joysticks;
* open-source replacements for the proprietary libraries: Smacker
  (`SMACKW32.DLL`), Miles (`MSS32.DLL`, OpenMiles as in nolfsrc), and the
  Interactive Music Architecture runtime that `IMA.DLL` drives;
* restored multiplayer through a service such as OpenSpy, in place of the
  dead GameSpy master server;
* the launcher as `BLOOD2Launcher.exe`, and `BLOOD2.EXE` starting the game
  directly, as if "Launch Blood2" had been clicked (and a way to start The
  Nightmare Levels the same way); the launcher stays open after it starts
  the game (Steam remote play and overlay);
* 32-bit colour in place of the 16-bit defaults;
* settings (`autoexec.cfg`, the launcher's registry values) and saved
  games beside the executable, never in the registry or `APPDATA`.

## The engine's changes come from shogosrc

The engine and Monolith's libraries (`src/engine/`, `src/lithshared/`)
come from shogosrc (`docs/ENGINE.md`). Their modern changes are made one
time, in shogosrc, and come here with each synchronization. They test
`LITHTECH_MODERN` and `LITHTECH_DEBUG`; `build/variant.sh` sets these
with `BLOOD2SRC_MODERN` and `BLOOD2SRC_DEBUG`. The ids of these changes
(M-2, M-3, M-B01 and the next) are shogosrc's (its `docs/MODERN.md`), and
the comments in the shared files use them. The changes that only Blood II
has test `BLOOD2SRC_MODERN` and have ids of their own (B-1 and the next).

## Done

| Id | What | Files | From |
|---|---|---|---|
| M-2 | `LAUNCH.DLL` (`CLIENT.EXE -launch`) does not look for the disc | `src/engine/launch/launch.cpp` | shogosrc 34ca4ff |
| M-3 | `CRegMgr` keeps its values in `launcher.ini` beside the program, not in the registry. `CLIENT.EXE` makes its own directory the current directory, so `autoexec.cfg`, the saved games and the logs stay beside it (`-workingdir` can change it) | `src/lithshared/RegMgr/regmgr.cpp`, `regmgrfile.cpp`; `src/engine/client/client.cpp` | shogosrc 34ca4ff |
| M-B01 | `RangeScale` needs the six arguments that it reads (`RETAIL_BUGS.md`) | `src/engine/client/consolecommands.cpp` | shogosrc 34ca4ff |

M-3 covers every user of `CRegMgr` in the modern build: `LAUNCH.DLL`, and
the launcher (`BLOOD2.EXE`) and the autorun menu (`AUTORUN.EXE`), which
link `src/lithshared/RegMgr`. The launcher's own changes (its name, the
direct start, its disc check) and the dedicated servers' current
directory are Blood II's work and are not done yet.
