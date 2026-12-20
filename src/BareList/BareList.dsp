# Microsoft Developer Studio Project File - Name="BareList" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=BareList - Win32 Release
!MESSAGE Written for blood2src: Monolith's project for BareList.lib was not
!MESSAGE released. Its one object (progress/reference/Misc/BareList.lib) is
!MESSAGE Visual C++ 5.0's, /O2, for LIBCMT, with no debug information. The
!MESSAGE flags are the same as LTGUIMgr.dsp's: they give the same code.

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "BareList - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD CPP /nologo /G5 /MT /W3 /GX /O2 /I "..\Blood2\Misc" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
LIB32=link.exe -lib
# ADD LIB32 /nologo /out:"..\Blood2\Misc\BareList.lib"

!ENDIF 

# Begin Target

# Name "BareList - Win32 Release"
# Begin Source File

SOURCE=.\BareList.cpp
# End Source File
# End Target
# End Project
