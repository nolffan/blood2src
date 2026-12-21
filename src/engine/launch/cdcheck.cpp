/****************************************************************************
;
;	 MODULE:		CDCHECK (.CPP)
;
;	PURPOSE:		CD-ROM detection for Launch.dll
;
;	COMMENT:		Copyright (c) 1998, Monolith Productions Inc.
;
****************************************************************************/

// Launch.dll 0x10001000 .. 0x100012d0. The game CD is the disc that has
// \GAME\SHOGO.EXE on it. This is the launcher's cdcheck.cpp
// (src/Shogo/Launcher/cdcheck.cpp) without MFC: CheckCd has no wait
// cursor and no string resources, and the strings are made with
// wsprintf. The function at 0x100012c0 is the compiler's unwind funclet
// for the CRegMgr object of FindCdRom. BLOOD2: Blood II's forms (#line
// keeps the line numbers of Shogo's form: src/engine-blood2/README.md).
// Blood II's LAUNCH.DLL adds FindCdRomDrive, and has its own names.


// Includes...

#include "launch.h"
#include "..\..\lithshared\RegMgr\regmgr.h"


// Globals...

char	g_chCdRom;									// 0x1000f750 (bss)


// Functions...

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	CheckCd   [0x10001000]
//
//	PURPOSE:	Makes sure the game CD is in a drive. Asks the user to
//				insert it until it is found or the user cancels.
//
// ----------------------------------------------------------------------- //

