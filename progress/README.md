# progress/ -- how much of the build is byte-identical to the retail game

The legacy build must compile to exactly the machine code of the retail
game: *Blood II: The Chosen* 2.1 with *The Nightmare Levels*, both sets
of game DLLs.
This directory holds the record of the work, the description of what is
scored, and the evidence that the scoring needs. The scoreboard writes
the table in the top-level `README.md` from it.

```sh
make                       # build (the scoring reads its output)
make progress              # score it; fails on a regression
make progress-update       # record the score here and in README.md
make progress-ci           # the check without the retail game
```

The tools are in `ext/tools/` (`progress.py`, `ratchet.py`, ...). The
walk-through is `ext/tools/guides/14_progress.md`.

## What is scored

`targets.py` gives each shipped binary, where its own code is, and where
our build of it is. `ext/tools/progress.py` and `ext/tools/ratchet.py`
know no binary by name. To add a binary, add it in `targets.py`, with the
evidence for its ranges.

| Binary | Compared against | Our side |
|---|---|---|
| the engine (`CLIENT.EXE`, `SERVER.DLL`, `D3D.REN`, `SOFT.REN`, `SOFTSND.DLL`, `IMA.DLL`, `LAUNCH.DLL`, `DE_MSG.DLL`), the launcher `BLOOD2.EXE`, the dedicated servers `BLOOD2SV.EXE` and `B2NMSRV.EXE`, `AUTORUN.EXE`, and the two sets of game DLLs (`CShell.dll`, `Object.lto`, `CRes.dll`, `SRes.dll`, and *The Nightmare Levels'* `NMCShell.dll`, `NMObject.lto`, `NMCRes.dll`, `NMSRes.dll`) | the retail binaries, copied from the installed game into `out/reference/` (`build/reference.sh`; the game DLLs out of `BLOOD2P2.REZ` and `BLOOD2NM.REZ`) and checked against `reference.sha256` | the image that the build makes, and each object and library of ours that its link reads (the response file beside the image). A binary with no build yet scores as all unwritten, and is counted |

The retail images have no symbols. Thus the scoreboard finds their
functions from the code (call targets, vtables, callbacks, exports, ...)
and searches for each of our compiled functions in the image. A function
is **identical** when our bytes are the retail bytes at all locations,
except where the linker writes an address (relocations).

Each retail function gets one status (`out/progress/functions.csv`):

| Status | Meaning |
|---|---|
| `identical` | our code is the retail code, relocations aside |
| `near` | we have the function, but the bytes are different |
| `small` | we have it, but it is almost all relocations: reconstructed, not verified |
| `attempted` | no match, but the source cites the address |
| `todo` | we have no code for it yet |
| `crt` | outside the binary's own code (`app` in `targets.py`): the static C runtime and C++ library, the import thunks. Listed, not counted |
| `middleware` | third-party code inside the binary's own code. Listed, not counted |

Three more statuses are for functions of OURS. They are not counted:

| Status | Meaning |
|---|---|
| `unplaced` | written and linked, but no shipped function is placed for it |
| `unlinked` | compiled, but our link does not use it |
| `driver` | emitted only by a scoring driver (none here) |

The bars in `README.md` are identical bytes divided by all counted bytes.

### What is not counted

* **The C runtime and MFC.** Every scored binary links the C runtime
  statically (`libcmt.lib`; `libcmtd.lib` in `LAUNCH.DLL`, a Debug
  build), and the launcher, the two dedicated servers and `AUTORUN.EXE`
  link MFC statically (`nafxcw.lib`). `targets.py` gives the boundary of
  each binary and how it was found (`ext/tools/libscan.py`). Each boundary
  is provisional until our `.map` gives it.
* **The resource DLLs.** `DE_MSG.DLL`, `CRes.dll`, `SRes.dll`, `NMCRes.dll`
  and `NMSRes.dll` are scored by their resources, and are not in the
  total. `DE_MSG.DLL` has no code of its own: all its code is the C
  runtime.
* **Third-party DLLs** are not scored: Smacker (`SMACKW32.DLL`), Miles
  (`MSS32.DLL`, `MSS16.DLL`, `MSSB16.TSK` and the `*.M3D` providers), and
  the Interactive Music Architecture runtime (`IMUSIC25.DLL`,
  `MSYNTH25.DLL`, `AM18.DLL`, `IMRT*.DLL`).
* **`BLOOD2.ICD`**, the program of *Blood II*'s SafeDisc-wrapped European
  launcher, is not scored. The install keeps it, but *The Nightmare
  Levels'* unprotected `BLOOD2.EXE` replaces the wrapper that loads it.

## The files

| File | What it is |
|---|---|
| `targets.py` | the scored binaries and their regions, with the evidence |
| `COMPILERS.md` | the toolchain of each binary, from its Rich header |
| `identical.txt` | each function verified identical (`target<TAB>function`); `make progress` fails if one stops matching |
| `summary.json` | the figures of the recorded run, from which `README.md`'s table is made |
| `reference.sha256` | the retail images that are scored |
| `hashes/` | what `make progress-ci` checks against, without the retail game |
| `evidence.json` | what the recorded run used (the retail images, the builds, the toolchains) |

## The first baseline

The first baseline has no build: 15,400 functions, all unwritten, in
3,716,902 bytes of counted code (the 15 images with code), and 380
resources in the five resource DLLs.
