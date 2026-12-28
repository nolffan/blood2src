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
# DLLs). Then the renderer (D3D.REN) and the screen mode (PLAYTEST_RES,
# PLAYTEST_DEPTH below; default 640x480, 16 bits, 32 when modern). In a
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
#   dialog <word> [timeout]  wait (default 60 s) for a dialog box with
#                      <word> in its title, and focus it (the multiplayer
#                      dialogs: "dialog Wizard")
#   wait <secs>        sleep (fractions allowed)
#   key <keysym>...    tap keys (X keysyms: Up Down Left Right Return Escape
#                      Control_L space F6 F7 ...)
#   hold <keysym> <secs>  hold a key down
#   shot <name>        a screenshot, shots/<name>.png
#   expect <file>      fail (EXITED) unless the game wrote <file> (a path
#                      in the run directory)
#   turn <dx> <dy> [steps]  move the mouse by dx, dy counts, in steps
#                      (default 10) 0.03 s apart (xdotool mousemove_relative)
#   pad [<control>...] the test controller of the modern build
#                      (docs/MODERN.md, M-17, B-5): its state is now the
#                      controls given, all others released; `pad` alone
#                      releases all. Controls: a b x y lb rb back start ls rs
#                      up down left right (buttons; up..right the d-pad),
#                      lx=<n> ly=<n> rx=<n> ry=<n> (sticks, -100..100
#                      percent, y up positive), lt=<n> rt=<n> (triggers,
#                      0..100). The game reads it from the file that
#                      LITHTECH_PADTEST names (the run directory's pad.txt);
#                      before the first `pad` there is no pad
#   tap <control>...   push and release each control in turn
#   click <button>...  click mouse buttons (xdotool: 1 left, 2 middle,
#                      3 right, 4 wheel up, 5 wheel down)
#   quit [timeout]     the end of the script: wait (default 30 s) for the
#                      game to stop (after the script quit it in the
#                      menu); then the result is QUIT, not EXITED, and the
#                      run directory keeps the autoexec.cfg that the game
#                      saved
# The retail keys (DEFAULTS.CFG): the arrow keys move and turn. The modern
# build (docs/MODERN.md, B-7) moves with W, S, A, D: the arrow keys Left
# and Right still turn, Up and Down do nothing.
#
# Settings: PLAYTEST_ARGS="..." more engine arguments;
# PLAYTEST_CONFIG=<file>: with a script, start from this autoexec.cfg (e.g.
# the one that an earlier run saved), not from autoexec.cfg.retail;
# PLAYTEST_RENDERER=SOFT.REN the software renderer (default D3D.REN; a
# modern game directory reads that name as d3d9.ren, and d3d6.ren is the
# DirectX 6 renderer: docs/MODERN.md, M-21); PLAYTEST_EXE=<program>
# the program to start (default: CLIENT.EXE, or in a modern game directory
# Blood2.exe or Blood2NM.exe);
# PLAYTEST_RES=1280x720 the screen mode's size (and the Xvfb screen's;
# default 640x480); PLAYTEST_SCREEN=WxH the Xvfb screen's size, if it is
# not the mode's (for a window); PLAYTEST_DEPTH=16 or 32 its bit depth
# (default 32 in a modern game directory, else 16; docs/MODERN.md, M-5);
# PLAYTEST_AUDIO=1: the sound output goes to audio.raw (ALSA's file
# plugin; 32-bit float samples) and audio.txt gives its number of samples
# that are not zero (docs/MODERN.md, M-15).
# (From shogosrc's build/playtest.sh.)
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
    # MUSIC/: the Interactive Music Architecture writes iMusic.ini in the
    # music directory that it plays (IMUSIC25.DLL, its style cache). The
    # run gets its own directories, with its own copies of iMusic.ini and
    # links to the other files, so that the game directory (and the
    # retail files that it hard-links) never change.
    if [ "$(echo "$b" | tr '[:upper:]' '[:lower:]')" = music ] && [ -d "$f" ]; then
        for d in "$f"/*/; do
            sub="$(basename "$d")"
            mkdir -p "$RUN/$b/$sub"
            for m in "$d"*; do
                mb="$(basename "$m")"
                case "$(echo "$mb" | tr '[:upper:]' '[:lower:]')" in
                    imusic.ini) cp "$m" "$RUN/$b/$sub/$mb" ;;
                    *) ln -s "../../$REL/$b/$sub/$mb" "$RUN/$b/$sub/$mb" ;;
                esac
            done
        done
        continue
    fi
    if [ -f "$f" ] && { [ "$(head -c 2 "$f" | tr -d '\0')" = MZ ] || [ "$(stat -c %s "$f")" -lt 1048576 ]; }; then
        cp "$f" "$RUN/$b"
    else
        ln -s "$REL/$b" "$RUN/$b"
    fi
done
mkdir -p "$RUN/custom"
if [ -n "$SCRIPT" ]; then
    cp "$(abs "$SCRIPT")" "$RUN/script.txt" || exit 2
    cp "$(abs "${PLAYTEST_CONFIG:-$GAME/autoexec.cfg.retail}")" "$RUN/autoexec.cfg" || exit 2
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
# The screen mode: PLAYTEST_RES (default 640x480) and PLAYTEST_DEPTH
# (default 32 in a modern game directory, else 16). The Xvfb screen has the
# size of the mode.
RES="${PLAYTEST_RES:-640x480}"
RES_W="${RES%x*}"; RES_H="${RES#*x}"
case "$RES_W$RES_H" in *[!0-9]*|"") echo "PLAYTEST_RES=$RES: not <width>x<height>"; exit 2 ;; esac
if [ -f "$GAME/Blood2Launcher.exe" ]; then DEPTH="${PLAYTEST_DEPTH:-32}"; else DEPTH="${PLAYTEST_DEPTH:-16}"; fi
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
if [ -n "${PLAYTEST_PLAIN:-}" ]; then
    # as a player starts it: the program gets no arguments (the launcher
    # or the direct start makes the command line, the movies play)
    ARGV=()
else
ARGV+=(++RenderDll "${PLAYTEST_RENDERER:-D3D.REN}" ++screenwidth "$RES_W" ++screenheight "$RES_H"
       ++screendepth "$DEPTH" +DisableMovies 1)
[ "$WORLD" != - ] && ARGV+=(+runworld "$WORLD")
fi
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
# the test controller's state -> $LITHTECH_PADTEST (see `pad`), written
# whole and renamed, so the game never reads half a line
padset() {
    local b=0 lx=0 ly=0 rx=0 ry=0 lt=0 rt=0 a v
    for a in "$@"; do
        case "$a" in
            up) b=$((b|0x1)) ;; down) b=$((b|0x2)) ;; left) b=$((b|0x4)) ;; right) b=$((b|0x8)) ;;
            start) b=$((b|0x10)) ;; back) b=$((b|0x20)) ;; ls) b=$((b|0x40)) ;; rs) b=$((b|0x80)) ;;
            lb) b=$((b|0x100)) ;; rb) b=$((b|0x200)) ;;
            a) b=$((b|0x1000)) ;; b) b=$((b|0x2000)) ;; x) b=$((b|0x4000)) ;; y) b=$((b|0x8000)) ;;
            l[xy]=*|r[xy]=*) v=$(( ${a#*=} * 32767 / 100 )); eval "${a%%=*}=$v" ;;
            l[t]=*|r[t]=*) v=$(( ${a#*=} * 255 / 100 )); eval "${a%%=*}=$v" ;;
            *) echo "pad: unknown $a" >&2 ;;
        esac
    done
    echo "$b $lx $ly $rx $ry $lt $rt" > "$LITHTECH_PADTEST.part" && mv -f "$LITHTECH_PADTEST.part" "$LITHTECH_PADTEST"
}
WIN=""""
STOPPED=""; QUIT=""
if [ -f script.txt ]; then
    while IFS= read -r line || [ -n "$line" ]; do
        line="${line%%#*}"; set -- $line
        [ $# -eq 0 ] && continue
        if [ "$1" = quit ] && ! alive; then QUIT=1; break; fi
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
            dialog)
                D=""
                for _ in $(seq "${2:-60}"); do
                    D=$(xdotool search --onlyvisible --name "$1" 2>/dev/null | head -1)
                    [ -n "$D" ] && break; sleep 1
                done
                [ -z "$D" ] && { STOPPED="no dialog \"$1\" after ${2:-60}s"; break; }
                xdotool windowfocus "$D" 2>/dev/null ;;
            wait) sleep "$1" ;;
            key)  for k in "$@"; do xdotool key --delay 100 "$k"; sleep 0.2; done ;;
            hold) xdotool keydown "$1"; sleep "$2"; xdotool keyup "$1" ;;
            shot) import -window root "shots/$1.png" ;;
            expect) [ -s "$1" ] || { STOPPED="script: $1 was not written"; break; } ;;
            turn) st=${3:-10}; dx=$(( $1 / st )); dy=$(( $2 / st ))
                  for _ in $(seq "$st"); do xdotool mousemove_relative -- $dx $dy; sleep 0.03; done ;;
            pad)  padset "$@" ;;
            tap)  for k in "$@"; do padset "$k"; sleep 0.1; padset; sleep 0.25; done ;;
            click) for b in "$@"; do xdotool click "$b"; sleep 0.3; done ;;
            quit) for _ in $(seq "${1:-30}"); do alive || break; sleep 1; done
                  if alive; then STOPPED="script: the game did not stop after ${1:-30}s"; else QUIT=1; fi
                  break ;;
            *) STOPPED="script: unknown command $cmd"; break ;;
        esac
    done < script.txt
fi
[ -z "$STOPPED" ] && sleep "$SECS"
import -window root shot.png 2>/dev/null
# An access violation (+seh, the default WINEDEBUG) is a crash too: the
# engine's own handler can catch it and hang, and then the direct start
# (Blood2.exe) still waits, as if the game ran. A good run has none.
if grep -q -E 'Unhandled (page fault|exception|stack overflow)|wine: .*(crash|exception)|code=c0000005' wine.log; then
    echo "CRASHED: $(grep -m1 -E 'Unhandled|code=c0000005' wine.log)" > result.txt
elif [ -n "$QUIT" ]; then
    echo "QUIT: the game stopped when the script quit it" > result.txt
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
# One run at a time: all the runs use this prefix, and the "wineserver -k" at
# the end of a run stops the games of the other runs too. A second run waits
# here. Wine must not get the descriptor, or the lock stays after the run.
exec 9> "$REPO/out/play/prefix.lock"
flock 9
# The test controller of the modern build (M-17), only for a script that
# uses it: the file is made by the script's first `pad`; Wine passes the
# variable on to the game. Else the game uses XInput (no pad here).
if [ -n "$SCRIPT" ] && grep -qE '^[[:space:]]*(pad|tap)([[:space:]]|$)' "$RUN/script.txt"; then
    export LITHTECH_PADTEST="$RUN/pad.txt"
fi
export WINEDEBUG="${PLAYTEST_WINEDEBUG:--all,+seh}"
export WINEDLLOVERRIDES="mscoree,mshtml=;winedbg.exe=d"
if [ ! -d "$WINEPREFIX" ]; then
    wineboot -i >/dev/null 2>&1 9>&-; wineserver -w 9>&-
fi
cd "$RUN"
if [ -n "${PLAYTEST_AUDIO:-}" ]; then
    # the game's sound output, written to audio.raw as ALSA gets it
    printf '</usr/share/alsa/alsa.conf>\npcm.!default { type file slave.pcm "null" file "%s" format "raw" }\n' \
        "$RUN/audio.raw" > asound.conf
else
    printf '</usr/share/alsa/alsa.conf>\npcm.!default { type null }\n' > asound.conf
fi
export ALSA_CONFIG_PATH="$RUN/asound.conf"
echo "== $NAME: $EXE $(tr '\n' ' ' < argv.txt)"
xvfb-run -a -s "-screen 0 ${PLAYTEST_SCREEN:-${RES_W}x${RES_H}}x24" bash runner.sh "$SECS" 9>&-
cat result.txt
if [ -n "${PLAYTEST_AUDIO:-}" ]; then
    # Wine's ALSA driver writes 32-bit float samples here
    python3 - "$RUN/audio.raw" <<'PY' | tee audio.txt
import array, sys
a = array.array("f")
try:
    with open(sys.argv[1], "rb") as f:
        d = f.read()
except FileNotFoundError:
    d = b""
a.frombytes(d[:len(d) // 4 * 4])
nz = sum(1 for x in a if x != 0.0)
peak = max((abs(x) for x in a), default=0.0)
print(f"audio: {len(a)} samples, {nz} not zero, peak {peak:.3f}")
PY
fi
grep -q -E '^(ALIVE|QUIT)' result.txt
