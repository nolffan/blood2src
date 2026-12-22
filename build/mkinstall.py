#!/usr/bin/env python3
"""The install scripts and the retail checksum list of a game directory's
public archive, from metadata only.

  build/mkinstall.py <gamedir> <outdir> [--write-doc]

A game directory holds the retail game's data as well as what we built:
the .rez archives (with the retail game DLLs inside them zeroed), the
DirectMusic music (MUSIC/), the multiplayer characters (PLAYERS/), the
settings files the game reads, the console's background, the shipped
autoexec.cfg (as autoexec.cfg.retail) and, as third-party runtime, Smacker,
Miles and the Interactive Music Architecture runtime (MANIFEST.txt's `data`
and `THIRD-PARTY` rows: ext/tools/retailextract.py, with build/retail.py's
layout), and any retail engine binary that does not run from source yet
(`INTERIM` rows: build/all.sh; none now). The public archive
(build/package.sh) leaves all of that out. The
player puts it back with one install script for each platform:

  linux-install.sh       bash, coreutils and python3
  windows-install.bat    cmd running the PowerShell it carries (5.1, as every
                         Windows 10 and 11 has)
  mac-install.command    the Perl every Mac has, with its own modules, for
                         CrossOver or another Wine

Each script has three modes:

  (no option)  The full install from the player's images of the two discs
               (Blood II: The Chosen and The Nightmare Levels, European or
               USA: build/retail.py's INSTALL_SETS), as .iso images or
               as raw .bin/.cue images (or a .zip of one), which the scripts
               convert to the .iso first. It copies each retail file out of
               the images as it is, then does --prepare, then --verify.
  --prepare    Prepares the retail files that are in the game directory:
               it writes zeros over the data of the retail game DLLs inside
               the .rez archives (P lines: the entries, by name; the script
               reads each archive's own directory, thus it works on an
               archive of any edition), and it makes the live settings
               from the shipped ones if they are not there (O lines). A
               prepared file stays as it is.
  --verify     Checks each retail file against RETAIL.sha256, and the
               files that are different on the discs of the sets against
               RETAIL-<set>.sha256 (one of the sets must agree). It needs
               no disc image.

The Nightmare Levels' disc has Blood II's last update, 2.1 (docs/PLAN.md,
"The retail game"), thus the scripts ask for the two discs only.

None of them reads ISO 9660. An image is recognised by its size and SHA-256
(those of the .iso: a .bin is converted, then checked), and then every byte
the game needs is known. This script writes it as a list (the format is
below, the same as cjacksrc's and avp2src's: version 3): the discs (D, R),
the sets of discs (S), each retail file the game needs and the way to read
it (V, W), each file of the game directory copied from one (F, C, E), the
archives --prepare zeroes (P) and the settings it makes (O).

  BLOOD2INSTALL 3
  D <id> <size> <SHA-256> <name>      a disc's .iso
  R <id> <size>                       its raw .bin's size
  S <name> <id>...                    a set of discs
  V <n> <size> <SHA-256> <path>       a retail file
  W copy <id>:<offset>:<length>...    a way to read it: the ranges of the
                                      .iso, joined, are the file (one W for
                                      each disc that has it: the script
                                      takes the first that it can read)
  F <path> <size> <SHA-256> -|alt <n> a file of the game directory, from V n;
                                      a path with variants (alt: the USA
                                      discs can give another content) has
                                      one F for each, and the script writes
                                      the first that it can read from the
                                      images found, and keeps a file in
                                      place that is any of them
  C <length>                          its bytes
  E                                   its end: the script checks its size
                                      and SHA-256 before it moves it into
                                      place
  P <path> <size> <SHA-256> <entry>...  an archive --prepare zeroes: its
                                      prepared size and SHA-256, and the
                                      entries it zeroes
  O <path> <path>                     the live settings, and the file
                                      --prepare copies to them

This script needs neither the retail game nor a disc image. It reads
build/retail-files.txt (where each retail file is on which disc, its size
and SHA-256), isos/SHA256SUMS (the SHA-256 of each disc's .iso; its size is
build/retail.py's INSTALL_SECTORS) and build/retail-ranges.txt (the zeroed
DLLs in each archive, and the archive's SHA-256 after that: `ZERO
[<release>] <archive> <offset> <size> <entry>` and `ZSUM [<release>]
<archive> <size> <SHA-256>`, the release column as avp2src writes it, or
none, as cjacksrc writes it). The fixed ranges of retail-ranges.txt are
only a check here: a game directory built with the retail game is checked
against them (the zeroed entries that each archive's directory gives must
be at those ranges, and the retail archive in out/retail/, zeroed by its
directory, must give the SHA-256 of the list). Each file the scripts write
must be in the game directory as they write it and --prepare leaves it. One
built without the retail game (NODISCS=1: it has the file NOT-PLAYABLE.txt)
has no game data to check, and gives the same scripts.

The list goes at the end of each script, after a marker line (in the Perl
one, after its __END__); the scripts' code is
build/game-scripts/linux-install.sh, windows-install.ps1 (the .bat's
header is build/retail.py's INSTALL_BAT_HEADER) and mac-install.command.

Writes <outdir>/linux-install.sh, <outdir>/windows-install.bat,
<outdir>/mac-install.command; <outdir>/disc-files.txt, the game
directory's paths the scripts write (the archive leaves them out); and
<outdir>/RETAIL.sha256, the prepared retail files in `sha256sum` format,
but the live settings (autoexec.cfg), which the game rewrites, and the
files that are different on the discs of the sets; and
<outdir>/RETAIL-<set>.sha256, those files as the set gives them (one list
for each different content: RETAIL-Europe.sha256 and RETAIL-USA.sha256, as
shogosrc writes them). --verify checks RETAIL.sha256 and the first
RETAIL-<set>.sha256 whose files are all correct.

The table of retail files in docs/INSTALL.md ("Manual install") comes from
the same data. This script compares it with the blocks between the
`<!-- retail-files <name> -->` and `<!-- end retail-files <name> -->`
lines, and stops if they are not the same. --write-doc writes them. The
blocks are `game` (the `data` and `INTERIM` rows), `movies` (the `data`
rows of the movies, which only the modern build takes: build/retail.py's
MOVIES), `runtime` (the `THIRD-PARTY` rows of both builds) and `legacy`
(the `THIRD-PARTY` rows that only the legacy build takes: the modern build
replaces Smacker and Miles with open-source programs, build/retail.py's
OPEN_RUNTIME and THIRD_PARTY_LEGACY).

The form is cjacksrc's (one game directory). avp2src's is the same with
two game directories and an optional disc; Blood II and The Nightmare
Levels share one directory, and both discs are needed.
"""
import hashlib
import os
import re
import struct
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# the arguments, before the import below
ARGS = [a if a.startswith("--") else os.path.abspath(a) for a in sys.argv[1:]]
sys.path.insert(0, os.path.join(REPO, "build"))
import discs as disclist  # noqa: E402  (build/discs.py)

