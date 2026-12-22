# Building

This file tells what the build needs, what `make` does, and how to play
what it builds.

## What you need

* **Linux with Docker.** Each step runs in a container (`docker/Dockerfile`).
  The host needs nothing else.
* **The submodules**: `git submodule update --init`.
  * `ext/toolchains/`, the compilers (`progress/COMPILERS.md` tells which;
    `make check-toolchain` tells you if one is missing).
  * `ext/tools/`, the build's helpers, the reconstruction tools and their
    guides.
  * `ext/openmiles/` (OpenMiles) and `ext/ffmpeg/` (FFmpeg), for the
    modern build only: its open middleware (`build/ext.sh`; `make
    check-ext` tells you if one is missing).
* **Your own images of the two discs.** This repository does not supply
  them. Put them in `isos/` at the root of the checkout, or set
  `BLOOD2SRC_ISOS=<directory>` (make mounts that directory read-only in
  the container). The directory must hold the files, not symbolic links to
  files outside it: the container cannot follow those. A hard link is
  good and uses no more disk: `ln <image> isos/`.

  The images must be redump dumps: one *Blood II* disc and one *Nightmare
  Levels* disc, of the European or the USA release:

  | Disc | Kind | redump ID |
  |---|---|---|
  | `Blood II - The Chosen (Europe)` | *Blood II* | 1883 |
  | `Blood II - The Chosen (USA) (Rev 1)` | *Blood II* | 31980 |
  | `Blood II - The Chosen (USA)` | *Blood II* | 12130 |
  | `Blood II - The Chosen - The Nightmare Levels (Europe)` | *The Nightmare Levels* | 34704 |
  | `Blood II - The Chosen - The Nightmare Levels (USA)` | *The Nightmare Levels* | 20189 |

  The two discs can be of different releases. If `isos/` has more than
  one disc of a kind, `make retail` uses the first of the table.
  [`INSTALL.md`](INSTALL.md) ("What you need") gives the hashes of each
  disc.

  Each one can be:

  * the redump `.zip` (it is read in place; nothing is unpacked to the
    disk);
  * its `.bin` (2352-byte sectors: MODE1 for the European *Blood II*
    disc, MODE2 for the other discs), with or without its `.cue`;
  * a `.iso` made from the `.bin` (2048-byte sectors).

  `isos/SHA256SUMS` gives the SHA-256 of each of these files. `make retail`
  hashes each image that it uses and stops if the image is not in that
  list. `BLOOD2SRC_IMAGE_CHECK=0` accepts a different image; then the
  install is correct only if each installed file is correct, which is
  always checked. To check your files yourself:

  ```sh
  cd isos && sha256sum -c --ignore-missing SHA256SUMS
  ```

* **About 4.5 GB of disk**: 3.1 GB for the docker image (with Zig, for
  the modern build), 0.9 GB for the two `.zip` files in `isos/` (none if
  they are hard links), 0.6 GB for the installed game in `out/retail/`
  (with the three movies), the Wine prefix, and 0.25 GB for the modern
  build's open middleware (`out/ext/`).

## What `make` does

`make` runs `make retail` first, then `build/all.sh` in the container.

### The retail game: `make retail`

`make retail` installs the retail game into `out/retail/blood2-nm-eu/`. It
does this one time; later runs only check the files.

The directory is the game directory: *Blood II* as its setup installs it
("Normal Install"), with *The Nightmare Levels* installed over it.

`build/discs.py` does the install. It does not run the setups. It reads
the bytes of each file from the disc images, as `build/retail-files.txt`
gives them, and checks the size and SHA-256 of each file.
`build/retail-files.txt` holds no game data. `make retail-list`
(`build/discs.py scan`) writes it again from the discs: it reads the ISO
9660 file system of each disc.

Both setups are InstallShield 5 scripts that copy whole folders of the
disc into the install directory.

