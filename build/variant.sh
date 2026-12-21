#!/usr/bin/env bash
# The game built from the same source with project defines that the release
# build never has -- never for measuring: progress is only ever scored on
# the release build (`make`, `make progress`).
#
#   build/variant.sh debug         make debug          -> out/blood2-legacy-debug/
#   build/variant.sh modern        make modern         -> out/blood2-modern-release/
#   build/variant.sh modern-debug  make modern-debug   -> out/blood2-modern-debug/
#
# (on the host the make targets run this in the build container; inside
# `make shell` run it directly). The result is a game directory like
# out/blood2-legacy-release/, made by the same build/all.sh. With
# BLOOD2SRC_NODISCS=1 (make NODISCS=1) the game directory is
# out/<name>-nodiscs/, without the retail game's data (build/all.sh).
#
#   debug    BLOOD2SRC_DEBUG and symbols, to find out why something goes
#            wrong. Compile + /Z7 /Oy- /D BLOOD2SRC_DEBUG (debug
#            information, frame pointers kept so that a backtrace can walk
#            the stack; every other flag, the optimisation too, is the
#            release one); resource scripts + /d BLOOD2SRC_DEBUG;
#            link + /DEBUG /OPT:REF /INCREMENTAL:NO.
#   modern   BLOOD2SRC_MODERN: the modern build's fixes and features
#            (docs/MODERN.md). Compile + /D BLOOD2SRC_MODERN, resource
#            scripts + /d BLOOD2SRC_MODERN. In place of RAD's Miles and
#            Smacker, the open ones (build/ext.sh, into out/ext/, which
#            both modern variants share): OpenMiles for Miles, our Smacker
#            player on FFmpeg for Smacker.
#   modern-debug   both.
#
# Each variant also sets LITHTECH_DEBUG / LITHTECH_MODERN with
# BLOOD2SRC_DEBUG / BLOOD2SRC_MODERN. The engine source (src/engine,
# src/lithshared, the engine parts of src/modern) comes from shogosrc,
# and its shared files test only the LITHTECH_* names. Code that is
# only in Blood II tests the BLOOD2SRC_* names.
#
# The flags reach every compile and link through build/env.sh's
# BLOOD2SRC_CFLAGS / BLOOD2SRC_LDFLAGS / BLOOD2SRC_RCFLAGS, which are empty
# for every release command -- and which build/env.sh refuses outside the
# trees this script makes, so they cannot reach the release build by
# accident.
#
# It never touches the release build. The source is copied (without any
# build output) into out/build-<variant>/ and built there by the same
# build/compile.sh (build/all.sh, step 3), so src/ -- what `make progress`
# scores -- and out/blood2-legacy-release/ are left exactly as they were.
# The copy keeps its own build outputs from one run to the next, and only
# changed sources are written again into it, so a rebuild does again only
# what changed. build/all.sh then makes the game directory (above) from
# the retail data and the binaries in the copy. Last, the game directory
# is packaged as out/<name>-private.tar.gz and -public.tar.gz
# (build/package.sh; without the retail game, the public one only).
set -e
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO"

VARIANT="${1:-}"
case "$VARIANT" in
    debug)        CFLAGS="/Z7 /Oy- /D BLOOD2SRC_DEBUG /D LITHTECH_DEBUG"
                  LDFLAGS="/DEBUG /OPT:REF /INCREMENTAL:NO"
                  RCFLAGS="/d BLOOD2SRC_DEBUG /d LITHTECH_DEBUG" ;;
    modern)       CFLAGS="/D BLOOD2SRC_MODERN /D LITHTECH_MODERN"
                  LDFLAGS=""
                  RCFLAGS="/d BLOOD2SRC_MODERN /d LITHTECH_MODERN" ;;
    modern-debug) CFLAGS="/Z7 /Oy- /D BLOOD2SRC_DEBUG /D LITHTECH_DEBUG /D BLOOD2SRC_MODERN /D LITHTECH_MODERN"
                  LDFLAGS="/DEBUG /OPT:REF /INCREMENTAL:NO"
                  RCFLAGS="/d BLOOD2SRC_DEBUG /d LITHTECH_DEBUG /d BLOOD2SRC_MODERN /d LITHTECH_MODERN" ;;
    *) echo "usage: build/variant.sh debug|modern|modern-debug" >&2; exit 2 ;;
esac

if ! command -v wine >/dev/null 2>&1; then
    echo "error: no wine here -- run \`make $VARIANT\` from the repository root, or" >&2
    echo "       run this inside \`make shell\`." >&2
    exit 1
fi

TREE="$REPO/out/build-$VARIANT"
echo "== $VARIANT tree: src/ build/ ext/tools/ -> out/build-$VARIANT/ (sources only; its outputs kept)"
mkdir -p "$TREE/ext"
source build/env.sh   # RELEASESRC_* for releasesrc.py
python3 ext/tools/releasesrc.py mirror "$REPO/src" "$TREE/src"
rm -rf "$TREE/build" "$TREE/ext/tools"
tar -C "$REPO" -cf - --exclude='__pycache__' --exclude=.git build ext/tools | tar -C "$TREE" -xf -
[ -L "$TREE/ext/toolchains" ] || ln -s ../../../ext/toolchains "$TREE/ext/toolchains"
[ -L "$TREE/progress" ] || ln -s ../../progress "$TREE/progress"
# the retail art the launcher is compiled with (assets/art/: build/art.py)
[ -L "$TREE/assets" ] || ln -s ../../assets "$TREE/assets"

export BLOOD2SRC_CFLAGS="$CFLAGS"
export BLOOD2SRC_LDFLAGS="$LDFLAGS"
export BLOOD2SRC_RCFLAGS="$RCFLAGS"
export BLOOD2SRC_PACKAGE=0
# the modern build's open-source middleware (build/ext.sh, from ext/), built
# once into out/ext/ for both modern variants
case "$VARIANT" in modern*) export BLOOD2SRC_EXT_OUT="$REPO/out/ext" ;; esac
# the game directory it builds: out/blood2-<legacy|modern>-<release|debug>/
# (BLOOD2SRC_NODISCS=1, make NODISCS=1: out/<name>-nodiscs/, which does not
# play; build/all.sh)
case "$VARIANT" in
    debug)        NAME=blood2-legacy-debug ;;
    modern)       NAME=blood2-modern-release ;;
    modern-debug) NAME=blood2-modern-debug ;;
esac
GAMEDIR="out/$NAME"
[ "${BLOOD2SRC_NODISCS:-0}" = 1 ] && GAMEDIR="out/$NAME-nodiscs"
BLOOD2SRC_VARIANT="$VARIANT" BLOOD2SRC_GAME_OUT="$GAMEDIR" bash "$REPO/build/all.sh"
echo
echo "== package: $GAMEDIR/ -> out/$NAME-private.tar.gz, -public.tar.gz"
bash "$REPO/build/package.sh" "$GAMEDIR" "$NAME"
echo "== done: $GAMEDIR/"
