#!/usr/bin/env python3
"""The retail art our binaries are compiled with, in assets/art/.

  build/art.py write <retaildir>    write assets/art/ again from the retail game
  build/art.py check <retaildir>    check assets/art/ against the retail game

One of our programs has resources whose art is not in Monolith's source
release: the launcher, BLOOD2.EXE (src/Blood2/Launcher/Blood2.rc: its two
icons, two cursors, the bitmaps and palettes of its four pictures, and
their four sounds). That art is the retail game's. It is committed,
unchanged, in assets/art/ (assets/README.md):

  assets/art/launcher/   BLOOD2.EXE's art (blood2-nm-eu: The Nightmare
                         Levels' launcher, which replaces Blood II's)

build/build.mk copies these files into src/Blood2/Launcher/res/, where the
resource script includes them from. So every build has them, with or
without the retail game, and every binary is the same.

ext/tools/rsrc2rc.py reads the art out of the retail binary in <retaildir>
(out/retail/blood2-nm-eu/: build/retail.sh), with the names that
Blood2.rc gives the files. `write` (make art) writes it into assets/art/.
`check` (make art-check; every build with the retail game runs it) writes
it into a temporary directory and compares: exit status 1 if a file
differs, is missing or is extra.
"""
import filecmp
import os
import shutil
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ART = os.path.join(REPO, "assets", "art")
RSRC2RC = os.path.join(REPO, "ext", "tools", "rsrc2rc.py")

# <assets/art/ directory>: (<retail image>, <the .rc rsrc2rc writes, whose
# stem names the files>, {<file rsrc2rc writes>: <file in assets/art/>} or
# None for every file it writes into res/)
SETS = {
    "launcher": ("BLOOD2.EXE", "Blood2.rc", None),
}


def extract(retaildir, dest):
    """Every set's files into dest/<set>/."""
    for d, (image, rc, keep) in SETS.items():
        work = tempfile.mkdtemp(prefix="art-")
        try:
            subprocess.run([sys.executable, RSRC2RC, os.path.join(retaildir, image),
                            os.path.join(work, rc)],
                           check=True, stdout=subprocess.DEVNULL)
            res = os.path.join(work, "res")
            out = os.path.join(dest, d)
            os.makedirs(out, exist_ok=True)
            files = sorted(os.listdir(res))
            pairs = [(f, f) for f in files] if keep is None else sorted(keep.items())
            for src, to in pairs:
                shutil.copyfile(os.path.join(res, src), os.path.join(out, to))
        finally:
            shutil.rmtree(work)


def listing(root):
    out = set()
    for d, _dirs, files in os.walk(root):
        for f in files:
            out.add(os.path.relpath(os.path.join(d, f), root))
    return out


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in ("write", "check"):
        sys.exit(__doc__)
    mode, retaildir = sys.argv[1], sys.argv[2]
    if mode == "write":
        for d in SETS:
            shutil.rmtree(os.path.join(ART, d), ignore_errors=True)
        extract(retaildir, ART)
        print(f"   wrote assets/art/ ({len(listing(ART))} files) from {retaildir}")
        return 0
    tmp = tempfile.mkdtemp(prefix="art-check-")
    try:
        extract(retaildir, tmp)
        want, have = listing(tmp), listing(ART) if os.path.isdir(ART) else set()
        have = {f for f in have if f.split(os.sep, 1)[0] in {d.split("/")[0] for d in SETS}}
        bad = [f"missing  assets/art/{f}" for f in sorted(want - have)]
        bad += [f"extra    assets/art/{f}" for f in sorted(have - want)]
        bad += [f"differs  assets/art/{f}" for f in sorted(want & have)
                if not filecmp.cmp(os.path.join(tmp, f), os.path.join(ART, f), shallow=False)]
    finally:
        shutil.rmtree(tmp)
    for line in bad:
        print(f"   {line}")
    if bad:
        print("error: assets/art/ is not the retail art: run make art", file=sys.stderr)
        return 1
    print(f"   assets/art/ is the retail art ({len(want)} files)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