| Disc | Setup type | Files |
|---|---|---|
| *Blood II* | "Normal Install" | the `GAME` folder (with `MUSIC` and `PLAYERS`) and the `DATA` folder (`BLOOD2.REZ`) |
| *The Nightmare Levels* | -- | its `GAME` and `DATA` folders, into Blood II's directory. Its files replace those of Blood II with the same name (`BLOOD2.EXE`, `CLIENT.EXE`, `BLOOD2.REZ`, ...) |

The intro movies (`MOVIES` on the Blood II disc) are installed only by a
"Custom" install, and are not in `out/retail/`. The setups also write the
registry (`WorkingDirectory` and `Nightmares` under
`HKLM\Software\Monolith Productions\Blood2\1.0`); `make retail` does not.

The install has 272 files, 627 MB.

#### The USA discs

The USA discs give the same game, 2.1 with *The Nightmare Levels*. You
do not need a patch. `make retail` installs them into the same directory,
`out/retail/blood2-nm-eu/` (the name of the release that the build
expects). The legacy build then gives the same binaries: `make progress`
compares them with the same retail binaries, which come from the disc of
*The Nightmare Levels*.

These are the differences:

- The two discs of *The Nightmare Levels* have the same files.
- The USA *Blood II* discs do not have SafeDisc. Thus they have no
  `BLOOD2.ICD` (the program of the protected launcher of the European
  disc). An install from a USA *Blood II* disc has 271 files.
  `BLOOD2.EXE` of *The Nightmare Levels* replaces the launcher in each
  install.
- The first USA *Blood II* disc (12130) has a different `SOUND.REZ`: it
  has the same resources, but the times in its directory are different
  (the archive was made one day before). It also has a different
  `BLOOD2.HLP` and no `BLOOD2.GID`. Its install has 270 files. The game
  directory takes `SOUND.REZ`, thus its `SOUND.REZ` is the file of that
  disc. No binary is different.
- "Rev 1" (31980) gives the same files as the European disc, but
  `BLOOD2.ICD`.

`build/retail-files.txt` gives each content of a file (`A` lines) and
where each disc has it. `build/discs.py install` tells you the files that
are not those of the European discs. `out/retail/blood2-nm-eu/.retail-discs`
gives the discs of the install. To use other discs, remove the directory
and do `make retail` again. The next build replaces each file in the
game directories that is different on the new discs.

### The game: `build/all.sh`

`build/all.sh` makes the game directory `out/blood2-legacy-release/`. The
header of the script gives each step.

| Step | What it does |
|---|---|
| 1. resources | the game's data from the retail game: the `.rez` archives, with each binary in them set to zeros, the music, the multiplayer characters and the settings files. No binary |
| 2. third-party runtime | Smacker, Miles and the Interactive Music Architecture runtime, from the retail game: licensed middleware with no source. (The modern build takes only the Interactive Music Architecture runtime from it; see "Variant builds" below) |
| 3. compile | each binary that has source, by `build/build.mk` (`build/compile.sh`): both games' `CShell.dll`, `Object.lto`, `CRes.dll` and `SRes.dll`, both dedicated servers, the launcher `BLOOD2.EXE`, `DE_MSG.DLL`, `AUTORUN.EXE`, and the engine (`CLIENT.EXE`, `SERVER.DLL`, `D3D.REN`, `SOFT.REN`, `SOFTSND.DLL`, `IMA.DLL`, `LAUNCH.DLL`) |
| 4. assemble | the game DLLs of Blood II into `BLOOD2L.REZ`, and those of The Nightmare Levels into `BLOOD2NM2.REZ`: the last archive of the rez stack of each game, which the retail game does not ship. The other binaries go into the game directory |
| 5. audit | each PE file in the game directory, with its origin (`MANIFEST.txt`). The build fails if a file is not accounted for, or if a retail archive still holds a binary |
| 6. package | `out/blood2-legacy-release-private.tar.gz`, the game directory as one file, and `-public.tar.gz`, the same without the files of the retail game, with install scripts that copy them from the disc images of the player (`build/package.sh`, `build/mkinstall.py`; [`INSTALL.md`](INSTALL.md)) |

