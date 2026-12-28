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
| `CLIENT.EXE` | 1999-02-24 | 507 | none; 5.10 | `msvc-5.00-7303` | Proven: `/O2`, probably `/G5` (see "The engine") |
| `SERVER.DLL` | 1999-02-24 | 426 | 5.10.**7287**; 5.10 | `msvc-5.00-7303` | Proven: `/O1`, probably `/G5` (see "The engine") |
| `D3D.REN` | 1999-02-24 | 261 | 5.10.7287; 5.10 | Intel C/C++ 3.0 (`icl-3.0`), `/O1` and the per-file flags of shogosrc's `d3d.dsp` | Proven (see "The renderers"); `icl-3.0` is Needed |
| `SOFT.REN` | 1999-02-24 | 276 | 5.10.7287; 5.10 | Intel C/C++ 3.0 (`icl-3.0`), `/O2 /Qvc5` and the per-file flags of `SoftRen.dsp` | Proven (see "The renderers"; 223 functions identical) |
| `SOFTSND.DLL` | 1998-10-30 | 258 | 5.10.7287; 5.10 | `msvc-5.00-7303` | Proven (see "The engine") |
| `IMA.DLL` | 1998-10-08 | 189 | 5.10.7287; 5.10 | `msvc-5.00-7303`, `/O2` | Proven (67 of 77 functions identical with shogosrc's `ima.cpp`) |
| `LAUNCH.DLL` | 1998-09-13 | 210 | 5.10.7287; 5.10 | `msvc-5.00-7303`, Debug (`/Od /Z7`), an incremental link | Proven (28 of 28 functions identical; our link is not incremental) |
| `DE_MSG.DLL` | 1999-01-06 | 92 | none; 5.10 | `msvc-5.00-7303` (`cl`, `cvtres`, `link`, `libcmt.lib`), `rc` of `msvc-6.00-9782` | Proven |
| `BLOOD2.EXE` | 1999-02-25 | 676 | none; 5.10 | `msvc-5.00-7303` with its MFC (also Monolith's libraries) | Proven |
| `BLOOD2SV.EXE` | 1999-02-20 | 889 | none; 5.10 | `msvc-5.00-7303` with its MFC | Proven |
| `B2NMSRV.EXE` | 1999-02-20 | 889 | none; 5.10 | `msvc-5.00-7303` with its MFC | Proven |
| `AUTORUN.EXE` | 1998-10-07 | 583 | none; 5.10 | `msvc-5.00-7303` with its MFC (app code proven; see below) | Provisional |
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
`msvc-5.00-7303` is the build's compiler.

The older VC5 compilers do not make more functions identical. VS97 SP2
(`msvc-5.00-7153`) compiles `Object.lto`'s sources to the same code as
SP3. RTM (`msvc-5.00-7022`), and RTM's front end with SP3's back end,
make a few functions identical and many more different; SP3 is better in
every object. VS97 SP1 has no compiler (2026-12-20).

### Ties: the count of declarations

Some functions in `Object.lto` (most of them AI states that use
`VEC_DIST(m_MoveObj.GetPos(), ...)`) were different only in order: which
of two equal operands loads first, and which stack slots six vector
temporaries get. No change to the source of these functions changed the
order. VC5 breaks these ties by the count of declarations in the
translation unit: unused `extern int` declarations after the includes
(and for some files before them) make the functions identical. File
name, path length, environment size, a precompiled header and the count
of temporaries do not change the order. VC6 (8168, 8447) does not show
this. See `ext/tools/guides/23_declaration_count.md`.

Thus the shipped objects came from translation units with more
declarations than the source release has: a different header, or a
different version of the file. We cannot know which declarations they
were. The build puts unused declarations (`blood2src_pad<n>`, and
`blood2src_pre<n>` before the includes) in each of these files, with a
`RETAIL:` comment. The counts were found by a search over 0 to 31
declarations, scored against both `Object.lto` and `NMObject.lto`,
because one count must make both builds of a file retail's. The
LTGUIMgr.lib sources that we wrote (`src/LTGUIMgr/`) use the same method
in two files.

An example of the effect on the layout: retail's `Script.obj` and
`AI_Mgr.obj` have different copies of `CDynArray<T>::Grow` (the operands
of `m_nArraySize + m_nGrowBy` load in the other order). Without the
declarations, our two copies were the same, the linker folded them
(`/OPT:ICF`), and each function after `AI_Mgr.obj` was 0x90 bytes from
its retail address.

The precompiled header (`/YX`) state also changes the code. The
project's files compile in one chain that shares one `.pch`. A `.pch`
that a previous build left gives other code than a clean chain, so each
chain starts from no `.pch` (`PCH_RESET_<obj>` in `build/build.mk`). The
declarations before the includes of `behemoth.cpp` make the `.pch` that
it writes hold almost nothing. All the files after it in the chain then
compile as they do without a `.pch`, which is how retail's compiled.

The count does not act only at one point. In `AI_Mgr.cpp`, different
functions need different counts, and declarations that are put after a
function can change that function. Thus one block of declarations
cannot make all of this file's functions identical.

### Ties: the line layout

The order of the inline functions that VC5 writes at the end of an
object (the COMDAT sections) changes with the size of the line-number
data of the translation unit. This is a different tie from the
declaration count above. Tests on `SFXMgr.cpp` (`CShell.dll`, 2026-12-20):

* Each source line that has a statement adds a record. A line with
  only a comment, or a blank line, adds no record. Many statements on
  one line add one record.
* A record for a line number of 128 or more is larger. Blank lines
  thus change the order only if they move lines with statements from
  below 128 to 128 or more. After the first 128 lines, blank lines have
  no effect. `#line 200` at the top has the same effect as blank lines
  that move all lines past 127. Line numbers of 65536 or more change
  much more of the object.
* The order does not change at each step. It changes only at some
  totals. In `SFXMgr.cpp`, 7 blank lines before line 121 changed the
  order, 14 changed it again, and blank lines before `Init` changed it
  when the first statement of `Init` came to line 128.
* Empty statements (`;`, one on each line) add records and make no
  code. Thus they move the total in small steps. 96 of them at the
  start of `CreateSFX` give retail's order of `??_GCMarkSFX`,
  `??0CBaseLineSystemFX`, `??0CPickupObjectFX` and `??0CFlashlightFX`
  (72 to about 150 give it). The add-on build has more statements (the
  `_ADD_ON` cases), and already had retail's order.
* The declaration count, the order of the includes, the precompiled
  header and `/Zm` did not change this order.

The line layout did not change the code of a function in these tests:
`CLTGUIFadeColorCtrl::GetCurrentColor` (blank lines, empty statements,
`#line`) and `Fanatic::AI_STATE_Escape_RunAway`, `CWeapon::
UpdateMuzzleFlash`, `CPlayerObj::HandleMovement` (blank lines, empty
statements) stayed the same. Use the line layout for the order of
inline functions in an object, and the declaration count for ties in
the code of a function.

### Ties: where to put the declarations

Declarations in three places have different effects. Search all three:

* Before the function, and at the end of the file. A function gets its
  ties from the count before it and from the count in all the file. A
  grid of the two counts (0 to 15 each) found a pair that makes
  `AI_STATE_Escape_RunAway` retail's in `Fanatic.cpp` (5 and 11) and in
  `CivilianAI.cpp` (9 and 3), in both builds. A count at one place only
  did not find one. In the add-on builds of `IshmaelAI.cpp` and
  `IshmaelREV.cpp`, only the sum was important: each pair with 7 or more
  before `AI_STATE_AttackClose` and a sum of 22 made it and
  `AI_STATE_AttackFar` retail's.
* Before the includes. These also change the numbers of the symbols of
  the headers. `CWeapon::UpdateMuzzleFlash` (operand order) did not
  change with any count after the includes (256 pairs), but 44 to 48
  before the includes make it retail's. `CPlayerObj::HandleMovement`
  needs 130 to 240 there (0 to 120 do not change it). Thus also try
  large counts before the includes. 48 before the includes made
  `TheHandAI.cpp`, `AncientOneTentacle.cpp`, `DeathShroud.cpp` and
  `GabriellaAI.cpp` retail's in both builds. Possibly the retail files
  included one more header first. Start a search with 48. Other files needed other counts there:
  `ObjectUtilities.cpp` 4, 20 or 36 (the result repeats every 16),
  `GameProjectiles.cpp` 180 to 200.
* If no count fixes both builds, put the declarations in `#ifdef
  _ADD_ON` or `#ifndef _ADD_ON`: the two builds came from different
  translation units.
* Unused local variables in the function have the same effect as
  declarations at that place.

Score each candidate at the function's retail address, and compile it
like the build: with the `.pch` that the chain has at that file (not a
new one). A compile without the chain's `.pch` can give other ties.

Then score the full link with `make progress` before you record the
count. A change to the first file of a chain (`AI_Mgr.cpp`) changes the
`.pch` of all the files after it, and a function that becomes the same
as a function in another file is folded into it at link time
(`/OPT:ICF`). Two counts that were correct at their retail addresses
were not correct in the link, and we removed them:

* `GabriellaREV.cpp`, 7 before the includes (base build only). With the
  AI_Mgr declarations, `AI_STATE_AttackClose`, `AI_STATE_AttackFar` and
  `AI_STATE_Escape_RunAway` were no longer retail's, and the linker
  folded `AI_STATE_AttackFar` into `GabriellaAI.cpp`'s.
* `OpheliaREV.cpp`, 48 before the includes (add-on build only). The
  linker folded `AI_STATE_Escape_RunAway` into another copy, and the
  constructor was no longer retail's.

`CLTGUIFadeColorCtrl::GetCurrentColor` (`CShell.dll` 0x10094dc0, 15
bytes) did not become retail's: declarations, blank lines, empty
statements, `#line`, six forms of its source and some compiler options
gave only two different results, and neither is retail's. The add-on
build of `GabriellaREV.cpp` (`AI_STATE_AttackClose`,
`AI_STATE_Escape_RunAway`) did not become retail's with 0 to 250
declarations before the includes or with a grid of 0 to 15 before
`AI_STATE_AttackClose` and 0 to 15 at the end of the file.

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

The linker sorts the functions that it folds (`/OPT:ICF`) with the C
runtime's `qsort`, and keeps the first of each group of identical
functions. Wine's `msvcrt.dll` sorts equal elements in a different order,
so under Wine the linker kept copies that retail did not keep. Every link
and lib loads Microsoft's `msvcrt.dll` from beside `link.exe`
(`WINEDLLOVERRIDES=msvcrt=n`, `build/build.mk`).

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

## The engine (`CLIENT.EXE`, `SERVER.DLL`, `SOFTSND.DLL`)

Test (engine survey, 2026-12, `docs/ENGINE.md`): compile the engine
sources of `../shogosrc` with two toolchains, then compare each object
with `exematch` against Blood II and against Shogo. Shogo's own engine
build uses the hybrid `msvc-6.00-8168-c1xx7307` (the VC6 back end, with
`/D_MSC_VER=1100`). Flags: `/O2` and `LT_CLIENT_BUILD` for the client,
`/O1` and `LT_SERVER_BUILD` for the server.

| Objects | Blood II `SERVER.DLL` | Shogo `server.dll` | Blood II `CLIENT.EXE` | Shogo `Client.exe` |
|---|--:|--:|--:|--:|
| `msvc-5.00-7303` | 1269 | 912 | 1736 | 1008 |
| `msvc-5.00-7303`, `/G5` | 1270 | - | 1738 | - |
| hybrid (shogosrc's own objects) | 906 | 1376 | 990 | 1906 |

(The numbers count identical functions.)

* The engine of Blood II is Visual C++ 5.0 SP3, not the hybrid. Shogo's
  engine is the hybrid. Thus a function that is identical in shogosrc
  gives different code in Blood II when its source is the same. About
  1030 of Blood II's engine functions are such functions (see
  `docs/ENGINE.md`, class "a2").
* `/G5` adds three functions and loses none: `quat_ConvertFromMatrix`
  (`SERVER.DLL` 0x1000f670), `quat_ConvertToMatrix` (`CLIENT.EXE`
  0x444ca0) and `CSoundMgr::GetReverbProperties` (`CLIENT.EXE`
  0x463610). Use `/G5`. The Blood II game code (`CShell.dll`,
  `Object.lto`) does not use `/G5`; the engine is a different project.
* `SOFTSND.DLL`: shogosrc's `SoftSnd` objects (`msvc-5.00-7303`) give 39
  identical functions in Blood II and 52 in Shogo. The differences are
  changes in the source (`docs/ENGINE.md`).
* `D3D.REN`: shogosrc's `icl-2.4` objects give 100 identical functions in
  Blood II (251 in Shogo). This proves `icl-2.4` for `D3D.REN`.
* The application ranges in `build/targets.py` include Monolith's
  libraries. `CLIENT.EXE`: StdLith from 0x4686c0, RezMgr from 0x468fa0,
  Lith from 0x46b310, before `libcmt`; the engine ends at about 0x4683c0.
  `SERVER.DLL`: the engine ends at 0x1002bc6e, and StdLith starts at
  0x1002bc70. `D3D.REN`: the engine ends at 0x10041070, and StdLith
  starts at 0x10041080.

## The renderers

`D3D.REN` and `SOFT.REN` have sections `.data1` and `CONST`, which a
Visual C++ compiler does not make. They come from Intel C/C++, which
writes no `@comp.id` either (shogosrc's survey of the LithTech 1.0
engine, 2026-12):

* `D3D.REN`: Intel C/C++ 3.0 (`icl-3.0`), not 2.4 (engine-d3d-new,
  2026-12). Shogo's `d3d.ren` is icl 2.4, but Blood II's is newer. The
  test: compile all the d3d sources of `../shogosrc` with the flags of
  its `d3d.dsp`, and compare the objects with `D3D.REN` (`exematch`,
  and `fndiff` on each row of `progress/engine/D3D.csv` that has a Shogo
  partner):

  | Compiler | Rows identical | Bytes |
  |---|--:|--:|
  | `icl-2.4` | 59 | 3,944 |
  | `icl-2.4` with `/G6` | 81 | 7,639 |
  | `icl-3.0` | 155 | 24,541 |

  With `icl-3.0`, `exematch` finds 223 functions of shogosrc's source
  in `D3D.REN`, for example the six model clippers (`ClipNear` ..
  `ClipFar`, 0x100040a0 .. 0x10004e30). The per-file flags of
  shogosrc's `d3d.dsp` (`/Qip`, `/O2`, `/Ot`, `/Oi`) are correct for
  these functions. `icl-3.0` is in `ext/toolchains` (26b63b9).
  Its StdLith `struct_bank.obj` has the VC6 8168 back end (the one cl
  8168 row of the Rich header).

  shogosrc's count (2026-12-21) agrees: retail Shogo `d3d.ren` (1.0 and
  2.2) and Blood II 1.0's `D3D.REN` read the stack with
  `lea reg,[esp+N]` before `add esp,-N`, and compare floats as
  `fld b; fld a; fcom st(1)`. This is an `icl` 2.4 build older than
  P98012 (P97176 or P97241; neither is held). The number of stack reads
  after `add esp` is: Shogo 1.0 and 2.2, 1; Blood II 1.0, 2; Blood II
  2.1, 76; P98012, 74. Thus Monolith changed the compiler of the
  renderer between Blood II 1.0 and 2.1. Shogo's `d3d.ren` is `icl`
  2.4 `/G5` in all files, and its code is in link order. Blood II 2.1's
  `D3D.REN` code is not in the order of the files.

  Per-file flags, tested with `flagrank.py` (2026-12-23). With `icl-3.0`,
  `/O1 /Qip /Ot` (with or without `/Oi`) gives the same object as
  `/O2 /Qip` for `drawsprite.cpp`, `drawpolygrid.cpp`,
  `drawlinesystem.cpp`, `drawmodelshadows.cpp` and `drawsky.cpp`. Thus
  their nears do not come from `/O1 /Ot`. These changes lose identical
  functions, and the build does not use them: `/Qip` for `counter.cpp`
  (`cnt_EndCounter`); `/O2 /Qip` or `/O1 /Qip` for `drawobjects.cpp`
  (`d3d_DrawObjects`); the default inline budget (no `-mIPOPT_`, no
  `-mGLOB_`) for `lmworld.cpp`, `drawlightmaps_new.cpp`,
  `lightlmpoly_new.cpp` and `drawgouraud_new.cpp`. The default budget
  also makes `d3d_DrawParticleSystem` (`drawpsys_tri.cpp`) and
  `d3d_QueueLightmapPoly` (`lmsurfaces.cpp`) smaller than retail. These
  changes do not change a near to identical: `/Qip` for
  `intersect_line.cpp` and `drawparticles.cpp`; `/O2 /Qip` for
  `drawlight.cpp` and `lightmap.cpp`. `/Qip` for `d3d_matrix.cpp` gives
  `d3d_GetLightGridColor` (0x1000fde0) its retail size; the build uses
  it. The same function compiled in `drawmodel.cpp`'s object is larger
  (2080 bytes, with a second, register entry). No function of
  `drawmodel.cpp` becomes identical there.
* `SOFT.REN`: Intel C/C++ 3.0 build 98309 (`icl-3.0`, toolchains
  26b63b9), `/O2 /Qvc5` with the VC5 SP3 headers: 4 of 6 test functions
  are identical, and its `libm` gives `floor`, `ceil` and `modf`. Its
  `struct_bank.obj` is VC5. Shogo's `soft.ren` is a relink of
  Blood II's: all sections are byte-identical, but `.rdata` has 3
  different time-stamp bytes.

  Per-file flags, tested with `flagrank.py` and the score of the image
  (2026-12-23). `/Qmem` was tested on each file:

  | Result of `/Qmem` | Files |
  |---|---|
  | More functions are identical; the build uses it | `modelanim`, `soft_dither`, `soft_frame`, `conparse` (with `/Qip`), `tagnodes` |
  | Nearer to retail, no loss; the build uses it | `soft_texture`, `drawpolygrid`, `drawsky` |
  | No effect, or a very small one; not used | `drawsprite`, `drawworldmodel`, `soft_context`, `drawskyobjects`, `common_init`, `common_stuff`, `counter`, `drawmodel`, `drawobjects`, `drawparticles`, `gdenum`, `intersect_line`, the `rast_` files, `soft_clip`, `soft_display`, `soft_surface`, `soft_transform` |
  | Farther from retail; not used | `common_draw`, `soft_model`, `drawmodel_tri` |
  | With `/Qip` and the source forms of `D3D.REN` (2026-12-28), more functions are identical or nearer; the build uses the two flags | `worldtree`, `drawlight` |

  `/Qip` for the files that do not have it: `counter` and
  `drawmodel_tri` lose identical functions. The other files do not
  change.

  The inline budget (`-mIPOPT_inline_max_total_stats`; the default is
  2000) is 2300 for `drawsky`, `drawsprite` and `drawmodel_tri`, 2200
  for `drawworldmodel` and `tagnodes`, and 1860 for `rast_draw`. At the
  default, these files are farther from retail. At 1900 `rast_draw` has
  no copy of `CAffineEdge::Step`; retail has one (0x1000e050).
  `drawpolygrid` uses the default. `drawsky` also gets the retail size
  with the default budget if `RoundF` and the `ClipEdge` functions are
  `static` and not `inline`. Thus the budgets are one solution, and they
  do not prove Monolith's options.

  The edge list of `tagnodes.cpp` and the span drawer of
  `soft_context.cpp` were compiled as objects of their own. No more
  functions became identical. Thus we have no evidence for a split.

  Stack slots. In some functions only the places of the locals differ
  from retail. The names, the order and the scope of the declarations do
  not change the places. The number of inline levels can change them:
  one more level made `CSpanDrawer::DrawLine` (0x100137b0) identical.
  More levels, the linkage, other functions in the file and the debug
  options do not help `soft_GetSkyPortalBox` (0x10005ed0),
  `soft_DrawPolyGrid` (0x1001b240) and `soft_DrawModelClipped`
  (0x10018130; 19,873 bytes in total for the three).

  Rules for `icl-3.0` (2026-12-28; both renderers):

  - A `return;` at the end of the last block of a function can exchange
    two stack slots, and it does not change an instruction. It made
    `soft_LightModel` (0x1000ed60) identical. The same change had no
    effect, or a bad effect, in the other functions that we tested.
  - `icl` stores zeros to a group of globals in an order that comes from
    the definitions in the file, not from the statements. For
    `soft_InitModels` (0x10010eb0) it is the order of the definitions.
    For the two list heads of `soft_SpritePreFrame` (0x10021850) and
    `d3d_SpritePreFrame` (0x10030580), the list that is defined last is
    first.
  - `icl` puts the `static` variables of a file at lower addresses than
    its global variables. Thus a "wrong" operand with the correct bytes
    can show that a variable is `static`.
  - The alignment of a class member changes the stack frame.
    `CBaseCounter` is two `DWORD`s, not a `LARGE_INTEGER`.
  - Retail compares the end of a loop with `jl` or `jg` where the source has
    a counter and an index (`pColors[i]`). A pointer that moves gives `jb`
    or `ja`. The index loops and an array of structures (not `[256][3]`)
    made `soft_MakePaletteLookup` (0x10025900) identical.
  - An index in a two-dimensional array of a structure
    (`pLookup->m_Colors[shade]`) gives `shl 6; lea [base+x*8]`. The same
    index on a `WORD` pointer (`p[shade * 256]`) gives `shl 9`.
  - The output is not always the same. In 28 compiles of the same
    `common_draw.cpp`, one stopped with an internal error, and 4 gave a
    different `0x10002340`. In 48 later compiles, the output was always the
    same. The cause is not known. Compile a file again before you decide
    that a change made a function worse.
* `SOFTSND.DLL`, `IMA.DLL`: Visual C++ 5.0 SP3. Shogo's `ima.dll` is the
  same file as Blood II's `IMA.DLL`.

`CLIENT.EXE` has no such sections.

## `LAUNCH.DLL`

A Debug build: its CodeView data names
`C:\Proj\Blood2\Source\LaunchDLL\Debug\Launch.pdb`, and its runtime is
`libcmtd.lib` (261 unique hits, against 25 for `libcmt.lib`). It is
Blood II's own launcher DLL, older (September 1998) than the one that NOLF
and AvP2 ship.

All 28 functions are identical with Blood II's form of
`src/engine/launch/` (2026-12-21). The `regmgr` code comes from a
library that the link searches before `libcmtd.lib`: the import thunks
of KERNEL32 and USER32 are at 0x10002718, before it, and `strcpy`
(`strcat.obj` of `libcmtd.lib`) is at 0x10002d00, after it.

Retail is an incremental link (a table of 14 `jmp` thunks at
0x10001005, `int3` padding after each object). Link 5.10 cannot write
a map of an incremental link (LNK4073). Under Wine it also gives
LNK4073 with no `/map` and with `/incremental:yes`. Thus our link is
not incremental. The scoreboard does not score the table, the import
thunks or `libcmtd.lib` (`progress/targets.py`).

### `LAUNCH.DLL`: the frame of a Debug build

With `/Od`, `msvc-5.00-7303` does not put the locals of a function in
the frame in the order of the declarations. We found these rules by
experiment (small test files, and the frames of retail):

1. The compiler puts the locals of one scope in the order of a hash of
   the name. The hash gives one of 16 buckets. Bucket 0 is at the top
   of the frame (nearest to `ebp`), then bucket 1, and so on to bucket
   15.
2. In one bucket, the name that the source declares last comes first.
   Only for this tie is the order of the declarations important.
3. The locals of a nested block come after the locals of the scope
   that holds it. The nested blocks come in the order that they open
   (depth first).
4. A declaration in the first part of a `for` statement belongs to the
   scope that holds the `for`.

For a name of one character, the bucket is the character code modulo
16. We did not find the hash of longer names. To find the bucket of a
name, compile a test function that has the name and a local of a known
bucket, and look at the two offsets. Some buckets that we measured:
`chDrive` 0, `nArgs` 1, `sValue` 2, `sDrive` 3, `token` 3, `seps` 6,
`sSoundRez` 6, `sDir` 8, `sFile` 8, `i` 9, `dwSize` 9,
`bSaveCommands` 9, `nCount` 10, `ch` 10, `sGameRez` 12, `sBuf` 12,
`bSave` 13, `regMgr` 15.

Thus the names of the locals, and the blocks that hold them, are part
of the source that makes a Debug frame. For example, Blood II's
`GetLithTechCommandLine` names its count `nCount` (bucket 10): with
Shogo's `nArgs` (bucket 1), the count gets another offset.

## `DE_MSG.DLL`

The same file as Shogo's `DE_Msg.dll` (the same SHA-256). It has
resources (three dialogs and the engine's message strings) and the C run
time of `libcmt.lib`: its entry point is `_DllMainCRTStartup`, and its
`DllMain` is the run time's own. It has no code of its own. Its Rich
header has 92 objects without `@comp.id`. A link of the resources with
`libcmt.lib` named on the command line gives 91: the run time's members
only. Thus the project had one more object, without code, that brings
`libcmt.lib` to the link as its default library. `src/DE_Msg/` compiles
such an object (`DE_Msg.cpp`, `/MT`) and links it with the AppWizard's
default libraries. The image is then byte-identical to retail but for
the PE time stamp (2026-12-20).

The resource data must have the string blocks in retail's order. `rc`
writes a block when it first sees one of its strings, so `DE_Msg.rc`
gives the strings in the order 1-15, 64-79, 80-95, 32-47, 16-31.

## `AUTORUN.EXE`

The disc's menu: a program with `WinMain` (no `CWinApp`), linked with
MFC 4.2 statically, and Shogo's `CRegMgr` (`src/RegMgr/`, from shogosrc).
`src/AutoRun/` compiles it with `msvc-5.00-7303` and links it with SP3's
`nafxcw.lib` and `libcmt.lib`. All 10 functions of the program are
byte-identical, at retail's addresses (0x401000 to 0x401924), and the
resources are identical (2026-12-20).

Two link details set the layout:

* The import descriptors are in retail's order (`KERNEL32`, `USER32`,
  `COMCTL32`, `GDI32`, `WINSPOOL`, `ADVAPI32`, `SHELL32`) only when the
  link line has the AppWizard's libraries (`kernel32.lib user32.lib ...
  odbccp32.lib`) before the default libraries of `afx.h`.
* `regmgr.lib` must come only as a default library (the `#pragma
  comment(lib)` of `regmgr.h`). Then the linker searches it after
  `libcmt.lib`, and `CRegMgr` is at 0x4092c0, as in retail. A
  `regmgr.lib` on the link line puts it before the library code.

The library code is not identical. The libraries and the size of each
part are the same (`regmgr.obj` is at the same address), but the
linker puts some members of `libcmt.lib` and of `nafxcw.lib` in a
different order. For example, retail starts the run time with
`trnsctrl.obj` at 0x401ee0, and our link starts it with `strstr.obj`.
The Rich header of retail has 583 objects, ours 579. The retail `.rdata`
has the name `WINMM.dll` in its import names, but no import descriptor
and no function of `WINMM.dll`. Thus the program had code that called a
function of `winmm.dll`, and `/OPT:REF` discarded that code. A test with
one such function (`PlaySound`, not called) and `winmm.lib` gives 582
objects and the `WINMM.dll` name, but the order of the run time stays
ours. The source of that code is not known, so `src/AutoRun/` does not
have it. A link with the libraries of `msvc-5.00-7153` (SP2) is worse
(64,647 bytes of `.text` differ, against 35,341 with SP3).

## MFC

`BLOOD2.EXE`, `BLOOD2SV.EXE`, `B2NMSRV.EXE` and `AUTORUN.EXE` link MFC 4.2
statically (`nafxcw.lib`: their imports of `WINSPOOL.DRV`, `comdlg32.dll`,
`oledlg.dll`, ...). `msvc-5.00-7303/MFC` is MFC 4.2 with the libraries of
Visual Studio 97 SP3. Of the MFC builds that were tried, SP3's
`nafxcw.lib` places the most functions in Shogo's and Blood II's
launchers and servers. The two dedicated servers, built with it, are 98 %
byte-identical.

### The dedicated servers: the order of the MFC type descriptors

With SP3's `nafxcw.lib`, the `.text` of `BLOOD2SV.EXE` is byte-identical
to retail. In `.rdata` 161 bytes are different, and in `.data` 191 bytes
(2026-12-20). `B2NMSRV.EXE` is the same: 162 bytes in `.rdata` and 191
bytes in `.data`. All of these bytes are in the data of two members of
`nafxcw.lib`: `occsite.obj` and `olemsgf.obj`. The data is the same, but
the order of the RTTI data of some classes is different:

* `olemsgf.obj`: retail puts the type descriptor (`??_R0`) and the other
  RTTI data (`??_R1` to `??_R4`) of `COleMessageFilter` after those of
  `IMessageFilter` and `XMessageFilter`. Our link puts them first.
* `occsite.obj`: retail puts the RTTI data of `COleControlSite` after
  that of `XOleControlSite`. Our link puts it after that of
  `XOleClientSite`.

The linker puts these COMDATs in the order of the sections of the
object, and the order of the sections comes from the compile of MFC.
We examined the section order of these two members in each
`nafxcw.lib` that we hold:

| `nafxcw.lib` | `olemsgf.obj` | `occsite.obj` | `.text` of `BLOOD2SV.EXE` when linked with it |
|---|---|---|---|
| `msvc-5.00-7022` (RTM) | `COleMessageFilter` first | as SP3 | 191,145 bytes differ |
| `msvc-5.00-7153` (SP2) | `COleMessageFilter` first | `COleControlSite` after `XPropertyNotifySink` | 141,746 bytes differ |
| `msvc-5.00-7303` (SP3) | `COleMessageFilter` first | `COleControlSite` after `XOleClientSite` | identical |
| `msvc-6.00-8168`, `-8447` (MFC 6.0) | `COleMessageFilter` first | other classes | not tried (shogosrc: does not link) |

No library that we hold has retail's order. Thus SP3's `nafxcw.lib`
stays the build's library. The cause is one of these:

* Another build of MFC 4.2 with the same code as SP3's, but other
  section orders in these two objects.
* Link 5.10.7287 (not held, "The linker" above) puts COMDAT data in a
  different order.

shogosrc found the same difference in `ShogoSrv.exe`.

### The launcher, `BLOOD2.EXE`: no Visual C++ 4.x code

Our project is `src/Blood2/Launcher/Launcher.dsp` (VC5 SP3, `/O2 /GX
/MT`, SP3's `nafxcw.lib`). It is made from shogosrc's launcher project.
184 of 213 scored functions are byte-identical, 99.0 % of the bytes
(2026-12-20).

Shogo's launcher (`Shogo.exe`, 1998) links one library that Visual
C++ 4.2 compiled: `CRegMgr32` (shogosrc, `src/lithshared/RegMgr32`).
`BLOOD2.EXE` does not have that library, and it has no music manager.
We compared each function of `BLOOD2.EXE` (0x401000 .. 0x41c000) with
each function of `Shogo.exe`, with the addresses masked:

* 755 of 839 functions are the same as functions of `Shogo.exe`.
* `CRegMgr` (0x416860 .. 0x416bd0, 8 functions) is the same as Shogo's.
  shogosrc proved that Shogo's `CRegMgr` is VC5 SP3 `/O2 /GX`.
* `CDibMgr`, `CDib`, `CDibPal` (0x416bd0 .. 0x418260) are the same as
  Shogo's, which are VC5 SP3 too.
* No function is the same as a function of Shogo's `CRegMgr32` or of
  its music manager.

Thus all of Monolith's code in `BLOOD2.EXE` is VC5 SP3, and the build
does not need a Visual C++ 4.x toolchain. Our `src/lithshared/RegMgr`
and `src/lithshared/DibMgr` (copies of shogosrc's) give all their
linked functions byte-identical, except one instruction of
`CDib::InitBmp` (0x4171a0, also "near" in shogosrc: the order of the
two registers in one `lea`).

## The resource compiler

`msvc-5.00-7303` has no `rc.exe`. rc writes no Rich row, and the build
uses VC6 SP6's (`msvc-6.00-9782`), as our other projects do. With it, each
of the four resource DLLs is byte-identical to retail but for the PE
time stamp. `cvtres` is VC5's 5.00.1668, which every image's Rich header
gives.
