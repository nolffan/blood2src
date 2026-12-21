// B-1 (docs/MODERN.md): the modern build's launchers. Blood2Launcher.exe
// is the launcher. Blood2.exe and Blood2NM.exe start Blood II or The
// Nightmare Levels directly, as if Launch had been clicked. The three are
// the objects of src/Blood2/Launcher/ with one of the three builds of
// b1_entry.cpp. All three wait for the game that they start.
//
// Included by src/Blood2/Launcher/launcher.cpp in a BLOOD2SRC_MODERN
// block, before dibmgr.h (dib.h defines DWORD as "unsigned int").

#ifndef B1_LAUNCH_H
#define B1_LAUNCH_H

// The values of nDirect (b1_entry.cpp, B1_DIRECT)
#define B1_LAUNCHER		0	// Blood2Launcher.exe
#define B1_BLOOD2		1	// Blood2.exe
#define B1_NIGHTMARES	2	// Blood2NM.exe

// The full path of the program, and a pointer to its file name in it.
// FALSE if the path is too long.
static BOOL B1ProgramPath(char* sPath, int nSize, char** ppName)
{
	DWORD nLen = GetModuleFileName(NULL, sPath, nSize);
	if (nLen == 0 || nLen >= (DWORD)nSize) return(FALSE);
	char* pSlash = strrchr(sPath, '\\');
	if (!pSlash) return(FALSE);
	*ppName = pSlash + 1;
	return(TRUE);
}

// The directory of the program becomes the current directory
static BOOL B1SetProgramDir()
{
	char sPath[MAX_PATH];
	char* pName;
	if (!B1ProgramPath(sPath, sizeof(sPath), &pName)) return(FALSE);
	*pName = '\0';
	return(SetCurrentDirectory(sPath));
}

// Copies sSrc into sDest (nSize bytes), and cuts it at the end of sDest
static void B1CopyLimited(char* sDest, int nSize, const char* sSrc)
{
	strncpy(sDest, sSrc, nSize - 1);
	sDest[nSize - 1] = '\0';
}

// Starts CLIENT.EXE, from the directory of the program, with the command
// line sCmds (its first word is CLIENT.EXE, as in retail)
static BOOL B1StartGame(char* sCmds, STARTUPINFO* pSi, PROCESS_INFORMATION* pPi)
{
	char sExe[MAX_PATH];
	char* pName;
	if (!B1ProgramPath(sExe, sizeof(sExe) - 16, &pName)) return(FALSE);
	strcpy(pName, "CLIENT.EXE");

	memset(pSi, 0, sizeof(*pSi));
	pSi->cb = sizeof(*pSi);

	return(CreateProcess(sExe, sCmds, NULL, NULL, FALSE,
		CREATE_DEFAULT_ERROR_MODE | CREATE_NEW_PROCESS_GROUP, NULL, NULL, pSi, pPi));
}

// Waits until the game stops. The wait handles the messages of this
// thread meanwhile. pExitCode, if not NULL, gets the exit code of the
// game.
static void B1WaitForGame(PROCESS_INFORMATION* pPi, unsigned long* pExitCode)
{
	CloseHandle(pPi->hThread);

	for (;;)
	{
		DWORD nWait = MsgWaitForMultipleObjects(1, &pPi->hProcess, FALSE, INFINITE, QS_ALLINPUT);
		if (nWait != WAIT_OBJECT_0 + 1) break;	// the game stopped, or the wait failed

		MSG msg;
		BOOL bQuit = FALSE;
		while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				PostQuitMessage((int)msg.wParam);
				bQuit = TRUE;
				break;
			}
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		if (bQuit) break;
	}

	if (pExitCode && WaitForSingleObject(pPi->hProcess, 0) == WAIT_OBJECT_0)
	{
		GetExitCodeProcess(pPi->hProcess, pExitCode);
	}
	CloseHandle(pPi->hProcess);
}

#endif
