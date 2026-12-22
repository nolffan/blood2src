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
#                           out/blood2-legacy-debug/, out/blood2-modern-release/
#                           or out/blood2-modern-debug/
#   make NODISCS=1 [debug|modern|modern-debug]
#                           (BLOOD2SRC_NODISCS=1) the same without the retail
#                           game, into out/<name>-nodiscs/ (below)
#
# Needs: the toolchains (ext/toolchains/), Wine (the build container has
# it), and the retail game as build/discs.py installs it from your own disc
# images (`make retail`, build/retail.sh): out/retail/blood2-nm-eu/. It only
# reads it. First it checks build/retail-ranges.txt (build/discs.py ranges)
# and assets/art/ (build/art.py) against it.
#
# Without the retail game (NODISCS=1, the CI build) every binary is
# compiled as always: the only retail art in a binary, the launcher's, is
# committed in assets/art/. Steps 1 and 2 copy nothing; they write only
# the MANIFEST.txt rows of the retail files (build/nodiscs.py, from
# build/retail-files.txt). The game directory gets NOT-PLAYABLE.txt: it
# has no game data and does not play.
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
#                 middleware with no source. The modern build
#                 (BLOOD2SRC_MODERN) takes only the Interactive Music
#                 Architecture runtime from the retail game; build/ext.sh
#                 (step 0) builds the open replacements of the others
#                 (OpenMiles for Miles, our Smacker player on FFmpeg:
#                 out/ext/) and dslite.dll, without which the IMA runtime
#                 is silent on Windows NT and Wine (M-15), and
#                 `retailextract.py openruntime` installs
#                 them (EXT in MANIFEST.txt). It also puts the three movies
#                 (MOVIES/*.SMK) in the game directory, where the game
#                 finds them without the CD (docs/MODERN.md, M-13, M-14).
#   3. compile    every binary that has source, by build/build.mk
#                 (build/compile.sh; for a variant, the one in its tree): both
#                 games' CShell.dll, Object.lto, CRes.dll and SRes.dll, both
#                 dedicated servers, the launcher (BLOOD2.EXE), DE_MSG.DLL
#                 and AUTORUN.EXE. The modern build also links the launcher's
#                 objects into Blood2Launcher.exe and Blood2NM.exe
#                 (docs/MODERN.md, B-1).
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
#                 which setup copies too). The modern build has three
#                 launcher programs in its place (docs/MODERN.md, B-1):
#                 Blood2.exe starts Blood II directly, Blood2NM.exe starts
#                 The Nightmare Levels directly, and Blood2Launcher.exe is
#                 the launcher. It has no AUTORUN.EXE: the disc's menu finds
#                 the game through the retail setup's registry value, and
#                 the modern build has no setup and no registry.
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
# BLOOD2SRC_NODISCS=1 (make NODISCS=1): without the retail game. Every
# binary is compiled as always (the launcher's art is assets/art/'s), but
# steps 1 and 2 copy no game data and no Smacker, Miles or Interactive
# Music Architecture runtime: they write only the MANIFEST.txt rows
# (build/nodiscs.py, from build/retail-files.txt). The game directory is
# out/<name>-nodiscs/, with NOT-PLAYABLE.txt in it; it does not play.
NODISCS=
[ "${BLOOD2SRC_NODISCS:-0}" = 1 ] && NODISCS=1
if [ -n "$NODISCS" ]; then
    RETAIL=
    RELEASE="$RETAIL_RELEASE"
else
    RETAIL="$(retail_dir)"
    retail_verify
    RELEASE="$(basename "$RETAIL")"
    # build/retail-ranges.txt (what the build zeroes in the archives), and
    # the retail art the launcher is compiled with, committed in
    # assets/art/: still what the retail game gives
    echo "== build/retail-ranges.txt and assets/art/ against the retail game"
    python3 build/discs.py ranges check "$RETAIL"
    python3 build/art.py check "$RETAIL"
fi

VARIANT="${BLOOD2SRC_VARIANT:-}"
case "$VARIANT" in
    "")            TREE="$REPO"; NAME=blood2-legacy-release ;;
    debug)         TREE="$REPO/out/build-$VARIANT"; NAME=blood2-legacy-debug ;;
    modern)        TREE="$REPO/out/build-$VARIANT"; NAME=blood2-modern-release ;;
    modern-debug)  TREE="$REPO/out/build-$VARIANT"; NAME=blood2-modern-debug ;;
    *) echo "error: BLOOD2SRC_VARIANT=$VARIANT: not debug, modern or modern-debug" >&2; exit 2 ;;
