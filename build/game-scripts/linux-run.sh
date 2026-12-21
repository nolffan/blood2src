#!/bin/sh
# @SCRIPT@ -- start @TITLE@ (built from source) with Wine.
#
#   ./@SCRIPT@ [window options] [engine args...]   the game, straight away
#   ./@SCRIPT@ --launcher           the launcher, @LAUNCHER@, instead
#   ./@SCRIPT@ --help               this text
#
# Blood II: The Chosen 2.1 (linux-run-blood2.sh) and its expansion The
# Nightmare Levels (linux-run-nm.sh) are in this one directory, and use
# the same archives.
# The game starts as the launcher would start it: the engine, CLIENT.EXE,
# with the launcher's command line (the window title, then the rez stack:
# BLOOD2.REZ, SOUND.REZ, custom/, BLOOD2P.REZ, BLOOD2P2.REZ and BLOOD2L.REZ
# -- the game DLLs built from source -- and, for The Nightmare Levels, also
# BLOOD2NM.REZ and BLOOD2NM2.REZ -- theirs built from source), plus your
# arguments, e.g.
#   ./@SCRIPT@ +DisableSound 1       no sound
#   ./@SCRIPT@ +DisableMovies 1      no intro movies
#
# The window. The game starts as it was last left: the window mode and the
# resolution are its settings (autoexec.cfg), which the options below set
# for this run and every later one:
#   --fullscreen     full screen: the display changes to the resolution
#   --windowed       a window with a title bar, the resolution's size
#   --res WxH        the resolution, e.g. --res 1024x768
# A first run (autoexec.cfg has no window mode yet) starts in a 640x480
# window: the renderer's full screen changes the display's own mode, which
# X servers without that mode refuse. (The modern build is to add a
# borderless window at the desktop's resolution, docs/MODERN.md.)
#
# --launcher starts @LAUNCHER@ (built from src/Blood2/Launcher/), whose
# Display and Advanced dialogs set the renderer, the resolution and the
# engine's options. The legacy launcher is the retail one: it wants a disc
# in a CD-ROM drive (Blood II's, or The Nightmare Levels' when its
# "Nightmares" box is on), which this script does not give it. Thus the
# script starts the engine itself. (In the modern build the launcher is to
# be Blood2Launcher.exe, and Blood2.exe is to start the game directly, as
# Launch would, with no disc and no registry: docs/MODERN.md. Until that
# rename, the modern build's names are the legacy ones.)
#
# Environment:
#   WINEPREFIX   the Wine prefix to use (default: $HOME/.wine-blood2, created
#                on first run, so your own prefix is left alone)
#   WINE         the wine binary (default: wine)
#   WINEDEBUG    Wine's log channels (default: fixme-all)
#
# The legacy build's launcher expects what the retail setups left behind,
# and this script writes it into its Wine prefix: the registry values
# WorkingDirectory (this directory) and Nightmares (1) under
# HKLM\Software\Monolith Productions\Blood2\1.0. The engine needs none of
# them. The modern build needs none, and this script writes nothing to the
# registry for it. On the first run autoexec.cfg -- the game's settings,
# rewritten on every exit -- starts as the shipped one.
#
# Sound: the game uses the Miles Sound System (MSS32.DLL) through
# DirectSound, so it needs Wine's audio working on this machine (winecfg >
# Audio). The music is DirectMusic through Microsoft's Interactive Music
# Architecture runtime (IMA.DLL, IMUSIC25.DLL), which Wine only partly
# implements.
set -e
cd "$(dirname "$0")"
HERE="$(pwd)"
[ ! -f NOT-PLAYABLE.txt ] || { echo "@SCRIPT@: this directory was built without the retail game and does not play (NOT-PLAYABLE.txt): use its public archive" >&2; exit 1; }
LAUNCHER=
case "${1:-}" in
--help|-h) sed -n '2,/^set -e$/{/^set -e$/d;p}' "./${0##*/}" | sed 's/^# \{0,1\}//'; exit 0 ;;
--launcher) LAUNCHER=1; shift ;;
esac
GAME=@GAME@
MODERN=@MODERN@
[ -f BLOOD2NM.REZ ] && [ -f SOUND.REZ ] || { echo "@SCRIPT@: the game's data is not here yet -- run ./linux-install.sh first" >&2; exit 1; }
# The window options (the header): engine arguments, ++ so that the engine
# saves them in autoexec.cfg
MODE=
while [ $# -gt 0 ]; do
    case "$1" in
    --fullscreen) MODE="$MODE ++windowed 0" ;;
    --windowed)   MODE="$MODE ++windowed 1" ;;
    --res)
        case "${2:-}" in
        [1-9]*x[1-9]*) ;;
        *) echo "@SCRIPT@: --res takes WIDTHxHEIGHT, e.g. --res 1024x768" >&2; exit 2 ;;
        esac
        W=${2%x*}; H=${2#*x}
        MODE="$MODE ++screenwidth $W ++screenheight $H"
        shift ;;
    *) break ;;
    esac
    shift
