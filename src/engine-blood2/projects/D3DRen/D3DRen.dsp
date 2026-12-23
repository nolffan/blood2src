# Microsoft Developer Studio Project File - Name="D3DRen" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# Blood II's D3D.REN: shogosrc's renderer (src/engine/d3d/, its d3d.dsp),
# compiled with Intel C/C++ 3.0 (icl-3.0, build/build.mk) /O1 and the
# per-file flags of d3d.dsp (progress/COMPILERS.md, "The renderers").
# Blood II's own functions (src/engine-blood2/d3d/, docs/ENGINE.md, "The
# Blood II files of D3D.REN") replace Shogo's lmsurfaces.cpp, lmworld.cpp,
# lmclip.cpp and some functions of drawlightmaps.cpp and drawgouraud.cpp
# (#ifndef BLOOD2). icl ignores -mIPOPT_ and -mGLOB_ options in /Qoption:
# the files give them bare.
# The files with the inline polygon clip (src/engine/d3d/clippoly.h) have
# -mIPOPT_inline_max_total_stats=2300.

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=D3DRen - Win32 Release
!MESSAGE This is not a valid makefile.

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "D3DRen - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD CPP /nologo /MT /W3 /O1 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "BLOOD2" /c
# ADD RSC /l 0x409 /d "NDEBUG"
LINK32=link.exe
# ADD LINK32 ddraw.lib dxguid.lib winmm.lib kernel32.lib user32.lib ..\..\..\engine\lib\StdLith\Release\StdLith.lib /nologo /subsystem:windows /dll /machine:I386 /out:"Release/D3D.REN"

!ENDIF

# Begin Target

# Name "D3DRen - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawmodel_tri.cpp
# ADD CPP /Qip /O2 -mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\texstage.cpp
# ADD CPP /O2
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawpsys_tri.cpp
# ADD CPP /Qip /O2 -mIPOPT_inline_max_total_stats=2100
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_matrix.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawmodel.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\objlight.cpp
# ADD CPP /Qip /O2
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\common_draw.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\common_init.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\common_stuff.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\conparse.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\counter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_draw.cpp
# ADD CPP /Qip /O2 -mIPOPT_inline_max_total_stats=2500
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_skyobjects.cpp
# ADD CPP /Qip -mIPOPT_inline_max_total_stats=2500
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_init.cpp
# ADD CPP /Qip /O2
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_optimizedsurface.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_surface.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_texture.cpp
# ADD CPP /Qip /O2
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawgouraud.cpp
# ADD CPP /Qip -mIPOPT_inline_max_total_stats=2500
# End Source File
# Begin Source File

SOURCE=..\..\..\engine-blood2\d3d\drawgouraud_new.cpp
# ADD CPP /I "..\..\..\engine\d3d" /Qip -mIPOPT_inline_max_stats=4 -mGLOB_opt_for_size=1
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawlight.cpp
# ADD CPP /Ot
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawlinesystem.cpp
# ADD CPP /Qip /Ot -mIPOPT_inline_max_total_stats=2200
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawmodelshadows.cpp
# ADD CPP /Qip /Ot -mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawobjects.cpp
# ADD CPP /Ot
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawoverlays.cpp
# ADD CPP /Qip -mIPOPT_inline_max_total_stats=2500
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawparticles.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawpolygrid.cpp
# ADD CPP /Qip /Ot /Oi -mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawsky.cpp
# ADD CPP /Qip /Ot -mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawsprite.cpp
# ADD CPP /Qip /Ot /Oi -mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawworldmodel.cpp
# ADD CPP /Qip /O2 -mIPOPT_inline_max_total_stats=2300
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\gdenum.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\intersect_line.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\lightmap.cpp
# ADD CPP /O2
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\lmpaging.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine-blood2\d3d\lmsurfaces.cpp
# ADD CPP /I "..\..\..\engine\d3d" /Qip -mIPOPT_inline_max_total_stats=2700
# End Source File
# Begin Source File

SOURCE=..\..\..\engine-blood2\d3d\lmworld.cpp
# ADD CPP /I "..\..\..\engine\d3d" /Qip -mIPOPT_inline_max_total_stats=2500
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\drawlightmaps.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine-blood2\d3d\drawlightmaps_new.cpp
# ADD CPP /I "..\..\..\engine\d3d" /Qip -mIPOPT_inline_max_total_stats=2500
# End Source File
# Begin Source File

SOURCE=..\..\..\engine-blood2\d3d\drawpanlmpoly_new.cpp
# ADD CPP /I "..\..\..\engine\d3d" /Qip -mIPOPT_inline_max_total_stats=2000
# End Source File
# Begin Source File

SOURCE=..\..\..\engine-blood2\d3d\lightlmpoly_new.cpp
# ADD CPP /I "..\..\..\engine\d3d" /Qip -mIPOPT_inline_max_stats=4 -mGLOB_opt_for_size=1
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\modelanim.cpp
# ADD CPP /Qip /O2
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\tagnodes.cpp
# ADD CPP /Qip /O2
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\worldtree.cpp
# ADD CPP /Qip
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d.def
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\engine\d3d\common_stuff.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\d3d_state.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\d3d\renderstruct.h
# End Source File
# End Group
# End Target
# End Project
