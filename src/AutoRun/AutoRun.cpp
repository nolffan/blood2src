/****************************************************************************
;
;	 MODULE:		AUTORUN (.CPP)
;
;	PURPOSE:		AutoRun Program
;
;	HISTORY:
;
;	COMMENT:		Copyright (c) 1996-1998, Monolith Productions Inc.
;
****************************************************************************/

// blood2src: Blood II's AUTORUN.EXE (1998-10-07), written from the retail
// image (0x401000..0x4015ec). There is no source for it. The nearest
// source is No One Lives Forever 2's AutoRun (nolf2src,
// src/Game/Autorun/AutoRun.cpp, 2002), a later version of the same
// program: the layout, the names and the comments come from it. Blood II's
// version uses CRegMgr (src/lithshared/RegMgr/), not CRegMgr32, and asks to run the
// installer when the game is not installed.


// Includes...

#include "stdafx.h"
#include "regmgr.h"
#include "resource.h"
#include "utils.h"


// Globals...

char		g_sCurDir[256];
HINSTANCE	g_hInst;
CRegMgr*	g_pRegMgr;


// Prototypes...

int		WINAPI WinMain(HINSTANCE hInst,	HINSTANCE hPrevInst, LPSTR lpCmdLine, int nShowCmd);
BOOL	LaunchApp(char* sPath, char* sApp);
BOOL	LaunchGame();
BOOL	RunInstaller();
BOOL	ExistFile(char* sDir, char* sFile);
BOOL	ExistFile(char* sFile);
int		StringMessageBox(HWND hWnd, UINT idString, const char* sTitle, UINT uType);
BOOL	AskYesNo(HWND hWnd, UINT idString, const char* sTitle);


// Functions...

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	WinMain
//
//	PURPOSE:	Main entry point of the program
//
// ----------------------------------------------------------------------- //

