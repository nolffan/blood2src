/****************************************************************************
;
;	 MODULE:		LAUNCH (.CPP)
;
;	PURPOSE:		Launch.dll's export, GetLithTechCommandLine, and the
;					launcher settings that it reads from the registry
;
;	COMMENT:		Copyright (c) 1998, Monolith Productions Inc.
;
****************************************************************************/

// Launch.dll 0x100012d0 .. 0x10001a80. The engine calls
// GetLithTechCommandLine to get the command line that the launcher
// (Shogo.exe) would give it. AVP2's launch.cpp (avp2src/src/launch/) has
// the later form of this file.
//
// Blood II's LAUNCH.DLL (BLOOD2) is a Debug build of an older form of this
// file: GetLithTechCommandLine starts in another way (below), the options
// are the same (also "+DisableFox"), and ReadSettings reads Shogo's key.


// Includes...

#include "launch.h"
#include "..\..\lithshared\RegMgr\regmgr.h"


// Globals...

char	g_sCommands[256] = { "" };				// 0x1000f758

BOOL	g_bDisableSound = FALSE;					// 0x1000f858
BOOL	g_bDisableMusic = FALSE;					// 0x1000f85c
BOOL	g_bDisableMovies = FALSE;					// 0x1000f860
BOOL	g_bDisableLightMap = FALSE;					// 0x1000f864
BOOL	g_bDisableDx6Cmds = FALSE;					// 0x1000f868
BOOL	g_bDisableFog = FALSE;					// 0x1000f86c
BOOL	g_bDisableLines = FALSE;					// 0x1000f870
BOOL	g_bDisableModelFB = FALSE;					// 0x1000f874
BOOL	g_bEnableOptSurf = FALSE;					// 0x1000f878
BOOL	g_bEnableTjuncs = FALSE;					// 0x1000f87c
BOOL	g_bEnableTripBuf = FALSE;					// 0x1000f880
BOOL	g_bEnableMipSharp = FALSE;					// 0x1000f884
BOOL	g_bEnablePixDub = FALSE;					// 0x1000f888


// Functions...

// ----------------------------------------------------------------------- //
//
//	ROUTINE:	GetLithTechCommandLine   [0x100012d0]
//
//	PURPOSE:	Fills pArgs (nMaxArgs strings of nMaxArgLen characters)
//				with the engine's command line: argv, then the rez files,
//				then the launcher's options and saved commands. *pnArgs
//				gets the number of arguments.
//
//	RETAIL BUG:	Each argument is copied with strncpy(pArgs[n], s,
//				nMaxArgLen). If s has nMaxArgLen characters or more, the
//				copy has no terminator.
//
//	RETAIL BUG:	The "Disable Fog" option gives "+DisableFox", not
//				"+DisableFog". Thus the engine does not see this option.
//
// ----------------------------------------------------------------------- //

#ifdef BLOOD2
// Blood II's form [0x10001780]: there is no test of the game CD, the rez
// files come first, and the function returns FALSE only if pnArgs is NULL
// or there is no game rez file. The count is nCount: with Shogo's name
// (nArgs), VC5 gives it another place in the frame (progress/COMPILERS.md).
//
// RETAIL BUG: The rez files are blood2.rez, sound.rez, "custom" and
// blood2p.rez, as Blood II 1.0 had them. BLOOD2P2.REZ (2.1) is not given,
// so CLIENT.EXE -launch runs the game code of BLOOD2P.REZ (2.0), not 2.1.

extern "C" __declspec(dllexport) BOOL GetLithTechCommandLine(int argc, char** argv, int* pnArgs, char** pArgs, int nMaxArgs, int nMaxArgLen)
{
	if (!pnArgs) return(FALSE);


	// Start with the arguments we were given...

	int nCount = (argc > nMaxArgs) ? nMaxArgs : argc;

	for (int i = 0; i < nCount; i++)
	{
		strncpy(pArgs[i], argv[i], nMaxArgLen);
	}


	// Add the rez files...

	FindRezFiles(FindCdRom());

	char* sGameRez  = GetGameRezFile();
	char* sSoundRez = GetSoundRezFile();

	if (sGameRez && strlen(sGameRez) > 0)
	{
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-rez", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], sGameRez, nMaxArgLen);
			nCount++;
		}
	}
	else
	{
		return(FALSE);
	}

	if (sSoundRez && strlen(sSoundRez) > 0)
	{
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-rez", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], sSoundRez, nMaxArgLen);
			nCount++;
		}
	}


		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-rez", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "custom", nMaxArgLen);
			nCount++;
		}

		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-rez", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "blood2p.rez", nMaxArgLen);
			nCount++;
		}

