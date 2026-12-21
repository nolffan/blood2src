# Changelog

What the modern build changes from the retail game: _Blood II: The
Chosen_ (Europe) 2.1, with _The Nightmare Levels_ (Europe).

The legacy build is the retail game rebuilt from source, unchanged, bugs
included; none of this applies to it. [`docs/MODERN.md`](docs/MODERN.md)
keeps the inventory of the modern build. [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
describes the retail bugs.

## Unreleased

There is no release and no modern build yet. No code is behind
`BLOOD2SRC_MODERN`: `make modern` builds the legacy game with other
flags. The work is on the legacy build (`docs/PLAN.md`, packages 4 to 8).
The modern build is package 9.

## The modern build, compared with retail

This is the plan ([`docs/MODERN.md`](docs/MODERN.md), "Planned";
[`docs/PLAN.md`](docs/PLAN.md), package 9). None of it is done. Each
item is to be checked against Blood II's code before it is made.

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

- **Internet play through a service such as OpenSpy**, in place of the
  GameSpy master server, which no longer exists.

### Bug fixes

- **The retail bugs are to be fixed.** [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md)
  lists 17 bugs now, none fixed yet: in the launcher (the detail dialog,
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