The compilers run under Wine in the container: Visual C++ 5.0 with
Visual Studio 97 SP3 and its MFC (`msvc-5.00-7303`), Intel C/C++ 3.0 for
`D3D.REN` and `SOFT.REN` (`icl-3.0`), the DirectX 6.0 SDK (`dxsdk-6.0`)
and the resource compiler of `msvc-6.00-9782` (`progress/COMPILERS.md`).
The art of the launcher is the art of the retail `BLOOD2.EXE`. It is
committed in `assets/art/launcher/` (`assets/README.md`), and the build
copies it into `src/Blood2/Launcher/res/`. Each build with the retail
game first compares `assets/art/` with the retail `BLOOD2.EXE`
(`build/art.py`).

The build compiles a copy of `src/` in `out/release-tree/`, without the
`BLOOD2SRC_MODERN` and `BLOOD2SRC_DEBUG` blocks
(`ext/tools/releasesrc.py`), and copies the outputs back. `make compile`
only compiles and links (`TARGETS=<projects>`: some of them).

## Other targets

```sh
make test         # both games on their first level, and both dedicated
                  #   servers hosting a level, under Xvfb (build/test.sh);
                  #   GAME=<dir>: another game directory
make test-renderers   # the modern build's renderers, d3d9.ren and d3d6.ren:
                  #   the menu and four levels at three screen sizes, the
                  #   screenshots and their differences in out/play/renderers/
                  #   (build/test-renderers.sh); RENDERER_GAME=<dir>
make compile      # only compile and link
make retail       # install the retail game from your disc images (once), and check it
make retail-list  # build/retail-files.txt again, from the disc images
make retail-ranges   # build/retail-ranges.txt again, from the retail game
make art          # assets/art/ again, from the retail BLOOD2.EXE
make art-check    # check that assets/art/ is the retail art
make reference    # the retail binaries and their function tables, in out/reference/
make progress     # score the build against the retail binaries, function by
                  #   function; fails if a function recorded as byte-identical
                  #   in progress/identical.txt no longer is
make progress-update   # record the score in progress/ (the table in
                  #   progress/README.md), and the hashes that make
                  #   progress-ci checks in progress/hashes/
make progress-ci  # the check without the retail game, against progress/hashes/
make ci           # what the CI does: make NODISCS=1, then make progress-ci
make check-toolchain   # check that ext/toolchains/ has the compilers
make check-ext    # check that ext/openmiles/ and ext/ffmpeg/ are there (modern build)
make shell        # a shell in the build container, at /repo
make image        # (re)build the docker image
make clean        # remove out/ and each build output in the source tree
make distclean    # clean, and remove the docker image
```

`make progress` scores what the last `make` built (it compiles nothing).
The first time, it copies the retail images that it compares against into
`out/reference/`. `progress/README.md` describes the scoring. After the
scoring, `make progress` also does these checks: the text in the data of
the images (`datacheck.py`), the float constants (`fpconst.py`), the
vtables and the calls (`vtabcheck.py`), and the data tables
(`datatabcheck.py`). The data-table check compares each initialised table
of ours (for example, an array of function pointers) with the retail
table, entry by entry. The byte comparison of the functions cannot see a
wrong entry in such a table. Each check fails on a difference that its
list in `progress/` (`data-known.txt`, `vtab-known.txt`,
`datatab-known.txt`) does not give with its reason.

`make test` runs four tests, one after the other (`build/test.sh`):
`build/playtest.sh` starts each game on its first level, and
`build/servertest.sh` starts each dedicated server, which hosts a level.
Each run writes its log and screenshots in `out/play/<name>/`.
`build/playtest.sh` also takes an input script
(`PLAYTEST_SCRIPT=build/playtest-newgame.txt`: a new game from the main
menu); its header gives the commands.

