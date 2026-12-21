#!/usr/bin/env python3
"""score_d3d_new.py <objdir> [-w] -- score the staging files of
src/engine-blood2/d3d against out/reference/D3D.REN.

Reads progress/engine-blood2/d3d-new.csv (address, size, file, symbol).
For each row it runs ext/tools/fndiff.py on <objdir>/<file stem>.obj at
the retail address, with the size of the row. It prints one line for each
function and the totals. With -w it writes the status column again.

Compile the files first, with icl-3.0 and the flags /O1 /Qip
/D B2_D3D_STAGING and these per-file flags (out/scratch/engine-d3d/
d3dcc.sh does this in the build image; icl-3.0 is in ext/toolchains):
  lmsurfaces.cpp: -mIPOPT_inline_max_total_stats=2700
  drawlightmaps_new.cpp, drawgouraud_new.cpp:
      -mIPOPT_inline_max_stats=4 -mGLOB_opt_for_size=1
The header of each file tells why. -mIPOPT_inline_max_stats=4 stops icl
from expanding the static helper functions into the scoring stand-in
caller of drawlightmaps_new.cpp. The real callers are not written yet.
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
    objdir = args[0]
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