BOOL CheckCd(HWND hWnd)
{
	if (FindCd()) return(TRUE);

	BOOL bLoop = TRUE;

	while (bLoop)
	{
		char sTitle[64];
		char sMsg[128];

		strcpy(sMsg, "Please insert the game CD-ROM into the drive.");
		strcpy(sTitle, LAUNCH_TITLE);

		int nRet = MessageBox(hWnd, sMsg, sTitle, MB_OKCANCEL | MB_ICONEXCLAMATION);

		if (nRet == IDOK)
		{
			if (FindCd()) return(TRUE);

			Sleep(1000);

			if (FindCd()) return(TRUE);
		}
		else
		{
			return(FALSE);
		}
	}

	return(FALSE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindCd   [0x100010d0]
//
//	PURPOSE:	Looks for the game CD
//
// ----------------------------------------------------------------------- //

BOOL FindCd()
{
	char chCdRom = FindCdRom();
#ifdef BLOOD2
	return(chCdRom != 0);
#else
#line 88
	if (!chCdRom) return(FALSE);

	return(TRUE);
#endif
#line 91
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ExistFile   [0x100010e0]
//
//	PURPOSE:	Determines if the given file exists
//
// ----------------------------------------------------------------------- //

BOOL ExistFile(const char* sFile)
{
	if (!sFile) return(FALSE);
	if (sFile[0] == '\0') return(FALSE);

	OFSTRUCT ofs;

#ifdef BLOOD2
	HFILE hFile = OpenFile(sFile, &ofs, OF_EXIST);
	return(hFile != HFILE_ERROR);
#else
#line 109
	return(OpenFile(sFile, &ofs, OF_EXIST) != HFILE_ERROR);
#endif
#line 110
}


#ifdef BLOOD2

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindCdRomDrive   [Blood II 0x100011ae]
//
//	PURPOSE:	Finds a CD-ROM drive: the drive stored in the registry,
//				else the drive of the current directory, else the first
//				CD-ROM drive from A to Z. It does not look for a file.
//				Only Blood II's LAUNCH.DLL has it, and nothing calls it
//				(the name is ours).
//
//	The blocks and the names of the locals give retail's frame
//	(progress/COMPILERS.md, "LAUNCH.DLL: the frame of a Debug build"),
//	here and in FindCdRom.
//
// ----------------------------------------------------------------------- //

char FindCdRomDrive()
{
	// Check the drive stored in the registry first...

	CRegMgr regMgr;

	if (regMgr.Init("Monolith Productions", LAUNCH_REG_APP, "1.0"))
	{
		UINT32 dwSize;
		char   sValue[32];
		char   sDrive[32];

		dwSize    = 30;
		sValue[0] = '\0';

		if (regMgr.Get("CdRom Drive", sValue, dwSize))
		{
			if (sValue[0] > 20)
			{
				char chDrive = sValue[0];

				wsprintf(sDrive, "%c:\\", chDrive);

				if (GetDriveType(sDrive) == DRIVE_CDROM)
				{
					return(chDrive);
				}
			}
		}
	}


	// Check the drive of the current directory...

	char sDir[256];

	GetCurrentDirectory(255, sDir);
	sDir[3] = '\0';

	if (GetDriveType(sDir) == DRIVE_CDROM)
	{
		return(sDir[0]);
	}


	// Check all of the drives...

	{
		char ch = 'A';

		for (int i = 0; i < 26; i++)
		{
			wsprintf(sDir, "%c:\\", ch);

			if (GetDriveType(sDir) == DRIVE_CDROM)
			{
				return(ch);
			}

			ch++;
		}
	}


	// All done...

	return(0);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindCdRom   [Blood II 0x100013c0]
//
//	PURPOSE:	Finds the CD-ROM drive that has the game CD in it
//
// ----------------------------------------------------------------------- //

char FindCdRom()
{
	// Use the cached value if we have one...

	if (g_chCdRom) return(g_chCdRom);


	// Check the drive stored in the registry first...

	CRegMgr regMgr;

	if (regMgr.Init("Monolith Productions", LAUNCH_REG_APP, "1.0"))
	{
		UINT32 dwSize;
		char   sValue[32];
		char   sDrive[32];

		dwSize    = 30;
		sValue[0] = '\0';

		if (regMgr.Get("CdRom Drive", sValue, dwSize))
		{
			if (sValue[0] > 20)
			{
				char chDrive = sValue[0];

				wsprintf(sDrive, "%c:\\", chDrive);

				if (GetDriveType(sDrive) == DRIVE_CDROM)
				{
					char sFile[256];
					wsprintf(sFile, LAUNCH_CD_FILE, chDrive);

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

	char chDrive = 'A';
	char sDir[256];

	while (chDrive <= 'Z')
	{
		wsprintf(sDir, "%c:\\", chDrive);

		if (GetDriveType(sDir) == DRIVE_CDROM)
		{
			char sFile[256];
			wsprintf(sFile, LAUNCH_CD_FILE, chDrive);

			if (ExistFile(sFile))
			{
				g_chCdRom = chDrive;
				return(chDrive);
			}
		}

		chDrive++;
	}


	// All done...

	return(0);
}

#else
#line 113
// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindCdRom   [0x10001130]
//
//	PURPOSE:	Finds the CD-ROM drive that has the game CD in it
//
// ----------------------------------------------------------------------- //

char FindCdRom()
{
	// Use the cached value if we have one...

	if (g_chCdRom) return(g_chCdRom);


	// Check the drive stored in the registry first...

	UINT32 dwSize;
	char   sBuf[32];
	char   sDrive[32];
	char   sFile[256];

	CRegMgr regMgr;

	if (regMgr.Init("Monolith Productions", "Shogo", "1.0"))
	{
		dwSize  = 30;
		sBuf[0] = '\0';

		if (regMgr.Get("CdRom Drive", sBuf, dwSize))
		{
			if (sBuf[0] > 20)
			{
				char chDrive = sBuf[0];

				wsprintf(sDrive, "%c:\\", chDrive);

				if (GetDriveType(sDrive) == DRIVE_CDROM)
				{
					wsprintf(sFile, "%c:\\GAME\\SHOGO.EXE", chDrive);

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
		wsprintf(sRoot, "%c:\\", ch);

		if (GetDriveType(sRoot) == DRIVE_CDROM)
		{
			wsprintf(sFile, "%c:\\GAME\\SHOGO.EXE", ch);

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
#endif
