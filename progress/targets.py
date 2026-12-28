"""What the scoreboard scores: the binaries of Blood II: The Chosen 2.1 with
The Nightmare Levels (both game DLL sets), and where each one's own code,
and ours, is.

ext/tools/progress.py and ext/tools/ratchet.py read this file and nothing
else about the project, so they know no binary by name: a binary is added
here, not in the tools. Plain data, with the evidence for every address
beside it.

TARGETS, one dict per shipped binary, in the README's order:

  label      the binary's name, as the README and functions.csv show it
  what       what it is, for the README
  kind       "image": scored function by function against the shipped
             image's code; "resources": a resource-only image (or one with
             no code of its own), scored by its resources
  shipped    the retail binary, copied by build/reference.sh
  stem       the prefix of its files here and in out/reference/
             (<stem>-functions.csv)
  built      our build of it: a path or glob under the repository, or None
             while it has no source. Its link is read from the response
             file beside it (<built>.rsp): every object and library of ours
             it names is scored, and its .map places our functions. A
             target without a build scores as all unwritten
  optional   True: a missing build is expected (no source yet)
  app        [(lo, hi)]: the image's own code -- everything the scoreboard
             counts. Outside it are the C runtime (the static parts of
             libcmt.lib), MFC (nafxcw.lib) and the import thunks: status
             `crt`, listed, not counted
  middleware [(lo, hi)]: third-party code linked inside `app`: status
             `middleware`, listed, not counted
  third_party  link inputs of ours (file names) that build `middleware`:
             left out of our side

The reconstruction tools (ext/tools/tgt.py) read the same entries: a tool
is given a target by label or stem (`CLIENT.EXE`, `CLIENT`).

How the ranges were found: `ext/tools/libscan.py <image> <lib>...` puts
each library's functions in the image. Every image is Visual C++ 5.0 (its
objects have no @comp.id; link 5.10: COMPILERS.md), so the libraries are
those of msvc-5.00-7303 (VC5 SP3, the nearest held: the images' linker is
build 7287): libcmt.lib (libcmtd.lib for LAUNCH.DLL, a Debug build). The
three MFC images link MFC statically; VC5's MFC is not held, so VC6 RTM's
nafxcw.lib (msvc-6.00-8168) stands in, and finds the MFC 4.2 members that
did not change. Every image links the C runtime statically. The image's
own code ends where the first library's run of unique hits starts. Until
a binary has a link of ours, that boundary is "provisional", to be pinned
from our .map (which names the library of every function) once there is
one, as nolf2src did.
"""

import os

REFERENCE = "out/reference"     # build/reference.sh writes it
OUT = "out/progress"            # each run's functions.csv and summary.json
DATA = "progress"               # the recorded baseline and the evidence
README = "progress/README.md"   # the file holding the progress table (ratchet.py)
# The drives the build's tools see (build/env.sh, MKDEPS_DRIVES): a link
# response file names build.mk's XLIBS_ libraries on S:.
DRIVES = {"s": "src", "t": "ext/toolchains"}

# Every hex address cited in these source trees marks the address
# `attempted` in a target with `cites`.
CITED_SRC = []

# No prebuilt static library of the game's ships: every library is built
# from source and scored inside the binaries that link it.
LIBS = []
SHIPPED_LIB = None
SHIPPED_AS = {}
SHIPPED_ENV = None

DRIVER_OBJS = set()

# The data-table check (ext/tools/datatabcheck.py; guides/14_progress.md
# "The data-table check"): every image target's initialised tables, entry by
# entry, against retail, held to progress/datatab-known.txt. The masked
# comparison cannot see a wrong entry in a table of function pointers
# (shogosrc's data audit of 2026-12-22 found g_ObjectTypeFns and
# g_ModelRefType so).
DATATAB = True
# progress.py: look-alike functions (the same masked bytes) are paired by
# what they call, read and store (ext/tools/pairverify.py), not by name
# order. This moves names in pairs.csv and progress/hashes/identical.tsv,
# not counts.
PAIR_SWAPS = True

# The release's prebuilt libraries (Misc/: StdLith, LTGUIMgr, GameSpyMgr,
# BareList), which our links take from progress/reference/ until each is
# built here (build/build.mk, "The prebuilt libraries"): Monolith's code,
# left out of our side, so that what they put in our images neither matches
# nor counts as ours. A library comes off this list when we build it.
# OUR_LIBS: the ones we build (build/build.mk's OUR_LIBS), scored as ours.
OUR_LIBS = ["LTGUIMgr", "BareList"]
PREBUILT_LIBS = sorted(f for f in os.listdir(os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "reference/Misc"))
    if f.endswith(".lib") and f[:-4] not in OUR_LIBS)

