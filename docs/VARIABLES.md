# Console variables

This file lists the console variables of Blood II and The Nightmare
Levels: the engine's variables, the renderer's variables, and the
variables that the game reads and writes. Commands, the cheat codes and
the command line are in [`CONSOLE.md`](CONSOLE.md).

The source of each table is our source tree: `src/engine/` (the engine)
and `src/Blood2/` (Monolith's source release of the game code). "No code
reads it" means that no code in our source reads the value.

## How variables work

- **Setting one.** Type `Name value` in the console, put the same line in
  `autoexec.cfg` (in the game directory), or give `+Name value` on the
  command line. `Name` alone in the console shows the value. `Set` shows
  all the client's variables.
- **Names are not case-sensitive.** `MaxFPS` and `maxfps` are the same
  variable.
- **Any name makes a variable.** The console makes a new variable for each
  name that it does not know. Thus a spelling error makes a new variable,
  and there is no error message.
- **Values are text.** The engine keeps each value as text and as a
  number. A program that reads the variable as a number gets 0 for text.
- **The engine's variables.** The engine has a table of 70 names
  (`g_EngineVars`, `src/engine/shared/engine_vars.cpp`). When a line sets
  one of these names, the engine also copies the value into its own global
  variable (section 1). The client and the server use the same table.
- **Saving.** When the game stops, the engine writes `autoexec.cfg` again.
  It writes each variable that has the save mark. Each variable in
  `autoexec.cfg` gets the save mark. `+Name value` in the console (or
  `++Name value` on the command line) also gives the mark. `-Name value`
  removes it. The game uses `+Name` for most of its settings.
- **The menus and the launcher.** The game's options menus and the
  launcher (`BLOOD2.EXE`) set many of these variables. The tables name
  the menu or the launcher dialog where there is one.
- **Defaults.** "(none)" means that the variable does not exist until a
  file, the command line, a menu or the launcher sets it. "(off)" means
  that the game then uses off.
- **Server variables.** The server has its own variables. In single player
  or as the host, type `serv Name value`. The server sends each changed
  variable to the clients. The game reads them as server variables
  (sections 4 and 5).

## 1. Engine variables

These are the 70 names of the table `g_EngineVars` (Client 0x482800). The
default is the value in `engine_vars.cpp` before a configuration file sets
it.

### Display and rendering

| Variable | Default | What it does |
|---|---|---|
| `ScreenWidth`, `ScreenHeight` | 640, 480 | The resolution that the renderer starts with. The Display menu and the launcher set them. |
| `BitDepth` | 16 | No code reads it. The engine always asks the renderer for 16 bits. |
| `Software` | 0 | No code reads it. |
| `FarZ` | 10000 | The far clip distance of the scene. The game sets it from the level (`FarZ`, section 5). |
| `LODScale` | 1 | No engine code reads this copy. The renderer reads its own variable `LodScale` (the same name: section 2). |
| `LightTableRes` | 350 | The cell size of a world's light table. |
| `MasterPaletteMode` | 2 | How the engine sets the master palette when a world loads (2: the engine clears it). The renderer also reads this name. |
| `FullLightScale` | 0 | 1: the global light scale is always 1, 1, 1. |
| `ForceClear` | 0 | 1: each screen clear of the game also clears the screen. |
| `ModelTransitionMS` | 200 | The time of the blend between two model animations, in milliseconds. |
| `MaxFPS` | 0 | The maximum frames each second (10 to 200); 0 is no limit. The game sets `maxfps 0` when you start a new single-player game and when you load a saved game. The multiplayer dialog sets it (`NetFpsLimit`, `NetLimitFps`). |
| `NullRender` | 0 | 1: the engine does not draw, and the renderer does not start. For tests. |

### Sound and music

| Variable | Default | What it does |
|---|---|---|
| `SoundEnable` | 1 | 0: no sound. The Sound menu sets it. |
| `MusicEnable` | 1 | 0: no music. The Sound menu sets it. |
| `DebugNumSounds` | 0 | 1: shows the number of sounds that play and that you hear, each frame. |
| `DebugSound` | 0 | No code reads it. |

### Input

| Variable | Default | What it does |
|---|---|---|
| `JoystickDisable` | 0 | 1: the engine ignores the joystick devices. The game sets it with `UseJoystick` (section 3). |
| `InputRate` | 0 | A time value of the input code (in the calculation of the rate of an input trigger). The Mouse menu sets it. |
| `InputDebug` | 0 | 1: the input code writes debug messages. |

### Console and logs

| Variable | Default | What it does |
|---|---|---|
| `NumConsoleLines` | 6 | The lines of console text that show when the console is closed (0 to 90). The game sets 0. |
| `ForceConsole` | 0 | 1: the engine draws the full console on each frame. |
| `TraceConsole` | 0 | 1: the engine also sends each console line to the debugger. |
| `ErrorLog` | 0 | 1: the engine writes each console line to `error.log` (`ErrorLogFile` sets a different name: section 2). Set it in `autoexec.cfg` or on the command line: the engine opens the file when it starts. |
| `AlwaysFlushLog` | 0 | 1: the engine writes the log to disk after each line. |
| `ShowFrameRate` | 0 | 1: shows the frames each second. |
| `ShowRunningTime` | 0 | 1: shows the time since the engine started, each frame. |
| `ShowTickCounts` | 0 | Shows timing counters (values 1 to 5 show more). |
| `ShowMemStats` | 0 | 1: shows the memory use each frame. 2 shows more. |
| `ShowFileAccess` | 0 | Shows the files that the engine opens (values 1 to 4 show more). |
| `DebugLevel` | 0 | The level of the engine's debug messages (1, 2, 3; more than 10 for input). |
| `DebugStrings` | 0 | 1: the string manager writes debug messages. |

### Network

| Variable | Default | What it does |
|---|---|---|
| `IP` | (empty) | The address that the TCP/IP driver gives as its own address. |
| `BindIP` | (empty) | The address that the TCP/IP driver binds its socket to. |
| `UpdateRate` | 10 | The network update rate, in updates each second. The multiplayer dialog sets it. |
| `SendBandwidth` | 0 | The maximum send rate, in bytes each second; 0 is no limit. |
| `Prediction` | 0 | 1: client-side prediction. The game sets `Prediction 1` when it starts. |
| `AllowTimeout` | 1 | 1: a connection can time out. |
| `AckTimeout` | 1.5 | The time-out of an acknowledgement, in seconds. |
| `ConnTroubleCount`, `ConnTroubleCount2`, `ConnTroubleCount3` | 50, 70, 50 | The number of queued packets after which the server, the network manager and the client find a connection in trouble. |
| `SCompressPackets` | 1 | 1: the server compresses its packets. |
| `DelimitPackets` | 1 | A packet option of the server. |
| `CacheFiles` | 1 | 0: the server does not cache the files that the game asks it to cache. |
| `LatencySim` | 0 | Adds this delay to the packets, to test lag. |
| `DropRate` | 0 | Drops this percent of the packets, to test packet loss. |
| `ForceRemote` | 0 | 1: the local connection acts as a remote connection. For tests. |
| `ShowConnStats` | 0 | 1: shows the statistics of the connections. |
| `ShowThruput` | 0 | 1: shows network throughput messages. |
| `ShowPing` | 0 | No code reads it. |
| `ShowCompression` | 0 | 1: the server shows its compression ratios. |
| `MeasurePackets`, `STracePackets` | 0 | Packet measurement and packet trace of the server. For tests. |
| `DebugPackets` | 0 | The client's packet debug messages (1, 2, more than 3). |
| `IPDebug` | 0 | The TCP/IP driver's debug messages (2 shows more). |
| `TransportDebug` | 0 | The level of the transport's debug messages. |
| `LocalDebug` | 0 | 1: the transport's debug messages also for the local connection. |
| `IPDevice` | 0 | No code reads it. |

### Server and game world

| Variable | Default | What it does |
|---|---|---|
| `TimeScale` | 1 | The speed of the server's time. 0.5 is half speed. |
| `AutoDeactivate` | 0 | 1: the server stops objects that no player can see. The game sets it to 1 at the start of each level (`serv autodeactivate 1`). |
| `ShowGameTime` | 0 | 1: the server shows its game time. |
| `ShowClassTicks`, `ShowSphereFindTicks` | 0 | The server shows timing of the object classes and of the sphere finds. |
| `DebugMaxDims` | 3000 | The server writes a message when an object gets dimensions larger than this. |
| `DebugMaxPos` | 0 | When more than 0: the server checks the positions of moving objects against this distance. |
| `DoExtraObjectStuff` | 0 | No code reads it. |

### Process

| Variable | Default | What it does |
|---|---|---|
| `HighPriority` | 0 | 1: the engine gives the game process high priority. |
| `ClientSleepMS` | 0 | The client sleeps this many milliseconds each frame. |
| `Name` | (none) | The engine keeps a pointer to this variable. No engine code reads it. The multiplayer set-up reads `Name` for the player name (section 3). |

## 2. Other engine variables

The engine and the renderers also read these names. They are not in the
table of section 1.

| Variable | Default | What it does |
|---|---|---|
| `RenderDLL` | `d3d.ren` | The renderer DLL. The renderer sets it when it starts. The Display menu and the launcher save it. |
| `CardDesc` | (empty) | The name of the video device that the renderer uses. |
| `Version` | `27.1` | The engine sets it when it starts. |
| `AlwaysFocused` | (none) | 1: the local server updates as usual also when the window does not have the focus. |
| `ConsoleFont` | (none) | The resource number of the console's font in the executable. |
| `ErrorLogFile` | `error.log` | The file name for `ErrorLog`. |
| `Windowed` | (none) | Both renderers read it when they start. |
| `SysMem` | (none) | Both renderers read it when they start. |
| `PixelDouble`, `D3DMMX`, `D3DRGB` | (none) | The software renderer (`soft.ren`) reads them when it starts. |

**The renderer's table.** `d3d.ren` has a table of 95 variables
(`g_ConVars`, `src/engine/d3d/common_stuff.cpp`). The software renderer has
its own table (`src/engine/soft/common_stuff.cpp`). When the renderer
starts, it makes each variable that does not exist yet, with its default.
This file does not describe them one by one. The names in `d3d.ren` are:

`DrawGuns`, `ColorScale`, `TintModels`, `SoftBrightScale`, `Saturate`,
`Bilinear`, `EnvMapEnable`, `Texture4444`, `FixTJunc`, `ModelDist1`,
`ModelDist2`, `ModelDist3`, `LightSaturate`, `FilterOptimized`, `ShowPVS`,
`OptimizeSurfaces`, `BrightRamps`, `MasterPaletteMode`, `ShowSkySplits`,
`WarbleSpeed`, `WarbleScale`, `EnvMapAll`, `EnvPanSpeed`, `EnvScale`,
`DrawWorld`, `ShadowZRange`, `CloudMapLight`, `SkyScale`, `Gamma`,
`GroupOffset0` to `GroupOffset9`, `TripleBuffer`, `MipmapDist`,
`UseDX6Commands`, `ClearScreen`, `InvertHack`, `Force1Pass`,
`LightAddPoly`, `ModelWarble`, `CoolFog`, `MMXRast`, `RGBRast`, `RefRast`,
`Force2Pass`, `FogEnable`, `FogR`, `FogG`, `FogB`, `FogNearZ`, `FogFarZ`,
`SkyFogNearZ`, `SkyFogFarZ`, `MipmapOffset`, `LockPVS`, `DrawEnable`,
`ShowFullbriteModels`, `ShowTextureUpload`, `BumpMap`, `DrawSky`,
`TextureModels`, `ShowFillInfo`, `DrawAll`, `DrawSprites`,
`DrawPolyGrids`, `DrawParticles`, `DrawModels`, `DrawLineSystems`,
`ShowSplits`, `ShadowLight`, `DynamicLight`, `FastLight`, `LightModels`,
`ModelFullbrite`, `ShowTextureCounts`, `ShadowLodOffset`,
`MaxModelShadows`, `LodScale`, `LodOffset`, `Wireframe`, `ModelBoxes`,
`MipmapBias`, `RenderDebug`, `ShowPolyCounts`, `LightMap`, `DrawFlat`,
`LightmapsOnly`, `Dither`.

The game sets some of them: the fog variables and `FogEnable` from the
level and from water and other volumes, `EnvMapEnable` (only at high
detail), `ModelWarble`, `WarbleSpeed` and `WarbleScale`, and the variables
of the launcher's advanced options (section 3).

## 3. Game variables

The game's client shell (`src/Blood2/ClientShellDLL/`) reads and writes
these variables. Blood II and The Nightmare Levels use the same names.

### Sound

| Variable | Default | What it does |
|---|---|---|
| `SoundVolume` | 35 | The sound volume. The Sound menu sets it. |
| `MusicVolume` | 35 | The music volume. The Sound menu sets it. |
| `Sound16bit` | (none) | 0: the engine converts 16-bit sounds to 8 bits. The Sound menu sets it. |
| `MusicType` | `ima` | `cdaudio`: music from the CD. Other values, or no value: the IMA music. |
| `3DSoundProvider` | (none) | The number of the 3D sound provider. The launcher's Sound dialog sets it. |
| `3DSoundProviderName` | (none) | The name of the 3D sound provider, when the number is not known. |
| `Max3DVoices` | 16 | The maximum 3D sound voices. |
| `MaxSWVoices` | 32 | The maximum software sound voices. |
| `ReverbLevel` | 1 | The volume of the reverb. |
| `MinStreamTime` | 0.5 | The sound stream time, in seconds (0.2 to 1.5). |

### Controls

| Variable | Default | What it does |
|---|---|---|
| `MouseSensitivity` | 1.5 | The mouse sensitivity. The game sets the `Scale` of the mouse axes from it. The Mouse menu sets it. |
| `MouseInvertYAxis` | (off) | 1: the mouse's up looks down. The Mouse menu sets it. |
| `MouseLook` | (off) | 1: mouse look. The Mouse menu sets it. |
| `LookSpring` | (off) | 1: look spring. The Mouse menu sets it. |
| `UseWheel` | (none) | 1: the mouse wheel selects the next and the previous weapon. The Mouse menu sets it and changes the wheel's binding. |
| `KeyboardTurnRate` | 1 | The turn rate of the keys. |
| `RunLock` | (off) | 1: always run. The run lock control sets it. |
| `Crosshair` | (off) | 1: shows the crosshair. The crosshair control sets it. |
| `CrosshairNum` | (none) | The crosshair image (0 to 41). Shift and the crosshair control select the next one. |
| `UseJoystick` | (off) | 1: use the joystick. The game also sets `JoystickDisable` to the opposite. |
| `UsePovHat` | (none) | The Joystick menu reads and sets it. |
| `JoystickMenuDisabled` | (none) | 1: the Joystick menu does not open. |
| `AxisYaw`, `AxisPitch`, `AxisLeftRight`, `AxisForwardBackward` | (none) | The joystick axes. The bindings of the Joystick menu set them. |
| `AxisYawDeadZone`, `AxisPitchDeadZone`, `AxisLeftRightDeadZone`, `AxisForwardBackwardDeadZone` | 0.10 | The dead zones of the joystick axes. |
| `FixedAxisPitch` | (none) | 1: the pitch axis sets the view angle, not the turn rate. |

### Display and detail

| Variable | Default | What it does |
|---|---|---|
| `GlobalDetail` | (none) | 0 low, 1 medium, 2 high. The game then reads `detaillo.cfg`, `detailmd.cfg` or `detailhi.cfg`. The Display menu and the launcher set it. |
| `ExplosionsDetail` | (none) | 2 or more: the full explosion effects. |
| `ObjectParticles` | (none) | 2 or more: the full particle effects of objects. |
| `ScreenDepth` | (none) | The Display menu and the launcher save it. No code in our source reads it. |
| `Renderer` | (none) | The launcher saves it. |
| `EnableRetailLevels` | (none) | 1: the Custom Level menu also lists the game's own levels (`Worlds`, `Worlds\Test`, `Worlds\Multi`; The Nightmare Levels also `Worlds_ao` and `Worlds_ao\Multi_ao`). |

### The launcher's advanced options

The launcher's Advanced dialog gives these on the command line. The game
reads them when it starts, and then sets the renderer's variable or the
engine's variable.

| Variable | The game then sets |
|---|---|
| `DisableSound` | `SoundEnable 0` |
| `DisableMusic` | `MusicEnable 0` |
| `DisableMovies` | No movies. |
| `DisableJoystick` | `JoystickDisable 1` |
| `DisableLightMap` | `LightMap 0` |
| `DisableFog` | `FogEnable 0` |
| `DisableLines` | `DrawLineSystems 0` |
| `DisableModelFB` | `ModelFullBrite 0` |
| `DisableDx6Cmds` | `UseDX6Commands 0` |
| `EnableOptSurf` | `OptimizeSurfaces 1` |
| `EnableTripBuf` | `TripleBuffer 1` |
| `EnableTJuncs` | `FixTJunc 1` |
| `EnablePixDub` | `PixelDouble 1` |
| `EnableMultiTex` | `Force1Pass 1` |
| `EnableMipSharp` | Nothing: the game does not read it. |

"Restore defaults" in the same dialog gives `-config defaults.cfg`.

### Start-up and multiplayer

| Variable | Default | What it does |
|---|---|---|
| `runworld` | (none) | Starts a new custom game on this world at medium difficulty, without the menus and the logo movies. |
| `Multiplayer` | (none) | 1: the multiplayer set-up starts at once. The launcher gives `+multiplayer 1` or `+multiplayer 0`. |
| `Connect` | (none) | Joins a game at this TCP/IP address (`*`: the local network). |
| `ConnectPlr` | (none) | As `Connect`, but the player set-up comes first. |
| `NetHost` | (none) | 1: hosts a TCP/IP game at once. |
| `NetPort` | (none) | The port for `NetHost` (0 to 65534). |
| `LastHostPort` | (none) | The port of the last hosted game. |
| `Name`, `NetPlayerName` | (none) | The player name. |
| `NetConfigFile` | `caleb.b2c` | The player's character file. |
| `NetSessionName` | (none) | The name of the hosted game. |
| `NetGameType`, `NetGameEnd`, `NetEndFrags`, `NetEndTime`, `NetMaxPlayers`, `NetTeam` | (dialog) | The game type and the end of the game: 25 frags and 15 minutes when not set; 16 players. |
| `NetFpsLimit`, `NetLimitFps` | (dialog) | The frame limit of a multiplayer game. The game sets `MaxFps` from them. |
| `NetService`, `NetJoinHost`, `NetJoinRetry`, `NetSaveLevels`, `NetNumLevels` | (dialog) | Other settings of the multiplayer dialogs. |
| `NetAmmoLevel`, `NetAmmoRespawn`, `NetArmorLevel`, `NetArmorRespawn`, `NetHealthLevel`, `NetHealthRespawn`, `NetPowerupsLevel`, `NetPowerupsRespawn`, `NetHealingRate`, `NetFallDamage`, `NetFriendlyFire`, `NetNegTeamFrags`, `NetOnlyFlagScores`, `NetOnlyGoalScores`, `NetUseTeamSize`, `NetFlagValue`, `NetGoalValue`, `NetSocBallSkin` | (dialog) | The host's game options. |
| `DontDisplayNoSessions`, `DontDisplaySettingsDialog`, `HaveSettingInfo` | 0 | The dialogs that the multiplayer set-up does not show again. |
| `NumRuns` | 0 | The game adds 1 each time it starts. |

## 4. Server variables of the game

The game's server code (`src/Blood2/ObjectDLL/`) reads these server
variables. Set them on the server's console, or with `serv Name value`.

| Variable | Default | What it does |
|---|---|---|
| `Say` | (empty) | Each text that you put in it goes to all players as "HOST: text". Then the server clears it. |
| `LeashLen` | 450 | The player's leash length. The server sends it to the client. |
| `DebugCutScene` | (none) | 1: the cut-scene cameras and path points are visible. Development. |
| `playerpos` | 0 | Development (a test for a "ghost player" bug): more than 0 changes the network flags of the player object. |
| `GlobalDetail` | (none) | The civilian AI reads it. |

The game also keeps its state in server variables that start with
`GAME_` (`GAME_DOAUTOSAVE`, `GAME_REVISITING`, `GAME_RESTORING`,
`GAME_GOTOSTARTPOINT`, `GAME_WORLDNAME`, `GAME_DIFFICULTY`,
`GAME_GAMETYPE`). Do not change them.

## 5. Level variables

Each level has a `WorldProperties` object
(`src/Blood2/ObjectDLL/WorldProperties.cpp`). When the level loads, it
writes the level's values into server variables. The client reads them
at the start of the level and sets the engine's and the renderer's
variables:

| Server variable | The client sets |
|---|---|
| `FarZ` | `FarZ` (when more than 0) |
| `FogEnable`, `FogNearZ`, `FogFarZ`, `FogR`, `FogG`, `FogB` | The same names |
| `SkyFog`, `SkyFogNearZ`, `SkyFogFarZ` | The same names |
| `ModelAddR`, `ModelAddG`, `ModelAddB` | `ModelAdd` |
| `ModelDirAddR`, `ModelDirAddG`, `ModelDirAddB` | `ModelDirAdd` |
| `EnvironmentMap` | `EnvMap` and `EnvMapEnable 1` (high detail only; else `EnvMapEnable 0`) |
| `PanSky`, `PanSkyTexture`, `PanSkyOffsetX`, `PanSkyOffsetZ`, `PanSkyScaleX`, `PanSkyScaleZ` | The panning sky shadow |
| `SoftSky` | `SoftSky` |

The other level variables are `WorldName`, `Author`, `StartCutscene`,
`EndCutscene`, `MusicDirectory`, `InstrumentFiles`, `AmbientList`,
`CruisingList`, `HarddrivingList` and `CDTrack`. The `WorldProperties`
object writes all these variables again each time a level loads.

## Modern build

Only the modern build (`make modern`) reads these variables.
[`MODERN.md`](MODERN.md) lists what is planned and what is done.

| Variable | Where | Default | What it does | MODERN.md |
|---|---|---|---|---|
| `MasterServer` | Client | (empty = `master.333networks.com`) | The master servers that the multiplayer TCP/IP join dialog asks for the Internet servers. One host or more, separated by spaces or commas: `host` or `host:port` (the port of the list, default 28900). `none`: no request. The game does not write it; put `"MasterServer" "<hosts>"` in `autoexec.cfg`, or give `++MasterServer <hosts>` on the command line | B-10 |
| `MasterServer` | Dedicated server | `master.333networks.com` | The master servers that the server sends its heartbeat to, each minute (`host` or `host:port`, the port of the heartbeat, default 27900; up to four). `none`: no heartbeat; the server still answers queries. `-MasterServer <hosts>` on the server's command line sets it. The server writes it to its configuration file (`Blood2Sv.cfg`, `B2NmSrv.cfg` or the `-CONFIG` file). It has an effect only when "Communicate with GameSpy" (`UseGameSpy`) is on | B-10 |
| `ScreenDepth` | Engine | (none) | The bit depth of the display mode: 16, or 32 for all other values and when it is not set. Retail always asks for 16 bits. The launcher and `++screendepth` set it | M-5 |
| `windowed`, `WindowMode` | Engine | 0, 1 | `windowed 1`: a window. With `WindowMode 2`: a borderless window on all of the desktop. Options > MODERN sets both | M-6 |
| `RenderDll` | Engine | `d3d.ren` | The renderer. The modern build reads the name `d3d.ren` (the default, the retail `autoexec.cfg`) as `d3d9.ren`, the Direct3D 9 renderer. `d3d6.ren` is the DirectX 6 renderer (retail's `D3D.REN`), `soft.ren` the software renderer. The launcher sets it | M-21 |
| `Anisotropic` | `d3d9.ren`, `d3d6.ren` | 0 | Anisotropic texture filtering of degree 2, 4, 8 or 16; 0 is off. Options > MODERN sets it | M-8 |
| `Trilinear` | `d3d9.ren`, `d3d6.ren` | 0 | 1: trilinear texture filtering (with the bilinear filter). Options > MODERN sets it | M-8 |
| `Antialiasing` | `d3d9.ren` | 0 | Multisample antialiasing with 2, 4 or 8 samples; 0 is off. If the card does not have the number, the renderer uses the next lower number. The renderer reads it when it starts: Options > MODERN sets it and starts the renderer again. `d3d6.ren` has no antialiasing | M-21 |
| `HorPlus` | Engine | 0 (the game sets 1) | How the engine makes the view wider on a screen wider than 4:3. 0: retail. 1: the game gives a 4:3 view; the horizontal view is wider, the vertical view does not change. 2: Shogo's form. The game sets 1 when it starts | M-9, B-3 |
| `FramerateLimit` | Engine | 240 | The maximum frames each second; 0 is no limit. Options > MODERN gives 60, 120, 144, 240 and none. `MaxFPS` (section 1) also applies | M-10 |
| `VSync` | `d3d9.ren`, `d3d6.ren` | 0 | 1: the picture waits for the vertical blank (`d3d6.ren`: only the flip in full screen, as retail; `d3d9.ren`: the present in all window modes, and a change has an effect at the next frame). 0: it does not wait, and `FramerateLimit` sets the frame rate. Options > MODERN sets it | M-20, M-21 |
| `HUDScale` | Game | 0 | The scale of the HUD (the status bar, the comm link, the messages, the frag counts and the crosshair). 0: automatic, the height of the screen / 480. 1: the retail size. More than 1: that factor. Held to 1 .. min(width / 640, height / 480). Options > MODERN gives auto, 1, 1.5, 2, 2.5, 3 and 4 | M-22, B-11 |
| `MenuScale` | Game | 0 | The scale of the menus, the message box and the loading and Chapter screens, with the same values as `HUDScale` | M-22, B-11 |
| `OldMouseLook` | Engine | 0 | 1: the retail mouse (DirectInput, spread over `InputRate`), not raw input | M-16 |
| `FieldOfView` | Game | 90 | The player's horizontal field of view at 4:3, in degrees (75 to 120; 90 is retail). The vertical view follows. A wider screen shows more at the sides (`HorPlus`). Options > MODERN sets it in steps of 5 | B-3 |
| `RestrictCinematicsTo4x3` | Game | 0 | 1: while a cutscene camera is active, black bars fill the screen beside the 4:3 area | B-3 |
| `PadLayout` | Game | 0 | The game sets 1 after it writes the pad's default bindings one time. Set 0 to get the defaults again | B-5 |
| `KeyLayout` | Game | 0 | The game sets 1 after it writes the default keys (W, A, S, D) and mouse bindings one time. Set 0 to get the defaults again at the next start. `DEFAULTS.CFG` does not have it, thus the launcher's "restore defaults" also gives the defaults | B-7 |
| `DetailLayout` | Game | 0 | The game sets 1 after it changes the retail default detail level, medium, to high (`GlobalDetail 2`) one time. Set 0 to get this again at the next start | B-12 |
| `PadLookSpeed` | Game | 1 | The speed of the view with the right stick (0.1 to 5). Options > MODERN sets it | B-5 |
| `PadLookDeadZone` | Game | 0.2 | The part of the right stick's travel that does not move the view (0 to 0.9) | B-5 |
| `PadLookCurve` | Game | 2 | The power of the right stick's response curve (1 to 4; 1 is linear) | B-5 |
| `PadInvertY` | Game | 0 | 1: the right stick up looks down. Options > MODERN sets it | B-5 |

The engine also reads the environment variable `LITHTECH_PADTEST` (M-17):
the name of a file with one line `<buttons> <lx> <ly> <rx> <ry> <lt>
<rt>`. When it is set, the file is the pad, in place of XInput. The tests
use it (`build/playtest.sh`, `pad` and `tap`).

When the environment variable `LITHTECH_PERFLOG` is set (any value),
`CLIENT.EXE` writes `perf-client.log` and the renderer writes
`perf-d3d.log` (`D3D.REN`, `d3d6.ren`) or `perf-d3d9.log` (`d3d9.ren`)
in the game directory: one line each second with the frame rate and the
time of each part of a frame (M-20, M-21).

When the environment variable `LITHTECH_D3D9TRACE` is set to a file
name, `d3d9.ren` writes its device calls to that file (the first 200000
lines): the states, the textures, each draw with its first vertex, the
screen locks and the blits (M-21).
