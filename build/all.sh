#!/usr/bin/env bash
# THE build: Blood II: The Chosen and The Nightmare Levels in
# out/blood2-legacy-release/, with every binary that has source compiled
# here and the data taken from the retail game.
#
#   make                    (on the host: runs this in the build container)
#   build/all.sh            (inside the build container, e.g. `make shell`)
#   build/variant.sh debug|modern|modern-debug
#                           (make debug, make modern, make modern-debug) runs
#                           this with BLOOD2SRC_VARIANT=<variant>: the same
#                           from its tree out/build-<variant>/, into
#                           out/blood2-<variant>/
#
# Needs: the toolchains (ext/toolchains/), Wine (the build container has
# it), and the retail game as build/discs.py installs it from your own disc
# images (`make retail`, build/retail.sh): out/retail/blood2-nm-eu/. It only
# reads it.
#
# The steps, in order:
#   1. resources  the game's data from the retail game
#                 (ext/tools/retailextract.py resources, with build/retail.py's
#                 layout): the .rez archives with every binary inside them
#                 zeroed (the game DLLs in BLOOD2.REZ, BLOOD2P.REZ,
#                 BLOOD2P2.REZ and BLOOD2NM.REZ), the music, the multiplayer
#                 characters, the default and detail settings, the console
#                 background, and the shipped autoexec.cfg as
#                 autoexec.cfg.retail. No binary.
#   2. third-party runtime  Smacker, Miles and the Interactive Music
#                 Architecture runtime, from the retail game: licensed
#                 middleware with no source.
#   3. compile    every binary that has source, by build/build.mk
#                 (build/compile.sh; for a variant, the one in its tree): both
#                 games' CShell.dll, Object.lto, CRes.dll and SRes.dll, both
#                 dedicated servers, the launcher (BLOOD2.EXE), DE_MSG.DLL
#                 and AUTORUN.EXE.
#   4. assemble   each game's DLLs into the archive that is last in its rez
#                 stack (ext/tools/rezpack.py). The launcher (BLOOD2.EXE,
#                 0x4054c0) gives the engine BLOOD2.REZ, SOUND.REZ, the
#                 "custom" directory, BLOOD2P.REZ, BLOOD2P2.REZ and
#                 BLOOD2L.REZ, and for "Launch Nightmares" also BLOOD2NM.REZ
#                 and BLOOD2NM2.REZ. A file in a later archive replaces one in
#                 an earlier archive, and the retail game ships neither
#                 BLOOD2L.REZ nor BLOOD2NM2.REZ. Thus Blood II loads our
#                 game DLLs from BLOOD2L.REZ, and The Nightmare Levels load
#                 theirs from BLOOD2NM2.REZ. The dedicated servers go into
#                 the root, and so do our launcher (BLOOD2.EXE), DE_MSG.DLL
#                 (the engine's messages) and AUTORUN.EXE (the disc's menu,
#                 which setup copies too).
#                 The engine (CLIENT.EXE, SERVER.DLL, the renderers, the
#                 sound and music drivers, LAUNCH.DLL) is built from
#                 shogosrc's source (src/engine/, docs/PLAN.md package 5).
#                 An engine binary in INTERIM (below) does not run from
#                 source yet: the retail file is copied, with the origin
#                 INTERIM in MANIFEST.txt.
#                 autoexec.cfg starts as the retail one (the game rewrites
#                 it); an existing one is kept. The run scripts
#                 (build/game-scripts/) go into the root.
#   5. audit      every PE file in the game directory, with its origin
#                 (retailextract.py audit); the build fails if one is
#                 unaccounted for, or if a retail archive still holds one.
#   6. package    out/blood2-legacy-release-private.tar.gz: the game
#                 directory as one file, and -public.tar.gz: the same
#                 without the retail game's files, which its install
#                 scripts copy out of the player's own disc images
#                 (build/package.sh, build/mkinstall.py).
set -e
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO"

if ! command -v wine >/dev/null 2>&1; then
    echo "error: no wine here -- run \`make\` from the repository root (it runs this" >&2
    echo "       script in the build container), or run it inside \`make shell\`." >&2
    exit 1
fi
export WINEDEBUG=-all

source build/retail.sh
RETAIL="$(retail_dir)"
retail_verify
RELEASE="$(basename "$RETAIL")"

VARIANT="${BLOOD2SRC_VARIANT:-}"
case "$VARIANT" in
    "")                          TREE="$REPO"; OUT="${BLOOD2SRC_GAME_OUT:-out/blood2-legacy-release}" ;;
    debug|modern|modern-debug)   TREE="$REPO/out/build-$VARIANT"; OUT="${BLOOD2SRC_GAME_OUT:-out/blood2-$VARIANT}" ;;
    *) echo "error: BLOOD2SRC_VARIANT=$VARIANT: not debug, modern or modern-debug" >&2; exit 2 ;;