TARGETS = [
    # ---- the engine (LithTech 1.0; shogosrc's source, src/engine/) -------
    dict(label="CLIENT.EXE", what="the engine", kind="image",
         shipped=REFERENCE + "/CLIENT.EXE", stem="CLIENT",
         built="src/engine-blood2/projects/Client/Release/CLIENT.EXE", optional=True,
         # Pinned from our map (CLIENT.map) and retail's bytes. The code of
         # the engine ends at 0x4683c0: there are the import thunks of
         # dplayx.dll and dinput.dll (`jmp [ ]`, 0x4683c0 .. 0x4683d8) and
         # the data tables of dinput.lib (the DIDATAFORMATs, to 0x4686b8).
         # Then StdLith and Monolith's other libraries, from 0x4686c0, and
         # libcmt.lib from fpinit.obj's _fpmath (0x46c2c0: calls
         # _cfltcvt_init, then fnclex) to .text's end. A lone 31-byte hit
         # of strftime.obj at 0x40aa50 is a look-alike, not the runtime.
         app=[(0x00401000, 0x004683c0), (0x004686c0, 0x0046c2c0)]),
    dict(label="SERVER.DLL", what="the engine's server", kind="image",
         shipped=REFERENCE + "/SERVER.DLL", stem="SERVER",
         built="src/engine-blood2/projects/Server/Release/server.DLL", optional=True,
         # provisional: libcmt.lib from 87ctriga.obj (0x1002c280: _CIsin
         # and _CIcos, `mov edx, table; jmp`), then sqrt.obj (0x1002c2a0);
         # a second run from strupr.obj (0x100406e0). What is between the
         # two runs is RezMgr and Lith (0x1003d3b0..0x100406d0; the link
         # order is StdLith libcmt Lith RezMgr, Server.dsp), then the
         # import thunk of one KERNEL32 function (0x100406d0). The three
         # import thunks of dplayx.dll are at 0x1002bc5c .. 0x1002bc6e,
         # before StdLith (0x1002bc70).
         app=[(0x10001000, 0x1002bc5c), (0x1002bc70, 0x1002c280),
              (0x1003d3b0, 0x100406d0)]),
    dict(label="D3D.REN", what="the Direct3D renderer", kind="image",
         shipped=REFERENCE + "/D3D.REN", stem="D3D",
         built="src/engine-blood2/projects/D3DRen/Release/D3D.REN", optional=True,
         # icl 3.0 /Qip: a stack entry X. and its register entry X are one
         # function (ext/tools guides/14_progress.md).
         icl_stack_entries=True,
         # Pinned from our map (D3D.map) and retail's bytes: the objects
         # end at 0x10041070, where the import thunks of ddraw.dll are
         # (`jmp [ ]`, 0x10041070 .. 0x1004107c). Then StdLith's
         # struct_bank.obj (0x10041080 .. 0x100411ae), then Intel's
         # libmmt.lib (sqrt, floor, sin, cos, modf) from 0x100411b0 and
         # libcmt.lib from 0x10041450 to .text's end.
         app=[(0x10001000, 0x10041070), (0x10041080, 0x100411b0)]),
    dict(label="SOFT.REN", what="the software renderer", kind="image",
         shipped=REFERENCE + "/SOFT.REN", stem="SOFT",
         built="src/engine-blood2/projects/SoftRen/Release/SOFT.REN", optional=True,
         icl_stack_entries=True,
         # Pinned from our map and retail's bytes: the objects end at
         # 0x100284b0, where the import thunks of ddraw.dll are (`jmp [ ]`,
         # 0x100284b0 .. 0x100284bc). Then StdLith's struct_bank.obj
         # (0x100284c0 .. 0x1002862e), then Intel's libmmt.lib from
         # 0x10028630 and libcmt.lib from 0x10028810 to .text's end.
         app=[(0x10001000, 0x100284b0), (0x100284c0, 0x10028630)]),
    dict(label="SOFTSND.DLL", what="the software sound driver", kind="image",
         shipped=REFERENCE + "/SOFTSND.DLL", stem="SOFTSND",
         built="src/engine-blood2/projects/SoftSnd/Release/SoftSnd.dll", optional=True,
         # Pinned from our map (SoftSnd.map; the link order is libcmt
         # StdLith Lith dsound DSndMgr, SoftSnd.dsp) and retail's bytes:
         # softsnd.obj 0x10001000 .. 0x10003b30, then libcmt.lib from
         # vsprintf.obj (0x10003b30). Monolith's libraries, built here from
         # src/lithshared/, are in two runs: StdLith's struct_bank.obj and
         # DSndMgr's dsndmgr.obj 0x1000ea10 .. 0x10010c30 (the import thunk
         # of RtlUnwind, `jmp [ ]`), and Lith's dslist.obj 0x100122d0 ..
         # 0x10012790 (the import thunk of DirectSoundCreate). Between the
         # two runs is libcmt.lib again, from log.obj (0x10010c40); after
         # the second, libcmt.lib from strstr.obj (0x100127a0).
         app=[(0x10001000, 0x10003b30), (0x1000ea10, 0x10010c30),
              (0x100122d0, 0x10012790)]),
    dict(label="IMA.DLL", what="the music driver (Interactive Music Architecture)",
         kind="image",
         shipped=REFERENCE + "/IMA.DLL", stem="IMA",
         built="src/engine-blood2/projects/IMA/Release/ima.dll", optional=True,
         # provisional: libcmt.lib from onexit.obj (0x10002cb0)
         app=[(0x10001000, 0x10002cb0)]),
    dict(label="LAUNCH.DLL", what="the launcher's command-line DLL", kind="image",
         shipped=REFERENCE + "/LAUNCH.DLL", stem="LAUNCH",
         built="src/engine-blood2/projects/Launch/Debug/Launch.dll", optional=True,
         # a Debug build, linked incrementally. Retail's layout (each
         # function matched with our .map): the
         # objects' code is 0x100010a0 (CheckCd) .. 0x10002718, then the
         # linker's import thunks of KERNEL32 and USER32 (0x10002718,
         # 36 bytes), then the regmgr library (0x10002740 .. 0x10002cf7),
         # then libcmtd.lib from strcat.obj's strcpy (0x10002d00) to
         # .text's end. Outside `app` too: the incremental link's table of
         # jumps (0x10001005 .. 0x1000104b, 14 jmp rel32 thunks that the
         # linker writes, not code of an object). Our link is not
         # incremental (docs/ENGINE.md, "LAUNCH.DLL"), so it has no such
         # table and no padding, and every address differs.
         app=[(0x100010a0, 0x10002718), (0x10002740, 0x10002d00)]),
    dict(label="DE_MSG.DLL", what="the engine's messages", kind="resources",
         shipped=REFERENCE + "/DE_MSG.DLL", stem="DE_MSG",
         # all of .text is libcmt.lib, from dllcrt0.obj (0x10001000): no
         # code of its own (src/DE_Msg/: the image is byte-identical but
         # for its time stamp)
         built="src/DE_Msg/Release/DE_Msg.dll", optional=True),
    # ---- the launcher, the servers, the autorun menu ----------------------
    dict(label="BLOOD2.EXE", what="the launcher (The Nightmare Levels')", kind="image",
         shipped=REFERENCE + "/BLOOD2.EXE", stem="BLOOD2",
         built="src/Blood2/Launcher/Release/BLOOD2.EXE", optional=True,
         # our project src/Blood2/Launcher/Launcher.dsp (VC5 SP3, its MFC).
         # Pinned from our map: the app objects 0x401000 .. 0x408cd0
         # (Utils.cpp ends there; MFC's inline COMDATs follow), libcmt.lib
         # from trnsctrl.obj (0x409440), Monolith's libraries (CRegMgr,
         # CDibMgr, CDib, CDibPal: src/lithshared/, named on the link line
         # by the workspace's dependencies) 0x416860 .. 0x418260, MFC
         # again after them
         app=[(0x00401000, 0x00408cd0), (0x00416860, 0x00418260)]),
    dict(label="BLOOD2SV.EXE", what="the dedicated server", kind="image",
         shipped=REFERENCE + "/BLOOD2SV.EXE", stem="BLOOD2SV",
         built="src/Blood2/Blood2Serv/Release/Blood2Sv.exe", optional=True,
         third_party=PREBUILT_LIBS,
         # pinned from our map: MFC (nafxcw.lib) from apphelpx.obj's
         # AfxGetMainWnd (0x4092c0), libcmt.lib from onexit.obj (0x40ec60),
         # MFC again from 0x420ce9
         app=[(0x00401000, 0x004092c0)]),
    dict(label="B2NMSRV.EXE", what="the dedicated server (The Nightmare Levels)",
         kind="image",
         shipped=REFERENCE + "/B2NMSRV.EXE", stem="B2NMSRV",
         built="src/Blood2/Blood2Serv/ReleaseAddOn/B2NmSrv.exe", optional=True,
         third_party=PREBUILT_LIBS,
         # pinned from our map: MFC (nafxcw.lib) from apphelpx.obj's
         # AfxGetMainWnd (0x409370), libcmt.lib from onexit.obj (0x40ed10)
         app=[(0x00401000, 0x00409370)]),
    dict(label="AUTORUN.EXE", what="the disc's autorun menu", kind="image",
         shipped=REFERENCE + "/AUTORUN.EXE", stem="AUTORUN",
         built="src/AutoRun/Release/AutoRun.exe", optional=True,
         # pinned from our map: AutoRun.obj and Utils.obj, then MFC
         # (nafxcw.lib) from except.obj's CObject::AssertValid (0x401930),
         # libcmt.lib from 0x401ee0 (retail: trnsctrl.obj; ours:
         # strstr.obj), CRegMgr (regmgr.lib) at 0x4092c0, MFC again after it
         app=[(0x00401000, 0x00401930)]),
    # ---- Blood II 2.1's game DLLs (BLOOD2P2.REZ) --------------------------
    dict(label="CShell.dll", what="the game: client", kind="image",
         shipped=REFERENCE + "/CShell.dll", stem="CShell",
         built="src/Blood2/CShell.dll", optional=True,
         third_party=PREBUILT_LIBS,
         # pinned from retail's code: libcmt.lib from fpinit.obj's _fpmath
         # (0x10096740: calls _cfltcvt_init, then fnclex), after BareList.lib
         app=[(0x10001000, 0x10096740)]),
    dict(label="Object.lto", what="the game: server objects", kind="image",
         shipped=REFERENCE + "/Object.lto", stem="Object",
         built="src/Blood2/Object.lto", optional=True,
         third_party=PREBUILT_LIBS,
         # pinned from retail's code: libcmt.lib from fpinit.obj's _fpmath
         # (0x100a6aa0: calls _cfltcvt_init, then fnclex), after BareList.lib
         app=[(0x10001000, 0x100a6aa0)],
         # No PAIR_SWAPS here (ext/tools f4bc3ab): it pairs
         # IshmaelAI::FirstUpdate with 0x10021140 correctly (the
         # m_bLoadAnims and string operands in .data prove it), but the
         # look-alike initializers (_$E10, _$E11, _$E16, _$E17) of
         # IshmaelAI.obj and IshmaelREV.obj stay crosswise. Their votes put
         # IshmaelAI::m_Anim_Sound at IshmaelREV's address, so the check of
         # operands then refutes the correct row (identical with the same
         # data addresses: 0x10021140 against our 0x10020ff0) and
         # identical drops by one.
         pair_swaps=False),
    dict(label="CRes.dll", what="the game's client resources", kind="resources",
         shipped=REFERENCE + "/CRes.dll", stem="CRes",
         built="src/Blood2/CRes.dll", optional=True),
    dict(label="SRes.dll", what="the game's server resources (a copy of CRes.dll)",
         kind="resources",
         shipped=REFERENCE + "/SRes.dll", stem="SRes",
         built="src/Blood2/SRes.dll", optional=True),
    # ---- The Nightmare Levels' game DLLs (BLOOD2NM.REZ) -------------------
    dict(label="NMCShell.dll", what="The Nightmare Levels: client", kind="image",
         shipped=REFERENCE + "/NMCShell.dll", stem="NMCShell",
         built="src/Blood2Nm/CShell.dll", optional=True,
         third_party=PREBUILT_LIBS,
         # pinned from retail's code: libcmt.lib from fpinit.obj's _fpmath
         # (0x1009a5b0: calls _cfltcvt_init, then fnclex), after BareList.lib
         app=[(0x10001000, 0x1009a5b0)]),
    dict(label="NMObject.lto", what="The Nightmare Levels: server objects", kind="image",
         shipped=REFERENCE + "/NMObject.lto", stem="NMObject",
         built="src/Blood2Nm/Object.lto", optional=True,
         third_party=PREBUILT_LIBS,
         # pinned from retail's code: libcmt.lib from fpinit.obj's _fpmath
         # (0x100ac5a0: calls _cfltcvt_init, then fnclex), after BareList.lib
         app=[(0x10001000, 0x100ac5a0)]),
    dict(label="NMCRes.dll", what="The Nightmare Levels' client resources",
         kind="resources",
         shipped=REFERENCE + "/NMCRes.dll", stem="NMCRes",
         built="src/Blood2Nm/CRes.dll", optional=True),
    dict(label="NMSRes.dll", what="The Nightmare Levels' server resources (a copy of NMCRes.dll)",
         kind="resources",
         shipped=REFERENCE + "/NMSRes.dll", stem="NMSRes",
         built="src/Blood2Nm/SRes.dll", optional=True),
]
