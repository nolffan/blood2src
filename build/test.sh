#!/usr/bin/env bash
# The runtime tests of a game directory (`make test`): the first level of
# Blood II and of The Nightmare Levels (build/playtest.sh), then each
# dedicated server hosting a level (build/servertest.sh). All four run, one
# at a time; the exit status is 0 only when all four pass.
#
#   build/test.sh [gamedir]      (in the build container)
set -u
B="$(dirname "$0")"
GAME="${1:-out/blood2-legacy-release}"
if [ -f "$GAME/NOT-PLAYABLE.txt" ]; then
    echo "error: $GAME was built without the retail game (make NODISCS=1): it does not play" >&2
    exit 1
fi
fails=()
bash "$B/playtest.sh" "$GAME" || fails+=("game: Blood II")
PLAYTEST_GAME=nm bash "$B/playtest.sh" "$GAME" || fails+=("game: The Nightmare Levels")
bash "$B/servertest.sh" "$GAME" || fails+=("server: BLOOD2SV.EXE")
SERVERTEST_GAME=nm bash "$B/servertest.sh" "$GAME" || fails+=("server: B2NMSRV.EXE")
echo
if [ ${#fails[@]} -eq 0 ]; then
    echo "test: all 4 runs passed ($GAME)"
else
    printf 'test: FAILED: %s\n' "${fails[@]}"
    exit 1
fi
