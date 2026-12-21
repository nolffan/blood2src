/****************************************************************************
;
;	 MODULE:		DLGCUSTOM (.CPP)
;
;	PURPOSE:		The CUSTOMIZE dialog: the custom .rez files
;
;	COMMENT:		Copyright (c) 1998, Monolith Productions Inc.
;
****************************************************************************/

// BLOOD2.EXE 0x401590 .. 0x402040 (Shogo.exe 0x4013b0 .. 0x401f30). The
// user selects .rez files from the
// Custom directory. The launcher gives them to the game with "-rez".
// The selection is kept in the registry ("Save Rez Files", "Rez Files").
// SaveRezFiles and LoadRezFiles use the global g_pRegMgr, as in NOLF's
// dlgcustom.cpp (Shogo's use a local CRegMgr object).
//
// 0x401590 .. 0x4015d0 are the compiler's static object functions for
// g_lstRezFiles (constructor, atexit registration, destructor).


// Includes...

#include "StdAfx.h"
#include "direct.h"
#include "io.h"
#include "launcher.h"


// Globals...

CStringList	g_lstRezFiles;							// 0x430a30
int			g_bSaveRezFiles;						// 0x430a4c


// Prototypes...

int		FillAvailableRezList(HWND hList);
int		FillSelectedRezList(HWND hList);
BOOL	AddSelectedRez(HWND hAvail, HWND hSel);
BOOL	RemoveSelectedRez(HWND hAvail, HWND hSel);
BOOL	IsRezInList(HWND hList, const char* sRez);
BOOL	CanAddRez(HWND hAvail, HWND hSel);
BOOL	CanRemoveRez(HWND hAvail, HWND hSel);
void	UpdateRezButtons(HWND hWnd);
int		SaveRezList(HWND hList);
void	SaveRezFiles(HWND hWnd);


// Functions...

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	CustomizeDlgProc   [0x4013f0]
//
//	PURPOSE:	Dialog proc for the CUSTOMIZE dialog
//
// ----------------------------------------------------------------------- //

BOOL CALLBACK CustomizeDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_INITDIALOG:
		{
			LoadRezFiles();

			HICON hIcon = LoadIcon(g_hInst, "ICON");
			if (hIcon) SendMessage(hWnd, WM_SETICON, ICON_BIG, (LPARAM)hIcon);

			if (FillAvailableRezList(GetDlgItem(hWnd, 1039)) <= 0)
			{
				ErrorMsg(hWnd, 16, 0);
				EndDialog(hWnd, 0);
			}
			else
			{
				FillSelectedRezList(GetDlgItem(hWnd, 1040));
				UpdateRezButtons(hWnd);
			}

			CheckDlgButton(hWnd, 1043, g_bSaveRezFiles != 0);
			return(TRUE);
		}

		case WM_COMMAND:
		{
			if (wParam == IDOK)
			{
				SaveRezList(GetDlgItem(hWnd, 1040));
				SaveRezFiles(hWnd);
				EndDialog(hWnd, 1);
				return(TRUE);
			}

			if (wParam == IDCANCEL)
			{
				EndDialog(hWnd, 0);
				return(TRUE);
			}

			if (wParam == 1037) goto AddRez;
			if (wParam == 1038) goto RemoveRez;

			if (HIWORD(wParam) == LBN_SELCHANGE)
			{
				UpdateRezButtons(hWnd);
				return(TRUE);
			}

			if (HIWORD(wParam) == LBN_DBLCLK)
			{
				if (LOWORD(wParam) == 1039)
				{
AddRez:
					AddSelectedRez(GetDlgItem(hWnd, 1039), GetDlgItem(hWnd, 1040));
					UpdateRezButtons(hWnd);
					return(TRUE);
				}

				if (LOWORD(wParam) == 1040)
				{
RemoveRez:
					RemoveSelectedRez(GetDlgItem(hWnd, 1039), GetDlgItem(hWnd, 1040));
					UpdateRezButtons(hWnd);
					return(TRUE);
				}
			}

			return(TRUE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FillAvailableRezList   [0x4015c0]
//
//	PURPOSE:	Adds each .rez file in the Custom directory to the list.
//				Returns the number of files.
//
// ----------------------------------------------------------------------- //

int FillAvailableRezList(HWND hList)
{
	if (!hList) return(0);

	SendMessage(hList, LB_RESETCONTENT, 0, 0);

	// chdir, not _chdir: OLDNAMES.LIB gives _chdir. The linker finds
	// _chdir in LIBCMT.LIB in its second pass, thus after the libraries
	// of Monolith, as in the retail image (0x4180a0). strupr
	// (launcher.cpp) and stricmp (Utils.cpp) are the same.

	if (chdir("Custom") != 0) return(0);

	long hFind;
	struct _finddata_t fileinfo;

	hFind = _findfirst("*.rez", &fileinfo);
	if (hFind == -1)
	{
		chdir("..");
		return(0);
	}

	SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)fileinfo.name);
	int  nCount = 1;
	BOOL bLoop  = TRUE;

	while (bLoop)
	{
		if (_findnext(hFind, &fileinfo) != 0)
		{
			bLoop = FALSE;
		}
		else
		{
			SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)fileinfo.name);
			nCount++;
		}
	}

	chdir("..");

	return(nCount);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FillSelectedRezList   [0x4016b0]
