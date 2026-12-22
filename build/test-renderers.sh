#!/usr/bin/env bash
# The renderer regression set (docs/MODERN.md, M-21; from shogosrc's
# build/test-renderers.sh): the same scenes with each renderer of a modern
# game directory, at three screen sizes, and the difference of each pair
# of screenshots.
#
#   build/test-renderers.sh [gamedir]        (in the build container;
#                                             `make test-renderers` runs it)
#
# gamedir   a modern game directory (default out/blood2-modern-release)
#
# Scenes: the main menu; the first view of 01_SubwayA (light maps, fog),
# 06_Airship1 (the pan texture of the sky shadows, sky fog) and
# 09_Abandoned_Buildings (the pan texture), each after its "Press a key"
# screen; the first level of The Nightmare Levels. Renderers:
# TEST_RENDERERS (default "d3d9.ren d3d6.ren"). Sizes: TEST_SIZES
# (default "640x480 1280x720 3840x2160"). Scenes: TEST_SCENES (default all:
# "menu subway airship abandoned nm"). More engine arguments for all runs:
# TEST_ARGS (e.g. "+Antialiasing 4").
#
# Each run is a build/playtest.sh run, out/play/r-<scene>-<size>-<renderer>/.
# The shots go to out/play/renderers/<scene>-<size>-<renderer>.png, and
# out/play/renderers/report.txt has, for each scene and size, the result
# of each run and the difference of the first renderer's shot from the
# others' (ImageMagick's RMSE, 0 is the same picture, and PSNR in dB).
# A level shot is never the same picture twice (the animation, the AI);
# the numbers find a scene that is wrong, the eye does the rest. The exit
# status is 0 only when every run is ALIVE.
set -u
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$REPO"
GAMEDIR="${1:-out/blood2-modern-release}"
RENDERERS="${TEST_RENDERERS:-d3d9.ren d3d6.ren}"
SIZES="${TEST_SIZES:-640x480 1280x720 3840x2160}"
WANT="${TEST_SCENES:-menu subway airship abandoned nm}"
OUT="$REPO/out/play/renderers"
mkdir -p "$OUT"
SCRIPTS="$OUT/scripts"
mkdir -p "$SCRIPTS"

printf 'window\nwait 15\nshot view\n' > "$SCRIPTS/menu.txt"
# a level: the "Press a key to continue" screen, then the first view
printf 'window\nwait 30\nkey Return\nwait 8\nshot view\n' > "$SCRIPTS/level.txt"

# <scene> <game> <world> <script>
SCENES=(
    "menu blood2 - menu.txt"
    "subway blood2 01_SubwayA level.txt"
    "airship blood2 06_Airship1 level.txt"
    "abandoned blood2 09_Abandoned_Buildings level.txt"
    "nm nm Worlds_AO\\Caleb1_CC_C level.txt"
)

REPORT="$OUT/report.txt"
{
    echo "# build/test-renderers.sh $GAMEDIR: renderers $RENDERERS; ${TEST_ARGS:-no extra arguments}"
    echo "# scene size renderer result rmse psnr(dB) (the difference from the first renderer's shot)"
} > "$REPORT"

fails=0
for size in $SIZES; do
    for line in "${SCENES[@]}"; do
        read -r scene game world script <<< "$line"
        [[ " $WANT " == *" $scene "* ]] || continue
        first=""
        for ren in $RENDERERS; do
            name="r-$scene-$size-${ren%.ren}"
            PLAYTEST_GAME="$game" PLAYTEST_RES="$size" PLAYTEST_RENDERER="$ren" PLAYTEST_NAME="$name" \
                PLAYTEST_SCRIPT="$SCRIPTS/$script" PLAYTEST_ARGS="${TEST_ARGS:-}" \
                bash build/playtest.sh "$GAMEDIR" "$world" > "$OUT/$name.log" 2>&1
            result="$(head -n1 "out/play/$name/result.txt" 2>/dev/null || echo NONE)"
            case "$result" in ALIVE*) ;; *) fails=$((fails + 1)) ;; esac
            shot="$OUT/$scene-$size-${ren%.ren}.png"
            rm -f "$shot"
            [ -f "out/play/$name/shots/view.png" ] && cp "out/play/$name/shots/view.png" "$shot"
            rmse="-"; psnr="-"
            if [ -z "$first" ]; then
                first="$shot"
            elif [ -f "$first" ] && [ -f "$shot" ]; then
                rmse="$(compare -metric RMSE "$first" "$shot" null: 2>&1 | sed 's/.*(\(.*\))/\1/')"
                psnr="$(compare -metric PSNR "$first" "$shot" null: 2>&1)"
            fi
            echo "$scene $size $ren ${result%%:*} $rmse $psnr" | tee -a "$REPORT"
        done
    done
done
echo "== $REPORT"
if [ "$fails" -ne 0 ]; then
    echo "test-renderers: $fails run(s) not ALIVE"
    exit 1
fi
echo "test-renderers: all runs ALIVE"
