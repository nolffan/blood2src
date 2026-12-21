# The Blood II side of the shared engine

The engine source is shogosrc's (`src/engine/`, imported as it is:
`docs/PLAN.md`, package 5). This directory holds what Blood II's build
adds to it. Do not copy shogosrc's files into this directory.

## The layout

| Directory | Content |
|---|---|
| `projects/` | Blood II's project files of the engine (`build/Engine.dsw`, `build/EngineDebug.dsw`). Each one names its sources in `src/engine/` and gives Blood II's compiler and flags. |
| `shared/` | Headers that a project gives to one compile of a shared file with `/FI` (a tie of the declaration count). |
| `d3d/` | Staging files of the Blood II-only functions of `D3D.REN` (`docs/ENGINE.md`, "The staging files"). Not in the build yet: `D3D.REN` has Shogo's form of these functions for now. |

## The projects

| Project | Binary | Compiler and flags | Sources |
|---|---|---|---|
| `Client` | `CLIENT.EXE` | `msvc-5.00-7303`, `/O2 /G5` | `src/engine/client`, `src/engine/shared` |
| `Server` | `SERVER.DLL` | `msvc-5.00-7303`, `/O1 /G5` | `src/engine/server`, `src/engine/shared` |
| `D3DRen` | `D3D.REN` | `icl-3.0`, `/O1` and the per-file flags of shogosrc's `d3d.dsp` | `src/engine/d3d` |
| `SoftRen` | `SOFT.REN` | `icl-3.0`, `/O2` and the per-file flags of `soft.dsp` | `src/engine/soft` |
| `SoftSnd` | `SOFTSND.DLL` | `msvc-5.00-7303`, `/O2` | `src/engine/softsnd` |
| `IMA` | `IMA.DLL` | `msvc-5.00-7303`, `/O2` | `src/engine/ima` |
| `Launch` | `LAUNCH.DLL` | `msvc-5.00-7303`, Debug (`/Od /Z7`, `libcmtd.lib`, an incremental link) | `src/engine/launch` |

Each project defines `BLOOD2`. The libraries are shogosrc's projects as
they are (`src/engine/lib/`, `src/lithshared/`).

## How Blood II changes a shared function

A change for Blood II must not change Shogo's build of the same file:

* A source change goes in an `#ifdef BLOOD2` block. Put it so that each
  line of code after it keeps its line number (remove the same count of
  blank or comment lines): VC5 orders some inline functions by the size
  of the line-number data (`progress/COMPILERS.md`, "Ties: the line
  layout"). At the end of a file, no line moves.
* Declarations before the includes (a tie of the declaration count) go
  in a header of `shared/`, which the project gives to that one compile
  with `/FI`. The shared source does not change.

The changes that are in the build now:

| Change | Where | Effect (`docs/ENGINE.md`, "The Blood II changes found") |
|---|---|---|
| `HasWorldModel` gives a `DBOOL`, not a `BOOL` | `src/engine/shared/moveobject.cpp`, `#ifdef BLOOD2` | `CLIENT.EXE`: 4 functions; `SERVER.DLL`: 3 |
| `#pragma optimize("", on)` at the end of the file | `src/engine/shared/localdriver.cpp`, `#ifdef BLOOD2` | `CLocalDriver::GetPacket` in both binaries |
| 18 declarations before the includes | `shared/de_objects_b2.h`, `/FI` in `Client` and `Server` | `MatMul` (Client 0x41d2d0) |
| 11 declarations before the includes, server only | `shared/impl_common_b2.h`, `/FI` in `Server` | `ic_UncompressSuperRotation` (server 0x10010095) |

The two tie counts came from shogosrc's files of 2026-12-20. If
shogosrc changes a host file, do the test again
(`progress/COMPILERS.md`, "Ties").
