# The retail game's layout, for ext/tools/retailextract.py (it reads this
# file from build/; see its header): Blood II: The Chosen with The
# Nightmare Levels installed over it (2.1), as build/discs.py installs it
# from your own images of the European or the USA discs
# (out/retail/blood2-nm-eu, build/retail.sh).

# The archives, in the order of the rez stack that the launcher (BLOOD2.EXE,
# 0x4054c0) gives the engine: BLOOD2.REZ, SOUND.REZ, the "custom" directory,
# then the patch archives BLOOD2P.REZ (2.0), BLOOD2P2.REZ (2.1) and
# BLOOD2L.REZ (not shipped), and, for "Launch Nightmares" only,
# BLOOD2NM.REZ and BLOOD2NM2.REZ (not shipped). A later archive's file
# replaces an earlier one's.
REZ = ["BLOOD2.REZ", "SOUND.REZ", "BLOOD2P.REZ", "BLOOD2P2.REZ", "BLOOD2NM.REZ"]

# Data outside the archives (the DirectMusic music, the multiplayer
# characters), and the settings the game rewrites, kept as the retail copy.
# The other files in the game's root that the game reads: the default
# settings and the three detail levels that the options menu loads, and
# the console's background.
DATA_DIRS = ["MUSIC", "PLAYERS"]
RETAIL_COPIES = [("AUTOEXEC.CFG", "autoexec.cfg.retail"), ("DEFAULTS.CFG", "DEFAULTS.CFG"),
                 ("DETAILHI.CFG", "DETAILHI.CFG"), ("DETAILMD.CFG", "DETAILMD.CFG"),
                 ("DETAILLO.CFG", "DETAILLO.CFG"), ("CONSOLE.PCX", "CONSOLE.PCX")]

# THIRD-PARTY RUNTIME: Smacker (the movies), Miles (MSS32.DLL, its 16-bit
# half and its 3D providers) and the Microsoft Interactive Music
# Architecture runtime that IMA.DLL drives (IMUSIC25.DLL, MSYNTH25.DLL,
# AM18.DLL, IMRT*.DLL): licensed middleware with no source. Every binary of
# Monolith's links the C runtime statically.
THIRD_PARTY_SMACKER = {"smackw32.dll"}
THIRD_PARTY_MILES = {"mss32.dll", "mss16.dll", "mssb16.tsk", "mssa3d.m3d", "mssds3dh.m3d",
                     "mssds3ds.m3d", "msseax.m3d", "mssfast.m3d"}
THIRD_PARTY_IMA = {"imusic25.dll", "msynth25.dll", "am18.dll", "imrt25.dll", "imrt3225.dll",
                   "imrt1625.dll"}
THIRD_PARTY_NAMES = THIRD_PARTY_SMACKER | THIRD_PARTY_MILES | THIRD_PARTY_IMA
# The modern build (build/all.sh sets BLOOD2SRC_MIDDLEWARE=open) takes only
# the IMA runtime from the retail game: OpenMiles and our Smacker player
# (OPEN_RUNTIME, build/ext.sh) take the place of Miles and Smacker. It takes
# no 16-bit Miles (MSS16.DLL, MSSB16.TSK, for Windows 9x only) and no Miles
# 3D provider (*.M3D): OpenMiles has its own (docs/MODERN.md, M-13, M-14,
# M-X1). The IMA runtime gets our dslite.dll (OPEN_RUNTIME, M-15), without
# which it is silent on Windows NT and later and under Wine.
# THIRD_PARTY_LEGACY: the retail files that only the legacy build
# takes (build/mkinstall.py: the block "legacy" of docs/INSTALL.md).
THIRD_PARTY_LEGACY = THIRD_PARTY_SMACKER | THIRD_PARTY_MILES
import os as _os
if _os.environ.get("BLOOD2SRC_MIDDLEWARE") == "open":
    THIRD_PARTY_NAMES = THIRD_PARTY_IMA