//
//	PURPOSE:	Adds each file of g_lstRezFiles to the list
//
// ----------------------------------------------------------------------- //

int FillSelectedRezList(HWND hList)
{
	if (!hList) return(0);

	SendMessage(hList, LB_RESETCONTENT, 0, 0);

	int nCount = 0;
	POSITION pos = g_lstRezFiles.GetHeadPosition();

	while (pos)
	{
		CString csRez = g_lstRezFiles.GetNext(pos);
		SendMessage(hList, LB_ADDSTRING, 0, (LPARAM)(const char*)csRez);
		nCount++;
	}

	return(nCount);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	AddSelectedRez   [0x401760]
//
//	PURPOSE:	Adds the selected file of hAvail to hSel
//
// ----------------------------------------------------------------------- //

BOOL AddSelectedRez(HWND hAvail, HWND hSel)
{
	if (!hAvail) return(FALSE);
	if (!hSel) return(FALSE);

	int nIndex = SendMessage(hAvail, LB_GETCURSEL, 0, 0);
	if (nIndex == LB_ERR) return(FALSE);

	char sRez[256];
	if (SendMessage(hAvail, LB_GETTEXT, nIndex, (LPARAM)sRez) == LB_ERR) return(FALSE);

	if (IsRezInList(hSel, sRez)) return(TRUE);

	return(SendMessage(hSel, LB_ADDSTRING, 0, (LPARAM)sRez) != LB_ERR);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	RemoveSelectedRez   [0x401820]
//
//	PURPOSE:	Removes the selected file from hSel
//
// ----------------------------------------------------------------------- //

BOOL RemoveSelectedRez(HWND hAvail, HWND hSel)
{
	if (!hAvail) return(FALSE);
	if (!hSel) return(FALSE);

	int nIndex = SendMessage(hSel, LB_GETCURSEL, 0, 0);
	if (nIndex == LB_ERR) return(FALSE);

	if (SendMessage(hSel, LB_DELETESTRING, nIndex, 0) == LB_ERR) return(FALSE);

	if (SendMessage(hSel, LB_SETCURSEL, nIndex, 0) == LB_ERR)
	{
		if (nIndex > 0)
		{
			SendMessage(hSel, LB_SETCURSEL, nIndex - 1, 0);
		}
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	IsRezInList   [0x4018a0]
//
//	PURPOSE:	Determines if the given file is in the list
//
// ----------------------------------------------------------------------- //

BOOL IsRezInList(HWND hList, const char* sRez)
{
	if (!hList) return(FALSE);
	if (!sRez) return(FALSE);

	int nCount = SendMessage(hList, LB_GETCOUNT, 0, 0);
	if (nCount == LB_ERR) return(FALSE);

	char sText[256];

	for (int i = 0; i < nCount; i++)
	{
		if (SendMessage(hList, LB_GETTEXT, i, (LPARAM)sText) != LB_ERR)
		{
			if (strcmp(sRez, sText) == 0) return(TRUE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	CanAddRez   [0x401970]
//
//	PURPOSE:	Determines if the "Add" button can be used
//
// ----------------------------------------------------------------------- //

BOOL CanAddRez(HWND hAvail, HWND hSel)
{
	if (!hAvail) return(FALSE);
	if (!hSel) return(FALSE);

	int nIndex = SendMessage(hAvail, LB_GETCURSEL, 0, 0);
	if (nIndex == LB_ERR) return(FALSE);

	char sRez[256];
	if (SendMessage(hAvail, LB_GETTEXT, nIndex, (LPARAM)sRez) == LB_ERR) return(FALSE);

	return(!IsRezInList(hSel, sRez));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	CanRemoveRez   [0x401a10]
//
//	PURPOSE:	Determines if the "Remove" button can be used
//
// ----------------------------------------------------------------------- //

BOOL CanRemoveRez(HWND hAvail, HWND hSel)
{
	if (!hAvail) return(FALSE);
	if (!hSel) return(FALSE);

	return(SendMessage(hSel, LB_GETCURSEL, 0, 0) != LB_ERR);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	UpdateRezButtons   [0x401a40]
//
//	PURPOSE:	Enables or disables the "Add" and "Remove" buttons
//
// ----------------------------------------------------------------------- //

void UpdateRezButtons(HWND hWnd)
{
	if (!hWnd) return;

	EnableWindow(GetDlgItem(hWnd, 1037), CanAddRez(GetDlgItem(hWnd, 1039), GetDlgItem(hWnd, 1040)));
	EnableWindow(GetDlgItem(hWnd, 1038), CanRemoveRez(GetDlgItem(hWnd, 1039), GetDlgItem(hWnd, 1040)));
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	SaveRezList   [0x401ab0]
//
//	PURPOSE:	Copies the files of the list to g_lstRezFiles
//
// ----------------------------------------------------------------------- //

int SaveRezList(HWND hList)
{
	if (!hList) return(0);

	g_lstRezFiles.RemoveAll();

	int nCount = SendMessage(hList, LB_GETCOUNT, 0, 0);
	if (nCount == LB_ERR) return(0);

	int  nAdded = 0;
	char sRez[256];

	for (int i = 0; i < nCount; i++)
	{
		if (SendMessage(hList, LB_GETTEXT, i, (LPARAM)sRez) != LB_ERR)
		{
			g_lstRezFiles.AddTail(sRez);
			nAdded++;
		}
	}

	return(nAdded);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	SaveRezFiles   [0x401b50]
//
//	PURPOSE:	Writes the check box and the file list to the registry
//
// ----------------------------------------------------------------------- //

void SaveRezFiles(HWND hWnd)
{
	if (!g_pRegMgr) return;

	BOOL bSave = (IsDlgButtonChecked(hWnd, 1043) == BST_CHECKED);

	g_pRegMgr->Set("Save Rez Files", (DWORD)bSave);

	if (!bSave) return;

	char sRezFiles[2048];
	sRezFiles[0] = '\0';

	POSITION pos = g_lstRezFiles.GetHeadPosition();

	while (pos)
	{
		CString csRez = g_lstRezFiles.GetNext(pos);

		if (!csRez.IsEmpty())
		{
			// RETAIL BUG: there is no length check. Many files, or long
			// names, write past the end of sRezFiles (2048 bytes, on the
			// stack).

#ifdef BLOOD2SRC_MODERN
			// B-B06: a name that does not fit (with its "|") is not
			// saved, and the names after it are not saved
			int nUsed = strlen(sRezFiles);
			int nNeed = csRez.GetLength() + (sRezFiles[0] ? 1 : 0);
			if (nUsed + nNeed >= (int)sizeof(sRezFiles)) break;
#endif
			if (sRezFiles[0]) strcat(sRezFiles, "|");
			strcat(sRezFiles, csRez);
		}
	}

	g_pRegMgr->Set("Rez Files", sRezFiles);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	LoadRezFiles   [0x401cd0]
//
//	PURPOSE:	Reads the file list from the registry to g_lstRezFiles
//
// ----------------------------------------------------------------------- //

void LoadRezFiles()
{
	if (!g_pRegMgr) return;

	g_lstRezFiles.RemoveAll();

	DWORD dwSave = g_pRegMgr->Get("Save Rez Files", (DWORD)0);

	if (!dwSave)
	{
		g_bSaveRezFiles = 0;
		return;
	}

	g_bSaveRezFiles = 1;

	UINT nSize = 2046;
	char sRez[128];
	char sRezFiles[2048];
	sRezFiles[0] = '\0';

	g_pRegMgr->Get("Rez Files", sRezFiles, nSize, NULL);

	if (strlen(sRezFiles) == 0) return;

	int nIndex = 0;
	sRez[0] = '\0';

	if (sRezFiles[0])
	{
		char* pPos = sRezFiles;

		do
		{
			if (*pPos == '|')
			{
#ifdef BLOOD2SRC_MODERN
				// B-B06: a name that is too long for sRez is not used
				if (nIndex >= (int)sizeof(sRez)) nIndex = 0;
#endif
				sRez[nIndex] = '\0';

				if (strlen(sRez) > 0)
				{
					g_lstRezFiles.AddTail(sRez);
					sRez[0] = '\0';
				}

				nIndex = 0;
			}
			else
			{
				// RETAIL BUG: nIndex has no limit. A name of more than
				// 127 characters in "Rez Files" writes past the end of
				// sRez (128 bytes, on the stack).

#ifdef BLOOD2SRC_MODERN
				// B-B06: the characters after the end of sRez are only
				// counted (the name is not used, above and below)
				if (nIndex < (int)sizeof(sRez) - 1) sRez[nIndex] = *pPos;
				if (nIndex < (int)sizeof(sRez)) nIndex++;
#else
				sRez[nIndex] = *pPos;
				nIndex++;
#endif
			}

			pPos++;
		}
		while (*pPos);
	}

#ifdef BLOOD2SRC_MODERN
	if (nIndex >= (int)sizeof(sRez)) nIndex = 0;	// B-B06 (above)
#endif
	sRez[nIndex] = '\0';

	if (strlen(sRez) > 0)
	{
		g_lstRezFiles.AddTail(sRez);
		sRez[0] = '\0';
	}
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	GetCustomRezCommands   [0x401e50]
//
//	PURPOSE:	Makes the " -rez custom\<file>" command line options
//
// ----------------------------------------------------------------------- //

CString GetCustomRezCommands()
{
	CString csCommands;

	POSITION pos = g_lstRezFiles.GetHeadPosition();

	while (pos)
	{
		CString csRez = g_lstRezFiles.GetNext(pos);

		if (!csRez.IsEmpty())
		{
			csCommands += " -rez ";
			csCommands += "custom\\";
			csCommands += csRez;
		}
	}

	return(csCommands);
}
