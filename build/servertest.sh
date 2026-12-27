#!/usr/bin/env bash
# The dedicated servers' runtime test: does BLOOD2SV.EXE (or, with
# SERVERTEST_GAME=nm, B2NMSRV.EXE) start a game under Wine and keep it
# running?
#
#   build/servertest.sh [gamedir] [seconds]      (in the build container;
#                                                 `make test` runs it)
#
# gamedir   a game directory as build/all.sh makes it (default
#           out/blood2-legacy-release). It runs as it is.
# seconds   how long to let the server run before the verdict (default 45)
#
# The server starts with -GO (CoolServ.cpp: no setup dialogs; the settings
# are the defaults, or those of its configuration file), under Xvfb, in its
# own directory out/play/<name>/ (<name>: $SERVERTEST_NAME, or the game
# directory's name with -server or -server-nm), set up as build/playtest.sh
# sets up a run: binaries copied, data linked. It is hosting when its window
# is up and it has a UDP port open.
#
# Written in out/play/<name>/:
#   wine.log    what Wine and the server printed
#   shot.png    the screen at the end (the server's window)
#   windows.txt the titles of the visible windows
#   ports.txt   the UDP ports open in the container
#   result.txt  HOSTING / NO PORT / EXITED / CRASHED, and why
# and result.txt is printed. The exit status is 0 only for HOSTING.
set -u
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
for t in wine xvfb-run xdotool import; do
    command -v $t >/dev/null 2>&1 || { echo "servertest.sh: no $t here -- run it in the build container (make test / make shell)"; exit 2; }
done
case "${SERVERTEST_GAME:-blood2}" in
    blood2) EXE=BLOOD2SV.EXE; SUFFIX=server ;;
    nm)     EXE=B2NMSRV.EXE;  SUFFIX=server-nm ;;
    *) echo "servertest.sh: SERVERTEST_GAME=$SERVERTEST_GAME: not blood2 or nm"; exit 2 ;;
