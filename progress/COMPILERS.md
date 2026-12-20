# What built each binary

This file gives the toolchain of each retail binary. The evidence is the
Rich header of each image (`ext/tools/richhdr.py`), the linker version in
its PE header, and the static libraries that `ext/tools/libscan.py` finds
in it. The toolchains are in `ext/toolchains/` (`ext/toolchains/README.md`).

A Rich header row is a tool, its build number and a count of objects. A
Rich header records only the tools that write a `@comp.id`. Visual C++ 6.0
was the first compiler to write one. Thus objects of Visual C++ 5.0 (and of
older compilers, of MASM before 6.13, and of Intel C/C++) show as "objects
without `@comp.id`" (tool 0, build 0).

## Summary

| Binary | Link date | Objects without `@comp.id` | Linker (Rich row; PE header) | Toolchain | Status |
|---|---|--:|---|---|---|
| `CLIENT.EXE` | 1999-02-24 | 507 | none; 5.10 | `msvc-5.00-7303` | Provisional |
| `SERVER.DLL` | 1999-02-24 | 426 | 5.10.**7287**; 5.10 | `msvc-5.00-7303` | Provisional |
| `D3D.REN` | 1999-02-24 | 261 | 5.10.7287; 5.10 | `msvc-5.00-7303` (or Intel C/C++: see below) | Provisional |
| `SOFT.REN` | 1999-02-24 | 276 | 5.10.7287; 5.10 | `msvc-5.00-7303` (or Intel C/C++) | Provisional |
| `SOFTSND.DLL` | 1998-10-30 | 258 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Provisional |
| `IMA.DLL` | 1998-10-08 | 189 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Provisional |
| `LAUNCH.DLL` | 1998-09-13 | 210 | 5.10.7287; 5.10 | `msvc-5.00-7303`, Debug | Provisional |
| `DE_MSG.DLL` | 1999-01-06 | 92 | none; 5.10 | `msvc-5.00-7303` | Provisional |
| `BLOOD2.EXE` | 1999-02-25 | 676 | none; 5.10 | `msvc-5.00-7303` + VC5's MFC (**not held**) | Needed |
| `BLOOD2SV.EXE` | 1999-02-20 | 889 | none; 5.10 | `msvc-5.00-7303` + VC5's MFC (**not held**) | Needed |
| `B2NMSRV.EXE` | 1999-02-20 | 889 | none; 5.10 | `msvc-5.00-7303` + VC5's MFC (**not held**) | Needed |
| `AUTORUN.EXE` | 1998-10-07 | 583 | none; 5.10 | `msvc-5.00-7303` + VC5's MFC (**not held**) | Needed |
| `CShell.dll`, `NMCShell.dll` | 1999-02-27 | 456 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Provisional |
| `Object.lto` | 1999-02-26 | 369 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Provisional |
| `NMObject.lto` | 1999-02-26 | 370 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Provisional |
| `CRes.dll`, `SRes.dll`, `NMCRes.dll`, `NMSRes.dll` | 1999-02-24 | 0 | none; 5.10 | `msvc-5.00-7303` (`rc`, `cvtres`, `link`) | Provisional |

