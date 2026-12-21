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
* **Your own images of the two discs.** This repository does not supply
  them. Put them in `isos/` at the root of the checkout, or set
  `BLOOD2SRC_ISOS=<directory>` (make mounts that directory read-only in
  the container). The directory must hold the files, not symbolic links to
  files outside it: the container cannot follow those. A hard link is
  good and uses no more disk: `ln <image> isos/`.

  The images must be the redump dumps:

  * `Blood II - The Chosen (Europe)`
  * `Blood II - The Chosen - The Nightmare Levels (Europe)`

  Each one can be:

  * the redump `.zip` (it is read in place; nothing is unpacked to the
    disk);
  * its `.bin` (2352-byte sectors: MODE1 for Blood II, MODE2 for The
    Nightmare Levels), with or without its `.cue`;
  * a `.iso` made from the `.bin` (2048-byte sectors).

  `isos/SHA256SUMS` gives the SHA-256 of each of these files. `make retail`
  hashes each image that it uses and stops if the image is not in that
  list. `BLOOD2SRC_IMAGE_CHECK=0` accepts a different image; then the
  install is correct only if each installed file is correct, which is
  always checked. To check your files yourself:

  ```sh
  cd isos && sha256sum -c --ignore-missing SHA256SUMS
  ```

* **About 4 GB of disk**: 2.6 GB for the docker image, 0.9 GB for the two
  `.zip` files in `isos/` (none if they are hard links), 0.6 GB for the
  installed game in `out/retail/`, and the Wine prefix.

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

### The game: `build/all.sh`

`build/all.sh` makes the game directory `out/blood2-legacy-release/`. The
header of the script gives each step.

| Step | What it does |
|---|---|
| 1. resources | the game's data from the retail game: the `.rez` archives, with each binary in them set to zeros, the music, the multiplayer characters and the settings files. No binary |
| 2. third-party runtime | Smacker, Miles and the Interactive Music Architecture runtime, from the retail game: licensed middleware with no source |
| 3. compile | each binary that has source, by `build/build.mk` (`build/compile.sh`): both games' `CShell.dll`, `Object.lto`, `CRes.dll` and `SRes.dll`, both dedicated servers, the launcher `BLOOD2.EXE`, `DE_MSG.DLL`, `AUTORUN.EXE`, and the engine (`CLIENT.EXE`, `SERVER.DLL`, `D3D.REN`, `SOFT.REN`, `SOFTSND.DLL`, `IMA.DLL`, `LAUNCH.DLL`) |
| 4. assemble | the game DLLs of Blood II into `BLOOD2L.REZ`, and those of The Nightmare Levels into `BLOOD2NM2.REZ`: the last archive of the rez stack of each game, which the retail game does not ship. The other binaries go into the game directory |
| 5. audit | each PE file in the game directory, with its origin (`MANIFEST.txt`). The build fails if a file is not accounted for, or if a retail archive still holds a binary |
| 6. package | `out/blood2-legacy-release-private.tar.gz`, the game directory as one file, and `-public.tar.gz`, the same without the files of the retail game, with install scripts that copy them from the disc images of the player (`build/package.sh`, `build/mkinstall.py`; [`INSTALL.md`](INSTALL.md)) |

The compilers run under Wine in the container: Visual C++ 5.0 with
Visual Studio 97 SP3 and its MFC (`msvc-5.00-7303`), Intel C/C++ 3.0 for
`D3D.REN` and `SOFT.REN` (`icl-3.0`), the DirectX 6.0 SDK (`dxsdk-6.0`)
and the resource compiler of `msvc-6.00-9782` (`progress/COMPILERS.md`).
The art of the launcher comes from the retail `BLOOD2.EXE` in
`out/reference/` at build time (`ext/tools/rsrc2rc.py`), and is not in
git.

The build compiles a copy of `src/` in `out/release-tree/`, without the
`BLOOD2SRC_MODERN` and `BLOOD2SRC_DEBUG` blocks
(`ext/tools/releasesrc.py`), and copies the outputs back. `make compile`
only compiles and links (`TARGETS=<projects>`: some of them).

## Other targets

```sh
make test         # both games on their first level, and both dedicated
                  #   servers hosting a level, under Xvfb (build/test.sh);
                  #   GAME=<dir>: another game directory
make compile      # only compile and link
make retail       # install the retail game from your disc images (once), and check it
make retail-list  # build/retail-files.txt again, from the disc images
make reference    # the retail binaries and their function tables, in out/reference/
make progress     # score the build against the retail binaries, function by
                  #   function; fails if a function recorded as byte-identical
                  #   in progress/identical.txt no longer is
make progress-update   # record the score in progress/ (the table in
                  #   progress/README.md), and the hashes that make
                  #   progress-ci checks in progress/hashes/
make progress-ci  # the check without the retail game, against progress/hashes/
make check-toolchain   # check that ext/toolchains/ has the compilers
make shell        # a shell in the build container, at /repo
make image        # (re)build the docker image
make clean        # remove out/ and each build output in the source tree
make distclean    # clean, and remove the docker image
```

`make progress` scores what the last `make` built (it compiles nothing).
The first time, it copies the retail images that it compares against into
`out/reference/`. `progress/README.md` describes the scoring.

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
defines into `out/blood2-debug/`, `out/blood2-modern/` and
`out/blood2-modern-debug/`. Each is `build/variant.sh <variant>`: the
source is copied into `out/build-<variant>/` and built there, and the
same `build/all.sh` then makes the game directory. The outputs of the
release build are never changed. The header of `build/variant.sh` gives
the flags.

To test a variant, give its game directory to the test: `make test
GAME=out/blood2-debug`.

There is no modern build yet: no code is in `BLOOD2SRC_MODERN` blocks, so
`make modern` builds the legacy game with other flags.
[`MODERN.md`](MODERN.md) gives what is planned, and
[`RETAIL_BUGS.md`](RETAIL_BUGS.md) the retail bugs that the modern build
is to fix.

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

This does not exist yet. The build needs the retail game: `make`
installs it first, and the launcher's art comes from the retail
`BLOOD2.EXE`. There is no `NODISCS=1`, no `make ci` and no CI workflow.
They are planned for the release package (`docs/PLAN.md`, package 10),
as in the other projects: the retail art committed in `assets/art/`, a
build without the retail game into `out/<name>-nodiscs/`, and a CI that
builds the four variants and runs `make progress-ci`.

What exists now: `make progress-ci` checks a build against the hashes
that `make progress-update` records in `progress/hashes/`, without the
retail binaries (`progress/README.md`, "The check without the retail
game"). It needs a build that was made with the retail game.
