// *********************************************************************** //
//
//	MODULE:		UTILS (.H)
//
//	PURPOSE:	Gernal purpose utilities
//
//	HISTORY:	02/15/95 [blg] This file was created
//
//	NOTICE:		Copyright (c) 1995, Monolith Productions, Inc.
//
// *********************************************************************** //

// blood2src: from No One Lives Forever 2's AutoRun (nolf2src,
// src/Game/Autorun/Utils.h). AUTORUN.EXE has no ExistWindow.

#ifndef _UTILS_H_
#define _UTILS_H_


// Prototypes...

BOOL	ExistProcess(const char* sExe, int thresh = 0, HANDLE* phProcess = NULL);


// EOF...

#endif
