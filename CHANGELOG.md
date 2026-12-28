# Changelog

What the modern build changes from the retail game: _Blood II: The
Chosen_ (Europe) 2.1, with _The Nightmare Levels_ (Europe).

The legacy build is the retail game rebuilt from source, unchanged, bugs
included; none of this applies to it. [`docs/MODERN.md`](docs/MODERN.md)
keeps the inventory of the modern build. [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
describes the retail bugs.

## Unreleased

There is no release yet. The modern build (`make modern`) has its first
changes: the launchers (B-1), the dedicated servers' directory (B-2),
the engine's first step from shogosrc (M-2, M-3, M-B01), Internet play
through a master server (B-10), the fixes of
the retail bugs in the game code, the launcher and the autorun menu
(B-B01 to B-B12), the open Smacker and Miles (M-13, M-14), the music on
Windows NT and Wine (M-15), the display, frame rate and input of the
engine from shogosrc with their game parts (M-5 to M-10, M-16, M-17,
B-3 to B-6), the W, A, S, D keys (B-7, M-19), the faster 2D and
`VSync` of the engine (M-20), the HUD and menus scaled to the screen
(M-22, B-11), and the Direct3D 9 renderer with antialiasing (M-21,
M-B10, B-B13). The rest is package 9
(`docs/PLAN.md`).

The build (`make retail`) and the installers of the archives also accept
the USA discs: *Blood II* (redump 12130, or "Rev 1", 31980) and *The
Nightmare Levels* (20189), also with a European disc. They give the same
2.1 game. You do not need a patch (`docs/INSTALL.md`, "What you need";
`docs/BUILDING.md`, "The USA discs").

`make progress` also checks the data tables (`ext/tools/datatabcheck.py`):
each initialised table of the legacy build, entry by entry, against the
retail one. The first run found one difference in our code: the
constructor of `SOFTSND.DLL`'s sound manager wrote the two links of its
list in the other order. It now writes them in the retail order (no
change in play). Each other result is a limit of the tool, with its
reason in `progress/datatab-known.txt`.

The scoreboard now counts Monolith's libraries in `SOFTSND.DLL`: the
DirectSound manager (`DSndMgr`), `StdLith`'s structure banks and
`Lith`'s linked list and `dprintf` (`src/lithshared/`). Before, it
counted them as C runtime. `SOFTSND.DLL` goes from 42 of 71 identical
functions to 130 of 165. No function that was identical is lost.

`SOFTSND.DLL` now compiles with the list link (`DLink`) of the LithTech
developer pack of May 1998, in which the next link comes first. The
retail driver has this form: 13 more of its functions are identical
(143 of 165). `CLIENT.EXE` compiles `fullintersectline.cpp` with `/O1`,
as `SERVER.DLL` does: one more function is identical (1,893). There is
no change in play.

`D3D.REN` now compiles the dynamic arrays of its particle and visibility
code with the renderer form of `StdLith`'s array helpers: the helpers are
inline, and the delete helper does not test the array first. Three more
of its functions are identical (234 of 342). `d3d_matrix.cpp` now
compiles with `/Qip`. There is no change in play.

`SOFT.REN` now compiles eleven of its files with other options of the Intel
compiler, and the polygon clip and the triangle spans have the form of
the retail code. Ten more of its functions are identical (223), and they
are large: 36.8% of its code bytes are now identical (before, 22.9%).
There is no change in play.

`D3D.REN` has 54 more identical functions (288 of 342), and 74.1% of its
code bytes are now identical (before, 30.3%). The polygon clip, the
sprites, the model triangles and shadows, the world models and the world
polygons have the form of the retail code. One change shows in play: a
model that is not in a world, such as a model in a menu, now gets the
directional light and the light scale, as in retail. Before, it was too
dark.

## The modern build, compared with retail

This is what is done, and the plan ([`docs/MODERN.md`](docs/MODERN.md);
[`docs/PLAN.md`](docs/PLAN.md), package 9). An item that says "is to" is
not done yet. Each item is to be checked against Blood II's code before it
is made.

### Launcher and settings

- **`Blood2.exe` starts Blood II at once**, as if "Launch Blood2" had
  been clicked, and **`Blood2NM.exe` starts The Nightmare Levels at
  once**, as if "Launch Nightmares" had been clicked. The launcher is
  `Blood2Launcher.exe` (B-1).
- **The launchers stay open until the game stops**, so that Steam's
  overlay and Remote Play continue to work (B-1).
- **No registry and no APPDATA.** The launcher keeps its settings in
  `launcher.ini` beside it (M-3). The launchers, `CLIENT.EXE` and the
  dedicated servers make their own directory the current directory, so
  `autoexec.cfg`, the saved games and the logs stay in the game directory
  (B-1, B-2, M-3). The game directory has no `AUTORUN.EXE` (the disc's
  menu needs the retail setup's registry value).
- **No disc check.** The launcher and `CLIENT.EXE -launch` do not ask for
  a disc (B-1, M-2).
- **32-bit colour by default**, in place of the 16-bit defaults: the
  engine asks for 32 bits unless `ScreenDepth` is 16, and the launcher's
  display dialog selects a 32-bit mode (done, M-5, M-7, B-14).

### Display

- **Widescreen**, with modern resolutions: the view is wider on a wide
  screen (Hor+), the menus and the HUD are not stretched, and the splash
  and loading screens keep their shape (done, M-5, M-9, B-3).
- **A borderless window** on all of the desktop, or a window, in place
  of the full screen mode (done, M-6).
- **Field of view**: `FieldOfView`, 75 to 120 degrees (done, B-3).
- **4:3 cinematics**: `RestrictCinematicsTo4x3` puts black bars beside
  the 4:3 area of the cutscene cameras (done, B-3).
- **A Direct3D 9 renderer, `d3d9.ren`, is the default** (done, M-21,
  from shogosrc). It is the drawing code of `D3D.REN` on Direct3D 9, thus
  the world, the light maps, the fog and the HUD are the same. Under
  Proton the Steam overlay shows with it (it does not show with the
  DirectX 6 renderer). The DirectX 6 renderer is `d3d6.ren` beside it;
  the launcher lists both. The name `d3d.ren` in `autoexec.cfg` (the
  retail default) gives `d3d9.ren`. `Gamma` sets its brightness (M-26).
  The scaled HUD (B-11) has clean edges with `d3d9.ren`; `d3d6.ren`
  under Wine gives it a thin magenta outline.
- **Gamma**: `Gamma` 40 to 250, 100 for no change, on Options > MODERN
  (`d3d9.ren`; done, M-26).
- **High-DPI screens**: Windows does not scale the picture of the game
  (done, M-28; not tested on Windows).
- **Antialiasing**: `Antialiasing` 2, 4 or 8 (`d3d9.ren`; done, M-21).
- **Anisotropic filtering up to 16x** and trilinear filtering (done,
  M-8).
- **The HUD and the menus are scaled to the screen**: at each
  resolution the HUD is the same part of the height as at 480 lines, and
  the menus fill the height and stay in the middle. `HUDScale` and
  `MenuScale` (0 automatic, 1 the retail size, or a factor) are on
  Options > MODERN (done, M-22, B-11).
- **Options > MODERN**, a page for these settings, the antialiasing, the
  frame rate limit, `VSync` and the pad (done, B-4).

### Frame rate

- **Frame rates above 60**, with a limit of 60, 120, 144, 240 (the
  default) or none, in single player and multiplayer (done, M-10).
- **The game speed and the animations do not change with the frame
  rate** (done, M-10), and neither do the view springs and the head tilt
  of the player (done, B-6).
- **Faster 2D at 32 bits** (done, M-20, from shogosrc): the card blits
  the HUD, the menus and the movies from video memory, and the 2D that
  is drawn into the screen locks only its own rectangle. In the test
  container at 1280x720, `01_SubwayA` went from 50-70 to 102-147 frames
  a second, and the Chapter 1 screen from 12 to 75-106.
- **`VSync`** (0 by default): in full screen the frame rate is not held
  to the refresh rate of the display, and does not drop to half of it
  when a frame is a little too long. `VSync 1` waits for the vertical
  blank, as retail (done, M-20). Options > MODERN sets it (B-4).
- **`LITHTECH_PERFLOG=1`** (an environment variable) writes a frame-time
  log, `perf-client.log` and `perf-d3d.log` (`perf-d3d9.log` with
  `d3d9.ren`) (done, M-20, M-21).

### Input

- **Raw mouse input**, with no pointer acceleration (done, M-16).
  `OldMouseLook 1` gives the retail mouse.
- **Controllers through XInput**, in place of the DirectInput joysticks
  (done, M-17, B-5): default bindings, look with the right stick, and the
  menus with the pad.
- **W, A, S, D and the mouse** are the default keys, not the arrow keys
  (done, B-7, as shogosrc's M-19): W and S move, A and D strafe, Space
  jumps, C ducks, E opens, F detonates, Q and the mouse wheel change the
  weapon, the right mouse button is the alternative fire, and mouse look
  is on. The keys are positions (Z, Q, S, D on an AZERTY keyboard). The
  game sets this one time (`KeyLayout`); the changes that you make in
  the controls menu stay. The launcher's "restore defaults" gives this
  layout again. The retail `.cfg` files do not change.
- **High detail by default** (done, B-12): the first start uses the high
  detail level, not medium. The game sets this one time
  (`DetailLayout`); the level that you select later stays.
- **Skip the cutscenes** (done, M-23, B-13): Space, or A on a pad, skips
  a cutscene and each intro movie. Escape still stops a movie, and opens
  the menu in a cutscene. A long scene now skips faster at 60 frames a
  second (3.8 seconds in place of 7 for the longest), and the black
  screen shows "Skipping...".
- **Blood that spreads** (done, B-15): the blood of a hit is a cloud of
  drops, not one or two thin trails.
- **The mouse wheel from raw input** (done, M-19): Wine's DirectInput
  gives the position of the wheel, not its change.

### Sound, music and movies

- **The movies play with an open Smacker player on FFmpeg**
  (`smackw32.dll`), in place of RAD's Smacker. The three movies are in
  the folder `MOVIES` of the game directory, so they play without the CD
  (done, M-13).
- **The sound plays with OpenMiles** (`mss32.dll`), in place of RAD's
  Miles Sound System. The game directory has no Miles 3D providers and no
  16-bit Miles: OpenMiles has its own 3D provider, "OpenMiles Software
  3D". It ignores the Miles plugins (`MSS*.M3D`) of a retail install
  (done, M-14).
- **The music plays on Windows NT and later and under Wine and Proton**
  (done, M-15). It still uses Microsoft's Interactive Music Architecture,
  as in retail; the game directory has our `dslite.dll`, which the IMA
  runtime needs on these systems and which retail does not ship.

### Multiplayer

- **Internet play through a master server again (done, B-10).** GameSpy
  closed its master servers, and OpenSpy, which the other projects use,
  is gone too. The dedicated servers (`BLOOD2SV.EXE`, `B2NMSRV.EXE`) send
  their heartbeat to `master.333networks.com`, which knows Blood II, and
  answer its challenge. The multiplayer TCP/IP join dialog gets the list
  of Internet servers from the same master and shows the servers that
  answer, with the local network and the typed addresses. Blood II and
  The Nightmare Levels share one list. The `MasterServer` setting changes
  the master (one or more hosts, or `none`): a console variable of the
  game (`autoexec.cfg`), and of the servers (their configuration file,
  or `-MasterServer <hosts>` on their command line). A join through the
  dialog is tested in the two games, on a private network with a local
  master server (`build/jointest.sh`). Games that a player
  hosts from the game are not listed (as in retail).
- **Two GameSpy bugs of the dedicated servers are fixed**: a long
  "secure" challenge from the network overflowed the server's stack, and
  the frag limit went to GameSpy as a second time limit.

### Bug fixes

[`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md) lists 37 bugs. These are
fixed in the modern build:

- **A bad network message does not stop a server or a game** (M-B35 to
  M-B40, M-B91, from shogosrc). In retail, one message of a client makes
  the server hang (`build/nettest.sh`).
- **67 fixes in the engine, the renderers, the sound and the music**
  (M-B22 to M-B92, from shogosrc; `docs/MODERN.md` lists them). Some of
  them: many or long command-line arguments do not stop the game, a
  key binding with a '%' does not damage `autoexec.cfg`, bad sprite and
  PCX files do not crash the game, saved games give the model animations
  their time again, and sounds pan to the correct side when a camera is
  the listener.
- **The game does not crash or hang when the music stops**, also on quit
  (M-B92).
- **A 4K screen mode does not stop the game when it loads a world**
  (M-B09): the engine's warp tables had space for 1000 lines each, and
  a warp of more than 2000 lines wrote past the stack.
- **The menus free the surfaces of their fading items** (B-B01).
- **`LeakFile` with no file name shows its usage** (B-B02).
- **The "only goal scores" multiplayer setting is saved**, and does not
  replace the "only flag scores" setting (B-B03).
- **The Chosen knife cheat gives the knife in Blood II** (B-B04).
- **The launcher does not start the game when the DETAIL dialog fails**
  (B-B05).
- **No stack overflows in the launcher** from long custom rez lists
  (B-B06), long `autoexec.cfg` values (B-B07), or a long command line or
  game path (B-B10); and none in the dedicated servers from a long
  command line (B-B10).
- **The launcher and the autorun menu close their process snapshots**
  (B-B08, B-B09).
- **`RangeScale` needs the six arguments that it reads** (M-B01, from
  shogosrc).
- **The game does not stop responding at the start when the first
  joystick is not "Joystick 1"** (B-B12), and a menu function no longer
  calls itself (B-B11).
- **The game speed and the animations at high frame rates** (M-10), **the
  silent music on Windows NT and Wine** (M-15) and **the software
  renderer's window position** (M-B07), from shogosrc.
- **The view springs and the head tilt at high frame rates** (B-6).
- **No stack overflows in the light-map code of the renderer** from a
  world polygon with many vertices (M-B10, from shogosrc, also in the
  Blood II light-map files): the renderer skips a polygon of more than
  64 vertices, and its clippers have room for one. The retail levels do
  not have such polygons; a level from an editor can.
- **No console line for each polygon of a pan texture surface**
  (the cloud shadows of the sky; B-B13).
- **The two GameSpy bugs of the dedicated servers** (B-10): a long
  "secure" challenge no longer overflows the stack, and the frag limit
  is `fraglimit`.
- **`CLIENT.EXE -launch` starts the 2.1 game with Blood II's settings.**
  In retail, it started the game code of the 2.0 patch, read the launcher
  settings of Shogo, had a wrong name for "Disable Fog", and ignored all
  the launcher's options (B-B14 to B-B16, B-B20).
- **The warp gate effect fades out in its ramp-down time** (B-B17), and
  its sprite no longer writes lines in the console on each frame (B-B18).
- **The software renderer does not stop when it has no memory for a
  surface** (B-B19).
- **The registry manager gives the correct result of a delete** (M-3).

One bug stays as in retail, on purpose: the narrow view of the Seeing Eye
and of the orbs.
