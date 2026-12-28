# blood2src

*Blood II: The Chosen* (Monolith, 1998) and its expansion *The Nightmare
Levels* (1999), rebuilt from source, for preservation. The legacy build is
to compile to exactly the machine code of the retail game; the modern
build is to make it playable on modern machines.

<p align="center">
  <img src="screenshots/00-main-menu.jpg" alt="The main menu" width="49%">
  <img src="screenshots/01-handgun.jpg" alt="With a handgun, in a dark gothic courtyard at night" width="49%">
  <img src="screenshots/02-combat.jpg" alt="A fight in a yard at night: an assault rifle fires at an enemy beside a green portal" width="49%">
  <img src="screenshots/03-orb.jpg" alt="A ball of blue energy flies down a concrete corridor" width="49%">
  <img src="screenshots/04-nightmare-cutscene.jpg" alt="The Nightmare Levels, a cut-scene: Caleb sits in the light of a fire" width="49%">
  <img src="screenshots/05-nightmare-ice.jpg" alt="The Nightmare Levels: a knife in hand, beside ice floes and stone walls at night" width="49%">
  <img src="screenshots/06-tunnels.jpg" alt="In the steam tunnels: an enemy hits the player, and the screen goes red" width="49%">
  <img src="screenshots/07-final.jpg" alt="A cut-scene: Caleb looks up at three people who hang in the air among flames" width="49%">
</p>

<p align="center"><sub>The modern build at 3840x2160.</sub></p>

Monolith released Blood II's game code in April 1999 -- the client and
server game DLLs, the client resources, the dedicated server and the
engine's SDK headers, at version 2.1, the game's last patch, with build
configurations for The Nightmare Levels ("AddOn") -- but never the engine.
Blood II runs on LithTech 1.0, the engine of *Shogo: Mobile Armor
Division* (1998), the first LithTech game. The engine is reconstructed
from the retail binaries, function by function, together with
shogosrc, our reconstruction of Shogo. As for
[nolfsrc](https://github.com/nolffan/nolfsrc),
[nolf2src](https://github.com/nolffan/nolf2src),
[cjacksrc](https://github.com/nolffan/cjacksrc),
[avp2src](https://github.com/nolffan/avp2src) and
[tron20src](https://github.com/nolffan/tron20src), the aim is two builds:

- **legacy**: Blood II (Europe) at 2.1 with The Nightmare Levels, rebuilt
  so that it compiles back to the retail binaries byte for byte, as far as
  that can be done -- with the compilers Monolith used, Visual C++ 5.0
  and Intel C/C++ 3.0, under Wine;
- **modern**: the same source with fixes and new features
  (`BLOOD2SRC_MODERN`): `make modern`.

Compiling back to the retail bytes means compiling the retail game's bugs
as well; their fixes go behind `BLOOD2SRC_MODERN`, into the modern build
only, so the legacy build keeps matching the retail one.

The retail game is *Blood II: The Chosen* (Europe) with *The Nightmare
Levels* (Europe) installed over it. This repository holds no part of it:
`make retail` installs it from your own images of the two discs. The USA
discs give the same game, and the build accepts them too. The only
retail data that is committed is the art that our binaries are compiled
with ([`assets/README.md`](assets/README.md)).
[`docs/LICENSE_NOTES.md`](docs/LICENSE_NOTES.md) tells which code is
whose.

## Progress

How much of each binary compiles to exactly the bytes of the retail game,
function by function: the table, and how the scoring works and what it
leaves out, are in [`progress/README.md`](progress/README.md). Which
compiler built each binary, and the evidence, is `progress/COMPILERS.md`.

## Build

You need Linux with Docker, the submodules (`git submodule update
--init`), and your own images of the two discs, *Blood II - The Chosen
(Europe)* and *Blood II - The Chosen - The Nightmare Levels (Europe)* (or
the USA discs), in `isos/`. See [`docs/BUILDING.md`](docs/BUILDING.md),
"What you need".

```sh
git submodule update --init
ln <your disc images> isos/   # the redump .zip files (isos/SHA256SUMS)
make            # the game, from our binaries and the retail data, in out/blood2-legacy-release/
make test       # optional: both games on their first level, and both dedicated servers, under Xvfb
make debug      # optional: the same with symbols and BLOOD2SRC_DEBUG, in out/blood2-legacy-debug/
make progress   # optional: how much of it matches the retail binaries
```

`make help` lists the other targets. [`docs/BUILDING.md`](docs/BUILDING.md)
explains the build in detail.

## Play

There is no release to download yet. See
[`docs/INSTALL.md`](docs/INSTALL.md) for what there is now, and
[`docs/BUILDING.md`](docs/BUILDING.md#playing-your-build) to play a build
of your own. What the modern build changes is listed in
[`CHANGELOG.md`](CHANGELOG.md), and in detail in
[`docs/MODERN.md`](docs/MODERN.md). The retail bugs that it fixes are
in [`docs/RETAIL_BUGS.md`](docs/RETAIL_BUGS.md). The console and its
commands are in [`docs/CONSOLE.md`](docs/CONSOLE.md), and the console
variables in [`docs/VARIABLES.md`](docs/VARIABLES.md).

## Contributing

The remaining work is functions that are written but not yet
byte-identical, and functions that are not written yet.
[`docs/PLAN.md`](docs/PLAN.md) gives the plan, package by package, and
the sources; [`docs/ENGINE.md`](docs/ENGINE.md) compares each engine
function with Shogo's. `ext/tools/guides/` explains the method, from
reading the retail machine code to the compiler quirks that decide the
last few bytes. `make progress` (after `make`) shows where things stand,
and it fails when a change breaks a function that matched before. When a
change makes more functions identical, run `make progress-update` and
commit `progress/` with the subject `progress: N -> M identical`. The CI
(`.github/workflows/ci.yml`) builds the four variants without the discs
(`make NODISCS=1`), and fails when a function that `progress/` records as
identical stops matching (`make progress-ci`, against the hashes that
`make progress-update` records). It finds no new matches
(`progress/README.md`; `docs/BUILDING.md`, "Without the retail game: the
CI build").

## Credits

This project builds on the work of others:

- **Monolith Productions**, for _Blood II: The Chosen_ and _The
  Nightmare Levels_, and for releasing the game's source code (version
  2.1, 1999), which `src/Blood2/` is, and the _Shogo_ source release,
  whose SDK headers `src/Shogo/` holds.
- **OpenMiles** (<https://github.com/maci0/openmiles>), the open
  reimplementation of the Miles Sound System that the modern build uses in
  place of Miles, with the miniaudio and TinySoundFont libraries it vendors.
- **FFmpeg** (<https://ffmpeg.org>), on which the modern build's Smacker
  player is built.
- **Wine** and **Proton**, which run the compilers and the game on Linux,
  and **333networks** (<https://333networks.com>), whose master server
  replaces GameSpy's for the modern build's Internet games.
- **redump.org**, for the verified disc images that the install checks
  against.
