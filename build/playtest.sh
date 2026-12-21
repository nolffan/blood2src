#!/usr/bin/env bash
# The runtime test: does the game start, load a level and keep running --
# and, with an input script, does it play?
#
#   build/playtest.sh [gamedir] [world] [seconds]       (in the build container;
#                                                        `make test` runs it)
#   PLAYTEST_GAME=nm build/playtest.sh                  The Nightmare Levels
#   PLAYTEST_SCRIPT=<file> build/playtest.sh [gamedir] [world]
#
# gamedir   a game directory as build/all.sh makes it (default
#           out/blood2-legacy-release). It runs as it is: every binary in it
#           runs, nothing is put in its place.
# world     a world, as the game shell names it (StartNewWorld adds Worlds\ to
#           a bare name). The default is the first level the new game starts
#           with (BloodClientShell.cpp): 01_SubwayA (Blood II), or
#           Worlds_AO\Caleb1_CC_C (The Nightmare Levels). The game then
#           waits on the chapter screen.
#           "-" starts on the main menu (the intro movies are off:
#           +DisableMovies 1)
# seconds   how long to let it run before the verdict (default 60; with a
#           script: idle seconds after the script, default 0)
#
# The engine is started as the launcher (BLOOD2.EXE, 0x4054c0) starts it:
# CLIENT.EXE -windowtitle "Blood2: The Chosen", then -rez for BLOOD2.REZ,
# SOUND.REZ, the custom directory, BLOOD2P.REZ, BLOOD2P2.REZ and BLOOD2L.REZ
# (our game DLLs); for The Nightmare Levels (PLAYTEST_GAME=nm) the title
# "Blood2: Nightmares" and also Blood2Nm.rez and Blood2Nm2.rez (their game
# DLLs). Then the renderer (D3D.REN) and a 640x480x16 screen mode. In a
# modern game directory (it has Blood2Launcher.exe) the test starts
# Blood2.exe, or Blood2NM.exe for The Nightmare Levels, instead: it starts
# the game directly, with the same command line, and waits for it
# (docs/MODERN.md, B-1). It gets only the arguments after the rez stack.
# The test then is ALIVE only while Blood2.exe or Blood2NM.exe waits for
# the game. (PLAYTEST_EXE=CLIENT.EXE starts the engine itself.) It runs
# under Xvfb in its own directory out/play/<name>/ (<name>: $PLAYTEST_NAME,
# or the game directory's name and the game). The binaries and small files
# are copied there, the archives and directories linked, so the game
# directory itself is never changed; autoexec.cfg (the engine rewrites it)
# and the save directory are private copies. The container has no sound
# card: ALSA's null device takes the game's sound (asound.conf). The Wine
# prefix is out/play/prefix (made the first time).
#
# Written in out/play/<name>/:
#   wine.log    what Wine and the game printed
#   shot.png    the screen at the end; shots/<n>.png the script's shots
#   result.txt  ALIVE / EXITED / CRASHED, and why
# and result.txt is printed. The exit status is 0 only for ALIVE.
#
# A script (PLAYTEST_SCRIPT=<file>) drives the game with xdotool, one
# command a line ('#' starts a comment). With a script the run starts from
# the shipped autoexec.cfg (autoexec.cfg.retail).
#   window [timeout]   wait (default 120 s) for the game's window, and focus
#                      it; put it first
#   wait <secs>        sleep (fractions allowed)
#   key <keysym>...    tap keys (X keysyms: Up Down Left Right Return Escape
#                      Control_L space F6 F7 ...)
#   hold <keysym> <secs>  hold a key down
#   shot <name>        a screenshot, shots/<name>.png
#   expect <file>      fail (EXITED) unless the game wrote <file> (a path
#                      in the run directory)
#
# Settings: PLAYTEST_ARGS="..." more engine arguments;
# PLAYTEST_RENDERER=SOFT.REN the software renderer; PLAYTEST_EXE=<program>
# the program to start (default: CLIENT.EXE, or in a modern game directory
# Blood2.exe or Blood2NM.exe).
set -u
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
for t in wine xvfb-run xdotool import; do
    command -v $t >/dev/null 2>&1 || { echo "playtest.sh: no $t here -- run it in the build container (make test / make shell)"; exit 2; }
