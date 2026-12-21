#!/usr/bin/env python3
"""Install the retail game from your own disc images, and check it.

  build/discs.py install <outdir> [file ...]
  build/discs.py verify  <outdir>
  build/discs.py find    [file ...]
  build/discs.py scan    [file ...]
  build/discs.py ranges  write|check <retaildir>

The retail game is Blood II: The Chosen (Europe) with its expansion The
Nightmare Levels (Europe) installed over it, from the redump dumps of the
two discs. The Nightmare Levels put Blood II at its last patch, 2.1, and add
their own game (docs/PLAN.md, "The retail game"). No part of it is in this
repository. build/retail-files.txt is the list of its files: for each file,
its size, its SHA-256, and where its bytes are on a disc. This script uses
that list and nothing else to install the game, as the two setups do.

The files are the ones you give on the command line. If you give no files,
the script looks in $BLOOD2SRC_ISOS, or else in isos/ at the root of the
repository. Each disc image can be:

  .zip   the redump archive, which holds the .bin and the .cue (it is read
         in place; nothing is unpacked to the disk)
  .cue   a cue sheet: the .bin it names is used
  .bin   a raw image, 2352-byte sectors (the redump dump: MODE1 for
         Blood II, MODE2 form 1 for The Nightmare Levels)
  .iso   a plain image, 2048-byte sectors

A disc is recognised by the volume label and the volume size of its file
system ("BLOOD2" and "B2NIGHTMARES"). Each image must also be one of the
known-good dumps in isos/SHA256SUMS (the .zip, the .bin and the .cue, or the
.iso made from the .bin): `install` hashes it and stops if it is not.
BLOOD2SRC_IMAGE_CHECK=0 skips that check; then the install is correct only
if every file matches the list, which is always checked.

What the setups install (InstallShield 5 scripts that copy whole folders of
the disc; ~/src/rez's README tells the same):

  Blood II          "Normal Install": the disc's GAME folder (with its MUSIC
                    and PLAYERS folders) and DATA folder (BLOOD2.REZ), into
                    the install directory. The intro movies (MOVIES) are
                    installed only by a "Custom" install, as the folder
                    MOVIES of the install directory. The list has them
                    there too (MOVIES/*.SMK), because the modern build
                    plays them from the game directory (docs/MODERN.md,
                    M-13). The legacy game directory does not take them.
  Nightmare Levels  its GAME and DATA folders, into Blood II's directory.
                    Its files replace those of Blood II with the same name
                    (BLOOD2.EXE, CLIENT.EXE, BLOOD2.REZ, ...). Blood II's
                    files it does not replace stay, BLOOD2.ICD too (the
                    SafeDisc-wrapped launcher's program, which nothing runs
                    once The Nightmare Levels' BLOOD2.EXE replaces it).

The setups also write the registry (WorkingDirectory and Nightmares under
HKLM\\Software\\Monolith Productions\\Blood2\\1.0), which the install does not.

Every file is on a disc as it is, in one piece: the list gives its byte
range ("W copy"), so `install` reads no file system. `scan` reads the ISO
9660 file systems, and writes the list again from the discs.

`install` writes the game into <outdir> (the build uses
out/retail/blood2-nm-eu/). A file that is already correct stays. Each file
is written to <name>.part, checked, and then renamed. At the end the script
writes <outdir>/MANIFEST.txt (each file and the disc it came from) and
<outdir>/.retail-files, a copy of the list that it installed. `verify`
checks every file of <outdir> against the list: all the files must be
there, with the correct size and SHA-256, and no other file. Exit status 0
if they are, 1 if not. `find` shows which file is which disc.

Exit status 3 if a disc image is missing or is not a known-good dump: the
message tells you what to supply.

`ranges` writes or checks build/retail-ranges.txt from the installed
retail game in <retaildir> (`make retail-ranges`; every build with the
retail game checks it): the retail game DLLs that the build writes zeros
over in its copies of the .rez archives, and the SHA-256 of each copy.
The install scripts of a public archive do the same to the player's own
copies with this list alone.
"""
import hashlib
import os
import re
import struct
import sys
import zipfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIST = os.path.join(REPO, "build", "retail-files.txt")
RANGES = os.path.join(REPO, "build", "retail-ranges.txt")
SUMS = os.path.join(REPO, "isos", "SHA256SUMS")
SECTOR = 2048
RAW_SECTOR = 2352
SYNC = b"\x00" + b"\xff" * 10 + b"\x00"
CHUNK = 1 << 20
EXTS = (".zip", ".cue", ".bin", ".iso")     # the order they are looked at in
DISCS = ("b2", "nm")                        # the order of the install
RELEASE = "blood2-nm-eu"
ENV = "BLOOD2SRC"