SCRIPTS = os.path.join(REPO, "build", "game-scripts")
DOC = os.path.join(REPO, "docs", "INSTALL.md")
RANGES = os.path.join(REPO, "build", "retail-ranges.txt")
SUMS = os.path.join(REPO, "isos", "SHA256SUMS")
RELEASE = disclist.RELEASE
# the retail game, as build/discs.py installs it (build/retail.sh:
# out/retail/<release>/; BLOOD2SRC_RETAIL names another place)
RETAILDIR = os.environ.get("BLOOD2SRC_RETAIL") or os.path.join(REPO, "out", "retail", RELEASE)
SECTOR = 2048
RAW_SECTOR = 2352
CHUNK = 1 << 20
NODISCS_MARK = "NOT-PLAYABLE.txt"       # build/all.sh, BLOOD2SRC_NODISCS=1

# The files the game rewrites, kept as their shipped copies (<name>.retail;
# build/retail.py RETAIL_COPIES), and the live file each starts, which
# --prepare writes only if there is none.
SETTINGS = {"autoexec.cfg.retail": "autoexec.cfg"}


def layout():
    ns = {}
    path = os.path.join(REPO, "build", "retail.py")
    with open(path) as f:
        exec(compile(f.read(), path, "exec"), ns)
    return ns


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(CHUNK), b""):
            h.update(b)
    return h.hexdigest()


