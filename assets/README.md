# The retail data we commit

This directory holds one set of files: `art/`, the retail art that one of
our programs is compiled with. These files are retail data. They are
unchanged: `.gitattributes` keeps git from changing their bytes.

With these files, the repository holds this retail data, and no other:

- `assets/art/` (below);
- the resources that `src/` already holds: Monolith's source release has
  the bitmaps of `CRes.dll` (`src/Blood2/ClientRes/`) and the icon and
  bitmaps of the dedicated servers (`src/Blood2/Blood2Serv/`), and
  `src/AutoRun/AutoRun.ico` is the icon of `AUTORUN.EXE` (the disc's
  `AUTORUN.ICO`, 4,710 bytes, SHA-256
  `cb3754d74963806ff184475425a4f29fa6b0058eaa736121efd69111c7e48838`);
- Monolith's prebuilt libraries in `progress/reference/`, which the build
  links (`progress/reference/README.md`).

All other game data comes only from the player's own discs. *The
Nightmare Levels* put Blood II at its last patch (2.1), so the two discs
give the whole game, and there is no `assets/rez/`. The modern build
changes no retail data file, so there is no `assets/modern/`.

## art/

About 1.4 MB:

| Directory | What | Compiled into |
|---|---|---|
| `art/launcher/` | the art of the launcher: its two icons (`Blood2.ico`, `Blood22.ico`), its two cursors (`Blood2.cur`, `Blood22.cur`), the pictures of its four pages for each game (`Blood2_GAME<n>.bmp`, `Blood2_GAME<n>_AO.bmp`) with their palettes (`Blood2_PALETTE_*.bin`), and the sounds of the four pages (`Blood2_WAVE_GAME<n>.bin`) | `BLOOD2.EXE` |

The source of the set is a retail binary: `BLOOD2.EXE`, the launcher that
*The Nightmare Levels* install over the one of Blood II. Monolith's source
release does not have the launcher. Our project
(`src/Blood2/Launcher/Blood2.rc`) includes the art from its `res\`
directory. The art is committed so that every build compiles a complete
launcher, also a build without the discs (`NODISCS=1`, the CI build).
Thus the launcher is the same in each build.

- Every build copies the files into the directory that the resource
  script includes from (`build/build.mk`: `src/Blood2/Launcher/res/`).
- `make art` writes them again from the retail binary (`build/art.py
  write`, with `ext/tools/rsrc2rc.py`).
- `make art-check`, and every build with the retail game, compares them
  with the retail binary, and fails if they are different.

Do not edit these files.