Every image also has a row of `cvtres` 5.00.1668 (the resources), except
`LAUNCH.DLL`, `IMA.DLL` and `SOFTSND.DLL`, which have no resources.
`CLIENT.EXE`, `SERVER.DLL`, `D3D.REN`, `SOFT.REN` and `SOFTSND.DLL` also
have rows of `linker` 5.12.8034 (import libraries: see "The import
libraries" below).

"Provisional" means that the evidence names the toolchain, and no function
has been compiled with it yet. A row becomes "proven" when the build
matches functions with it. "Needed" means that a part of the toolchain is
not in `ext/toolchains/`.

Not scored: `SMACKW32.DLL` (RAD), `MSS32.DLL` and the Miles providers
(RAD; cl 12.00.8168, Visual C++ 6.0), and the Interactive Music
Architecture runtime (`IMUSIC25.DLL`, `MSYNTH25.DLL`, `AM18.DLL`,
`IMRT*.DLL`; Microsoft, no Rich header).

## The compiler: Visual C++ 5.0

* No image has a row of a compiler. Every one of Monolith's objects is
  without `@comp.id`: the compiler is older than Visual C++ 6.0.
* Every image has linker version 5.10 in its PE header: the linker of
  Visual C++ 5.0 with a service pack (Visual Studio 97 SP1 or later; the
  first release of Visual C++ 5.0 has link 5.00).
* `ext/tools/libscan.py` finds hundreds of unique functions of
  `msvc-5.00-7303`'s `libcmt.lib` in each image (`targets.py`), in one
  block after the image's own code: the C runtime of Visual C++ 5.0.
* The source release's project files are Visual C++ 5.0 projects
  (`# Microsoft Developer Studio Generated Build File, Format Version 5.00`, in
  `../blood2`).

## The linker revision: 5.10.7287 (a gap)

Where the linker writes a row for itself, it is `linker` 5.10 build
**7287**. `ext/toolchains/` has only `msvc-5.00-7303`: Visual C++ 5.0 with
Visual Studio 97 Service Pack 3 (c2.exe 11.00.7303, link 5.10.7303).
Build 7287 is older than SP3: probably the linker of Service Pack 1 or 2.
The compiler of the same service pack can generate code that is different
from SP3's. Thus:

* Start with `msvc-5.00-7303`. If its code does not match, the compiler of
  build 7287's service pack is necessary. It is not held: find it (a
  Visual Studio 97 SP1 or SP2 patch, or a Visual C++ 5.0 release with that
  linker), and add it to `ext/toolchains/`. *Shogo* (`../shogosrc`), on
  the same engine generation, has the same question.
* The linker build changes only the Rich header row and possibly the
  layout. A link with link 5.10.7303 can differ from the retail image in
  the row (7303 for 7287) and nothing else. That is to be checked.

Some images have no row for the linker (`CLIENT.EXE`, `DE_MSG.DLL`, the
MFC images, the resource DLLs). Their PE header still gives linker 5.10.
Why the row is not there is not known. Possibly these images were linked
by a different revision of the 5.10 linker.

## The import libraries

* `linker` 5.12.8034 (x3 to x5): the import libraries of the Platform SDK
  of Visual C++ 6.0 (`kernel32.lib`, `user32.lib`, ...). A Visual C++ 5.0
  link that uses these libraries is a Visual C++ 5.0 installation with a
  newer Platform SDK.
* `CLIENT.EXE` has three rows of `link/lib` 6.00.8168 (import descriptors)
  and sixty `Import0` rows. They are the import library of `MSS32.DLL`
  (`mss32.lib`), which RAD made with Visual C++ 6.0: `MSS32.DLL` itself is
  cl 12.00.8168. `BLOOD2.EXE` imports `MSS32.DLL` too, but has no such
  rows.

## The renderers

`D3D.REN` and `SOFT.REN` have sections `.data1` and `CONST`, which a
Visual C++ compiler does not make. NOLF's renderer (nolfsrc) was proved to
be Intel C/C++ 4.0, which writes no `@comp.id` either. `ext/toolchains/`
has `icl-2.4` and `icl-4.0`. Which compiler (or which hand-written
assembly) made these sections is to be found. `CLIENT.EXE` has no such
sections.

## `LAUNCH.DLL`

A Debug build: its CodeView data names
`C:\Proj\Blood2\Source\LaunchDLL\Debug\Launch.pdb`, and its runtime is
`libcmtd.lib` (261 unique hits, against 25 for `libcmt.lib`). It is
Blood II's own launcher DLL, older (September 1998) than the one that NOLF
and AvP2 ship.

## MFC

`BLOOD2.EXE`, `BLOOD2SV.EXE`, `B2NMSRV.EXE` and `AUTORUN.EXE` link MFC 4.2
statically (`nafxcw.lib`: their imports of `WINSPOOL.DRV`, `comdlg32.dll`,
`oledlg.dll`, ...). `msvc-5.00-7303` has no MFC. VC6 RTM's `nafxcw.lib`
(`msvc-6.00-8168`) finds 154 to 360 unique MFC functions in them, but VC5's
MFC is a different build of MFC 4.2. Add Visual C++ 5.0's MFC (`MFC\LIB`,
`MFC\INCLUDE`, `MFC\SRC` of the same service pack) to `ext/toolchains/`
before these four are built.
