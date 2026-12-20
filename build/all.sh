#!/usr/bin/env bash
# `make`: build the game.
#
#   build/all.sh          (inside the build container; the Makefile runs it)
#
# For now this compiles and links what has source (build/compile.sh): both
# games' CShell.dll, Object.lto, CRes.dll and SRes.dll, and both dedicated
# servers, with the release's prebuilt Misc libraries. `make progress`
# scores them. Assembling a game directory from them and the retail game
# (out/blood2-legacy-release/) is docs/PLAN.md's package 7.
set -e
cd "$(dirname "${BASH_SOURCE[0]}")/.."
bash build/compile.sh all
