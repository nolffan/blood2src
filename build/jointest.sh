#!/usr/bin/env bash
# The multiplayer join test of the modern build (docs/MODERN.md, B-10): does
# a player find a server in the game's dialog, and join it?
#
#   build/jointest.sh [gamedir] [listed|unlisted]     (on the host)
#
# gamedir    a modern game directory (default out/blood2-modern-release)
# listed     (default) the game asks our local master server. The dialog
#            must show the server, and the join must work.
# unlisted   the control: the game asks no master server ("none"). The
#            dialog must not show the server, and there is no join.
#
# JOINTEST_GAME=nm tests The Nightmare Levels.
#
# Three containers run on a private Docker network that has no way to the
# Internet: a local master server (build/gamespy.py stub), a dedicated
# server (build/servertest.sh) and the game (build/playtest.sh with
# build/playtest-join.txt). The server uses UDP port 27999. The dialog also
# sends a broadcast to the local network, but only to port 27888. Thus the
# game can find this server only through the master server.
#
# The server itself is the judge: at the end it gets a \status\ query, and
# its answer must name one player. Written in out/play/<name>-*/ and
# out/play/<name>-master.txt, out/play/<name>-status.txt.
set -u
REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
GAMEDIR="${1:-out/blood2-modern-release}"
MODE="${2:-listed}"
KIND="${JOINTEST_GAME:-blood2}"
IMAGE="${BLOOD2SRC_IMAGE:-blood2src-build}"
PORT=27999
case "$MODE" in listed|unlisted) ;; *) echo "usage: build/jointest.sh [gamedir] [listed|unlisted]" >&2; exit 2 ;; esac
NAME="join-$KIND-$MODE"
NET="blood2src-$NAME"
PLAY="$REPO/out/play"
[ -d "$PLAY/prefix" ] || { echo "$PLAY/prefix missing -- run make test first" >&2; exit 2; }

cleanup() {
    docker rm -f "$NET-master" "$NET-server" "$NET-client" >/dev/null 2>&1
    docker network rm "$NET" >/dev/null 2>&1
    rm -rf "$PLAY/$NAME-prefix-server" "$PLAY/$NAME-prefix-client"
}
trap cleanup EXIT
cleanup
docker network create --internal "$NET" >/dev/null || exit 2

# Each Wine program set gets its own copy of the prefix: two containers
# cannot share one.
cp -a "$PLAY/prefix" "$PLAY/$NAME-prefix-server"
cp -a "$PLAY/prefix" "$PLAY/$NAME-prefix-client"
COMMON=(--init --network "$NET" -u "$(id -u):$(id -g)" -e HOME=/tmp/home -v "$REPO:/repo" -w /repo)

docker run -d --name "$NET-master" "${COMMON[@]}" "$IMAGE" \
    python3 build/gamespy.py stub --seconds 600 >/dev/null || exit 2
MASTER="$(docker inspect -f '{{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}}' "$NET-master")"

docker run -d --name "$NET-server" "${COMMON[@]}" \
    -v "$PLAY/$NAME-prefix-server:/repo/out/play/prefix" \
    -e SERVERTEST_NAME="$NAME-server" -e SERVERTEST_GAME="$KIND" -e SERVERTEST_PORT="$PORT" \
    -e SERVERTEST_USEGAMESPY=1 -e SERVERTEST_SERVERNAME=jointest \
    -e SERVERTEST_ARGS="-MasterServer $MASTER" \
    "$IMAGE" bash build/servertest.sh "$GAMEDIR" 500 >/dev/null || exit 2
SERVER="$(docker inspect -f '{{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}}' "$NET-server")"

for _ in $(seq 120); do
    docker logs "$NET-master" 2>&1 | grep -q 'validate from .* OK' && break
    sleep 1
done
docker logs "$NET-master" 2>&1 | grep -q 'validate from .* OK' ||
    { docker logs "$NET-master" > "$PLAY/$NAME-master.txt" 2>&1; echo "FAILED: the server did not register with the master server"; exit 1; }

if [ "$MODE" = listed ]; then ASK="$MASTER"; else ASK=none; fi
docker run --name "$NET-client" "${COMMON[@]}" \
    -v "$PLAY/$NAME-prefix-client:/repo/out/play/prefix" \
    -e PLAYTEST_NAME="$NAME-client" -e PLAYTEST_GAME="$KIND" \
    -e PLAYTEST_SCRIPT=build/playtest-join.txt -e PLAYTEST_ARGS="+MasterServer $ASK" \
    "$IMAGE" bash build/playtest.sh "$GAMEDIR" - 25 &
CLIENT=$!

# Ask the server while the player is in the game; keep the last answer that
# names a player.
: > "$PLAY/$NAME-status.txt"
PLAYERS=0
while kill -0 $CLIENT 2>/dev/null; do
    S="$(docker exec "$NET-master" python3 build/gamespy.py status "$SERVER:$PORT" 2>/dev/null)"
    N="$(printf '%s' "$S" | sed -n 's/.*\\numplayers\\\([0-9]*\).*/\1/p' | head -1)"
    if [ "${N:-0}" -gt 0 ] || [ "$PLAYERS" = 0 ]; then printf '%s\n' "$S" > "$PLAY/$NAME-status.txt"; fi
    [ "${N:-0}" -gt "$PLAYERS" ] && PLAYERS="$N"
    sleep 3
done
wait $CLIENT; GAME=$?
docker logs "$NET-master" > "$PLAY/$NAME-master.txt" 2>&1
cat "$PLAY/$NAME-status.txt"
echo "the most players on the server: $PLAYERS"

if [ "$MODE" = listed ]; then
    if [ "$PLAYERS" = 1 ] && [ $GAME = 0 ]; then echo "PASSED: the game found the server and joined it"; exit 0; fi
    echo "FAILED: no join (players $PLAYERS, the game's exit status $GAME)"; exit 1
fi
if [ "$PLAYERS" = 0 ]; then echo "PASSED: without a master server, the game does not find the server"; exit 0; fi
echo "FAILED: the game found the server without a master server"; exit 1