esac
# a variant's tree and flags are build/variant.sh's
if [ -n "$VARIANT" ] && [ -z "${BLOOD2SRC_CFLAGS:-}" ]; then
    echo "error: BLOOD2SRC_VARIANT=$VARIANT: run build/variant.sh $VARIANT (make $VARIANT)" >&2
    exit 2
fi
T0=$(date +%s)
step() { echo; echo "######## $* ($(( $(date +%s) - T0 ))s)"; }

step "1. resources -> $OUT"
python3 ext/tools/retailextract.py resources "$RETAIL" "$OUT"

step "2. third-party runtime"
python3 ext/tools/retailextract.py thirdparty "$RETAIL" "$OUT"

step "3. compile${VARIANT:+ ($VARIANT)}"
if [ -z "$VARIANT" ]; then
    bash build/compile.sh all
else
    bash "$TREE/build/compile.sh" all
fi

step "4. assemble"
# Each game's DLLs, under the names the retail archives give them. All
# times are 0, so the same DLLs give the same archive.
B="$TREE/src/Blood2"
N="$TREE/src/Blood2Nm"
python3 ext/tools/rezpack.py "$OUT/BLOOD2L.REZ" \
    "$B/CRes.dll=CRES.dll" "$B/CShell.dll=CSHELL.dll" \
    "$B/Object.lto=OBJECT.lto" "$B/SRes.dll=SRES.dll"
python3 ext/tools/rezpack.py "$OUT/BLOOD2NM2.REZ" \
    "$N/CRes.dll=CRES.dll" "$N/CShell.dll=CSHELL.dll" \
    "$N/Object.lto=OBJECT.lto" "$N/SRes.dll=SRES.dll"
cp "$B/Blood2Serv/Release/Blood2Sv.exe" "$OUT/BLOOD2SV.EXE.part"
mv "$OUT/BLOOD2SV.EXE.part" "$OUT/BLOOD2SV.EXE"
cp "$B/Blood2Serv/ReleaseAddOn/B2NmSrv.exe" "$OUT/B2NMSRV.EXE.part"
mv "$OUT/B2NMSRV.EXE.part" "$OUT/B2NMSRV.EXE"
cp "$B/Launcher/Release/BLOOD2.EXE" "$OUT/BLOOD2.EXE.part"
mv "$OUT/BLOOD2.EXE.part" "$OUT/BLOOD2.EXE"
cp "$TREE/src/DE_Msg/Release/DE_Msg.dll" "$OUT/DE_MSG.DLL.part"
mv "$OUT/DE_MSG.DLL.part" "$OUT/DE_MSG.DLL"
cp "$TREE/src/AutoRun/Release/AutoRun.exe" "$OUT/AUTORUN.EXE.part"
mv "$OUT/AUTORUN.EXE.part" "$OUT/AUTORUN.EXE"
# The engine (src/engine/, Blood II's projects in src/engine-blood2/projects/):
# <name in the game>=<built file>. A binary that does not run yet stays the
# retail one (INTERIM, below; docs/PLAN.md, package 5, says why).
EP="$TREE/src/engine-blood2/projects"
ENGINE=(CLIENT.EXE="$EP/Client/Release/CLIENT.EXE" SERVER.DLL="$EP/Server/Release/server.DLL"
        D3D.REN="$EP/D3DRen/Release/D3D.REN" SOFT.REN="$EP/SoftRen/Release/SOFT.REN"
        SOFTSND.DLL="$EP/SoftSnd/Release/SoftSnd.dll" IMA.DLL="$EP/IMA/Release/ima.dll"
        LAUNCH.DLL="$EP/Launch/Debug/Launch.dll")
INTERIM=()   # none: every engine binary, LAUNCH.DLL too, runs from source
SHIPPED=()
for e in "${ENGINE[@]}"; do
    f="${e%%=*}"
    if [[ " ${INTERIM[*]} " == *" $f "* ]]; then continue; fi
    p="${e#*=}"
    cp "$p" "$OUT/$f.part" && mv "$OUT/$f.part" "$OUT/$f"
    SHIPPED+=("$f=${p#"$TREE/"}")
done
# the retail engine binaries that do not run from source yet (INTERIM)
for f in "${INTERIM[@]}"; do
    if [ ! -f "$OUT/$f" ] || ! cmp -s "$RETAIL/$f" "$OUT/$f"; then
        cp "$RETAIL/$f" "$OUT/$f.part" && mv "$OUT/$f.part" "$OUT/$f"
    fi
