#!/usr/bin/env python3
"""A game directory's MANIFEST.txt rows of the retail data, without the
retail game (NODISCS=1: build/all.sh, BLOOD2SRC_NODISCS=1).

  build/nodiscs.py resources  <release> <gamedir>
  build/nodiscs.py thirdparty <release> <gamedir>

A build with the retail game copies its data into the game directory
(ext/tools/retailextract.py resources and thirdparty, with the layout of
build/retail.py) and records each file in MANIFEST.txt. A build without
it copies nothing, but writes the same rows, from build/retail-files.txt.
Thus the game directory's MANIFEST.txt tells, in both builds, which files
come from the player's own discs. Run it from the root of the tree.
"""
import os
import sys
from pathlib import Path

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "ext", "tools"))
sys.path.insert(0, os.path.join(REPO, "build"))
import retailextract as rx  # noqa: E402  (the layout, build/retail.py; Manifest)
import discs as disclist  # noqa: E402


def main():
    a = sys.argv[1:]
    if len(a) != 3 or a[0] not in ("resources", "thirdparty"):
        sys.exit(__doc__)
    cmd, release, gamedir = a[0], a[1], Path(a[2])
    if release != disclist.RELEASE:
        sys.exit(f"nodiscs.py: {release}: build/retail-files.txt is {disclist.RELEASE}")
    files = [f.path for f in disclist.List().files]

    def find(name):
        for p in files:
            if p.lower() == name.lower():
                return p
        sys.exit(f"nodiscs.py: no {release}:{name} in build/retail-files.txt")

    gamedir.mkdir(parents=True, exist_ok=True)
    man = rx.Manifest(gamedir)
    if cmd == "resources":
        for p in files:
            if p.split("/", 1)[0] in rx.DATA_DIRS and "/" in p:
                man.add(p, f"data {release}:{p}")
                # (the directory itself, as a build with the discs has it)
                (gamedir / p).parent.mkdir(parents=True, exist_ok=True)
        for name, copy in rx.RETAIL_COPIES:
            man.add(copy, f"data {release}:{find(name)}")
        for name in rx.REZ:
            p = find(name)
            man.add(p, f"data {release}:{p} (game binaries inside zeroed)")
    else:
        for p in files:
            if "/" not in p and rx.is_third_party(p):
                man.add(p, f"THIRD-PARTY {release}:{p}")
    man.save()


if __name__ == "__main__":
    main()