def load_ranges():
    """({archive: [(offset, size, entry)]}, {archive: (size, sha)}) of
    build/retail-ranges.txt, with or without the release column."""
    zero, zsum = {}, {}
    if not os.path.isfile(RANGES):
        sys.exit("mkinstall: no build/retail-ranges.txt (make retail-ranges writes it)")
    for line in open(RANGES, encoding="utf-8"):
        line = line.rstrip("\n")
        if not line or line.startswith("#"):
            continue
        f = line.split("\t")
        if f[0] == "ZERO" and len(f) == 6 or f[0] == "ZSUM" and len(f) == 5:
            if f[1] != RELEASE:
                sys.exit(f"mkinstall: build/retail-ranges.txt: {f[1]} is not {RELEASE}")
            f = f[:1] + f[2:]
        if f[0] == "ZERO" and len(f) == 5:
            zero.setdefault(f[1], []).append((int(f[2]), int(f[3]), f[4]))
        elif f[0] == "ZSUM" and len(f) == 4:
            zsum[f[1]] = (int(f[2]), f[3])
        else:
            sys.exit(f"mkinstall: build/retail-ranges.txt: an unknown line: {line[:60]}")
    return zero, zsum


def zeroed_sha(path, zeros):
    """The SHA-256 of a file with the (offset, size) ranges as zeros."""
    h = hashlib.sha256()
    pos = 0
    with open(path, "rb") as f:
        for off, size in sorted(zeros) + [(os.path.getsize(path), 0)]:
            while pos < off:
                b = f.read(min(CHUNK, off - pos))
                h.update(b)
                pos += len(b)
            h.update(bytes(size))
            f.seek(size, 1)
            pos += size
    return h.hexdigest()


def iso_sums():
    """{name: SHA-256} of the .iso lines of isos/SHA256SUMS, by the name
    without .iso."""
    out = {}
    for line in open(SUMS, encoding="utf-8"):
        m = re.match(r"([0-9a-f]{64}) [ *](.+)\.iso$", line.strip())
        if m:
            out[m.group(2)] = m.group(1)
    return out


def rez_entries(f):
    """{lower-case name: (name, offset, size)} of each resource of a REZ
    archive (an open binary file), from its own directory. The name is the
    path in the archive, then a dot and the extension that the resource's
    type gives (its four bytes, reversed: "LLD" is .dll). The algorithm of
    the install scripts' --prepare."""
    f.seek(0, 2)
    end = f.tell()
    f.seek(0)
    head = f.read(139)
    if len(head) < 139 or b"RezMgr" not in head[:127]:
        raise ValueError("not a REZ archive")
    version, root, rsize = struct.unpack_from("<3I", head, 127)
    if version != 1:
        raise ValueError(f"REZ version {version}, not 1")
    out, todo, seen = {}, [(root, rsize, "")], set()

    def cstr(data, off):
        z = data.index(b"\0", off)
        return data[off:z].decode("latin-1"), z + 1
    try:
        while todo:
            pos, size, prefix = todo.pop()
            if size == 0:              # an empty directory
                continue
            if pos + size > end or (pos, size) in seen:
                raise ValueError("a damaged directory")
            seen.add((pos, size))
            f.seek(pos)
            data = f.read(size)
            off = 0
            while off < size:
                kind, = struct.unpack_from("<I", data, off)
                if kind == 1:
                    dpos, dsize, _t = struct.unpack_from("<3I", data, off + 4)
                    name, off = cstr(data, off + 16)
                    todo.append((dpos, dsize, f"{prefix}{name}/"))
                elif kind == 0:
                    rpos, rlen, _t, _id, rtype, nkeys = struct.unpack_from("<6I", data, off + 4)
                    name, off = cstr(data, off + 28)
                    _desc, off = cstr(data, off)
                    off += 4 * nkeys
                    ext = struct.pack("<I", rtype).rstrip(b"\0")[::-1].decode("latin-1").lower()
                    full = f"{prefix}{name}" + (f".{ext}" if ext else "")
                    if rpos + rlen > end:
                        raise ValueError(f"{full} goes past the end")
                    out[full.lower()] = (full, rpos, rlen)
                else:
                    raise ValueError("a damaged directory")
    except (struct.error, ValueError, UnicodeDecodeError) as e:
        raise ValueError(f"a damaged directory ({e})")
    return out


