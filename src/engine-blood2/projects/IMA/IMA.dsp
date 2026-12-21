# Microsoft Developer Studio Project File - Name="IMA" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# Blood II's IMA.DLL: shogosrc's music driver (src/engine/ima/, its
# ima.dsp), compiled with Visual C++ 5.0 SP3 /O2. Shogo's ima.dll is the
# same file as Blood II's IMA.DLL (progress/COMPILERS.md). The import
# libraries of imusic25.dll and msynth25.dll are made from
# src/engine/ima/libs/*.def into Release/ (build/build.mk).

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=IMA - Win32 Release
!MESSAGE This is not a valid makefile.

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "IMA - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD CPP /nologo /MT /W3 /GX /O2 /I "..\..\..\engine\lib\IMAMgr" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "BLOOD2" /YX /c
# ADD RSC /l 0x409 /d "NDEBUG"
LINK32=link.exe
# ADD LINK32 IMAMgr.lib Release\imusic25.lib Release\msynth25.lib uuid.lib /nologo /subsystem:windows /dll /machine:I386 /libpath:"..\..\..\engine\lib\IMAMgr\Release" /out:"Release/ima.dll"

!ENDIF

# Begin Target

# Name "IMA - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\engine\ima\ima.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\engine\ima\dynarray.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\ima\ima.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\ima\musicmgr.h
# End Source File
# End Group
# End Target
# End Project
