# Installing and playing

This file tells how to install and play the game that this project
builds. To build the game yourself, see [`BUILDING.md`](BUILDING.md).

## What to download

Nothing yet. There is no release, no archive and no install script
(`docs/PLAN.md`, package 10). The only way to play is to build the game
yourself.

**This repository contains no game data from the discs.** The build
takes the game's data, and the third-party runtime (Smacker, Miles and
the Interactive Music Architecture runtime), from your own copies of the
two discs.

## What you need

- Your own images of the two discs: redump's `Blood II - The Chosen
  (Europe)` and `Blood II - The Chosen - The Nightmare Levels (Europe)`,
  as the redump `.zip`, a `.bin` with or without its `.cue`, or a
  `.iso` ([`BUILDING.md`](BUILDING.md), "What you need").
- Linux with Docker, for the build.
- Wine, to play on Linux.

## Install

1. Build the game: `make` ([`BUILDING.md`](BUILDING.md)). The first
   build installs the retail game from your disc images into
   `out/retail/`, and checks each file.
2. The game directory is `out/blood2-legacy-release/`. It is a complete
   game: our binaries and the retail data. `MANIFEST.txt` in it gives
   the origin of each binary.
3. To keep the game, copy the whole directory to a location of your
   choice.

## Linux

Start the engine as the launcher starts it, in the game directory:

```sh
wine CLIENT.EXE -windowtitle "Blood2: The Chosen" -rez BLOOD2.REZ -rez SOUND.REZ \
  -rez custom -rez BLOOD2P.REZ -rez BLOOD2P2.REZ -rez BLOOD2L.REZ
```

For *The Nightmare Levels*, use the title `"Blood2: Nightmares"` and add
`-rez BLOOD2NM.REZ -rez BLOOD2NM2.REZ` at the end
([`BUILDING.md`](BUILDING.md), "Playing your build").

The launcher, `BLOOD2.EXE`, is the retail launcher rebuilt. It asks for
the disc of *The Nightmare Levels* in a drive, as retail does.

## Windows

Copy the game directory to Windows, and start `CLIENT.EXE` with the
arguments above (for example, from a shortcut). Windows has had no tests
yet.

## Where things are

The legacy build is the retail game: it keeps its files where retail
keeps them.

| File | What it holds |
|---|---|
| `autoexec.cfg` | the console variables and the key bindings that are saved (the engine writes it again when the game stops) |
| `autoexec.cfg.retail` | the `autoexec.cfg` of the retail game, as it was installed |
| `custom/` | the custom rez directory, which the launcher gives to the engine |
| `MANIFEST.txt` | the origin of each binary in the game directory |

The retail launcher writes its settings to the registry
(`HKLM\Software\Monolith Productions\Blood2\1.0`). The modern build is
to keep all settings and saved games in the game directory
([`MODERN.md`](MODERN.md)).

## Console and cheats

[`CONSOLE.md`](CONSOLE.md) tells how to open the console, and lists its
commands and the cheat codes. [`VARIABLES.md`](VARIABLES.md) lists the
console variables.

## Multiplayer

The dedicated servers (`BLOOD2SV.EXE` for Blood II, `B2NMSRV.EXE` for
The Nightmare Levels) start and host a level (`make test`). A client
that joins them is not tested yet (`docs/PLAN.md`, package 7). Internet games
used the GameSpy master server, which no longer exists. The modern build
is to use a service such as OpenSpy ([`MODERN.md`](MODERN.md)).
