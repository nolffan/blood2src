@echo off
rem windows-run.bat -- start Blood II or The Nightmare Levels (built from
rem source) straight away, as its launcher would.
rem
rem   windows-run.bat [blood2|nm] [window options] [engine args...]
rem
rem blood2 (the default) is Blood II: The Chosen 2.1; nm is its expansion
rem The Nightmare Levels. The two are in this one folder and use the same
rem archives. The engine, CLIENT.EXE, starts with the launcher's command
rem line (the window title, then the rez stack: BLOOD2.REZ, SOUND.REZ,
rem custom\, BLOOD2P.REZ, BLOOD2P2.REZ and BLOOD2L.REZ -- the game DLLs
rem built from source -- and, for nm, also BLOOD2NM.REZ and BLOOD2NM2.REZ)
rem and your arguments. The launcher, BLOOD2.EXE, is the other way in; it
rem needs the registry values windows-install.bat writes, and the disc of
rem the game (or of The Nightmare Levels) in a CD-ROM drive. In the modern
rem build Blood2.exe is to start the game directly, as the launcher's
rem Launch would, with no disc and no registry, and the launcher is to be
rem Blood2Launcher.exe (docs/MODERN.md; until that rename, the modern
rem build's names are the legacy ones).
rem
rem The game starts as it was last left (autoexec.cfg). The window options
rem set it for this run and the later ones:
rem   --fullscreen   full screen at the resolution
rem   --windowed     a window with a title bar, the resolution's size
rem   --res WxH      the resolution, e.g. --res 1024x768
setlocal
set "GAME=blood2"
if /i "%~1"=="blood2" shift
if /i "%~1"=="nm" (set "GAME=nm" & shift)
cd /d "%~dp0" || exit /b 1
if not exist BLOOD2NM.REZ (echo The game's data is not here yet: run windows-install.bat first. & exit /b 1)
if not exist SOUND.REZ (echo The game's data is not here yet: run windows-install.bat first. & exit /b 1)
if not exist autoexec.cfg copy autoexec.cfg.retail autoexec.cfg >nul
if not exist custom mkdir custom
set "ARGS="
:opts
if /i "%~1"=="--fullscreen" (set "ARGS=%ARGS% ++windowed 0" & shift & goto opts)
if /i "%~1"=="--windowed" (set "ARGS=%ARGS% ++windowed 1" & shift & goto opts)
if /i not "%~1"=="--res" goto args
for /f "tokens=1,2 delims=x" %%a in ("%~2") do set "ARGS=%ARGS% ++screenwidth %%a ++screenheight %%b"
shift
shift
goto opts
:args
if "%~1"=="" goto run
set "ARGS=%ARGS% %1"
shift
goto args
:run
set "REZ=-rez BLOOD2.REZ -rez SOUND.REZ -rez custom -rez BLOOD2P.REZ -rez BLOOD2P2.REZ -rez BLOOD2L.REZ"
if "%GAME%"=="nm" (
    start "" CLIENT.EXE -windowtitle "Blood2: Nightmares" %REZ% -rez BLOOD2NM.REZ -rez BLOOD2NM2.REZ +multiplayer 0%ARGS%
) else (
    start "" CLIENT.EXE -windowtitle "Blood2: The Chosen" %REZ% +multiplayer 0%ARGS%
)
