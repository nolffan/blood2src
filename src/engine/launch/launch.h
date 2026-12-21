/****************************************************************************
;
;	 MODULE:		LAUNCH (.H)
;
;	PURPOSE:		Launch.dll: the engine loads it for its one export,
;					GetLithTechCommandLine. It gives the engine the command
;					line that the Shogo launcher would make.
;
;	COMMENT:		Copyright (c) 1998, Monolith Productions Inc.
;
****************************************************************************/

#ifndef _LAUNCH_H_
#define _LAUNCH_H_


// Includes...

#include <windows.h>
#include <string.h>


// Retail links the regmgr library (\proj\libs\release\regmgr.lib). We
// compile its source in this project (regmgr.cpp), so regmgr.h must not
// ask for the library.

#define NO_PRAGMA_LIBS


// The game's names...

#ifdef BLOOD2
	// Blood II's LAUNCH.DLL (1998-09-13): the same files, with Blood II's
	// names in them
	#define LAUNCH_TITLE		"Blood2"					// the message box and the window
	#define LAUNCH_REG_APP		"Blood2"					// the registry key of FindCdRom
	#define LAUNCH_CD_FILE		"%c:\\GAME\\BLOOD2.EXE"		// the file that marks the game CD
	#define LAUNCH_GAME_REZ		"blood2.rez"
	#define LAUNCH_GAME_DIR		"blood2"
	#define LAUNCH_CD_REZ		"%c:\\data\\blood2.rez"
	#define LAUNCH_PATCH_REZ	"blood2p.rez"
#else
	#define LAUNCH_TITLE		"Shogo"
	#define LAUNCH_REG_APP		"Shogo"
	#define LAUNCH_CD_FILE		"%c:\\GAME\\SHOGO.EXE"
	#define LAUNCH_GAME_REZ		"shogo.rez"
	#define LAUNCH_GAME_DIR		"shogo"
	#define LAUNCH_CD_REZ		"%c:\\data\\shogo.rez"
	#define LAUNCH_PATCH_REZ	"shogop.rez"
#endif


// Prototypes...

// cdcheck.cpp
BOOL	CheckCd(HWND hWnd);
BOOL	FindCd();
BOOL	ExistFile(const char* sFile);
char	FindCdRom();
#ifdef BLOOD2
char	FindCdRomDrive();
#endif

// launch.cpp
BOOL	ReadSettings();

// RezFind.cpp
BOOL	FindRezFiles(char cCdDrive);
char*	GetGameRezFile();
char*	GetSoundRezFile();


// EOF

#endif
