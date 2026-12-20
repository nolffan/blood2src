// StdAfx.h -- the precompiled header of the launcher (static MFC 4.2)

#if !defined(_STDAFX_H_)
#define _STDAFX_H_

#define VC_EXTRALEAN

#include <afxwin.h>
#include <afxext.h>
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>
#endif

// The registry manager is in the precompiled header, as in Shogo's
// launcher (shogosrc): the compiler writes the out-of-line copies of the
// inline functions of the precompiled header at the end of the object, in
// the order of their definitions. BLOOD2.EXE has no CRegMgr32 (Shogo.exe
// uses it only to find the uninstall program).

#include "..\..\lithshared\RegMgr\regmgr.h"

#endif
