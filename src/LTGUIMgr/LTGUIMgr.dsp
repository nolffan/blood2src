# Microsoft Developer Studio Project File - Name="LTGUIMgr" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=LTGUIMgr - Win32 Release
!MESSAGE Written for blood2src: Monolith's project for LTGUIMgr.lib was not
!MESSAGE released. Its objects (progress/reference/Misc/LTGUIMgr.lib) are
!MESSAGE Visual C++ 5.0's, /O2 /GX (C++ exception frames), from
!MESSAGE C:\Proj\LtGuiMgr\, with DynArray.h from C:\Proj\Blood2\Source\Misc\.

# Begin Project
# PROP AllowPerConfigDependencies 0
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "LTGUIMgr - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
# ADD CPP /nologo /G5 /MT /W3 /GX /O2 /I "..\Blood2\Misc" /I "..\Blood2\AppHeaders" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
LIB32=link.exe -lib
# ADD LIB32 /nologo /out:"..\Blood2\Misc\LTGUIMgr.lib"

!ENDIF 

# Begin Target

# Name "LTGUIMgr - Win32 Release"
# Begin Source File

SOURCE=.\CoolFont.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIColumnTextCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUICommandHandler.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUICtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIEditCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIFadeColorCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIFadeItemCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIFont.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIListCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIMessageBox.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIMgr.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUIOnOffCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUISliderCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\LTGUITextItemCtrl.cpp
# End Source File
# End Target
# End Project
