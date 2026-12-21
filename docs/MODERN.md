# The modern build

`BLOOD2SRC_MODERN` is the project's define for everything that departs
from the retail game: bug fixes (`RETAIL_BUGS.md`), new features, and
open-source middleware in place of the proprietary libraries. It is set
only in the modern build (`make modern`, `make modern-debug`;
`build/variant.sh`, when package 3 adds them), never in the legacy build,
which stays the retail game as far as it can be rebuilt and is the only
build `make progress` scores. Every change goes behind
`#ifdef BLOOD2SRC_MODERN` with the retail code kept, unchanged, in the
`#else`. (`BLOOD2SRC_DEBUG` is the debug builds' logging and checks,
independent of it.)

This file is the inventory: what the modern build changes, what it could
change next, and what was looked at and left alone, and why. It follows
nolfsrc's modern build (`NOLFSRC_MODERN`) in its rules. Blood II's engine
is older than NOLF's (LithTech 1.0), so few of nolfsrc's changes carry
over as they are; the ideas do.

## Rules for this work

* **Reimplement, never copy.** Fan fixes and patches are a good source for
  *what* is wrong and *why*; their code is not copied here. The same goes
  for nolfsrc's fixes: the idea can carry over, but each change is made and
  checked here.
* **The original compiler.** The modern build uses the legacy build's
  toolchain (Visual C++ 5.0: `progress/COMPILERS.md`).
* **No disc check.** The modern build drops the launcher's and the game's
  disc checks.
* **Portable.** Nothing is written to the registry or to `APPDATA`:
  settings and saved games go beside the executable.

## Planned

To bring in once the game runs (each checked against Blood II's code
first; `docs/PLAN.md`, package 9):

* widescreen support with modern resolutions: menus, HUD and field of view
  at any aspect ratio, with an option to keep the cinematics at 4:3;
* borderless window fullscreen mode;
* an unlocked frame rate (above 60 fps), with limits of 60, 120, 144, 240
  and unlimited, and no effect on physics or animation, in multiplayer
  too;