def zeroed(path, names):
    """The entries [(offset, size, name)] of an archive that --prepare
    zeroes: the named ones, found in its own directory."""
    with open(path, "rb") as f:
        try:
            ents = rez_entries(f)
        except ValueError as e:
            sys.exit(f"mkinstall: {path}: {e}")
    hits = []
    for n in names:
        if n.lower() not in ents:
            sys.exit(f"mkinstall: {path} has no entry {n}")
        full, pos, size = ents[n.lower()]
        hits.append((pos, size, full))
    return sorted(hits)


def doc_table(rows):
    """A Markdown table of (retail path, game path, note) rows."""
    out = ["| Retail file (in the installed game) | Copy it to | Note |",
           "|---|---|---|"]
    for rp, rel, note in rows:
        out.append(f"| `{rp}` | `{rel}` | {note} |")
    return "\n".join(out) + "\n"


def doc_blocks(text):
    """{name: (start, end)} of the generated blocks of INSTALL.md (their
    contents: between the two marker lines)."""
    out = {}
    for m in re.finditer(r"^<!-- retail-files (\S+) -->\n", text, re.M):
        e = text.find(f"<!-- end retail-files {m.group(1)} -->", m.end())
        if e < 0:
            sys.exit(f"mkinstall: {DOC}: no end of the block {m.group(1)}")
        out[m.group(1)] = (m.end(), e)
    return out