esac
GAMEDIR="${1:-out/blood2-legacy-release}"
SECS="${2:-45}"
abs() { case "$1" in /*) echo "$1" ;; *) echo "$REPO/$1" ;; esac; }
GAME="$(abs "$GAMEDIR")"
[ -f "$GAME/$EXE" ] || { echo "$GAME/$EXE missing -- not a game directory (build/all.sh makes one)"; exit 2; }
NAME="${SERVERTEST_NAME:-$(basename "$GAME")-$SUFFIX}"
RUN="$REPO/out/play/$NAME"
rm -rf "$RUN"; mkdir -p "$RUN"

REL="$(python3 -c 'import os,sys; print(os.path.relpath(sys.argv[1], sys.argv[2]))' "$GAME" "$RUN")"
for f in "$GAME"/*; do
    b=$(basename "$f")
    case "$b" in custom) continue ;; esac
    if [ -f "$f" ] && { [ "$(head -c 2 "$f" | tr -d '\0')" = MZ ] || [ "$(stat -c %s "$f")" -lt 1048576 ]; }; then
        cp "$f" "$RUN/$b"
    else
        ln -s "$REL/$b" "$RUN/$b"
    fi
done
mkdir -p "$RUN/custom"
printf '%s\n' "$EXE" > "$RUN/exe.txt"
printf '%s\n' "${SERVERTEST_ARGS:-}" > "$RUN/args.txt"
# The configuration file the server reads with -CONFIG (NetStart.cpp): with
# a service and at least one level, -GO starts the game without the wizard.
# Levels: $SERVERTEST_LEVELS (default Worlds\Multi\BB_Area15).
LEVELS="${SERVERTEST_LEVELS:-Worlds\\Multi\\BB_Area15}"
# $SERVERTEST_USEGAMESPY=1 turns on "Communicate with GameSpy" (the master
# server heartbeat; off by default, so that a test sends nothing to the
# Internet), $SERVERTEST_SERVERNAME names the game, $SERVERTEST_PORT is its
# UDP port (default 0: the engine's, 27888), and $SERVERTEST_ARGS
# goes on the server's command line (e.g. "-MasterServer 127.0.0.1" with
# build/gamespy.py stub: docs/MODERN.md, B-10).
{
    printf '"%s" "%s"\r\n' ServerName "${SERVERTEST_SERVERNAME:-servertest}" ServiceName "Internet TCP/IP" \
        NetService 0 GameType 1 EndType 1 EndFrags 25 MaxPlayers 8 \
        Port "${SERVERTEST_PORT:-0}" \
        UseGameSpy "${SERVERTEST_USEGAMESPY:-0}" ServerReg 0 UpdateInfo 1 DashGoInfo 1
    n=0
    for l in $LEVELS; do printf '"Level%d" "%s"\r\n' $n "$l"; n=$((n+1)); done
    printf '"NumLevels" "%d"\r\n' $n
} > "$RUN/servertest.cfg"

cat > "$RUN/runner.sh" <<'RUNNER'
#!/bin/bash
SECS=$1
EXE="$(cat exe.txt)"
wine "$EXE" -GO -CONFIG servertest.cfg $(cat args.txt) > wine.log 2>&1 &
PID=$!
alive() { kill -0 $PID 2>/dev/null; }
# When the configuration file does not satisfy it, the server shows its
# setup wizard even with -GO: then take every page's defaults (Return is
# "Next"), as an operator would. The shots of its pages show where it stops.
mkdir -p shots
for n in $(seq 30); do
    W=$(xdotool search --onlyvisible --name 'Wizard' 2>/dev/null | head -1)
    [ -n "$W" ] && break; sleep 1
done
n=0; gone=0
while [ $n -lt 15 ] && [ $gone -lt 3 ] && alive; do
    if [ -z "$W" ]; then gone=$((gone+1)); sleep 1
    else
        gone=0; n=$((n+1))
        import -window root "shots/wizard-$n.png" 2>/dev/null
        xdotool windowactivate --sync "$W" >/dev/null 2>&1
        xdotool key Return
        sleep 2
    fi
    W=$(xdotool search --onlyvisible --name 'Wizard' 2>/dev/null | head -1)
done
sleep "$SECS"
import -window root shot.png 2>/dev/null
xdotool search --onlyvisible --name '.' getwindowname %@ > windows.txt 2>/dev/null
# the UDP sockets of the container (its own network namespace), local port
# in decimal
tail -n +2 /proc/net/udp | while read -r _ local _; do echo $(( 16#${local#*:} )); done | sort -n -u > ports.txt
if grep -q -E 'Unhandled (page fault|exception)|wine: .*(crash|exception)' wine.log; then
    echo "CRASHED: $(grep -m1 -E 'Unhandled' wine.log)" > result.txt
elif ! alive; then
    echo "EXITED" > result.txt
elif [ ! -s ports.txt ]; then
    echo "NO PORT: the server runs, but has no UDP port open" > result.txt
else
    echo "HOSTING" > result.txt
fi
wineserver -k 2>/dev/null
RUNNER

export WINEPREFIX="$REPO/out/play/prefix"
export WINEDEBUG="${SERVERTEST_WINEDEBUG:--all,+seh}"
export WINEDLLOVERRIDES="mscoree,mshtml=;winedbg.exe=d"
if [ ! -d "$WINEPREFIX" ]; then
    wineboot -i >/dev/null 2>&1; wineserver -w
fi
cd "$RUN"
echo "== $NAME: $EXE -GO -CONFIG servertest.cfg"
xvfb-run -a -s "-screen 0 800x600x24" bash runner.sh "$SECS"
cat result.txt
echo "-- windows:"; cat windows.txt 2>/dev/null
echo "-- UDP ports:"; tr '\n' ' ' < ports.txt 2>/dev/null; echo
grep -q '^HOSTING' result.txt
