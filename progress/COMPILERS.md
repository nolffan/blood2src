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
| `BLOOD2.EXE` | 1999-02-25 | 676 | none; 5.10 | `msvc-5.00-7303` with its MFC | Provisional |
| `BLOOD2SV.EXE` | 1999-02-20 | 889 | none; 5.10 | `msvc-5.00-7303` with its MFC | Proven |
| `B2NMSRV.EXE` | 1999-02-20 | 889 | none; 5.10 | `msvc-5.00-7303` with its MFC | Proven |
| `AUTORUN.EXE` | 1998-10-07 | 583 | none; 5.10 | `msvc-5.00-7303` with its MFC | Provisional |
| `CShell.dll`, `NMCShell.dll` | 1999-02-27 | 456 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Proven |
| `Object.lto` | 1999-02-26 | 369 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Proven |
| `NMObject.lto` | 1999-02-26 | 370 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Proven |
| `CRes.dll`, `SRes.dll`, `NMCRes.dll`, `NMSRes.dll` | 1999-02-24 | 0 | none; 5.10 | `msvc-5.00-7303` (`cvtres`, `link`), `rc` of `msvc-6.00-9782` | Proven |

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

## The compiler revision: Visual C++ 5.0 SP3 (proven for the game)

The game DLLs and the dedicated servers were built from the source
release with three compilers, with the release's own flags and no change
to the source (2026-12-20):

| Compiler | `CShell.dll` | `Object.lto` | `BLOOD2SV.EXE` | All scored code |
|---|--:|--:|--:|--:|
| `msvc-5.00-7303` (VC5 SP3) | 93.1 % | 93.4 % | 98.0 % | 66.2 % |
| `msvc-6.00-8168-c1xx7307` (VC6 RTM with VC5 SP3's C++ front end, `/D_MSC_VER=1100`: Shogo 2.2's compiler) | 60.8 % | 33.0 % | 17.4 % | 32.2 % |
| `msvc-6.00-8168` (VC6 RTM) | 58.3 % | 15.9 % | 17.4 % | 25.2 % |

Thus Blood II 2.1 is Visual C++ 5.0 throughout, front end and back end.
No object of a Blood II image has a `@comp.id`, and a VC5 compiler writes
none; Shogo 2.2's objects have the row "C" 8168 of the hybrid compiler.
`msvc-5.00-7303` is the build's compiler. If a function is different only
because of the compiler revision, it is a question for a VC5 compiler
older than SP3 (none is held).

## The linker: link 5.10.7287 (not held)

The row `Linker510` build 7287 (x1) is not the linker's own row. It is
the row of the exports object (`.exp`) that the linker makes for a DLL
with exports: a DLL with one export, linked with link 5.10.7303, has the
row `Linker510` build 7303 x1 (the scaffolding session tested this). Thus
an image without that row (`CLIENT.EXE`, `DE_MSG.DLL`, the MFC images,
the resource DLLs) has no exports, and is not evidence of a different
linker. Possibly every image was linked with link 5.10.7287. That linker
is not in `ext/toolchains/`, and no copy of it was found
(`ext/toolchains/README.md`, "Wanted: link 5.10.7287"). The build links
with link 5.10.7303. The code that it places is the same: the linker does
not change the code of a function.

## The import libraries

* `linker` 5.12.8034 (x3 to x5): the import libraries of the DirectX 6.0
  SDK (`ddraw.lib`, `dsound.lib`, `dplayx.lib`, `d3dim.lib` are lib 5.12
  build 8034; `ext/toolchains/dxsdk-6.0`). The release's readme also asks
  for the DirectX 6 SDK (`dplobby.h`). The build puts `dxsdk-6.0` first on
  the include and library paths.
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
`oledlg.dll`, ...). `msvc-5.00-7303/MFC` is MFC 4.2 with the libraries of
Visual Studio 97 SP3. Of the MFC builds that were tried, SP3's
`nafxcw.lib` places the most functions in Shogo's and Blood II's
launchers and servers. The two dedicated servers, built with it, are 98 %
byte-identical.

## The resource compiler

`msvc-5.00-7303` has no `rc.exe`. rc writes no Rich row, and the build
uses VC6 SP6's (`msvc-6.00-9782`), as our other projects do. With it, each
of the four resource DLLs is byte-identical to retail but for the PE
time stamp. `cvtres` is VC5's 5.00.1668, which every image's Rich header
gives.
