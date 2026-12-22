# Console commands

This file lists the console commands of Blood II and The Nightmare Levels
that are useful to a player: the engine's commands, the game's commands,
the cheat codes, and the command line. The console variables are in
[`VARIABLES.md`](VARIABLES.md). The planned changes of the modern build
are in [`MODERN.md`](MODERN.md).

Command names and variable names are not case-sensitive. Spaces separate
the arguments. Put quotes around an argument that has spaces. A semicolon
(`;`) separates two commands on one line. Cheat codes are different: they
are not console commands. Type them in the message line (section 6).

The source of each table is our source tree: `src/engine/` (the engine)
and `src/Blood2/` (Monolith's source release of the game code). The Nightmare
Levels is the same game code, compiled with `_ADDON` and `_ADD_ON`.

## Opening the console

| Build | How |
|---|---|
| Retail and legacy | The key to the left of `1` (virtual key 0xC0: the backquote and tilde key on a US keyboard) opens and closes the console. The engine does this in its window procedure (`src/engine/client/client.cpp`, `MainWndProc`), thus it works in the menus and in play. |
| Modern | There is no modern build yet. [`MODERN.md`](MODERN.md) lists what is planned. |

**The console key with Shift and Ctrl** (all builds). When the console is
closed, the engine can show the last lines of the console's text at the
top of the screen. `NumConsoleLines` sets the number of lines.

| Key | What it does |
|---|---|
| Console key | Opens or closes the console. When it closes, the engine clears the input buffers. |
| Shift + console key | Shows one more line of text when the console is closed (90 lines at most). |
| Ctrl + console key | Shows one line less. |
| Ctrl + Shift + console key | Shows no lines. |

The game sets `NumConsoleLines 0` when it starts and when it goes to the
menus. Thus, usually, no text shows when the console is closed.

**In the console** you can type each line that the engine's console
accepts: an engine command (section 1), a variable (`Name value`; `Name`
alone shows its value), `serv` and a server command (section 2), and a
game command (section 3: they exist after the game has started).

| Key | What it does |
|---|---|
| Enter | Writes the line to the console's text, adds it to the history, and runs it. |
| Up, Down | The lines that you typed before. |
| F8 | Makes a screenshot (also when the console is closed). `SSFile` sets the first part of the file name. |

While the console is open, the engine does not send keys or input to the
game.

**Special lines.** These come from the engine's parser
(`src/engine/shared/concommand.cpp`, `cc_HandleCommand3`):

- A line that starts with `$` starts or stops "LASM mode". In LASM mode,
  each line goes to the engine's LASM script machine, not to the parser.
  A line that starts with `#` runs as a usual line in LASM mode.
- `Name !` sets a number variable to the opposite (0 becomes 1, other
  values become 0). A variable that has no value becomes 1.
- `+Name value` sets the variable and marks it to save in `autoexec.cfg`.
  `-Name value` sets the variable and removes the mark.

**Other ways to give commands** (all builds):

- **The command line.** `+Name value` on the command line of `CLIENT.EXE`
  (or of `BLOOD2.EXE`, which gives its command line to `CLIENT.EXE`).
  Each `+Name` takes one argument: the next word. `++Name value` also keeps
  the variable in `autoexec.cfg`. Section 7 gives examples.
- **`autoexec.cfg`**, in the game directory. One command or variable on
  each line. `-config <file>` on the command line reads a different file.
- **The launcher's Advanced dialog** has a box for more command-line text.

The engine reads the configuration file and the command line two times
when it starts: first the variables only, then the commands only. This is
before the game DLL registers its commands. Thus only the engine's
commands (section 1) and the variables work there. The game's commands do
not exist yet.

When the game stops, the engine writes `autoexec.cfg` again (always this
name, also with `-config`). It writes only the variables that have the
save mark, the key bindings, and `ModelAdd` and `ModelDirAdd`. Thus it
removes commands that you write into it.

## 1. Engine client commands

The table `g_ClientConsoleCommands` (`src/engine/client/consolecommands.cpp`,
Client 0x4815f0) has 30 entries. `RenderCommand` and `RCom` are the same
command.

| Command | Arguments | What it does |
|---|---|---|
| `quit` | | Stops the game. |
| `World` | `<name>` | Starts a world through the engine, without the game's menus. The engine tries `<name>.dat`, then `worlds\<name>.dat`. Use `Load` (section 3) or `+runworld` (section 7) to start a level as the game does. |
| `TimeDemo` | `<name>` | Plays the demo file `<name>.rec` on the server and measures the time. Without a running game, the engine first starts a local server. |
| `serv` | `<command ...>` | Sends the rest of the line to the server's console (section 2). |
| `Set` | | Shows each console variable of the client and its value. |
| `ListCommands` | | Shows the engine's own commands. It does not show the game's commands. |
| `Bind` | `<device> <trigger> <action> [...]` | Binds a key or a button to one or more actions. It removes the old bindings of the trigger first. |
| `RangeBind` | `<device> <trigger> <low> <high> <action> [...]` | Binds ranges of an axis to actions. It removes the old bindings of the trigger first. |
| `Scale` | `<device> <trigger> <scale>` | Sets the scale of an axis. |
| `RangeScale` | `<device> <trigger> <scale> <min> <max> <precenter>` | Sets the scale and the range of an axis. Give all six arguments: the engine reads the sixth argument also when you give only five. |
| `AddAction` | `<name> <number>` | Makes an input action. |
| `EnableDevice` | `<device>` | Starts an input device. |
| `ListInputDevices` | | Lists the input devices. |
| `ShowInputDevices` | | Shows the input devices. |
| `ShowDeviceObjects` | `<device>` | Shows the objects (keys, buttons, axes) of an input device. |
| `SSFile` | `<name>` | The first part of the screenshots' file names (`Screenshot` at the start). F8 writes `<name><n>.bmp`. |
| `UpdateServer` | `0\|1` | `0` stops the update of the local server: the game world stops. |
| `RenderCommand`, `RCom` | `<args ...>` | Gives a command to the renderer. |
| `RestartRender` | `[renderer]` | Starts the renderer again. With an argument, it first sets `RenderDLL` to it. |
| `ResizeScreen` | `<width> <height>` | Changes the resolution. If the new resolution fails, the engine goes back to the old one. |
| `RestartConsole` | | Starts the console again. |
| `RebindTextures` | | Releases the textures. The engine loads them again. |
| `EnvMap` | `<texture>` | Sets the texture of the environment map. |
| `MasterPalette` | `[file]` | Sets the master palette. Without an argument, it clears it. |
| `SoftSky` | `[name]` | Sets the six sky textures of the software renderer: `<name>_lf.dtx`, `_rt`, `_dn`, `_up`, `_bk`, `_fr`. Without an argument, it clears them. |
| `ModelAdd` | `<r> <g> <b>` | Light that the engine adds to each model, each value 0 to 250. `autoexec.cfg` keeps it. |
| `ModelDirAdd` | `<r> <g> <b>` | Directional light that the engine adds to each model, each value 0 to 250. `autoexec.cfg` keeps it. |
| `HeapCompact` | | Compacts the memory heap. |
| `BlastServer` | | Does nothing. |

The game itself runs some of these commands. At the start of each level,
it sets `ModelAdd`, `ModelDirAdd`, `EnvMap` and `SoftSky` from the level's
values (`VARIABLES.md`, section 5).

## 2. Engine server commands

These commands run on the server. In single player, or when you are the
host, type `serv <command>` in the console. The dedicated server
(`Blood2Sv.exe`; `B2NmSrv.exe` for The Nightmare Levels) runs each line of
its console box on its console.

The table `g_ServerConsoleCommands` (`src/engine/shared/s_concommand.cpp`)
has 10 entries.

| Command | Arguments | What it does |
|---|---|---|
| `world` | `<name> [0]` | Starts a world on the server. `0` as the second argument changes the start flags (3 becomes 2). |
| `PlayDemo` | `<name>` | Plays the demo file `<name>.rec`. |
| `timedemo` | `<name>` | Plays the demo file `<name>.rec` and measures the time. |
| `SpawnObject` | `<class> ["props"]` | Makes an object of the class 200 units above the first player. |
| `objectinfo` | | Counts the objects of each class, the active objects, and their memory. |
| `ShowGameVars` | | Shows each console variable of the server. |
| `ShowUsedFiles` | | Lists each file that the server opened. |
| `Portal` | `<name> <flags>` | Sets the flags of a named portal. |
| `DisableWMPhysics` | | Gives box physics to each object. |
| `ExhaustMemory` | | Does nothing. |

A line on the server's console that is not a command sets or shows a
server variable (`VARIABLES.md`, section 4). The server sends each changed
variable to the clients.

## 3. Game commands

The game's client shell registers these console programs when the engine
has started (`src/Blood2/ClientShellDLL/BloodClientShell.cpp`,
`RegisterConsoleProgram`). Blood II and The Nightmare Levels have the same
six commands.

| Command | Arguments | What it does |
|---|---|---|
| `Load` | `<level>` | Starts a level. In a level, it goes to the new level. In the menus, it starts a new custom game at medium difficulty. |
| `NextLevel` | | Multiplayer only: the host goes to the next level. Other players get "Only the host can change levels". In single player you also get this message, because the game sets its host flag only when it hosts a multiplayer game. |
| `FragSelf` | | Kills your player (a message to the server). |
| `Connect` | `<address>` | Joins a multiplayer game at a TCP/IP address. `*` searches the local network. |
| `InitSound` | | Starts the sound again. |
| `LeakFile` | `<file>` | Development: reads a file of lines (six numbers on each line) and shows them as a line system. Give a file name. |

## 4. Modern-build commands

The modern build has no new console commands yet. It has new variables
(`VARIABLES.md`, "Modern build") and one new option of the dedicated
servers (section 7). [`MODERN.md`](MODERN.md) lists what is planned.

The XInput pad (M-17, B-5) is the device `##gamepad`. The retail
commands `EnableDevice` and `RangeBind` operate on it, as on a
joystick. Its objects have names such as `A Button`, `Right Trigger`
and `Left Stick X` (the sticks give -1000 to 1000). The game writes its
default bindings one time (`PadLayout`), and `autoexec.cfg` keeps them.
Examples: `rangebind "##gamepad" "Right Trigger" 0 0 "Fire"`,
`rangebind "##gamepad" "Left Stick Y" -1000 -320 "Forward" 320 1000
"Backward"`.

The keyboard and the mouse are the devices `##keyboard` and `##mouse`;
a key is `##` and its DirectInput code (W is `##17`), the wheel is
`##z-axis`. The modern build sets the W, A, S, D bindings one time
(B-7, `KeyLayout`). Examples: `rangebind "##keyboard" "##17" 0 0
"Forward"`, `rangebind "##mouse" "##z-axis" -1000000 -1 "NextWeapon" 1
1000000 "PrevWeapon"`.

## 5. Console variables

[`VARIABLES.md`](VARIABLES.md) lists the engine's variables and the game's
variables.

## 6. Cheat codes

Type a cheat code in the message line. The "Message" action of the
keyboard controls opens the message line in play. Push Enter. The cheat
manager (`src/Blood2/ClientShellDLL/MessageMgr.cpp`, `CCheatMgr::Check`)
changes the text to upper case, so the case is not important. Each code
starts with `mp`. A known code does not go to the other players as a
message. You cannot type a cheat code in the console.

The game keeps the codes encrypted in `s_CheatInfo`: each character is the
character of the code plus 13. `CCheatMgr::Decrypt` removes the 13 when the
game starts. The table below gives the decrypted codes. Monolith's source
also has a decrypted table (`ENCRYPT_CHEATS` 0). The game does not use
it, and one of its codes is different (`HOTNURSE`, not `REALLYNICENURSE`).

The cheats work only in single player. The client and the server both
stop each cheat in a multiplayer game. Blood II has 46 codes. The
Nightmare Levels has 48: it adds `mpcombatshotgun` and `mpflayer`.

Columns: **Blood II** and **Nightmare** tell if the code does something
in that game.

| Code | What it does | Blood II | Nightmare |
|---|---|---|---|
| `mpgod` | God mode on and off. | yes | yes |
| `mpkfa` | Full ammunition, and these weapons: Beretta, submachine gun, shotgun, assault rifle, life leech, tesla cannon, orb, voodoo doll, death ray, minigun, napalm cannon, sniper rifle. | yes | yes |
| `mpbeansofcoolness` | Full ammunition, and these weapons: Beretta, flare gun, howitzer, singularity, bug spray, sniper rifle, napalm cannon, minigun, death ray, voodoo doll, orb. | yes | yes |
| `mpammo` | Full ammunition. | yes | yes |
| `mphealthy` | Full health. A dead player comes back to life. | yes | yes |
| `mpclip` | Spectator mode on and off. | yes | yes |
| `mpwhereami` | Shows your position on the screen, on and off. | yes | yes |
| `mpkillemall` | Sends the message `KILL` to each AI (the `AI_Mgr` class) and to the objects named `mime`. | yes | yes |
| `mpspeedup` | Speed attribute plus 1 (after 5, back to 1). | yes | yes |
| `mpstronger` | Strength attribute plus 1 (after 5, back to 1). The maximum health changes with it. | yes | yes |
| `mpcaleb`, `mpophelia`, `mpishmael`, `mpgabby` | Changes your character. | yes | yes |
| `mpgoshopping` | The inventory items: medkit, flashlight, night goggles, the eye, binoculars. | yes | yes |
| `mpnicenurse` | A health power-up. | yes | yes |
| `mpreallynicenurse` | A mega health power-up. | yes | yes |
| `mpward` | A ward power-up. | yes | yes |
| `mpnewcroward` | A necroward power-up. | yes | yes |
| `mpcarbonfiber` | An invulnerability power-up. | yes | yes |
| `mptakeoffshoes` | A stealth power-up. | yes | yes |
| `mpherkermur` | An anger power-up. | yes | yes |
| `mpfollowme` | Third-person (chase) view on and off. | yes | yes |
| `mpberetta`, `mpsubmachinegun`, `mpflaregun`, `mpshotgun`, `mpsniperrifle`, `mphowitzer`, `mpnapalmcannon`, `mpsingularity`, `mpassaultrifle`, `mpbugbuster`, `mpminigun`, `mplaserrifle`, `mpteslacannon`, `mpvoodoo`, `mptheorb`, `mplifeleech` | One weapon, in the current weapon slot. In the order of the codes: weapons 1 to 16 of `SharedDefs.h` (`mpbugbuster` is the bug spray, `mplaserrifle` the death ray). | yes | yes |
| `mpchosenknife` | One weapon: weapon 17 (`WEAP_MELEE`). | no | yes |
| `mpcombatshotgun` | One weapon: the combat shotgun. | (no code) | yes |
| `mpflayer` | One weapon: the flayer. | (no code) | yes |
| `mphideme` | Shows "Where did I go??." only. The server code is commented out. | no | no |
| `mpbeefcake` | Shows "Beefcake! BEEFCAKE!" only. The server code is commented out. | no | no |
| `mpgoble`, `mpscorpio`, `mptotaro` | Show a message about a developer only. | no | no |
| `mpsuperzug` | Only in the demo build (`_DEMO`): goes to the second demo level. | no | no |

**`mpchosenknife` in Blood II.** The weapon codes are the codes from
`CHEAT_FIRSTWEAPON` to `CHEAT_LASTWEAPON` (`src/Blood2/Shared/SharedDefs.h`).
In Blood II, `CHEAT_LASTWEAPON` is `CHEAT_LIFELEECH`. Thus the cheat
manager knows `mpchosenknife`, but does nothing with it. In The Nightmare
Levels, `CHEAT_LASTWEAPON` is `CHEAT_FLAYER`, and the code gives weapon 17.
The modern build gives the knife in Blood II too (`MODERN.md`, B-B04).

## 7. The command line

`BLOOD2.EXE` is the launcher. It starts `CLIENT.EXE` with the resource
files (`-rez`), the launcher's settings (as `+Name value` and
`++Name value`), and its own command line. Hold Shift when the launcher
starts the game: the launcher then shows the full command line first.