esac
OUT="${BLOOD2SRC_GAME_OUT:-out/$NAME${NODISCS:+-nodiscs}}"
# a variant's tree and flags are build/variant.sh's
if [ -n "$VARIANT" ] && [ -z "${BLOOD2SRC_CFLAGS:-}" ]; then
    echo "error: BLOOD2SRC_VARIANT=$VARIANT: run build/variant.sh $VARIANT (make $VARIANT)" >&2
    exit 2
fi
T0=$(date +%s)
step() { echo; echo "######## $* ($(( $(date +%s) - T0 ))s)"; }
# the modern build (build/variant.sh modern, modern-debug)
MODERN=
case " ${BLOOD2SRC_CFLAGS:-} " in *"/D BLOOD2SRC_MODERN"*) MODERN=1 ;; esac

if [ -n "$MODERN" ]; then
    step "0. open middleware: build/ext.sh (OpenMiles, FFmpeg, our Smacker player, dslite.dll)"
    bash build/ext.sh
fi

if [ -n "$NODISCS" ]; then
    mkdir -p "$OUT"
    cat > "$OUT/NOT-PLAYABLE.txt" <<'TXT'
This game directory was built without the retail game (make NODISCS=1).
Its binaries are complete, but it has no game data, and no Smacker, Miles
or Interactive Music Architecture runtime: it does not play. Build with
your own disc images (make) to get a game directory that plays.
TXT
    step "1. resources: no game data (NODISCS=1), only its MANIFEST.txt rows -> $OUT"
    python3 build/nodiscs.py resources "$RELEASE" "$OUT"

    if [ -z "$MODERN" ]; then
        step "2. third-party runtime: none (NODISCS=1), only its MANIFEST.txt rows"
        python3 build/nodiscs.py thirdparty "$RELEASE" "$OUT"
    fi
else
    step "1. resources -> $OUT"
    python3 ext/tools/retailextract.py resources "$RETAIL" "$OUT"

    if [ -z "$MODERN" ]; then
        step "2. third-party runtime"
        python3 ext/tools/retailextract.py thirdparty "$RETAIL" "$OUT"
    fi
