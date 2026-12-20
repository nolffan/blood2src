# The Blood II changes to the shared engine source

This directory holds the Blood II changes to the engine source of
`../shogosrc` (`src/engine/`). It is a staging directory. At the import
(`docs/PLAN.md`, package 5), splice each fragment into its host file,
then remove the fragment.

Do not copy shogosrc's files or headers into this directory. A
fragment includes nothing: the host file gives the includes.

## The layout

| Directory | Content |
|---|---|
| `shared/` | Fragments for the files that `CLIENT.EXE` and `SERVER.DLL` both compile (shogosrc's `src/engine/shared/`). |
| `client/` | Fragments for the files of `CLIENT.EXE` only (shogosrc's `src/engine/client/`). Empty now. |
| `inc/` | Extra declarations (`b2_*.h`), each with its proof. Empty now. |

A fragment has the name of its host file and `_b2` (for example
`moveobject_b2.cpp` for `moveobject.cpp`). Its first comment gives the
host file, the place in the host file, the retail addresses and the
evidence.

## The fragment format

After the first comment, a fragment is a list of sections. Each section
starts with a line `//@ <command>`:

| Command | Effect |
|---|---|
| `//@ prepend` | Put the text before the first `#include` of the host file. |
| `//@ append` | Put the text at the end of the host file. |
| `//@ replace <name>` | Replace the definition of `<name>` in the host file (from its first line to the first `}` at column 0 after it). |

The script `splice.py` does this (the scratch scripts of this package,
`out/scratch/engine-client/`, not in the repository).

## The fragments

| Fragment | Change | Effect (`msvc-5.00-7303`, against shogosrc's source as it is) |
|---|---|---|
| `shared/moveobject_b2.cpp` | `HasWorldModel` gives a `DBOOL`, not a `BOOL`. A source change. | `CLIENT.EXE`: 4 more identical functions (1,098 bytes). `SERVER.DLL`: 3 more (394 bytes). |
| `shared/localdriver_b2.cpp` | `#pragma optimize("", on)` at the end of the file. | `CLIENT.EXE` and `SERVER.DLL`: `CLocalDriver::GetPacket` identical (204 and 185 bytes). |
| `shared/de_objects_b2.cpp` | 18 unused declarations before the includes (a tie). | `CLIENT.EXE`: `MatMul` (0x41d2d0, 716 bytes) identical. `SERVER.DLL`: no change. |
| `shared/impl_common_b2.cpp` | 11 unused declarations before the includes, server build only (a tie). | `SERVER.DLL`: `ic_UncompressSuperRotation` (0x10010095, 194 bytes) identical. `CLIENT.EXE`: no change. |

No fragment makes a function different that was identical before.

## Before the import

The tie counts (`de_objects_b2.cpp`, `impl_common_b2.cpp`) come from
shogosrc's files as they are now (2026-12-20). If shogosrc changes a
host file, the count can become incorrect. Do the test again at the
import (`progress/COMPILERS.md`, "Ties").
