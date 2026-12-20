# Building

This file tells what the build needs and what `make retail` does.

## What you need

* **Linux with Docker.** Each step runs in a container (`docker/Dockerfile`).
  The host needs nothing else.
* **The submodules**: `git submodule update --init`.
  * `ext/toolchains/`, the compilers (`progress/COMPILERS.md` tells which).
  * `ext/tools/`, the reconstruction tools.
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

## `make retail`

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

### What the setups install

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

## `make`

`make` builds the game from `src/` (`build/all.sh`, `build/build.mk`):
both games' `CShell.dll`, `Object.lto`, `CRes.dll` and `SRes.dll`, into
`src/Blood2/` (Blood II) and `src/Blood2Nm/` (The Nightmare Levels), and
both dedicated servers, into `src/Blood2/Blood2Serv/Release/` and
`ReleaseAddOn/`. It does not need the retail game.

The compilers run under Wine in the container. They are Visual C++ 5.0
with Visual Studio 97 SP3 and its MFC (`msvc-5.00-7303`), the DirectX 6.0
SDK (`dxsdk-6.0`) and the resource compiler of `msvc-6.00-9782`
(`progress/COMPILERS.md`). `make check-toolchain` tells you if one is
missing.

The build compiles a copy of `src/` in `out/release-tree/`, without the
`BLOOD2SRC_MODERN` and `BLOOD2SRC_DEBUG` blocks, and copies the outputs
back. `make debug`, `make modern` and `make modern-debug` build in
`out/build-<variant>/` and never change `src/`.

## The scoreboard

`make reference` copies the scored binaries into `out/reference/`
(`build/reference.sh`): the engine, the launcher, the dedicated servers
and the autorun menu from the game directory, and the two sets of game
DLLs out of `BLOOD2P2.REZ` (Blood II) and `BLOOD2NM.REZ` (The Nightmare
Levels).

`make progress` scores our build against them (`progress/README.md`). It
copies them into `out/reference/` the first time.
