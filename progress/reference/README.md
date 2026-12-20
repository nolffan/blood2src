# Monolith's prebuilt binaries

These files came with Monolith's *Blood II* source release (version 2.1,
April 1999; `docs/PLAN.md`, "What there is"). Nothing in them has been
changed. `SHA256SUMS` gives the SHA-256 of each file.

| File | What it is |
|---|---|
| `Misc/StdLith.lib` | The LithTech standard library (lists, memory, file I/O). Compiled with Visual C++ 6.0 (cl 12.00.8168). |
| `Misc/LTGUIMgr.lib` | The menu control library (`LTGUI*` controls). |
| `Misc/GameSpyMgr.lib` | The GameSpy reporting code of the game and the dedicated server. |
| `Misc/BareList.lib` | The `BareList` list class. |
| `softdib.ren` | A LithTech 1.0 software renderer that draws to a DIB. The release gives it as a debugging aid. |

The release had the four libraries in `Misc/`, beside their headers. The
game DLLs and the dedicated server link them, and the release has no
source for them. The build copies them into `src/Blood2/Misc/` before it
links (`docs/PLAN.md`, package 4).

The retail binaries did not link these copies as they are:
`StdLith.lib` is a Visual C++ 6.0 build from March 1999, and the retail
game DLLs are Visual C++ 5.0 builds from February 1999. Thus the code of
each library must be compared with the retail code that the game DLLs
contain, and rebuilt from that code where it is different.

`softdib.ren` is not built and not run. It is a second example of the
renderer interface of the engine (`D3D.REN`, `SOFT.REN`; package 5).

Their licence is the licence of the source release
(`src/MONOLITH-EULA.txt`; `docs/LICENSE_NOTES.md`).
