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

* (done: M-5, M-9, B-3) widescreen support with modern resolutions:
  menus, HUD and field of view at any aspect ratio, with an option to keep
  the cinematics at 4:3 (B-3);
* (done: M-6) borderless window fullscreen mode;
* (done: M-10, B-6) an unlocked frame rate (above 60 fps), with limits of
  60, 120, 144, 240 and unlimited, and no effect on physics or animation,
  in multiplayer too;
* (done: B-3) a field-of-view setting;
* (done: M-8, M-21) up to 16x anisotropic filtering, and up to 8x
  antialiasing with the Direct3D 9 renderer `d3d9.ren` (M-21);
* (done: M-26) a gamma control in `d3d9.ren`;
* (done: M-16) raw mouse input;
* (done: M-17, B-5) controllers through XInput, in place of DirectInput
  joysticks;
* (done: B-7) W, A, S, D and the mouse as the default keys;
* (done: M-13, M-14) open-source libraries in place of RAD's Smacker and
  Miles;
* (done: M-15) the music on Windows NT and later and under Wine and
  Proton;
* restored multiplayer in place of the dead GameSpy master server (done:
  B-10, through 333networks);
* (done: B-1) the launcher as `Blood2Launcher.exe`, and `Blood2.exe` and
  `Blood2NM.exe` starting the games directly;
* (done: M-5, M-7, B-14) 32-bit colour in place of the 16-bit defaults:
  the engine asks for 32 bits when `ScreenDepth` is not 16, `D3D.REN`
  lists the 32-bit modes first, and the launcher's display dialog selects
  a 32-bit mode;
