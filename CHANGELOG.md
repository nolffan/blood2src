# Changelog

What the modern build changes from the retail game: _Blood II: The
Chosen_ (Europe) 2.1, with _The Nightmare Levels_ (Europe).

The legacy build is the retail game rebuilt from source, unchanged, bugs
included; none of this applies to it. [`docs/MODERN.md`](docs/MODERN.md)
keeps the inventory of the modern build. [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
describes the retail bugs.

## Unreleased

There is no release yet. Little code is behind `BLOOD2SRC_MODERN` yet:
`make modern` builds the legacy game with the items below that are
done. The work is on the legacy build (`docs/PLAN.md`, packages 4 to 8).
The modern build is package 9.

## The modern build, compared with retail

This is the plan ([`docs/MODERN.md`](docs/MODERN.md), "Planned";
[`docs/PLAN.md`](docs/PLAN.md), package 9). An item that is done says
so; the others are not done yet. Each item is to be checked against
Blood II's code before it is made.

### Launcher and settings

- **`BLOOD2.EXE` is to start the game at once**, as if "Launch Blood2"
  had been clicked, with a way to start The Nightmare Levels in the same
  way. The launcher is to be `BLOOD2Launcher.exe`.
- **The launcher is to stay open until the game stops**, so that Steam's
  overlay and Remote Play continue to work.
- **No registry and no APPDATA.** The settings (`autoexec.cfg`, the
  launcher's registry values) and the saved games are to go beside the
  executable.
- **No disc check.** The launcher and the game are not to ask for a
  disc.
- **32-bit colour by default**, in place of the 16-bit defaults.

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

- **Open-source middleware** in place of the proprietary libraries:
  Smacker (`SMACKW32.DLL`), Miles (`MSS32.DLL`; OpenMiles, as in nolfsrc)
  and the Interactive Music Architecture runtime that `IMA.DLL` drives.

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

- **The retail bugs are to be fixed.** [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
  lists 19 bugs now. Three are fixed in the modern build: `RangeScale`
  (M-B01) and the two GameSpy bugs of the dedicated servers (B-10). The
  others are not fixed yet: in the launcher (the detail dialog,
  stack overflows from long rez lists and long `autoexec.cfg` values, a
  process snapshot that it does not close), in `LAUNCH.DLL`, which
  `CLIENT.EXE -launch` uses (the "Disable Fog" setting, Shogo's
  settings, no 2.1 patch), in the autorun menu, in the registry manager,
  in a menu control of the game that leaks its surfaces, in
  `D3D.REN` (stack overflows with world polygons that have many
  vertices, and a console line for each polygon of a pan texture
  surface), in the `RangeScale` and `LeakFile` console commands, in the
  saved "only goal scores" multiplayer setting, and in the Chosen knife
  cheat of Blood II.