#ifdef LITHTECH_MODERN
		// B-B16 (blood2src docs/MODERN.md): the 2.1 patch and the
		// language file too, in the order of BLOOD2.EXE

		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-rez", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "blood2p2.rez", nMaxArgLen);
			nCount++;
		}

		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-rez", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "blood2l.rez", nMaxArgLen);
			nCount++;
		}
#endif


		// Single player, in a window with the game's title...

		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-multiplayer", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "0", nMaxArgLen);
			nCount++;
		}

		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "-windowtitle", nMaxArgLen);
			nCount++;
		}
		if (nCount < nMaxArgs)
		{
			strncpy(pArgs[nCount], "Blood2", nMaxArgLen);
			nCount++;
		}


		// Add the launcher's options and saved commands...

		if (ReadSettings())
		{
			if (g_bDisableMusic)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+DisableMusic", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bDisableSound)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+DisableSound", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bDisableMovies)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+DisableMovies", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bDisableLightMap)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+DisableLightMap", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bDisableModelFB)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+DisableModelFB", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bDisableDx6Cmds)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+DisableDx6Cmds", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bDisableFog)
			{
				if (nCount < nMaxArgs)
				{
#ifdef LITHTECH_MODERN
					strncpy(pArgs[nCount], "+DisableFog", nMaxArgLen);	// B-B14
#else
					strncpy(pArgs[nCount], "+DisableFox", nMaxArgLen);
#endif
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bDisableLines)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+DisableLines", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bEnableOptSurf)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+EnableOptSurf", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bEnableTripBuf)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+EnableTripBuf", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bEnableTjuncs)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+EnableTjuncs", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bEnableMipSharp)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+EnableMipSharp", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}

			if (g_bEnablePixDub)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "+EnablePixDub", nMaxArgLen);
					nCount++;
				}
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], "1", nMaxArgLen);
					nCount++;
				}
			}


			// The saved commands, one argument for each word...

			char seps[] = " \t\n";
			char* token = NULL;

			token = strtok(g_sCommands, seps);

			while (token)
			{
				if (nCount < nMaxArgs)
				{
					strncpy(pArgs[nCount], token, nMaxArgLen);
					nCount++;
				}

				token = strtok(NULL, seps);
			}
		}


#ifdef LITHTECH_MODERN
		// M-B22: strncpy writes no terminator when an argument has
		// nMaxArgLen characters or more.
		for (int j = 0; j < nCount; j++)
		{
			pArgs[j][nMaxArgLen - 1] = '\0';
		}

#endif
		// All done...

		*pnArgs = nCount;

		return(TRUE);
}

#else
#line 67
extern "C" __declspec(dllexport) BOOL GetLithTechCommandLine(int argc, char** argv, int* pnArgs, char** pArgs, int nMaxArgs, int nMaxArgLen)
{
	if (pnArgs)
	{
		// Start with the arguments we were given...

		int nArgs = (argc > nMaxArgs) ? nMaxArgs : argc;

		for (int i = 0; i < nArgs; i++)
		{
			strncpy(pArgs[i], argv[i], nMaxArgLen);
		}


		// Make sure the game CD is in a drive...

#ifdef LITHTECH_MODERN
		// M-2 (docs/MODERN.md): no disc check. The archives are in the
		// game directory.
		if (TRUE)
#else
		if (CheckCd(NULL))
#endif
		{
			// Add the rez files...

			FindRezFiles(FindCdRom());

			char* sGameRez  = GetGameRezFile();
			char* sSoundRez = GetSoundRezFile();

			if (sGameRez && strlen(sGameRez) > 0)
			{
				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "-rez", nMaxArgLen);
					nArgs++;
				}
				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], sGameRez, nMaxArgLen);
					nArgs++;
				}

				if (sSoundRez && strlen(sSoundRez) > 0)
				{
					if (nArgs < nMaxArgs)
					{
						strncpy(pArgs[nArgs], "-rez", nMaxArgLen);
						nArgs++;
					}
					if (nArgs < nMaxArgs)
					{
						strncpy(pArgs[nArgs], sSoundRez, nMaxArgLen);
						nArgs++;
					}
				}

				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "-rez", nMaxArgLen);
					nArgs++;
				}
				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "custom", nMaxArgLen);
					nArgs++;
				}

				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "-rez", nMaxArgLen);
					nArgs++;
				}
				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "shogop.rez", nMaxArgLen);
					nArgs++;
				}


				// Single player, in a window with the game's title...

				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "-multiplayer", nMaxArgLen);
					nArgs++;
				}
				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "0", nMaxArgLen);
					nArgs++;
				}

				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "-windowtitle", nMaxArgLen);
					nArgs++;
				}
				if (nArgs < nMaxArgs)
				{
					strncpy(pArgs[nArgs], "Shogo", nMaxArgLen);
					nArgs++;
				}


				// Add the launcher's options and saved commands...

				if (ReadSettings())
				{
					if (g_bDisableMusic)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+DisableMusic", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bDisableSound)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+DisableSound", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bDisableMovies)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+DisableMovies", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bDisableLightMap)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+DisableLightMap", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bDisableModelFB)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+DisableModelFB", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bDisableDx6Cmds)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+DisableDx6Cmds", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bDisableFog)
					{
						if (nArgs < nMaxArgs)
						{
#ifdef LITHTECH_MODERN
							strncpy(pArgs[nArgs], "+DisableFog", nMaxArgLen);	// M-B22
#else
							strncpy(pArgs[nArgs], "+DisableFox", nMaxArgLen);
#endif
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bDisableLines)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+DisableLines", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bEnableOptSurf)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+EnableOptSurf", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bEnableTripBuf)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+EnableTripBuf", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bEnableTjuncs)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+EnableTjuncs", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bEnableMipSharp)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+EnableMipSharp", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}

					if (g_bEnablePixDub)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "+EnablePixDub", nMaxArgLen);
							nArgs++;
						}
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], "1", nMaxArgLen);
							nArgs++;
						}
					}


					// The saved commands, one argument for each word...

					char seps[] = " \t\n";
					char* token = NULL;

					token = strtok(g_sCommands, seps);

					while (token)
					{
						if (nArgs < nMaxArgs)
						{
							strncpy(pArgs[nArgs], token, nMaxArgLen);
							nArgs++;
						}

						token = strtok(NULL, seps);
					}
				}