done
mkdir -p "$OUT/custom"
[ -f "$OUT/autoexec.cfg" ] || cp "$OUT/autoexec.cfg.retail" "$OUT/autoexec.cfg"
# linux-run-blood2.sh, linux-run-nm.sh: start Blood II or The Nightmare
# Levels with the host's Wine, both from one template
# (build/game-scripts/linux-run.sh); windows-run.bat: either game, as the
# launcher starts it (usage in their headers). linux-server-blood2.sh,
# linux-server-nm.sh: a dedicated server, BLOOD2SV.EXE or B2NMSRV.EXE, from
# one template (build/game-scripts/linux-server.sh). The legacy build's
# launcher reads the retail setups' registry values, which the Linux
# scripts write; the modern build's programs need none, so its copies are
# marked modern. (In the modern build the launcher is to be
# Blood2Launcher.exe: docs/MODERN.md.)
MODERN=
case " ${BLOOD2SRC_CFLAGS:-} " in *"/D BLOOD2SRC_MODERN"*) MODERN=1 ;; esac
runscript() {   # <script> <game> <title> <launcher>
    sed -e "s|@SCRIPT@|$1|g" -e "s|@GAME@|$2|g" -e "s|@TITLE@|$3|g" \
        -e "s|@LAUNCHER@|$4|g" -e "s|@MODERN@|${MODERN:-0}|g" build/game-scripts/linux-run.sh > "$OUT/$1"
    chmod +x "$OUT/$1"
}
runscript linux-run-blood2.sh blood2 "Blood II: The Chosen" BLOOD2.EXE
runscript linux-run-nm.sh nm "Blood II: The Nightmare Levels" BLOOD2.EXE
sed 's/$/\r/' build/game-scripts/windows-run.bat > "$OUT/windows-run.bat"     # (CRLF)
serverscript() {   # <script> <game> <title> <server program> <its configuration>
    sed -e "s|@SCRIPT@|$1|g" -e "s|@GAME@|$2|g" -e "s|@TITLE@|$3|g" -e "s|@EXE@|$4|g" \
        -e "s|@CONFIG@|$5|g" -e "s|@MODERN@|${MODERN:-0}|g" build/game-scripts/linux-server.sh > "$OUT/$1"
    chmod +x "$OUT/$1"
}
serverscript linux-server-blood2.sh blood2 "Blood II" BLOOD2SV.EXE Blood2Sv
serverscript linux-server-nm.sh nm "Blood II: The Nightmare Levels" B2NMSRV.EXE B2NmSrv
python3 - "$OUT" "$RELEASE" "${VARIANT:-legacy}" "${SHIPPED[@]}" -- "${INTERIM[@]}" <<'PY'
import sys
sys.path.insert(0, "ext/tools")
from retailextract import Manifest
out, release, variant = sys.argv[1], sys.argv[2], sys.argv[3]
rest = sys.argv[4:]
cut = rest.index("--")
shipped, interim = rest[:cut], rest[cut + 1:]
man = Manifest(out)
for s in shipped:
    name, path = s.split("=", 1)
    man.add(name, f"built ({variant}) {path}")
man.add("BLOOD2L.REZ", f"built ({variant}) src/Blood2/: CShell.dll, Object.lto, CRes.dll, SRes.dll")
man.add("BLOOD2NM2.REZ", f"built ({variant}) src/Blood2Nm/: CShell.dll, Object.lto, CRes.dll, SRes.dll")
man.add("BLOOD2SV.EXE", f"built ({variant}) src/Blood2/Blood2Serv/Release/Blood2Sv.exe")
man.add("B2NMSRV.EXE", f"built ({variant}) src/Blood2/Blood2Serv/ReleaseAddOn/B2NmSrv.exe")
man.add("BLOOD2.EXE", f"built ({variant}) src/Blood2/Launcher/Release/BLOOD2.EXE")
man.add("DE_MSG.DLL", f"built ({variant}) src/DE_Msg/Release/DE_Msg.dll")
man.add("AUTORUN.EXE", f"built ({variant}) src/AutoRun/Release/AutoRun.exe")
for f in interim:
    man.add(f, f"INTERIM {release}:{f} (does not run from source yet)")
man.add("autoexec.cfg", f"data {release}:AUTOEXEC.CFG (the game rewrites it)")
man.save()
PY

step "5. audit"
python3 ext/tools/retailextract.py audit "$OUT"

# (BLOOD2SRC_PACKAGE=0 skips it: build/variant.sh packages its game
# directory itself)
if [ "${BLOOD2SRC_PACKAGE:-1}" = 1 ]; then
    step "6. package: $OUT -> $OUT-private.tar.gz, -public.tar.gz"
    bash "$REPO/build/package.sh" "$OUT"
fi

step "done: $OUT"
echo "Start the game with $OUT/linux-run-blood2.sh or linux-run-nm.sh (Wine),"
echo "or windows-run.bat [nm] on Windows."
