# Microsoft Developer Studio Project File - Name="Launch" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# Blood II's LAUNCH.DLL: shogosrc's launcher DLL (src/engine/launch/, its
# Launch.dsp), as a Debug build: the retail DLL's CodeView data names
# C:\Proj\Blood2\Source\LaunchDLL\Debug\Launch.pdb and it links
# libcmtd.lib (progress/COMPILERS.md). Only the Debug configuration:
# build/EngineDebug.dsw builds it. /Z7 in place of Developer Studio's /Zi
# /Gm (the same code, and no shared vc50.pdb for parallel compiles). The
# retail link is incremental (a table of jumps at the start of .text):
# build/build.mk gives the linker /debug (ENV_Launch: LINK).

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=Launch - Win32 Debug
!MESSAGE This is not a valid makefile.

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Launch - Win32 Debug"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD CPP /nologo /MTd /W3 /GX /Z7 /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "BLOOD2" /c
# ADD RSC /l 0x409 /d "_DEBUG"
LINK32=link.exe
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /dll /machine:I386 /out:"Debug/Launch.dll"

!ENDIF

# Begin Target

# Name "Launch - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\engine\launch\cdcheck.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\launch\launch.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\launch\RezFind.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\launch\regmgr.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# End Group
# End Target
# End Project
