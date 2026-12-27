// B-1 (docs/MODERN.md): which of the modern build's three launcher
// programs this is. The launcher's objects are the same in the three
// programs. This one file, compiled three times, makes the difference
// (build/build.mk):
//
//   B1_DIRECT 0   Blood2Launcher.exe: the launcher. It waits for the game
//                 that it starts.
//   B1_DIRECT 1   Blood2.exe: starts Blood II directly, as if "Launch
//                 Blood2" had been clicked, and waits for it.
//   B1_DIRECT 2   Blood2NM.exe: starts The Nightmare Levels directly, as
//                 if "Launch Nightmares" had been clicked, and waits for it.
//
// The body of the three programs is ModernLauncherMain (src/Blood2/
// Launcher/launcher.cpp, the retail WinMain in a BLOOD2SRC_MODERN block).
// shogosrc's M-1 (src/modern/launcher/m1_entry.cpp) is the same, with two
// programs.

// MFC (the launcher) compiles with STRICT: HINSTANCE must be the same
// type here, or the name of ModernLauncherMain is not the same
#define STRICT
#include <windows.h>
#include "..\..\engine\inc\m28_dpi.h"

#ifndef B1_DIRECT
#error B1_DIRECT must be 0, 1 or 2 (build/build.mk)
#endif

int ModernLauncherMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow, int nDirect);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
#if B1_DIRECT
	// M-28: Blood2.exe and Blood2NM.exe show only message boxes.
	// Blood2Launcher.exe does not do this: its dialogs are bitmaps of a
	// fixed size, which Windows must scale (docs/MODERN.md).
	M28_SetDpiAware();
#endif
	return ModernLauncherMain(hInstance, hPrevInstance, lpCmdLine, nCmdShow, B1_DIRECT);
}
