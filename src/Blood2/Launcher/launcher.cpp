/****************************************************************************
;
;	 MODULE:		LAUNCHER (.CPP)
;
;	PURPOSE:		BLOOD2.EXE - the Blood II launcher (The Nightmare Levels)
;
;	COMMENT:		Copyright (c) 1999, Monolith Productions Inc.
;
****************************************************************************/

// BLOOD2.EXE 0x403be0 .. 0x406f70. The file is between Shogo's launcher
// (shogosrc, src/Shogo/Launcher/launcher.cpp) and NOLF's (nolfsrc,
// src/engine/launcher/launcher.cpp, gamedlg.cpp, gamehelp.cpp). The order
// of the functions is the retail order:
//
//	0x403be0	the static objects (theApp and the nine strings)
//	0x403e60	WinMain
//	0x4048c0	RunProgram
//	0x404990	GameDlgProc
//	0x404cb0	InitGameDlg
//	0x404fd0	SaveAddOnSetting
//	0x404ff0	RunSetup
//	0x405020	ExistFileInDir
//	0x405150	PlayMusic
//	0x405180	DoDisplayDialog
//	0x4052c0	DoCustomizeDialog
//	0x4052e0	PaintSplash
//	0x405420	ErrorMsg (with a caption)
//	0x4054a0	ErrorMsg (without a caption)
//	0x4054c0	LaunchGame
//	0x4059a0	DoPreviewDialog
//	0x405ea0	PreviewDlgProc
//	0x406030	DisplayDlgProc
//	0x406190	HitTest
//	0x406260	ParseAutoexec
//	0x4064b0	DoDetailDialog
//	0x4064d0	DoAdvancedDialog
//	0x406540	LoadCommands
//	0x4065b0	InitCommandControls
//	0x406640	SaveCommandControls
//	0x4066d0	DetailDlgProc
//	0x4067b0	OpenWebLink
//	0x406890	AdvancedDlgProc
//	0x406cd0	GetAdvancedCommands
//	0x406eb0	SetGameTitle
//	0x406ee0	SetDlgTitle
//	0x406f30	OnUseAddOn
//
// Differences from Shogo's launcher:
//  - The texts come from the string table, into CString globals (as in
//    NOLF): the caption, the game name, the CD files, the rez base name.
//  - The launcher starts Blood II or The Nightmare Levels ("UseAddOn" in
//    the registry, the check box 1079, -GOADDON and -GOREG on the command
//    line). The splash, the icon, the caption and the CD check follow it.
//  - One of four splash screens (GAMEn / GAMEn_AO) is selected at random.
//  - There is no uninstall, no music manager and no CRegMgr32.
//  - The web links go through OpenWebLink.


// Includes...

#include "StdAfx.h"
#include "stdio.h"
#include "mmsystem.h"
#include "shellapi.h"
#include "launcher.h"
#include "RezFind.h"
#include "Utils.h"
#include "preview.h"
#include "dlgdisplay.h"
#include "dlgsound.h"
#ifdef BLOOD2SRC_MODERN
#include "..\..\modern\launcher\b1_launch.h"
#include "..\..\modern\launcher\bb07_cfgvalue.h"
#endif

// dib.h defines DWORD, WORD and BYTE as macros, thus dibmgr.h comes after
// the other headers.

#include "..\..\lithshared\DibMgr\dibmgr.h"


// Globals...

CWinApp			theApp("Launcher");					// 0x430a58

CString			g_csCommands;						// 0x430b30
CString			g_csCaption;						// 0x430c80 - IDS 9 "Blood2"
CString			g_csWindowTitle;					// 0x430ce4 - IDS 60, 57
CString			g_csGameName;						// 0x430ccc - IDS 58 "Blood2"
CString			g_csRez1;							// 0x430ce0 - IDS 59 "\GAME\BLOOD2.EXE"
CString			g_csRez2;							// 0x430cc8 - IDS 73 "\GAME\BLOOD2NM.REZ"
CString			g_csRezBase;						// 0x430c3c - IDS 62 "Blood2"
CString			g_csSetupExe;						// 0x430c38 - IDS 61 "SETUP.EXE"
CString			g_csNumGames;						// 0x430b18 - IDS 63 "4"

int				s_nLastRandom = 1;					// 0x42c2a4

char			g_sDir[256];						// 0x430b38
char			g_sCdRomPath[64];					// 0x430c88
char			g_sGame[32];						// 0x430c60
char			g_sGameAO[32];						// 0x430c40

RECT			g_rcWebLith;						// 0x430cd0 - www.lith.com
RECT			g_rcWebChosen;						// 0x430b20 - www.the-chosen.com

HINSTANCE		g_hInst;							// 0x430ce8

CDibMgr*		g_pDibMgr;							// 0x430cec
CDibPal*		g_pPal;								// 0x430cf0
CDib*			g_pDib;								// 0x430cf4
CRegMgr*		g_pRegMgr;							// 0x430cf8
CPreviewList*	g_pMovies;							// 0x430cfc
CPreviewList*	g_pDemos;							// 0x430d00
CDisplayModes*	g_pDisplayModes;					// 0x430d04

HCURSOR			g_hCursorHand;						// 0x430d08
HCURSOR			g_hCursorClick;						// 0x430d0c
HCURSOR			g_hCursorArrow;						// 0x430d10

int				g_bDisplaySet;						// 0x430d14
int				g_bPerformanceSet;					// 0x430d18
int				g_bSaveCommands;					// 0x430d1c
int				g_bDisplayWarned;					// 0x430d20
int				g_nNumRuns;							// 0x430d24
int				g_nNumRunsCfg;						// 0x430d28 - NumRuns of autoexec.cfg
int				g_nPerformanceLevel;				// 0x430d2c

int				g_bDisableSound;					// 0x430d30
int				g_bDisableMusic;					// 0x430d34
int				g_bDisableMovies;					// 0x430d38
int				g_bDisableLightMap;					// 0x430d3c
int				g_bDisableDx6Cmds;					// 0x430d40
int				g_bDisableFog;						// 0x430d44
int				g_bDisableLines;					// 0x430d48
int				g_bDisableModelFB;					// 0x430d4c
int				g_bDisableJoystick;					// 0x430d50
int				g_bEnableOptSurf;					// 0x430d54
int				g_bEnableTjuncs;					// 0x430d58
int				g_bEnableTripBuf;					// 0x430d5c
int				g_bEnableMipSharp;					// 0x430d60
int				g_bEnablePixDub;					// 0x430d64
int				g_bEnableMultiTex;					// 0x430d68
int				g_bRestoreDefaults;					// 0x430d6c
int				g_bUseAddOn;						// 0x430d70

int				g_bActive;							// 0x430d74
#ifdef BLOOD2SRC_MODERN

// B-1: which program this is (B1_LAUNCHER, B1_BLOOD2 or B1_NIGHTMARES:
// b1_launch.h), the game selection that launcher.ini keeps, and the
// game's exit code, which Blood2.exe and Blood2NM.exe return. dib.h
// defines DWORD as "unsigned int"; GetExitCodeProcess takes the DWORD of
// windef.h ("unsigned long").
static int				s_nDirect = B1_LAUNCHER;
static int				s_bStoredUseAddOn = 1;
static unsigned long	s_nGameExitCode = ERROR_GEN_FAILURE;
#endif


// Prototypes...

