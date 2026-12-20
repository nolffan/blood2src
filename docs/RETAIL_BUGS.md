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

**Fixed so far** (in the modern build): none yet.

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

Not fixed yet.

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

Not fixed yet: it waits for package 6 (`LAUNCH.DLL`).