done
[ -f autoexec.cfg ] || cp autoexec.cfg.retail autoexec.cfg
mkdir -p custom
# A first run: a 640x480 window (the header)
if ! grep -qi '^"*windowed"*[[:space:]]' autoexec.cfg; then
    case "$MODE" in *++windowed*) ;; *) MODE=" ++windowed 1$MODE" ;; esac
    case "$MODE" in *++screenwidth*) ;; *) MODE="$MODE ++screenwidth 640 ++screenheight 480" ;; esac
fi
WINEPREFIX="${WINEPREFIX:-$HOME/.wine-blood2}"
WINEDEBUG="${WINEDEBUG:-fixme-all}"
export WINEPREFIX WINEDEBUG
WINE="${WINE:-wine}"
command -v "$WINE" >/dev/null 2>&1 || { echo "@SCRIPT@: '$WINE' not found -- install Wine (32-bit support needed)" >&2; exit 1; }

[ -d "$WINEPREFIX/dosdevices" ] || "$WINE" wineboot -i >/dev/null 2>&1 || true
# Both registry views: in a 64-bit prefix `wine reg` writes the 64-bit one,
# while the launcher, a 32-bit program, reads HKLM\Software through the
# 32-bit one (Wow6432Node). (A 32-bit prefix has one view; the /reg:64 write
# then fails, harmlessly.)
# (the legacy build only: the header)
if [ "$MODERN" != 1 ]; then
reg() { "$WINE" reg add "$@" /reg:32 /f >/dev/null 2>&1
        "$WINE" reg add "$@" /reg:64 /f >/dev/null 2>&1 || true; }
KEY='HKLM\Software\Monolith Productions\Blood2\1.0'
reg "$KEY" /v WorkingDirectory /t REG_SZ /d "$("$WINE" winepath -w "$HERE" 2>/dev/null)"
reg "$KEY" /v Nightmares /t REG_DWORD /d 1
fi

[ -z "$LAUNCHER" ] || exec "$WINE" @LAUNCHER@ "$@"
# The launcher's command line (BLOOD2.EXE, 0x4054c0; build/playtest.sh)
if [ "$GAME" = nm ]; then
    set -- -windowtitle "Blood2: Nightmares" -rez BLOOD2.REZ -rez SOUND.REZ -rez custom \
        -rez BLOOD2P.REZ -rez BLOOD2P2.REZ -rez BLOOD2L.REZ -rez BLOOD2NM.REZ -rez BLOOD2NM2.REZ \
        +multiplayer 0 $MODE "$@"
else
    set -- -windowtitle "Blood2: The Chosen" -rez BLOOD2.REZ -rez SOUND.REZ -rez custom \
        -rez BLOOD2P.REZ -rez BLOOD2P2.REZ -rez BLOOD2L.REZ \
        +multiplayer 0 $MODE "$@"
fi
exec "$WINE" CLIENT.EXE "$@"