**Options of `BLOOD2.EXE`** (`src/Blood2/Launcher/launcher.cpp`):

| Option | What it does |
|---|---|
| `-gogame` | Starts the game without the launcher's window. |
| `-gomulti` | Starts a multiplayer game without the launcher's window. A command line with `connect` in it does the same. |
| `-goaddon` | Uses The Nightmare Levels. |
| `-goreg` | Uses Blood II. |

**Options of `CLIENT.EXE`** (`src/engine/client/client.cpp`):

| Option | What it does |
|---|---|
| `-rez <file or folder>` | Adds a resource file or a folder. Give it more than one time for more resources. |
| `-config <file>` | Reads this file in place of `autoexec.cfg`. |
| `-workingdir <folder>` | Changes the current folder first. |
| `-windowtitle <text>` | The title of the window. |
| `-noinput` | Starts the engine without input. |
| `+Name value` | Sets a variable or runs an engine command (one argument). |
| `++Name value` | Sets a variable and keeps it in `autoexec.cfg`. |

Examples:

```sh
BLOOD2.EXE -gogame +runworld <world>          # start a level as a custom game
BLOOD2.EXE -gogame +DisableMovies 1 +DisableMusic 1
BLOOD2.EXE -gogame ++ErrorLog 1               # write the console's text to error.log
BLOOD2.EXE -gomulti +Connect <address>        # join a multiplayer game
```

`+runworld <world>` starts a new custom game on the world at medium
difficulty, without the logo movies. `+Connect <address>`, `+ConnectPlr
<address>` and `+NetHost 1` go to the multiplayer set-up at the start
(`VARIABLES.md`, section 3).

**Options of the dedicated servers** (`BLOOD2SV.EXE`, `B2NMSRV.EXE`;
`src/Blood2/Blood2Serv/CoolServ.cpp`, `GameServDlg.cpp`):

| Option | What it does |
|---|---|
| `-GO` | Starts the game with the saved settings, without the wizard. Shift at the start does the opposite. |
| `-CONFIG <file>` | The configuration file (default `Blood2Sv.cfg` or `B2NmSrv.cfg`). |
| `-EMPTYEXIT` | Stops the server when the last player leaves. |
| `-DLL <file>` | The engine's server DLL (default `server.dll`). |
| `-MasterServer <hosts>` | Modern build only (`MODERN.md` B-10): the master servers of the heartbeat (`VARIABLES.md`, "Modern build"). `none`: no heartbeat. |