* (done: M-3, B-1, B-2) settings (`autoexec.cfg`, the launcher's
  registry values) and saved games beside the executable, never in the
  registry or `APPDATA`.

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
| M-26 | `Gamma` in `d3d9.ren`, with a line on Options > MODERN (below) | `src/engine/d3d9/d9_device.cpp`, `d9.h`, `ddemu.cpp`; `src/modern/cshell/b4_menumodern.h` | shogosrc 184dcf4; Blood II's options page |
| M-28 | `CLIENT.EXE`, `Blood2.exe` and `Blood2NM.exe` are aware of the DPI (below) | `src/engine/inc/m28_dpi.h`; `src/engine/client/client.cpp`; `src/engine/d3d/d3d_modern.cpp`; `src/modern/launcher/b1_entry.cpp` | shogosrc 184dcf4; Blood II's launchers |
| M-B22..M-B92 | 67 fixes of retail bugs in the engine (their own table, below) | `src/engine/`, `src/lithshared/`, `src/engine-blood2/` | shogosrc 184dcf4 |
| M-B01 | `RangeScale` needs the six arguments that it reads (`RETAIL_BUGS.md`) | `src/engine/client/consolecommands.cpp` | shogosrc 34ca4ff |
| M-13 | The movies play with our `smackw32.dll`, a Smacker player on FFmpeg, in place of RAD's Smacker. The three movies are in the folder `MOVIES` of the game directory | `src/modern/smackw32/`, `build/ext.sh`, `build/all.sh`, `build/movies.py`, `build/retail.py`, `build/discs.py`, `ext/ffmpeg` | shogosrc e697450 |
| M-14 | The sound plays with OpenMiles (`mss32.dll`, the Miles 5.0f export table) in place of RAD's Miles 5.0f. No Miles 3D provider (`.M3D`) and no 16-bit Miles in the game directory | `ext/openmiles`, `build/ext.sh`, `build/all.sh`, `build/retail.py` | shogosrc e697450 |
| M-5 | Modern display modes, 32 bits first: `D3D.REN` lists the 32-bit modes of each card (and a 16-bit mode only where there is no 32-bit mode of that size), from 640x480 up, sorted. The engine asks for the bit depth of `ScreenDepth` (32 if it is not 16) | `src/engine/d3d/d3d_modern.cpp`, `common_init.cpp`; `src/engine/client/clientmgr.cpp`, `render.cpp` | shogosrc 5247ac3 |
| M-6 | Window modes: full screen, a window (in the middle of the desktop) and a borderless window on all of the desktop (`windowed 1` and `WindowMode 2`); the picture keeps its shape in a window of a different size | `src/engine/d3d/d3d_modern.cpp`, `common_init.cpp`, `d3d_surface.cpp` | shogosrc 5247ac3 |
| M-7 | 32-bit colour in `D3D.REN`: a 32-bit back buffer; the engine's 2D surfaces stay 5-6-5 and the renderer changes them to 32 bits | `src/engine/d3d/d3d_modern.cpp`, `d3d_state.h`, `d3d_surface.cpp`, `common_init.cpp`, `d3d_init.cpp` | shogosrc 5247ac3 |
| M-8 | Texture filters: `Anisotropic` 0, 2, 4, 8 or 16 and `Trilinear` 0 or 1 | `src/engine/d3d/d3d_modern.cpp`, `d3d_init.cpp`, `d3d_optimizedsurface.cpp` | shogosrc 5247ac3 |
| M-9 | Widescreen in the engine: `HorPlus` makes the view wider on a wide screen, not cut at the top and bottom (B-3 sets it) | `src/engine/client/m9_horplus.h`, `clientmgr.cpp`, `clientde_impl.cpp`; `src/engine/d3d/d3d_modern.cpp` | shogosrc 5247ac3 |
| M-10 | Unlocked frame rate: `FramerateLimit` (60, 120, 144, 240 by default, or 0 for no limit), a precise frame limiter, and no change of the game speed or the animations at any frame rate, multiplayer included (`RETAIL_BUGS.md`). B-6 is the client shell's part | `src/engine/client/clientmgr.cpp`, `c_util.cpp`; `src/engine/shared/servermgr.cpp`, `s_object.cpp`, `timemgr.cpp`, `engine_vars.cpp`; `src/engine/inc/engine_vars.h`, `lt_frametime.h` | shogosrc 5247ac3 |
| M-15 | The music plays on Windows NT and later and under Wine and Proton: the game directory has our `dslite.dll`, which forwards `DirectSoundCreate` to `dsound.dll`. The IMA runtime loads it on an NT system, where retail has no such file and the music is silent (`RETAIL_BUGS.md`) | `src/modern/dslite/`, `build/ext.sh`, `build/retail.py`; `build/playtest.sh` (`PLAYTEST_AUDIO`) | shogosrc 5247ac3 |
| M-16 | Raw mouse input: the engine reads the mouse's motion from `WM_INPUT`, not from DirectInput. `OldMouseLook 1` gives the retail mouse | `src/engine/client/input.cpp`, `m16_rawmouse.h` | shogosrc 5247ac3 |
| M-17 | Controllers through XInput: the engine gives an XInput pad as the device `##gamepad`, in place of the DirectInput joysticks; `LITHTECH_PADTEST` gives a test pad from a file. B-5 is the game's part | `src/engine/client/input.cpp`, `m17_gamepad.h`, `m17_padread.h` | shogosrc 5247ac3 |
| M-19 | The engine's part of shogosrc's M-19: with raw input (M-16), the mouse wheel also comes from raw input, after its first step. Wine's DirectInput gives the position of the wheel, not its change. `OldMouseLook 1` gives the retail wheel. B-7 is the game's part | `src/engine/client/input.cpp`, `m16_rawmouse.h` | shogosrc de33869 |
| M-20 | Frame rate: the 32-bit 2D of `D3D.REN` (M-7) uses video memory, a 2D function locks only the part of the screen that it draws to, and `VSync` (0 by default) lets the full screen flip at once. The frame-time log (`LITHTECH_PERFLOG`). Below | `src/engine/d3d/d3d_modern.cpp`, `d3d_modern.h`, `d3d_surface.cpp`, `common_init.cpp`; `src/engine/client/m20_screenlock.h`, `clientde_impl.cpp`, `text_mgr.cpp`, `interface_helpers.cpp`, `clientmgr.cpp`; `src/engine/inc/m20_perf.h` | shogosrc 9866e44 |
| M-21 | `d3d9.ren`, a Direct3D 9 renderer, is the default. It is the drawing code of `D3D.REN` on Direct3D 9: the same source (shogosrc's d3d files and Blood II's light-map files), compiled again with `LITHTECH_D3D9`, over our own DirectDraw 6 and Direct3D 6 objects. Multisample antialiasing (`Antialiasing` 0, 2, 4, 8; Options > MODERN), the present through the Direct3D 9 swap chain (the Steam overlay under Proton), `VSync`, and M-5..M-9, M-20. `D3D.REN` ships as `d3d6.ren`; the engine and the launcher read the name `d3d.ren` as `d3d9.ren`. Below | `src/engine/d3d9/`; `src/engine/d3d/d3d_state.h`, `gdenum.cpp`, `d3d_modern.cpp`; `src/engine/client/render.cpp`; `src/Blood2/Launcher/dlgdisplay.cpp`; `src/modern/cshell/b4_menumodern.h`; `build/build.mk`, `build/mkd3d9.py`, `build/all.sh`, `build/test-renderers.sh`, `build/playtest.sh`, `Makefile` | shogosrc 26a94ca; Blood II's build, launcher and options page |
| M-22 | The HUD and the menus scaled to the screen: the game draws them on a smaller "space" that the engine scales up onto the screen. The code is in a header that the game's client shell compiles; no file of the engine changes. B-11 is the game's part | `src/engine/client/m22_uiscale.h` | shogosrc 0c280c0 |
| M-23 | The engine part of the cutscene skip: the client shell sets the variable `FastForward` in a frame, and the local server runs that number of extra ticks of 0.03 s in the next frame (50 at most). In Blood II the limit is 50 ms of real time in each frame, and the server shell can stop the ticks (-1). B-13 is the game's part | `src/engine/client/clientshell.cpp`; `src/engine/inc/engine_vars.h`, `servermgr.h`; `src/engine/shared/engine_vars.cpp`, `servermgr.cpp` | shogosrc bfde7b5 |
| M-B07 | `SOFT.REN`: the top of the window uses the heights of the desktop and the mode, not the widths (`RETAIL_BUGS.md`) | `src/engine/soft/common_init.cpp` | shogosrc dc14518 |
| M-B09 | The warp tables have 12 bytes for each line (8192 lines, outside the stack), and a warp is clipped to them: a 4K mode does not stop the game when it loads a world (`RETAIL_BUGS.md`) | `src/engine/client/clientde_impl.cpp` | blood2src (bc6aad2); now shogosrc 9866e44, in shogosrc's form |
| M-B10 | The light-map code of `d3d6.ren` and `d3d9.ren` skips a polygon of more than 64 vertices, and the clippers' arrays have room for one: retail does not test the vertex count against `inside[50]`, `verts[64]`, `verts[80]`, `clipBuffer[512]` and the clip scratch buffer of the frame (`g_pClipScratch`, 300 vertices; shogosrc 3b54651) (`RETAIL_BUGS.md`, three entries) | shogosrc's `src/engine/d3d/common_draw.h`, `drawlightmaps.cpp`, `drawmodel_tri.cpp`, `d3d_draw.cpp` (`lmclip.cpp`, `lmworld.cpp`: not in Blood II's build); Blood II's `src/engine-blood2/d3d/b2_lmclip.h`, `b2_lmvclip.h`, `lmsurfaces.cpp`, `lmworld.cpp`, `drawlightmaps_new.cpp`, `drawpanlmpoly_new.cpp` (all `LITHTECH_MODERN`, shogosrc's macros) | shogosrc 26a94ca; the Blood II files the same way |
| B-1 | The launchers. `Blood2.exe` starts Blood II directly, as if "Launch Blood2" had been clicked, and `Blood2NM.exe` starts The Nightmare Levels directly, as if "Launch Nightmares" had been clicked. `Blood2Launcher.exe` is the launcher. The three wait for the game that they start, and do not stop before it (Steam's overlay, Remote Play). No disc check. The current directory is the directory of the program. The game directory has no `AUTORUN.EXE` | `src/modern/launcher/` (`b1_entry.cpp`, `b1_launch.h`); `src/Blood2/Launcher/launcher.cpp`; `build/build.mk`, `build/all.sh`, `build/playtest.sh` | Blood II |
| B-2 | The dedicated servers (`BLOOD2SV.EXE`, `B2NMSRV.EXE`) make their own directory the current directory | `src/Blood2/Blood2Serv/CoolServ.cpp` | Blood II |
| B-3 | Widescreen in the game, the field of view and 4:3 cinematics (shogosrc's M-9, M-11 and M-12 for Blood II): `HorPlus 1`; `FieldOfView` (75..120, 90 is retail); the splash and loading screens keep their shape; `RestrictCinematicsTo4x3` (below) | `src/modern/cshell/b3_widescreen.h`; `src/Blood2/ClientShellDLL/BloodClientShell.cpp`, `Splash.cpp` | Blood II |
| B-4 | The options page Options > MODERN: window mode, field of view, cinematics, the two texture filters, the antialiasing (M-21), the frame rate limit, `VSync` (M-20), the HUD scale and the menu scale (B-11), and the pad's look speed and direction | `src/modern/cshell/b4_menumodern.h`; `MainMenus.cpp`, `.h`, `MenuOptions.cpp` | Blood II |
| B-5 | The pad in the game: default bindings, look with the right stick, the menus and the message boxes with the pad | `src/modern/cshell/b5_pad.h`; `BloodClientShell.cpp`, `MainMenus.h`, `WinUtil.cpp`; `src/Blood2/Misc/LTGUIMessageBox.h` | Blood II |
| B-6 | The view springs and the head tilt do not change with the frame rate (`RETAIL_BUGS.md`) | `src/modern/cshell/b6_frametime.h`; `BloodClientShell.cpp`, `.h` | Blood II |
| B-7 | The default keys are W, A, S, D, and the mouse buttons and wheel, not the retail arrow keys: one time (`KeyLayout`), the game replaces the keyboard bindings and binds the mouse (below). shogosrc's M-19 for Blood II | `src/modern/cshell/b7_keys.h`; `BloodClientShell.cpp`, `WinUtil.cpp`, `MenuControls.cpp`; `build/playtest.sh`, `build/playtest-keys.txt`, `build/playtest-keys2.txt` | Blood II |
| B-10 | Internet play through a master server (333networks): the dedicated servers' heartbeat and the client's server list (below) | `src/modern/gamespy/`; `src/Blood2/Blood2Serv/`, `src/Blood2/ClientShellDLL/NetStart.cpp` | Blood II |
| B-11 | The HUD and the menus scaled to the screen (shogosrc's M-22 for Blood II): `HUDScale` and `MenuScale`, 0 (automatic, the height of the screen / 480) by default, 1 is the retail size (below) | `src/modern/cshell/b11_uiscale.h`; `BloodClientShell.cpp`, `MainMenus.cpp`, `NewStatusBar.cpp`, `CommLink.cpp`, `FragInfo.cpp`, `NetStart.cpp`; `src/modern/cshell/b4_menumodern.h` | Blood II |
| B-12 | The first start uses the high detail level, not medium: one time (`DetailLayout`), the game sets `GlobalDetail 2` (below). shogosrc's M-24 for Blood II | `src/modern/cshell/b12_detail.h`; `BloodClientShell.cpp`; `src/Blood2/Launcher/launcher.cpp` | Blood II |
| B-13 | Space (or A on a pad) skips a cutscene and each intro movie. The scene is not cut: the local server runs it fast until its last camera goes off, while the last picture stays on the screen, thus all its events occur. Single player only (below). shogosrc's M-23 for Blood II | `BloodClientShell.cpp`, `.h`, `CommLink.cpp`, `.h`; `src/modern/cshell/b5_pad.h`; `src/modern/object/b13_skip.h`; `src/Blood2/ObjectDLL/` (`BloodServerShell.cpp`, `CinematicTrigger.cpp`, `.h`, `ExitTrigger.cpp`, `ObjectUtilities.cpp`, `Anim_Sound.cpp`, `SoundFX.cpp`); `src/Blood2/Shared/SharedDefs.h`; `build/playtest-cutscene.txt` | Blood II |
| B-14 | 32-bit colour in the launcher's display dialog: the default mode of each card is the 32-bit mode of the retail size (640x480 on a hardware card), or the 16-bit mode if the card has no 32-bit mode of that size. If `autoexec.cfg` has a 16-bit mode that the renderer does not list, the dialog selects the 32-bit mode of the same size. shogosrc's M-4 for Blood II | `src/Blood2/Launcher/dlgdisplay.cpp` | Blood II |
| B-15 | The blood particles spread: each spurt has 4 emitters with different velocities, not 1, and the drops start farther from the path and drift to the sides. In retail each spurt is one thin trail. The number of drops does not increase with the frame rate. The number of impact sounds and splats is the retail one | `src/modern/cshell/b15_blood.h`; `WeaponFX.cpp`, `gibfx.cpp`, `SFXMgr.cpp`, `ParticleExplosionFX.cpp` | Blood II |

M-3 covers every user of `CRegMgr` in the modern build: `LAUNCH.DLL`, the
launchers (B-1) and `AUTORUN.EXE`, which link `src/lithshared/RegMgr`.

### B-1: the launchers

shogosrc (`ShogoLauncher.exe`, `Shogo.exe`; its M-1), nolfsrc
(`NOLFLauncher.exe`, `NOLF.exe`) and avp2src (`AVP2Launcher.exe`,
`AVP2.exe`, and `PrimalHuntLauncher.exe`, `PrimalHunt.exe` for its
expansion) did the same. The launcher is an MFC program with its own
`WinMain`. In the modern build that body is
`ModernLauncherMain(..., nDirect)`, and `src/modern/launcher/b1_entry.cpp`,
compiled three times (`B1_DIRECT` 0, 1 and 2), gives the `WinMain` of each
program (`build/build.mk`):

| Program | `B1_DIRECT` | What it does |
|---|---|---|
| `Blood2.exe` | 1 | starts Blood II at once, as if "Launch Blood2" had been clicked. It is the project's own output (`BLOOD2.EXE`), copied as `Blood2.exe` |
| `Blood2NM.exe` | 2 | starts The Nightmare Levels at once, as if "Launch Nightmares" had been clicked |
| `Blood2Launcher.exe` | 0 | the launcher, with the retail dialogs and the "Nightmares" check box |

Blood II and The Nightmare Levels are two games in one directory. The
retail launcher chooses between them with its "Nightmares" check box (the
value `UseAddOn`, now in `launcher.ini`), or with `-GOADDON` and `-GOREG`
on its command line. avp2src gives its expansion a program of its own
(`PrimalHunt.exe`). We do the same: `Blood2NM.exe` starts The Nightmare
Levels, and a shortcut or a Steam entry can start it with no arguments.
`Blood2.exe` and `Blood2NM.exe` do not change the `UseAddOn` value that
the launcher keeps. `-GOADDON` and `-GOREG` still choose the game, as in
retail.

* The direct start goes to the retail "Launch" case at once (as the
  retail `-GOGAME` argument does). It does not show the DETAIL dialog of
  the first run: the settings of `autoexec.cfg` stay. If the start fails,
  it shows the error and stops; it does not open the launcher. Its exit
  code is the game's.
* The three programs start `CLIENT.EXE` by its full path beside them,
  from a clean `STARTUPINFO`. Then they wait for the game, and handle
  their messages meanwhile. Steam's overlay and Remote Play think that
  the game stopped when the program that Steam started stops. The
  launcher's sound stops when the game starts (in retail, the launcher
  stopped).
* No disc check: the "Launch" case does not call `CheckCd` or
  `CheckAddOnCd` (as shogosrc's M-2). The launcher still looks for a
  drive with the disc (`FindCdRom`) for the Install button (the retail
  setup on the disc) and the Previews button (the movies on the disc).
  These look for files only, and are not needed to play.
* The current directory is the directory of the program, also when a
  shortcut or Steam starts it from another directory: `launcher.ini`,
  the archives and `autoexec.cfg` are there.
* The test of "already running" uses the name of the program, as in
  retail, which reads its own name.
* Arguments given to the programs go to the end of the engine's command
  line, as in retail. `make test` uses this (`build/playtest.sh`).

What uses the registry or the user's folders, and what the modern build
does:

| Where | Retail | Modern |
|---|---|---|
| The launcher | `CRegMgr` (`src/lithshared/RegMgr`), `HKLM\Software\Monolith Productions\Blood2\1.0`: the options, the sound provider, `UseAddOn`, the custom rez files, the saved commands, the CD-ROM drive | `CRegMgr` keeps them in `launcher.ini` beside the program (M-3) |
| The launcher, other calls | none: no `RegOpenKey`, no `SHGetFolderPath`, no uninstall record (Blood II's launcher has no Uninstall button and no `CRegMgr32`) | -- |
| `AUTORUN.EXE` (the disc's menu) | `CRegMgr`: it reads `WorkingDirectory`, which the retail setup writes, to find the game, else it runs `SETUP.EXE` | not in the game directory: the modern build has no setup and writes no registry value, so the menu cannot find the game (it is compiled, with B-B09) |
| `BLOOD2SV.EXE`, `B2NMSRV.EXE` | no registry (MFC's library code only); the `.cfg` file relative to the current directory | B-2: the current directory is the server's own directory |
| The game DLLs, the engine | no registry; `autoexec.cfg`, `Save/` relative to the current directory | `CLIENT.EXE` makes its own directory the current directory (M-3) |

### Retail-bug fixes (B-B01..)

| Id | Bug (`RETAIL_BUGS.md`) | Files |
|---|---|---|
| B-B01 | A fade item control ignores its "own surfaces" flag | `src/LTGUIMgr/LTGUIFadeItemCtrl.cpp` (both games: each build compiles `LTGUIMgr.lib` from our source) |
| B-B02 | The LeakFile console command never shows its usage | `src/Blood2/ClientShellDLL/BloodClientShell.cpp` |
| B-B03 | The "only goal scores" multiplayer setting is not saved | `src/Blood2/ClientShellDLL/NetStart.cpp` |
| B-B04 | The Chosen knife cheat does nothing in Blood II | `src/Blood2/Shared/SharedDefs.h` (`CHEAT_LASTWEAPON`: the client and the server) |
| B-B05 | The launcher starts the game when the user cancels the detail dialog | `src/Blood2/Launcher/launcher.cpp` |
| B-B06 | Long custom rez lists overflow the launcher's stack | `src/Blood2/Launcher/dlgcustom.cpp` |
| B-B07 | A long value in autoexec.cfg overflows the launcher's stack | `src/Blood2/Launcher/dlgdisplay.cpp`, `launcher.cpp`; `src/modern/launcher/bb07_cfgvalue.h` |
| B-B08 | The launcher does not close a process snapshot | `src/Blood2/Launcher/Utils.cpp` |
| B-B09 | The autorun menu does not close its process snapshot | `src/AutoRun/Utils.cpp` |
| B-B10 | A long command line overflows the launcher's and the server's stack | `src/Blood2/Launcher/launcher.cpp`, `src/Blood2/Blood2Serv/CoolServ.cpp` |
| B-B11 | A menu function that takes a text calls itself | `src/Blood2/ClientShellDLL/MenuBase.h` |
| B-B12 | The joystick menu does not stop when the first joystick is not "Joystick 1" | `src/Blood2/ClientShellDLL/MenuJoystickAxis.cpp` |
| B-B13 | The renderer writes a console line for each polygon of a pan texture surface (`d3d6.ren` and `d3d9.ren`; Shogo does not have this line) | `src/engine-blood2/d3d/drawpanlmpoly_new.cpp` |
| B-B14 | "Disable Fog" in the launcher settings does not get to the engine (`CLIENT.EXE -launch`) | `src/engine/launch/launch.cpp` |
| B-B15 | Blood II's LAUNCH.DLL reads Shogo's settings | `src/engine/launch/launch.cpp` |
| B-B16 | CLIENT.EXE -launch starts the game without the 2.1 patch | `src/engine/launch/launch.cpp` |
| B-B17 | The warp gate effect uses the ramp-up time when it ramps down | `src/Blood2/ClientShellDLL/WarpGateFX.cpp` |
| B-B18 | The warp gate sprite writes console lines on each frame of its fades | `src/Blood2/ClientShellDLL/WarpGateFX.cpp` |
| B-B19 | The software renderer does not test for a surface that it cannot allocate | `src/engine/soft/tagnodes.cpp` |
| B-B20 | CLIENT.EXE -launch ignores the options that LAUNCH.DLL gives | `src/engine/client/client.cpp` |
| B-B21 | A sound message stays in memory when a client is not in the world | `src/engine/shared/s_net.cpp`, `servermgr.cpp` |

B-B14 to B-B16, B-B19 and B-B20 are in files of the shared engine, thus
they test `LITHTECH_MODERN`. B-B14 to B-B16 are in Blood II's form of the
functions (`BLOOD2`). shogosrc has B-B14 and B-B19 also (as M-B22 and
M-B68, 184dcf4); it does not have the others.

### Retail-bug fixes of the engine, from shogosrc (M-B22..M-B92)

shogosrc found these bugs in the engine, in Monolith's libraries and in
the music DLLs. Its `docs/RETAIL_BUGS.md` describes each bug. They came
here with shogosrc 184dcf4 (`a1b63c1..184dcf4`). All of them test
`LITHTECH_MODERN`, thus the legacy build does not change. M-B20 and M-B21
are fixes of Shogo's launcher. Blood II's launcher has the same fixes
with ids of its own: B-B06, B-B07, B-B10 and B-B08.

| Id | What | Files |
|---|---|---|
| M-B22 | `Launch.dll` gives `+DisableFog`, not `+DisableFox`, and terminates each argument (the first part is also our B-B14) | `src/engine/launch/launch.cpp` |
| M-B23 | More than 150 arguments, or a long `+name value` pair, do not write past the stack buffers of `Client.exe` | `src/engine/client/client.cpp`, `clientmgr.cpp` |
| M-B24 | The client compares the correct list of commands before it sends an update | `src/engine/client/c_net.cpp` |
| M-B25 | Client: NULL tests of the shared texture and of the font memory, no disconnect bit in `OnEvent`, a name on all paths of `cfm_GetFileIdentifier`, the file ID information goes back to its struct bank, a font that fails releases its GDI object | `src/engine/client/c_util.cpp`, `client_filemgr.cpp`, `clientshell.cpp`, `text_mgr.cpp` |
| M-B26 | ClientDE: a zero offset from `UpdateMovement` without physics, `GetObjectColor` in 0..1, NULL and clip tests, correct names in the error messages | `src/engine/client/clientde_impl.cpp` |
| M-B27 | Smacker: a bad `smackw32.dll` is not freed twice, a video that does not open frees the library, a video larger than the screen has the correct offset | `src/engine/client/de_smacker.cpp` |
| M-B28 | Demo playback: a failed read does not release the stream twice | `src/engine/client/demomgr.cpp` |
| M-B29 | A sprite with a frame rate of 0, a short sprite file, or an impossible number of frames does not stop the game | `src/engine/client/sprite.cpp`, `setupobject.cpp` |
| M-B30 | Input: NULL tests, and no leak of DirectInput interfaces, bindings and object lists | `src/engine/client/input.cpp` |
| M-B31 | An input axis does not jump at a high frame rate: the time that the code divides by is always 1 ms or more | `src/engine/client/input.cpp` |
| M-B32 | A bad PCX file does not write past its bitmap | `src/engine/client/load_pcx.cpp` |
| M-B33 | The palette count decreases when a palette goes | `src/engine/shared/parse_world_info.cpp` |
| M-B34 | A long key binding, or a '%' in one, does not crash the game or damage `autoexec.cfg` when the game saves it | `src/engine/client/input.cpp` |
| M-B35 | A short or damaged network packet gives zeros and stops at its end: `ReadType`, `ReadRaw`, the strings and the messages in a message. Retail gives random values, and a loop that reads up to the end can run without end: one message of a client stops the server | `src/engine/inc/packet.h`; `src/engine/shared/packet.cpp`, `lmessage.cpp`, `netmgr.cpp`, `tcpdriver.cpp` |
| M-B36 | The net manager and the Huffman decoder refuse damaged messages, and do not use a connection that a message in a packet group deleted | `src/engine/shared/netmgr.cpp`, `packet.cpp`, `huffman.cpp` |
| M-B37 | TCP/IP driver: the host accepts a disconnect message, a bad datagram does not stop the reads after it, the socket closes after a time-out, a host name has a length limit | `src/engine/shared/tcpdriver.cpp` |
| M-B38 | File transfer: files of more than 984 bytes finish, and the clock of the transfers moves while a level runs | `src/engine/shared/ftserv.cpp`, `servermgr.cpp` |
| M-B39 | A server message that is too large for a packet group goes with its own id | `src/engine/shared/s_net.cpp` |
| M-B40 | The server tests what a client sends: the command 255, messages before the hello, the length in the hello | `src/engine/shared/s_net.cpp` |
| M-B41 | `DetachClient` with an object does not crash; the file info goes back to its struct bank | `src/engine/shared/s_client.cpp` |
| M-B42 | A message of `BPrint` and `CPrint` is not a format string, and the print functions do not write past their buffers | `src/engine/shared/serverde_impl.cpp`, `servermgr.cpp`, `dsys_interface.cpp`, `concommand.cpp`, `debugging.cpp` |
| M-B43 | DirectPlay driver: the receive size, a message that is too large, the results of the join functions | `src/engine/shared/dplaydriver.cpp` |
| M-B44 | Limits for loops and arrays: the clip of a polygon, the standing objects, the object lists of a visit, the push loop of a world model, `RemoveAllObjectsFromWorld` | `src/engine/shared/collision.cpp`, `moveobject.cpp`, `visit_pvs.cpp`, `servermgr.cpp`, `s_client.cpp`; `src/engine/inc/visit_pvs.h` |
| M-B45 | NULL tests in ServerDE and in the server interface; `GetModelCommandString` ends its string | `src/engine/shared/serverde_impl.cpp`; `src/engine/server/server_interface.cpp` |
| M-B46 | A changed console variable calls `VarChange` | `src/engine/shared/concommand.cpp` |
| M-B47 | The box intersection gives the plane of the face that the line hits; `GetForceIgnoreLimit`, the cone search and `SetupRotationAroundPoint` give correct results | `src/engine/shared/fullintersectline.cpp`, `serverde_impl.cpp` |
| M-B48 | Common interface: the name of model node 0, the scale of the compressed vectors, positions on the side of the world box, error names | `src/engine/shared/impl_common.cpp` |
| M-B49 | A saved game gives the animations of the models their time again; the file format does not change | `src/engine/shared/game_serialize.cpp` |
| M-B50 | World and model memory statistics, the alpha of the light table, the light maps of the world models, a light property that is too long | `src/engine/shared/de_mainworld.cpp`, `model.cpp`, `parse_world_info.cpp` |
| M-B51 | Small errors: wrong names in error messages, leaks of a file handle, a find handle and a Huffman tree, a failed allocation | `src/engine/shared/classmgr.cpp`, `bindmgr.cpp`, `csbase.cpp`, `de_file.cpp`, `dsys_interface.cpp`, `streamsim.cpp`, `huffman.cpp` |
| M-B52 | LASM: leaks, the state after a bad opcode, `printf` with a '%' in a value, tokens that are too long | `src/engine/shared/lasm.cpp` |
| M-B53 | The free list of the net manager stays in order | `src/engine/shared/netmgr.cpp` |
| M-B54 | A demo file can not make the server use a pointer from the file | `src/engine/shared/server_demo.cpp` |
| M-B55 | A debug message longer than 255 characters is cut; retail writes past a stack buffer | `src/engine/d3d/common_stuff.cpp`, `src/engine/soft/common_stuff.cpp` |
| M-B56 | The projection of the sky view uses its own far Z | `src/engine/d3d/common_draw.cpp`, `src/engine/soft/common_draw.cpp` |
| M-B57 | The warble table uses one clamped scale | `src/engine/d3d/drawmodel.cpp`, `src/engine/soft/soft_model.cpp` |
| M-B58 | With `FixTJunc`, dynamic lights light all the vertices of a polygon | `src/engine/d3d/drawgouraud.cpp`, `drawoverlays.cpp`, `d3d_skyobjects.cpp`, `drawworldmodel.cpp`; `src/engine-blood2/d3d/drawgouraud_new.cpp` |
| M-B59 | Model shadows use the light that they belong to, and blend between two animations as the model does | `src/engine/d3d/drawmodelshadows.cpp` |
| M-B60 | Poly grids: the old index buffer is freed, and a grid in the sky is clipped and projected with the sky view | `src/engine/d3d/drawpolygrid.cpp` |
| M-B61 | `GetTileSize` gives a tile of the same size, not the next larger one | `src/engine/d3d/d3d_optimizedsurface.cpp` |
| M-B62 | Textures: the palette count, the light map system textures that leaked, the size table that wrote past its end, and the tiling of 8-bit textures | `src/engine/d3d/d3d_texture.cpp` |
| M-B63 | The screen tint polygon has a Z and an RHW; the debug polygon functions and the deferred polygon test their limits | `src/engine/d3d/d3d_draw.cpp` |
| M-B64 | A dynamic light does not make the light map one step darker | `src/engine/d3d/lightmap.cpp` |
| M-B65 | A light map can use the free space of each page | `src/engine/d3d/lmpaging.cpp` |
| M-B66 | The polygon functions test the vertex count (64) and the result of `sb_Allocate` | `src/engine/d3d/drawgouraud.cpp`, `drawoverlays.cpp`, `drawsky.cpp`, `drawworldmodel.cpp`, `d3d_skyobjects.cpp`; `src/engine-blood2/d3d/lmsurfaces.cpp` |
| M-B67 | The visible object list stops at its 5000 entries | `src/engine/d3d/worldtree.cpp`, `tagnodes.cpp`; `src/engine/soft/worldtree.cpp`, `soft_display.cpp` |
| M-B68 | `soft.ren`: the dither of particles uses the screen X; no NULL surface (this test is also our B-B19) | `src/engine/soft/drawparticles.cpp`, `tagnodes.cpp` |
| M-B69 | `soft.ren`: `BrightRamps` green, small mipmaps, a NULL test, the vertex count of world models, the clip scratch pointer, the poly grid index buffer and the planes of the sky box | `src/engine/soft/soft_texture.cpp`, `drawworldmodel.cpp`, `tagnodes.cpp`, `drawpolygrid.cpp`, `drawskyobjects.cpp` |
| M-B70 | Device names end with a zero, the message of `soft.ren` has its name, and node frame codes are reset one time | `src/engine/soft/common_stuff.cpp`, `common_draw.cpp`, `common_init.cpp`, `gdenum.cpp`; `src/engine/d3d/common_draw.cpp`, `common_init.cpp`, `gdenum.cpp` |
| M-B75 | `RemoveList` of the play list that plays also clears the current list. Retail reads the deleted list at the end of the song | `src/engine/cdaudio/cdaudio.cpp`, `src/engine/ima/ima.cpp` |
| M-B76 | `GetSongFromList` gives the song. In retail it is always NULL. Nothing in the game calls it | the same two files |
| M-B77 | CD audio: a "superseded" or "aborted" MCI notification does not count as the end of the track | `src/engine/cdaudio/cdaudio.cpp` |
| M-B78 | IMA music: `Init` fails if it gets no memory for the notify sink | `src/engine/lib/IMAMgr/imamgr.cpp` |
| M-B79 | IMA music: a style with eight or more personalities does not write over the song-end callback | `src/engine/lib/IMAMgr/imamgr.cpp` |
| M-B80 | IMA music: `GetMotif` gives NULL when it finds no motif | `src/engine/lib/IMAMgr/imamgr.cpp` |
| M-B81 | The WAVE parsers skip each unused chunk ("fact", "LIST") and stay in the file. A streaming sound that cannot be read does not release its file twice (a crash in retail) | `src/engine/client/soundbuffer.cpp`, `src/engine/shared/sounddata.cpp`, `src/engine/softsnd/softsnd.cpp` |
| M-B82 | SoftSnd: `sd_LoadSound` checks its three allocations | `src/engine/softsnd/softsnd.cpp` |
| M-B83 | SoftSnd: the typed-channel search takes the farthest channel | `src/engine/softsnd/softsnd.cpp` |
| M-B84 | DSndMgr: `hr` gets the DirectSound error code | `src/lithshared/DSndMgr/dsndmgr.cpp` |
| M-B85 | DSndMgr: no leak in `CreateDuplicate`, the correct second part in `Fill`, no old primary buffer after `Term`, no endless loop in `RemoveNotifies` | `src/lithshared/DSndMgr/dsndmgr.cpp` |
| M-B86 | DSndMgr: the errors of the stream thread; SoftSnd does not keep a buffer that a failed `Init` destroyed | `src/lithshared/DSndMgr/dsndmgr.cpp`, `src/engine/softsnd/softsnd.cpp` |
| M-B87 | `CSoundMgr::Term` cannot loop without end on an empty entry | `src/engine/client/soundmgr.cpp` |
| M-B88 | When a camera is the listener, sounds pan to their side. Retail pans them by their height | `src/engine/client/clientde_impl.cpp`, `src/engine/client/soundmgr.cpp` |
| M-B89 | `GetReverbProperties` gives the damping for the damping flag | `src/engine/client/soundmgr.cpp` |
| M-B90 | A server cannot overflow the music buffers of a player with a long directory or file name (`MusicDirectory`, `InstrumentFiles`, the play lists), and a long motif name has an end | `src/engine/lib/IMAMgr/imamgr.cpp`, `src/Blood2/ClientShellDLL/Music.cpp` |
| M-B91 | The client stops at the end of a damaged object update from a server, and does not use a length or a file name that is too long | `src/engine/client/shellnet.cpp` |
| M-B92 | The game does not crash or hang when it stops while the music runs. The DLLs and the engine object of the music runtime stay in memory, and a lock keeps its scheduler thread out of the lists that change (below) | `src/engine/lib/IMAMgr/` (`imamgr.cpp`, `imamgr.h`, `imasong.cpp`) |

Blood II has its own form of some functions (`BLOOD2`, and the files in
`src/engine-blood2/`), and shogosrc's change does not get to them. The
fix is made there also: M-B22 (`GetLithTechCommandLine`), M-B58
(`d3d_LightGouraudPoly`), M-B62 (the tiles of `d3d_UploadTexture`), M-B66
(`d3d_QueueTexturePass`, `d3d_QueueTexturePassInline`,
`d3d_QueueLightmapPoly`, `d3d_DrawPanPoly`), M-B88
(`CSoundMgr::SetListener`) and M-B90 (`CMusic::HandleMusicMessage`).

M-B26 changes the values that `GetObjectColor` gives, from 0..65025 to
0..1. We read each call in Blood II's client. Almost all of them give the
color back to `SetObjectColor`. All 256 values come back as the same byte,
with 24-bit and with 53-bit precision, thus the picture does not change.
`CSurfaceFragmentFX` ignores the alpha that it reads ("strange value"),
and that is correct with the new values too.

M-B92 has three parts. The first part (shogosrc 184dcf4) keeps the DLLs in
memory. The second part is from Blood II. `CIMAMgr::Term` releases the
engine object of `IMUSIC25.DLL`, and the timer thread of the runtime can
be in that object at that time. The code stays in memory with shogosrc's
change, but the object does not. The game then crashed on some quits, at
address 0 or in the heap. The runtime has no call that waits for its
thread. Thus the modern build does not release the engine and the
synthesizer: `Term` stops the music and deletes the songs, and the next
`Init` uses the two objects again.

The third part (shogosrc 2fc6db4) is a lock. The scheduler thread of
`IMUSIC25.DLL` releases the events of a section while `Stop` releases the
same list in the thread of the game, and the runtime has no lock for this.
But the scheduler thread holds a critical section of the engine object
(at +0xdc) during its work. Thus `CEngineLock` enters it around the calls
that play, stop and release. It does this only with the known
`IMUSIC25.DLL` (its time stamp and its image size).

M-B25: Blood II's `OnEvent` does not use the value that changed.

**Tested** (2026-12-27, in the build container, under Wine):

* `build/nettest.sh` starts a dedicated server and sends it 42 kinds of
  bad messages (32 made by hand, and 2000 random messages in 10 groups).
  After each kind, the server must give its session name. The two modern
  servers pass. The legacy `BLOOD2SV.EXE` hangs after a `CMSG_UPDATE`
  with one byte of sound data (`RETAIL_BUGS.md`).
* 400 more arguments, and an argument of 300 characters: the legacy
  `CLIENT.EXE` stops with access violations, the modern one comes to the
  main menu (M-B23).
* The scenes of `build/test-renderers.sh` with `d3d9.ren`: no fault, and
  the same look as the build before. The main menu is the same picture,
  pixel for pixel.
* Quits from the main menu with music and a limited CPU (M-B92): 264 with
  no crash. The build before crashed on 2 of 48 in the same test. A test
  program starts the music, stops it and frees `IMA.DLL`: 1440 times with
  no fault. The build before crashed or did not stop in some of the runs,
  and so did the build with only the first part of the fix.
* The same, with a song in each round and 0.4 CPU for each container
  (20 rounds in a run): with the first two parts, 18 of 798 runs crashed.
  With the three parts, 792 runs had no fault, at the same time and load.
  36 quits of the game from the main menu with music: no fault.
* `build/jointest.sh` in the two games, and the game and server tests on
  the four variants: passed.

The other fixes are only compiled and run in normal play. Most of them are
for failures that normal play does not cause.

### M-26: gamma, and M-28: the DPI

`d3d9.ren` now has a gamma control (shogosrc 184dcf4; its
`docs/MODERN.md`, "M-26"). `Gamma` is 100 for no change. A larger value is
brighter, a smaller one is darker (40 to 250). A value below 10 is a
factor: the retail `DEFAULTS.CFG` has 1.0, which is 100. A pixel shader
does it in the present, thus it operates in each window mode, and the
gamma ramp of the desktop does not change. Options > MODERN has the line
"Gamma". `d3d6.ren` has the retail control, which many drivers ignore.

`CLIENT.EXE`, `Blood2.exe` and `Blood2NM.exe` tell Windows that they are
aware of the DPI, thus Windows does not scale the picture of the game on a
screen with a scale of more than 100 percent
(`src/engine/inc/m28_dpi.h`). `Blood2Launcher.exe` does not: its dialogs
are bitmaps of a fixed size, which Windows must scale.

**Tested** (2026-12-27, under Wine, 1280x720): the gamma line set to 160
makes the menu brighter. The mean of a screenshot of the main menu is
0.005 with `Gamma` 60, 0.015 with 1.0 and 0.036 with 160. With 1.0 it is
the same picture as in the build before. The DPI is not tested on Windows.

### The display, the frame rate and the input (M-5..M-10, M-15..M-17, B-3..B-6)

The engine's parts come from shogosrc 5247ac3 (`docs/ENGINE.md`).
shogosrc's M-11 and M-12 (the field of view and the 4:3 cinematics) and
the game parts of its M-5, M-9, M-10 and M-17 are Shogo's game code.
Blood II has its own: B-3 to B-6. They are in `src/modern/cshell/` and
in `BLOOD2SRC_MODERN` blocks of the client shell, which compiles into
both game DLL sets (`CShell.dll`, and `NMCShell.dll` with `_ADD_ON`).

* **B-3, widescreen.** The game sets `HorPlus 1` when the engine starts:
  Blood II gives a 4:3 pair (the vertical view is `m_fovYScale` 0.8
  times the horizontal), and the engine makes the horizontal view wider
  on a wider screen. `FieldOfView` sets the horizontal view at 4:3; the
  vertical view follows with the shape of the retail view
(`2 atan(tan(x/2) * tan(36 degrees))`: 72 degrees at 90, as retail).
  The splash screens and the loading screen draw their 640x480 pictures
  in the largest 4:3 rectangle at the center, with black at the sides;
  the loading text goes with the picture. The under-water and the "wonky"
  (drunk) effects use the 4:3 height. The menus and the HUD were already
  drawn at their pixel size (B-11 now scales them to the screen). The
  Seeing Eye, the orb, the letterbox and the other cutscene cameras keep
  their retail fields of view (the Seeing Eye's value is a retail bug,
  `RETAIL_BUGS.md`).
* **B-4, Options > MODERN.** One page with the settings of the table
  in `VARIABLES.md` ("Modern build"). Left and Right change a value;
  the page writes the values when it closes, and changes the window mode
  at once.
* **B-5, the pad.** When the engine has `##gamepad` (M-17), the game
  enables it and, one time (`PadLayout`), binds: the left stick to move
  and strafe, the right trigger to fire, the left trigger to the
  alternative fire, A jump, B duck, X open, Y use the inventory item,
  LB and RB the weapons, Back the crosshair, the stick clicks run lock
  and turn around, the D-pad detonate, grab and the inventory. The right
  stick turns the view each frame (3 and 2 radians a second at full
  travel, `PadLookSpeed`, a radial dead zone and a curve). In the menus,
  the D-pad and the left stick are the arrow keys, A is Enter, B and
  Start are Escape; in a yes/no box A is yes and B is no; in the game
  Start opens the menu.
* **B-6, the frame time.** `UpdateBob`'s two springs and
  `UpdateHeadCant` (`RETAIL_BUGS.md`). The engine's part (M-10) makes the
  server ticks and the animations correct at all frame rates.
* **B-B12.** The engine's pad is a joystick device. The retail
  joystick menu did not stop when it built its axis pages (`RETAIL_BUGS.md`),
  thus the game stopped responding at the start with M-17 before this fix.

**Tested** (2026-12-21, in the build container, under Wine, the modern
release build):

* `make test GAME=out/blood2-modern-release`: 4/4 (16 bits, 640x480).
* 1280x720 at 32 bits: the Chapter 1 screen (the picture at 4:3 in the
  center), and `01_SubwayA` with the HUD at the corners and the wider
  view.
* The pad (`build/playtest-pad.txt`, the test pad): A through the main
  menu, the new game and the difficulty to `01_SubwayA`; the right
  stick turned the view right and up, the left stick moved the player,
  the right trigger fired (50 to 47 rounds), Start opened the menu and
  B closed it.
* Options > MODERN (`build/playtest-modern-menu.txt`): the page opens
  from the Options menu, and Right changes the field of view from 90 to
  100.
* The music (M-15): 60 s of `01_SubwayA` with `+soundenable 0`:
  12,282,846 of 20,066,496 samples not zero (peak 0.534). Without
  `dslite.dll` all samples are zero (M-13, M-14, below).
* `make test GAME=out/blood2-modern-debug`: 4/4.
* `make progress` (the legacy build): 12,613 functions identical, as
  recorded in each binary; every function recorded as identical still
  is.

### B-7: W, A, S, D and the mouse

The retail default bindings come from `DEFAULTS.CFG`: the arrow keys
move, A jumps, D detonates, comma and period strafe, and the right
mouse button moves forward. The first `autoexec.cfg` is a copy of these
bindings, and the launcher's "restore defaults" starts the engine with
`-config defaults.cfg`. The game's controls menu has no "restore
defaults" item. The modern build does not change these files
(`build/retail-files.txt` has their hashes). This is shogosrc's M-19
(its `src/modern/cshell/m19_keys.h`) for Blood II's actions, with the
same console variable.

`B7Keys_DefaultBindings` (`src/modern/cshell/b7_keys.h`) runs in
`OnEngineInitialized`, after B-5 and before the game reads `MouseLook`.
When `KeyLayout` is not 1, it removes the actions of all of the keys,
binds the keys of the table below (DirectInput scan codes, thus
positions: an AZERTY keyboard moves with Z, Q, S, D), binds the mouse
buttons and the wheel, sets `MouseLook 1` and `MouseInvertYAxis 0`, and
then sets `+KeyLayout 1`. The engine writes `KeyLayout` to
`autoexec.cfg`, thus the game does not change the bindings again, and
the changes that the player makes stay. `KeyLayout 0` gives the layout
again at the next start. `DEFAULTS.CFG` has no `KeyLayout`, thus the
launcher's "restore defaults" also gives this layout. An install that
already has an `autoexec.cfg` from retail gets the layout at its first
modern start. The same code is in `CShell.dll` and `NMCShell.dll`.

| Action | Retail | Modern |
|---|---|---|
| Forward | Up, right mouse button | W |
| Backward | Down | S |
| Strafe left, strafe right | comma, period | A, D |
| Turn left, turn right | Left, Right | Left, Right |
| Jump | A | Space |
| Duck | Z | C |
| Open (use) | Space | E |
| Detonate | D | F |
| Next weapon | `'` | Q, mouse wheel down |
| Previous weapon | `;` | `;`, mouse wheel up |
| Fire | Left Ctrl, left mouse button | Left Ctrl, left mouse button |
| Alternative fire | X, middle mouse button | X, right mouse button |
| Use the inventory item | Enter | Enter, middle mouse button |
| Mouse look | on | on, not inverted |

All other keys stay as retail: Shift runs, Caps Lock is the run lock,
Alt strafes, Backspace turns around, Page Up and Page Down look, 1 to 0
select a weapon, `[` `]` the inventory, G grab, T message, Y taunt, R
remotes, P proximities, B time, Delete drop the weapon, and so on. Z,
comma, period, `'` and the arrow keys Up and Down have no action. Blood
II has no reload action.

Each action has one key on each device. The controls menu
(`CMenuControls`) shows only one key of a device for an action. The
engine adds each new trigger at the head of its list and writes the list
in that order, thus a second key for an action (for example Up for
Forward) would not show, and the key that shows would change at each
start. To remove the actions of a key, the code binds the key to `""`,
as the menu does; the engine writes an error line to the console for
each of these.

The wheel is one trigger (`##z-axis`) with two actions: -1000000 to -1
`NextWeapon`, 1 to 1000000 `PrevWeapon` (a step is 120, up is
positive). With raw input (M-16) the engine gives the steps of a frame
in one step (M-19), thus one step is one weapon change. The retail menu
shows the first action of a mouse trigger as a button ("MBUTTON"). In
the modern build the menu shows a mouse trigger with a range as "MWHEEL
UP" or "MWHEEL DOWN" after the other controls of each of its actions,
and does not change it (the menu binds only buttons and keys).

`build/playtest.sh` has the commands `click` and `quit` and the setting
`PLAYTEST_CONFIG` (from shogosrc de33869). `build/playtest-newgame.txt`
holds Up+W, thus it moves in the legacy and the modern build.

**Tested** (2026-12-22, in the build container, under Wine, the modern
release build):

* `build/playtest-keys.txt` (from the retail `autoexec.cfg`): in
  `01_SubwayA`, W moved the player forward to the next car, Up did not
  move the player, S, A and D moved back and to the sides, the wheel down
  changed the Beretta to the submachine gun and the wheel up changed it
  back (one weapon for each step). The main menu's Quit stopped the game.
  The saved `autoexec.cfg` has `KeyLayout 1`, `MouseLook 1`,
  `MouseInvertYAxis 0`, the keys of the table (one action for each key)
  and the mouse bindings.
* `build/playtest-keys2.txt` (the second start), from that
  `autoexec.cfg` with Forward on U and no binding on W: the controls
  menu shows U for Forward, and the `autoexec.cfg` that the game saved
  still has U for Forward and no W. The menu shows "MWHEEL DOWN" for
  the next weapon and "MWHEEL UP" for the previous weapon.
* The same start with `-config defaults.cfg` (the launcher's "restore
  defaults"): the controls menu shows W, S, A, D.
* `make test GAME=out/blood2-modern-release`: 4/4. `make progress` (the
  legacy build): 12,613 functions identical; every function recorded as
  identical still is.

### M-20: the frame rate

The change is shogosrc's (9866e44; its `docs/MODERN.md`, "M-20: the
frame rate, measured"), all in the shared engine. Blood II gets it
without change:

* The 32-bit copy of each 2D surface (M-7) is in video memory, thus the
  card does the blit to the back buffer. Before, Wine copied all of the
  back buffer to system memory and back for each blit.
* `FillRect`, `DrawSurfaceToSurface`, the text and the warps lock only
  the rectangle of the screen that they draw to
  (`src/engine/client/m20_screenlock.h`), not all of the screen.
* `VSync` 0 (the default): in full screen the flip does not wait for
  the vertical blank, and `FramerateLimit` sets the frame rate. `VSync 1`
  is the retail flip. Options > MODERN (B-4) sets it ("Vertical sync").
* `LITHTECH_PERFLOG=1` (an environment variable): `CLIENT.EXE` writes
  `perf-client.log` and `D3D.REN` writes `perf-d3d.log`, one line each
  second (`src/engine/inc/m20_perf.h`).

The Blood II files of `D3D.REN` (`src/engine-blood2/d3d/`) draw the
light maps only. They do no 2D draw, no lock of the screen and no flip,
thus M-20 needs no change there.

**Measured** (2026-12-22, in the build container: Wine, llvmpipe, Xvfb,
a shared computer; full screen, 32 bits, `01_SubwayA` from the start,
`build/playtest.sh` with a script that closes the Chapter 1 screen):

| Case | Before (the modern build of bc6aad2) | After |
|---|---|---|
| The Chapter 1 screen, 1280x720 | 11 to 13 | 75 to 106 |
| `01_SubwayA`, 1280x720 | 50 to 70 (two runs) | 102 to 147 (mean 125) |
| `01_SubwayA`, 3840x2160 (ALIVE in both) | 9 to 11 | 25 to 29 |

"Before" is the engine's frame rate display (`+ShowFrameRate 1 +ErrorLog
1`, `error.log`); "after" is `perf-client.log`, and the frame rate
display gives the same values. In the level `RenderScene` takes 1 to 7 ms
and the first blit of the HUD 1 to 3 ms (`perf-d3d.log`); the frame
limiter waits 0.3 ms or less in each frame, thus the limit (240) is not
the cause. The computer
also ran other builds, so the values change by about 20% between runs.

### M-21: `d3d9.ren`, the Direct3D 9 renderer

The renderer is shogosrc's (26a94ca; its `docs/MODERN.md`, "M-21"). All
of shogosrc's M-21 engine files are in Blood II with no change:
`src/engine/d3d9/` (`ddemu.cpp`, `ddemu.h`, `d9_device.cpp`, `d9.h`,
`d3d9.rc`, `d3d9.def`) and the `LITHTECH_D3D9` and `LITHTECH_MODERN`
blocks of `render.cpp`, `d3d_state.h`, `gdenum.cpp`, `d3d_modern.cpp`,
`common_draw.h`, `drawlightmaps.cpp` and `drawmodel_tri.cpp`. shogosrc's
later commits up to 29f3e0a change no M-21 file. One change was made
after the sync. It is for shogosrc too (below, "The HUD's edges").

`d3d9.ren` is the source of `D3D.REN`, compiled a second time with
`LITHTECH_D3D9`. Our own DirectDraw 6 and Direct3D 6 objects
(`ddemu.cpp`) draw through Direct3D 9 (`d9_device.cpp`). The renderer
loads `d3d9.dll` when it starts. It has no `ddraw.dll` import.

What Blood II adds:

* The build (`build/build.mk`, `build/mkd3d9.py`). Blood II's `D3D.REN`
  is the `D3DRen` project: shogosrc's d3d files without `lmsurfaces`,
  `lmworld` and `lmclip`, and the light-map files of
  `src/engine-blood2/d3d/`. `mkd3d9.py` reads the `D3DRen` rules of
  `.build/Engine.mk`. It writes the same compiles with `/D LITHTECH_D3D9`
  into `src/engine-blood2/projects/D3D9Ren/Release/`. `d3d_modern.cpp`,
  `ddemu.cpp` and `d9_device.cpp` are added. icl-3.0 (the compiler of
  `D3D.REN`) compiles the DirectX 9 headers
  (`ext/toolchains/dxsdk-9.0`). The build container needs no change.
  The legacy build does not compile `d3d9.ren`.
* The package (`build/all.sh`): the modern build ships `d3d9.ren` and
  `d3d6.ren` (the modern `D3D.REN`). It does not ship `D3D.REN`. The
  legacy build ships `D3D.REN` only, as retail.
* The name `d3d.ren`, in Shogo's form: the engine reads it as
  `d3d9.ren` (`render.cpp`, from shogosrc). The launcher reads it as
  `d3d9.ren` too (`src/Blood2/Launcher/dlgdisplay.cpp`,
  `BLOOD2SRC_MODERN`; B-1). The retail `autoexec.cfg` thus gives
  `d3d9.ren`. `++RenderDll d3d6.ren` gives the DirectX 6 renderer.
* Options > MODERN (B-4): "Antialiasing" (off, 2x, 4x, 8x), after the
  trilinear filter, in the same form as Shogo's display page. The
  renderer reads `Antialiasing` when it starts. Thus a change on the page
  starts the renderer again, as a change of the window mode does.
* M-B10 in Blood II's light-map files (below, and `RETAIL_BUGS.md`).
* `make test-renderers` (`build/test-renderers.sh`): `d3d9.ren` against
  `d3d6.ren` in the main menu, `01_SubwayA`, `06_Airship1`,
  `09_Abandoned_Buildings` and the start of The Nightmare Levels. The
  report gives the difference of each pair of pictures.

**The HUD's edges.** With `HUDScale` automatic (B-11), each HUD graphic is
a blit to a larger rectangle with a color key. Blood II's key is
magenta, Shogo's is black.

* `d3d6.ren` under Wine: a magenta outline, one screen pixel wide, on
  each HUD graphic. The cause is in the d3d6 path:
  `d3dm_BlitNormal` (`src/engine/d3d/d3d_modern.cpp`) gives DirectDraw
  one stretched `Blt` with `DDBLT_KEYSRC`. Wine's DirectDraw filters a
  stretched blit, and does the key test on the filtered color. A pixel
  at an edge mixes the art with the magenta texels. Its color is then not
  the key, thus it is drawn. With Shogo's black key such a pixel is only
  darker. `m22_uiscale.h` is not the cause. The Windows DirectDraw of
  most cards does not filter a stretched blit. Not changed: a fix needs a
  software stretch to the size of the destination, then a blit of the
  same size with the key.
* `d3d9.ren` as in shogosrc 26a94ca: no magenta, because a key texel is
  0 (color and alpha) in the blit texture. With the alpha test at 0x7F
  the edge pixels were darker (shogosrc: "colour-key edges slightly
  dark").
* `d3d9.ren` now: `d9_Blit` blends a scaled blit with a key as
  premultiplied alpha (`ONE`, `INVSRCALPHA`). An edge pixel has the color
  of the art over the screen. It has no key color in it, with a black key
  or a magenta key. A blit of the same size keeps the alpha test and the
  nearest texel, thus it stays exact.

Crops of the HUD corners (`01_SubwayA`, the bottom-left, bottom-right
and top-right corners), pixels with a magenta-like color:

| Renderer | 1280x720 | 3840x2160 |
|---|--:|--:|
| `d3d6.ren` | 2,797 | 24,842 |
| `d3d9.ren`, 26a94ca (alpha test) | 0 | 0 |
| `d3d9.ren`, now (premultiplied blend) | 0 | 0 |

**Tested** (2026-12-22, in the build container: Wine, llvmpipe, Xvfb, a
shared computer; full screen, 32 bits, the modern release build,
`build/playtest.sh` with a script that closes the loading screen, then
two pictures 8 s and 28 s after):

* `01_SubwayA` at 1280x720 and 3840x2160, `Antialiasing` 0 and 4: the
  world, the light maps, the fog at the end of the train, the models,
  the weapon and the HUD are the same as with `d3d6.ren` (except the
  HUD's edges, above). With 4 the edges of the polygons are smooth.
  `Force1Pass 1`: the light maps in one pass, as `d3d6.ren`.
* `09_Abandoned_Buildings` (a panning sky, fog) and the start of The
  Nightmare Levels (`Worlds_AO\Caleb1_CC_C`: the cutscene, a translucent
  model, smoke): the same pictures as `d3d6.ren`.
* `06_Airship1` (a panning sky, sky fog, fog): at first `d3d9.ren` gave
  more fog color to far geometry than `d3d6.ren` (a building at the
  middle distance was dark blue; with `d3d6.ren` it was lit). shogosrc
  3b54651 found two causes. `d3d6.ren` under Wine is not a correct
  reference: wined3d uses the screen z (0..1) as the fog distance of
  XYZRHW vertices, so the fog of world units does not occur or is a flat
  tint. And `ddemu.cpp` clamped the fog of each vertex before the
  interpolation, which gives too much fog between a near vertex and a far
  vertex, and too little beyond the fog end. Now `d3d9.ren` calculates
  the linear fog in w for each pixel (a "fog stage": an extra texture
  coordinate and a 2x1 fog texture on the first free texture stage, with
  the vertex fog as the fallback).
* Options > MODERN at 1280x720: the 12 settings, with "Antialiasing".
* All runs ALIVE.

**Measured** (the same conditions; `LITHTECH_PERFLOG=1`; the mean, the
minimum and the maximum of the last 15 seconds in `perf-client.log`; the
time of `RenderScene` and of the present in `perf-d3d.log` or
`perf-d3d9.log`):

| Case | `d3d6.ren` | `d3d9.ren` |
|---|---|---|
| `01_SubwayA`, 1280x720 | 96 (71..124) | 114 (77..145) |
| `01_SubwayA`, 1280x720, `Antialiasing 4` | - | 75 (61..86) |
| `01_SubwayA`, 3840x2160 | 25 (19..27) | 24 (18..26) |
| `01_SubwayA`, 3840x2160, `Antialiasing 4` | - | 9 (6..14) |
| `01_SubwayA`, 1280x720, `Force1Pass 1` | - | 170 (136..195) |
| `06_Airship1`, 1280x720 | 124 (62..196) | 126 (90..158) |
| `09_Abandoned_Buildings`, 1280x720 | 171 (158..190) | 164 (148..170) |
| The Nightmare Levels, start, 1280x720 | 153 (99..210) | 199 (187..221) |

llvmpipe draws on the processor, thus antialiasing and 3840x2160 cost
much more than on a graphics card. At 3840x2160 the present of
`d3d9.ren` takes 27 ms (`SwapBuffers`), and `RenderScene` 14 ms
(`d3d6.ren`: 17 ms). The computer also ran other builds, thus the values
change by about 20% between runs. shogosrc measured Shogo's `d3d9.ren` on
a graphics card through Steam: about 240 fps, and the Steam overlay
shows.

### B-11: the HUD and the menus scaled to the screen (M-22)

Retail draws the HUD and the menus in screen pixels, at the size of
their art (for 640x480). At 2160 lines they are less than a quarter of
the height that they have at 480 lines.

The method is shogosrc's (0c280c0; its `docs/MODERN.md`, "M-22: the HUD
and the menus scaled to the screen"). `src/engine/client/m22_uiscale.h`
is the same file as shogosrc's. The engine does not compile it: the
client shell includes it (`src/modern/cshell/b11_uiscale.h`), and
`BloodClientShell.cpp` holds its code. When the engine starts
(`OnEngineInitialized`), `M22_Install` puts wrappers into the 2D
functions of the `ClientDE` table; `OnEngineTerm` puts the engine's
functions back (`M22_Uninstall`). In a "space" (`CM22Space`, a scope)
the screen surface has the size of the space, and each draw onto the
screen is scaled up to the real screen through
`RenderStruct::BlitToScreen`. Outside a space, onto a surface that is not
the screen, and when the factor is 1, a draw goes to the engine with no
change. At 640x480 the factor is always 1.

The spaces in Blood II:

* The HUD space, `HUDScale`: all of the game's part of
  `CBloodClientShell::PostUpdate` in play: the messages and the chat line
  (`CMessageMgr`), the status bar (`CNewStatusBar`: health, armour,
  ammunition, the inventory, the weapons, the objectives, the power bar
  and the flag and team icons), the comm link with its portrait
  (`CCommLink`) and the frag counts (`CFragInfo`), and the crosshair. The
  `AdjustRes` functions of the three classes make their layout in the
  same space, also when the game calls them outside `PostUpdate`. The
  crosshair is in the middle of the camera: a camera rectangle that is
  not the full screen is changed into the space
  (`M22_ScreenToSpaceRect`). `m_dwScreenWidth` and `m_dwScreenHeight`
  keep the size of the screen, as in retail (the camera code uses them).
* The menu space, `MenuScale`: the menus (`CMainMenus::Draw`: the
  640x480 work surface in the middle, and the version text), the message
  box of the client shell, the loading screen and the Chapter screen
  (`DrawLoadingScreen`: the loading surface has the size of the space),
  and the loading picture of the multiplayer start (`NetStart.cpp`).
  At 1280x720 and at 3840x2160 the space is 853x480: the menus fill the
  height and stay in the middle. They are not stretched.
* Not scaled: the splash screens (B-3 fits them to the screen), the
  B-3 bars, the movies, the credits (they draw with
  `DrawStringToSurface` onto the screen, which has no scaled form) and
  the engine's console.

The values of `HUDScale` and `MenuScale` are shogosrc's: 0 (the default)
is automatic, the height of the screen / 480; 1 is the retail size; a
value more than 1 is the factor. The factor is never less than 1 and
never more than width / 640 or height / 480. Options > MODERN (B-4) has
"HUD scale" and "Menu scale": auto, 1 (retail), 1.5, 2, 2.5, 3 and 4. The
page writes the values when it closes; each entry into a space reads
them again.

The menus of Blood II take only the keyboard (and the pad, B-5): they do
not use the mouse pointer, thus no mouse position needs a change.

**Tested** (2026-12-22, in the build container, under Wine with
`D3D.REN`, the modern release build, `build/playtest.sh` with
`PLAYTEST_RES`, and `PLAYTEST_ARGS="+HUDScale 1 +MenuScale 1"` for the
retail size):

* 1280x720 and 3840x2160, automatic: the main menu, Options and
  Options > MODERN fill the height of the screen, in the middle; the
  Chapter 1 screen of `01_SubwayA` and its text are scaled with the
  picture; the HUD of `01_SubwayA` (health, armour, ammunition, the
  objectives icon) keeps its corners, 1.5 and 4.5 times the retail size;
  the crosshair is in the middle. The in-game menu (Escape) is scaled.
  All runs ALIVE.
* The same with `HUDScale 1` and `MenuScale 1`: the retail sizes (at
  3840x2160 the HUD is very small).
* `make test GAME=out/blood2-modern-release`: 4/4;
  `make test GAME=out/blood2-modern-debug`: 4/4. `make progress` (the
  legacy build): 12,614 functions identical, and the three PASS lines.

### M-13, M-14: Smacker and Miles

The engine is shogosrc's, and Blood II uses RAD's Smacker and Miles as
Shogo does. Thus the two replacements are shogosrc's, without change:

| Retail | Modern | Source |
|---|---|---|
| `SMACKW32.DLL` (Smacker) | `smackw32.dll`, our Smacker player: FFmpeg's Smacker demuxer and decoders (video, sound), linked statically. It exports the 7 functions that `CLIENT.EXE` imports (`_SmackOpen@12`, `_SmackClose@4`, `_SmackWait@4`, `_SmackToBuffer@28`, `_SmackDoFrame@4`, `_SmackNextFrame@4`, `_SmackSoundUseMSS@4`) | `src/modern/smackw32/` (from shogosrc), `ext/ffmpeg` (n8.1.3) |
| `MSS32.DLL` (Miles 5.0f) | `mss32.dll`, OpenMiles with the Miles 5.0f export table (`-Dmss-version=5.0f`) | `ext/openmiles` (branch `miles6-fixes`: ee86946 the 5.0f table, 508d9f3 the 3D provider fix, a262c6b a fix of a stack overflow at the start when the directory has retail `.M3D` or `.ASI` files, 6b6aa38 the option `-Dplugin-scan=false`, which `build/ext.sh` sets: our `mss32.dll` does not open such files, 4145226 support for filter plugins, which this game does not have) |
| `MSS16.DLL`, `MSSB16.TSK` (16-bit Miles, Windows 9x only), the Miles 3D providers (`MSSA3D.M3D`, `MSSDS3DH.M3D`, `MSSDS3DS.M3D`, `MSSEAX.M3D`, `MSSFAST.M3D`) | none: OpenMiles has its own 3D providers, and the providers import `MSS32.DLL` | -- |

`build/ext.sh` builds the two DLLs into `out/ext/` with Zig (the build
image has Zig 0.17.1), and `build/all.sh` installs them (step 2; EXT rows
in `MANIFEST.txt`). The legacy build keeps the retail files.

The movies are `MONOLITH.SMK`, `GTI.SMK` and `INTRO.SMK`, in the folder
`MOVIES` of the Blood II disc. Only a "Custom" install copies them, and
the game plays them from the disc when they are not in the game
directory (`CBloodClientShell::PlayMovie`: `<name>`, then
`Movies\<name>`, then the CD). `build/discs.py` now installs them, and
`build/movies.py` puts them in the modern game directory. The legacy
build stays as the retail "Typical" install: no movies.

**Tested** (2026-12-21, in the build container, under Wine, the modern
release build):

* The imports: `CLIENT.EXE` (retail and ours) imports from `MSS32.DLL`
  59 functions and `BLOOD2.EXE` 9; OpenMiles's `mss32.dll` exports all of
  them. `CLIENT.EXE` imports the 7 `_Smack*` functions above, and our
  `smackw32.dll` exports exactly these.
* The movies (`CLIENT.EXE` with `+DisableMovies 0`): Wine loaded our
  `smackw32.dll` and `mss32.dll` (`+loaddll`). The player opened the three
  movies (`Monolith.smk` 320x240, 366 frames; `Gti.smk` 640x480, 141
  frames; `Intro.smk` 640x480, 1038 frames; sound 22050 Hz, 2 channels),
  and the screenshots show their frames.
* The sound: OpenMiles started (`mss_version` 51) and opened its
  `waveOut` device. A capture of the sound of `01_SubwayA` (60 s, ALSA
  file output) has 6,607,056 of 7,812,756 samples not zero (peak 0.414).
  The music was silent then (no `dslite.dll` yet: M-15), so this is the
  sound of OpenMiles.
* `make test GAME=out/blood2-modern-release`: 4/4. `make progress` (the
  legacy build): every function recorded as identical still is.

### B-12: high detail

The retail `autoexec.cfg` and `DEFAULTS.CFG` have `GlobalDetail 1`
(medium). `B12_DefaultDetail` (`src/modern/cshell/b12_detail.h`) runs in
`OnEngineInitialized`, before the game reads the variable. When
`DetailLayout` is not 1, it changes medium to high (`GlobalDetail 2`) and
sets `+DetailLayout 1`. The engine writes the two variables to
`autoexec.cfg`, thus the player's later selection stays.

* Low (0) does not change: no retail file has it, thus the player
  selected it.
* A player who selected medium before this change gets high one time.
  Medium is also the retail default, and the game cannot see a
  difference.
* The launcher gives `++DetailLayout 1` with the level that the player
  selects in its DETAIL dialog, thus the game keeps that level.
* `DEFAULTS.CFG` has no `DetailLayout`, thus the launcher's "restore
  defaults" gives high again, if the player does not select a level.

**Tested** (2026-12-25, in the build container, under Wine): the
`autoexec.cfg` that the game saved has `GlobalDetail 2` after a first
start, 0 after a start with 0, 1 after a start with 1 and
`DetailLayout 1`, and 0 with the launcher's arguments for low. The
launcher's dialog itself was not operated.

### B-13: skip the cutscenes and the movies

**The keys.** Space skips. On a pad, A skips. Escape did stop an intro
movie in retail, and still does. In a cutscene Escape opens the menu, as
in retail. One push skips one movie or one scene: a held key does nothing
more.

**The scene is not cut.** The triggers of a scene open doors, move and
remove characters, and end the level. Thus the skip runs the scene fast:

* In each frame of the skip, the client shell sets the engine variable
  `FastForward` (M-23). The local server then runs ticks of 0.03 seconds
  of game time for 50 milliseconds of real time.
* The server looks for the end of the scene in each tick
  (`B13_Update`), not the client in each frame. Thus the game does not
  run on after the scene, and the speed needs no limit. The longest scene
  (`Caleb1_CC_C`, more than two minutes) takes 0.7 seconds. Most of the
  scenes take 0.1 seconds or less.
* The game draws no new picture: the last picture of the scene stays on
  the screen until the skip ends. The sound volume is 0. The music plays
  on.
* The client sends `CMSG_SKIPCINEMATIC` when the skip starts and stops.
  Between the two, the sounds that the server starts have no volume, but
  the server still times them (`b13_skip.h`): a `CinematicTrigger` waits
  for the end of each line before the next. A line that plays when the
  skip starts stops, and the trigger waits for the time at which it would
  end. Loops keep their volume, because they play on after the scene. The
  comm link (`CCommLink`) starts no message.
* The skip stops when no camera is on for 0.45 seconds of game time: the
  next camera of a scene can come on a little later than the last goes
  off. The server then stops the ticks and sends `SMSG_SKIPDONE`. An exit
  to the next level also stops the skip (`ExitTrigger`).
* The client moves the player, one time in each frame. When a lift
  carries the player, the ticks of a frame stop after 24 units of
  movement. If not, the lift goes away below the player, who then does
  not touch the exit on the way (`02_CityHubB`).
* The skip also stops when the menu or a message box opens, and after 5
  seconds of real time. The scene then goes on at its usual speed.

A camera counts as a cutscene when it does not let the player move
(`AllowPlayerMovement`). In the retail levels, all of the cameras but two
(one in `05_CDM`, one in `18_TEMPLE`) are of this type. The skip does not
operate in a multiplayer game or in the credits.

**Tested** (2026-12-25, in the build container, under Wine, with
`d3d9.ren`):

* `build/playtest-cutscene.txt` in `01_SubwayA` and `Caleb1_CC_C`: Space
  skips the scene and W then moves the player. The scene of `Caleb1_CC_C`
  is more than two minutes long. The same level without the skip gives
  the same view and the same health after the same step.
* `24_AncientCity`, `Gabby_CC_G` and `Ishmael_CC_I`: the skip goes to the
  player's view.
* Escape in the skip opens the menu; after the menu, the scene goes on at
  its usual speed, and A on the test pad skips the remainder.
* The intro movies: Space, A and Space each stop one movie. The main menu
  then shows (a key that is still down also stops the title picture).
* The sound comes back after the skip.

**Tested** (2026-12-28, the same conditions): the skip of about 30
scenes in 21 levels of the two games, most of them started by a test
trigger. No scene needs a second skip. The scenes that end a level go to
the next level, also the ride on the lift of `02_CityHubB`. The skip also
operates at 1920x1080 with 8x antialiasing and at 3840x2160.

**One scene has no end.** In `02_CityHubC`, the ride down on the steam
elevator (`endcam`) stops on the floor of the shaft: that level has no
exit there. This is in the retail level, also without a skip
(`RETAIL_BUGS.md`). After 5 seconds the picture comes back.

Not checked: a real pad, the scene of `23_Rooftop`, the prophet's scene in
`05_CDMB`, the last scenes of `07_Cathedral` and `15_Crypt`, and the second
camera of `01_SubwayA`.

### B-10: Internet play through a master server

**Why.** The retail dedicated servers (`BLOOD2SV.EXE`, `B2NMSRV.EXE`)
send a GameSpy heartbeat to `master0.gamespy.com`, and players found
Internet servers with GameSpy 3D. GameSpy closed its masters in 2014.
OpenSpy (`master.openspy.net`), which the references use (nolfsrc
M-P6-02, avp2src M-17, nolf2src M-E6, tron20src GS-1), is gone too: on
2026-12-21 no OpenSpy master host name resolves, and `www.openspy.net`
shows a shutdown page. **333networks** (`master.333networks.com`) is a
master server for the GameSpy "version 1" protocol that Blood II uses.
It knows Blood II (game name `blood2`) and checks the game key.

**Where the GameSpy code is.**

| Part | Retail | Our source |
|---|---|---|
| Heartbeat and queries | `GameSpyMgr.lib` (prebuilt, `Misc/`): `CGameSpyMgr`. `Init` names the master `master<location>.gamespy.com` and opens a query port (game port + 166). `Update` sends `\heartbeat\<game port>\gamename\blood2` to UDP 27900 each minute, through the game's sender | `src/Blood2/Misc/GameSpyMgr.h` (header only); the legacy build links the prebuilt library |
| The server's answers | `CMyGameSpyMgr` (`\info\`, `\rules\`, `\players\`) | `src/Blood2/Blood2Serv/MyGameSpyMgr.cpp` |
| Its use | `CGameServDlg::StartServer` (`Init` with `blood2`, `blood2 2.1` or `nightmares 1.0`, the key `jUOF0p`), `OnProcessNetPacket` (packets that start with `\`), `UpdateGameSpyMgr`; the wizard's "Communicate with GameSpy" (`UseGameSpy`) | `src/Blood2/Blood2Serv/GameServDlg.cpp`, `NetStart.cpp`, `CoolServ.rc` (`IDS_SPYGAMENAME`, `IDS_SPYGAMEKEY`, `IDS_SPYGAMEVER`, `IDS_SPYGAMEVER_AO`) |
| The engine | `ServerInterface::SendTo` (a UDP packet from the game port; it resolves a host name each time) and `ServerAppHandler::ProcessPacket` (each packet that the engine does not know) | `src/engine/server/server_interface.cpp`, `src/engine/shared/s_net.cpp`, `tcpdriver.cpp` |
| The client | No GameSpy code. The TCP/IP join dialog queries the typed addresses and the local network (`*`) with the engine's own query | `src/Blood2/ClientShellDLL/NetStart.cpp` (`NetDlg_SessionsTcpIp`, `NetStart_StartSessionQuery`), `IpMgr.cpp` |
| Game-hosted games | Not listed: the game DLLs (`Object.lto`, `CShell.dll`) have no GameSpy code, and the engine gives the client no hook for the unknown packets of its local server | -- |

The Nightmare Levels use the same game name and key as Blood II; only
`\gamever\` is different. Thus one list holds the servers of the two
games.

**What the modern build does.**

* **The dedicated servers** link our own `CGameSpyMgr`
  (`src/modern/gamespy/b10_gamespymgr.cpp`, compiled in
  `MyGameSpyMgr.cpp`) in place of `GameSpyMgr.lib` (`GameSpyMgr.h`
  names the library only in the legacy build). It has the same interface
  and does the same work, with these differences: the heartbeat goes to
  the master servers of the `MasterServer` setting (up to four, resolved
  once and again each 30 minutes); `\secure\` gets its `\validate\` first
  in the reply, and the challenge cannot overflow a buffer (RETAIL_BUGS.md);
  each reply leaves through the port that the query came in on, in
  packets of 1400 bytes or less; a key or a value cannot hold a
  backslash; when the server stops, each master gets
  `\statechanged\2`. The server writes `Master server: <hosts> (game name
  blood2, UDP port <port>)` to its console when the game starts.
* **The setting** of the dedicated servers: `-MasterServer <hosts>` on
  the command line, then the console variable `MasterServer` in the
  configuration file (`Blood2Sv.cfg`, `B2NmSrv.cfg`, or the `-CONFIG`
  file), then the default `master.333networks.com`. `<hosts>` is one host
  or more (`host` or `host:port`, separated by spaces or commas). `none`
  sends no heartbeat; the server still answers queries. The server saves
  the value in its configuration file. "Communicate with GameSpy" in the
  wizard must be on (it is on by default).
* **The client's TCP/IP join dialog** asks the master servers of the
  client's console variable `MasterServer` (empty: the default; `none`:
  no request) for the `blood2` servers, in a thread, when the dialog
  opens (`src/modern/gamespy/b10_masterlist.cpp`, compiled in
  `NetStart.cpp`). When the list comes, the dialog starts its query again
  with the typed addresses, the local network and the listed servers (256
  at most). The engine queries each server as it queries a typed
  address, and the dialog shows the servers that answer. The dialog
  waits for the thread when it closes.
* **The rules** of a server name the frag limit `fraglimit` (retail sent
  it as a second `timelimit`: RETAIL_BUGS.md).
* **`build/gamespy.py`**: `list [master] [game] [key]` asks a master for
  its list as the client does; `status <host:port>` sends `\status\` to a
  server; `stub` is a local master (heartbeat, challenge, validate,
  `\status\`, list) for tests without the Internet.

**The engine.** Nothing to change for the dedicated servers or the
client's list: the engine already sends the heartbeat from the game port
(`ServerInterface::SendTo`), gives the master's queries to the server
(`ProcessPacket`), and queries any address that the client gives it
(`StartQuery`). To list a game that a player hosts from the game (not a
dedicated server), shogosrc must add an engine change, behind
`LITHTECH_MODERN`: give the server shell (`ServerShellDE`) the packets of
the game port that the engine does not know (as
`CServerMgr::HandleUnknownPacket` gives them to the `ServerAppHandler` of
a dedicated server), and a `SendTo` to an address on the same socket
(`ServerDE`). The game code can then use `CGameSpyMgr` in `Object.lto`.
Shogo's `ShogoServ` links the same `GameSpyMgr.lib` and can use
`b10_gamespymgr.cpp` as it is.

**Tested** (2026-12-21, in the build container, under Wine):

* OpenSpy: no host name of OpenSpy's masters (`master.openspy.net`,
  `master0.openspy.net`, `blood2.master.openspy.net`, ...) resolves
  (NXDOMAIN). Thus OpenSpy's game list could not be asked for Blood II.
* 333networks: `build/gamespy.py list` with the key `jUOF0p` gets an
  empty list that ends with `\final\`; with a wrong key, the master
  closes the connection without `\final\`. Thus it knows `blood2` and
  checks the key. Its web page has a "Blood II Serverlist".
* `B10_Validate` (C, in a test program compiled with VC5) and
  `gamespy.py` give the same answers.
* A local master (`gamespy.py stub`) and the modern `BLOOD2SV.EXE` and
  `B2NMSRV.EXE` with `-MasterServer 127.0.0.1` (`build/servertest.sh`
  with `SERVERTEST_USEGAMESPY=1`): each server sent the heartbeat from
  its game port, its `\validate\` was correct, and it answered
  `\status\` (`gamever` `blood2 2.1` or `nightmares 1.0`, `fraglimit`).
  The console showed `Master server: 127.0.0.1 (game name blood2, UDP
  port 27888)`. The query port (27888 + 166) was open. The client's list
  code (`b10_masterlist.cpp` in a test program) got 0 servers before and
  the server after, also with a first master that does not answer.
* The public master: the modern `BLOOD2SV.EXE` with the default setting
  ran for 150 s. Within 45 s, `master.333networks.com` listed it (its
  public address and port 27888), to `gamespy.py list` and to the
  client's list code.
* `make test GAME=out/blood2-modern`: 4/4. `make progress` (the legacy
  build): 12,639 identical functions, as recorded; none new, none lost.
* The join through the dialog of the game (2026-12-27,
  `build/jointest.sh`): a local master, a dedicated server and the game,
  in three containers on a private network. The server uses port 27999,
  and the dialog's broadcast goes only to port 27888. Thus the game can
  find the server only through the master. For Blood II and for The
  Nightmare Levels, the dialog showed the server, "Finished" started the
  level, and the server's `\status\` answer named the player
  (`numplayers` 1, `Caleb`). The control for Blood II, with
  `MasterServer none`: the list stayed empty.

Not tested: a join over the Internet, more than one player, and a
connection through a router; `\statechanged\2` (the tests stop the
server with `wineserver -k`, so the master removes the server only when
its entry expires).