def check_doc(blocks, write):
    text = open(DOC, encoding="utf-8").read()
    have = doc_blocks(text)
    stale = [n for n in blocks if n not in have or text[have[n][0]:have[n][1]] != blocks[n]]
    if not stale:
        return
    if not write:
        sys.exit(f"mkinstall: the table of retail files in docs/INSTALL.md is not what the "
                 f"install data gives (blocks {', '.join(stale)}): run "
                 "build/mkinstall.py <gamedir> <outdir> --write-doc")
    for n in sorted(stale, key=lambda n: -have[n][0] if n in have else 0):
        if n not in have:
            sys.exit(f"mkinstall: {DOC} has no block {n} (<!-- retail-files {n} -->)")
        s, e = have[n]
        text = text[:s] + blocks[n] + text[e:]
    with open(DOC, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(f"   install scripts: wrote the blocks {', '.join(stale)} of docs/INSTALL.md")


def main():
    args = [a for a in ARGS if a != "--write-doc"]
    if len(args) != 2:
        sys.exit(__doc__)
    write_doc = "--write-doc" in ARGS
    ns = layout()
    tag, sets, sectors = ns["INSTALL_TAG"], ns["INSTALL_SETS"], ns["INSTALL_SECTORS"]
    open_runtime = {name.lower() for name, _why in ns["OPEN_RUNTIME"]}
    # the retail files only the legacy build takes, and the movies only the
    # modern build takes (build/retail.py)
    legacy_only = open_runtime | set(ns.get("THIRD_PARTY_LEGACY", ()))
    movies = set(ns.get("MOVIES", ()))
    live = set(SETTINGS.values())
    marker = f"__{tag}_INSTALL_DATA__"
    game, outdir = args[0].rstrip("/"), args[1]
    nodiscs = os.path.isfile(os.path.join(game, NODISCS_MARK))
    lst = disclist.List()
    files = {f.path: f for f in lst.files}
    zero, zsum = load_ranges()
    isos = iso_sums()

    # What in the game directory came from the retail game, and from which
    # of its files (build/all.sh's MANIFEST.txt). The live settings come
    # from --prepare (O), not from the discs. An INTERIM binary (a retail
    # engine binary that does not run from source yet: build/all.sh) is a
    # retail file too: the public archive must not have it.
    wanted, origin = {}, {}               # game path -> retail path, its MANIFEST origin
    for line in open(os.path.join(game, "MANIFEST.txt")):
        line = line.rstrip("\n")
        if line.startswith("#") or "\t" not in line:
            continue
        frm, rel = line.split("\t", 1)
        m = re.match(r"(data|THIRD-PARTY|INTERIM) ([^:]+):(.+?)( \(.*\))?$", frm)
        if not m or rel in live:
            continue
        if m.group(2) != RELEASE:
            sys.exit(f"mkinstall: {rel} came from {m.group(2)}, not {RELEASE}")
        if m.group(3) not in files:
            sys.exit(f"mkinstall: {rel}: {m.group(3)} is not in build/retail-files.txt")
        wanted[rel] = m.group(3)
        origin[rel] = m.group(1)
    if not wanted:
        sys.exit(f"mkinstall: {game}/MANIFEST.txt names no file of the retail game")
    for rel in list(wanted) + list(wanted.values()):
        if re.search(r"[\s\"'`$\\%!|]", rel):
            sys.exit(f"mkinstall: {rel}: a name the scripts do not quote")
    for rp in zero:
        if rp not in wanted.values():
            sys.exit(f"mkinstall: build/retail-ranges.txt zeroes {rp}, which the game "
                     "directory does not take")

    # Each retail file, and the ways to read it from the discs: one V for
    # each content of the file that the discs of INSTALL_SETS give (another
    # edition can give another content: an A line of build/retail-files.txt),
    # with a W for each disc that has it. Each set must give each file.
    used = {i for _name, ids in sets for i in ids}
    sources, vlines = {}, []               # retail path -> [(V n, variant)]
    for rp in sorted(set(wanted.values()), key=str.lower):
        f = files[rp]
        for name, ids in sets:
            if not f.choose(ids):
                sys.exit(f"mkinstall: {rp}: the discs of the set {name} (build/retail.py's "
                         "INSTALL_SETS) do not have it")
        sources[rp] = []
        for v in f.variants:
            ways = [w for w in v.ways if all(i in used for i, _o, _k in w[1])]
            if not ways:
                continue
            n = sum(len(s) for s in sources.values()) + 1
            sources[rp].append((n, v))
            vlines.append(f"V {n} {v.size} {v.sha} {rp}")
            for kind, ranges in ways:
                if kind != "copy":
                    sys.exit(f"mkinstall: {rp}: a way to read it that the scripts do not know")
                vlines.append(f"W {kind} " + " ".join(f"{i}:{o}:{k}" for i, o, k in ranges))

    # Each file of ours: the retail file as it is; the archives --prepare
    # zeroes; the settings it makes.
    records, preps, sums, written = [], [], [], []
    set_sums = {name: [] for name, _ids in sets}    # the variant files, as each set gives them
    rows = {"game": [], "movies": [], "runtime": [], "legacy": []}    # INSTALL.md's tables
    crosschecked = 0
    for rel in sorted(wanted, key=str.lower):
        rp = wanted[rel]
        f = files[rp]
        path = os.path.join(game, rel)
        contents = [v for _n, v in sources[rp]]
        if zero.get(rp):
            if len(contents) != 1:
                sys.exit(f"mkinstall: {rp}: --prepare zeroes it, and the discs give more "
                         "than one content of it")
            if rp not in zsum:
                sys.exit(f"mkinstall: build/retail-ranges.txt has no ZSUM of {rp}")
            psize, psha = zsum[rp]
            if psize != f.size:
                sys.exit(f"mkinstall: {rp}: build/retail-ranges.txt and retail-files.txt "
                         "do not agree on its size")
            fixed = sorted(zero[rp])
            names = [e for _o, _n, e in fixed]
            preps.append(f"P {rel} {psize} {psha} {' '.join(names)}")
            note = "`--prepare` zeroes " + ", ".join(f"`{e}`" for e in names)
            # the cross-check of the fixed ranges: the archive's own
            # directory gives the same entries, at the same places; and the
            # retail archive, zeroed by it, gives the same file
            want = [(o, n, e.lower()) for o, n, e in fixed]
            if not nodiscs:
                if [(o, n, e.lower()) for o, n, e in zeroed(path, names)] != want:
                    sys.exit(f"mkinstall: {rel}: its directory gives other entries than "
                             "build/retail-ranges.txt")
                crosschecked += 1
            raw = os.path.join(RETAILDIR, f.path)
            if os.path.isfile(raw) and os.path.getsize(raw) == f.size:
                hits = zeroed(raw, names)
                if [(o, n, e.lower()) for o, n, e in hits] != want or \
                   zeroed_sha(raw, [(o, n) for o, n, _e in hits]) != psha:
                    sys.exit(f"mkinstall: {raw}, zeroed by its directory, is not the "
                             "file build/retail-ranges.txt gives")
                crosschecked += 1
        else:
            psize, psha = f.size, f.sha
            note = ""
        if rel in SETTINGS:
            note = f"`--prepare` makes `{SETTINGS[rel]}` from it"
        # the prepared file, or each content of the file the discs give
        accept = [(psize, psha)] if zero.get(rp) else [(v.size, v.sha) for v in contents]
        many = len(contents) > 1
        if many:
            if rel in SETTINGS:
                sys.exit(f"mkinstall: {rel}: a setting with variants")
            other = sorted({lst.discs[w[1][0][0]].name for v in contents[1:] for w in v.ways
                            if all(i in used for i, _o, _k in w[1])})
            note = " ".join(filter(None, [note, "The disc " + " and ".join(f"*{d}*" for d in other)
                                          + " has a different file (`RETAIL-<set>.sha256`)"]))
        if not nodiscs and (not os.path.isfile(path) or
                            (os.path.getsize(path), sha256(path)) not in accept):
            sys.exit(f"mkinstall: {rel} in {game} is not what the scripts would write "
                     "(build/retail-files.txt, build/retail-ranges.txt)")
        # one F record for each variant (the flag alt, as avp2src and
        # shogosrc): the scripts write the first that the images found have
        for n, v in sources[rp]:
            records += [f"F {rel} {v.size} {v.sha} {'alt' if many else '-'} {n}", f"C {v.size}", "E"]
        written.append(rel)
        if many:
            for name, ids in sets:
                v = f.choose(ids)[0]
                set_sums[name].append(f"{v.sha}  {rel}")
        else:
            sums.append(f"{accept[0][1]}  {rel}")
        if rel in SETTINGS:
            records.append(f"O {SETTINGS[rel]} {rel}")
            written.append(SETTINGS[rel])
        if rp in movies:
            block = "movies"
        elif origin[rel] in ("data", "INTERIM"):
            block = "game"
        elif os.path.basename(rel).lower() in legacy_only:
            block = "legacy"
        else:
            block = "runtime"
        rows[block].append((rp, rel, note))
    check_doc({n: doc_table(r) for n, r in rows.items() if r}, write_doc)

    data = [f"{tag}INSTALL 3"]
    for i in [i for i in lst.discs if i in used]:      # each disc once
        d = lst.discs[i]
        if d.name not in isos:
            sys.exit(f"mkinstall: isos/SHA256SUMS has no {d.name}.iso")
        size = sectors[i] * SECTOR
        if size < d.size:
            sys.exit(f"mkinstall: {d.name}: INSTALL_SECTORS gives less than its volume")
        data.append(f"D {i} {size} {isos[d.name]} {d.name}")
        # its raw .bin: one 2352-byte sector for each 2048 bytes of the .iso
        data.append(f"R {i} {sectors[i] * RAW_SECTOR}")
    for name, ids in sets:
        data.append(f"S {name} {' '.join(ids)}")
    data += vlines + records + preps

    os.makedirs(outdir, exist_ok=True)
    body = open(os.path.join(SCRIPTS, "linux-install.sh")).read()
    with open(os.path.join(outdir, "linux-install.sh"), "w", newline="\n") as f:
        f.write(body + marker + "\n" + "\n".join(data) + "\n")
    os.chmod(os.path.join(outdir, "linux-install.sh"), 0o755)

    perl = open(os.path.join(SCRIPTS, "mac-install.command")).read()
    if not perl.endswith("\n__END__\n"):
        sys.exit("mkinstall: mac-install.command must end with __END__ (the list follows it)")
    with open(os.path.join(outdir, "mac-install.command"), "w", newline="\n") as f:
        f.write(perl + marker + "\n" + "\n".join(data) + "\n")
    os.chmod(os.path.join(outdir, "mac-install.command"), 0o755)

    ps = open(os.path.join(SCRIPTS, "windows-install.ps1")).read()
    psm = f"#__{tag}_PS__"
    if not ps.isascii() or psm in ps or marker in ps:
        sys.exit("mkinstall: windows-install.ps1 must be ASCII, without the markers")
    bat = ns["INSTALL_BAT_HEADER"].splitlines() + [psm] + ps.splitlines() + [psm, marker] + data
    with open(os.path.join(outdir, "windows-install.bat"), "w", newline="\r\n") as f:
        f.write("\n".join(bat) + "\n")

    with open(os.path.join(outdir, "disc-files.txt"), "w") as f:
        f.write("".join(rel + "\n" for rel in sorted(written, key=str.lower)))
    # RETAIL.sha256: the files that are the same from each set;
    # RETAIL-<set>.sha256: the others, as the set gives them. A set whose
    # list is the same as the list of a set before it has no file of its
    # own (thus RETAIL-Europe.sha256 and RETAIL-USA.sha256: the USA Rev 1
    # Blood II disc gives the files of the European one).
    lists = {"RETAIL.sha256": sums}
    for name, _ids in sets:
        if set_sums[name] and sorted(set_sums[name]) not in [sorted(l) for l in lists.values()]:
            lists[f"RETAIL-{name}.sha256"] = set_sums[name]
    for p in os.listdir(outdir):
        if re.fullmatch(r"RETAIL-.+\.sha256", p) and p not in lists:
            os.unlink(os.path.join(outdir, p))
    for out, lines in lists.items():
        with open(os.path.join(outdir, out), "w", newline="\n") as f:
            f.write("".join(line + "\n" for line in sorted(lines, key=lambda l: l[66:].lower())))
    print(f"   install scripts: {len(written)} files from {len(sources)} retail files "
          f"on the discs (build/retail-files.txt); RETAIL.sha256: {len(sums)} files"
          + "".join(f"; {n}: {len(l)}" for n, l in lists.items() if n != "RETAIL.sha256")
          + (f"; {crosschecked} archives zeroed by their directories match "
             "build/retail-ranges.txt" if crosschecked else "")
          + ("; no game data to check: built without the retail game" if nodiscs else ""))


if __name__ == "__main__":
    main()
