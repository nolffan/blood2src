/****************************************************************************
;
;	 MODULE:		CDCHECK (.CPP)
;
;	PURPOSE:		CD-ROM detection for the Blood II launcher
;
;	COMMENT:		Copyright (c) 1999, Monolith Productions Inc.
;
****************************************************************************/

// BLOOD2.EXE 0x401000 .. 0x401590. The Blood II CD is the disc that has
// the file of IDS 59 (\GAME\BLOOD2.EXE) on it. The Nightmare Levels CD is
// the disc that has the file of IDS 73 (\GAME\BLOOD2NM.REZ) on it. The
// CD-ROM drive letter can come from the registry ("CdRom Drive"); if it
// does not, all the drives from A to Z are examined.
//
// This file is between Shogo's cdcheck.cpp and NOLF's: the registry is the
// global g_pRegMgr, and there are two checks (CheckCd, CheckAddOnCd).
//
// The function at 0x401580 is the compiler's unwind funclet for the
// CWaitCursor objects.


// Includes...

#include "StdAfx.h"
#include "stdio.h"
#include "launcher.h"


// Globals...

char	g_chCdRom = 0;								// 0x430a28 (data)


// Prototypes...

BOOL	FindCd();
BOOL	FindAddOnCd();


// Functions...

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	CheckCd   [0x401000]
//
//	PURPOSE:	Makes sure the Blood II CD is in a drive. Asks the user to
//				insert it until it is found or the user cancels.
//
// ----------------------------------------------------------------------- //

BOOL CheckCd(HWND hWnd)
{
	{
		CWaitCursor wait;
		if (FindCd()) return(TRUE);
	}

	while (1)
	{
		char sMsg[128];

		if (!LoadString(g_hInst, 8, sMsg, 124))
		{
			strcpy(sMsg, "Please insert the game CD-ROM into the drive.");
		}

		if (MessageBox(hWnd, sMsg, g_csCaption, MB_OKCANCEL | MB_ICONEXCLAMATION) != IDOK)
		{
			break;
		}

		CWaitCursor wait;

		if (FindCd()) return(TRUE);

		Sleep(1000);

		if (FindCd()) return(TRUE);
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	CheckAddOnCd   [0x401150]
//
//	PURPOSE:	Makes sure the Nightmare Levels CD is in a drive. Asks the
//				user to insert it until it is found or the user cancels.
//
// ----------------------------------------------------------------------- //

BOOL CheckAddOnCd(HWND hWnd)
{
	{
		CWaitCursor wait;
		if (FindAddOnCd()) return(TRUE);
	}

	while (1)
	{
		char sMsg[128];

		if (!LoadString(g_hInst, 13, sMsg, 124))
		{
			strcpy(sMsg, "Please insert the Blood2: Nightmares CD-ROM into the drive.");
		}

		if (MessageBox(hWnd, sMsg, g_csCaption, MB_OKCANCEL | MB_ICONEXCLAMATION) != IDOK)
		{
			break;
		}

		CWaitCursor wait;

		if (FindAddOnCd()) return(TRUE);

		Sleep(1000);

		if (FindAddOnCd()) return(TRUE);
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindCd   [0x4012a0]
//
//	PURPOSE:	Looks for the Blood II CD
//
// ----------------------------------------------------------------------- //

BOOL FindCd()
{
	char chCdRom = FindCdRom();
	if (!chCdRom) return(FALSE);

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindAddOnCd   [0x4012b0]
//
//	PURPOSE:	Looks for the Nightmare Levels CD
//
// ----------------------------------------------------------------------- //

BOOL FindAddOnCd()
{
	char chCdRom = FindAddOnCdRom();
	if (!chCdRom) return(FALSE);

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ExistFile   [0x4012c0]
//
//	PURPOSE:	Determines if the given file exists
//
// ----------------------------------------------------------------------- //

BOOL ExistFile(const char* sFile)
{
	if (!sFile) return(FALSE);
	if (sFile[0] == '\0') return(FALSE);

	OFSTRUCT ofs;

	return(OpenFile(sFile, &ofs, OF_EXIST) != HFILE_ERROR);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindCdRom   [0x401310]
//
//	PURPOSE:	Finds the CD-ROM drive that has the Blood II CD in it
//
// ----------------------------------------------------------------------- //

char FindCdRom()
{
	// Use the cached value if we have one...

	if (g_chCdRom) return(g_chCdRom);


	// Check the drive stored in the registry first...

	UINT dwSize;
	char   sBuf[32];
	char   sDrive[32];
	char   sFile[256];

	if (g_pRegMgr)
	{
		dwSize  = 30;
		sBuf[0] = '\0';

		if (g_pRegMgr->Get("CdRom Drive", sBuf, dwSize))
		{
			if (sBuf[0] > 20)
			{
				char chDrive = sBuf[0];

				sprintf(sDrive, "%c:\\", chDrive);

				if (GetDriveType(sDrive) == DRIVE_CDROM)
				{
					sprintf(sFile, "%c:%s", chDrive, (LPCSTR)g_csRez1);

					if (ExistFile(sFile))
					{
						g_chCdRom = chDrive;
						return(chDrive);
					}
				}
			}
		}
	}


	// Check all of the drives...

	for (char ch = 'A'; ch <= 'Z'; ch++)
	{
		char sRoot[256];
		sprintf(sRoot, "%c:\\", ch);

		if (GetDriveType(sRoot) == DRIVE_CDROM)
		{
			sprintf(sFile, "%c:%s", ch, (LPCSTR)g_csRez1);

			if (ExistFile(sFile))
			{
				g_chCdRom = ch;
				return(ch);
			}
		}
	}


	// All done...

	return(0);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindAddOnCdRom   [0x401450]
//
//	PURPOSE:	Finds the CD-ROM drive that has the Nightmare Levels CD in
//				it. There is no test of the cached value, but the result
//				is cached in the same global as FindCdRom.
//
// ----------------------------------------------------------------------- //

char FindAddOnCdRom()
{
	// Check the drive stored in the registry first...

	UINT dwSize;
	char   sBuf[32];
	char   sDrive[32];
	char   sFile[256];

	if (g_pRegMgr)
	{
		dwSize  = 30;
		sBuf[0] = '\0';

		if (g_pRegMgr->Get("CdRom Drive", sBuf, dwSize))
		{
			if (sBuf[0] > 20)
			{
				char chDrive = sBuf[0];

				sprintf(sDrive, "%c:\\", chDrive);

				if (GetDriveType(sDrive) == DRIVE_CDROM)
				{
					sprintf(sFile, "%c:%s", chDrive, (LPCSTR)g_csRez2);

					if (ExistFile(sFile))
					{
						g_chCdRom = chDrive;
						return(chDrive);
					}
				}
			}
		}
	}


	// Check all of the drives...

	for (char ch = 'A'; ch <= 'Z'; ch++)
	{
		char sRoot[256];
		sprintf(sRoot, "%c:\\", ch);

		if (GetDriveType(sRoot) == DRIVE_CDROM)
		{
			sprintf(sFile, "%c:%s", ch, (LPCSTR)g_csRez2);

			if (ExistFile(sFile))
			{
				g_chCdRom = ch;
				return(ch);
			}
		}
	}


	// All done...

	return(0);
}
