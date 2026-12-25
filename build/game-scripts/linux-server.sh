#!/bin/sh
# @SCRIPT@ -- run a @TITLE@ dedicated server (@EXE@, built from
# source) with Wine.
#
#   ./@SCRIPT@ [options] [@EXE@ args...]
#
# Options:
#   --config NAME   start with the configuration NAME.cfg in this directory
#                   (the default: @CONFIG@). If the file does not exist, the
#                   script writes it with default settings first (below).
#   --wizard        show the setup wizard of the server: you set the
#                   service, the game and the levels, and the server saves
#                   them in @CONFIG@.cfg
#   --headless      run without a display: under xvfb-run, a virtual X
#                   server (the default when $DISPLAY is not set)
#   --help          this text
# The script gives all other arguments to @EXE@, e.g.
#   -EMPTYEXIT      stop the server when the last player leaves
# For example:
#   ./@SCRIPT@ --config myserver
#
# Without --wizard the server starts with -GO -CONFIG NAME.cfg: no dialogs,
# the settings of the file (CoolServ.cpp, NetStart.cpp). Each line of the
# file is "Key" "Value". The default configuration (when the script writes
# it): TCP/IP, deathmatch (GameType 1), a frag limit of 25 (EndType 1,
# EndFrags 25), 8 players, the level Worlds\Multi\BB_Area15, UDP port 27888
# (Port 0: the server's default), and no GameSpy registration (UseGameSpy
# 0: the retail master server is gone. In the modern build, UseGameSpy 1
# lists the server on 333networks, docs/MODERN.md B-10). Add levels as "Level1", "Level2" ... and set
# "NumLevels". Edit the file with a text editor, or use --wizard.
#
# Environment:
#   WINEPREFIX   the Wine prefix (default: $HOME/.wine-blood2, the prefix of
#                linux-run-blood2.sh and linux-run-nm.sh. When headless, the
#                default is a prefix for each server,
#                $HOME/.wine-blood2-server-@GAME@: the Wine desktop of a
#                prefix is on one display. A game in a prefix whose desktop
#                is on the virtual display of a server cannot use the mouse,
#                and a second server cannot start there.)
#   WINE         the wine binary (default: wine)
#   WINESERVER   the wineserver binary (default: wineserver)
#   WINEDEBUG    the log channels of Wine (default: -all)
#
# The server runs in this directory. It loads the archives of the game and
# the game DLLs built from source. The server answers on UDP port 27888 (or
# the Port of the configuration). Open this port in the firewall for players
# on other machines. For players on the Internet, also forward this UDP
# port on your router to this machine. The server runs until you close its
# window or stop the process.
set -e
cd "$(dirname "$0")"
HERE="$(pwd)"
[ ! -f NOT-PLAYABLE.txt ] || { echo "@SCRIPT@: this directory was built without the retail game and does not play (NOT-PLAYABLE.txt): use its public archive" >&2; exit 1; }
GAME=@GAME@
EXE=@EXE@
MODERN=@MODERN@

CONFIG=
WIZARD=
HEADLESS=
case "${DISPLAY:-}" in "") HEADLESS=1 ;; esac
while [ $# -gt 0 ]; do
    case "$1" in
    --config)
        [ -n "${2:-}" ] || { echo "@SCRIPT@: --config takes a name, e.g. --config @CONFIG@" >&2; exit 2; }
        CONFIG="${2%.cfg}"; shift ;;
    --wizard)   WIZARD=1 ;;
    --headless) HEADLESS=1 ;;
    --help|-h)  sed -n '2,/^set -e$/{/^set -e$/d;p}' "./${0##*/}" | sed 's/^# \{0,1\}//'; exit 0 ;;
    *)          break ;;
    esac
    shift
done
if [ -n "$WIZARD" ] && [ -n "$CONFIG" ]; then
    echo "@SCRIPT@: use --wizard or --config, not the two" >&2; exit 2
fi
if [ -n "$WIZARD" ] && [ -z "${DISPLAY:-}" ]; then
    echo "@SCRIPT@: the setup wizard needs a display -- use --config NAME" >&2; exit 2
fi
[ -n "$WIZARD" ] || CONFIG="${CONFIG:-@CONFIG@}"