# The engine's binaries, ours to build: the engine (CLIENT.EXE), its server,
# the Direct3D and software renderers, the message strings, the launcher's
# command-line DLL, the music driver and the software sound driver.
BUILT_ENGINE = ["CLIENT.EXE", "SERVER.DLL", "D3D.REN", "SOFT.REN", "DE_MSG.DLL", "LAUNCH.DLL",
                "IMA.DLL", "SOFTSND.DLL"]

# The retail images the checks compare against: the engine; the launcher
# BLOOD2.EXE (The Nightmare Levels', which replaces Blood II's SafeDisc one);
# the two dedicated servers; the disc's autorun menu, which setup copies
# too; and the two sets of game DLLs, each from the archive its game loads
# them from: Blood II 2.1's from BLOOD2P2.REZ (the last in Blood II's stack;
# BLOOD2.REZ holds the same four files), The Nightmare Levels' from
# BLOOD2NM.REZ, under names apart from Blood II's.
REFERENCE = BUILT_ENGINE + ["BLOOD2.EXE", "BLOOD2SV.EXE", "B2NMSRV.EXE", "AUTORUN.EXE"]
REFERENCE_GAME = [("CSHELL.dll", "CShell.dll", "BLOOD2P2.REZ"),
                  ("OBJECT.lto", "Object.lto", "BLOOD2P2.REZ"),
                  ("CRES.dll", "CRes.dll", "BLOOD2P2.REZ"),
                  ("SRES.dll", "SRes.dll", "BLOOD2P2.REZ"),
                  ("CSHELL.dll", "NMCShell.dll", "BLOOD2NM.REZ"),
                  ("OBJECT.lto", "NMObject.lto", "BLOOD2NM.REZ"),
                  ("CRES.dll", "NMCRes.dll", "BLOOD2NM.REZ"),
                  ("SRES.dll", "NMSRes.dll", "BLOOD2NM.REZ")]

# The modern build's replacements (build/ext.sh, into out/ext/), and where
# each comes from (`retailextract.py openruntime`; EXT in MANIFEST.txt).
OPEN_RUNTIME = [
    ("smackw32.dll", "src/modern/smackw32 + ext/ffmpeg: our Smacker player"),
    ("mss32.dll", "ext/openmiles: OpenMiles (Miles 5.0f exports)"),
    ("dslite.dll", "src/modern/dslite: DirectSoundCreate for the IMA runtime (M-15)"),
]

# The movies, which the modern build puts in the game directory (from a
# "Custom" install's MOVIES folder, build/retail-files.txt), where the game
# finds them without the CD (docs/MODERN.md, M-13). The legacy game
# directory does not take them, as a "Normal Install" has none.
MOVIES = ["MOVIES/MONOLITH.SMK", "MOVIES/GTI.SMK", "MOVIES/INTRO.SMK"]

# --- the public archive's install scripts (build/mkinstall.py) ------------
# The game's data is copied out of the player's own images of the two discs,
# Blood II and The Nightmare Levels (European or USA), by
# build/game-scripts/linux-install.sh, windows-install.ps1 and
# mac-install.command, with the list that build/mkinstall.py writes from
# build/retail-files.txt (each file is on a disc in one piece: "W copy").
# The Nightmare Levels' disc has Blood II's last update, 2.1, already
# (docs/PLAN.md, "The retail game"), thus the scripts ask for the two discs
# only, and assets/ holds no data of an update. Each script also has the
# modes --prepare and --verify (docs/INSTALL.md, "Manual install").
#
# INSTALL_SETS: the sets of discs that the scripts install from, with the
# ids of build/retail-files.txt's D lines. INSTALL_SECTORS: the number of
# sectors of each disc's redump dump (redump's "Sectors"). The scripts find
# an image by the size and the SHA-256 of its .iso (2048 bytes a sector):
# the size is this number of sectors, the SHA-256 is the .iso's line in
# isos/SHA256SUMS. (A D line of build/retail-files.txt gives the ISO 9660
# volume only, which is shorter than the dump.)
#
# The European discs (redump 1883 and 34704) and the USA discs (Blood II:
# 12130, or its "Rev 1", 31980; The Nightmare Levels: 20189) give the same
# game: The Nightmare Levels' discs have the same files, and the Blood II
# discs differ only in files that the game directory does not take, but the
# first USA Blood II disc's SOUND.REZ (the same resources, other times in
# its directory: build/retail-files.txt has both). Thus each pair of one
# Blood II disc and one Nightmare Levels disc is a set.
INSTALL_SETS = [("Europe", ["b2", "nm"]),
                ("USA", ["b2us", "nmus"]),
                ("USA-Rev-1", ["b2us1", "nmus"]),
                ("Europe+USA", ["b2", "nmus"]),
                ("USA+Europe", ["b2us", "nm"]),
                ("USA-Rev-1+Europe", ["b2us1", "nm"])]
