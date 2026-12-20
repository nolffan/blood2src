#!/usr/bin/env bash
# Copy the retail binaries that the scoreboard scores (progress/targets.py)
# from the installed retail game (build/retail.sh) into out/reference/,
# with their function and vtable tables (<stem>-functions.csv,
# <stem>-vtables.csv), for the checks that compare our build against them:
# ext/tools/retailextract.py copies the engine, the launcher, the dedicated
# servers and the autorun menu, and takes the two sets of game DLLs out of
# their archives (Blood II's from BLOOD2P2.REZ, The Nightmare Levels' from
# BLOOD2NM.REZ as NMCShell.dll, ...), as build/retail.py lists them. Nothing
# in the build reads them, and nothing in out/reference/ is ever run.
#
#   build/reference.sh            (in the build container, or on a host with
#                                  Python 3; no Wine involved)
set -e
cd "$(dirname "${BASH_SOURCE[0]}")/.."
source build/retail.sh
python3 ext/tools/retailextract.py reference "$(retail_dir)" out/reference

# <stem>:<file> of each image scored function by function, as
# progress/targets.py names them (DE_MSG.DLL and the resource DLLs have no
# code of their own).
IMAGES="CLIENT:CLIENT.EXE SERVER:SERVER.DLL D3D:D3D.REN SOFT:SOFT.REN LAUNCH:LAUNCH.DLL
        IMA:IMA.DLL SOFTSND:SOFTSND.DLL BLOOD2:BLOOD2.EXE BLOOD2SV:BLOOD2SV.EXE
        B2NMSRV:B2NMSRV.EXE AUTORUN:AUTORUN.EXE CShell:CShell.dll Object:Object.lto
        NMCShell:NMCShell.dll NMObject:NMObject.lto"

# The function table of each image (ext/tools/enumfuncs.py --csv): addr,
# size, how the start was found, and the name an export gives it. The
# reconstruction tools read these; like the images, they are derived, never
# committed.
for pair in $IMAGES; do
    python3 ext/tools/enumfuncs.py "out/reference/${pair#*:}" \
        --csv "out/reference/${pair%%:*}-functions.csv" | tail -1
done
# ... and the vtables of the C++ images, one row per slot
# (ext/tools/vtabaudit.py), which ext/tools/vtabcheck.py compares our
# linked images against.
for pair in $IMAGES; do
    python3 ext/tools/vtabaudit.py "out/reference/${pair#*:}" \
        --csv="out/reference/${pair%%:*}-vtables.csv" | tail -1
done
