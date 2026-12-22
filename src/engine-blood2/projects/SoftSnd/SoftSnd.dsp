# Microsoft Developer Studio Project File - Name="SoftSnd" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# Blood II's SOFTSND.DLL: shogosrc's sound driver (src/engine/softsnd/,
# its SoftSnd.dsp), compiled with Visual C++ 5.0 SP3 /O2. Blood II's
# SOFTSND.DLL imports DirectSoundCreate by ordinal (DSOUND.dll #1), as the
# DirectX 6.0 SDK's dsound.lib gives it: Shogo's imports it by name, which
# needs shogosrc's dsoundnm.lib. Thus this link has only dsound.lib.
# softsnd.cpp (BLOOD2) includes the SDK headers of ../../softsnd/appheaders/:
# the dlink.h of the LithTech developer pack of May 1998 (m_pNext first;
# that file says why). The /I gives the other SDK headers.

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=SoftSnd - Win32 Release
!MESSAGE This is not a valid makefile.

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "SoftSnd - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD CPP /nologo /MT /W3 /GX /O2 /I "..\..\..\lithshared\StdLith" /I "..\..\..\lithshared\DSndMgr" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "BLOOD2" /c
# ADD RSC /l 0x409 /d "NDEBUG"
LINK32=link.exe
# ADD LINK32 libcmt.lib StdLith.lib Lith.lib dsound.lib DSndMgr.lib kernel32.lib winmm.lib user32.lib /nologo /subsystem:windows /dll /machine:I386 /libpath:"..\..\..\lithshared\StdLith\Release" /libpath:"..\..\..\lithshared\Lith\Release" /libpath:"..\..\..\lithshared\DSndMgr\Release" /out:"Release/SoftSnd.dll"

!ENDIF

# Begin Target

# Name "SoftSnd - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\engine\softsnd\softsnd.cpp
# ADD CPP /I "..\..\..\Shogo\AppHeaders"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# End Group
# End Target
# End Project
