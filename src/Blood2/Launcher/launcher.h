/****************************************************************************
;
;	 MODULE:		LAUNCHER (.H)
;
;	PURPOSE:		BLOOD2.EXE launcher - the shared declarations
;
;	COMMENT:		Copyright (c) 1999, Monolith Productions Inc.
;
****************************************************************************/

// This header has the globals and the functions that more than one file
// uses. The classes of a file are in the header of that file
// (dlgdisplay.h, dlgsound.h, preview.h). The library classes are in
// src/lithshared/ (RegMgr through StdAfx.h; DibMgr in launcher.cpp). The
// retail address of each item is in its comment.
//
// The control ids and the string ids are numbers in the code (as in the
// retail source).

#ifndef _LAUNCHER_H_
#define _LAUNCHER_H_


// Forward declarations...

class CRegMgr;
class CDibMgr;
class CDib;
class CDibPal;
class CPreviewList;
class CDisplayModes;


// Globals (launcher.cpp)...

extern	CWinApp			theApp;						// 0x430a58
extern	CString			g_csCommands;				// 0x430b30
extern	CString			g_csCaption;				// 0x430c80
extern	CString			g_csRez1;					// 0x430ce0
extern	CString			g_csRez2;					// 0x430cc8
extern	char			g_sDir[256];				// 0x430b38
extern	char			g_sCdRomPath[64];			// 0x430c88
extern	HINSTANCE		g_hInst;					// 0x430ce8
extern	CDibMgr*		g_pDibMgr;					// 0x430cec
extern	CDibPal*		g_pPal;						// 0x430cf0
extern	CDib*			g_pDib;						// 0x430cf4
extern	CRegMgr*		g_pRegMgr;					// 0x430cf8
extern	CPreviewList*	g_pMovies;					// 0x430cfc
extern	CPreviewList*	g_pDemos;					// 0x430d00
extern	CDisplayModes*	g_pDisplayModes;			// 0x430d04
extern	HCURSOR			g_hCursorHand;				// 0x430d08
extern	HCURSOR			g_hCursorClick;				// 0x430d0c
extern	HCURSOR			g_hCursorArrow;				// 0x430d10


// Prototypes (cdcheck.cpp)...

BOOL	CheckCd(HWND hWnd);																	// 0x401000
BOOL	CheckAddOnCd(HWND hWnd);															// 0x401150
BOOL	ExistFile(const char* sFile);														// 0x4012c0
char	FindCdRom();																		// 0x401310
char	FindAddOnCdRom();																	// 0x401450


// Prototypes (dlgcustom.cpp)...

BOOL	CALLBACK CustomizeDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void	LoadRezFiles();
CString	GetCustomRezCommands();


// Prototypes (dlghelp.cpp)...

BOOL	CALLBACK AdvHelpDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);		// 0x406f70
BOOL	CALLBACK Adv3DDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);			// 0x407040


// Prototypes (launcher.cpp)...

BOOL	RunProgram(const char* sDir, const char* sFile);									// 0x4048c0
int		ErrorMsg(HWND hWnd, int nStringID, const char* sCaption, UINT nType);				// 0x405420
int		ErrorMsg(HWND hWnd, int nStringID, UINT nType);										// 0x4054a0


// EOF...

#endif
