# Bugs in the retail game

Bugs in *Blood II: The Chosen* 2.1 and *The Nightmare Levels* as they
shipped, found while rebuilding them. Each is a mistake in the code that a
source change would fix. This is a living list: add a bug when it is found,
in the format below, whether or not it is fixed yet.

The legacy build reproduces every one of them, on purpose: compiling to
the retail machine code means compiling its mistakes too. They are fixed
in the **modern build** (`make modern`, the `BLOOD2SRC_MODERN` define;
`MODERN.md`): each fix goes behind `#ifdef BLOOD2SRC_MODERN`, with the
retail code kept in the `#else`, so the legacy build is unchanged and still
matches (`make progress`).

An entry that is fixed says so under its heading, with the file the fix is
in and its `MODERN.md` id. One that is not says why, or which part of the
tree it waits for.

The engine is a reconstruction (`docs/PLAN.md`), so an engine entry is
listed only where our function is byte-identical to the retail one at the
address it names (`ext/tools/exematch.py`; for a string, the string is in
the retail image too): it describes what the retail code does, not a
guess. Game entries cite the source release and the retail address.
Addresses are as in the retail images (`build/reference.sh` extracts them
into `out/reference/`). Say which game DLL set an entry is for (Blood II,
The Nightmare Levels, or both).

