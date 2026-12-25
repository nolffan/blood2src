# Installing and playing

This guide is for players. It tells you how to go from the archive of a
build to a game that runs. To build the game from source, see
[`BUILDING.md`](BUILDING.md).

## What to download

There is no release yet. Each build makes two archives of its game
directory (`build/package.sh`; `make package` makes them again):

| Archive | What it is |
|---|---|
| `out/blood2-legacy-release-public.tar.gz` | **This is the one to give to other people.** *Blood II: The Chosen* 2.1 and *The Nightmare Levels*, built from source, without the data of the discs. It has an installer for each platform. |
| `out/blood2-legacy-release-private.tar.gz` | The full game directory, with the data of your discs. Use it only on your own machines. |

The variants (`make debug`, `make modern`, `make modern-debug`) make the
same two archives, with their names (for example
`out/blood2-modern-release-public.tar.gz`).

The legacy build is the game as it was in 1999, with its bugs. The modern
build is to fix the bugs and add new features
([`MODERN.md`](MODERN.md)).

**The public archive contains no game data from the discs.** The
installer copies the data of the game from your own disc images, and it
checks each file that it writes. The installer reads the images. It does
not run a program from them. If you do not have the images that the
installer expects, you can copy the files from an installed game (see
[Manual install](#manual-install)).

**Each archive is the full game, not a patch.** For a first
installation, unpack the archive into a new, empty directory. Then run the
installer.

**To upgrade, unpack the new archive over your installed game.** Use the
same build (legacy or modern) as the installed game. Each archive holds
one directory with the name of its build. Put the files that are in that
directory into the directory of the installed game. On Linux, do this
command:

```sh
tar xzf blood2-legacy-release-public.tar.gz --strip-components=1 -C /path/to/installed/game
```

On Windows or a Mac, unpack the archive. Then copy the files in its
directory into the folder of the installed game, and replace the files
that are there. Do not run the installer with your disc images again. The
archive replaces all of our files, and the files from your discs stay.
Your saved games (`Save/`) and your settings (`autoexec.cfg`) also stay.
Then check the files from your discs with the `--verify` option of the
installer (see [Checking the installation](#checking-the-installation)):

```sh
./linux-install.sh --verify          # Linux
./mac-install.command --verify       # Mac, in Terminal
windows-install.bat --verify         # Windows, in a command prompt
```

## What you need

- **Your images of the two discs**: *Blood II: The Chosen* and its
  expansion, *The Nightmare Levels*, from the European or the USA
  release. The installer needs both discs. *The Nightmare Levels*
  installs into the directory of *Blood II*, and it uses the data of
  *Blood II*. These are the images that the installer expects (the redump
  dumps of the discs). You need one *Blood II* disc and one *Nightmare
  Levels* disc. The two discs can be of different releases:

  | Disc | Region | redump ID | Sectors | Mode |
  |---|---|---|---|---|
  | `Blood II - The Chosen (Europe)` | Europe | [1883](http://redump.org/disc/1883/) | 335,561 | MODE1/2352 |
  | `Blood II - The Chosen (USA)` | USA | [12130](http://redump.org/disc/12130/) | 328,125 | MODE2/2352 |
  | `Blood II - The Chosen (USA) (Rev 1)` | USA | [31980](http://redump.org/disc/31980/) | 328,131 | MODE2/2352 |
  | `Blood II - The Chosen - The Nightmare Levels (Europe)` | Europe | [34704](http://redump.org/disc/34704/) | 275,128 | MODE2/2352 |
  | `Blood II - The Chosen - The Nightmare Levels (USA)` | USA | [20189](http://redump.org/disc/20189/) | 274,988 | MODE2/2352 |

  The hashes of the redump `.bin` of each disc:

  | Disc | Size (bytes) | CRC-32 | MD5 | SHA-1 |
  |---|---|---|---|---|
  | Blood II (Europe) | 789,239,472 | `53a7c0ce` | `eabf3d2ea5cb31250dd0a03fd0a66e0a` | `beb4a6fbd0f342ef5222cafa9d50b9bdf0384021` |
  | Blood II (USA) | 771,750,000 | `e7c15743` | `1176bdc83eead40422bc5d3e69c87896` | `9f53235049abca78c1023db79f0f6b8d6e9ca905` |
  | Blood II (USA) (Rev 1) | 771,764,112 | `cee44ac9` | `442a01f685f1a0d30ff95b69fc8803dc` | `f1843c567c1acc0a689f233e473e855f884dc2e5` |
  | The Nightmare Levels (Europe) | 647,101,056 | `babfb378` | `24089692494489b436074cd548bab124` | `fb5645da6dd5744a39ea69af8ae4222da2664b42` |
  | The Nightmare Levels (USA) | 646,771,776 | `08c91758` | `b3bcb3232369cbf8a7598ae953474f9c` | `bb3e870fe6620d7c94929ba2d48dad9504143e44` |

  The two USA *Blood II* discs are two pressings of version 1.0 (serial
  04-15422CD, volume label `BLOOD2_RC5`; and "Rev 1", serial 04-15422CD2,
  volume label `BLOOD2`). Each disc of *The Nightmare Levels* has
  *Blood II* 2.1. Thus each pair of discs gives the same game, and you do
  not need a patch. Only some data files are different: the USA *Blood
  II* discs do not have SafeDisc, and the first USA disc has a different
  `SOUND.REZ` (the same sounds; only the times in the directory of the
  archive are different). The installer accepts the two files of
  `SOUND.REZ`.

  [`isos/SHA256SUMS`](../isos/SHA256SUMS) gives the SHA-256 of each
  form of each image: the redump `.zip`, `.bin` and `.cue`, and the
  `.iso` (the 2048 bytes of user data of each sector of the `.bin`). The
  installer identifies an image by these values.

  An image can be:

  - a plain `.iso` (2048-byte sectors);
  - a raw `.bin` (2352-byte sectors), or its `.cue`;
  - a `.zip` that holds the `.bin`.

  The installer first converts a `.bin` or a `.zip` to a temporary `.iso`
  in the game directory. This needs up to 0.7 GB of free space for each
  disc. The installer removes the temporary file at the end.

  The installer accepts only these images. Other dumps of these discs
  give the same `.iso` if they are good dumps. For other editions, see
  [Manual install](#manual-install).

- **On Linux:** Wine with 32-bit support. The installer needs `bash`,
  `python3`, `sha256sum`, `stat` and `sed`. (`--prepare` needs
  `python3`, and `--verify` needs `sha256sum`.) A dedicated server with
  no display needs `xvfb-run`.
- **On Windows:** nothing more. The game is a 32-bit Windows program. The
  installer uses the PowerShell that each Windows 10 and 11 has.
- **On a Mac:** CrossOver, or a different Wine for macOS, to run the
  game. The installer needs nothing more. It is a Perl script, and each
  Mac has Perl.

### The versions

The archive is *Blood II: The Chosen* 2.1 with *The Nightmare Levels*.
The disc of *The Nightmare Levels* has version 2.1 of *Blood II*. Its
setup installs it over *Blood II* 1.0 from the first disc. Thus, you do
not need an update: the two discs give all the files.

Monolith published two updates on `ftp.lith.com/pub/blood2/`:

| Update | File | Size (bytes) | MD5 |
|---|---|---|---|
| 2.0 | `B2P_224b.zip` | 12,722,621 | `06ac09c7aeb61b094893c2fbe36603d6` |
| 2.1 (30 March 1999) | `B2P_021.exe` | 2,757,001 | `d298e86856e74af81c773009846df8b1` |

The binaries of the 2.1 update (`CLIENT.EXE`, `SERVER.DLL`, `D3D.REN`,
`SOFT.REN`, `BLOOD2SV.EXE` and the four game DLLs) are the same, byte for
byte, as the binaries that *The Nightmare Levels* installs. Only the data
in `BLOOD2P2.REZ` is different. The 2.1 update says that it is not
necessary with *The Nightmare Levels*. Thus, the project uses no update,
and `assets/` contains no data of an update.

## Linux

1. Unpack the archive:

   ```sh
   tar xzf blood2-legacy-release-public.tar.gz
   cd blood2-legacy-release
   ```

2. Install the data of the game from your disc images, in any order:

   ```sh
   ./linux-install.sh /path/to/blood2.zip /path/to/nightmares.zip
   ```

   If you do not give the images, the installer looks for them in the game
   directory and in the directory above it. You can run it again. It
   checks the files that are already in place and keeps them. At the end,
   it prepares the files (`--prepare`) and checks them (`--verify`). It
   shows each file as `OK`, and then "all the retail files are correct".

3. Play:

   ```sh
   ./linux-run-blood2.sh       # Blood II: The Chosen
   ./linux-run-nm.sh           # The Nightmare Levels
   ```

   The scripts start the engine, `CLIENT.EXE`, with the command line that
   the launcher gives it. The scripts use their own Wine prefix,
   `~/.wine-blood2`. They make the prefix on the first start. Thus, your
   own prefix does not change. To use a different prefix, set
   `WINEPREFIX`. `--help` shows the options. On the first start, the game
   is in a 640x480 window. `--fullscreen`, `--windowed` and `--res WxH`
   change this, and the game keeps the change.

`./linux-run-blood2.sh --launcher` starts the launcher, `BLOOD2.EXE`.
The legacy launcher is the retail launcher, rebuilt. It reads the
registry values that the retail setups wrote. The scripts write these
values into their Wine prefix. The launcher also looks for a disc of the
game in a CD-ROM drive, as the retail launcher does. Thus, the scripts
start the engine themselves.

In the modern build, the launcher is `Blood2Launcher.exe`
(`--launcher` starts it). `Blood2.exe` starts *Blood II* immediately with
the saved settings, and `Blood2NM.exe` starts *The Nightmare Levels*
immediately ([`MODERN.md`](MODERN.md), B-1). The modern build needs no
disc and no registry values. Its launcher keeps its settings in
`launcher.ini`, in the game directory.

## Windows

1. Unpack the archive into a new, empty folder (7-Zip and the Explorer of
   Windows 11 both open `.tar.gz`). To upgrade, copy the files of its
   folder over the installed game, and do not do step 2 (see
   [What to download](#what-to-download)).
2. Drop the two disc images onto `windows-install.bat`. Or put them into
   the game folder (or the folder above it) and double-click it.
3. Start `windows-run.bat` (*Blood II*) or `windows-run.bat nm` (*The
   Nightmare Levels*).

For the legacy build, the installer also writes the registry values of
the retail setups (`HKLM\SOFTWARE\Monolith Productions\Blood2\1.0`:
`WorkingDirectory` and `Nightmares`). The launcher, `BLOOD2.EXE`, needs
them. If you run the installer as an administrator, it writes them for
all users. If not, it writes them for your user only. The modern build
does not need them, and the installer does not write them for it.

The launcher looks for a disc of the game in a CD-ROM drive. To use the
launcher, mount the image of *The Nightmare Levels* (on Windows 10 and
11, double-click its `.iso`).

We did not test the game on Windows yet. The programs are not signed.
Thus, SmartScreen can show a warning before the first start. If you find
a problem, please report it.

## Mac (CrossOver)

The game is a Windows program. On a Mac, it runs in CrossOver (or in a
different Wine). You install its data in macOS, with
`mac-install.command`.

1. Unpack the archive into a folder of its own: double-click it in
   Finder.
2. Put the two disc images into the game folder. Then double-click
   `mac-install.command`. It runs in a Terminal window, and it tells you
   when it is done.

   macOS can refuse to open the script, because you downloaded it and it
   is not signed. If this occurs, allow it in System Settings > Privacy &
   Security ("Open Anyway"). Or run it in Terminal. In Terminal, it can
   also take the images from a different folder:

   ```sh
   cd ~/Downloads/blood2-legacy-release    # the game folder
   ./mac-install.command /path/to/blood2.zip /path/to/nightmares.zip
   ```

3. In CrossOver, make a new bottle (Windows 10). Use Run Command in the
   bottle, go to the game folder, and run `windows-run.bat` (or
   `windows-run.bat nm`).

We did not test the game in CrossOver yet. Please report how it works.

## Manual install

Use the manual install if you cannot use the installer with disc images.
For example:

- You have a different edition of the game (not the European or USA
  discs above). For example, the installer does not identify the image
  of the Hungarian *Blood II* disc. Its game files are the same as the
  files of the European disc, thus the manual install works with it.
- You have the game installed already, from discs or from a different
  source, but you do not have the disc images.
- You have a different dump of the discs, which the installer does not
  identify.

In the manual install, you copy the retail files from an installed game
into the game directory yourself. Then the installer prepares them
(`--prepare`) and checks them (`--verify`). The result is the same as the
result of the installer with disc images.

The installed game must be *Blood II* with *The Nightmare Levels*
installed over it (that is, version 2.1). *Blood II* 2.1 without *The
Nightmare Levels* does not have all the files.

1. Unpack the archive into a new, empty directory, as for the usual
   installation.
2. Copy each file of the tables below from your installed game into the
   game directory. The first column gives the path in the directory of the
   installed game. The second column gives the path in the game directory.
   You can copy the files or make hard links to them. `--prepare` does
   not change the files of your installed game: it writes a new copy of
   each archive that it changes.

   The game writes `autoexec.cfg` again when it stops. If you played the
   installed game, its `autoexec.cfg` is not the shipped file, and
   `--verify` shows `autoexec.cfg.retail` as `DIFFERENT`. Copy
   `AUTOEXEC.CFG` from an installation that did not start the game.
3. Prepare the files. This writes zeros over the retail game DLLs inside
   `BLOOD2.REZ`, `BLOOD2P.REZ`, `BLOOD2P2.REZ` and `BLOOD2NM.REZ` (the
   game uses the DLLs built from source, in `BLOOD2L.REZ` and
   `BLOOD2NM2.REZ`), and it makes `autoexec.cfg` from the shipped
   settings. It finds the DLLs by name in the directory of each archive.
   A file that is prepared already does not change. Thus, you can do this
   step again.

   ```sh
   ./linux-install.sh --prepare          # Linux
   ./mac-install.command --prepare       # Mac, in Terminal
   windows-install.bat --prepare         # Windows, in a command prompt
   ```

4. Check the files:

   ```sh
   ./linux-install.sh --verify           # Linux
   ./mac-install.command --verify        # Mac, in Terminal
   windows-install.bat --verify          # Windows, in a command prompt
   ```

   `--verify` shows each file as `OK`, `MISSING` or `DIFFERENT`, and then
   a summary. If each file is `OK`, the installation is complete. Play as
   in the sections above.

If `--verify` shows `MISSING`, copy that file (step 2), and do steps 3 and
4 again. If `--verify` shows `DIFFERENT` after `--prepare`, the file is
not the file that this build expects. Your edition is not supported
(for example, a translated edition). Use the installer with the redump
images ([What you need](#what-you-need)).

The files of the game, from the directory of the installed game:

<!-- retail-files game -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `AUTOEXEC.CFG` | `autoexec.cfg.retail` | `--prepare` makes `autoexec.cfg` from it |
| `BLOOD2.REZ` | `BLOOD2.REZ` | `--prepare` zeroes `CRES.dll`, `CSHELL.dll`, `OBJECT.lto`, `SRES.dll` |
| `BLOOD2NM.REZ` | `BLOOD2NM.REZ` | `--prepare` zeroes `SRES.dll`, `CRES.dll`, `CSHELL.dll`, `OBJECT.lto` |
| `BLOOD2P.REZ` | `BLOOD2P.REZ` | `--prepare` zeroes `CRES.dll`, `CSHELL.dll`, `OBJECT.lto`, `SRES.dll` |
| `BLOOD2P2.REZ` | `BLOOD2P2.REZ` | `--prepare` zeroes `CSHELL.dll`, `CRES.dll`, `OBJECT.lto`, `SRES.dll` |
| `CONSOLE.PCX` | `CONSOLE.PCX` |  |
| `DEFAULTS.CFG` | `DEFAULTS.CFG` |  |
| `DETAILHI.CFG` | `DETAILHI.CFG` |  |
| `DETAILLO.CFG` | `DETAILLO.CFG` |  |
| `DETAILMD.CFG` | `DETAILMD.CFG` |  |
| `MUSIC/A1/A1.SEC` | `MUSIC/A1/A1.SEC` |  |
| `MUSIC/A1/A10.SEC` | `MUSIC/A1/A10.SEC` |  |
| `MUSIC/A1/A11.SEC` | `MUSIC/A1/A11.SEC` |  |
| `MUSIC/A1/A12.SEC` | `MUSIC/A1/A12.SEC` |  |
| `MUSIC/A1/A13.SEC` | `MUSIC/A1/A13.SEC` |  |
| `MUSIC/A1/A14.SEC` | `MUSIC/A1/A14.SEC` |  |
| `MUSIC/A1/A15.SEC` | `MUSIC/A1/A15.SEC` |  |
| `MUSIC/A1/A16.SEC` | `MUSIC/A1/A16.SEC` |  |
| `MUSIC/A1/A2.SEC` | `MUSIC/A1/A2.SEC` |  |
| `MUSIC/A1/A3.SEC` | `MUSIC/A1/A3.SEC` |  |
| `MUSIC/A1/A4.SEC` | `MUSIC/A1/A4.SEC` |  |
| `MUSIC/A1/A5.SEC` | `MUSIC/A1/A5.SEC` |  |
| `MUSIC/A1/A6.SEC` | `MUSIC/A1/A6.SEC` |  |
| `MUSIC/A1/A7.SEC` | `MUSIC/A1/A7.SEC` |  |
| `MUSIC/A1/A8.SEC` | `MUSIC/A1/A8.SEC` |  |
| `MUSIC/A1/A9.SEC` | `MUSIC/A1/A9.SEC` |  |
| `MUSIC/A1/ANCIENT.DLS` | `MUSIC/A1/ANCIENT.DLS` |  |
| `MUSIC/A1/AONE1.STY` | `MUSIC/A1/AONE1.STY` |  |
| `MUSIC/A1/AONE10.STY` | `MUSIC/A1/AONE10.STY` |  |
| `MUSIC/A1/AONE11.STY` | `MUSIC/A1/AONE11.STY` |  |
| `MUSIC/A1/AONE12.STY` | `MUSIC/A1/AONE12.STY` |  |
| `MUSIC/A1/AONE13.STY` | `MUSIC/A1/AONE13.STY` |  |
| `MUSIC/A1/AONE2.STY` | `MUSIC/A1/AONE2.STY` |  |
| `MUSIC/A1/AONE3.STY` | `MUSIC/A1/AONE3.STY` |  |
| `MUSIC/A1/AONE4.STY` | `MUSIC/A1/AONE4.STY` |  |
| `MUSIC/A1/AONE5.STY` | `MUSIC/A1/AONE5.STY` |  |
| `MUSIC/A1/AONE6.STY` | `MUSIC/A1/AONE6.STY` |  |
| `MUSIC/A1/AONE7.STY` | `MUSIC/A1/AONE7.STY` |  |
| `MUSIC/A1/AONE8.STY` | `MUSIC/A1/AONE8.STY` |  |
| `MUSIC/A1/AONE9.STY` | `MUSIC/A1/AONE9.STY` |  |
| `MUSIC/A1/AONEINIT.STY` | `MUSIC/A1/AONEINIT.STY` |  |
| `MUSIC/A1/ATC.SEC` | `MUSIC/A1/ATC.SEC` |  |
| `MUSIC/A1/ATH.SEC` | `MUSIC/A1/ATH.SEC` |  |
| `MUSIC/A1/ATS.SEC` | `MUSIC/A1/ATS.SEC` |  |
| `MUSIC/A1/C10.SEC` | `MUSIC/A1/C10.SEC` |  |
| `MUSIC/A1/C11.SEC` | `MUSIC/A1/C11.SEC` |  |
| `MUSIC/A1/C12.SEC` | `MUSIC/A1/C12.SEC` |  |
| `MUSIC/A1/C13.SEC` | `MUSIC/A1/C13.SEC` |  |
| `MUSIC/A1/C14.SEC` | `MUSIC/A1/C14.SEC` |  |
| `MUSIC/A1/C15.SEC` | `MUSIC/A1/C15.SEC` |  |
| `MUSIC/A1/C16.SEC` | `MUSIC/A1/C16.SEC` |  |
| `MUSIC/A1/C2.SEC` | `MUSIC/A1/C2.SEC` |  |
| `MUSIC/A1/C3.SEC` | `MUSIC/A1/C3.SEC` |  |
| `MUSIC/A1/C4.SEC` | `MUSIC/A1/C4.SEC` |  |
| `MUSIC/A1/C5.SEC` | `MUSIC/A1/C5.SEC` |  |
| `MUSIC/A1/C6.SEC` | `MUSIC/A1/C6.SEC` |  |
| `MUSIC/A1/C7.SEC` | `MUSIC/A1/C7.SEC` |  |
| `MUSIC/A1/C8.SEC` | `MUSIC/A1/C8.SEC` |  |
| `MUSIC/A1/C9.SEC` | `MUSIC/A1/C9.SEC` |  |
| `MUSIC/A1/CTA.SEC` | `MUSIC/A1/CTA.SEC` |  |
| `MUSIC/A1/CTH.SEC` | `MUSIC/A1/CTH.SEC` |  |
| `MUSIC/A1/CTS.SEC` | `MUSIC/A1/CTS.SEC` |  |
| `MUSIC/A1/H1.SEC` | `MUSIC/A1/H1.SEC` |  |
| `MUSIC/A1/H10.SEC` | `MUSIC/A1/H10.SEC` |  |
| `MUSIC/A1/H2.SEC` | `MUSIC/A1/H2.SEC` |  |
| `MUSIC/A1/H3.SEC` | `MUSIC/A1/H3.SEC` |  |
| `MUSIC/A1/H4.SEC` | `MUSIC/A1/H4.SEC` |  |
| `MUSIC/A1/H5.SEC` | `MUSIC/A1/H5.SEC` |  |
| `MUSIC/A1/H6.SEC` | `MUSIC/A1/H6.SEC` |  |
| `MUSIC/A1/H7.SEC` | `MUSIC/A1/H7.SEC` |  |
| `MUSIC/A1/H8.SEC` | `MUSIC/A1/H8.SEC` |  |
| `MUSIC/A1/H9.SEC` | `MUSIC/A1/H9.SEC` |  |
| `MUSIC/A1/HTA.SEC` | `MUSIC/A1/HTA.SEC` |  |
| `MUSIC/A1/HTC.SEC` | `MUSIC/A1/HTC.SEC` |  |
| `MUSIC/A1/HTS.SEC` | `MUSIC/A1/HTS.SEC` |  |
| `MUSIC/A1/S.SEC` | `MUSIC/A1/S.SEC` |  |
| `MUSIC/A1/SILENCE.PER` | `MUSIC/A1/SILENCE.PER` |  |
| `MUSIC/A1/STA.SEC` | `MUSIC/A1/STA.SEC` |  |
| `MUSIC/A1/STC.SEC` | `MUSIC/A1/STC.SEC` |  |
| `MUSIC/A1/STH.SEC` | `MUSIC/A1/STH.SEC` |  |
| `MUSIC/BLOAT/A1.SEC` | `MUSIC/BLOAT/A1.SEC` |  |
| `MUSIC/BLOAT/A2.SEC` | `MUSIC/BLOAT/A2.SEC` |  |
| `MUSIC/BLOAT/A3.SEC` | `MUSIC/BLOAT/A3.SEC` |  |
| `MUSIC/BLOAT/A4.SEC` | `MUSIC/BLOAT/A4.SEC` |  |
| `MUSIC/BLOAT/A5.SEC` | `MUSIC/BLOAT/A5.SEC` |  |
| `MUSIC/BLOAT/A6.SEC` | `MUSIC/BLOAT/A6.SEC` |  |
| `MUSIC/BLOAT/ATC.SEC` | `MUSIC/BLOAT/ATC.SEC` |  |
| `MUSIC/BLOAT/ATH.SEC` | `MUSIC/BLOAT/ATH.SEC` |  |
| `MUSIC/BLOAT/ATS.SEC` | `MUSIC/BLOAT/ATS.SEC` |  |
| `MUSIC/BLOAT/BLOAT.DLS` | `MUSIC/BLOAT/BLOAT.DLS` |  |
| `MUSIC/BLOAT/BLOAT1.STY` | `MUSIC/BLOAT/BLOAT1.STY` |  |
| `MUSIC/BLOAT/BLOAT2.STY` | `MUSIC/BLOAT/BLOAT2.STY` |  |
| `MUSIC/BLOAT/BLOAT3.STY` | `MUSIC/BLOAT/BLOAT3.STY` |  |
| `MUSIC/BLOAT/BLOAT4.STY` | `MUSIC/BLOAT/BLOAT4.STY` |  |
| `MUSIC/BLOAT/BLOAT5.STY` | `MUSIC/BLOAT/BLOAT5.STY` |  |
| `MUSIC/BLOAT/BLTINIT.STY` | `MUSIC/BLOAT/BLTINIT.STY` |  |
| `MUSIC/BLOAT/C1.SEC` | `MUSIC/BLOAT/C1.SEC` |  |
| `MUSIC/BLOAT/C2.SEC` | `MUSIC/BLOAT/C2.SEC` |  |
| `MUSIC/BLOAT/CTA.SEC` | `MUSIC/BLOAT/CTA.SEC` |  |
| `MUSIC/BLOAT/CTH.SEC` | `MUSIC/BLOAT/CTH.SEC` |  |
| `MUSIC/BLOAT/CTS.SEC` | `MUSIC/BLOAT/CTS.SEC` |  |
| `MUSIC/BLOAT/H1.SEC` | `MUSIC/BLOAT/H1.SEC` |  |
| `MUSIC/BLOAT/H2.SEC` | `MUSIC/BLOAT/H2.SEC` |  |
| `MUSIC/BLOAT/HTA.SEC` | `MUSIC/BLOAT/HTA.SEC` |  |
| `MUSIC/BLOAT/HTC.SEC` | `MUSIC/BLOAT/HTC.SEC` |  |
| `MUSIC/BLOAT/HTS.SEC` | `MUSIC/BLOAT/HTS.SEC` |  |
| `MUSIC/BLOAT/S.SEC` | `MUSIC/BLOAT/S.SEC` |  |
| `MUSIC/BLOAT/SILENCE.PER` | `MUSIC/BLOAT/SILENCE.PER` |  |
| `MUSIC/BLOAT/STA.SEC` | `MUSIC/BLOAT/STA.SEC` |  |
| `MUSIC/BLOAT/STC.SEC` | `MUSIC/BLOAT/STC.SEC` |  |
| `MUSIC/BLOAT/STH.SEC` | `MUSIC/BLOAT/STH.SEC` |  |
| `MUSIC/CABAL/A2.SEC` | `MUSIC/CABAL/A2.SEC` |  |
| `MUSIC/CABAL/A3.SEC` | `MUSIC/CABAL/A3.SEC` |  |
| `MUSIC/CABAL/A4.SEC` | `MUSIC/CABAL/A4.SEC` |  |
| `MUSIC/CABAL/A5.SEC` | `MUSIC/CABAL/A5.SEC` |  |
| `MUSIC/CABAL/A6.SEC` | `MUSIC/CABAL/A6.SEC` |  |
| `MUSIC/CABAL/A7.SEC` | `MUSIC/CABAL/A7.SEC` |  |
| `MUSIC/CABAL/A8.SEC` | `MUSIC/CABAL/A8.SEC` |  |
| `MUSIC/CABAL/A9.SEC` | `MUSIC/CABAL/A9.SEC` |  |
| `MUSIC/CABAL/ATC.SEC` | `MUSIC/CABAL/ATC.SEC` |  |
| `MUSIC/CABAL/ATH.SEC` | `MUSIC/CABAL/ATH.SEC` |  |
| `MUSIC/CABAL/ATS.SEC` | `MUSIC/CABAL/ATS.SEC` |  |
| `MUSIC/CABAL/C1.SEC` | `MUSIC/CABAL/C1.SEC` |  |
| `MUSIC/CABAL/C2.SEC` | `MUSIC/CABAL/C2.SEC` |  |
| `MUSIC/CABAL/C3.SEC` | `MUSIC/CABAL/C3.SEC` |  |
| `MUSIC/CABAL/C4.SEC` | `MUSIC/CABAL/C4.SEC` |  |
| `MUSIC/CABAL/C5.SEC` | `MUSIC/CABAL/C5.SEC` |  |
| `MUSIC/CABAL/C6.SEC` | `MUSIC/CABAL/C6.SEC` |  |
| `MUSIC/CABAL/C7.SEC` | `MUSIC/CABAL/C7.SEC` |  |
| `MUSIC/CABAL/C8.SEC` | `MUSIC/CABAL/C8.SEC` |  |
| `MUSIC/CABAL/CABAL.DLS` | `MUSIC/CABAL/CABAL.DLS` |  |
| `MUSIC/CABAL/CABAL1.STY` | `MUSIC/CABAL/CABAL1.STY` |  |
| `MUSIC/CABAL/CABAL2.STY` | `MUSIC/CABAL/CABAL2.STY` |  |
| `MUSIC/CABAL/CABAL3.STY` | `MUSIC/CABAL/CABAL3.STY` |  |
| `MUSIC/CABAL/CABAL4.STY` | `MUSIC/CABAL/CABAL4.STY` |  |
| `MUSIC/CABAL/CABAL5.STY` | `MUSIC/CABAL/CABAL5.STY` |  |
| `MUSIC/CABAL/CABAL6.STY` | `MUSIC/CABAL/CABAL6.STY` |  |
| `MUSIC/CABAL/CABAL7.STY` | `MUSIC/CABAL/CABAL7.STY` |  |
| `MUSIC/CABAL/CABAL8.STY` | `MUSIC/CABAL/CABAL8.STY` |  |
| `MUSIC/CABAL/CABAL9.STY` | `MUSIC/CABAL/CABAL9.STY` |  |
| `MUSIC/CABAL/CABINIT.STY` | `MUSIC/CABAL/CABINIT.STY` |  |
| `MUSIC/CABAL/CTA.SEC` | `MUSIC/CABAL/CTA.SEC` |  |
| `MUSIC/CABAL/CTH.SEC` | `MUSIC/CABAL/CTH.SEC` |  |
| `MUSIC/CABAL/CTS.SEC` | `MUSIC/CABAL/CTS.SEC` |  |
| `MUSIC/CABAL/H1.SEC` | `MUSIC/CABAL/H1.SEC` |  |
| `MUSIC/CABAL/H2.SEC` | `MUSIC/CABAL/H2.SEC` |  |
| `MUSIC/CABAL/H3.SEC` | `MUSIC/CABAL/H3.SEC` |  |
| `MUSIC/CABAL/H4.SEC` | `MUSIC/CABAL/H4.SEC` |  |
| `MUSIC/CABAL/H5.SEC` | `MUSIC/CABAL/H5.SEC` |  |
| `MUSIC/CABAL/H6.SEC` | `MUSIC/CABAL/H6.SEC` |  |
| `MUSIC/CABAL/HTA.SEC` | `MUSIC/CABAL/HTA.SEC` |  |
| `MUSIC/CABAL/HTC.SEC` | `MUSIC/CABAL/HTC.SEC` |  |
| `MUSIC/CABAL/HTS.SEC` | `MUSIC/CABAL/HTS.SEC` |  |
| `MUSIC/CABAL/S.SEC` | `MUSIC/CABAL/S.SEC` |  |
| `MUSIC/CABAL/SILENCE.PER` | `MUSIC/CABAL/SILENCE.PER` |  |
| `MUSIC/CABAL/STA.SEC` | `MUSIC/CABAL/STA.SEC` |  |
| `MUSIC/CABAL/STC.SEC` | `MUSIC/CABAL/STC.SEC` |  |
| `MUSIC/CABAL/STH.SEC` | `MUSIC/CABAL/STH.SEC` |  |
| `MUSIC/CRUDUX/A1.SEC` | `MUSIC/CRUDUX/A1.SEC` |  |
| `MUSIC/CRUDUX/ATC.SEC` | `MUSIC/CRUDUX/ATC.SEC` |  |
| `MUSIC/CRUDUX/ATH.SEC` | `MUSIC/CRUDUX/ATH.SEC` |  |
| `MUSIC/CRUDUX/ATS.SEC` | `MUSIC/CRUDUX/ATS.SEC` |  |
| `MUSIC/CRUDUX/C1.SEC` | `MUSIC/CRUDUX/C1.SEC` |  |
| `MUSIC/CRUDUX/C2.SEC` | `MUSIC/CRUDUX/C2.SEC` |  |
| `MUSIC/CRUDUX/C3.SEC` | `MUSIC/CRUDUX/C3.SEC` |  |
| `MUSIC/CRUDUX/CRDXINIT.STY` | `MUSIC/CRUDUX/CRDXINIT.STY` |  |
| `MUSIC/CRUDUX/CRUDUX.DLS` | `MUSIC/CRUDUX/CRUDUX.DLS` |  |
| `MUSIC/CRUDUX/CRUDUX2.STY` | `MUSIC/CRUDUX/CRUDUX2.STY` |  |
| `MUSIC/CRUDUX/CRUDUX3.STY` | `MUSIC/CRUDUX/CRUDUX3.STY` |  |
| `MUSIC/CRUDUX/CRUDUX4.STY` | `MUSIC/CRUDUX/CRUDUX4.STY` |  |
| `MUSIC/CRUDUX/CTA.SEC` | `MUSIC/CRUDUX/CTA.SEC` |  |
| `MUSIC/CRUDUX/CTH.SEC` | `MUSIC/CRUDUX/CTH.SEC` |  |
| `MUSIC/CRUDUX/CTS.SEC` | `MUSIC/CRUDUX/CTS.SEC` |  |
| `MUSIC/CRUDUX/H1.SEC` | `MUSIC/CRUDUX/H1.SEC` |  |
| `MUSIC/CRUDUX/H2.SEC` | `MUSIC/CRUDUX/H2.SEC` |  |
| `MUSIC/CRUDUX/H3.SEC` | `MUSIC/CRUDUX/H3.SEC` |  |
| `MUSIC/CRUDUX/HTA.SEC` | `MUSIC/CRUDUX/HTA.SEC` |  |
| `MUSIC/CRUDUX/HTC.SEC` | `MUSIC/CRUDUX/HTC.SEC` |  |
| `MUSIC/CRUDUX/HTS.SEC` | `MUSIC/CRUDUX/HTS.SEC` |  |
| `MUSIC/CRUDUX/S.SEC` | `MUSIC/CRUDUX/S.SEC` |  |
| `MUSIC/CRUDUX/SILENCE.PER` | `MUSIC/CRUDUX/SILENCE.PER` |  |
| `MUSIC/CRUDUX/STA.SEC` | `MUSIC/CRUDUX/STA.SEC` |  |
| `MUSIC/CRUDUX/STC.SEC` | `MUSIC/CRUDUX/STC.SEC` |  |
| `MUSIC/CRUDUX/STH.SEC` | `MUSIC/CRUDUX/STH.SEC` |  |
| `MUSIC/TRACK1/A1.SEC` | `MUSIC/TRACK1/A1.SEC` |  |
| `MUSIC/TRACK1/A2.SEC` | `MUSIC/TRACK1/A2.SEC` |  |
| `MUSIC/TRACK1/A3.SEC` | `MUSIC/TRACK1/A3.SEC` |  |
| `MUSIC/TRACK1/ATC.SEC` | `MUSIC/TRACK1/ATC.SEC` |  |
| `MUSIC/TRACK1/ATH.SEC` | `MUSIC/TRACK1/ATH.SEC` |  |
| `MUSIC/TRACK1/ATS.SEC` | `MUSIC/TRACK1/ATS.SEC` |  |
| `MUSIC/TRACK1/C1.SEC` | `MUSIC/TRACK1/C1.SEC` |  |
| `MUSIC/TRACK1/C2.SEC` | `MUSIC/TRACK1/C2.SEC` |  |
| `MUSIC/TRACK1/C3.SEC` | `MUSIC/TRACK1/C3.SEC` |  |
| `MUSIC/TRACK1/C4.SEC` | `MUSIC/TRACK1/C4.SEC` |  |
| `MUSIC/TRACK1/CTA.SEC` | `MUSIC/TRACK1/CTA.SEC` |  |
| `MUSIC/TRACK1/CTH.SEC` | `MUSIC/TRACK1/CTH.SEC` |  |
| `MUSIC/TRACK1/CTS.SEC` | `MUSIC/TRACK1/CTS.SEC` |  |
| `MUSIC/TRACK1/H1.SEC` | `MUSIC/TRACK1/H1.SEC` |  |
| `MUSIC/TRACK1/H2.SEC` | `MUSIC/TRACK1/H2.SEC` |  |
| `MUSIC/TRACK1/H3.SEC` | `MUSIC/TRACK1/H3.SEC` |  |
| `MUSIC/TRACK1/H4.SEC` | `MUSIC/TRACK1/H4.SEC` |  |
| `MUSIC/TRACK1/HTA.SEC` | `MUSIC/TRACK1/HTA.SEC` |  |
| `MUSIC/TRACK1/HTC.SEC` | `MUSIC/TRACK1/HTC.SEC` |  |
| `MUSIC/TRACK1/HTS.SEC` | `MUSIC/TRACK1/HTS.SEC` |  |
| `MUSIC/TRACK1/IMUSIC.INI` | `MUSIC/TRACK1/IMUSIC.INI` |  |
| `MUSIC/TRACK1/S.SEC` | `MUSIC/TRACK1/S.SEC` |  |
| `MUSIC/TRACK1/SILENCE.PER` | `MUSIC/TRACK1/SILENCE.PER` |  |
| `MUSIC/TRACK1/STA.SEC` | `MUSIC/TRACK1/STA.SEC` |  |
| `MUSIC/TRACK1/STC.SEC` | `MUSIC/TRACK1/STC.SEC` |  |
| `MUSIC/TRACK1/STH.SEC` | `MUSIC/TRACK1/STH.SEC` |  |
| `MUSIC/TRACK1/T1INIT.STY` | `MUSIC/TRACK1/T1INIT.STY` |  |
| `MUSIC/TRACK1/TRACK1.DLS` | `MUSIC/TRACK1/TRACK1.DLS` |  |
| `MUSIC/TRACK1/TRACK1A.STY` | `MUSIC/TRACK1/TRACK1A.STY` |  |
| `MUSIC/TRACK1/TRACK1B.STY` | `MUSIC/TRACK1/TRACK1B.STY` |  |
| `MUSIC/TRACK1/TRACK1C.STY` | `MUSIC/TRACK1/TRACK1C.STY` |  |
| `MUSIC/TRACK1/TRACK1D.STY` | `MUSIC/TRACK1/TRACK1D.STY` |  |
| `PLAYERS/BCLOWN.B2C` | `PLAYERS/BCLOWN.B2C` |  |
| `PLAYERS/CALEB.B2C` | `PLAYERS/CALEB.B2C` |  |
| `PLAYERS/FCULTIST.B2C` | `PLAYERS/FCULTIST.B2C` |  |
| `PLAYERS/GABBY.B2C` | `PLAYERS/GABBY.B2C` |  |
| `PLAYERS/GCLOWN.B2C` | `PLAYERS/GCLOWN.B2C` |  |
| `PLAYERS/ISHMAEL.B2C` | `PLAYERS/ISHMAEL.B2C` |  |
| `PLAYERS/MCULTIST.B2C` | `PLAYERS/MCULTIST.B2C` |  |
| `PLAYERS/OPHELIA.B2C` | `PLAYERS/OPHELIA.B2C` |  |
| `PLAYERS/PROPHET.B2C` | `PLAYERS/PROPHET.B2C` |  |
| `PLAYERS/RCLOWN.B2C` | `PLAYERS/RCLOWN.B2C` |  |
| `PLAYERS/SOULDRUD.B2C` | `PLAYERS/SOULDRUD.B2C` |  |
| `SOUND.REZ` | `SOUND.REZ` | The disc *Blood II - The Chosen (USA)* has a different file (`RETAIL-<set>.sha256`) |
<!-- end retail-files game -->

The installer of a modern archive also needs the three movies, which the
modern build plays from the game directory. They are on the *Blood II*
disc (folder `MOVIES`). Only a "Custom" install of the game copies them,
into the folder `MOVIES` of the installed game. If your installed game
does not have them, copy them from the disc:

<!-- retail-files movies -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `MOVIES/GTI.SMK` | `MOVIES/GTI.SMK` |  |
| `MOVIES/INTRO.SMK` | `MOVIES/INTRO.SMK` |  |
| `MOVIES/MONOLITH.SMK` | `MOVIES/MONOLITH.SMK` |  |
<!-- end retail-files movies -->

The third-party runtime (the Interactive Music Architecture runtime), from
the directory of the installed game:

<!-- retail-files runtime -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `AM18.DLL` | `AM18.DLL` |  |
| `IMRT1625.DLL` | `IMRT1625.DLL` |  |
| `IMRT25.DLL` | `IMRT25.DLL` |  |
| `IMRT3225.DLL` | `IMRT3225.DLL` |  |
| `IMUSIC25.DLL` | `IMUSIC25.DLL` |  |
| `MSYNTH25.DLL` | `MSYNTH25.DLL` |  |
<!-- end retail-files runtime -->

The installer of a legacy archive also needs RAD's Smacker and Miles (the
modern build replaces them with open-source programs, and it does not use
the 16-bit Miles files or the Miles 3D providers):

<!-- retail-files legacy -->
| Retail file (in the installed game) | Copy it to | Note |
|---|---|---|
| `MSS16.DLL` | `MSS16.DLL` |  |
| `MSS32.DLL` | `MSS32.DLL` |  |
| `MSSA3D.M3D` | `MSSA3D.M3D` |  |
| `MSSB16.TSK` | `MSSB16.TSK` |  |
| `MSSDS3DH.M3D` | `MSSDS3DH.M3D` |  |
| `MSSDS3DS.M3D` | `MSSDS3DS.M3D` |  |
| `MSSEAX.M3D` | `MSSEAX.M3D` |  |
| `MSSFAST.M3D` | `MSSFAST.M3D` |  |
| `SMACKW32.DLL` | `SMACKW32.DLL` |  |
<!-- end retail-files legacy -->

`build/mkinstall.py` makes these tables from the same data as
`RETAIL.sha256`. Each build of the public archive compares them with this
file, and stops if they are different. To write them again, do
`python3 build/mkinstall.py <game directory> <output directory>
--write-doc`.

## Checking the installation

In the game directory, run the installer with `--verify` (see
[Manual install](#manual-install), step 4). It checks each retail file
against `RETAIL.sha256`, and `SOUND.REZ` against `RETAIL-Europe.sha256`
or `RETAIL-USA.sha256`. The first USA *Blood II* disc (12130) has a
different `SOUND.REZ`. Each other disc has the file of
`RETAIL-Europe.sha256`. One of the two lists must agree.

You can also do the check with the usual tools. These files have the
standard `sha256sum` format:

```sh
sha256sum -c SHA256SUMS            # our files: the files of the archive
sha256sum -c RETAIL.sha256         # the files from your discs
sha256sum -c RETAIL-Europe.sha256  # SOUND.REZ (RETAIL-USA.sha256: disc 12130)
```

On a Mac, use `shasum -a 256 -c` in place of `sha256sum -c`.

- `SHA256SUMS` lists each file of the archive (our files). It passes
  immediately after you unpack the archive.
- `RETAIL.sha256` lists the files from your discs that the game needs,
  after `--prepare`, but the files that are different on the discs of
  the editions. `RETAIL-Europe.sha256` and `RETAIL-USA.sha256` list
  those.
- The lists do not include the settings that the game writes again
  (`autoexec.cfg`).

## Where things are

The legacy build is the retail game: it keeps its files where retail
keeps them. All of them are in the game directory.

| File | What it holds |
|---|---|
| `autoexec.cfg` | the console variables and the key bindings that are saved (the engine writes it again when the game stops) |
| `autoexec.cfg.retail` | the `autoexec.cfg` of the retail game, as it was installed |
| `Save/` | the saved games |
| `custom/` | the custom rez directory, which the launcher gives to the engine |
| `Blood2Sv.cfg`, `B2NmSrv.cfg` | the settings of the dedicated servers |
| `MANIFEST.txt` | the origin of each file in the game directory |
| `RETAIL.sha256`, `RETAIL-Europe.sha256`, `RETAIL-USA.sha256`, `SHA256SUMS` | the checksums ([Checking the installation](#checking-the-installation)) |

The retail launcher writes its settings to the registry
(`HKLM\Software\Monolith Productions\Blood2\1.0`). The modern build
keeps all settings and saved games in the game directory: the launcher's
settings are in `launcher.ini` ([`MODERN.md`](MODERN.md), M-3 and B-1).

## Console and cheats

[`CONSOLE.md`](CONSOLE.md) tells how to open the console, and lists its
commands and the cheat codes. [`VARIABLES.md`](VARIABLES.md) lists the
console variables.

## Multiplayer

Internet games used the GameSpy master server, which no longer exists.
The modern build uses 333networks (`master.333networks.com`;
[`MODERN.md`](MODERN.md), B-10). A client that joins a server is not tested
yet (`docs/PLAN.md`, package 7).

## A dedicated server

`linux-server-blood2.sh` starts the dedicated server of *Blood II*
(`BLOOD2SV.EXE`), and `linux-server-nm.sh` the server of *The Nightmare
Levels* (`B2NMSRV.EXE`). `make test` checks that each server starts and
hosts a level.

```sh
./linux-server-blood2.sh                  # Blood2Sv.cfg
./linux-server-nm.sh --config myserver    # myserver.cfg
./linux-server-blood2.sh --wizard         # the setup wizard of the server
```

If the configuration file is not there, the script writes it with default
settings: TCP/IP, deathmatch, a frag limit of 25, 8 players, the level
`Worlds\Multi\BB_Area15` and UDP port 27888. Edit the file with a text
editor, or use `--wizard`. With no display, the script uses `xvfb-run`.
`--help` shows the options. Open UDP port 27888 in your firewall for
players on other machines.

On Windows, start the server in the game folder with `BLOOD2SV.EXE -GO
-CONFIG Blood2Sv.cfg` (or `B2NMSRV.EXE -GO -CONFIG B2NmSrv.cfg`), or
without arguments for its setup wizard.

## Reporting problems

The game is a 32-bit Windows program. We test it on Linux with Wine.
Windows and the Mac had less testing. Please report problems on the
issues page of the project. Tell us the build and the platform.
