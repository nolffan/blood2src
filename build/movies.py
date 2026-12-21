#!/usr/bin/env python3
"""The movies of the modern build's game directory (build/all.sh, step 2;
docs/MODERN.md, M-13).

  build/movies.py <retail dir> <gamedir> <release>

The game plays MONOLITH.SMK, GTI.SMK and INTRO.SMK from the folder MOVIES
of its own directory; else it looks for them on the CD
(CBloodClientShell::PlayMovie). A "Normal Install" does not copy them, but
build/discs.py installs them as a "Custom" install does (MOVIES/ in the
retail game, build/retail-files.txt). This hard-links them into the game
directory (a copy where a link cannot be made) and records them in
MANIFEST.txt as data of the release (build/retail.py MOVIES). With an
empty <retail dir> (NODISCS=1, build without the retail game) it writes
only their MANIFEST.txt rows: the public archive's install scripts copy
them out of the player's own disc images. Run it from the root of the
tree.
"""
import os
import shutil
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(REPO, "ext", "tools"))
import retailextract as rx  # noqa: E402  (Manifest; the layout, build/retail.py)


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    retail, out, release = sys.argv[1:4]
    ns = {}
    path = os.path.join(REPO, "build", "retail.py")
    with open(path) as f:
        exec(compile(f.read(), path, "exec"), ns)
    man = rx.Manifest(out)
    for p in ns["MOVIES"]:
        dst = os.path.join(out, p)
        if retail:
            src = os.path.join(retail, p)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if not (os.path.exists(dst) and os.path.samefile(src, dst)):
                if os.path.exists(dst):
                    os.unlink(dst)
                try:
                    os.link(src, dst)
                except OSError:
                    shutil.copyfile(src, dst)
        man.add(p, f"data {release}:{p} (the movies, M-13)")
        print(f"   {p}  <-  {release}:{p}" + ("" if retail else " (NODISCS=1: its row only)"))
    man.save()


if __name__ == "__main__":
    main()
