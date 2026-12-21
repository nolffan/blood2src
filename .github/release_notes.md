<!--
The release text (.github/workflows/ci.yml, the job "release").
The job fills in {{TAG}}, {{ARCHIVE}} and {{REPO}}, and removes this comment.
-->
## Download

| File | What it is |
|---|---|
| `blood2src-{{ARCHIVE}}.tar.gz` | **This is what you want**: Blood II: The Chosen (2.1) and The Nightmare Levels, built from source. This is the modern build. |
| `blood2src-debug-{{ARCHIVE}}.tar.gz` | The same build with debug information. Use it to report bugs. |

**Work in progress.** The reconstruction is not complete. Expect bugs. [The progress table](https://github.com/{{REPO}}/blob/{{TAG}}/progress/README.md) gives how much of the build is byte-identical to the retail game, and [`MODERN.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/MODERN.md) gives the status of the modern build.

**How to install and play:** [`INSTALL.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/INSTALL.md) is the player guide. It gives all the steps, and the disc images that the installer accepts.

**No game data from the discs is included.** The archive includes an installer for each platform. The installer copies the data of the game from your own images of the two discs: *Blood II: The Chosen* (Europe) and *Blood II: The Chosen - The Nightmare Levels* (Europe), the redump dumps (a plain `.iso`, a raw `.bin`/`.cue`, or a `.zip` that holds one). It reads the images, but it does not run them.

## Install

**This is the full game, not a patch.** For a first installation, unpack it into a new, empty directory and run the installer. **To upgrade, unpack it over your installed game**, e.g. `tar xzf <archive> --strip-components=1 -C <game directory>`. Do not run the installer with your disc images again: the files from your discs, your saved games and your settings stay.

### Windows

1. Unpack the archive.
2. Drop the two disc images onto `windows-install.bat`.
3. Start `windows-run.bat` (*Blood II*) or `windows-run.bat nm` (*The Nightmare Levels*).

### Linux

There is no native Linux build. The game is a Windows program, and it runs under Wine or Proton.

```sh
tar xzf blood2src-{{ARCHIVE}}.tar.gz
cd blood2src-{{ARCHIVE}}
./linux-install.sh /path/to/blood2-disc.zip /path/to/nightmare-levels-disc.zip
./linux-run-blood2.sh       # Blood II: The Chosen
./linux-run-nm.sh           # The Nightmare Levels
```

### Mac

The game runs in CrossOver (or in another Wine for macOS).

1. Unpack the archive.
2. Put the two disc images in its folder.
3. Double-click `mac-install.command`.
4. In a CrossOver bottle, use Run Command to run `windows-run.bat` (or `windows-run.bat nm`).

## What the modern build changes

[`MODERN.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/MODERN.md) gives each change from the retail game, and the planned changes. [`RETAIL_BUGS.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/RETAIL_BUGS.md) gives the bugs of the retail game. [`LICENSE_NOTES.md`](https://github.com/{{REPO}}/blob/{{TAG}}/docs/LICENSE_NOTES.md) tells who owns which part.

## Testing

The game is a 32-bit Windows program. We test it on Linux with Wine. Windows and the Mac had less testing. Please report problems in the [issues](https://github.com/{{REPO}}/issues).
