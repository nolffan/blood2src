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
through a master server (B-10), and the fixes of
the retail bugs in the game code, the launcher and the autorun menu
(B-B01 to B-B10). The rest is package 9 (`docs/PLAN.md`).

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
- **32-bit colour by default**, in place of the 16-bit defaults (is to
  come).

### Display

- **Widescreen**, with modern resolutions: the menus, the HUD and the
  field of view at all aspect ratios.
- **A borderless window** at the desktop's resolution, in place of the
  full screen mode.
- **Field of view**: a setting.
- **4:3 cinematics**: an option to keep the cinematics at 4:3 on a wide
  screen.
- **Antialiasing up to 8x and anisotropic filtering up to 16x**, with a
  modern renderer in place of the Direct3D 6 renderer of `D3D.REN`.

### Frame rate

- **Frame rates above 60**, with a limit of 60, 120, 144, 240 or none,
  in single player and multiplayer.
- **Physics and animation are not to change with the frame rate.**

### Input

- **Raw mouse input**, with no pointer acceleration.
- **Controllers through XInput**, in place of the DirectInput joysticks.

### Sound, music and movies

- **The movies play with an open Smacker player on FFmpeg**
  (`smackw32.dll`), in place of RAD's Smacker. The three movies are in
  the folder `MOVIES` of the game directory, so they play without the CD
  (done, M-13).
- **The sound plays with OpenMiles** (`mss32.dll`), in place of RAD's
  Miles Sound System. The game directory has no Miles 3D providers and no
  16-bit Miles: OpenMiles has its own 3D provider, "OpenMiles Software
  3D" (done, M-14).
- **The music still uses Microsoft's Interactive Music Architecture**, as
  in retail. Under Wine and Proton it is silent, as in retail (M-X1).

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
  or `-MasterServer <hosts>` on their command line). Games that a player
  hosts from the game are not listed (as in retail).
- **Two GameSpy bugs of the dedicated servers are fixed**: a long
  "secure" challenge from the network overflowed the server's stack, and
  the frag limit went to GameSpy as a second time limit.

### Bug fixes

[`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md) lists 22 bugs. These are
fixed in the modern build:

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
- **The two GameSpy bugs of the dedicated servers** (B-10): a long
  "secure" challenge no longer overflows the stack, and the frag limit
  is `fraglimit`.

These are to be fixed: in `LAUNCH.DLL`, which `CLIENT.EXE -launch` uses
(the "Disable Fog" setting, Shogo's settings, no 2.1 patch), in the
registry manager, and in `D3D.REN` (stack overflows with world polygons
that have many vertices, and a console line for each polygon of a pan
texture surface).
