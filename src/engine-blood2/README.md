# The Blood II side of the shared engine

The engine source is shogosrc's (`src/engine/`, imported as it is:
`docs/PLAN.md`, package 5). The last synchronization is shogosrc
26a94ca (2026-12-22; `docs/ENGINE.md`, "The synchronizations"). This
directory holds what Blood II's build adds to it. Do not copy
shogosrc's files into this directory.

To synchronize again: apply shogosrc's `git diff <last> <new> --
src/engine src/lithshared` with `git apply --3way`, keep the Blood II
blocks of the table below, and compare the line count of each changed
file with shogosrc's (only `launch/` and `localdriver.cpp` are
different). If shogosrc added or removed lines above a `BLOOD2` block
that has `#line`, give the `#line` numbers shogosrc's new numbers.
Then build, score, and look at each lost function: a new declaration
in a shared header moves the declaration-count ties of VC5
(`progress/COMPILERS.md`).

## The layout

| Directory | Content |
|---|---|
| `projects/` | Blood II's project files of the engine (`build/Engine.dsw`, `build/EngineDebug.dsw`). Each one names its sources in `src/engine/` and gives Blood II's compiler and flags. |
| `shared/` | Headers that a project gives to one compile of a shared file with `/FI` (a tie of the declaration count). |
| `d3d/` | The Blood II-only functions of `D3D.REN` (`docs/ENGINE.md`, "The Blood II files of `D3D.REN`"). `D3DRen.dsp` compiles them in place of shogosrc's `lmsurfaces.cpp`, `lmworld.cpp` and `lmclip.cpp`, and of some functions of `drawlightmaps.cpp` and `drawgouraud.cpp` (`#ifndef BLOOD2`). |

## The projects

| Project | Binary | Compiler and flags | Sources |
|---|---|---|---|
| `Client` | `CLIENT.EXE` | `msvc-5.00-7303`, `/O2 /G5` | `src/engine/client`, `src/engine/shared` |
| `Server` | `SERVER.DLL` (`server.DLL`, the retail name) | `msvc-5.00-7303`, `/O1 /G5` | `src/engine/server`, `src/engine/shared` |
| `D3DRen` | `D3D.REN` | `icl-3.0`, `/O1` and the per-file flags of shogosrc's `d3d.dsp`; the files of `d3d/` give their inline and size options bare (`-mIPOPT_...`, `-mGLOB_...`: `icl` ignores them in `/Qoption`) | `src/engine/d3d` (not `lmsurfaces.cpp`, `lmworld.cpp`, `lmclip.cpp`), `d3d/` |
| `SoftRen` | `SOFT.REN` | `icl-3.0`, `/O2` and per-file flags (`/Qip`, `/Qmem` and the inline budgets; `progress/COMPILERS.md`) | `src/engine/soft` |
| `SoftSnd` | `SOFTSND.DLL` (`SoftSnd.dll`) | `msvc-5.00-7303`, `/O2` | `src/engine/softsnd` |
| `IMA` | `IMA.DLL` (`ima.dll`) | `msvc-5.00-7303`, `/O2` | `src/engine/ima` |
| `Launch` | `LAUNCH.DLL` (`Launch.dll`) | `msvc-5.00-7303`, Debug (`/Od /Z7`, `libcmtd.lib`; retail is an incremental link, ours is not: LNK4073, `docs/ENGINE.md`, "`LAUNCH.DLL`") | `src/engine/launch` |

Each project defines `BLOOD2`. The libraries are shogosrc's projects as
they are (`src/engine/lib/`, `src/lithshared/`).

The modern build also makes `d3d9.ren` (`docs/MODERN.md`, M-21). It has
no project file: `build/mkd3d9.py` copies the compile rules of `D3DRen`
(the same files, compiler and flags) with `/D LITHTECH_D3D9` into
`projects/D3D9Ren/Release/`, and `build/build.mk` adds
`src/engine/d3d9/` and the link.

## How Blood II changes a shared function

A change for Blood II must not change Shogo's build of the same file:

* A source change goes in an `#ifdef BLOOD2` block. Put it so that each
  line of code after it keeps its line number (remove the same count of
  blank or comment lines): VC5 orders some inline functions by the size
  of the line-number data (`progress/COMPILERS.md`, "Ties: the line
  layout"). At the end of a file, no line moves.
* When a Blood II block has a different line count, give Shogo's lines
  their numbers with `#line`: `#ifdef BLOOD2` (Blood II's lines)
  `#else`, `#line <n>` (Shogo's lines) `#endif`, `#line <m>`. Here
  `<n>` is the number of Shogo's first line in shogosrc's file, and
  `<m>` is the number of the line after `#endif` in shogosrc's file.
  `src/engine/launch/` does this.
* Declarations before the includes (a tie of the declaration count) go
  in a header of `shared/`, which the project gives to that one compile
  with `/FI`. The shared source does not change.

The changes that are in the build now:

| Change | Where | Effect (`docs/ENGINE.md`, "The Blood II changes found") |
|---|---|---|
| `HasWorldModel` gives a `DBOOL`, not a `BOOL` | `src/engine/shared/moveobject.cpp`, `#ifdef BLOOD2` | `CLIENT.EXE`: 4 functions; `SERVER.DLL`: 3 |
| `/Od /Ob1` (Client: `/Oi`; server: `/Os`; both `/Gf`) in the projects, no `#pragma optimize` at the start, and `#pragma optimize("gty", on)` at the end of the file | `src/engine/shared/localdriver.cpp`, `BLOOD2` and `#line` | Each function of the file in both binaries (18 and 18): the constructor and the destructor of `CBaseDriver` are expanded in `CLocalDriver`, and `GetPacket` calls `GetArray` |
| `/Od /Os /Ob1 /Gf` in the projects, no `#pragma optimize` at the start | `src/engine/shared/fullintersectline.cpp`, `BLOOD2` | Each function of the file in both binaries: the empty constructor of `_CVector` is expanded. The new names of the local variables (`pWorld`, `invVV`, `dot`, `vDir`, `pObjLink`) are for the two games: the compiler sorts the frame by a hash of the names |
| The Client has its own `ci_GetVarValueFloat` and `ci_GetLightRadius`, and 2 declarations before them | `src/engine/client/clientde_impl.cpp`, `BLOOD2` and `#line` | `CLIENT.EXE` 0x408ea0, 0x40aab0 (Shogo's table has the functions of `render.cpp` and `serverde_impl.cpp`) |
| The extra ticks of a frame stop after 50 ms, or when the server shell sets `FastForward` to -1 (`docs/MODERN.md`, M-23) | `src/engine/client/clientshell.cpp`, `BLOOD2` in `LITHTECH_MODERN`, and `#line` | Modern build only |
| `d3d_SetTextureDirect` and `d3d_SetTextureStage` are inline functions of `d3d/b2_texstage.h`, not private copies of each file; `drawpolygrid.cpp` calls the copy that the link keeps. `drawoverlays.obj` is before `drawmodelshadows.obj` in the link: its copy of `d3d_SetTextureDirect` is retail's | `src/engine/d3d/`: `texstage.cpp`, `drawoverlays.cpp`, `drawmodelshadows.cpp`, `drawpolygrid.cpp`, `drawsprite.cpp`, `#ifdef BLOOD2` | `D3D.REN` 0x10008f60, 0x1000ae40; `d3d_DrawPolyGrid` is nearer |
| Source forms with the same behaviour: results and flags in local variables, early returns, an unsigned index, a `BOOL` in place of a `DBOOL`, `VEC_MULSCALAR` and `VEC_ADD` in place of `VEC_ADDSCALED`, and the order of stores (`docs/ENGINE.md`) | `src/engine/client/`: `c_util.cpp`, `client.cpp`, `clientde_impl.cpp`, `clientmgr.cpp`, `clientshell.cpp`, `render.cpp`, `shellnet.cpp`, `soundbuffer.cpp`, `soundinstance.cpp`, `soundmgr.cpp`, `soundmgr.h`; `src/engine/shared/`: `collision.cpp`, `de_mainworld.cpp`, `dplaydriver.cpp`, `dsys_interface.cpp`, `ftclient.cpp`, `ftserv.cpp`, `impl_common.cpp`, `model.cpp`, `moveobject.cpp`, `s_client.cpp`, `s_net.cpp`, `server_demo.cpp`, `server_filemgr.cpp`, `serverde_impl.cpp`, `servermgr.cpp`, `smoveabstract.cpp`, `soundtrack.cpp`, `tcpdriver.cpp`; all `BLOOD2` and `#line` | `CLIENT.EXE`: 65 functions more with the rows below; `SERVER.DLL`: 32. Each block gives its address |
| `CMoArray::_DeleteAndDestroyArray` does not test `m_pArray` | `src/engine/lib/StdLith/Dynarray.h`, `BLOOD2` (`build/build.mk` sets `CL=/DBLOOD2` for `StdLith.lib`) | `CLIENT.EXE` 0x40b000 and its callers |
| `sm_AllocateMessage` sets the reference count to the number of all clients (`docs/RETAIL_BUGS.md`) | `src/engine/shared/s_net.cpp`, `BLOOD2` | `SERVER.DLL` 0x1001e291 |
| Declarations before some functions, Client only (ties): 2 in `impl_common.cpp`, 5 and 7 in `lmessage.cpp`, 3 and 6 in `huffman.cpp`, 2 in `model.cpp`, 8 in `shellnet.cpp`, 3 in `interface_helpers.cpp`, 10 in `particlesystem.cpp` | `src/engine/shared/`, `src/engine/client/`; `BLOOD2`, `LT_CLIENT_BUILD` and `#line` | `CLIENT.EXE`: 11 functions more (3 other ties are near: 0x429ad0, 0x433aa0, 0x433c00) |
| No `d3d_ClipPoly`: `d3d_XFormClipView` calls `LMClipPoly` | `src/engine/d3d/d3d_draw.cpp`, `#ifndef BLOOD2`; `d3d/lmsurfaces.cpp` | `D3D.REN` 0x10009290 |
| One constructor of `DPlane` | `src/engine/d3d/drawmodel.cpp`, `drawsprite.cpp`, `BLOOD2` | `D3D.REN` 0x1000c380 |
| `ic_ReadCompPos` has no test of the world (the `DLERP` form is shogosrc's own since 1c5c483) | `src/engine/shared/impl_common.cpp`, `#ifndef BLOOD2` | `ic_ReadCompPos` in both binaries |
| `CSoundStream::ReadData` reads `m_pSoundBuffer->m_dwDataEnd` three times (the form before shogosrc 8c4df4e) | `src/engine/client/soundinstance.cpp`, `#ifdef BLOOD2` and `#line` | `CLIENT.EXE` 0x45ebb0 |
| The Client's console state uses `operator new` and `operator delete`; no `sm_ConsoleAlloc` and `sm_ConsoleFree` in the Client | `src/engine/shared/s_concommand.cpp`, `BLOOD2` and `LT_CLIENT_BUILD`, `#line` | `CLIENT.EXE` 0x449960 (its references) |
| The TRACE of `CRezDir::Load` is on, the TRACE of `CRezMgr::OpenAdditional` is off: `dprintf.obj` comes after `basehash.obj` | `src/engine/lib/RezMgr/rezmgr.cpp`, `BLOOD2` and `#line` (`build/build.mk` sets `CL=/DBLOOD2` for this library) | The place of Lith's `dprintf.obj` in `CLIENT.EXE` and `SERVER.DLL` |
| 36 declarations before the includes | `shared/collision_b2.h`, `/FI` in `Client` and `Server` | `DoesBoxIntersectBSP` (Client 0x413000, server 0x10002706), `DoesSegmentIntersectBSP` (Client 0x412c90, server 0x10002393), `ReallyClassifyPointsGeneric` (Client 0x412440, server 0x10001d5c) |
| 2 declarations before the includes, Client only | `shared/s_client_b2.h`, `/FI` in `Client` | `sm_TellClientToPreloadStuff` (Client 0x445df0), `GetSpaceLeft` (Client 0x446210) |
| 4 declarations before the includes, server only | `shared/serverde_impl_b2.h`, `/FI` in `Server` | `si_AnyPointBehind` (server 0x1002379f), `si_AnyPointInFront` (server 0x10023756) |
| 9 declarations before the includes, Client only | `shared/shellnet_b2.h`, `/FI` in `Client` | `OnMessageGroupPacket` (Client 0x459440) |
| 8 declarations before the includes, server only | `shared/ftserv_b2.h`, `/FI` in `Server` | `fts_ProcessPacket` (server 0x1000b2f2) |
| 10 declarations before the includes, server only | `shared/s_net_b2.h`, `/FI` in `Server` | `OnSoundUpdatePacket` (server 0x1001e98d) |
| 2 declarations before `cis_Backup` | `src/engine/client/clientde_impl.cpp`, `#ifdef BLOOD2` and `#line` | `cis_Backup` (Client 0x40de60) |
| 12 declarations before the includes (Client), 10 (server) | `shared/lmessage_b2.h`, `/FI` in `Client` and `Server` | `LMessageImpl::ReadRawFL`, `ReadObjectFL`, `ReadCompVectorFL`, `ReadCompRotationFL` (Client 0x433d90, 0x433dd0, 0x433fb0, 0x434260), `lmsg_AfterRead` (server 0x10012a8e) |
| 10 declarations before the includes, Client only | `shared/packet_b2.h`, `/FI` in `Client` | `CPacket::AddPacket` (Client 0x442950) |
| 14 declarations before the includes, server only | `shared/de_mainworld_b2.h`, `/FI` in `Server` | `w_InitLightTable` (server 0x1000723c), `w_InitLightGrid` (server 0x10007152) |
| `CSoundMgr::SetListener` gets the up vector with `VEC_CROSS` (the form before shogosrc d5336bd) | `src/engine/client/soundmgr.cpp`, `#ifdef BLOOD2` and `#line` | `CLIENT.EXE` 0x463150 |
| `cm_TagUsedTextures` uses the unsigned `i` for the global pans (`jb`, not `jl`) | `src/engine/client/c_util.cpp`, `BLOOD2` and `#line` | `CLIENT.EXE` 0x402190 |
| `fts_ProcessPacket` in the older form (the `CTS_DATARECEIVED` arm returns after its test) | `src/engine/shared/ftserv.cpp`, `BLOOD2` and `LT_CLIENT_BUILD`, `#line` | `CLIENT.EXE` 0x423c50 |
| `w_TransformWorldModel` without the parentheses around `m_Dist` | `src/engine/shared/de_mainworld.cpp`, `BLOOD2` and `LT_SERVER_BUILD`, `#line` | `SERVER.DLL` 0x10007b5d: identical from 25dcd08 to 619bae6. Near since b6bb2d1 (`GetMsg` of `packet.h`), with each form (`docs/ENGINE.md`) |
| `__FILE__` is on `C:` | `src/lithshared/DSndMgr/dsndmgr.cpp`, `#ifdef BLOOD2` (`build/build.mk` sets `CL=/DBLOOD2` for this library) | The text of `SOFTSND.DLL` |
| 18 declarations before the includes | `shared/de_objects_b2.h`, `/FI` in `Client` and `Server` | `MatMul` (Client 0x41d2d0) |
| 12 declarations before the includes (Client), 4 (server) | `shared/impl_common_b2.h`, `/FI` in `Client` and `Server` | `quat_ConvertFromMatrix` (Client 0x429970, server 0x1000f670), `ci_EulerRotateX` (Client 0x429ad0), `PhysicsLT::GetStandingOn` (server 0x1000ee88), `gr_GetPerpendicularVector` (server 0x1000efec) |
| 2 declarations before `ic_UncompressSuperRotation`, 4 before `ic_GetFileList`, server only | `src/engine/shared/impl_common.cpp`, `BLOOD2` and `LT_SERVER_BUILD`, `#line` | `ic_UncompressSuperRotation` (server 0x10010095), `ic_GetFileList` (server 0x100108d9) |
| `d3d_LightLMPoly` and `d3d_DrawPanLMPoly` come from `d3d/` | `src/engine/d3d/drawlightmaps.cpp`, `#ifndef BLOOD2` | `D3D.REN` 0x100378d0, 0x1003c3f0 |
| `d3d_DrawGouraudPoly` calls the function `d3d_LightGouraudPoly` of `d3d/drawgouraud_new.cpp` | `src/engine/d3d/drawgouraud.cpp`, `#ifdef BLOOD2` | `D3D.REN` 0x10009000 |
| Inline clippers, transform and texture bind in the polygon drawers (`docs/ENGINE.md`, "The Blood II forms in shogosrc's `D3D.REN` files") | `src/engine/d3d/drawgouraud.cpp`, `drawoverlays.cpp`, `d3d_draw.cpp`, `d3d_skyobjects.cpp`, `#ifdef BLOOD2` | `d3d_DrawGouraudPoly` 0x10022ae0, `d3d_DrawPanPoly` 0x100095a0, `d3d_DrawPolyFillInfo` 0x10016a40, `d3d_DrawPolyFlat` 0x10017dc0, `d3d_DrawSkyPoly` 0x1001a440, `d3d_DrawSkyObjects` 0x1001b9c0 |
| `d3d_LightModel` lights a model that has no world: it adds the directional light, the light scale and the maximum. Shogo's form gives no light | `src/engine/d3d/drawmodel.cpp`, `#ifdef BLOOD2` | `D3D.REN` 0x10010840 |
| The texture surfaces have `DDSCAPS2_TEXTUREMANAGE` and `DDSCAPS2_OPAQUE` (the modern build keeps `DDSCAPS2_HINTSTATIC`) | `src/engine/d3d/d3d_texture.cpp`, `#ifdef BLOOD2` | `d3d_CreateTextureSurface` 0x10020bf0 |
| Other source forms with the same behaviour | `src/engine/d3d/`: `common_draw.cpp`, `counter.cpp`, `counter.h`, `d3d_init.cpp`, `d3d_matrix.cpp`, `d3d_optimizedsurface.cpp`, `d3d_texture.cpp`, `drawlight.cpp`, `drawlinesystem.cpp`, `drawmodel.cpp`, `drawparticles.cpp`, `drawpsys_tri.cpp`, `drawsprite.cpp`, `intersect_line.cpp`, `lightmap.cpp`, `lmpaging.cpp`, `modelanim.cpp`, `objlight.cpp`, `tagnodes.cpp`, `worldtree.cpp`, `#ifdef BLOOD2` | The functions with a "Blood II" note in these files |
| Blood II's names (`LAUNCH_*`) and Blood II's forms of the launch functions, with `FindCdRomDrive` | `src/engine/launch/launch.h`, `cdcheck.cpp`, `launch.cpp`, `RezFind.cpp`, `#ifdef BLOOD2` and `#line` | All 28 functions of `LAUNCH.DLL` |
| `DeleteApp`, `DeleteSubKey`, `DeleteUnderSubKey` return `TRUE` (`REGMGR_DELETE_TRUE`) | `src/lithshared/RegMgr/regmgr.cpp`; `src/engine/launch/regmgr.cpp` defines it for `BLOOD2` | Three functions of `LAUNCH.DLL` |

shogosrc 9562dce has the `0.001f` of `MoveObject`: the `BLOOD2` define
`MO_DELTA_MIN` is gone (2026-12-21). shogosrc 3e752e9 has the newline
of the `gethostbyname` message: the `BLOOD2` define `TCP_GHBN_NL` is
gone (2026-12-21, the synchronization to 25dcd08).

The tie counts of `de_objects_b2.h` came from shogosrc's files of
2026-12-20, those of `collision_b2.h` from 25dcd08, those of
`shellnet_b2.h`, `ftserv_b2.h` and `s_net_b2.h` from 619bae6, and
those of `s_client_b2.h`, `serverde_impl_b2.h`, `impl_common_b2.h`,
`lmessage_b2.h`, `packet_b2.h`, `de_mainworld_b2.h` and of the
declarations in `clientde_impl.cpp` and `impl_common.cpp` from
b6bb2d1. If shogosrc changes a host file or a shared header, do the
test again (`progress/COMPILERS.md`, "Ties"). An `/FI` header with no
declarations also moves the count by one: a count found without `/FI`
is one more than the count of a new header. The names of the
declarations are also part of the tie: the second block of
`impl_common.cpp` repeats the names of the first block
(`blood2src_mid0` ...), because only this form was tested. After the
synchronization to b6bb2d1, `MatMul` (Client 0x41d2d0) is still near
with `de_objects_b2.h`.

To find a count, compile the one file again with each count and
compare its functions with `ext/tools/fndiff.py`. Compare each
function that the scoreboard gives as identical in the object, not
only the lost ones. Run one compile at a time: two compiles in one
Wine prefix use the same temporary files.

The link lines of `Client.dsp` and `Server.dsp` name the libraries in
the order of the retail images (as shogosrc 619bae6 does for Shogo).
`CLIENT.EXE` has the runtime after Lith, so `Client.dsp` does not name
`libcmt.lib`. `SERVER.DLL` has it after StdLith, so `Server.dsp` names
`StdLith libcmt Lith RezMgr`.

A header of `shared/` is a dependency of the file that gets it with
`/FI` (`ext/tools/mkdeps.py`). After a change to the header, the build
compiles that file again.