class Disc:
    """One disc image of the list ("D")."""
    def __init__(self, ident, label, blocks, size, sha, name):
        self.id, self.label, self.blocks = ident, label, blocks
        self.size, self.sha, self.name = size, sha, name


class File:
    """One file of the install ("F"), and its way ("W": kind, ranges)."""
    def __init__(self, path, size, sha):
        self.path, self.size, self.sha = path, size, sha
        self.kind, self.ranges = None, []


class List:
    def __init__(self, path=LIST):
        self.discs, self.files = {}, []
        for line in open(path, encoding="utf-8"):
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            f = line.split("\t")
            if f[0] == "D":
                self.discs[f[1]] = Disc(f[1], f[2], int(f[3]), int(f[4]), f[5], f[6])
            elif f[0] == "F":
                self.files.append(File(f[1], int(f[2]), f[3]))
            elif f[0] == "W":
                self.files[-1].kind = f[1]
                for r in f[2].split():
                    ident, off, n = r.split(":")
                    self.files[-1].ranges.append((ident, int(off), int(n)))
            else:
                sys.exit(f"discs.py: {path}: an unknown line: {line[:60]}")


# --- disc images ------------------------------------------------------------

def cue_bin(path, text=None):
    """The .bin a cue sheet names (one data track: MODE1, or MODE2 as The
    Nightmare Levels' disc is)."""
    if text is None:
        text = open(path, encoding="latin-1").read()
    m = re.search(r'^\s*FILE\s+"([^"]+)"', text, re.M | re.I)
    if not m or not re.search(r"TRACK\s+01\s+MODE[12]/(2352|2048)", text, re.I):
        raise ValueError("not a cue sheet of one data track")
    return os.path.join(os.path.dirname(path), m.group(1))