For the loop of reconstruction, one object at a time, `build/env.sh`
gives `run_cl`, `run_link`, `run_lib` and `run_rc` (the tools and the
environment of the build; `ext/tools/guides/`).

## Variant builds: debug and modern

`make` builds the legacy release game, the only build that `make
progress` scores. `make debug` (`BLOOD2SRC_DEBUG`: symbols and logging),
`make modern` (`BLOOD2SRC_MODERN`: the fixes and features of the modern
build) and `make modern-debug` (both) build the same source with those
defines into `out/blood2-legacy-debug/`, `out/blood2-modern-release/` and
`out/blood2-modern-debug/`. Each is `build/variant.sh <variant>`: the
source is copied into `out/build-<variant>/` and built there, and the
same `build/all.sh` then makes the game directory. The outputs of the
release build are never changed. The header of `build/variant.sh` gives
the flags.

To test a variant, give its game directory to the test: `make test
GAME=out/blood2-legacy-debug`. In a modern game directory, the test
starts each game through `Blood2.exe` or `Blood2NM.exe`, which start the
game directly (`build/playtest.sh`).

The modern build has its first changes ([`MODERN.md`](MODERN.md),
"Done"). Its game directory has three launcher programs in place of
`BLOOD2.EXE` and `AUTORUN.EXE`: `Blood2.exe` and `Blood2NM.exe` start
Blood II and The Nightmare Levels directly, and `Blood2Launcher.exe` is
the launcher (B-1).

The modern game directory has two Direct3D renderers (M-21):
`d3d9.ren`, the default, and `d3d6.ren`, which is `D3D.REN`. `d3d9.ren`
is the same source as `D3D.REN`, compiled again with `/D LITHTECH_D3D9`
and with `src/engine/d3d9/`: `build/mkd3d9.py` writes its compile rules
from the rules of the `D3DRen` project (`icl-3.0`), and
`d9_device.cpp` gets the DirectX 9 headers of
`ext/toolchains/dxsdk-9.0`. Only the modern builds make it. `make
test-renderers` compares the two renderers.

The modern builds have no RAD binary. `build/ext.sh` builds OpenMiles
(`ext/openmiles`, `-Dmss-version=5.0f`) and our Smacker player on FFmpeg
(`src/modern/smackw32/`, `ext/ffmpeg`) into `out/ext/` with Zig (in the
build image), the first time and when their inputs change. It also
builds `dslite.dll` (`src/modern/dslite/`, M-15), without which the music
is silent on Windows NT and later and under Wine. The build
installs them in place of Miles and Smacker, and it puts the three movies
in the folder `MOVIES` of the game directory (`build/movies.py`;
[`MODERN.md`](MODERN.md), M-13, M-14). `make modern` checks that the two
submodules are there (`make check-ext`). `JOBS=<n>` also limits the jobs
of the FFmpeg and OpenMiles builds.

[`MODERN.md`](MODERN.md) gives what is planned, and
[`RETAIL_BUGS.md`](RETAIL_BUGS.md) the retail bugs that the modern build
fixes.

## Playing your build

