# The plan

*Blood II: The Chosen* and *The Nightmare Levels* from source, split into
packages that can each be picked up again after an interruption. The first
aim is **a game that runs** with every binary built here; the second is
**byte-identity** with the retail binaries (the legacy build), ratcheted by
`make progress`. The modern build (`BLOOD2SRC_MODERN`) comes after.

Blood II runs on LithTech 1.0, the engine generation of *Shogo: Mobile
Armor Division* (1998). It is the oldest engine of our LithTech projects:
older than NOLF's (LithTech 1.5 and "Talon", 2000), and compiled with
Visual C++ 5.0, not 6.0. Its game code was released; its engine was not.

## What there is

| Source | What it is | For |
|---|---|---|
| The Blood II source release (`../blood2`, local only; from Monolith's FTP: `ftp.lith.com/pub/blood2/B2_Src.zip`, 15 April 1999, 2,462,668 bytes, MD5 `6dd24cb2e6b0f9961bf817ffaa1658ea`, the same file as ModDB's `Blood2_Src.zip`) | Monolith's game code at 2.1 (its `EULA.txt`: "Blood2 Source Code (VERSION 2.1)"): `ClientShellDLL`, `ObjectDLL`, `ClientRes`, the dedicated server (`Blood2Serv`, project `CoolServ`), `Shared`, the engine SDK headers (`AppHeaders`), `Misc` (headers and four prebuilt libraries), and the debug renderer `softdib.ren`. VC5 projects, with the configurations Release, Debug, Release AddOn and Debug AddOn (The Nightmare Levels: `_ADDON`), and Release Demo and Debug Demo (`_DEMO`) | the game DLLs, `CRes.dll`, and both dedicated servers, as Monolith built them |
| The source release's prebuilt libraries (`Misc/*.lib`) | `StdLith.lib` (cl 12.00.8168: VC6, March 1999), `LTGUIMgr.lib`, `GameSpyMgr.lib`, `BareList.lib` (no `@comp.id`: VC5 or older); headers only, no source | what the game DLLs and the servers link. `StdLith.lib` is newer than the retail DLLs and is VC6's, so it is not the one the retail game linked: rebuild it from the retail code |
| The Blood II tools release (`ftp.lith.com/pub/blood2/B2_Tls.zip`, 15 April 1999, 4,118,890 bytes, MD5 `fa647879bec7b0440b3ba48a57f8985a`) | DEdit, ModelEdit, Processor, lithrez and the 3ds Max plug-ins of LithTech 1.0, the `LITHTECH.HLP` help file (the engine API), and sample levels (`.ed`) | the engine side the tools share (world, model and texture formats); `../lithtools` |
| The patches (`ftp.lith.com/pub/blood2/`: `B2P_224b.zip`, 2.0, 12,722,621 bytes, MD5 `06ac09c7aeb61b094893c2fbe36603d6`; `B2P_021.exe`, 2.1, 2,757,001 bytes, MD5 `d298e86856e74af81c773009846df8b1`) | 2.0: a full engine, launcher and `BLOOD2P.REZ`; 2.1: the engine and `BLOOD2P2.REZ` | the history of the engine; 2.0's engine is a second witness for each engine function |
| *Blood II* (Europe) 1.0 (`rez`'s `blood2-eu`) and the USA and Hungarian releases | the engine and game DLLs of November 1998 | a third witness to the engine |
| The Blood II demo (`../lithtools/downloads/blood2-demo/B2Demo.zip`; also `ftp.lith.com/pub/blood2/b2demoa.zip`) | the demo's engine and game DLLs | the Demo configurations of the source release say what they were built from |
| *Shogo* source release (`../shogo`, v2.2) and `../shogosrc` | Shogo's game code, the same SDK generation (`AppHeaders`, `Misc`) | the nearest game code; `shogosrc` reconstructs the same engine generation at the same time: share what is found |
| LithTech SDK installers (`rez`'s `lithtech-ftp-dump`: `ltsdk242`, `os_ltdev`) | later LithTech SDKs | headers of the engine's later versions |

There is no Blood II engine source, PDB or map anywhere that could be found
(2026-12). The only CodeView reference is `LAUNCH.DLL`'s
(`C:\Proj\Blood2\Source\LaunchDLL\Debug\Launch.pdb`).

## The retail game

`out/retail/blood2-nm-eu` (`build/retail.sh`): *Blood II: The Chosen*
(Europe) as its setup installs it ("Normal Install"), then *The Nightmare
Levels* (Europe) over it, as `rez`'s `blood2-eu-nightmares`. There is no
GOTY edition. The European discs are preferred, as always. The USA discs
(*Blood II*: redump 12130 and its "Rev 1", 31980; *The Nightmare Levels*:
20189) give the same 2.1 game, and the build and the installers accept
them too (`docs/BUILDING.md`, "The USA discs"): the two discs of *The
Nightmare Levels* have the same files, and the USA *Blood II* discs are
different only in files that the game does not run (no SafeDisc, thus no
`BLOOD2.ICD`) and, on 12130, in the directory times of `SOUND.REZ`. The
Hungarian *Blood II* disc has the files of the European one without
SafeDisc, and an `EXTRAS` folder (a PDF manual, Acrobat Reader, and two
programs in `EXTRAS/PATCH`, not examined); it is not supported yet.

*The Nightmare Levels* bring Blood II to its last patch, 2.1. Their
readme (`NGHTMARE.TXT`, "Blood II: Nightmares Version 1.0.233") says that
they include "all changes made through February '99" and that patches 1.01
and 2.0 must not be installed over them. The 2.1 patch (`B2P_021.exe`, 30
March 1999) says: "If you have Blood 2: Nightmares installed, you do not
need to install this patch". This was checked: the 2.1 patch's
`Client.exe`, `Server.dll`, `D3d.ren`, `Soft.ren` and `Blood2sv.exe` are
byte-identical to the files that *The Nightmare Levels* install, and the
four game DLLs in the patch's `BLOOD2P2.REZ` are byte-identical to those in
*The Nightmare Levels'* `BLOOD2P2.REZ` and `BLOOD2.REZ`. Only the data in
the two `BLOOD2P2.REZ` files is different. No patch is applied, and `rez`
needs no addition.

*The Nightmare Levels* replace Blood II's `BLOOD2.EXE` (in Europe, a
SafeDisc wrapper; `BLOOD2.ICD` stays, unused), `CLIENT.EXE`, `BLOOD2.REZ`
and more, and add `BLOOD2P.REZ` (2.0's game DLLs and data), `BLOOD2P2.REZ`
(2.1's), `BLOOD2NM.REZ` (the new game) and `B2NMSRV.EXE`.

### Which game DLLs each game loads

The launcher (`BLOOD2.EXE`, the function at 0x4054c0) gives the engine
this command line:

```
CLIENT.EXE -windowtitle "<title>" -rez <dir>\BLOOD2.REZ [-rez <dir>\SOUND.REZ]
  -rez custom -rez <dir>\BLOOD2P.REZ -rez <dir>\BLOOD2P2.REZ -rez <dir>\BLOOD2L.REZ
  [-rez Blood2Nm.rez -rez Blood2Nm2.rez]  (only for "Launch Nightmares")
  +multiplayer 0|1 ...
```

A later archive's file replaces an earlier one's. `BLOOD2L.REZ` and
`BLOOD2NM2.REZ` are not shipped. Thus:

* **Blood II** loads its game DLLs from `BLOOD2P2.REZ` (2.1). They are the
  same files as those in `BLOOD2.REZ`; `BLOOD2P.REZ`'s (2.0) are replaced.
  Scored as `CShell.dll`, `Object.lto`, `CRes.dll`, `SRes.dll`.
* **The Nightmare Levels** load theirs from `BLOOD2NM.REZ`. Scored as
  `NMCShell.dll`, `NMObject.lto`, `NMCRes.dll`, `NMSRes.dll`. The source
  release builds them with its "AddOn" configurations.

In both sets, `SRES.dll` is a byte-identical copy of `CRES.dll` (the
source release's readme: "The SRES for Blood 2 is basically a dummy
file").

### The binaries

`progress/targets.py` gives the scored binaries; `progress/COMPILERS.md`
gives the toolchain of each.

| Binary | Size of its own code | What it is |
|---|--:|---|
| `CLIENT.EXE` | 423 KB, 2,337 functions | the engine: client, renderer interface, sound, network (DirectPlay) |
| `SERVER.DLL` | 177 KB, 1,413 functions | the engine's server |
| `D3D.REN` | 264 KB, 356 functions | the Direct3D renderer (DirectDraw/Direct3D 6) |
| `SOFT.REN` | 162 KB, 304 functions | the software renderer |
| `SOFTSND.DLL` | 11 KB, 70 functions | the software sound driver (DirectSound) |
| `IMA.DLL` | 7 KB, 88 functions | the music driver for the Interactive Music Architecture |
| `LAUNCH.DLL` | 6 KB, 41 functions | the launcher's command-line DLL (a Debug build) |
| `DE_MSG.DLL` | resources | the engine's messages |
| `BLOOD2.EXE` | 31 KB, 202 functions | the launcher (MFC, static) |
| `BLOOD2SV.EXE` | 32 KB, 259 functions | the dedicated server (MFC, static) |
| `B2NMSRV.EXE` | 32 KB, 255 functions | the dedicated server, AddOn build |
| `AUTORUN.EXE` | 3 KB, 25 functions | the disc's autorun menu, which setup copies too (MFC, static) |
| `CShell.dll` | 609 KB, 1,683 functions | Blood II: client |
| `Object.lto` | 656 KB, 3,280 functions | Blood II: server objects |
| `NMCShell.dll` | 625 KB, 1,697 functions | The Nightmare Levels: client |
| `NMObject.lto` | 679 KB, 3,390 functions | The Nightmare Levels: server objects |
| `CRes.dll`, `SRes.dll`, `NMCRes.dll`, `NMSRes.dll` | resources | the game's resources |

15,400 functions in all (`ext/tools/enumfuncs.py`, inside the provisional
`app` ranges). Every binary is Visual C++ 5.0. Nothing is protected. The
engine imports DirectDraw, DirectInput, DirectPlay, DirectSound and
Winsock. Third-party, and not built here: Smacker, Miles, and Microsoft's
Interactive Music Architecture runtime.

## Ground rules (every package)

- **Source.** Game code is the source release, kept as Monolith wrote it;
  what the retail binaries do differently is changed in place and marked
  `RETAIL:` with the retail address (`0x...`). Engine code is written from
  the retail disassembly, citing the address, with the SDK headers
  (`AppHeaders`) as the interface.
- **Compiler.** Visual C++ 5.0 (`msvc-5.00-7303`), until the matching
  shows that the linker's service pack (link 5.10.7287) needs its own
  compiler. Prove the flags per binary (the release's projects say
  `/G5 /MT /O2`; prove it).
- **Project files.** The release's VC5 `.dsp` files (`ext/tools/dsp2mk.py`).
- **Legacy vs modern.** `BLOOD2SRC_MODERN` gates every fix and feature,
  and `BLOOD2SRC_DEBUG` the debug build's logging; the legacy build must
  keep compiling to the retail bytes.
- **Retail bugs.** Every bug found goes into `docs/RETAIL_BUGS.md`, fixed
  (if at all) only behind `BLOOD2SRC_MODERN`.
- **Commits.** Small commits, each leaving the tree building.

## Packages

| # | Package | Depends on | Status |
|---|---|---|---|
| 1 | `scaffold`: submodules (`ext/tools`, `ext/toolchains`), the build image, `make retail`/`reference`/`progress`, `targets.py`, the source release archived in `../blood2` | -- | done (below) |
| 2 | `import`: the source release into `src/`, as it is, with its EULA, and `docs/LICENSE_NOTES.md` | 1 | done (below) |
| 3 | `build`: `build/env.sh`, `build/build.mk` and `build/compile.sh` for Visual C++ 5.0 under Wine, `build/all.sh` assembling a game directory, `build/variant.sh` (debug, modern) | 2 | done (below); the game directory is package 7's |
| 4 | `game`: `CShell.dll`, `Object.lto`, `CRes.dll` (Release), the AddOn set (`NMCShell.dll`, ...), `SRes.dll` (a copy of `CRes.dll`), and the two dedicated servers; the prebuilt `Misc` libraries rebuilt (or reconstructed: `StdLith.lib`, `LTGUIMgr.lib`, `GameSpyMgr.lib`, `BareList.lib`) | 3 | started (below) |
| 5 | `engine`: `CLIENT.EXE`, `SERVER.DLL`, `D3D.REN`, `SOFT.REN`, `SOFTSND.DLL`, `IMA.DLL`, `DE_MSG.DLL`, from the retail disassembly, the SDK headers and the tools; with `../shogosrc` | 3 | imported (shogosrc c06bfde): all seven binaries link and are scored; six ship in the game (below) |
| 6 | `launcher`: `BLOOD2.EXE`, `LAUNCH.DLL`, `AUTORUN.EXE` (needs VC5's MFC) | 3 | started: `BLOOD2.EXE` (below) |
| 7 | `boot`: the built binaries in the game under Wine, to the menu, a level of each game, saving and loading, multiplayer with the dedicated server (`make test`) | 4-6 | started: our game DLLs and servers run (below) |
| 8 | `match`: byte-matching, module by module, ratcheted by `make progress` | 4-6 | |
| 9 | `modern`: the modern build (`BLOOD2SRC_MODERN`, `docs/MODERN.md`) | 7 | |
| 10 | `release`: archives, install scripts from the player's own discs, and the GitHub Actions workflow | 7, 9 | |

## Notes per package

### 1. scaffold

Done.

- `make retail` installs `blood2-nm-eu` from the two redump dumps
  (`build/discs.py`; the files are on the discs as they are, so it reads
  byte ranges, from a `.zip` in place, a `.bin`/`.cue` or a `.iso`). The
  272 files are the same as `rez`'s `blood2-eu-nightmares` (without its
  `install.reg`).
- `make reference` copies the 20 scored binaries (the game DLLs out of
  `BLOOD2P2.REZ` and `BLOOD2NM.REZ`) with `ext/tools/retailextract.py`
  (`build/retail.py`); `make progress` scores 15,400 functions, all
  unwritten.
- `targets.py`'s `app` boundaries are provisional (the first runtime or MFC
  member `libscan.py` finds); each is to be pinned from our own `.map` once
  the binary links.

### 2. import

Done. The release (`../blood2`) is in `src/Blood2/` as it came, with each
text file in LF line endings. `ClientRes/credits.txt` and
`credits_ao.txt`, which `CRes.dll` contains byte for byte, keep CRLF
(`.gitattributes`). Its readme and EULA are `src/MONOLITH-README.txt` and
`src/MONOLITH-EULA.txt`. The four prebuilt libraries of `Misc`
(`StdLith.lib`, `LTGUIMgr.lib`, `GameSpyMgr.lib`, `BareList.lib`) and
`softdib.ren` are in `progress/reference/`, with their `SHA256SUMS`
(`progress/reference/README.md`). What is whose: `docs/LICENSE_NOTES.md`.

The include paths of the projects are `..\AppHeaders`, `..\Shared` and
`..\Misc`: the six folders must stay beside each other. The ClientShell's
lobby code needs `dplobby.h` (the DirectX 6 SDK, `ext/toolchains/dxsdk-6.0`).

### 3. build

Done. `build/build.mk` (avp2src's, for Visual C++ 5.0) builds the four
project files of the release through `ext/tools/dsp2mk.py`. The release
has no workspace: `build/Blood2.dsw` builds their "Release" configuration
(Blood II, into `src/Blood2/`), `build/Blood2Nm.dsw` their "Release AddOn"
configuration (The Nightmare Levels, `_ADDON`, into `src/Blood2Nm/`; its
projects have the suffix `_NM`). `dsp2mk.py` now applies a source file's
own `ADD RSC` (`ClientRes.rc`: `/d "_REG"`). `build/env.sh` and
`build/compile.sh` build in `out/release-tree/`, without the
`BLOOD2SRC_MODERN` and `BLOOD2SRC_DEBUG` blocks; `build/variant.sh` builds
`make debug`, `make modern` and `make modern-debug` in `out/build-*/`.
`build/all.sh` (`make`) compiles, then assembles the game directory
`out/blood2-legacy-release/` (package 7): the retail data with every
game binary in the archives zeroed, the middleware, our game DLLs in
`BLOOD2L.REZ` (Blood II) and `BLOOD2NM2.REZ` (The Nightmare Levels), the
last archive of each game's rez stack, and our dedicated servers. The
engine and the launcher are the retail ones until packages 5 and 6
(`INTERIM` in its `MANIFEST.txt`). `make compile` only compiles.

- `msvc-5.00-7303` (VC5 SP3) with its MFC, the DirectX 6.0 SDK, and the
  `rc` of `msvc-6.00-9782` (`progress/COMPILERS.md`).
- `SRes.dll` is a copy of `CRes.dll`, as in retail.
- The four prebuilt libraries are copied from `progress/reference/Misc/`
  into `src/Blood2/Misc/`, and are left out of our side of the score
  (`targets.py`: `PREBUILT_LIBS`, `third_party`).

### 4. game

Started. With the release as it is, and the flags of its project files
(Release: `CShell.dll` `/G5 /Ot /Oi /Oy /Ob1`, `Object.lto` `/G5 /O2`):
`CShell.dll` 93.1 %, `Object.lto` 93.4 %, `NMCShell.dll` 93.2 %,
`NMObject.lto` 93.3 %, `BLOOD2SV.EXE` and `B2NMSRV.EXE` 98.0 %
byte-identical, and every resource of the four resource DLLs (8,389
functions and 372 resources recorded). VC6 and Shogo's hybrid compiler
give much less (`progress/COMPILERS.md`).

To do:

- The functions that are not identical: the source of 2.1 is not exactly
  the source of the retail DLLs (`RETAIL:` changes), or a function is
  different only in its layout.
- The unwritten functions of the game DLLs (178 in each `CShell.dll`):
  mostly the code of the prebuilt libraries, which is left out of our
  side. Rebuild `StdLith.lib` (VC6 in the release, so not the retail
  code), `LTGUIMgr.lib`, `GameSpyMgr.lib` and `BareList.lib` from the
  retail code, in VC5.
- One function of ours is unplaced in each `CShell.dll`:
  `CMoArray<MenuDisplayResolution_t>::Insert` (`MenuDisplay.cpp`, 547
  bytes). Find why the retail DLL has no such function (it was recorded
  with `ACCEPT_LOSSES`).

### 5. engine

No source exists. Write it from the retail disassembly, function by
function, with `AppHeaders` (the interface the game DLLs see), the
`LITHTECH.HLP` of the tools release, and Shogo's engine (`../shogosrc`),
which is the same generation. 2.0's and 1.0's engines are further
witnesses.

Much of the engine is the same code in both games. `docs/ENGINE.md`
gives the survey of each engine function against Shogo (the data is in
`progress/engine/`). The engine part only:

| Binary | Same code or same source as Shogo (a) | Changed (b) | Blood II only (c) |
|---|--:|--:|--:|
| `SOFT.REN`, `IMA.DLL` | 100% | 0 | 0 |
| `SERVER.DLL` | 63% | 37% | 0% |
| `CLIENT.EXE` | 52% | 45% | 3% |
| `SOFTSND.DLL` | 49% | 51% | 0% |
| `D3D.REN` | 4% | 63% | 33% |

(Percentages of bytes.) Blood II's engine is compiled with
`msvc-5.00-7303`, and Shogo's with a hybrid VC6 compiler: about 1,100
functions have the same source but different code. The structure sizes
are the same. Thus there is one engine source for the two games, not
two. Blood II's new code is mostly in `D3D.REN` (about 86 KB). Some
packages can start before the import (`docs/ENGINE.md`, "Proposed
packages").
`shogosrc` writes it now, in `../shogosrc/src/engine/` (one directory
for each binary), and keeps Shogo-only code out of it where it can. It
can move later to a shared repository. `blood2src` starts after its game
DLLs match. It takes the source as `avp2src` took `nolfsrc`'s engine
(`avp2src` bef5102): one import commit into `src/engine/` that names the
`shogosrc` commit it came from (not a submodule). Then our own commits
add the Blood II differences, most of them in `CLIENT.EXE` and
`D3D.REN`, and the functions of `SERVER.DLL` that only Blood II has. We
do not edit `shogosrc`: we send what we find in Blood II's binaries to
`shogosrc`.

When to import: `shogosrc` tags a settled point of `src/engine/` and
tells us (2026-12-20: its agents still change the files much). Its
shared files must match both Shogo's `Client.exe` (`/O2`) and
`server.dll` (`/O1`), both with the hybrid compiler. If a VC5 form of a
shared function makes a Blood II function identical but changes a Shogo
function, the change stays in our own build flags (an `#ifdef` that our
projects define), not in the shared source.

Status (2026-12-21): imported. `src/engine/` is shogosrc's
`src/engine/` at c06bfde. Blood II's projects are in
`src/engine-blood2/projects/` (`build/Engine.dsw`,
`build/EngineDebug.dsw`), and Blood II's forms of shared functions are
in `#ifdef BLOOD2` blocks (`src/engine-blood2/README.md`). All seven
binaries link. `docs/ENGINE.md` ("The import") gives the score of each
binary and the open work.

Synchronized (2026-12-21) with shogosrc dced115 (`docs/ENGINE.md`, "The
synchronizations"): `CLIENT.EXE` 1,848 identical (55.0% of bytes),
`SERVER.DLL` 1,222 (64.1%), `D3D.REN` 246 (29.6%), `SOFT.REN` 219
(22.7%), `IMA.DLL` 69 (86.2%). 12 functions became near (ties and register
choices); the table of `docs/ENGINE.md` gives each one.

Synchronized (2026-12-21) with shogosrc 25dcd08: `CLIENT.EXE` 1,873
identical (57.7% of bytes), `SERVER.DLL` 1,241 (68.4%). The other
binaries do not change. No function is lost: the 4 that the
synchronization made near are identical again (two Blood II forms in
`BLOOD2` blocks, two new tie headers), and 2 of the 12 functions lost
at dced115 are identical again (`docs/ENGINE.md`, "The
synchronizations").

Synchronized (2026-12-21) with shogosrc 619bae6: `CLIENT.EXE` 1,881
identical (58.1% of bytes), `SERVER.DLL` 1,342 (70.5%). No function is
lost: the 7 that the synchronization made near are identical again (two
Blood II forms in `BLOOD2` blocks, four tie headers or tie
declarations). The link lines of `Client.dsp` and `Server.dsp` name the
libraries in the order of the retail images. The scoreboard now counts
the RezMgr and Lith code of `SERVER.DLL` (100 functions), and 28 rows of
`CLIENT.EXE` from the locale tables of the C runtime are not functions
(`progress/CLIENT-screen-exclude.csv`).

Synchronized (2026-12-21) with shogosrc b6bb2d1: `CLIENT.EXE` 1,892
identical (59.9% of bytes), `SERVER.DLL` 1,345 (71.0%). The other
binaries do not change. The new inline `CPacket::GetMsg` of `packet.h`
moved 16 ties: 15 are identical again (new counts, and the new tie
headers `lmessage_b2.h`, `packet_b2.h`, `de_mainworld_b2.h`). One is
lost: `w_TransformWorldModel` (`SERVER.DLL` 0x10007b5d), for 15 new
functions (`docs/ENGINE.md`, "The synchronizations"). shogosrc's new
`ci_CreateColor` is good for Blood II: its `BLOOD2` block is removed.

`build/all.sh` ships our `CLIENT.EXE`, `SERVER.DLL`, `D3D.REN`,
`SOFT.REN`, `SOFTSND.DLL`, `IMA.DLL` and `LAUNCH.DLL`. No engine binary
is INTERIM. `make test` passes with them (both games reach a level,
both dedicated servers host).

`LAUNCH.DLL` is Blood II's form of `src/engine/launch/` (in `#ifdef
BLOOD2` blocks): 28 of 28 functions identical (2026-12-21). Our link is
not incremental, retail's is (`docs/ENGINE.md`, "`LAUNCH.DLL`").

Next: the Blood II forms of the near functions (the packages of
`docs/ENGINE.md`, "After the import"). The Blood II-only functions of
`D3D.REN` (`src/engine-blood2/d3d/`) are in the build in place of
Shogo's forms (2026-12-21).

### 6. launcher

Started. `BLOOD2.EXE` is our project `src/Blood2/Launcher/Launcher.dsp`
(made from shogosrc's launcher; NOLF's launcher is the witness for the
code that Shogo's does not have). `build/build.mk` builds it with
Monolith's libraries `src/lithshared/RegMgr` and `src/lithshared/DibMgr`
(copies of shogosrc's). Its resources are `Blood2.rc`; the art (`res/`)
is the retail `BLOOD2.EXE`'s, committed in `assets/art/launcher/`
(`assets/README.md`, `build/art.py`). All the code is VC5 SP3 (`progress/COMPILERS.md`).
184 of 213 scored functions are byte-identical, 99.0 % of the bytes
(2026-12-20); the one "near" function is `CDib::InitBmp` (one `lea`).
It runs under Wine and shows its dialog. `BLOOD2.EXE` does not load
`LAUNCH.DLL`: only `CLIENT.EXE -launch` loads it (package 5).
`AUTORUN.EXE` is still to do.

### 7. boot

Started. `make test` (`build/test.sh`) runs the game directory that
`make` assembles, in the build container under Xvfb and Wine. It does
four runs, one at a time:

- `build/playtest.sh`: Blood II on its first level (`+runworld
  01_SubwayA`). The game stops on the chapter screen.
- `build/playtest.sh` with `PLAYTEST_GAME=nm`: The Nightmare Levels on
  their first level (`+runworld Worlds_AO\Caleb1_CC_C`). The game plays
  the opening cutscene.
- `build/servertest.sh`: `BLOOD2SV.EXE -GO -CONFIG servertest.cfg` hosts
  `Worlds\Multi\BB_Area15` on UDP port 27888.
- `build/servertest.sh` with `SERVERTEST_GAME=nm`: the same with
  `B2NMSRV.EXE`.

All four pass with our game DLLs and our servers. The engine and the
launcher are the retail ones (`INTERIM`). Each run writes its log and
screenshots in `out/play/<name>/`.

`build/playtest-newgame.txt` is an input script for `playtest.sh`
(`PLAYTEST_SCRIPT=build/playtest-newgame.txt`, world `-`). It starts a
new game from the main menu and walks forward in the first level. It
passes for the two games (in The Nightmare Levels, the opening cutscene
is still playing at its end).

Notes:

- `+runworld` takes a world as the game shell names it: `01_SubwayA`,
  not `Worlds\01_SubwayA` (with that, the game stays on the main menu,
  with the retail DLLs too).
- The server shows its setup wizard, also with `-GO`, unless its
  configuration file gives a service name (`ServiceName`) and at least
  one level (`NumLevels`, `Level0`, ...): `NetStart_GoNoDialogs`.
- `build/env.sh` starts one wineserver for the whole build. Without it,
  a build can stop at its start: two Wine programs that start at the
  same time (`lib.exe` and `cl.exe`) both wait for the wineserver
  without end.

To do: saving and loading, a client that joins the dedicated server,
and the same tests with our engine and launcher (packages 5 and 6).

### 9. modern

What the modern build is to have, besides the fixes in `RETAIL_BUGS.md`
(`docs/MODERN.md` keeps the inventory as items land): widescreen with
modern resolutions, borderless window, unlocked frame rate, FOV, 16x AF
and 8x AA, raw mouse input, XInput, open-source replacements for Smacker
and Miles, the launcher as `BLOOD2Launcher.exe`, 32-bit colour by
default, settings beside the executable, and multiplayer through 333networks.

## Where things are

* `src/` -- the source: `Blood2/` (Monolith's source release, with the
  `RETAIL:` changes), `engine/` (the engine, from `../shogosrc`),
  `engine-blood2/` (Blood II's engine projects and Blood II-only engine
  code), `lithshared/` (Monolith's small libraries), `Shogo/AppHeaders/`,
  `DE_Msg/`, `AutoRun/`, `LTGUIMgr/`, `BareList/`
  (`docs/LICENSE_NOTES.md` tells what is whose).
* `build/` -- the build scripts: `all.sh` (`make`), `build.mk`,
  `compile.sh`, `variant.sh` (`make debug`, `make modern`), `discs.py`
  and `retail.sh` (the retail install), `reference.sh` and `progress.sh`
  (the scoreboard), `test.sh`, `playtest.sh` and `servertest.sh` (`make
  test`).
* `progress/` -- the scoreboard's table, baseline and evidence
  (`progress/README.md`; `progress/targets.py`: what is scored;
  `progress/COMPILERS.md`: what built each binary).
* `docs/` -- `BUILDING.md`, `INSTALL.md`, `PLAN.md`, `ENGINE.md`,
  `MODERN.md`, `RETAIL_BUGS.md`, `CONSOLE.md`, `VARIABLES.md`,
  `LICENSE_NOTES.md`.
* `ext/tools/`, `ext/toolchains/` -- the reconstruction tools and the
  compilers (submodules).
* `isos/` -- your disc images (not committed; `isos/SHA256SUMS` is).

## Open questions

* **The linker revision.** Retail was linked with link 5.10.7287 (the
  row of the exports object; `progress/COMPILERS.md`); we link with
  5.10.7303. Not held, not found.
* **The launcher's library code.** Answered (package 6): `BLOOD2.EXE`
  has no Visual C++ 4.x code. It does not link Shogo's `CRegMgr32` (VC
  4.x) or its music manager; its `CRegMgr`, `CDibMgr`, `CDib` and
  `CDibPal` are VC5 SP3, as Shogo's (`progress/COMPILERS.md`).
* **The unidentified runs** between the runtime runs of `SERVER.DLL`
  (0x1003d3b0..0x100406e0) and `SOFTSND.DLL` (0x1000ea0c..0x10010c40).
  Answered: they are Monolith's libraries (RezMgr and Lith in
  `SERVER.DLL`; StdLith and DSndMgr in `SOFTSND.DLL`), as in Shogo.
  See `docs/ENGINE.md`.
* **The CD check.** The launcher asks for *The Nightmare Levels'* disc
  ("Please insert the Blood2: Nightmares CD-ROM into the drive."). The
  boot package needs a way past it under Wine (the disc image, or the
  modern build without it).
* **The movies** (`MOVIES\` on the Blood II disc) are installed only by a
  "Custom" install, which `make retail` does not do. The boot package
  decides if the game needs them.
* **`GameSpyMgr.lib`** in the dedicated servers and the game: the GameSpy
  code is to be placed as `middleware` if it is GameSpy's SDK.