#ifdef LITHTECH_MODERN
				// M-B22: strncpy writes no terminator when an argument
				// has nMaxArgLen characters or more.
				for (int j = 0; j < nArgs; j++)
				{
					pArgs[j][nMaxArgLen - 1] = '\0';
				}


#endif
				// All done...

				*pnArgs = nArgs;

				return(TRUE);
			}
		}
	}

	return(FALSE);
}
#endif
#line 385


// ----------------------------------------------------------------------- //
//
//	ROUTINE:	ReadSettings   [0x10001850]
//
//	PURPOSE:	Reads the launcher's options, and its saved commands if
//				the launcher saved them, from the registry
//
// ----------------------------------------------------------------------- //

BOOL ReadSettings()
{
	CRegMgr regMgr;

#ifdef LITHTECH_MODERN
	// B-B15 (blood2src docs/MODERN.md): the settings of this game
	if (!regMgr.Init("Monolith Productions", LAUNCH_REG_APP, "1.0", NULL, HKEY_LOCAL_MACHINE, NULL))
#else
	if (!regMgr.Init("Monolith Productions", "Shogo", "1.0", NULL, HKEY_LOCAL_MACHINE, NULL))
#endif
	{
		return(FALSE);
	}

	UINT32 dwSize = 254;
	char sBuf[256];
	sBuf[0] = '\0';

#ifdef BLOOD2
	// Blood II [0x10001fbf]: the same, but the flag is kept in a local.
	//
	// RETAIL BUG: Blood II's LAUNCH.DLL reads the settings of Shogo
	// (Monolith Productions\Shogo\1.0), not those that BLOOD2.EXE writes
	// (Monolith Productions\Blood2\1.0). Thus CLIENT.EXE -launch does not
	// get Blood II's launcher options or saved commands.

	BOOL bSaveCommands = regMgr.Get("Save Commands", (DWORD)0);

	if (bSaveCommands)
#else
#line 409
	if (regMgr.Get("Save Commands", (DWORD)0))
#endif
#line 410
	{
		regMgr.Get("Commands", sBuf, dwSize, NULL);
		strcpy(g_sCommands, sBuf);
	}

	g_bDisableSound     = regMgr.Get("Disable Sound", (DWORD)0);
	g_bDisableMusic     = regMgr.Get("Disable Music", (DWORD)0);
	g_bDisableMovies    = regMgr.Get("Disable Movies", (DWORD)0);
	g_bDisableLightMap  = regMgr.Get("Disable LightMap", (DWORD)0);
	g_bDisableDx6Cmds   = regMgr.Get("Disable Dx6Cmds", (DWORD)0);
	g_bDisableFog       = regMgr.Get("Disable Fog", (DWORD)0);
	g_bDisableLines     = regMgr.Get("Disable Lines", (DWORD)0);
	g_bDisableModelFB   = regMgr.Get("Disable ModelFB", (DWORD)0);
	g_bEnableOptSurf    = regMgr.Get("Enable OptSurf", (DWORD)0);
	g_bEnableTripBuf    = regMgr.Get("Enable TripBuf", (DWORD)0);
	g_bEnableTjuncs     = regMgr.Get("Enable Tjuncs", (DWORD)0);
	g_bEnableMipSharp   = regMgr.Get("Enable MipSharp", (DWORD)0);
	g_bEnablePixDub     = regMgr.Get("Enable PixDub", (DWORD)0);

	return(TRUE);
}