BOOL	CALLBACK GameDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL	InitGameDlg(HWND hWnd);
void	SaveAddOnSetting(HWND hWnd);
BOOL	RunSetup();
BOOL	ExistFileInDir(const char* sDir, const char* sFile);
BOOL	PlayMusic(const char* sSound);
int		DoDisplayDialog(HWND hWnd);
int		DoCustomizeDialog(HWND hWnd);
void	PaintSplash(HWND hWnd, BOOL bBackPal);
BOOL	LaunchGame(char* sCmdLine, BOOL bMultiplayer);
BOOL	DoPreviewDialog(HINSTANCE hInst, HWND hWnd);
BOOL	CALLBACK PreviewDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL	CALLBACK DisplayDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int		HitTest(HWND hWnd, UINT nFlags, int x, int y);
BOOL	ParseAutoexec(const char* sFile);
int		DoDetailDialog(HWND hWnd);
int		DoAdvancedDialog(HWND hWnd);
void	LoadCommands();
void	InitCommandControls(HWND hWnd);
void	SaveCommandControls(HWND hWnd);
BOOL	CALLBACK DetailDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL	OpenWebLink(HWND hWnd, int nUrlID, int nErrID);
BOOL	CALLBACK AdvancedDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
CString	GetAdvancedCommands();
void	SetGameTitle(HWND hWnd);
void	SetDlgTitle(HWND hWnd, int nStringID);
void	OnUseAddOn(HWND hWnd);


// Functions...

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	WinMain   [0x403e60]
//
//	PURPOSE:	Application entry point
//
// ----------------------------------------------------------------------- //

