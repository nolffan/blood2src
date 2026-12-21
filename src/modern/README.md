# src/modern/ -- the modern build's own code

Only the modern build (`make modern`, `make modern-debug`;
`BLOOD2SRC_MODERN`; `docs/BUILDING.md`) uses the files here. The legacy
build never uses them. The legacy build stays the retail game.
`docs/MODERN.md` is the plan and the record of the work.

| Directory | What | Used by |
|---|---|---|
| `launcher/` | the entry points of `Blood2Launcher.exe` (the launcher), `Blood2.exe` and `Blood2NM.exe` (Blood II and The Nightmare Levels directly, as if Launch had been clicked): `b1_entry.cpp`, compiled three times; `b1_launch.h`, the start of the game and the wait for it (B-1); `bb07_cfgvalue.h`, the launcher's reads of `autoexec.cfg` (B-B07) | `build/build.mk`; `src/Blood2/Launcher/launcher.cpp`, `dlgdisplay.cpp` |
| `smackw32/` | `smackw32.dll`, a Smacker player on FFmpeg in place of RAD's (M-13): `m13_smackw32.c`, `m13_smackw32.def`. They come from shogosrc's `src/modern/smackw32/` without change (the same engine, `de_smacker.cpp`). Make changes in shogosrc first, then copy the files here | `build/ext.sh` |
| `dslite/` | `dslite.dll`, which forwards `DirectSoundCreate` to `dsound.dll`, for the IMA runtime's mixer on Windows NT and Wine (M-15): `m15_dslite.c`, `m15_dslite.def`. From shogosrc's `src/modern/dslite/` without change (Blood II ships the same IMA runtime) | `build/ext.sh` |
| `cshell/` | the client shell's modern parts (both game DLL sets): `b3_widescreen.h` (B-3: `HorPlus`, `FieldOfView`, the picture rectangles, the 4:3 bars), `b4_menumodern.h` (B-4: Options > MODERN), `b5_pad.h` (B-5: the pad's bindings, look and menu keys), `b6_frametime.h` (B-6: the 1/30 s steps) | `src/Blood2/ClientShellDLL/BloodClientShell.cpp`, `.h`, `Splash.cpp`, `MainMenus.cpp`, `.h`, `MenuOptions.cpp`, `WinUtil.cpp` |

## Rules

These are shogosrc's rules (its `src/modern/README.md`):

* One file for each item and topic, with the item's id in its name
  (`launcher/b1_entry.cpp`).
* The engine and Monolith's libraries (`src/engine/`, `src/lithshared/`)
  come from shogosrc. Their modern code does not go here: it stays in
  shogosrc's tree, behind `#ifdef LITHTECH_MODERN`.
* In a retail file, each change is an `#ifdef BLOOD2SRC_MODERN` block,
  with a comment that gives the item id (`// B-1: ...`). Keep the retail
  code without change in the `#else`.
* Add nothing outside a block, not even an empty line. The legacy build
  compiles each retail file with its variant blocks removed
  (`ext/tools/releasesrc.py`; `build/env.sh`). Thus a line outside a
  block is a change to the legacy build.
* Test the variant defines only with `#ifdef` or `#ifndef`. Other forms
  (`#if defined(...)`, `#elif`) stop the legacy build with an error.