INSTALL_SECTORS = {"b2": 335561, "nm": 275128, "b2us": 328125, "b2us1": 328131, "nmus": 274988}
# INSTALL_TAG is the word in the scripts' data markers
# (__BLOOD2_INSTALL_DATA__, #__BLOOD2_PS__, BLOOD2INSTALL);
# INSTALL_BAT_HEADER is the .bat's header. The .bat gives the mode to the
# PowerShell in BLOOD2SRC_MODE, not as an argument: `powershell -File` reads
# `--prepare` as the name of a parameter.
INSTALL_TAG = "BLOOD2"
INSTALL_BAT_HEADER = r"""@echo off
rem windows-install.bat -- install the game data from your Blood II discs.
rem
rem   Drop the images of the two discs -- Blood II: The Chosen and The
rem   Nightmare Levels, European or USA -- onto this file, or put them in this
rem   folder or the one above it and double-click it. The Nightmare Levels'
rem   disc has Blood II's 2.1 update: you need no update. An image is a plain
rem   .iso, a raw .bin (or its .cue), or a .zip that holds the .bin; a .bin
rem   or .zip is first converted to a temporary .iso in this folder (up to
rem   0.7 GB a disc, removed at the end).
rem
rem   windows-install.bat --prepare   prepares the retail files that you
rem                                   copied here yourself: zeros over the
rem                                   retail game DLLs in the .rez archives
rem   windows-install.bat --verify    checks the retail files here against
rem                                   RETAIL.sha256
rem
rem It checks each image's SHA-256, copies the game's data out of them into
rem this folder and checks every file it writes. Then it does what
rem --prepare and --verify do. Nothing is installed or run from them. In the
rem legacy build it then registers the game as the two setups did (the
rem registry values the retail launcher reads). The modern build writes
rem nothing to the registry: its programs need nothing there.
setlocal
set "BLOOD2SRC_SELF=%~f0"
set "BLOOD2SRC_PS1=%TEMP%\blood2-install-%RANDOM%%RANDOM%.ps1"
set "BLOOD2SRC_MODE=install"
if /i "%~1"=="--prepare" set "BLOOD2SRC_MODE=prepare"
if /i "%~1"=="--verify" set "BLOOD2SRC_MODE=verify"
powershell -NoProfile -ExecutionPolicy Bypass -Command "$t=[IO.File]::ReadAllText($env:BLOOD2SRC_SELF); $m='#'+'__BLOOD2_PS__'; $a=$t.IndexOf($m); $b=$t.IndexOf($m,$a+1); [IO.File]::WriteAllText($env:BLOOD2SRC_PS1,$t.Substring($a,$b-$a))"
if errorlevel 1 goto failed
if not "%BLOOD2SRC_MODE%"=="install" goto mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%BLOOD2SRC_PS1%" "%~f0" %*
goto ran
:mode
powershell -NoProfile -ExecutionPolicy Bypass -File "%BLOOD2SRC_PS1%" "%~f0"
:ran
set "BLOOD2SRC_RC=%errorlevel%"
del "%BLOOD2SRC_PS1%" 2>nul
pause
exit /b %BLOOD2SRC_RC%
:failed
echo Could not start PowerShell.
pause
exit /b 1"""
