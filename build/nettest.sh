#!/usr/bin/env bash
# Does a dedicated server stay up when it gets bad network messages?
#
#   build/nettest.sh [gamedir]      (in the build container)
#
# gamedir   a game directory (default out/blood2-modern-release)
#
# SERVERTEST_GAME=nm tests The Nightmare Levels. build/servertest.sh runs
# the server, and build/nettest.py sends the messages and gives the result
# (it lists them). The server must also be up at the end. The legacy build
# does not pass, on purpose: it has the bugs of the retail game
# (docs/RETAIL_BUGS.md).
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 2
GAMEDIR="${1:-out/blood2-modern-release}"
KIND="${SERVERTEST_GAME:-blood2}"
export SERVERTEST_NAME="${SERVERTEST_NAME:-$(basename "$GAMEDIR")-nettest-$KIND}"
bash build/servertest.sh "$GAMEDIR" 75 > "/tmp/$SERVERTEST_NAME.txt" 2>&1 &
SERVER=$!
python3 build/nettest.py "$KIND"; MESSAGES=$?
wait $SERVER; UP=$?
cat "/tmp/$SERVERTEST_NAME.txt"
[ $MESSAGES = 0 ] && [ $UP = 0 ]