fi
if [ -n "$MODERN" ]; then
    step "2. open runtime: OpenMiles, our Smacker player and dslite.dll (build/ext.sh); the IMA runtime${NODISCS:+ (NODISCS=1: only its MANIFEST.txt rows)}; the movies"
    # what an earlier build took from the retail game: Miles (its 16-bit
    # parts and its 3D providers too) and Smacker go; the MANIFEST.txt rows
    # of the retail runtime and the movies are written again below
    [ ! -f "$OUT/MANIFEST.txt" ] || sed -i -e '/^THIRD-PARTY /d' -e '/^data [^:]*:MOVIES\//d' "$OUT/MANIFEST.txt"
    for f in "$OUT"/*; do
        case "$(basename "$f" | tr '[:upper:]' '[:lower:]')" in
            smackw32.dll|mss32.dll|mss16.dll|mssb16.tsk|*.m3d) rm -f "$f"; echo "   (removed $(basename "$f"))" ;;
        esac
    done
    # (build/retail.py: no Miles or Smacker in THIRD_PARTY_NAMES)
    if [ -n "$NODISCS" ]; then
        BLOOD2SRC_MIDDLEWARE=open python3 build/nodiscs.py thirdparty "$RELEASE" "$OUT"
    else
        BLOOD2SRC_MIDDLEWARE=open python3 ext/tools/retailextract.py thirdparty "$RETAIL" "$OUT"
    fi
    python3 ext/tools/retailextract.py openruntime "${BLOOD2SRC_EXT_OUT:-out/ext}" "$OUT"
    # the movies (build/retail.py MOVIES), which the game plays from the
    # folder MOVIES of its own directory; else it looks for the CD
    # (CBloodClientShell::PlayMovie). Hard links where they can be: they
    # are the retail files. (NODISCS=1: only their MANIFEST.txt rows.)
    python3 build/movies.py "$RETAIL" "$OUT" "$RELEASE"
fi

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
cp "$TREE/src/DE_Msg/Release/DE_Msg.dll" "$OUT/DE_MSG.DLL.part"
mv "$OUT/DE_MSG.DLL.part" "$OUT/DE_MSG.DLL"
# The launcher programs: <name in the game>=<built file>. The modern build
# (BLOOD2SRC_MODERN, build/variant.sh) has Blood2.exe, Blood2NM.exe and
# Blood2Launcher.exe in place of BLOOD2.EXE and AUTORUN.EXE (above;
# docs/MODERN.md, B-1). The names of the other build are removed from the
# game directory and from its MANIFEST.txt. (MODERN: above, step 0.)
if [ -n "$MODERN" ]; then
    PROGRAMS=(Blood2.exe=src/Blood2/Launcher/Release/BLOOD2.EXE
              Blood2NM.exe=src/Blood2/Launcher/Release/Blood2NM.exe
              Blood2Launcher.exe=src/Blood2/Launcher/Release/Blood2Launcher.exe)
    REMOVED=(BLOOD2.EXE AUTORUN.EXE)
else
    PROGRAMS=(BLOOD2.EXE=src/Blood2/Launcher/Release/BLOOD2.EXE
              AUTORUN.EXE=src/AutoRun/Release/AutoRun.exe)
    REMOVED=(Blood2.exe Blood2NM.exe Blood2Launcher.exe)
fi
for f in "${REMOVED[@]}"; do rm -f "$OUT/$f"; done
for e in "${PROGRAMS[@]}"; do
    f="${e%%=*}"
    cp "$TREE/${e#*=}" "$OUT/$f.part" && mv "$OUT/$f.part" "$OUT/$f"
done
# The engine (src/engine/, Blood II's projects in src/engine-blood2/projects/):
# <name in the game>=<built file>. A binary that does not run yet stays the
# retail one (INTERIM, below; docs/PLAN.md, package 5, says why).
EP="$TREE/src/engine-blood2/projects"
ENGINE=(CLIENT.EXE="$EP/Client/Release/CLIENT.EXE" SERVER.DLL="$EP/Server/Release/server.DLL"
        D3D.REN="$EP/D3DRen/Release/D3D.REN" SOFT.REN="$EP/SoftRen/Release/SOFT.REN"
        SOFTSND.DLL="$EP/SoftSnd/Release/SoftSnd.dll" IMA.DLL="$EP/IMA/Release/ima.dll"
        LAUNCH.DLL="$EP/Launch/Debug/Launch.dll")
# M-21 (docs/MODERN.md, from shogosrc): the modern build's default renderer
# is the Direct3D 9 renderer d3d9.ren; D3D.REN (DirectX 6) is d3d6.ren
# beside it. The engine and the launcher read the name "d3d.ren" as
# d3d9.ren. The legacy build has D3D.REN only.
if [ -n "$MODERN" ]; then
    for i in "${!ENGINE[@]}"; do
        [ "${ENGINE[$i]%%=*}" = D3D.REN ] && ENGINE[$i]="d3d6.ren=$EP/D3DRen/Release/D3D.REN"
    done
    ENGINE+=(d3d9.ren="$EP/D3D9Ren/Release/d3d9.ren")
    RENDERERS_REMOVED=(D3D.REN)
else
    RENDERERS_REMOVED=(d3d6.ren d3d9.ren)
fi
for f in "${RENDERERS_REMOVED[@]}"; do rm -f "$OUT/$f"; done
REMOVED+=("${RENDERERS_REMOVED[@]}")
INTERIM=()   # none: every engine binary, LAUNCH.DLL too, runs from source
SHIPPED=("${PROGRAMS[@]}")
for e in "${ENGINE[@]}"; do
    f="${e%%=*}"
    if [[ " ${INTERIM[*]} " == *" $f "* ]]; then continue; fi
    p="${e#*=}"
    cp "$p" "$OUT/$f.part" && mv "$OUT/$f.part" "$OUT/$f"
    SHIPPED+=("$f=${p#"$TREE/"}")
done
# the retail engine binaries that do not run from source yet (INTERIM; a
# build without the retail game has none to copy)
if [ -n "$NODISCS" ] && [ ${#INTERIM[@]} -gt 0 ]; then
    echo "error: NODISCS=1, but INTERIM names retail binaries: ${INTERIM[*]}" >&2
    exit 1
fi
for f in "${INTERIM[@]}"; do
    if [ ! -f "$OUT/$f" ] || ! cmp -s "$RETAIL/$f" "$OUT/$f"; then
        cp "$RETAIL/$f" "$OUT/$f.part" && mv "$OUT/$f.part" "$OUT/$f"
    fi
done
mkdir -p "$OUT/custom"
# (without the retail game there is no autoexec.cfg.retail to start from)
[ -n "$NODISCS" ] || [ -f "$OUT/autoexec.cfg" ] || cp "$OUT/autoexec.cfg.retail" "$OUT/autoexec.cfg"
# linux-run-blood2.sh, linux-run-nm.sh: start Blood II or The Nightmare
# Levels with the host's Wine, both from one template
# (build/game-scripts/linux-run.sh); windows-run.bat: either game, as the
# launcher starts it (usage in their headers). linux-server-blood2.sh,
# linux-server-nm.sh: a dedicated server, BLOOD2SV.EXE or B2NMSRV.EXE, from
# one template (build/game-scripts/linux-server.sh). The legacy build's
# launcher reads the retail setups' registry values, which the Linux
# scripts write; the modern build's programs need none, so its copies are
# marked modern. Their --launcher starts BLOOD2.EXE, or in the modern build
# Blood2Launcher.exe (docs/MODERN.md, B-1).
LAUNCHER=BLOOD2.EXE
[ -z "$MODERN" ] || LAUNCHER=Blood2Launcher.exe
runscript() {   # <script> <game> <title> <launcher>
    sed -e "s|@SCRIPT@|$1|g" -e "s|@GAME@|$2|g" -e "s|@TITLE@|$3|g" \
        -e "s|@LAUNCHER@|$4|g" -e "s|@MODERN@|${MODERN:-0}|g" build/game-scripts/linux-run.sh > "$OUT/$1"
    chmod +x "$OUT/$1"
}
runscript linux-run-blood2.sh blood2 "Blood II: The Chosen" "$LAUNCHER"
runscript linux-run-nm.sh nm "Blood II: The Nightmare Levels" "$LAUNCHER"
sed 's/$/\r/' build/game-scripts/windows-run.bat > "$OUT/windows-run.bat"     # (CRLF)
serverscript() {   # <script> <game> <title> <server program> <its configuration>
    sed -e "s|@SCRIPT@|$1|g" -e "s|@GAME@|$2|g" -e "s|@TITLE@|$3|g" -e "s|@EXE@|$4|g" \
        -e "s|@CONFIG@|$5|g" -e "s|@MODERN@|${MODERN:-0}|g" build/game-scripts/linux-server.sh > "$OUT/$1"
    chmod +x "$OUT/$1"
}
serverscript linux-server-blood2.sh blood2 "Blood II" BLOOD2SV.EXE Blood2Sv
serverscript linux-server-nm.sh nm "Blood II: The Nightmare Levels" B2NMSRV.EXE B2NmSrv
python3 - "$OUT" "$RELEASE" "${VARIANT:-legacy}" "${SHIPPED[@]}" -- "${INTERIM[@]}" -- "${REMOVED[@]}" <<'PY'
import sys
sys.path.insert(0, "ext/tools")
from retailextract import Manifest
out, release, variant = sys.argv[1], sys.argv[2], sys.argv[3]
rest = sys.argv[4:]
cut = rest.index("--")
shipped, rest = rest[:cut], rest[cut + 1:]
cut = rest.index("--")
interim, removed = rest[:cut], rest[cut + 1:]
man = Manifest(out)
for f in removed:
    man.rows.pop(f, None)
for s in shipped:
    name, path = s.split("=", 1)
    man.add(name, f"built ({variant}) {path}")
man.add("BLOOD2L.REZ", f"built ({variant}) src/Blood2/: CShell.dll, Object.lto, CRes.dll, SRes.dll")
man.add("BLOOD2NM2.REZ", f"built ({variant}) src/Blood2Nm/: CShell.dll, Object.lto, CRes.dll, SRes.dll")
man.add("BLOOD2SV.EXE", f"built ({variant}) src/Blood2/Blood2Serv/Release/Blood2Sv.exe")
man.add("B2NMSRV.EXE", f"built ({variant}) src/Blood2/Blood2Serv/ReleaseAddOn/B2NmSrv.exe")
man.add("DE_MSG.DLL", f"built ({variant}) src/DE_Msg/Release/DE_Msg.dll")
for f in interim:
    man.add(f, f"INTERIM {release}:{f} (does not run from source yet)")
# (also without the retail game: the public archive is the same, and
# its install scripts write autoexec.cfg)
man.add("autoexec.cfg", f"data {release}:AUTOEXEC.CFG (the game rewrites it)")
man.save()
PY

step "5. audit"
python3 ext/tools/retailextract.py audit "$OUT"
# a game directory built with the retail game plays
if [ -z "$NODISCS" ] && [ -f "$OUT/NOT-PLAYABLE.txt" ]; then
    echo "error: $OUT/NOT-PLAYABLE.txt: a build with the retail game is playable" >&2
    exit 1
fi

# (BLOOD2SRC_PACKAGE=0 skips it: build/variant.sh packages its game
# directory itself). Without the retail game, the public archive only
# (build/package.sh): out/<name>-public.tar.gz, the same as with it.
if [ "${BLOOD2SRC_PACKAGE:-1}" = 1 ]; then
    step "6. package: $OUT -> out/$NAME-private.tar.gz, -public.tar.gz"
    bash "$REPO/build/package.sh" "$OUT" "$NAME"
fi

if [ -n "$NODISCS" ]; then
    step "done: $OUT -- built without the retail game: it does not play; its public archive does"
else
    step "done: $OUT"
    echo "Start the game with $OUT/linux-run-blood2.sh or linux-run-nm.sh (Wine),"
    echo "or windows-run.bat [nm] on Windows."
fi
