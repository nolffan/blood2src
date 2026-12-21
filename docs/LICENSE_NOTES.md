# What is whose

This repository contains code from different origins, under different
terms. This file tells which is which. It is not legal advice and it
grants nothing.

## In this repository

| Path | Origin | Terms |
|---|---|---|
| `src/Blood2/` | **Monolith Productions**: the *Blood II* source release, version 2.1 (`B2_Src.zip`, April 1999): the game code (`ClientShellDLL`, `ObjectDLL`, `ClientRes`, `Shared`), the dedicated server (`Blood2Serv`), the engine SDK headers (`AppHeaders`) and the headers of `Misc`. It is not changed, except for these: the line endings (LF; `ClientRes/credits.txt` and `credits_ao.txt`, which `CRes.dll` contains byte for byte, keep CRLF); the changes that this project makes in place, which are what the retail 2.1 binaries do differently (`RETAIL:` comments); and the changes in `#ifdef BLOOD2SRC_MODERN` and `BLOOD2SRC_DEBUG` blocks, which this project writes (the legacy build compiles none of them) | Monolith's end-user licence agreement for the release, `src/MONOLITH-EULA.txt`. Read it. Among other things, it allows use only by a licensed user of *Blood II*, it does not allow redistribution of the source, and section 8 puts conditions on variations made with it |
| `src/MONOLITH-README.txt`, `src/MONOLITH-EULA.txt` | the release's `Readme.txt` and `EULA.txt`, not changed except for their line endings | as `src/Blood2/` |
| `src/engine/` | the engine of LithTech 1.0 (the *Shogo* generation), as `../shogosrc` reconstructs it from the retail binaries: its `src/engine/` at commit `c06bfde`, imported as it is (`docs/PLAN.md`, package 5). Written by these projects, not Monolith's source. Our own commits add the Blood II differences (`docs/ENGINE.md`) | no licence is declared |
| `src/engine-blood2/` | written for this project: the Blood II projects of the engine and the Blood II-only engine code | no licence is declared |
| `src/lithshared/` | Monolith's small libraries as `../shogosrc` reconstructs them (`src/lithshared/`): `RegMgr`, `DibMgr`, and from its commit `c06bfde` `StdLith`, `Lith` and `DSndMgr` (for `SOFT.REN` and `SOFTSND.DLL`) | no licence is declared |
| `src/Shogo/AppHeaders/` | **Monolith Productions**: seven SDK headers of the *Shogo* source release v2.2 (`basedefs_de.h`, `basetypes_de.h`, `de_codes.h`, `dstream.h`, `DVector.h`, `dlink.h`, `matrix_ops.h`), as `../shogosrc` holds them at `c06bfde`, not changed. The engine's renderers and `softsnd.cpp` include them by the path `../../Shogo/AppHeaders/`. They are byte-identical to the same files in `src/Blood2/AppHeaders/` | Monolith's end-user licence of the *Shogo* source release (`src/MONOLITH-EULA.txt` of `../shogosrc`) |
| `progress/reference/` (but its `README.md` and `SHA256SUMS`) | **Monolith Productions**: the four prebuilt libraries of the release's `Misc` folder and its `softdib.ren`, not changed. The build links the libraries until this project rebuilds them; it does not build or run `softdib.ren` | as `src/Blood2/` |
| `assets/art/` (but `assets/README.md`) | **Monolith Productions / GT Interactive**: the art of the retail launcher `BLOOD2.EXE` (icons, cursors, bitmaps, palettes, sounds), read out of its resources, not changed (`assets/README.md`). The build compiles it into our `BLOOD2.EXE`, as the retail launcher has it | the retail game's terms |
| `src/AutoRun/AutoRun.ico` | **Monolith Productions / GT Interactive**: the disc's `AUTORUN.ICO`, not changed. The build compiles it into our `AUTORUN.EXE` | the retail game's terms |
| `build/`, `docker/`, `progress/` (but the above), `Makefile`, the documentation | written for this project | no licence is declared |

## Not in this repository, taken from the retail game at build time

The build takes these from *Blood II* (Europe) with *The Nightmare Levels*
(Europe), which `make retail` installs from your own images of the two
discs (`docs/BUILDING.md`).

| What | Origin | Where it goes |
|---|---|---|
| the game data: `.rez` archives, music, configuration and text files | Monolith Productions / GT Interactive | the game directories in `out/` |
| `SMACKW32.DLL` | Smacker, RAD Game Tools | the game directories |
| `MSS32.DLL` and its providers | Miles Sound System, RAD Game Tools | the game directories |
| the Interactive Music Architecture runtime (`IMUSIC25.DLL`, ...) | Microsoft | the game directories |

`make reference` copies the retail binaries into `out/reference/` to
compare our build with them. They are never run and they never go into a
game directory.

## Not in this repository, provided by you

The compilers and SDKs in `ext/toolchains/` (Microsoft Visual C++ 5.0, the
DirectX SDKs; `ext/toolchains/README.md`), under their own licences.
