# Microsoft Developer Studio Project File - Name="SoftRen" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# Blood II's SOFT.REN: shogosrc's software renderer (src/engine/soft/, its
# soft.dsp), compiled with Intel C/C++ 3.0 (icl-3.0) /O2 and per-file flags:
# those of soft.dsp, with /Qmem and other inline budgets where the retail
# bytes show them (progress/COMPILERS.md, "The renderers"). Shogo's
# soft.ren is a relink of Blood II's: the source is the same.

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=SoftRen - Win32 Release
!MESSAGE This is not a valid makefile.

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "SoftRen - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD CPP /nologo /MT /W3 /GX /O2 /Qrcd /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "BLOOD2" /c
# ADD RSC /l 0x409 /d "NDEBUG"
LINK32=link.exe
# ADD LINK32 ddraw.lib dxguid.lib kernel32.lib user32.lib StdLith.lib /nologo /libpath:"..\..\..\lithshared\StdLith\Release" /subsystem:windows /dll /machine:I386 /out:"Release/SOFT.REN"

!ENDIF

# Begin Target

# Name "SoftRen - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\engine\soft\common_draw.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\common_init.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\common_stuff.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\conparse.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\counter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_surface.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawlight.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawsky.cpp
# ADD CPP /Qip /Qmem /Qoption,0,-mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\gdenum.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\rast_gradients.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\rast_affgrad.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\rast_perspgrad.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\intersect_line.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\modelanim.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_transform.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\rast_edge.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\rast_affedge.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\rast_perspedge.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\rast_draw.cpp
# ADD CPP /Qip /Qoption,0,-mIPOPT_inline_max_total_stats=1860
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_model.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\tagnodes.cpp
# ADD CPP /Qip /Qmem /Qoption,0,-mIPOPT_inline_max_total_stats=2200
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_context.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_frame.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawmodel.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawmodel_tri.cpp
# ADD CPP /Qoption,0,-mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawobjects.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawparticles.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawpolygrid.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawskyobjects.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawsprite.cpp
# ADD CPP /Qip /Qoption,0,-mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\drawworldmodel.cpp
# ADD CPP /Qip /Qoption,0,-mIPOPT_inline_max_total_stats=2200
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_display.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_clip.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_texture.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft_dither.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\worldtree.cpp
# ADD CPP /Qip /Qmem
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft.def
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\soft.rc
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\engine\soft\common_stuff.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\counter.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\soft\renderstruct.h
# End Source File
# End Group
# End Target
# End Project