#ifdef BLOOD2SRC_MODERN
// B-1: the body of the three modern programs. src/modern/launcher/
// b1_entry.cpp has their WinMain: Blood2Launcher.exe (nDirect B1_LAUNCHER),
// Blood2.exe (B1_BLOOD2, as if "Launch Blood2" had been clicked) and
// Blood2NM.exe (B1_NIGHTMARES, as if "Launch Nightmares" had been clicked).
int ModernLauncherMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow, int nDirect)
#else
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
#endif
{
#ifdef BLOOD2SRC_MODERN
	s_nDirect = nDirect;

	// B-1: the game directory is the directory of the program, also when
	// a shortcut or Steam starts it from another directory. launcher.ini,
	// the archives and autoexec.cfg are found there.
	if (!B1SetProgramDir()) return(ERROR_PATH_NOT_FOUND);
#endif
	theApp.m_hInstance = hInstance;

	AfxWinInit(hInstance, NULL, lpCmdLine, 0);


	// Make sure we aren't already running...

#ifndef BLOOD2SRC_MODERN
	char sModule[128];
	char sName[128];
	char sExt[32];
	char sExePath[128];
#endif

#ifdef BLOOD2SRC_MODERN
	// B-B10: the name of this program (Blood2Launcher.exe, Blood2.exe or
	// Blood2NM.exe) from its full path in a buffer of MAX_PATH (retail
	// reads at most 125 characters of the path, and a longer path gives
	// no name)
	char sProgram[MAX_PATH];
	char* pProgramName;

	if (!B1ProgramPath(sProgram, sizeof(sProgram), &pProgramName) || ExistProcess(pProgramName, 2, NULL))
	{
		return(FALSE);
	}
#else
	GetModuleFileName(NULL, sModule, 125);
	_splitpath(sModule, NULL, NULL, sName, sExt);
	sprintf(sExePath, "%s%s", sName, sExt);

	if (ExistProcess(sExePath, 2, NULL))
	{
		return(FALSE);
	}
#endif

	g_hInst = hInstance;
	AfxGetModuleState()->m_hCurrentResourceHandle = hInstance;


	// Get the current directory...

	g_sDir[0] = '\0';
	GetCurrentDirectory(254, g_sDir);

	int nLen = strlen(g_sDir);
	if (nLen > 0)
	{
		if (g_sDir[nLen-1] == '\\') g_sDir[nLen-1] = '\0';
	}


	// Load the global strings...

	g_csCaption.LoadString(9);
	g_csGameName.LoadString(58);
	g_csRez1.LoadString(59);
	g_csRezBase.LoadString(62);
	g_csSetupExe.LoadString(61);
	g_csNumGames.LoadString(63);
	g_csWindowTitle.LoadString(60);
	g_csRez2.LoadString(73);


	// Make sure the game itself isn't running...

#ifdef BLOOD2SRC_MODERN
	// B-B10: the full path of CLIENT.EXE beside the program, in a buffer
	// of MAX_PATH (retail writes the current directory and "CLIENT.EXE"
	// into 128 bytes)
	char sClientPath[MAX_PATH];
	char* pClientName;

	if (B1ProgramPath(sClientPath, sizeof(sClientPath) - 16, &pClientName))
	{
		strcpy(pClientName, "CLIENT.EXE");

		if (ExistProcess(sClientPath, 1, NULL))
		{
			ErrorMsg(NULL, 64, g_csCaption, MB_ICONASTERISK);
			return(FALSE);
		}
	}
#else
	char sClient[128] = "";

	GetCurrentDirectory(125, sClient);
	if (strlen(sClient) > 3) strcat(sClient, "\\");

	sprintf(sExePath, "%sCLIENT.EXE", sClient);

	if (ExistProcess(sExePath, 1, NULL))
	{
		ErrorMsg(NULL, 64, g_csCaption, MB_ICONASTERISK);
		return(FALSE);
	}
#endif


	// Init the registry manager...

	g_pRegMgr = new CRegMgr;
	if (!g_pRegMgr->Init("Monolith Productions", g_csGameName, "1.0", NULL, HKEY_LOCAL_MACHINE, NULL))
	{
		return(FALSE);
	}


	// Find the CD-ROM drive...

	sprintf(g_sCdRomPath, "%c:\\", FindCdRom());


	// Read the settings from the registry...

	g_bDisplayWarned   = g_pRegMgr->Get("Display Warned", 0);
	g_nNumRuns         = g_pRegMgr->Get("Num Launcher Runs", 0);
	s_nLastRandom      = g_pRegMgr->Get("Last Random", s_nLastRandom);
	g_bDisableSound    = g_pRegMgr->Get("Disable Sound", 0);
	g_bDisableMusic    = g_pRegMgr->Get("Disable Music", 0);
	g_bDisableMovies   = g_pRegMgr->Get("Disable Movies", 0);
	g_bDisableLightMap = g_pRegMgr->Get("Disable LightMap", 0);
	g_bDisableDx6Cmds  = g_pRegMgr->Get("Disable Dx6Cmds", 0);
	g_bDisableFog      = g_pRegMgr->Get("Disable Fog", 0);
	g_bDisableLines    = g_pRegMgr->Get("Disable Lines", 0);
	g_bDisableModelFB  = g_pRegMgr->Get("Disable ModelFB", 0);
	g_bDisableJoystick = g_pRegMgr->Get("Disable Joystick", 0);
	g_bEnableOptSurf   = g_pRegMgr->Get("Enable OptSurf", 0);
	g_bEnableTripBuf   = g_pRegMgr->Get("Enable TripBuf", 0);
	g_bEnableTjuncs    = g_pRegMgr->Get("Enable Tjuncs", 0);
	g_bEnableMipSharp  = g_pRegMgr->Get("Enable MipSharp", 0);
	g_bEnablePixDub    = g_pRegMgr->Get("Enable PixDub", 0);
	g_bEnableMultiTex  = g_pRegMgr->Get("Enable MultiTex", 0);

	LoadSoundSettings(g_pRegMgr);

	g_bUseAddOn        = g_pRegMgr->Get("UseAddOn", 1);
#ifdef BLOOD2SRC_MODERN

	// B-1: Blood2.exe starts Blood II, and Blood2NM.exe starts The
	// Nightmare Levels. They do not change the selection that the
	// launcher keeps in launcher.ini. (-GOADDON and -GOREG, below, can
	// still change the game, as in retail.)
	s_bStoredUseAddOn = g_bUseAddOn;
	if (s_nDirect == B1_BLOOD2) g_bUseAddOn = FALSE;
	if (s_nDirect == B1_NIGHTMARES) g_bUseAddOn = TRUE;
#endif


	// Load the cursors...

	g_hCursorHand  = LoadCursor(g_hInst, "WEBHAND");
	g_hCursorClick = LoadCursor(g_hInst, "WEBCLICK");
	g_hCursorArrow = LoadCursor(NULL, IDC_ARROW);


	// Load the other settings...

	LoadCommands();
	LoadRezFiles();
	ParseAutoexec("autoexec.cfg");


	// Find the rez files...

	FindRezFiles(FindCdRom());


	// Check the command line...

	char sCmdLine[256];
#ifdef BLOOD2SRC_MODERN
	B1CopyLimited(sCmdLine, sizeof(sCmdLine), lpCmdLine);	// B-B10 (retail: strcpy)
#else
	strcpy(sCmdLine, lpCmdLine);
#endif
	strupr(sCmdLine);							// OLDNAMES: see dlgcustom.cpp

	BOOL bGoMulti = FALSE;
	BOOL bGoGame  = FALSE;
#ifdef BLOOD2SRC_MODERN
	bGoGame = (s_nDirect != B1_LAUNCHER);		// B-1
#endif

	if (strstr(sCmdLine, "-GOMULTI")) bGoMulti = TRUE;
	if (strstr(sCmdLine, "-GOGAME")) bGoGame = TRUE;
	if (strstr(sCmdLine, "-GOADDON")) g_bUseAddOn = TRUE;
	if (strstr(sCmdLine, "-GOREG")) g_bUseAddOn = FALSE;
	if (strstr(sCmdLine, "CONNECT")) bGoMulti = TRUE;


	// Pick the splash screen...

	int nNumGames = atoi(g_csNumGames);
	if (nNumGames <= 0) nNumGames = 1;

	strcpy(g_sGame, "GAME");
	strcpy(g_sGameAO, "GAME1_AO");

	srand(timeGetTime());

	if (nNumGames > 1)
	{
		int nGame = rand() % nNumGames;

		for (int i = 20; i != 0; i--)
		{
			if (nGame == s_nLastRandom) nGame = rand() % nNumGames;
		}

		sprintf(g_sGame, "GAME%i", nGame + 1);
		sprintf(g_sGameAO, "GAME%i_AO", nGame + 1);
		s_nLastRandom = nGame;
	}


	// Do the main dialog loop...

	while (1)
	{
		int nRet;

		if (bGoMulti)
		{
			nRet = 5;
		}
		else if (bGoGame)
		{
			nRet = 1;
		}
		else
		{
			nRet = DialogBoxParam(hInstance, "GAME_AO", NULL, (DLGPROC)GameDlgProc, 0);
		}

		bGoMulti = FALSE;
		bGoGame  = FALSE;

		switch (nRet)
		{
			case 5:
			{
				if (LaunchGame(lpCmdLine, TRUE)) goto Done;
				break;
			}

			case 2:
			{
				if (RunSetup()) goto Done;
				ErrorMsg(NULL, 4, g_csCaption, MB_ICONHAND);
				break;
			}

			case 1:
			{
#ifdef BLOOD2SRC_MODERN
				// B-1 (shogosrc M-2): no disc check
				if (LaunchGame(lpCmdLine, FALSE)) goto Done;
#else
				if (g_bUseAddOn)
				{
					if (!CheckAddOnCd(NULL)) break;
				}
				else
				{
					if (!CheckCd(NULL)) break;
				}

				if (LaunchGame(lpCmdLine, FALSE)) goto Done;
#endif
				break;
			}

			default:
			{
				goto Done;
			}
		}
#ifdef BLOOD2SRC_MODERN
		// B-1: a direct start that fails shows its error and stops. It
		// does not open the launcher.
		if (s_nDirect != B1_LAUNCHER) goto Done;
#endif
	}

Done:


	// Save the settings to the registry...

	g_nNumRuns++;

	g_pRegMgr->Set("Display Warned", g_bDisplayWarned);
	g_pRegMgr->Set("Num Launcher Runs", g_nNumRuns);
	g_pRegMgr->Set("Last Random", s_nLastRandom);
	g_pRegMgr->Set("Disable Sound", g_bDisableSound);
	g_pRegMgr->Set("Disable Music", g_bDisableMusic);
	g_pRegMgr->Set("Disable Movies", g_bDisableMovies);
	g_pRegMgr->Set("Disable LightMap", g_bDisableLightMap);
	g_pRegMgr->Set("Disable Dx6Cmds", g_bDisableDx6Cmds);
	g_pRegMgr->Set("Disable Fog", g_bDisableFog);
	g_pRegMgr->Set("Disable Lines", g_bDisableLines);
	g_pRegMgr->Set("Disable ModelFB", g_bDisableModelFB);
	g_pRegMgr->Set("Disable Joystick", g_bDisableJoystick);
	g_pRegMgr->Set("Enable OptSurf", g_bEnableOptSurf);
	g_pRegMgr->Set("Enable TripBuf", g_bEnableTripBuf);
	g_pRegMgr->Set("Enable Tjuncs", g_bEnableTjuncs);
	g_pRegMgr->Set("Enable MipSharp", g_bEnableMipSharp);
	g_pRegMgr->Set("Enable PixDub", g_bEnablePixDub);
	g_pRegMgr->Set("Enable MultiTex", g_bEnableMultiTex);
#ifdef BLOOD2SRC_MODERN
	// B-1: Blood2.exe and Blood2NM.exe keep the launcher's selection
	g_pRegMgr->Set("UseAddOn", s_nDirect == B1_LAUNCHER ? g_bUseAddOn : s_bStoredUseAddOn);
#else
	g_pRegMgr->Set("UseAddOn", g_bUseAddOn);
#endif


	// Clean up...

	if (g_pDibMgr)
	{
		delete g_pDibMgr;
		g_pDibMgr = NULL;
	}

	if (g_pRegMgr)
	{
		delete g_pRegMgr;
		g_pRegMgr = NULL;
	}

	if (g_pMovies)
	{
		delete g_pMovies;
		g_pMovies = NULL;
	}

	if (g_pDemos)
	{
		delete g_pDemos;
		g_pDemos = NULL;
	}

	if (g_pDisplayModes)
	{
		delete g_pDisplayModes;
		g_pDisplayModes = NULL;
	}

	g_pDib = NULL;
	g_pPal = NULL;

#ifdef BLOOD2SRC_MODERN
	if (s_nDirect != B1_LAUNCHER) return((int)s_nGameExitCode);	// B-1
#endif
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	RunProgram   [0x4048c0]
//
//	PURPOSE:	Launches sFile out of sDir, with sDir as the working
//				directory when there is one
//
// ----------------------------------------------------------------------- //

BOOL RunProgram(const char* sDir, const char* sFile)
{
	char				sCmd[256];
	STARTUPINFO			si;
	PROCESS_INFORMATION	pi;

	memset(&si, 0, sizeof(si));
	si.cb = sizeof(si);

	if (sDir[0])
	{
		int nLen = strlen(sDir);
		if (nLen <= 0 || sDir[nLen - 1] == '\\')
		{
			wsprintf(sCmd, "%s%s", sDir, sFile);
		}
		else
		{
			wsprintf(sCmd, "%s\\%s", sDir, sFile);
		}
	}
	else
	{
		wsprintf(sCmd, "%s", sFile);
	}

	if (!sDir[0])
	{
		sDir = NULL;
	}

	return(CreateProcess(NULL, sCmd, NULL, NULL, FALSE, 0, NULL, sDir, &si, &pi));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	GameDlgProc   [0x404990]
//
//	PURPOSE:	Dialog procedure for the main GAME_AO dialog
//
// ----------------------------------------------------------------------- //

BOOL CALLBACK GameDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_ACTIVATEAPP:
		{
			g_bActive = wParam;
			PaintSplash(hWnd, wParam == 0);
			return(FALSE);
		}

		case WM_PAINT:
		{
			PaintSplash(hWnd, g_bActive == 0);
			return(FALSE);
		}

		case WM_INITDIALOG:
		{
			InitGameDlg(hWnd);
			return(TRUE);
		}

		case WM_COMMAND:
		{
			if (wParam == 1 || wParam == 1000)
			{
				SaveAddOnSetting(hWnd);
				EndDialog(hWnd, 1);
				return(TRUE);
			}
			else if (wParam == 8)
			{
				EndDialog(hWnd, 5);
				return(TRUE);
			}
			else if (wParam == 2)
			{
				EndDialog(hWnd, 0);
				return(TRUE);
			}
			else if (wParam == 1005 || wParam == 3)
			{
				EndDialog(hWnd, 2);
				return(TRUE);
			}
			else if (wParam == 1007)
			{
				DoAdvancedDialog(hWnd);
				return(TRUE);
			}
			else if (wParam == 9)
			{
				DoDisplayDialog(hWnd);
				InvalidateRect(hWnd, NULL, FALSE);
				return(TRUE);
			}
			else if (wParam == 4)
			{
				DoCustomizeDialog(hWnd);
				InvalidateRect(hWnd, NULL, FALSE);
				return(TRUE);
			}
			else if (wParam == 10)
			{
				OpenWebLink(hWnd, 70, 12);
				return(TRUE);
			}
			else if (wParam == 6)
			{
				OpenWebLink(hWnd, 53, 52);
				return(TRUE);
			}
			else if (wParam == 1073)
			{
				if (OpenWebLink(hWnd, 56, 52))
				{
					EndDialog(hWnd, 0);
				}
				return(TRUE);
			}
			else if (wParam == 5)
			{
				DoPreviewDialog(g_hInst, hWnd);
				return(TRUE);
			}
			else if (HIWORD(wParam) == BN_CLICKED && LOWORD(wParam) == 1079)
			{
				OnUseAddOn(hWnd);
				return(TRUE);
			}

			return(FALSE);
		}

		// WM_MOUSEMOVE and WM_LBUTTONDOWN are two cases with the same body
		// (see Shogo's launcher.cpp).

		case WM_MOUSEMOVE:
		{
			HitTest(hWnd, wParam, LOWORD(lParam), HIWORD(lParam));
			return(TRUE);
		}

		case WM_LBUTTONDOWN:
		{
			HitTest(hWnd, wParam, LOWORD(lParam), HIWORD(lParam));
			return(TRUE);
		}

		case WM_LBUTTONUP:
		{
			int nHit = HitTest(hWnd, wParam, LOWORD(lParam), HIWORD(lParam));

			if (nHit == 1)
			{
				OpenWebLink(hWnd, 55, 52);
			}
			else if (nHit == 2)
			{
				OpenWebLink(hWnd, 53, 52);
			}

			return(TRUE);
		}

		case WM_LBUTTONDBLCLK:
		{
			return(TRUE);
		}

		case WM_SETCURSOR:
		{
			return(TRUE);
		}

		case WM_PALETTECHANGED:
		{
			if ((HWND)wParam != hWnd)
			{
				PaintSplash(hWnd, g_bActive == 0);
			}
			return(FALSE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	InitGameDlg   [0x404cb0]
//
//	PURPOSE:	Sets up the main dialog for the game that is selected:
//				the icon, the title, the splash screen and the web links.
//				OnUseAddOn calls it again when the selection changes.
//
// ----------------------------------------------------------------------- //

BOOL InitGameDlg(HWND hWnd)
{
	if (!hWnd) return(FALSE);

	HICON hIcon = LoadIcon(g_hInst, "ICON");
	if (!g_bUseAddOn) hIcon = LoadIcon(g_hInst, "ICON_REG");

	if (hIcon)
	{
		SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
	}

	SetGameTitle(hWnd);

	HWND hLaunch = GetDlgItem(hWnd, 1);

	if (!g_bUseAddOn)
	{
		SetWindowText(hLaunch, "Launch Blood2");
	}
	else
	{
		SetWindowText(hLaunch, "Launch Nightmares");
	}

	CheckDlgButton(hWnd, 1079, g_bUseAddOn != 0);


	// Load the splash screen...

	if (g_pDibMgr)
	{
		delete g_pDibMgr;
	}

	g_pDibMgr = new CDibMgr;

	char* sGame = g_sGame;
	if (g_bUseAddOn) sGame = g_sGameAO;

	if (g_pDibMgr)
	{
		if (g_pDibMgr->Init(g_hInst, hWnd, 0))
		{
			g_pPal = g_pDibMgr->AddPal(sGame, 1);
			if (!g_pPal) g_pPal = g_pDibMgr->AddPal("GAME", 1);
			if (!g_pPal) g_pPal = g_pDibMgr->AddPal("GAME1", 1);

			g_pDibMgr->SetCurPal(g_pPal);

			g_pDib = g_pDibMgr->AddDib(sGame, 0);
		}
	}

	PlayMusic(g_sGame);


	// Get the rectangles of the web links...

	HWND hCtrl = GetDlgItem(hWnd, 1011);
	if (hCtrl)
	{
		POINT pt;

		GetWindowRect(hCtrl, &g_rcWebLith);

		pt.x = g_rcWebLith.left;
		pt.y = g_rcWebLith.top;
		ScreenToClient(hWnd, &pt);
		g_rcWebLith.left = pt.x;
		g_rcWebLith.top  = pt.y;

		pt.x = g_rcWebLith.right;
		pt.y = g_rcWebLith.bottom;
		ScreenToClient(hWnd, &pt);
		g_rcWebLith.right  = pt.x;
		g_rcWebLith.bottom = pt.y;
	}
	else
	{
		g_rcWebLith.left = -999;
	}

	hCtrl = GetDlgItem(hWnd, 1013);
	if (hCtrl)
	{
		POINT pt;

		GetWindowRect(hCtrl, &g_rcWebChosen);

		pt.x = g_rcWebChosen.left;
		pt.y = g_rcWebChosen.top;
		ScreenToClient(hWnd, &pt);
		g_rcWebChosen.left = pt.x;
		g_rcWebChosen.top  = pt.y;

		pt.x = g_rcWebChosen.right;
		pt.y = g_rcWebChosen.bottom;
		ScreenToClient(hWnd, &pt);
		g_rcWebChosen.right  = pt.x;
		g_rcWebChosen.bottom = pt.y;
	}
	else
	{
		g_rcWebChosen.left = -999;
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	SaveAddOnSetting   [0x404fd0]
//
//	PURPOSE:	Reads the game selection back from the check box 1079
//
// ----------------------------------------------------------------------- //

void SaveAddOnSetting(HWND hWnd)
{
	if (hWnd)
	{
		g_bUseAddOn = IsDlgButtonChecked(hWnd, 1079) == 1;
	}
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	RunSetup   [0x404ff0]
//
//	PURPOSE:	Runs the setup program from the CD-ROM
//
// ----------------------------------------------------------------------- //

BOOL RunSetup()
{
	if (!ExistFileInDir(g_sCdRomPath, g_csSetupExe))
	{
		return(FALSE);
	}

	return(RunProgram(g_sCdRomPath, g_csSetupExe));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ExistFileInDir   [0x405020]
//
//	PURPOSE:	Determines if sFile exists in sDir
//
// ----------------------------------------------------------------------- //

BOOL ExistFileInDir(const char* sDir, const char* sFile)
{
	if (!sDir) return(FALSE);
	if (!sFile) return(FALSE);
	if (!sFile[0]) return(FALSE);

	if (!sDir[0])
	{
		return(ExistFile(sFile));
	}

	char sPath[256];
	strcpy(sPath, sDir);

	int nLen = strlen(sPath);
	if (nLen > 0 && sPath[nLen - 1] == '\\')
	{
		sPath[nLen - 1] = '\0';
	}

	strcat(sPath, "\\");
	strcat(sPath, sFile);

	OFSTRUCT of;
	return(OpenFile(sPath, &of, OF_EXIST) != HFILE_ERROR);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	PlayMusic   [0x405150]
//
//	PURPOSE:	Plays the wave resource of the splash screen
//
// ----------------------------------------------------------------------- //

BOOL PlayMusic(const char* sSound)
{
	if (!sSound) return(FALSE);

	HMODULE hMod = GetModuleHandle(NULL);
	if (!hMod) return(FALSE);

	return(PlaySound(sSound, hMod, SND_RESOURCE | SND_ASYNC | SND_NODEFAULT));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	DoDisplayDialog   [0x405180]
//
//	PURPOSE:	Warns one time, makes the display modes, and runs the
//				DISPLAY dialog
//
// ----------------------------------------------------------------------- //

int DoDisplayDialog(HWND hWnd)
{
	if (!g_bDisplayWarned)
	{
		if (ErrorMsg(hWnd, 18, g_csCaption, MB_OKCANCEL) != IDOK)
		{
			return(FALSE);
		}

		g_bDisplayWarned = 1;
	}

	if (!g_pDisplayModes)
	{
		g_pDisplayModes = new CDisplayModes;

		if (!g_pDisplayModes->Init("", "autoexec.cfg"))
		{
			return(FALSE);
		}
	}

	if (g_pDisplayModes->m_renderers.GetCount() <= 0)
	{
		ErrorMsg(hWnd, 51, g_csCaption, MB_ICONEXCLAMATION);
		return(FALSE);
	}

	g_bDisplaySet = DialogBoxParam(g_hInst, "DISPLAY", hWnd, (DLGPROC)DisplayDlgProc, 0);

	return(g_bDisplaySet);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	DoCustomizeDialog   [0x4052c0]
//
//	PURPOSE:	Runs the CUSTOMIZE dialog
//
// ----------------------------------------------------------------------- //

int DoCustomizeDialog(HWND hWnd)
{
	return(DialogBoxParam(g_hInst, "CUSTOMIZE", hWnd, (DLGPROC)CustomizeDlgProc, 0));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	PaintSplash   [0x4052e0]
//
//	PURPOSE:	Stretches the splash DIB over the placeholder control
//
// ----------------------------------------------------------------------- //

void PaintSplash(HWND hWnd, BOOL bBackPal)
{
	HWND hCtrl = GetDlgItem(hWnd, 1003);

	if (!g_pDibMgr || !g_pDib || !hCtrl) return;

	RECT rc;
	GetWindowRect(hCtrl, &rc);

	POINT pt;
	pt.x = rc.left;
	pt.y = rc.top;
	ScreenToClient(hWnd, &pt);

	int nX = pt.x;
	int nY = pt.y;
	int nWidth  = rc.right - rc.left - 1;
	int nHeight = rc.bottom - rc.top - 1;

	HDC hDC = g_pDibMgr->GetDC(TRUE, bBackPal);

	SetStretchBltMode(hDC, COLORONCOLOR);

	g_pDib->Blt(hDC, nX, nY, nWidth, nHeight);

	g_pDibMgr->ReleaseDC(hDC);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ErrorMsg   [0x405420]
//
//	PURPOSE:	Displays an error message from the string table
//
// ----------------------------------------------------------------------- //

int ErrorMsg(HWND hWnd, int nStringID, const char* sCaption, UINT nType)
{
	char sText[256];
	strcpy(sText, "Error.");

	LoadString(g_hInst, nStringID, sText, 250);

	return(MessageBox(hWnd, sText, sCaption, nType));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ErrorMsg   [0x4054a0]
//
// ----------------------------------------------------------------------- //

int ErrorMsg(HWND hWnd, int nStringID, UINT nType)
{
	return(ErrorMsg(hWnd, nStringID, g_csCaption, nType));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	LaunchGame   [0x4054c0]
//
//	PURPOSE:	Builds the command line and starts CLIENT.EXE
//
// ----------------------------------------------------------------------- //

BOOL LaunchGame(char* sCmdLine, BOOL bMultiplayer)
{
	// Make sure the performance settings have been chosen...

	// RETAIL BUG: The result of the DETAIL dialog is not used (as in
	// Shogo's launcher). If the user cancels the dialog, the game starts
	// all the same.

	if (g_nNumRunsCfg <= 0 || g_nNumRuns <= 0 || g_bRestoreDefaults)
	{
#ifdef BLOOD2SRC_MODERN
		// B-1: Blood2.exe and Blood2NM.exe keep the detail settings of
		// autoexec.cfg. The launcher still shows the DETAIL dialog.
		// B-B05: the launcher does not start the game when the dialog
		// fails (-1) or ends with 0.
		if (s_nDirect == B1_LAUNCHER && DoDetailDialog(NULL) <= 0) return(FALSE);
#else
		DoDetailDialog(NULL);
#endif
	}


	// Make sure we have the game rez file...

	char* sGameRez  = GetGameRezFile();
	char* sSoundRez = GetSoundRezFile();

	if (!sGameRez || sGameRez[0] == '\0')
	{
		ErrorMsg(NULL, 17, g_csCaption, MB_ICONEXCLAMATION);
		return(FALSE);
	}


	// Build the command line...

	CString csCmd;
	csCmd = "CLIENT.EXE";

	if (g_bUseAddOn)
	{
		g_csWindowTitle.LoadString(60);
	}
	else
	{
		g_csWindowTitle.LoadString(57);
	}

	csCmd += " -windowtitle \"";
	csCmd += g_csWindowTitle;
	csCmd += "\"";
	csCmd += " -rez ";
	csCmd += sGameRez;

	if (sSoundRez && sSoundRez[0] != '\0')
	{
		csCmd += " -rez ";
		csCmd += sSoundRez;
	}

	csCmd += " -rez custom";
	csCmd += " -rez ";
	csCmd += g_csRezBase;
	csCmd += "p.rez";
	csCmd += " -rez ";
	csCmd += g_csRezBase;
	csCmd += "p2.rez";
	csCmd += " -rez ";
	csCmd += g_csRezBase;
	csCmd += "l.rez";

	if (g_bUseAddOn)
	{
		csCmd += " -rez ";
		csCmd += "Blood2Nm.rez";
		csCmd += " -rez ";
		csCmd += "Blood2Nm2.rez";
	}

	if (bMultiplayer)
	{
		csCmd += " +multiplayer 1";
	}
	else
	{
		csCmd += " +multiplayer 0";
	}

	CString csAdv = GetAdvancedCommands();
	if (csAdv.GetLength() != 0)
	{
		csCmd += " ";
		csCmd += csAdv;
	}

	if (g_bDisplaySet && g_pDisplayModes)
	{
		CString csDisplay = g_pDisplayModes->GetCommands();
		if (csDisplay.GetLength() != 0)
		{
			csCmd += " ";
			csCmd += csDisplay;
		}
	}

	CString csSound = Get3DSoundCommands();
	if (csSound.GetLength() != 0)
	{
		csCmd += " ";
		csCmd += csSound;
	}

	CString csRez = GetCustomRezCommands();
	if (csRez.GetLength() != 0)
	{
		csCmd += csRez;
	}

	if (g_bPerformanceSet)
	{
		CString csPerf;
		csPerf.Format(" ++globaldetail %i", g_nPerformanceLevel);
		csCmd += csPerf;
#ifdef BLOOD2SRC_MODERN
		// B-12: the player selected this level: the game keeps it
		csCmd += " ++DetailLayout 1";
#endif
	}

	csCmd += " ";
	csCmd += sCmdLine;
	csCmd += " ";
	csCmd += g_csCommands;


	// Holding SHIFT shows the command line...

	if (GetAsyncKeyState(VK_SHIFT) & 0x80000000)
	{
		if (MessageBox(NULL, csCmd, "Command Line String", MB_OKCANCEL) == IDCANCEL)
		{
			return(FALSE);
		}
	}


	// Start the game...

#ifdef BLOOD2SRC_MODERN
	// B-1: CLIENT.EXE by its full path beside the launcher, from a clean
	// STARTUPINFO (the launcher's own one has what Explorer, a shortcut
	// or Steam started it with). Then stay until the game stops: Steam's
	// overlay and Remote Play think that the game stopped when the
	// program that Steam started stops.
	// B-B10: the command line stays in csCmd's own buffer (retail copies
	// it into 1024 bytes on the stack, with no length test).
	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	BOOL bStarted = B1StartGame(csCmd.GetBuffer(csCmd.GetLength() + 1), &si, &pi);
	csCmd.ReleaseBuffer();

	if (!bStarted)
	{
		ErrorMsg(NULL, 6, g_csCaption, MB_ICONEXCLAMATION);
		return(FALSE);
	}

	// the launcher's sound stops when the game starts, as in retail,
	// where the launcher stopped
	PlaySound(NULL, NULL, 0);

	B1WaitForGame(&pi, s_nDirect != B1_LAUNCHER ? &s_nGameExitCode : NULL);
#else
	STARTUPINFO si;
	GetStartupInfo(&si);

	char sCmds[1024];
	strcpy(sCmds, csCmd);

	PROCESS_INFORMATION pi;

	if (!CreateProcess(NULL, sCmds, NULL, NULL, FALSE, CREATE_DEFAULT_ERROR_MODE | CREATE_NEW_PROCESS_GROUP, NULL, NULL, &si, &pi))
	{
		ErrorMsg(NULL, 6, g_csCaption, MB_ICONEXCLAMATION);
		return(FALSE);
	}
#endif

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	DoPreviewDialog   [0x4059a0]
//
//	PURPOSE:	Makes the movie and demo lists from the CD-ROM and runs
//				the applicable preview dialog
//
// ----------------------------------------------------------------------- //

BOOL DoPreviewDialog(HINSTANCE hInst, HWND hWnd)
{
	if (!hInst) return(FALSE);

	char chCdRom;

	{
		CWaitCursor wait;

		chCdRom = FindCdRom();

		if (!chCdRom)
		{
			ErrorMsg(hWnd, 10, g_csCaption, MB_ICONEXCLAMATION);
			return(FALSE);
		}
	}

	CString csMovies;
	csMovies += chCdRom;
	csMovies += ":\\Previews\\Movies";

	CString csDemos;
	csDemos += chCdRom;
	csDemos += ":\\Previews\\Demos";

	{
		CWaitCursor wait;

		if (g_pMovies)
		{
			delete g_pMovies;
			g_pMovies = NULL;
		}

		g_pMovies = new CPreviewList;

		if (!g_pMovies->Init("Movies.ini", csMovies))
		{
			if (g_pMovies)
			{
				delete g_pMovies;
				g_pMovies = NULL;
			}
		}

		if (g_pDemos)
		{
			delete g_pDemos;
			g_pDemos = NULL;
		}

		g_pDemos = new CPreviewList;

		if (!g_pDemos->Init("Demos.ini", csDemos))
		{
			if (g_pDemos)
			{
				delete g_pDemos;
				g_pDemos = NULL;
			}
		}
	}

	if (!g_pDemos && !g_pMovies)
	{
		ErrorMsg(hWnd, 11, g_csCaption, MB_ICONINFORMATION);
		return(FALSE);
	}

	CString csDialog = "PREVIEWS";

	// Two tests in each condition: retail loads both pointers first, and
	// the "MOVIES" test is reached from the "DEMOS" test (0x406a83).

	if (g_pDemos && !g_pMovies)
	{
		csDialog = "DEMOS";
	}
	else if (g_pMovies && !g_pDemos)
	{
		csDialog = "MOVIES";
	}

	DialogBoxParam(hInst, csDialog, hWnd, (DLGPROC)PreviewDlgProc, 0);

	if (g_pMovies)
	{
		delete g_pMovies;
		g_pMovies = NULL;
	}

	if (g_pDemos)
	{
		delete g_pDemos;
		g_pDemos = NULL;
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	PreviewDlgProc   [0x405ea0]
//
//	PURPOSE:	Dialog procedure for the PREVIEWS, MOVIES and DEMOS dialogs
//
// ----------------------------------------------------------------------- //

BOOL CALLBACK PreviewDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_INITDIALOG:
		{
			HICON hIcon = LoadIcon(g_hInst, "ICON");
			if (hIcon)
			{
				SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
			}

			HWND hList = GetDlgItem(hWnd, 1006);
			if (hList && g_pMovies)
			{
				g_pMovies->FillListBox(hList);
			}

			hList = GetDlgItem(hWnd, 1008);
			if (hList && g_pDemos)
			{
				g_pDemos->FillListBox(hList);
			}

			return(TRUE);
		}

		case WM_COMMAND:
		{
			if (wParam == 1)
			{
				EndDialog(hWnd, 0);
				return(TRUE);
			}

			if (wParam == 2)
			{
				EndDialog(hWnd, 0);
				return(TRUE);
			}

			if (wParam == 1002)
			{
				if (!g_pMovies) break;

				g_pMovies->RunSelected(GetDlgItem(hWnd, 1006));
				break;
			}

			if (wParam == 1004)
			{
				if (!g_pDemos) break;

				g_pDemos->RunSelected(GetDlgItem(hWnd, 1008));
				break;
			}

			UINT nCode = HIWORD(wParam);
			if (nCode == LBN_DBLCLK)
			{
				if ((wParam & 0xffff) == 1006)
				{
					SendMessage(hWnd, WM_COMMAND, 1002, 0);
				}
				else if ((wParam & 0xffff) == 1008)
				{
					SendMessage(hWnd, WM_COMMAND, 1004, 0);
				}
			}

			break;
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	DisplayDlgProc   [0x406030]
//
//	PURPOSE:	Dialog procedure for the DISPLAY dialog
//
// ----------------------------------------------------------------------- //

BOOL CALLBACK DisplayDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_INITDIALOG:
		{
			HICON hIcon = LoadIcon(g_hInst, "ICON");
			if (hIcon)
			{
				SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
			}

			if (g_pDisplayModes)
			{
				g_pDisplayModes->FillLists(GetDlgItem(hWnd, 1034),
					GetDlgItem(hWnd, 1032), GetDlgItem(hWnd, 1033));

				g_pDisplayModes->UpdateLists(GetDlgItem(hWnd, 1034),
					GetDlgItem(hWnd, 1032), GetDlgItem(hWnd, 1033));
			}

			return(TRUE);
		}

		case WM_COMMAND:
		{
			if (wParam == 1)
			{
				if (g_pDisplayModes)
				{
					g_pDisplayModes->UpdateLists(GetDlgItem(hWnd, 1034),
						GetDlgItem(hWnd, 1032), GetDlgItem(hWnd, 1033));
				}

				EndDialog(hWnd, 1);
				return(TRUE);
			}

			if (wParam == 2)
			{
				if (g_pDisplayModes)
				{
					g_pDisplayModes->m_pCurRenderer = NULL;
				}

				EndDialog(hWnd, 0);
				return(TRUE);
			}

			if (HIWORD(wParam) == LBN_SELCHANGE)
			{
				if (g_pDisplayModes)
				{
					g_pDisplayModes->UpdateLists(GetDlgItem(hWnd, 1034),
						GetDlgItem(hWnd, 1032), GetDlgItem(hWnd, 1033));
				}
			}

			return(TRUE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	HitTest   [0x406190]
//
//	PURPOSE:	Finds the web link under the mouse, and sets the cursor
//
// ----------------------------------------------------------------------- //

int HitTest(HWND hWnd, UINT nFlags, int x, int y)
{
	if (!hWnd) return(0);

	if (x >= g_rcWebLith.left && x <= g_rcWebLith.right &&
		y >= g_rcWebLith.top && y <= g_rcWebLith.bottom)
	{
		if (nFlags & 1)
		{
			if (g_hCursorClick) SetCursor(g_hCursorClick);
		}
		else
		{
			if (g_hCursorHand) SetCursor(g_hCursorHand);
		}

		return(1);
	}

	if (x >= g_rcWebChosen.left && x <= g_rcWebChosen.right &&
		y >= g_rcWebChosen.top && y <= g_rcWebChosen.bottom)
	{
		if (nFlags & 1)
		{
			if (g_hCursorClick) SetCursor(g_hCursorClick);
		}
		else
		{
			if (g_hCursorHand) SetCursor(g_hCursorHand);
		}

		return(2);
	}

	SetCursor(g_hCursorArrow);

	return(0);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ParseAutoexec   [0x406260]
//
//	PURPOSE:	Pulls the UseDx6Commands and NumRuns settings back out of
//				autoexec.cfg
//
// ----------------------------------------------------------------------- //

BOOL ParseAutoexec(const char* sFile)
{
	if (!sFile) return(FALSE);

	OFSTRUCT of;
	if (OpenFile(sFile, &of, OF_EXIST) == HFILE_ERROR) return(FALSE);

	FILE* pFile = fopen(sFile, "r");
	if (!pFile) return(FALSE);

	char sLine[512];
	char sDx6[64];
	char sNumRuns[64];

	BOOL bDx6     = FALSE;
	BOOL bNumRuns = FALSE;

	strcpy(sDx6, "1");
	strcpy(sNumRuns, "0");

	while (fgets(sLine, 512, pFile))
	{
		char* pPos = sLine;
		if (sLine[0] == '"')
		{
			pPos = &sLine[1];
		}

		if (strnicmp(pPos, "UseDx6Commands", 14) == 0)
		{
			pPos += 14;
			while (*pPos == '"' || *pPos == ' ')
			{
				pPos++;
			}

#ifdef BLOOD2SRC_MODERN
			BB07CfgValue(sDx6, sizeof(sDx6), pPos);		// B-B07
#else
			strcpy(sDx6, pPos);

			char* pEnd = &sDx6[strlen(sDx6) - 1];
			while ((*pEnd == '"' || *pEnd == '\n') && pEnd > sDx6)
			{
				pEnd--;
			}

			pEnd[1] = '\0';
#endif

			bDx6 = TRUE;
		}
		else if (strnicmp(pPos, "NumRuns", 7) == 0)
		{
			pPos += 7;
			while (*pPos == '"' || *pPos == ' ')
			{
				pPos++;
			}

#ifdef BLOOD2SRC_MODERN
			BB07CfgValue(sNumRuns, sizeof(sNumRuns), pPos);	// B-B07
#else
			strcpy(sNumRuns, pPos);

			char* pEnd = &sNumRuns[strlen(sNumRuns) - 1];
			while ((*pEnd == '"' || *pEnd == '\n') && pEnd > sNumRuns)
			{
				pEnd--;
			}

			pEnd[1] = '\0';
#endif

			bNumRuns = TRUE;
		}

		if (bDx6 && bNumRuns) break;
	}

	// RETAIL BUG: the UseDx6Commands value (sDx6) is read but not used.

	g_nNumRunsCfg = atoi(sNumRuns);

	fclose(pFile);

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	DoDetailDialog   [0x4064b0]
//
//	PURPOSE:	Runs the performance/detail settings dialog
//
// ----------------------------------------------------------------------- //

int DoDetailDialog(HWND hWnd)
{
	return(DialogBoxParam(g_hInst, "DETAIL", hWnd, (DLGPROC)DetailDlgProc, 0));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	DoAdvancedDialog   [0x4064d0]
//
//	PURPOSE:	Runs the advanced options dialog, warning the user the
//				first time
//
// ----------------------------------------------------------------------- //

int DoAdvancedDialog(HWND hWnd)
{
	if (!g_pRegMgr->Get("AdvWarning", 0))
	{
		if (ErrorMsg(hWnd, 50, "Advanced Options", MB_OKCANCEL) != IDOK)
		{
			return(0);
		}
	}

	int nResult = DialogBoxParam(g_hInst, "ADVANCED", hWnd, (DLGPROC)AdvancedDlgProc, 0);

	g_pRegMgr->Set("AdvWarning", 1);

	return(nResult);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	LoadCommands   [0x406540]
//
//	PURPOSE:	Loads the persisted extra command-line string
//
// ----------------------------------------------------------------------- //

void LoadCommands()
{
	if (!g_pRegMgr) return;

	g_bSaveCommands = g_pRegMgr->Get("Save Commands", 0);
	if (!g_bSaveCommands) return;

	char sBuf[254];
	UINT dwSize = 254;
	sBuf[0] = '\0';

	g_pRegMgr->Get("Commands", sBuf, dwSize, NULL);

	g_csCommands = sBuf;
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	InitCommandControls   [0x4065b0]
//
//	PURPOSE:	Seeds the advanced dialog's command-line controls from the
//				registry
//
// ----------------------------------------------------------------------- //

void InitCommandControls(HWND hWnd)
{
	if (!hWnd) return;
	if (!g_pRegMgr) return;

	g_bSaveCommands = g_pRegMgr->Get("Save Commands", 0);

	CheckDlgButton(hWnd, 1043, g_bSaveCommands != 0);

	if (!g_bSaveCommands) return;

	char sBuf[254];
	UINT dwSize = 254;
	sBuf[0] = '\0';

	g_pRegMgr->Get("Commands", sBuf, dwSize, NULL);

	g_csCommands = sBuf;
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	SaveCommandControls   [0x406640]
//
//	PURPOSE:	Persists the advanced dialog's command-line settings
//
// ----------------------------------------------------------------------- //

void SaveCommandControls(HWND hWnd)
{
	if (!hWnd) return;
	if (!g_pRegMgr) return;

	g_bSaveCommands = (IsDlgButtonChecked(hWnd, 1043) == BST_CHECKED);
	g_pRegMgr->Set("Save Commands", g_bSaveCommands);

	if (!g_bSaveCommands) return;

	char sBuf[256];
	strcpy(sBuf, g_csCommands);

	g_pRegMgr->Set("Commands", sBuf);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	DetailDlgProc   [0x4066d0]
//
//	PURPOSE:	Dialog procedure for the performance/detail settings dialog
//
// ----------------------------------------------------------------------- //

BOOL CALLBACK DetailDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_INITDIALOG:
		{
			HICON hIcon = LoadIcon(g_hInst, "ICON");
			if (hIcon)
			{
				SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
			}
			return(TRUE);
		}

		case WM_COMMAND:
		{
			if (wParam == 1045)
			{
				g_bPerformanceSet = 1;
				g_nPerformanceLevel = 0;
				EndDialog(hWnd, 1);
				return(TRUE);
			}
			else if (wParam == 1047)
			{
				g_bPerformanceSet = 1;
				g_nPerformanceLevel = 1;
				EndDialog(hWnd, 1);
				return(TRUE);
			}
			else if (wParam == 1048)
			{
				g_bPerformanceSet = 1;
				g_nPerformanceLevel = 2;
				EndDialog(hWnd, 1);
				return(TRUE);
			}

			return(TRUE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	OpenWebLink   [0x4067b0]
//
//	PURPOSE:	Opens a URL or a file (from the string table) with the
//				program that the shell gives for it
//
// ----------------------------------------------------------------------- //

BOOL OpenWebLink(HWND hWnd, int nUrlID, int nErrID)
{
	CString csUrl;

	if (!csUrl.LoadString(nUrlID))
	{
		return(FALSE);
	}

	if (ShellExecute(hWnd, NULL, csUrl, NULL, NULL, SW_SHOWNORMAL) <= (HINSTANCE)32)
	{
		if (nErrID > 0)
		{
			ErrorMsg(hWnd, nErrID, g_csCaption, MB_ICONEXCLAMATION);
		}

		return(FALSE);
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	AdvancedDlgProc   [0x406890]
//
//	PURPOSE:	Dialog procedure for the advanced options dialog
//
// ----------------------------------------------------------------------- //

BOOL CALLBACK AdvancedDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_INITDIALOG:
		{
			HICON hIcon = LoadIcon(g_hInst, "ICON");
			if (hIcon)
			{
				SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);
			}

			InitCommandControls(hWnd);

			CheckDlgButton(hWnd, 1051, g_bDisableMusic != 0);
			CheckDlgButton(hWnd, 1050, g_bDisableSound != 0);
			CheckDlgButton(hWnd, 1055, g_bDisableMovies != 0);
			CheckDlgButton(hWnd, 1056, g_bDisableLightMap != 0);
			CheckDlgButton(hWnd, 1059, g_bDisableDx6Cmds != 0);
			CheckDlgButton(hWnd, 1057, g_bDisableFog != 0);
			CheckDlgButton(hWnd, 1061, g_bDisableLines != 0);
			CheckDlgButton(hWnd, 1063, g_bDisableModelFB != 0);
			CheckDlgButton(hWnd, 1067, g_bDisableJoystick != 0);
			CheckDlgButton(hWnd, 1052, g_bEnableOptSurf != 0);
			CheckDlgButton(hWnd, 1054, g_bRestoreDefaults != 0);
			CheckDlgButton(hWnd, 1058, g_bEnableTripBuf != 0);
			CheckDlgButton(hWnd, 1060, g_bEnableTjuncs != 0);
			CheckDlgButton(hWnd, 1062, g_bEnableMipSharp != 0);
			CheckDlgButton(hWnd, 1065, g_bEnablePixDub != 0);
			CheckDlgButton(hWnd, 1070, g_bEnableMultiTex != 0);

			SetDlgItemText(hWnd, 1042, g_csCommands);

			return(TRUE);
		}

		case WM_COMMAND:
		{
			if (wParam == 1)
			{
				char sBuf[255];
				GetDlgItemText(hWnd, 1042, sBuf, 255);
				g_csCommands = sBuf;

				SaveCommandControls(hWnd);

				g_bDisableMusic     = IsDlgButtonChecked(hWnd, 1051) == 1;
				g_bDisableSound     = IsDlgButtonChecked(hWnd, 1050) == 1;
				g_bDisableMovies    = IsDlgButtonChecked(hWnd, 1055) == 1;
				g_bDisableLightMap  = IsDlgButtonChecked(hWnd, 1056) == 1;
				g_bDisableDx6Cmds   = IsDlgButtonChecked(hWnd, 1059) == 1;
				g_bDisableFog       = IsDlgButtonChecked(hWnd, 1057) == 1;
				g_bDisableLines     = IsDlgButtonChecked(hWnd, 1061) == 1;
				g_bDisableModelFB   = IsDlgButtonChecked(hWnd, 1063) == 1;
				g_bDisableJoystick  = IsDlgButtonChecked(hWnd, 1067) == 1;
				g_bEnableOptSurf    = IsDlgButtonChecked(hWnd, 1052) == 1;
				g_bRestoreDefaults  = IsDlgButtonChecked(hWnd, 1054) == 1;
				g_bEnableTripBuf    = IsDlgButtonChecked(hWnd, 1058) == 1;
				g_bEnableMipSharp   = IsDlgButtonChecked(hWnd, 1062) == 1;
				g_bEnableTjuncs     = IsDlgButtonChecked(hWnd, 1060) == 1;
				g_bEnablePixDub     = IsDlgButtonChecked(hWnd, 1065) == 1;
				g_bEnableMultiTex   = IsDlgButtonChecked(hWnd, 1070) == 1;

				EndDialog(hWnd, 1);
				return(TRUE);
			}
			else if (wParam == 2)
			{
				EndDialog(hWnd, 0);
				return(TRUE);
			}
			else if (wParam == 1069)
			{
				DialogBoxParam(g_hInst, "ADV_HELP", hWnd, (DLGPROC)AdvHelpDlgProc, 0);
				return(TRUE);
			}
			else if (wParam == 1066)
			{
				DialogBoxParam(g_hInst, "ADV_3D", hWnd, (DLGPROC)Adv3DDlgProc, 0);
				return(TRUE);
			}
			else if (wParam == 1068)
			{
				Do3DSoundSetup(g_hInst, hWnd, 1);
				return(TRUE);
			}

			return(TRUE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	GetAdvancedCommands   [0x406cd0]
//
//	PURPOSE:	Builds the console-variable command line implied by the
//				advanced options check boxes
//
// ----------------------------------------------------------------------- //

CString GetAdvancedCommands()
{
	CString csCommands;

	if (g_bDisableMusic)
		csCommands += " +DisableMusic 1";

	if (g_bDisableSound)
		csCommands += " +DisableSound 1";

	if (g_bDisableMovies)
		csCommands += " +DisableMovies 1";

	if (g_bDisableLightMap)
		csCommands += " +DisableLightMap 1";

	if (g_bDisableDx6Cmds)
		csCommands += " +DisableDx6Cmds 1";

	if (g_bDisableFog)
		csCommands += " +DisableFog 1";

	if (g_bDisableLines)
		csCommands += " +DisableLines 1";

	if (g_bDisableModelFB)
		csCommands += " +DisableModelFB 1";

	if (g_bDisableJoystick)
		csCommands += " +DisableJoystick 1";

	if (g_bEnableOptSurf)
		csCommands += " +EnableOptSurf 1";

	if (g_bEnableTripBuf)
		csCommands += " +EnableTripBuf 1";

	if (g_bEnableTjuncs)
		csCommands += " +EnableTjuncs 1";

	if (g_bEnableMipSharp)
		csCommands += " +EnableMipSharp 1";

	if (g_bEnablePixDub)
		csCommands += " +EnablePixDub 1";

	if (g_bEnableMultiTex)
		csCommands += " +EnableMultiTex 1";

	if (g_bRestoreDefaults)
		csCommands += " -config defaults.cfg";

	return csCommands;
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	SetGameTitle   [0x406eb0]
//
//	PURPOSE:	Sets the caption of the main dialog for the game that is
//				selected (IDS 69 "Blood2: Nightmares", IDS 68 "Blood2:
//				The Chosen")
//
// ----------------------------------------------------------------------- //

void SetGameTitle(HWND hWnd)
{
	if (!hWnd) return;

	if (g_bUseAddOn)
	{
		SetDlgTitle(hWnd, 69);
	}
	else
	{
		SetDlgTitle(hWnd, 68);
	}
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	SetDlgTitle   [0x406ee0]
//
//	PURPOSE:	Sets the caption of a window from the string table
//
// ----------------------------------------------------------------------- //

void SetDlgTitle(HWND hWnd, int nStringID)
{
	char sTitle[128];

	if (!hWnd) return;

	if (LoadString(g_hInst, nStringID, sTitle, 125) > 0)
	{
		SetWindowText(hWnd, sTitle);
	}
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	OnUseAddOn   [0x406f30]
//
//	PURPOSE:	The user changed the game selection (the check box 1079):
//				sets up the main dialog again and repaints it
//
// ----------------------------------------------------------------------- //

void OnUseAddOn(HWND hWnd)
{
	if (!hWnd) return;

	g_bUseAddOn = IsDlgButtonChecked(hWnd, 1079) == 1;

	InitGameDlg(hWnd);

	InvalidateRect(hWnd, NULL, FALSE);
	UpdateWindow(hWnd);
}



// EOF...