* a field-of-view setting;
* up to 16x anisotropic filtering and up to 8x antialiasing (a modern
  renderer in place of `D3D.REN`'s Direct3D 6);
* raw mouse input;
* controllers through XInput, in place of DirectInput joysticks;
* open-source replacements for the proprietary libraries: Smacker
  (`SMACKW32.DLL`), Miles (`MSS32.DLL`, OpenMiles as in nolfsrc), and the
  Interactive Music Architecture runtime that `IMA.DLL` drives;
* restored multiplayer through a service such as OpenSpy, in place of the
  dead GameSpy master server (done: B-10, through 333networks, because
  OpenSpy is gone too);
* the launcher as `BLOOD2Launcher.exe`, and `BLOOD2.EXE` starting the game
  directly, as if "Launch Blood2" had been clicked (and a way to start The
  Nightmare Levels the same way); the launcher stays open after it starts
  the game (Steam remote play and overlay);
* 32-bit colour in place of the 16-bit defaults;
* settings (`autoexec.cfg`, the launcher's registry values) and saved
  games beside the executable, never in the registry or `APPDATA`.

## The engine's changes come from shogosrc

The engine and Monolith's libraries (`src/engine/`, `src/lithshared/`)
come from shogosrc (`docs/ENGINE.md`). Their modern changes are made one
time, in shogosrc, and come here with each synchronization. They test
`LITHTECH_MODERN` and `LITHTECH_DEBUG`; `build/variant.sh` sets these
with `BLOOD2SRC_MODERN` and `BLOOD2SRC_DEBUG`. The ids of these changes
(M-2, M-3, M-B01 and the next) are shogosrc's (its `docs/MODERN.md`), and
the comments in the shared files use them. The changes that only Blood II
has test `BLOOD2SRC_MODERN` and have ids of their own (B-1 and the next).

## Done

| Id | What | Files | From |
|---|---|---|---|
| M-2 | `LAUNCH.DLL` (`CLIENT.EXE -launch`) does not look for the disc | `src/engine/launch/launch.cpp` | shogosrc 34ca4ff |
| M-3 | `CRegMgr` keeps its values in `launcher.ini` beside the program, not in the registry. `CLIENT.EXE` makes its own directory the current directory, so `autoexec.cfg`, the saved games and the logs stay beside it (`-workingdir` can change it) | `src/lithshared/RegMgr/regmgr.cpp`, `regmgrfile.cpp`; `src/engine/client/client.cpp` | shogosrc 34ca4ff |
| M-B01 | `RangeScale` needs the six arguments that it reads (`RETAIL_BUGS.md`) | `src/engine/client/consolecommands.cpp` | shogosrc 34ca4ff |

M-3 covers every user of `CRegMgr` in the modern build: `LAUNCH.DLL`, and
the launcher (`BLOOD2.EXE`) and the autorun menu (`AUTORUN.EXE`), which
link `src/lithshared/RegMgr`. The launcher's own changes (its name, the
direct start, its disc check) and the dedicated servers' current
directory are Blood II's work and are not done yet.
### B-10: Internet play through a master server

**Why.** The retail dedicated servers (`BLOOD2SV.EXE`, `B2NMSRV.EXE`)
send a GameSpy heartbeat to `master0.gamespy.com`, and players found
Internet servers with GameSpy 3D. GameSpy closed its masters in 2014.
OpenSpy (`master.openspy.net`), which the references use (nolfsrc
M-P6-02, avp2src M-17, nolf2src M-E6, tron20src GS-1), is gone too: on
2026-12-21 no OpenSpy master host name resolves, and `www.openspy.net`
shows a shutdown page. **333networks** (`master.333networks.com`) is a
master server for the GameSpy "version 1" protocol that Blood II uses.
It knows Blood II (game name `blood2`) and checks the game key.

**Where the GameSpy code is.**

| Part | Retail | Our source |
|---|---|---|
| Heartbeat and queries | `GameSpyMgr.lib` (prebuilt, `Misc/`): `CGameSpyMgr`. `Init` names the master `master<location>.gamespy.com` and opens a query port (game port + 166). `Update` sends `\heartbeat\<game port>\gamename\blood2` to UDP 27900 each minute, through the game's sender | `src/Blood2/Misc/GameSpyMgr.h` (header only); the legacy build links the prebuilt library |
| The server's answers | `CMyGameSpyMgr` (`\info\`, `\rules\`, `\players\`) | `src/Blood2/Blood2Serv/MyGameSpyMgr.cpp` |
| Its use | `CGameServDlg::StartServer` (`Init` with `blood2`, `blood2 2.1` or `nightmares 1.0`, the key `jUOF0p`), `OnProcessNetPacket` (packets that start with `\`), `UpdateGameSpyMgr`; the wizard's "Communicate with GameSpy" (`UseGameSpy`) | `src/Blood2/Blood2Serv/GameServDlg.cpp`, `NetStart.cpp`, `CoolServ.rc` (`IDS_SPYGAMENAME`, `IDS_SPYGAMEKEY`, `IDS_SPYGAMEVER`, `IDS_SPYGAMEVER_AO`) |
| The engine | `ServerInterface::SendTo` (a UDP packet from the game port; it resolves a host name each time) and `ServerAppHandler::ProcessPacket` (each packet that the engine does not know) | `src/engine/server/server_interface.cpp`, `src/engine/shared/s_net.cpp`, `tcpdriver.cpp` |
| The client | No GameSpy code. The TCP/IP join dialog queries the typed addresses and the local network (`*`) with the engine's own query | `src/Blood2/ClientShellDLL/NetStart.cpp` (`NetDlg_SessionsTcpIp`, `NetStart_StartSessionQuery`), `IpMgr.cpp` |
| Game-hosted games | Not listed: the game DLLs (`Object.lto`, `CShell.dll`) have no GameSpy code, and the engine gives the client no hook for the unknown packets of its local server | -- |

The Nightmare Levels use the same game name and key as Blood II; only
`\gamever\` is different. Thus one list holds the servers of the two
games.

**What the modern build does.**

* **The dedicated servers** link our own `CGameSpyMgr`
  (`src/modern/gamespy/b10_gamespymgr.cpp`, compiled in
  `MyGameSpyMgr.cpp`) in place of `GameSpyMgr.lib` (`GameSpyMgr.h`
  names the library only in the legacy build). It has the same interface
  and does the same work, with these differences: the heartbeat goes to
  the master servers of the `MasterServer` setting (up to four, resolved
  once and again each 30 minutes); `\secure\` gets its `\validate\` first
  in the reply, and the challenge cannot overflow a buffer (RETAIL_BUGS.md);
  each reply leaves through the port that the query came in on, in
  packets of 1400 bytes or less; a key or a value cannot hold a
  backslash; when the server stops, each master gets
  `\statechanged\2`. The server writes `Master server: <hosts> (game name
  blood2, UDP port <port>)` to its console when the game starts.
* **The setting** of the dedicated servers: `-MasterServer <hosts>` on
  the command line, then the console variable `MasterServer` in the
  configuration file (`Blood2Sv.cfg`, `B2NmSrv.cfg`, or the `-CONFIG`
  file), then the default `master.333networks.com`. `<hosts>` is one host
  or more (`host` or `host:port`, separated by spaces or commas). `none`
  sends no heartbeat; the server still answers queries. The server saves
  the value in its configuration file. "Communicate with GameSpy" in the
  wizard must be on (it is on by default).
* **The client's TCP/IP join dialog** asks the master servers of the
  client's console variable `MasterServer` (empty: the default; `none`:
  no request) for the `blood2` servers, in a thread, when the dialog
  opens (`src/modern/gamespy/b10_masterlist.cpp`, compiled in
  `NetStart.cpp`). When the list comes, the dialog starts its query again
  with the typed addresses, the local network and the listed servers (256
  at most). The engine queries each server as it queries a typed
  address, and the dialog shows the servers that answer. The dialog
  waits for the thread when it closes.
* **The rules** of a server name the frag limit `fraglimit` (retail sent
  it as a second `timelimit`: RETAIL_BUGS.md).
* **`build/gamespy.py`**: `list [master] [game] [key]` asks a master for
  its list as the client does; `status <host:port>` sends `\status\` to a
  server; `stub` is a local master (heartbeat, challenge, validate,
  `\status\`, list) for tests without the Internet.

**The engine.** Nothing to change for the dedicated servers or the
client's list: the engine already sends the heartbeat from the game port
(`ServerInterface::SendTo`), gives the master's queries to the server
(`ProcessPacket`), and queries any address that the client gives it
(`StartQuery`). To list a game that a player hosts from the game (not a
dedicated server), shogosrc must add an engine change, behind
`LITHTECH_MODERN`: give the server shell (`ServerShellDE`) the packets of
the game port that the engine does not know (as
`CServerMgr::HandleUnknownPacket` gives them to the `ServerAppHandler` of
a dedicated server), and a `SendTo` to an address on the same socket
(`ServerDE`). The game code can then use `CGameSpyMgr` in `Object.lto`.
Shogo's `ShogoServ` links the same `GameSpyMgr.lib` and can use
`b10_gamespymgr.cpp` as it is.

**Tested** (2026-12-21, in the build container, under Wine):

* OpenSpy: no host name of OpenSpy's masters (`master.openspy.net`,
  `master0.openspy.net`, `blood2.master.openspy.net`, ...) resolves
  (NXDOMAIN). Thus OpenSpy's game list could not be asked for Blood II.
* 333networks: `build/gamespy.py list` with the key `jUOF0p` gets an
  empty list that ends with `\final\`; with a wrong key, the master
  closes the connection without `\final\`. Thus it knows `blood2` and
  checks the key. Its web page has a "Blood II Serverlist".
* `B10_Validate` (C, in a test program compiled with VC5) and
  `gamespy.py` give the same answers.
* A local master (`gamespy.py stub`) and the modern `BLOOD2SV.EXE` and
  `B2NMSRV.EXE` with `-MasterServer 127.0.0.1` (`build/servertest.sh`
  with `SERVERTEST_USEGAMESPY=1`): each server sent the heartbeat from
  its game port, its `\validate\` was correct, and it answered
  `\status\` (`gamever` `blood2 2.1` or `nightmares 1.0`, `fraglimit`).
  The console showed `Master server: 127.0.0.1 (game name blood2, UDP
  port 27888)`. The query port (27888 + 166) was open. The client's list
  code (`b10_masterlist.cpp` in a test program) got 0 servers before and
  the server after, also with a first master that does not answer.
* The public master: the modern `BLOOD2SV.EXE` with the default setting
  ran for 150 s. Within 45 s, `master.333networks.com` listed it (its
  public address and port 27888), to `gamespy.py list` and to the
  client's list code.
* `make test GAME=out/blood2-modern`: 4/4. `make progress` (the legacy
  build): 12,639 identical functions, as recorded; none new, none lost.

Not tested: a join through the dialog of the game (the client's list
code was tested in a test program, and the engine's query of the listed
addresses is the retail one); `\statechanged\2` (the tests stop the
server with `wineserver -k`, so the master removes the server only when
its entry expires).