int WINAPI WinMain(HINSTANCE hInst,	HINSTANCE hPrevInst, LPSTR lpCmdLine, int nShowCmd)
{
	// Check if main app is already running...

	if (ExistProcess("BLOOD2.EXE"))
	{
		return(0);
	}


	// Check if we are already running...

	if (ExistProcess("AUTORUN.EXE", 2))
	{
		return(0);
	}


	// Set misc variables...

	g_hInst = hInst;

	g_sCurDir[0] = '\0';
	GetCurrentDirectory(254, g_sCurDir);
	int l = strlen(g_sCurDir);
	if (l > 0 && g_sCurDir[l-1] == '\\') g_sCurDir[l-1] = '\0';


	// Create and init the registry manager...

	g_pRegMgr = new CRegMgr();
	if (!g_pRegMgr) return(0);
	if (!g_pRegMgr->Init("Monolith Productions", "Blood2", "1.0")) return(0);


	// Determine if the game is installed...

	char	sDir[256];
	UINT32	nSize = 250;
	sDir[0] = '\0';

	g_pRegMgr->Get("WorkingDirectory", sDir, nSize);

	BOOL bInstall = FALSE;

	if (sDir[0] == '\0' || !ExistFile(sDir, "BLOOD2.EXE"))
	{
		bInstall = TRUE;
	}


	// If the game is not installed, run the installer...

	if (bInstall)
	{
		if (!RunInstaller())
		{
			StringMessageBox(NULL, IDS_CANTRUNINSTALLER, "Blood2", MB_ICONEXCLAMATION);
		}

		if (g_pRegMgr)
		{
			delete g_pRegMgr;
		}

		return(1);
	}


	// Launch the game...

	if (!LaunchGame())
	{
		if (AskYesNo(NULL, IDS_BADINSTALL, "Blood2"))
		{
			if (!RunInstaller())
			{
				StringMessageBox(NULL, IDS_CANTRUNINSTALLER, "Blood2", MB_ICONEXCLAMATION);
			}
		}
		else
		{
			StringMessageBox(NULL, IDS_CANTLAUNCHGAME, "Blood2", MB_ICONSTOP);
		}

		if (g_pRegMgr)
		{
			delete g_pRegMgr;
		}

		return(0);
	}


	// Clean up...

	if (g_pRegMgr)
	{
		delete g_pRegMgr;
		g_pRegMgr = NULL;
	}


	// Exit our program, returning our exit code...

	return(1);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	LaunchApp
//
//	PURPOSE:	Launches the given program in the given directory
//
// ----------------------------------------------------------------------- //

BOOL LaunchApp(char* sPath, char* sApp)
{
	BOOL				bRet;
	PROCESS_INFORMATION processInfo;
	STARTUPINFO			startInfo;

	memset(&startInfo, 0, sizeof(STARTUPINFO));
	startInfo.cb = sizeof(STARTUPINFO);

	char sLaunch[256];

	if (sPath[0] != '\0')
	{
		wsprintf(sLaunch, "%s\\%s", sPath, sApp);
	}
	else
	{
		wsprintf(sLaunch, "%s", sApp);
	}

	if (sPath[0] == '\0') sPath = NULL;

	bRet = CreateProcess(NULL, sLaunch, NULL, NULL, FALSE, 0, NULL, sPath, &startInfo, &processInfo);

	return(bRet);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	LaunchGame
//
//	PURPOSE:	Launches the game from the directory that the installer
//				wrote to the registry
//
// ----------------------------------------------------------------------- //

BOOL LaunchGame()
{
	if (g_pRegMgr)
	{
		char	sDir[256];
		UINT32	nSize = 250;
		sDir[0] = '\0';

		g_pRegMgr->Get("WorkingDirectory", sDir, nSize);

		if (sDir[0] != '\0')
		{
			if (LaunchApp(sDir, "BLOOD2.EXE")) return(TRUE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	RunInstaller
//
//	PURPOSE:	Runs the installer (SETUP.EXE) from the current directory
//
// ----------------------------------------------------------------------- //

BOOL RunInstaller()
{
	if (!ExistFile(g_sCurDir, "SETUP.EXE")) return(FALSE);

	return(LaunchApp(g_sCurDir, "SETUP.EXE"));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ExistFile
//
//	PURPOSE:	Determines if the given file exists
//
// ----------------------------------------------------------------------- //

BOOL ExistFile(char* sDir, char* sFile)
{
	if (!sDir) return(FALSE);
	if (!sFile) return(FALSE);
	if (sFile[0] == '\0') return(FALSE);
	if (sDir[0] == '\0') return(ExistFile(sFile));

	char sTmp[256];

	strcpy(sTmp, sDir);
	int l = strlen(sTmp);
	if (l > 0 && sTmp[l-1] == '\\') sTmp[l-1] = '\0';

	strcat(sTmp, "\\");
	strcat(sTmp, sFile);

	OFSTRUCT ofs;

	HFILE hFile = OpenFile(sTmp, &ofs, OF_EXIST);

	return(hFile != HFILE_ERROR);
}

BOOL ExistFile(char* sFile)
{
	if (!sFile) return(FALSE);
	if (sFile[0] == '\0') return(FALSE);

	OFSTRUCT ofs;

	HFILE hFile = OpenFile(sFile, &ofs, OF_EXIST);

	return(hFile != HFILE_ERROR);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	StringMessageBox
//
//	PURPOSE:	Message box with a string ID
//
// ----------------------------------------------------------------------- //

int StringMessageBox(HWND hWnd, UINT idString, const char* sTitle, UINT uType)
{
	// Load the string...

	char sText[256];
	strcpy(sText, "Error.");

	LoadString(g_hInst, idString, sText, 250);


	// Do the message box...

	return(MessageBox(hWnd, sText, sTitle, uType));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	AskYesNo
//
//	PURPOSE:	Asks a yes/no question
//
// ----------------------------------------------------------------------- //

BOOL AskYesNo(HWND hWnd, UINT idString, const char* sTitle)
{
	// Load the string...

	char sText[256];
	strcpy(sText, "Continue?");

	LoadString(g_hInst, idString, sText, 250);


	// Do the message box...

	UINT uType = MB_YESNO | MB_ICONQUESTION;

	int nRet = MessageBox(hWnd, sText, sTitle, uType);

	return(nRet == IDYES);
}