The game directory, `out/blood2-legacy-release/` (or a variant's), is a
complete game. Our launcher, `BLOOD2.EXE`, is the retail one rebuilt: it
asks for the disc of *The Nightmare Levels*, as retail does
(`docs/PLAN.md`, "Open questions"). To start the engine as the launcher
starts it, without the launcher, use this command in the game directory:

```sh
wine CLIENT.EXE -windowtitle "Blood2: The Chosen" -rez BLOOD2.REZ -rez SOUND.REZ \
  -rez custom -rez BLOOD2P.REZ -rez BLOOD2P2.REZ -rez BLOOD2L.REZ
```

For *The Nightmare Levels*, use the title `"Blood2: Nightmares"` and add
`-rez BLOOD2NM.REZ -rez BLOOD2NM2.REZ` at the end. `build/playtest.sh`
starts the game in this way; its header gives the details.

The game directory also has the run scripts: `linux-run-blood2.sh` and
`linux-run-nm.sh` start the games with Wine in this way, and
`linux-server-blood2.sh` and `linux-server-nm.sh` start the dedicated
servers (`build/game-scripts/`; `--help` gives the options).

Each build makes two archives of its game directory (step 6). `make
package` makes them again (`PACKAGE_GAME=<dir>` for a different game
directory; `BLOOD2SRC_ARCHIVES=public` for the public archive only). The
public archive has no data of the discs: its install scripts copy the data
from the disc images of the player. [`INSTALL.md`](INSTALL.md) tells how
to install and play an archive.

`build/mkinstall.py` needs `build/retail-ranges.txt` (`make
retail-ranges`): the entries that `--prepare` writes zeros over in each
archive.

## Without the retail game: the CI build

`make NODISCS=1` (also with `debug`, `modern` or `modern-debug`) builds
without the disc images. It needs no `out/retail/` and no
`out/reference/`. It compiles and links all the binaries, the same as a
build with the discs: the only retail art that they contain is the art
of the launcher, which is in `assets/art/` (`assets/README.md`). It
copies no game data, and no Smacker, Miles or Interactive Music
Architecture runtime: steps 1 and 2 only write the rows of these files
in `MANIFEST.txt` (`build/nodiscs.py`; for the movies of the modern
build, `build/movies.py`). The modern build also builds its open
middleware (`build/ext.sh`), which does not need the discs. Its game directory is
`out/<name>-nodiscs/`, with the file `NOT-PLAYABLE.txt`. You cannot play
this directory: `make test` refuses it. Its public archive,
`out/<name>-public.tar.gz`, is the same as the public archive of a build
with the discs, and you can install it from your discs. It has no
private archive.

`make progress-ci` checks a build against `progress/hashes/`, without the
retail binaries (`progress/README.md`, "The check without the retail
game"). `make ci` does the two steps of the CI for the legacy release
build: `make NODISCS=1`, then `make progress-ci`.

Two lists hold what a build without the retail game needs to know about
it, and no game data: `build/retail-files.txt` (each file of the retail
game, `make retail-list`) and `build/retail-ranges.txt` (the retail game
DLLs in the `.rez` archives that the build sets to zeros, and the SHA-256
of each archive after that; `make retail-ranges`). Each build with the
retail game checks `build/retail-ranges.txt` and `assets/art/` against
the retail game.

The CI (`.github/workflows/ci.yml`) runs on each push and pull request:

| Job | What it does |
|---|---|
| `blood2-legacy-release` | `make NODISCS=1 game`, then `make progress-ci` (the byte check) |
| `blood2-legacy-debug` | `make NODISCS=1 debug` |
| `blood2-modern-release` | `make NODISCS=1 modern` |
| `blood2-modern-debug` | `make NODISCS=1 modern-debug` |

The job `prepare` first builds the docker image into the layer cache.
Each build job uploads its public archive,
`out/<name>-public.tar.gz`, as an artifact (`build/package.sh`). The
submodules (`ext/tools`, `ext/toolchains`) are fetched over HTTPS at
depth 1, at the commits that this repository records: each of those
commits must be on GitHub before the CI can pass.

## Releases

- A push to `master` whose four builds pass updates the pre-release
  `nightly`: its tag moves to the commit, and its files are the modern
  build's two public archives, `blood2src-nightly-<commit>.tar.gz` and
  `blood2src-debug-nightly-<commit>.tar.gz`.
- A tag `v*` (for example `v0.1.0-alpha`) makes a GitHub release with the
  modern build's public archives, `blood2src-<tag>.tar.gz` and
  `blood2src-debug-<tag>.tar.gz`. A tag with a hyphen is a pre-release.

The text of a release is `.github/release_notes.md` (and, for the
nightly, `.github/nightly_notes.md` first). The legacy archives are only
artifacts of the CI runs.
