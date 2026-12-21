#!/usr/bin/env python3
"""score_d3d_new.py [objdir] [-w] -- score the Blood II files of
src/engine-blood2/d3d against out/reference/D3D.REN, object by object.

Reads progress/engine-blood2/d3d-new.csv (address, size, file, symbol).
For each row it runs ext/tools/fndiff.py on <objdir>/<file stem>.obj at
the retail address, with the size of the row. It prints one line for each
function and the totals. With -w it writes the status column again.

The objects are those of the D3D.REN build (build/compile.sh D3DRen):
objdir is out/release-tree/src/engine-blood2/projects/D3DRen/Release by
default. src/engine-blood2/projects/D3DRen/D3DRen.dsp gives the options
of each file (the header of each file tells why). The scoreboard
(build/progress.sh) scores the same functions in the linked D3D.REN; this
script is faster when only these files change.
"""
import csv
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CSV = os.path.join(ROOT, "progress", "engine-blood2", "d3d-new.csv")


def main():
    args = [a for a in sys.argv[1:] if a != "-w"]
    write = "-w" in sys.argv[1:]
    objdir = args[0] if args else os.path.join(
        ROOT, "out", "release-tree", "src", "engine-blood2", "projects", "D3DRen", "Release")
    rows = list(csv.DictReader(open(CSV)))
    nid = nbytes = tot = 0
    for r in rows:
        stem = os.path.splitext(r["file"])[0]
        obj = os.path.join(objdir, stem + ".obj")
        cmd = [sys.executable, os.path.join(ROOT, "ext", "tools", "fndiff.py"),
               r["address"], obj, r["symbol"],
               "--image=" + os.path.join(ROOT, "out", "reference", "D3D.REN"),
               "--end=+" + r["size"]]
        out = subprocess.run(cmd, capture_output=True, text=True)
        text = out.stdout + out.stderr
        ident = "byte-identical" in text
        first = text.splitlines()[0] if text else "?"
        r["status"] = "identical" if ident else "near"
        size = int(r["size"])
        tot += size
        if ident:
            nid += 1
            nbytes += size
        print("%-11s %5d %-16s %-26s %-9s %s" % (r["address"], size, r["file"],
              r["symbol"], r["status"], "" if ident else first))
    print("identical: %d of %d functions, %d of %d bytes" % (nid, len(rows), nbytes, tot))
    if write:
        with open(CSV, "w", newline="") as f:
            w = csv.DictWriter(f, fieldnames=list(rows[0].keys()), lineterminator="\n")
            w.writeheader()
            w.writerows(rows)


if __name__ == "__main__":
    main()