The 2.1 readme lists one known bug ("When jumping across the bridge in
18_Temple level, it is possible for the player to get stuck in the
building wall ... a physics bug"). Add it here when its code is found.

**Fixed so far** (in the modern build): the bugs of the game code, the
launcher and the autorun menu, B-B01 to B-B12 (`MODERN.md`); the two
GameSpy bugs of the dedicated servers (B-10); the client's springs and
head tilt (B-6); the console line of the pan texture polygons (B-B13);
`LAUNCH.DLL` and `CLIENT.EXE -launch` (B-B14 to B-B16, B-B20); the
registry manager (M-3); the warp gate
effect (B-B17, B-B18); the surface test of the software renderer (B-B19);
and, from shogosrc, `RangeScale` (M-B01), the game speed and the
animations at high frame rates (M-10), the silent music (M-15), the
software renderer's window (M-B07), the warp tables (M-B09) and the
vertex count of the light-map polygons (M-B10, in shogosrc's files and
in the Blood II files of `D3D.REN`), and M-B22 to M-B92. The narrow
Seeing Eye view is not fixed, on purpose.

The bugs of the shared engine and of `src/lithshared/` are described in
shogosrc's `docs/RETAIL_BUGS.md`. `MODERN.md` has a table of the ones
that are fixed here (M-B22 to M-B92). This file has an entry only for
those that we saw in Blood II itself.

## Format

```
### <What goes wrong, as a player or a programmer would put it>

<binary> <address> (<function>, <source file>). What the code does, and
what it should do; how it shows in the game, if it does.

Fixed in the modern build: <file>, MODERN.md <id>. (Or: not fixed, because ...)
```

## The bugs

### A fade item control ignores its "own surfaces" flag

Both game DLL sets: CShell.dll 0x100949e0, NMCShell.dll 0x10098880
(`CLTGUIFadeItemCtrl::Create`, src/LTGUIMgr/LTGUIFadeItemCtrl.cpp; from
LTGUIMgr.lib, which the release ships as a binary only). `Create` does
not copy its `bOwnSurfaces` parameter into `m_bOwnSurfaces`, and the
constructor does not set `m_bOwnSurfaces`. `Destroy` (CShell.dll
0x10094ae0) reads this value to decide if it frees the surfaces. Thus the
value is what was in the memory before. The menus (`CMenuBase` and
`CMenuCharacter`) always give `TRUE`, so when the value is zero, the
control does not free its surfaces and they leak. `Create` must set
`m_bOwnSurfaces=bOwnSurfaces;`.

Fixed in the modern build: src/LTGUIMgr/LTGUIFadeItemCtrl.cpp, MODERN.md
B-B01. Each build compiles LTGUIMgr.lib from our source (`build/build.mk`,
`OUR_LIBS`), thus the modern build links the fix into both game DLL sets.

### "Disable Fog" in the launcher settings does not get to the engine

Both games: LAUNCH.DLL, the string at 0x10020e18 (`.data`), which
`GetLithTechCommandLine` (launch.cpp) uses when the "Disable Fog" setting
is on. The string is `+DisableFox` and the engine reads `DisableFog`
(CShell.dll and NMCShell.dll), so the engine does not get the setting.
`CLIENT.EXE` loads `launch.dll` for its command line only when it does
not get one. `BLOOD2.EXE` writes its own command line with the correct
`+DisableFog 1`, so a start through `BLOOD2.EXE` does not show the bug.
The string must be `+DisableFog`. Shogo's
`Launch.dll` has the same bug (shogosrc, `docs/RETAIL_BUGS.md`, where its
function is byte-identical).

Fixed in the modern build: src/engine/launch/launch.cpp
(`LITHTECH_MODERN`), MODERN.md B-B14.

### Blood II's LAUNCH.DLL reads Shogo's settings

Both games: LAUNCH.DLL 0x10001fbf (`ReadSettings`,
src/engine/launch/launch.cpp; byte-identical). `GetLithTechCommandLine`
gives Blood II's names (`blood2.rez`, the window title `Blood2`), but
`ReadSettings` opens the registry key `Monolith Productions\Shogo\1.0`.
Thus `CLIENT.EXE -launch` does not get the settings of the Blood II
launcher ("Disable Sound", "Commands" and the other settings). It gets
the settings of Shogo, if Shogo is installed. `ReadSettings` must open
`Monolith Productions\Blood2\1.0` (`LAUNCH_REG_APP`).

Fixed in the modern build: src/engine/launch/launch.cpp
(`LITHTECH_MODERN`), MODERN.md B-B15. There the settings are in the
section `Blood2\1.0` of `launcher.ini` (M-3).

### CLIENT.EXE -launch starts the game without the 2.1 patch

Both games: LAUNCH.DLL 0x10001780 (`GetLithTechCommandLine`,
src/engine/launch/launch.cpp; byte-identical). The command line has
`blood2.rez`, `sound.rez`, `custom` and `blood2p.rez`, but not
`blood2p2.rez` (the 2.1 patch) and not the Nightmare Levels rez files.
`BLOOD2.EXE` gives all of them. Thus `CLIENT.EXE -launch` runs the game
code of the 2.0 patch. `GetLithTechCommandLine` must give the same rez
files as `BLOOD2.EXE`.

Fixed in the modern build: src/engine/launch/launch.cpp
(`LITHTECH_MODERN`), MODERN.md B-B16. `CLIENT.EXE -launch` starts Blood
II, with `blood2p2.rez` and `blood2l.rez`. `Blood2NM.exe` starts The
Nightmare Levels.

### CLIENT.EXE -launch ignores the options that LAUNCH.DLL gives

Both games: CLIENT.EXE 0x40fa40 (`cm_RunCommandLine`,
src/engine/client/clientmgr.cpp; byte-identical). With `-launch`,
`BuildCommandLine` (0x403d50, client.cpp; byte-identical) gets the full
command line from `LAUNCH.DLL`. The engine uses it for the rez files and
the window title. But `cm_RunCommandLine` reads the `+name value` options
from `__argv`, the command line that Windows gave to `CLIENT.EXE`. Thus
no option of the launcher (`+DisableMusic 1`, `+DisableFog 1`, the saved
commands and the others) has an effect. This hides the two bugs of
`LAUNCH.DLL` above. `cm_RunCommandLine` must read the command line that
`BuildCommandLine` made.

Fixed in the modern build: src/engine/client/client.cpp
(`LITHTECH_MODERN`), MODERN.md B-B20.

### The registry manager says that it deleted a key when it did not

Both games: LAUNCH.DLL 0x10002c8a (`CRegMgr::DeleteApp`), and also
`DeleteSubKey` and `DeleteUnderSubKey` (src/lithshared/RegMgr/regmgr.cpp,
`REGMGR_DELETE_TRUE`; byte-identical). The functions call
`RegDeleteKey` and always return `TRUE`. They do not look at the result.
The functions must return `FALSE` when `RegDeleteKey` does not return
`ERROR_SUCCESS`. Nothing in LAUNCH.DLL calls them, so the bug has no
effect in the game.

Fixed in the modern build: src/lithshared/RegMgr/regmgrfile.cpp,
MODERN.md M-3. That file replaces these functions, and each one gives the
result of its write to `launcher.ini`.

### The launcher starts the game when the user cancels the detail dialog

The Nightmare Levels: BLOOD2.EXE 0x4054c0 (`LaunchGame`,
src/Blood2/Launcher/launcher.cpp; byte-identical). On the first start, or
when "Restore factory default settings" is on, `LaunchGame` shows the
DETAIL dialog (`DoDetailDialog`, 0x4064b0), but it does not examine the
result. If the user cancels the dialog, the game starts all the same,
with no detail level. `LaunchGame` must return `FALSE` when the dialog
gives 0 (as NOLF's launcher does). Shogo's launcher has the same bug.
The DETAIL dialog has no cancel button and no system menu, thus in
practice only a dialog that fails (-1) shows the bug.

Fixed in the modern build: src/Blood2/Launcher/launcher.cpp, MODERN.md
B-B05. `Blood2.exe` and `Blood2NM.exe` do not show the dialog (B-1).

### Long custom rez lists overflow the launcher's stack

The Nightmare Levels: BLOOD2.EXE 0x401d30 (`SaveRezFiles`) and 0x401e40
(`LoadRezFiles`), src/Blood2/Launcher/dlgcustom.cpp; byte-identical.
`SaveRezFiles` joins the names of the selected rez files into a buffer
of 2048 bytes on the stack, with no length test. `LoadRezFiles` copies
each name of the registry value "Rez Files" into a buffer of 128 bytes,
with no length test. Many files, or a long name, write past the
buffers. The two functions must stop at the end of their buffers.

Fixed in the modern build: src/Blood2/Launcher/dlgcustom.cpp, MODERN.md
B-B06. `SaveRezFiles` stops at the first name that does not fit, and
`LoadRezFiles` does not use a name that is too long.

### A long value in autoexec.cfg overflows the launcher's stack

The Nightmare Levels: BLOOD2.EXE 0x403030
(`CDisplayModes::ReadDisplayConfig`, src/Blood2/Launcher/dlgdisplay.cpp;
byte-identical). A line can have 511 characters, but the buffers for the
values have 128 or 64 bytes, and `strcpy` does not examine the length.
If a value is empty, the code reads one character before the buffer.
The function must limit each copy to its buffer. `ParseAutoexec`
(src/Blood2/Launcher/launcher.cpp) has the same code for
`UseDx6Commands` and `NumRuns` (buffers of 64 bytes).

Fixed in the modern build: src/Blood2/Launcher/dlgdisplay.cpp and
launcher.cpp (src/modern/launcher/bb07_cfgvalue.h), MODERN.md B-B07.

### The launcher does not close a process snapshot

The Nightmare Levels: BLOOD2.EXE 0x408990 (`ExistProcess`,
src/Blood2/Launcher/Utils.cpp; byte-identical). When it finds the
process, the function returns before it closes the ToolHelp snapshot
handle. The handle stays open until the launcher stops. The function
must call `CloseHandle` before it returns.

Fixed in the modern build: src/Blood2/Launcher/Utils.cpp, MODERN.md
B-B08 (both returns: the full path and the module name).

### The autorun menu does not close its process snapshot when it finds the process

Both games (the disc's menu): AUTORUN.EXE 0x4015f0 (`ExistProcess`,
src/AutoRun/Utils.cpp; our function is byte-identical). The function
makes a snapshot of the processes (`CreateToolhelp32Snapshot`). When it
finds the process, it returns `TRUE` and does not close the snapshot
handle. Only the path that returns `FALSE` calls `CloseHandle`. Thus each
call that finds the process leaks one handle. When `WinMain` gets
`TRUE` from the function, it stops the program. Thus the leak has no
effect that a player can see. The function must call `CloseHandle(hProcessSnap)`
before each `return(TRUE)`.

Fixed in the modern build: src/AutoRun/Utils.cpp, MODERN.md B-B09. The
modern build compiles `AUTORUN.EXE` but does not put it in the game
directory (MODERN.md, B-1).

### A lightmapped world polygon with more than 80 vertices overflows the stack

Both games: D3D.REN 0x1000cb80 (`d3d_QueueLightmapPoly`,
src/engine-blood2/d3d/lmsurfaces.cpp; our function is byte-identical).
When the view clips the polygon, the function writes the vertices of the
polygon into a local array of 80 vertices (32 bytes each). It does not
examine the vertex count. A polygon with more than 80 vertices (with
the extra vertices that fix the T-junctions) writes past the array and
damages the stack. Shogo has the same mistake (a 64-entry array in
`d3d_DrawLMPoly`). The function must limit the count to the size of the
array, or draw the polygon without the lightmap.

Fixed in the modern build: src/engine-blood2/d3d/lmsurfaces.cpp
(`d3d_QueueLightmapPoly`, the clipped path) and lmworld.cpp
(`d3d_DrawLMTexGroup`, the same 80-entry array in the texture pass),
MODERN.md M-B10 (`LITHTECH_MODERN`, shogosrc's `CLIP_MAXVERTS` of
`common_draw.h`). The two functions skip a clipped polygon of more than
64 vertices: the clippers (below) have room for 64 vertices and the six
that they can add. A polygon that the view does not clip does not use
the array, and it is drawn as before. The legacy build does not change.

### A world polygon with more than 64 vertices overflows the stack in the multi-pass lightmaps

Both games: D3D.REN 0x10037b60 (`d3d_DrawLMPoly`) and 0x1003b0a0
(`d3d_DrawLMOnlyPoly`), both in src/engine-blood2/d3d/drawlightmaps_new.cpp,
and 0x1003c3f0 (`d3d_DrawPanLMPoly`,
src/engine-blood2/d3d/drawpanlmpoly_new.cpp). Each function writes all
the vertices of the polygon into a local array of 64 vertices (32 bytes
in `d3d_DrawLMOnlyPoly`, 36 bytes in the other two). It does not
examine the vertex count. A polygon with more than 64 vertices writes
past the array and damages the stack. Shogo has the same mistake (its
`d3d_DrawLMPoly` and `d3d_DrawLMOnlyPoly`, `lmworld.cpp` and
`lmclip.cpp`, and `d3d_DrawPanLMPoly`, `drawlightmaps.cpp`). The
functions must limit the count to the size of the array.

Fixed in the modern build: src/engine-blood2/d3d/drawlightmaps_new.cpp
(`d3d_DrawLMPoly`, `d3d_DrawLMOnlyPoly`) and drawpanlmpoly_new.cpp
(`d3d_DrawPanLMPoly`), MODERN.md M-B10 (`LITHTECH_MODERN`). Each
function skips a polygon of more than 64 vertices (shogosrc's
`CLIP_MAXVERTS`), as shogosrc's functions do. The legacy build does not
change.

### A clipped polygon with more than 50 vertices overflows the clippers' stack

Both games: the clippers of the lightmap code in D3D.REN. In Blood II
these are the `LM_CLIP_PLANE` clippers in
src/engine-blood2/d3d/b2_lmclip.h and the `ClipLM*` clippers in
src/engine-blood2/d3d/b2_lmvclip.h. They are inline in the functions of
the two entries above. In Shogo they are the `ClipLM*` functions in
`lmclip.cpp` and the clippers in `drawmodel_tri.cpp`. Each clipper keeps
one "inside" flag for each vertex in a local array of 50 entries. It
does not examine the vertex count. A polygon with more than 50 vertices,
at a clip plane, writes past the array and damages the stack. The
clippers must limit the count to the size of the array.

The clip output of the 0x24-byte vertices also has a fixed size:
`d3d_DrawMultiPassPolies` (shogosrc's drawlightmaps.cpp) gives them
`clipBuffer[512]` through `g_pLMClipBuffer`, and each clipper moves the
pointer two times its vertex count.

The clippers `ClipNear` to `ClipFar` (shogosrc's drawmodel_tri.cpp, the
same source in both games) put their output in the clip scratch buffer
of the frame, `g_pClipScratch`. This is `FrameInfo` (d3d_draw.cpp), 300
vertices of 0x20 bytes on the stack of `d3d_RenderScene`. The sky, the
sprites, the poly grids, the models and the world clippers all use it.
Each clipper moves the pointer two times its vertex count and adds one
vertex at most. When the 6 planes cut a polygon of n vertices, the
clippers use up to 12 * n + 42 vertices: more than 300 for n = 22.
Retail does not compare the count (shogosrc found this in Shogo's
`ClipNear`, at 0x10005f20 of its d3d.ren).

Fixed in the modern build: src/engine-blood2/d3d/b2_lmclip.h and
b2_lmvclip.h (`inside[CLIP_INSIDE]`), with shogosrc's common_draw.h and
drawlightmaps.cpp (`clipBuffer[LMCLIP_BUFFER]`), MODERN.md M-B10
(`LITHTECH_MODERN`). In the modern build `inside[]` has 70 entries and
the clip buffer 840, and the callers above skip a polygon of more than
64 vertices. `ClipNear` to `ClipFar` skip a polygon of more than
`CLIP_INSIDE` (70) vertices, and `FrameInfo` has room for `CLIP_SCRATCH`
= 2 * 6 * 71 = 852 vertices (d3d_draw.cpp, with a test at compile time;
shogosrc 3b54651). The legacy build keeps 50, 512 and 300. Both renderers of the
modern build, `d3d6.ren` and `d3d9.ren` (M-21), compile these files.

### The renderer writes a console line for each polygon of a pan texture surface

Both games: D3D.REN 0x1003c3f0 (`d3d_DrawPanLMPoly`,
src/engine-blood2/d3d/drawpanlmpoly_new.cpp; our function is
byte-identical). For each polygon that it draws, the function calls
`g_pStruct->ConsolePrint` with "X: %.3f, Y: %.3f, SX: %.7f, SY: %.7f"
and the four pan texture values. This is probably debug code. A level
with many pan texture polygons fills the console and makes the frame
slower. The function must not print the values.

Fixed in the modern build: src/engine-blood2/d3d/drawpanlmpoly_new.cpp,
MODERN.md B-B13 (`BLOOD2SRC_MODERN`). Shogo's
`d3d_DrawPanLMPoly` has no such line. Both renderers of the modern build
(`d3d6.ren`, `d3d9.ren`) do not write it.

### The RangeScale console command reads one argument past the end

Both games: CLIENT.EXE 0x417500 (`con_RangeScale`,
src/engine/client/consolecommands.cpp). The function accepts 5
arguments (`cmp eax,5; jl`), but it reads 6: `argv[5]` (`[esi+0x14]`) is
the pre-center offset. With 5 arguments, the engine reads the pointer
after the last argument, and `atof` reads from that address. The game
menus (`CMenuJoystickAxisBase::DoRangeScale`) and the saved
`autoexec.cfg` always give 6 arguments, so only a command that a player
types shows the bug. The function must accept 6 arguments or more, or
use 0 for the offset when there are 5. Shogo has the same function.

Fixed in the modern build: src/engine/client/consolecommands.cpp
(`LITHTECH_MODERN`: 6 arguments or more), MODERN.md M-B01 (shogosrc).

### The LeakFile console command never shows its usage

Both games: CShell.dll 0x100638fb and NMCShell.dll 0x10066c4b
(`LeakFileFn`, src/Blood2/ClientShellDLL/BloodClientShell.cpp). The
function shows `LeakFile <filename>` only when `argc < 0`, which cannot
occur. With no argument, it gives `argv[0]` to `LoadLeakFile`. The test
must be `argc < 1`, as in `ConnectFn`.

Fixed in the modern build: src/Blood2/ClientShellDLL/BloodClientShell.cpp,
MODERN.md B-B02.

### The "only goal scores" multiplayer setting is not saved

Both games: CShell.dll 0x100814b9 and NMCShell.dll 0x10085086, in
`NetStart_DoWizard` (src/Blood2/ClientShellDLL/NetStart.cpp). The code
writes `s_bNetOnlyFlagScores` as "NetOnlyFlagScores", then it writes
`s_bNetOnlyGoalScores` with the same name, "NetOnlyFlagScores". Thus the
"only goal scores" setting (soccer) replaces the "only flag scores"
setting (capture the flag), and "NetOnlyGoalScores" is never saved. On
the next start, the wizard reads the goal value into the flag setting,
and the goal setting is off. The second call must use
"NetOnlyGoalScores".

Fixed in the modern build: src/Blood2/ClientShellDLL/NetStart.cpp,
MODERN.md B-B03.

### The Chosen knife cheat does nothing in Blood II

Blood II only: CShell.dll 0x1007a8c1 (`CCheatMgr::Process`,
src/Blood2/ClientShellDLL/MessageMgr.cpp). The game accepts the cheat
code and does nothing. `CHEAT_KNIFE` (31) comes after
`CHEAT_LIFELEECH` (30) in `CheatCodes` (src/Blood2/Shared/SharedDefs.h),
but without `_ADD_ON`, `CHEAT_LASTWEAPON` is `CHEAT_LIFELEECH`. Thus the
weapon test (`>= 0xf`, `<= 0x1e`) does not include the knife, and the
switch sends 31 to its default case (the index table entry at
0x1007ab71 is 0x16, the exit at 0x1007aae7). The server
(`CPlayerObj::ProcessCheat`, PlayerObj.cpp) has the same range. In The
Nightmare Levels, `CHEAT_LASTWEAPON` is `CHEAT_FLAYER`, so the cheat
gives the knife. In Blood II, `CHEAT_LASTWEAPON` must be `CHEAT_KNIFE`.

Fixed in the modern build: src/Blood2/Shared/SharedDefs.h, MODERN.md
B-B04. The client (`CCheatMgr::Process`) and the server
(`CPlayerObj::ProcessCheat`) use the same range. The server gives weapon
`CHEAT_KNIFE - CHEAT_FIRSTWEAPON + 1` = 31 - 15 + 1 = 17, `WEAP_MELEE`,
the knife, as in The Nightmare Levels.

### A long GameSpy "secure" challenge overflows the dedicated server's stack

Both dedicated servers: BLOOD2SV.EXE 0x41cb60, B2NMSRV.EXE 0x41cc10
(`CGameSpyMgr::OnSecureQuery`, from GameSpyMgr.lib, which the release
ships as a binary only; the bytes at these addresses are the library's
`GameSpyMgr.obj`). The server gives each UDP packet that starts with a
backslash and comes to its game port (and each packet to its query port,
the game port + 166) to `CGameSpyMgr::OnQuery`, when "Communicate with
GameSpy" is on (the default). For `\secure\<value>`, `OnSecureQuery`
copies the value with `strcpy` into a buffer of 64 bytes on the stack,
then encrypts its first 6 bytes. A value of 64 characters or more writes
past the buffer, onto the saved registers and the return address. Any
computer that can send a UDP packet to the server can do this. The
function must copy at most the 6 bytes that it uses.

Fixed in the modern build: src/modern/gamespy/b10_gamespymgr.cpp
(`CGameSpyMgr::OnQuery`, `OnSecureQuery`), MODERN.md B-10. The modern
build does not link GameSpyMgr.lib.

### The dedicated server gives its frag limit to GameSpy as a second time limit

Both dedicated servers: BLOOD2SV.EXE 0x404560, B2NMSRV.EXE 0x4045c0
(`CMyGameSpyMgr::OnRulesQuery`, src/Blood2/Blood2Serv/MyGameSpyMgr.cpp;
our function is byte-identical). The answer to the `\rules\` query has
the key `timelimit` two times: first the time limit, then the frag
limit. A server browser shows one of the two values as the time limit,
and it shows no frag limit. The second key must be `fraglimit`.

Fixed in the modern build: src/Blood2/Blood2Serv/MyGameSpyMgr.cpp,
MODERN.md B-10.

### A long command line overflows the launcher's and the server's stack

The Nightmare Levels: BLOOD2.EXE 0x403e60 (`WinMain`) and 0x4054c0
(`LaunchGame`), src/Blood2/Launcher/launcher.cpp; both dedicated
servers: `CCoolServApp::InitInstance`, src/Blood2/Blood2Serv/CoolServ.cpp.
`WinMain` copies its command line into 256 bytes with `strcpy`.
`LaunchGame` copies the engine's command line (the rez stack, the custom
rez files, the options, the arguments and the saved commands) into 1024
bytes with `strcpy`. `WinMain` also writes the current directory and
`CLIENT.EXE` into 128 bytes, and reads only 125 characters of the
program's path. `InitInstance` copies the server's command line into 256
bytes with `strcpy`. A long command line, many custom rez files or a deep
game directory write past these buffers. The copies must stop at the
end of their buffers, or the strings must stay in buffers of their own
size.

Fixed in the modern build: src/Blood2/Launcher/launcher.cpp and
src/Blood2/Blood2Serv/CoolServ.cpp, MODERN.md B-B10.

### The warp gate effect uses the ramp-up time when it ramps down

Both game DLL sets: CShell.dll 0x10046e91 and NMCShell.dll 0x1004a081
(`CWarpGateSpriteFX::Update`), CShell.dll 0x100476bd and NMCShell.dll
0x1004a8ad (`CWarpGateParticleFX::Update`),
src/Blood2/ClientShellDLL/WarpGateFX.cpp; our functions are
byte-identical. The server object is `CClientWarpGateSFX`
(src/Blood2/ObjectDLL/ClientWarpGateSFX.cpp). When the object turns off,
the code compares the time with `m_fRampDownTime`, but it divides the
time by `m_fRampUpTime` to get the scale and the alpha of the sprite and
the alpha of the particles (CShell.dll 0x1004723b, 0x10047317 and
0x10047a30, `fdivs` of the ramp-up time at offset 0x20 and 0x90; the
compares use the ramp-down time at offset 0x24 and 0x94). When the two
times are not equal, the fade does not agree with the ramp-down time. If
the ramp-down time is longer, the sprite gets smaller than
`SpriteMinScale` (and can get a negative scale), and the alpha is 0
before the end. If the ramp-down time is shorter, the fade stops before
the alpha is 0, and the sprite then goes away at once. The code must
divide by `m_fRampDownTime`. Each warp gate object in the retail levels
(`SingularityMuzzleFlash`, `Magic-Gabriella`, `Magic-Ishmael`,
`Magic-Ophelia`, `Magic-Ressurrection`, all in BLOOD2.REZ) has equal
times (0.25, 1.0 or 0.5 seconds), thus the bug shows only in custom
levels.

Fixed in the modern build: src/Blood2/ClientShellDLL/WarpGateFX.cpp,
MODERN.md B-B17.

### The warp gate sprite writes console lines on each frame of its fades

Both game DLL sets: CShell.dll 0x10046e91 and NMCShell.dll 0x1004a081
(`CWarpGateSpriteFX::Update`, src/Blood2/ClientShellDLL/WarpGateFX.cpp;
our function is byte-identical). On each frame of the ramp-up and of the
ramp-down, the function calls `CPrint` two times, with "Scale: %f %f %f"
and "Alpha: %f %f %f %f" (ramp-up) or "Alpha: %f" (ramp-down) (CShell.dll
0x1004706b, 0x1004712d, 0x100472d5 and 0x1004737a; the strings are at
0x100b13fc to 0x100b1430). This is probably debug code. The retail
levels use this effect for magic and for the Singularity muzzle flash,
thus each use puts many lines in the console. The function must not
print the values.

Fixed in the modern build: src/Blood2/ClientShellDLL/WarpGateFX.cpp,
MODERN.md B-B18.

### The world goes faster than real time above 100 frames a second

SERVER.DLL 0x10026c3b (`CServerMgr::Update`,
src/engine/shared/servermgr.cpp; our function is byte-identical). The
client calls the server one time each frame. Each call is one tick, and
the tick time is the time since the previous call, held between 0.01 and
0.2 s. Above 100 frames a second each tick takes more game time than the
real time: at 200 frames a second the AI, the doors and the projectiles
go 2 times as fast.

Fixed in the modern build: src/engine/shared/servermgr.cpp, MODERN.md
M-10 (from shogosrc). A tick runs only when 10 ms have passed.

### The animations lose a fraction of a millisecond each frame

CLIENT.EXE 0x4019b0, 0x401ac0, 0x401bf0, 0x401c50
(`cm_UpdateParticleSystems`, `cm_UpdateAnimations`,
`cm_UpdateSurfaceSprites`, `cm_UpdatePolyGrids`,
src/engine/client/c_util.cpp) and SERVER.DLL 0x1001f2ab
(`sm_UpdateModel`, src/engine/shared/s_object.cpp; CLIENT.EXE expands it
in `FullObjectUpdate`, 0x44c3c0); our functions are byte-identical. The
trackers get `(int)(frame time * 1000)`. The fraction is lost each
frame. A frame time such as 0.004999 (a float difference of two times)
becomes 4 ms. The animations, and the weapons that fire at the rate of
their animations, are slower at high frame rates.

Fixed in the modern build: the same files, MODERN.md M-10 (from
shogosrc). The fraction stays for the next frame.

### The view springs and the head tilt are for each frame, not for each second

Both game DLL sets: CShell.dll 0x10069fef and NMCShell.dll 0x1006d5ea
(`CBloodClientShell::UpdateBob`), CShell.dll 0x1006a4d7 and NMCShell.dll
0x1006dad2 (`CBloodClientShell::UpdateHeadCant`),
src/Blood2/ClientShellDLL/BloodClientShell.cpp; our functions are
byte-identical. `UpdateBob` moves the view's height and the weapon's
height with two springs (damping 0.43 and 0.312, stiffness 0.625/0.112
and 0.5/0.047). It does one step of each spring each frame. Thus at a
high frame rate the view and the weapon go back to their rest heights
faster after a jump or a fall. `UpdateHeadCant` adds
`m_fCantIncrement` to the head tilt each frame while the player strafes:
at 120 frames a second the head tilts 4 times as fast as at 30.

Fixed in the modern build: BloodClientShell.cpp and
src/modern/cshell/b6_frametime.h, MODERN.md B-6. The springs do their
steps each 1/30 s, and the view shows the value between the last two
steps. The head tilt is for each 1/30 s.

### The music is silent on Windows NT and later

Blood II and The Nightmare Levels. The game ships Microsoft's Interactive
Music Architecture 2.5 runtime (the same files as Shogo's) without
`dslite.dll`. Its mixer, AM18.DLL, calls `GetVersionExA`. On Windows 95
and 98 it loads `dsound.dll`; on an NT system (Windows NT, 2000, XP and
later, and Wine) it loads only `dslite.dll` (AM18.DLL 0x353e466d,
0x353e40c0, 0x353e4040). That file is not in the game and not in
Windows. The load fails, the synthesizer is released, and the music
plays to no device. No error shows. This is a packaging bug, not a code
bug: the game's own code (IMA.DLL) is correct.

Fixed in the modern build: src/modern/dslite/ (from shogosrc), MODERN.md
M-15. The game directory has our `dslite.dll`, which forwards
`DirectSoundCreate` to the system's `dsound.dll`.

### The software renderer's window top uses the widths

SOFT.REN 0x10004580 (`soft_Init`, src/engine/soft/common_init.cpp). Our
function is not byte-identical, but the retail code at 0x100049c7 to
0x100049f5 does this: it calculates `(desktop width - mode width) / 2`
one time and writes it to the left and to the top of the window
rectangle. The top must be `(desktop height - mode height) / 2`. In a
window, the software renderer's window is then too low, or off the
bottom of the desktop.

Fixed in the modern build: src/engine/soft/common_init.cpp, MODERN.md
M-B07 (from shogosrc).

### The software renderer does not test for a surface that it cannot allocate

SOFT.REN 0x100114a0 (`CEdgeTable::AddPoly`, src/engine/soft/tagnodes.cpp).
`sb_Allocate` gives NULL when there is no memory for a new page of
surfaces. The code does not test the pointer. It gives it to
`soft_InitSurf`, which writes through it. The renderer then stops with an
access violation, only when the memory is full.

Fixed in the modern build: src/engine/soft/tagnodes.cpp
(`LITHTECH_MODERN`), MODERN.md B-B19. The renderer does not draw that
polygon.

### A menu function that takes a text calls itself

Both game DLL sets: `CMenuBase::AddLargeTextItemOption(char *, DWORD)`,
src/Blood2/ClientShellDLL/MenuBase.h. The function makes a string from
the text, and then calls itself with the text again, not the function
that takes the string. A call does not stop until the stack overflows.
No retail menu calls it, thus the DLLs do not have its code (the two
other forms are at CShell.dll 0x100518de and 0x1005272c). A new menu item
that uses it stops the game.

Fixed in the modern build: MenuBase.h, MODERN.md B-B11. The function
calls the form that takes the string.

### The joystick menu does not stop when the first joystick is not "Joystick 1"

Both game DLL sets: CShell.dll 0x1005b1cc and NMCShell.dll 0x1005e4bc
(`CMenuJoystickAxisBase::SetDeviceName`,
src/Blood2/ClientShellDLL/MenuJoystickAxis.cpp; our function is
byte-identical). The function looks in the list of joystick objects for
the device of `JOYSTICKDEVICENAME` (else "Joystick 1"), but the loop
does not go to the next object. When the first object is not of that
device, the loop does not stop. The main menus build the joystick menu
when the game starts (`CMainMenus::Init`), thus the game stops
responding before its first screen when a joystick with another name is
connected. In the modern build the engine's XInput pad (`##gamepad`,
M-17) is such a joystick.

Fixed in the modern build: MenuJoystickAxis.cpp, MODERN.md B-B12. The
loop goes to the next object.

### The steam elevator in the last City Hub has no exit

Blood II's `Worlds\02_CityHubC.dat` (BLOOD2.REZ), the City Hub after the
airship. The trigger `endcamtrigger` starts the camera `endcam` and the
elevator `steamelevator`, as in `02_CityHubB`. There, the exit `04_exit`
in the shaft loads the next level, and no event switches the camera off.
`02_CityHubC` has the trigger, the camera and the elevator, but not the
exit. A player on the elevator goes to the floor of the shaft and stays
there: the camera does not let the player move. We put the player at the
elevator for this test; we do not know if a player can get to it in the
usual game.

Not fixed: it is in the level, not in the code.

### The Seeing Eye and the orb views are narrower than the normal view

Both game DLL sets: CShell.dll 0x1006a74f and NMCShell.dll 0x1006dd4a
(`CBloodClientShell::SetCameraStuff`,
src/Blood2/ClientShellDLL/BloodClientShell.cpp; our function is
byte-identical). For the Seeing Eye and for the orb, the code calls
`DEG2RAD(m_DefFovX + 45)` to get a wider view (135 degrees). The macro
(src/Blood2/Shared/SharedDefs.h) is `((x*PI)/180)`, with no parentheses
around `x`. Thus the value is `(90 + 45*PI)/180`, 1.285 radians (73.6
degrees), not 2.356 radians (135 degrees): the view is narrower than the
normal view of 90 degrees, not wider.

Not fixed: the modern build keeps the retail view of these two cameras
(the players know it), and its field-of-view setting (B-3) does not
change it.

### A warp of more than 1000 lines overflows its tables, and the stack above 2000

Both games: CLIENT.EXE 0x40cf80 (`cis_WarpSurfaceToSurface`,
src/engine/client/clientde_impl.cpp) and 0x4300c0 (`cr_SetupWarp`,
src/engine/client/interface_helpers.cpp; both functions as retail: the
stack frame is 0x5dd8 bytes in both). `cis_WarpSurfaceToSurface` has two
edge tables on the stack, `DDWORD [1500][2]`: 12000 bytes each.
`cr_SetupWarp` writes one `WarpCoords` (12 bytes) for each line of the
warp, thus each table has space for 1000 lines, not 1500. A warp that
covers more than 1000 lines of the destination writes into the other
table (wrong edges); more than 2000 lines writes past the stack frame.
The client shell warps surfaces to the screen (`WarpSurfaceToSurface`),
for example when it loads a world. At 1920x1080 the tables overlap; at
3840x2160 (4K) the game stops with an access violation in
`cr_SetupWarp` before the loading screen. Retail's largest screen
modes have 1200 lines or fewer, so it did not stop there.

Fixed in the modern build: clientde_impl.cpp (`LITHTECH_MODERN`): the
tables have 12 bytes for each line, 8192 lines, outside the stack, and
the warp is clipped to them. MODERN.md M-B09 (shogosrc has the same
fix, 9866e44).

### One bad network message stops the server

Both games: BLOOD2SV.EXE and B2NMSRV.EXE through SERVER.DLL, and a game
that a player hosts through CLIENT.EXE (`CPacket::ReadType`,
src/engine/inc/packet.h; `OnSoundUpdatePacket`, SERVER.DLL 0x1001e728,
CLIENT.EXE 0x448cd0, src/engine/shared/s_net.cpp). `ReadType` does not
move the read position when there are not sufficient bytes. The loop of
`OnSoundUpdatePacket` reads two bytes at a time until there are no bytes
left. When one byte is left, the loop never stops. Thus one message of a
client, of an odd length, makes the server hang. We saw this with
`build/nettest.sh`. The list of the files in a file transfer
(`fts_ProcessPacket`) has the same loop.

Fixed in the modern build: src/engine/inc/packet.h and the files of
MODERN.md M-B35 to M-B40 (`LITHTECH_MODERN`, from shogosrc).

### A sound message stays in memory when a client is not in the world

Both games: SERVER.DLL 0x1001e291 and the server code in CLIENT.EXE
(`sm_AllocateMessage`, src/engine/shared/s_net.cpp). The server gives a
sound message to each client that is in the world. But it sets the
reference count of the message to the number of all the clients. Each
client that gets the message releases it one time. When a client is not
in the world (for example, it loads the level), the count does not become
0. The message and its nodes then stay in memory until the server stops.

Fixed in the modern build: the same file (`LITHTECH_MODERN`), MODERN.md
B-B21. The count is the number of clients that got the message, and a message
that no client got is released immediately.

### Many arguments, or a long argument, overflow the stack of CLIENT.EXE

Both games: CLIENT.EXE 0x403bf0 (`BuildCommandLine`,
src/engine/client/client.cpp) and 0x40f340 (`cm_RunCommandLine`,
src/engine/client/clientmgr.cpp; the name is ours). `BuildCommandLine`
copies the arguments into an array for 150 arguments on the stack, and
does not test their number. `cm_RunCommandLine` joins the name and the
value of each "+name value" pair in a buffer of 256 bytes with `sprintf`,
and does not test the length. The game stops at the start with more than
400 arguments, and with one value of 300 characters. The launcher gives
two arguments for each custom rez file.

Fixed in the modern build: the same files (`LITHTECH_MODERN`), MODERN.md
M-B23, from shogosrc. The arguments after the first 150 are not used, and
a pair that is too long is not used.

### The game can crash when it stops while the music system runs

Both games: IMA.DLL and Monolith's AM18.DLL (`music_TermDriver`,
CLIENT.EXE 0x43be60, src/engine/client/musicdriver.cpp). The engine frees
IMA.DLL when the game stops, and MSYNTH25.DLL and AM18.DLL go out of
memory with it. A timer thread of AM18.DLL can still be in its callback.
It then uses code that is not there. Also, `CIMAMgr::Term` (IMA.DLL
0x100020d0, src/engine/lib/IMAMgr/imamgr.cpp) releases the
engine object of IMUSIC25.DLL while that thread can be in it. And the
scheduler thread of IMUSIC25.DLL (0x35442c72) releases the events of a
section while `Stop` (0x354439e5) releases the same list, with no lock.
This can also occur when the music stops during the game. The game
then crashes, or does not stop. The settings are already saved.

Fixed in the modern build: src/engine/lib/IMAMgr/imamgr.cpp
and imasong.cpp (`LITHTECH_MODERN`), MODERN.md M-B92 (two of its three
parts are from shogosrc). The DLLs and the engine object stay until the
process ends, and a lock keeps the scheduler thread out of the lists.