class Image:
    """The 2048-byte user data of one disc image, read from any of the
    accepted formats. Reads that go forward are cheap in all of them; a .zip
    starts to decompress again for a read that goes back."""

    def __init__(self, path):
        self.path, self.label = path, os.path.basename(path)
        self.zip = None
        if path.lower().endswith(".zip"):
            self.zip = zipfile.ZipFile(path)
            bins = [i for i in self.zip.infolist() if i.filename.lower().endswith((".bin", ".iso"))]
            if len(bins) != 1:
                raise ValueError("not one .bin or .iso in the archive")
            self.f = self.zip.open(bins[0])
            self.length = bins[0].file_size
        else:
            src = cue_bin(path) if path.lower().endswith(".cue") else path
            self.f = open(src, "rb")
            self.length = os.path.getsize(src)
        head = self.f.read(16)
        self.raw = head[:len(SYNC)] == SYNC and self.length % RAW_SECTOR == 0
        # where a raw sector's 2048 bytes of user data start: after the sync
        # (12 bytes) and the header (4), and in MODE2 (form 1) after the
        # subheader (8) too
        self.head = 24 if self.raw and head[15] == 2 else 16
        self.f.seek(0)
        self.tail = None

    def chunks(self, off, n):
        """The user data bytes off .. off + n, in chunks."""
        if not self.raw:
            self.f.seek(off)
            while n:
                b = self.f.read(min(CHUNK, n))
                if not b:
                    raise EOFError
                n -= len(b)
                yield b
            return
        sec, within = divmod(off, SECTOR)
        per = CHUNK // SECTOR
        while n:
            if self.tail and self.tail[0] == sec:
                # the last sector read before: going back to it would make
                # a .zip decompress again from its start
                data = self.tail[1]
            else:
                count = min(per, (within + n + SECTOR - 1) // SECTOR)
                self.f.seek(sec * RAW_SECTOR)
                buf = self.f.read(RAW_SECTOR * count)
                if len(buf) < RAW_SECTOR:
                    raise EOFError
                buf = buf[:len(buf) - len(buf) % RAW_SECTOR]
                data = b"".join(buf[i + self.head:i + self.head + SECTOR]
                                for i in range(0, len(buf), RAW_SECTOR))
                self.tail = (sec + len(data) // SECTOR - 1, data[-SECTOR:])
            sec += len(data) // SECTOR
            piece = data[within:within + n]
            within = 0
            n -= len(piece)
            yield piece

    def read(self, off, n):
        return b"".join(self.chunks(off, n))

    def volume(self):
        """(volume label, volume size in blocks) of its ISO 9660 file system."""
        pvd = self.read(16 * SECTOR, SECTOR)
        if pvd[1:6] != b"CD001" or pvd[0] != 1:
            return None
        return pvd[40:72].decode("ascii", "replace").rstrip(), struct.unpack_from("<I", pvd, 80)[0]

    def sources(self):
        """The files the image is made of (the .cue and its .bin, or one file)."""
        if self.path.lower().endswith(".cue"):
            return [self.path, cue_bin(self.path)]
        return [self.path]


def read_ranges(images, ranges):
    for ident, off, n in ranges:
        yield from images[ident].chunks(off, n)


# --- finding the discs ------------------------------------------------------

def candidates(args):
    """The files to look at: the arguments, or the files in $BLOOD2SRC_ISOS
    or isos/ (and the directories given)."""
    if args:
        out = []
        for a in args:
            out += candidates_in(a) if os.path.isdir(a) else [a]
        return out
    return candidates_in(os.environ.get(f"{ENV}_ISOS") or os.path.join(REPO, "isos"))


def candidates_in(d):
    if not os.path.isdir(d):
        return []
    order = {e: i for i, e in enumerate(EXTS)}
    names = [n for n in os.listdir(d) if os.path.splitext(n)[1].lower() in order]
    names.sort(key=lambda n: (order[os.path.splitext(n)[1].lower()], n))
    return [os.path.join(d, n) for n in names]


def sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for b in iter(lambda: f.read(CHUNK), b""):
            h.update(b)
    return h.hexdigest()


def known_sums():
    """{SHA-256: name} of the known-good dumps (isos/SHA256SUMS)."""
    sums = {}
    if os.path.isfile(SUMS):
        for line in open(SUMS, encoding="utf-8"):
            m = re.match(r"([0-9a-f]{64}) [ *](.+)$", line.strip())
            if m:
                sums[m.group(1)] = m.group(2)
    return sums


def check_image(img, sums, say):
    """None if every file the image is made of is a known-good dump, or
    else the reason."""
    for p in img.sources():
        h = sha256_file(p)
        if h not in sums:
            return f"{os.path.basename(p)} (SHA-256 {h}) is not in isos/SHA256SUMS"
        say(f"      {os.path.basename(p)}: SHA-256 OK ({sums[h]})")
    return None


def identify(lst_discs, paths, quiet=False, check=False):
    """({id: image} of the discs among `paths`, the first found for each;
    {id: reason} of the discs found that are not known-good dumps).
    `lst_discs` is {id: (label, blocks, name)}."""
    say = (lambda s: None) if quiet else print
    found, bad, seen = {}, {}, set()
    sums = known_sums() if check else None
    for p in paths:
        if all(i in found for i in DISCS):
            break
        try:
            real = os.path.realpath(cue_bin(p) if p.lower().endswith(".cue") else p)
        except (OSError, ValueError):
            real = p
        if real in seen:
            continue
        seen.add(real)
        try:
            img = Image(p)
            vol = img.volume()
        except (OSError, ValueError, EOFError, KeyError, zipfile.BadZipFile) as e:
            say(f"   {os.path.basename(p)}: not read ({e})")
            continue
        for i in DISCS:
            label, blocks, name = lst_discs[i]
            if i not in found and vol == (label, blocks):
                say(f"   {os.path.basename(p)}: {name}")
                why = check_image(img, sums, say) if check else None
                if why:
                    bad[i] = why
                    say(f"      {why}")
                    break
                bad.pop(i, None)
                found[i] = img
                break
        else:
            say(f"   {os.path.basename(p)}: not a disc of this release")
    return found, bad


def missing_message(lst_discs, found, bad):
    lines = ["error: the retail game's disc images are missing or are not the known-good dumps."]
    for i in DISCS:
        label, blocks, name = lst_discs[i]
        if i in found:
            continue
        if i in bad:
            lines.append(f"  {name}: {bad[i]}")
        else:
            lines.append(f"  {name} (volume label \"{label}\", {blocks} blocks): not found")
    lines += [
        "Put the redump dumps of both discs in isos/ at the root of the repository",
        f"(a hard link is good: ln <file> isos/), or set {ENV}_ISOS=<directory>. Each",
        "one can be the redump .zip, its .bin with its .cue, or a .iso of it; isos/SHA256SUMS",
        f"lists the known-good files. {ENV}_IMAGE_CHECK=0 accepts another image whose",
        "files are correct. See docs/BUILDING.md, \"What you need\".",
    ]
    return "\n".join(lines)


def list_discs(lst):
    return {i: (d.label, d.blocks, d.name) for i, d in lst.discs.items()}


# --- install and verify -----------------------------------------------------

def correct(path, f):
    return os.path.isfile(path) and os.path.getsize(path) == f.size and \
        sha256_file(path) == f.sha


def install(outdir, args):
    lst = List()
    check = os.environ.get(f"{ENV}_IMAGE_CHECK", "1") != "0"
    found, bad = identify(list_discs(lst), candidates(args), check=check)
    if any(i not in found for i in DISCS):
        print(missing_message(list_discs(lst), found, bad), file=sys.stderr)
        return 3
    os.makedirs(outdir, exist_ok=True)
    stamp = os.path.join(outdir, ".retail-files")
    if os.path.exists(stamp):
        os.unlink(stamp)                   # not whole until the end
    written = kept = 0
    # in the order of their data: one pass forward through each image
    order = {i: n for n, i in enumerate(DISCS)}
    files = sorted(lst.files, key=lambda f: [(order[i], o) for i, o, _n in f.ranges])
    origin = {}
    for f in files:
        origin[f.path] = lst.discs[f.ranges[0][0]].name
        dest = os.path.join(outdir, f.path)
        if correct(dest, f):
            kept += 1
            continue
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        part = dest + ".part"
        h, size = hashlib.sha256(), 0
        try:
            with open(part, "wb") as out:
                for b in read_ranges(found, f.ranges):
                    h.update(b)
                    size += len(b)
                    out.write(b)
        except (EOFError, ValueError, zipfile.BadZipFile) as e:
            os.unlink(part)
            print(f"error: {f.path}: cannot read it from {origin[f.path]} ({e or 'it ends too soon'}): "
                  f"the image is not a whole, correct copy", file=sys.stderr)
            return 1
        if size != f.size or h.hexdigest() != f.sha:
            os.unlink(part)
            print(f"error: {f.path} from {origin[f.path]} is not the retail file "
                  f"(SHA-256 {h.hexdigest()}, the list has {f.sha}): the image is not "
                  f"a correct copy", file=sys.stderr)
            return 1
        os.replace(part, dest)
        written += 1
    with open(os.path.join(outdir, "MANIFEST.txt"), "w") as m:
        m.write(f"# {RELEASE}: where each file came from (build/discs.py)\n")
        for p in sorted(origin, key=str.lower):
            m.write(f"{p}\t{origin[p]}\n")
    with open(LIST, "rb") as src, open(stamp, "wb") as out:
        out.write(src.read())
    print(f"   {written} files written, {kept} already correct -> {outdir}")
    return 0


def verify(outdir):
    lst = List()
    bad = []
    want = {f.path for f in lst.files} | {"MANIFEST.txt", ".retail-files"}
    for f in lst.files:
        p = os.path.join(outdir, f.path)
        if not os.path.isfile(p):
            bad.append(f"missing  {f.path}")
        elif os.path.getsize(p) != f.size or sha256_file(p) != f.sha:
            bad.append(f"changed  {f.path}")
    for top, _dirs, names in os.walk(outdir):
        for n in names:
            rel = os.path.relpath(os.path.join(top, n), outdir).replace(os.sep, "/")
            if rel not in want:
                bad.append(f"extra    {rel}")
    for line in bad:
        print(f"   {line}")
    if bad:
        return 1
    print(f"   all {len(lst.files)} files match build/retail-files.txt")
    return 0


# --- build/retail-ranges.txt ------------------------------------------------

RANGES_HEAD = """\
## What the build changes in the retail game's files that it copies: the
## retail game DLLs inside the .rez archives, which it writes zeros over
## (ext/tools/retailextract.py resources). This list holds no game data:
## only names, offsets, sizes and SHA-256 values. build/discs.py writes it
## from the installed retail game (`make retail-ranges`), and every build
## with the retail game checks it. The install scripts of a public archive
## use it in place of the retail game.
##
## ZERO <release> <archive> <offset> <size> <entry>
##   A retail game DLL in an archive: the build writes zeros over its data
##   in the game directory's copy. The offset is in the archive.
## ZSUM <release> <archive> <size> <SHA-256>
##   The game directory's copy of that archive, with those zeros.
## The fields are separated by one TAB.
"""


def ranges_text(retaildir):
    sys.path.insert(0, os.path.join(REPO, "ext", "tools"))
    import retailextract as rx  # noqa: E402  (ext/tools: rez_pe_entries; REZ, build/retail.py)
    lines = [RANGES_HEAD.rstrip("\n")]
    for name in rx.REZ:
        path = os.path.join(retaildir, name)
        hits = rx.rez_pe_entries(path)
        if not hits:
            continue
        data = bytearray(open(path, "rb").read())
        for ename, pos, sz in sorted(hits, key=lambda h: h[1]):
            lines.append(f"ZERO\t{RELEASE}\t{name}\t{pos}\t{sz}\t{ename}")
            data[pos:pos + sz] = bytes(sz)
        lines.append(f"ZSUM\t{RELEASE}\t{name}\t{len(data)}\t{hashlib.sha256(data).hexdigest()}")
    return "\n".join(lines) + "\n"


def ranges(mode, retaildir):
    text = ranges_text(retaildir)
    if mode == "write":
        with open(RANGES, "w", encoding="utf-8") as f:
            f.write(text)
        print(f"   wrote {os.path.relpath(RANGES, REPO)}")
        return 0
    old = open(RANGES, encoding="utf-8").read() if os.path.exists(RANGES) else ""
    if old != text:
        print("error: build/retail-ranges.txt is not what the retail game gives: "
              "run make retail-ranges", file=sys.stderr)
        return 1
    print("   build/retail-ranges.txt matches the retail game")
    return 0


# --- scan: the list, written again from the discs -----------------------------

class Iso:
    """The ISO 9660 file system of an image: {path: (extent, size)}."""
    def __init__(self, img):
        self.img, self.files = img, {}
        pvd = img.read(16 * SECTOR, SECTOR)
        root = pvd[156:190]
        self._walk(*struct.unpack_from("<I4xI", root, 2), "")

    def _walk(self, extent, size, prefix):
        data = self.img.read(extent * SECTOR, size)
        p = 0
        while p < len(data):
            n = data[p]
            if n == 0:                      # the rest of the sector is empty
                p = (p // SECTOR + 1) * SECTOR
                continue
            ext, sz = struct.unpack_from("<I4xI", data, p + 2)
            flags, nl = data[p + 25], data[p + 32]
            name = data[p + 33:p + 33 + nl]
            p += n
            if name in (b"\0", b"\1"):
                continue
            name = name.decode("latin-1").split(";")[0]
            if flags & 2:
                self._walk(ext, sz, prefix + name + "/")
            else:
                self.files[prefix + name] = (ext, sz)


# Each disc: (its id, its redump name, its volume label, the folders its
# setup copies into the install directory, subfolders and all, and the
# folders a "Custom" install copies into a folder of the same name: the
# movies)
SETUPS = [
    ("b2", "Blood II - The Chosen (Europe)", "BLOOD2", ["GAME", "DATA"], ["MOVIES"]),
    ("nm", "Blood II - The Chosen - The Nightmare Levels (Europe)", "B2NIGHTMARES", ["GAME", "DATA"],
     []),
]

HEAD = """\
## The retail game the build takes its data from: Blood II: The Chosen
## (Europe), as its setup installs it ("Normal Install", and the movies of a
## "Custom" install in MOVIES/), with its expansion
## The Nightmare Levels (Europe) installed over it. This list holds no game
## data. It tells build/discs.py (`make retail`) which bytes of which disc
## image make each file, and what each file must be (its size and SHA-256).
## `build/discs.py scan` writes it again from the discs.
##
## D <id> <volume label> <volume blocks> <image size> <image SHA-256> <redump name>
##   One disc image. A disc image is recognised by its volume label and its
##   volume size (blocks of 2048 bytes). The size and SHA-256 are those of
##   the volume: the first <volume blocks> sectors of 2048 bytes of the image
##   (of the .iso made from the redump .bin, without the padding after it).
## F <path> <size> <SHA-256>
##   One installed file: its path in the install directory, its size and
##   SHA-256.
## W copy <id>:<offset>:<length>
##   How to read the file before it: that byte range of the image (of a
##   disc image's 2048-byte-sector form) is the file.
## The fields are separated by one TAB.
"""


def scan(args):
    """Write build/retail-files.txt again from the two disc images."""
    want = {i: (label, None, name) for i, name, label, _f, _k in SETUPS}
    found = {}
    for p in candidates(args):
        try:
            img = Image(p)
            vol = img.volume()
        except (OSError, ValueError, EOFError, KeyError, zipfile.BadZipFile):
            continue
        for i, name, label, _f, _k in SETUPS:
            if i not in found and vol and vol[0] == label:
                print(f"   {os.path.basename(p)}: {name}")
                found[i] = (img, vol[1])
    if any(i not in found for i in DISCS):
        print(missing_message({i: (want[i][0], 0, want[i][2]) for i in DISCS}, found, {}),
              file=sys.stderr)
        return 3
    # the install, as the two setups make it: a later disc's file replaces
    # the file of the same name (Windows names: case does not matter), which
    # keeps the name it had
    files = {}                              # lower-case path -> [path, id, extent, size]
    for i, _name, _label, folders, kept in SETUPS:
        img, _blocks = found[i]
        iso = Iso(img)
        for path, (ext, size) in sorted(iso.files.items()):
            top, _, rest = path.partition("/")
            if top.upper() in kept and rest:
                rest = path                 # (into a folder of the same name)
            elif top.upper() not in folders or not rest:
                continue
            key = rest.lower()
            if key in files:
                files[key][1:] = [i, ext, size]
            else:
                files[key] = [rest, i, ext, size]
    lines = [HEAD]
    for i, name, label, _f, _k in SETUPS:
        img, blocks = found[i]
        h = hashlib.sha256()
        for b in img.chunks(0, blocks * SECTOR):
            h.update(b)
        lines.append(f"D\t{i}\t{label}\t{blocks}\t{blocks * SECTOR}\t{h.hexdigest()}\t{name}\n")
    for path, i, ext, size in sorted(files.values(), key=lambda v: v[0].lower()):
        h = hashlib.sha256()
        for b in found[i][0].chunks(ext * SECTOR, size):
            h.update(b)
        lines.append(f"F\t{path}\t{size}\t{h.hexdigest()}\n")
        lines.append(f"W\tcopy\t{i}:{ext * SECTOR}:{size}\n")
    with open(LIST + ".part", "w", encoding="utf-8") as out:
        out.writelines(lines)
    os.replace(LIST + ".part", LIST)
    print(f"   {len(files)} files -> {os.path.relpath(LIST, REPO)}")
    return 0


def find(args):
    lst = List()
    found, _bad = identify(list_discs(lst), candidates(args))
    return 0 if all(i in found for i in DISCS) else 3


def main(argv):
    if len(argv) < 2 or argv[1] not in ("install", "verify", "find", "scan", "ranges"):
        sys.exit(__doc__)
    cmd = argv[1]
    if cmd == "ranges":
        if len(argv) != 4 or argv[2] not in ("write", "check"):
            sys.exit(__doc__)
        return ranges(argv[2], argv[3])
    if cmd == "install":
        if len(argv) < 3:
            sys.exit(__doc__)
        return install(argv[2], argv[3:])
    if cmd == "verify":
        if len(argv) != 3:
            sys.exit(__doc__)
        return verify(argv[2])
    if cmd == "find":
        return find(argv[2:])
    return scan(argv[2:])


if __name__ == "__main__":
    sys.exit(main(sys.argv))