done
GAMEKIND="${PLAYTEST_GAME:-blood2}"
case "$GAMEKIND" in
    blood2) TITLE="Blood2: The Chosen"; DEFWORLD='01_SubwayA' ;;
    nm)     TITLE="Blood2: Nightmares"; DEFWORLD='Worlds_AO\Caleb1_CC_C' ;;
    *) echo "playtest.sh: PLAYTEST_GAME=$GAMEKIND: not blood2 or nm"; exit 2 ;;
esac
GAMEDIR="${1:-out/blood2-legacy-release}"
WORLD="${2:-$DEFWORLD}"
SCRIPT="${PLAYTEST_SCRIPT:-}"
if [ -n "$SCRIPT" ]; then SECS="${3:-0}"; else SECS="${3:-60}"; fi
abs() { case "$1" in /*) echo "$1" ;; *) echo "$REPO/$1" ;; esac; }
GAME="$(abs "$GAMEDIR")"
for f in CLIENT.EXE BLOOD2.REZ BLOOD2L.REZ autoexec.cfg.retail; do
    [ -f "$GAME/$f" ] || { echo "$GAME/$f missing -- not a game directory (build/all.sh makes one)"; exit 2; }
done
NAME="${PLAYTEST_NAME:-$(basename "$GAME")-$GAMEKIND}"
RUN="$REPO/out/play/$NAME"
rm -rf "$RUN"; mkdir -p "$RUN/shots"

# binaries and small files copied, archives and directories linked (relative)
REL="$(python3 -c 'import os,sys; print(os.path.relpath(sys.argv[1], sys.argv[2]))' "$GAME" "$RUN")"
for f in "$GAME"/*; do
    b=$(basename "$f")
    case "$b" in autoexec.cfg|Save|SAVE|custom) continue ;; esac
    if [ -f "$f" ] && { [ "$(head -c 2 "$f" | tr -d '\0')" = MZ ] || [ "$(stat -c %s "$f")" -lt 1048576 ]; }; then
        cp "$f" "$RUN/$b"
    else
        ln -s "$REL/$b" "$RUN/$b"
    fi
done
mkdir -p "$RUN/custom"
if [ -n "$SCRIPT" ]; then
    cp "$(abs "$SCRIPT")" "$RUN/script.txt" || exit 2
    cp "$GAME/autoexec.cfg.retail" "$RUN/autoexec.cfg"
else
    cp "$GAME/autoexec.cfg" "$RUN/autoexec.cfg" 2>/dev/null || cp "$GAME/autoexec.cfg.retail" "$RUN/autoexec.cfg"
fi

EXE="${PLAYTEST_EXE:-}"
if [ -z "$EXE" ]; then
    if [ -f "$GAME/Blood2Launcher.exe" ]; then
        if [ "$GAMEKIND" = nm ]; then EXE=Blood2NM.exe; else EXE=Blood2.exe; fi
    else
        EXE=CLIENT.EXE
    fi
fi
[ -f "$RUN/$EXE" ] || { echo "$GAME/$EXE missing"; exit 2; }
ARGV=()
if [ "$EXE" = CLIENT.EXE ]; then
    # the launcher's command line (BLOOD2.EXE, 0x4054c0)
    ARGV=(-windowtitle "$TITLE")
    have() { [ -e "$RUN/$1" ]; }
    for r in BLOOD2.REZ SOUND.REZ; do have $r && ARGV+=(-rez $r); done
    ARGV+=(-rez custom)
    REZS=(BLOOD2P.REZ BLOOD2P2.REZ BLOOD2L.REZ)
    [ "$GAMEKIND" = nm ] && REZS+=(BLOOD2NM.REZ BLOOD2NM2.REZ)
    for r in "${REZS[@]}"; do
        # the archives are on a case-sensitive file system here: find each by name
        f="$(ls -d -- "$RUN"/* 2>/dev/null | xargs -n1 basename | grep -ix -- "$r" | head -1)"
        [ -n "$f" ] && ARGV+=(-rez "$f")
    done
fi
ARGV+=(++RenderDll "${PLAYTEST_RENDERER:-D3D.REN}" ++screenwidth 640 ++screenheight 480
       ++screendepth 16 +DisableMovies 1)
[ "$WORLD" != - ] && ARGV+=(+runworld "$WORLD")
# shellcheck disable=SC2206
[ -n "${PLAYTEST_ARGS:-}" ] && ARGV+=($PLAYTEST_ARGS)
printf '%s\n' "${ARGV[@]}" > "$RUN/argv.txt"
printf '%s\n' "$TITLE" > "$RUN/title.txt"
echo "$EXE" > "$RUN/exe.txt"

cat > "$RUN/runner.sh" <<'RUNNER'
#!/bin/bash
SECS=$1
TITLE="$(cat title.txt)"
mapfile -t ARGV < argv.txt
wine "$(cat exe.txt)" "${ARGV[@]}" > wine.log 2>&1 &
PID=$!
alive() { kill -0 $PID 2>/dev/null; }
WIN=""
STOPPED=""
if [ -f script.txt ]; then
    while IFS= read -r line || [ -n "$line" ]; do
        line="${line%%#*}"; set -- $line
        [ $# -eq 0 ] && continue
        alive || { STOPPED="the game stopped during the script, before: $line"; break; }
        cmd=$1; shift
        case "$cmd" in
            window)
                t=${1:-120}; WIN=""
                for _ in $(seq "$t"); do
                    WIN=$(xdotool search --name "^${TITLE}\$" 2>/dev/null | head -1)
                    [ -n "$WIN" ] && break; sleep 1
                done
                [ -z "$WIN" ] && { STOPPED="no game window after ${t}s"; break; }
                xdotool windowactivate "$WIN" 2>/dev/null; xdotool windowfocus "$WIN" 2>/dev/null
                xdotool mousemove 320 240 ;;
            wait) sleep "$1" ;;
            key)  for k in "$@"; do xdotool key --delay 100 "$k"; sleep 0.2; done ;;
            hold) xdotool keydown "$1"; sleep "$2"; xdotool keyup "$1" ;;
            shot) import -window root "shots/$1.png" ;;
            expect) [ -s "$1" ] || { STOPPED="script: $1 was not written"; break; } ;;
            *) STOPPED="script: unknown command $cmd"; break ;;
        esac
    done < script.txt
fi
[ -z "$STOPPED" ] && sleep "$SECS"
import -window root shot.png 2>/dev/null
if grep -q -E 'Unhandled (page fault|exception)|wine: .*(crash|exception)' wine.log; then
    echo "CRASHED: $(grep -m1 -E 'Unhandled' wine.log)" > result.txt
elif ! alive; then
    echo "EXITED${STOPPED:+: $STOPPED}" > result.txt
elif [ -n "$STOPPED" ]; then
    echo "EXITED: $STOPPED" > result.txt
else
    echo "ALIVE" > result.txt
fi
wineserver -k 2>/dev/null
RUNNER

export WINEPREFIX="$REPO/out/play/prefix"
export WINEDEBUG="${PLAYTEST_WINEDEBUG:--all,+seh}"
export WINEDLLOVERRIDES="mscoree,mshtml=;winedbg.exe=d"
if [ ! -d "$WINEPREFIX" ]; then
    wineboot -i >/dev/null 2>&1; wineserver -w
fi
cd "$RUN"
printf '</usr/share/alsa/alsa.conf>\npcm.!default { type null }\n' > asound.conf
export ALSA_CONFIG_PATH="$RUN/asound.conf"
echo "== $NAME: $EXE $(tr '\n' ' ' < argv.txt)"
xvfb-run -a -s "-screen 0 640x480x24" bash runner.sh "$SECS"
cat result.txt
grep -q '^ALIVE' result.txt