[ -f BLOOD2NM.REZ ] && [ -f SOUND.REZ ] || { echo "@SCRIPT@: the game's data is not here yet -- run ./linux-install.sh first" >&2; exit 1; }
[ -f "$EXE" ] || { echo "@SCRIPT@: no $EXE" >&2; exit 1; }

# A configuration with default settings (the header), in the format the
# server saves (NetStart.cpp: "Key" "Value", CRLF)
if [ -n "$CONFIG" ] && [ ! -f "$CONFIG.cfg" ]; then
    {
        printf '"%s" "%s"\r\n' ServerName "@TITLE@" ServiceName "Internet TCP/IP" \
            NetService 0 GameType 1 EndType 1 EndFrags 25 MaxPlayers 8 Port 0 \
            UseGameSpy 0 ServerReg 0 UpdateInfo 1 DashGoInfo 1 \
            Level0 'Worlds\Multi\BB_Area15' NumLevels 1
    } > "$CONFIG.cfg"
    echo "@SCRIPT@: wrote $CONFIG.cfg (default settings)"
fi

if [ -n "$HEADLESS" ]; then
    WINEPREFIX="${WINEPREFIX:-$HOME/.wine-blood2-server-$GAME}"
else
    WINEPREFIX="${WINEPREFIX:-$HOME/.wine-blood2}"
fi
WINEDEBUG="${WINEDEBUG:--all}"
export WINEPREFIX WINEDEBUG
WINE="${WINE:-wine}"
command -v "$WINE" >/dev/null 2>&1 || { echo "@SCRIPT@: '$WINE' not found -- install Wine (32-bit support needed)" >&2; exit 1; }
if [ -n "$HEADLESS" ]; then
    command -v xvfb-run >/dev/null 2>&1 || { echo "@SCRIPT@: no display, and no xvfb-run (install xvfb) to make one" >&2; exit 1; }
    # When a headless server stops by force (Ctrl+C, kill), the Wine server
    # of its prefix can stay alive, with its desktop on a virtual display
    # that is gone. The next server in that prefix then crashes when it
    # starts ("Unhandled page fault"). If no server of this game runs, stop
    # that Wine server first. (The [B] stops pgrep from finding itself.)
    PATTERN="$(echo "@EXE@" | sed 's/^./[&]/')"
    if ! pgrep -f "$PATTERN" >/dev/null 2>&1; then
        "${WINESERVER:-wineserver}" -k >/dev/null 2>&1 || true
    fi
fi
# A command on the display: the virtual one when headless (24-bit: the
# default screen of xvfb-run has 8-bit colour)
ondisplay() {
    if [ -n "$HEADLESS" ]; then
        xvfb-run -a -s "-screen 0 1024x768x24" "$@"
    else
        "$@"
    fi
}

# The registry values of the retail setups, as linux-run-blood2.sh writes
# them (it tells why: both views). The server reads none of them; the
# legacy build writes them so that a launcher started later in this prefix
# finds the game. The modern build needs none, and this script writes
# nothing to the registry for it.
[ -d "$WINEPREFIX/dosdevices" ] || ondisplay "$WINE" wineboot -i >/dev/null 2>&1 || true
if [ "$MODERN" != 1 ]; then
reg() { "$WINE" reg add "$@" /reg:32 /f >/dev/null 2>&1
        "$WINE" reg add "$@" /reg:64 /f >/dev/null 2>&1 || true; }
KEY='HKLM\Software\Monolith Productions\Blood2\1.0'
reg "$KEY" /v WorkingDirectory /t REG_SZ /d "$("$WINE" winepath -w "$HERE" 2>/dev/null)"
reg "$KEY" /v Nightmares /t REG_DWORD /d 1
fi
# The registry commands above run with no display, and they start a Wine
# server whose desktop has no display. Wait until it stops: when headless,
# a server program that connects to it crashes ("Unhandled page fault").
if [ -n "$HEADLESS" ]; then
    "${WINESERVER:-wineserver}" -w >/dev/null 2>&1 || true
fi

if [ -n "$CONFIG" ]; then
    set -- -GO -CONFIG "$CONFIG.cfg" "$@"
fi
ondisplay "$WINE" $EXE "$@"
