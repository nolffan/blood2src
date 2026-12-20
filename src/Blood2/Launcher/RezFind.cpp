/****************************************************************************
;
;	 MODULE:		REZFIND (.CPP)
;
;	PURPOSE:		Routines to find the rez files
;
;	HISTORY:		08/11/98 [blg] This file was created
;
;	COMMENT:		Copyright (c) 1998, Monolith Productions Inc.
;
****************************************************************************/

// BLOOD2.EXE 0x407c40 .. 0x407f30. The launcher's copy of this file, as
// Shogo's launcher's, but the base name of the rez file comes from the
// string table (g_csRezBase, IDS 62 "Blood2"): Blood2.rez, then a Blood2
// directory, then <cd>:\data\Blood2.rez (0x407c40). ExistRezFile and
// ExistRezDir are Shogo's, byte for byte.


// Includes...

#include "StdAfx.h"
#include "Io.h"
#include "RezFind.h"


// Globals...

extern CString g_csRezBase;							// launcher.cpp

char	g_sGameRez[128] = { "" };
char	g_sSoundRez[128] = { "" };


// Prototypes...

BOOL ExistRezFile(const char* sFile);
BOOL ExistRezDir(const char* sDir);


// Functions...

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	FindRezFiles
//
//	PURPOSE:	Looks for game and sound rez files
//
// ----------------------------------------------------------------------- //

BOOL FindRezFiles(char cCdDrive)
{
	// Clear the strings...

	g_sGameRez[0] = '\0';
	g_sSoundRez[0] = '\0';


	// Look for the game rez file (IDS 62 + ".rez") in the current
	// directory...

	CString sGameRezFile = g_csRezBase + ".rez";

	if (ExistRezFile(sGameRezFile))
	{
		strcpy(g_sGameRez, sGameRezFile);
	}


	// If necessary, look for a rez directory in the current directory...

	if (g_sGameRez[0] == '\0')
	{
		if (ExistRezDir(g_csRezBase))
		{
			strcpy(g_sGameRez, g_csRezBase);
		}
	}


	// If necessary, look for the game rez file on the CD...

	if (g_sGameRez[0] == '\0' && cCdDrive > 0)
	{
		char sRez[256];
		wsprintf(sRez, "%c:\\data\\%s.rez", cCdDrive, g_csRezBase);

		if (ExistRezFile(sRez))
		{
			strcpy(g_sGameRez, sRez);
		}
	}


	// Look for sound.rez in the current directory...

	if (ExistRezFile("sound.rez"))
	{
		strcpy(g_sSoundRez, "sound.rez");
	}


	// If necessary, look for a sound directory...

	if (g_sSoundRez[0] == '\0')
	{
		if (ExistRezDir("sound"))
		{
			strcpy(g_sSoundRez, "sound");
		}
	}


	// Determine if we have enough rez info...

	if (g_sGameRez[0] == '\0' || g_sSoundRez[0] == '\0')
	{
		return(FALSE);
	}


	// All done...

	return(TRUE);
}

char* GetGameRezFile()
{
	return(g_sGameRez);
}

char* GetSoundRezFile()
{
	return(g_sSoundRez);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ExistRezFile
//
//	PURPOSE:	Determines if the given file exists
//
// ----------------------------------------------------------------------- //

BOOL ExistRezFile(const char* sFile)
{
	// Sanity checks...

	if (!sFile) return(FALSE);
	if (sFile[0] == '\0') return(FALSE);


	// Check if this file exists...

    struct _finddata_t c_file;
    long   hFile;

    hFile = _findfirst(sFile, &c_file);
	if (hFile == -1L) return(FALSE);

	if (c_file.attrib & _A_SUBDIR)
	{
		return(FALSE);
	}


	// All done...

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ExistRezDir
//
//	PURPOSE:	Determines if the given directory exists
//
// ----------------------------------------------------------------------- //

BOOL ExistRezDir(const char* sDir)
{
	// Sanity checks...

	if (!sDir) return(FALSE);
	if (sDir[0] == '\0') return(FALSE);


	// Check if this directory exists...

    struct _finddata_t c_file;
    long   hFile;

    hFile = _findfirst(sDir, &c_file);
	if (hFile == -1L) return(FALSE);

	if (!(c_file.attrib & _A_SUBDIR))
	{
		return(FALSE);
	}


	// All done...

	return(TRUE);
}



