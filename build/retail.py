# The retail game's layout, for ext/tools/retailextract.py (it reads this
# file from build/; see its header): Blood II: The Chosen (Europe) with The
# Nightmare Levels (Europe) installed over it, as build/discs.py installs it
# from your own disc images (out/retail/blood2-nm-eu, build/retail.sh).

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
THIRD_PARTY_NAMES = {"smackw32.dll", "mss32.dll", "mss16.dll", "mssb16.tsk", "mssa3d.m3d",
                     "mssds3dh.m3d", "mssds3ds.m3d", "msseax.m3d", "mssfast.m3d",
                     "imusic25.dll", "msynth25.dll", "am18.dll", "imrt25.dll", "imrt3225.dll",
                     "imrt1625.dll"}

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

# The modern build's replacements (none yet: docs/MODERN.md).
OPEN_RUNTIME = []
