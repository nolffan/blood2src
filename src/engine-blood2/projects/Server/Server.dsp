# Microsoft Developer Studio Project File - Name="Server" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# Blood II's SERVER.DLL (LithTech 1.0): shogosrc's engine (src/engine/,
# its server/server.dsp), compiled with Visual C++ 5.0 SP3 (msvc-5.00-7303)
# /O1 /G5 (progress/COMPILERS.md, "The engine").
# The include path is shogosrc's, with Blood II's SDK headers
# (src/Blood2/AppHeaders, the same as Shogo's but for generic_msg_de.h)
# and Misc last: Blood II's Misc also holds StdLith headers, which must
# not hide the engine's own (src/engine/lib/StdLith). Shogo's Misc has
# only server_interface.h and GameSpyMgr.h, so each header is found in the
# same place as in shogosrc's build. BLOOD2 is defined for the forms of
# shared functions that only Blood II's build has.
# The link line names StdLith, libcmt, Lith and RezMgr after the import
# libraries, as shogosrc 619bae6 does for Shogo. The retail image agrees:
# the runtime follows StdLith (from 0x1002c280) and comes before RezMgr
# (0x1003d3b0), and the KERNEL32 imports then have the retail order (2 of
# 85 slots differ, not 49).

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=Server - Win32 Release
!MESSAGE This is not a valid makefile.

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Server - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD CPP /nologo /MT /W3 /O1 /G5 /I "..\..\..\engine\inc" /I "..\..\..\engine\shared" /I "..\..\..\Blood2\AppHeaders" /I "..\..\..\engine\lib\StdLith" /I "..\..\..\engine\lib\RezMgr" /I "..\..\..\engine\lib\Lith" /I "..\..\..\Blood2\Misc" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "LT_SERVER_BUILD" /D "BLOOD2" /c
# ADD RSC /l 0x409 /d "NDEBUG"
LINK32=link.exe
# ADD LINK32 winmm.lib dplayx.lib kernel32.lib user32.lib ole32.lib wsock32.lib dxguid.lib StdLith.lib libcmt.lib Lith.lib RezMgr.lib /nologo /subsystem:windows /dll /machine:I386 /out:"Release/server.DLL" /libpath:"..\..\..\engine\lib\StdLith\Release" /libpath:"..\..\..\engine\lib\RezMgr\Release" /libpath:"..\..\..\engine\lib\Lith\Release"

!ENDIF

# Begin Target

# Name "Server - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\engine\shared\animtracker.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\bindmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\classbind.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\classmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\collision.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\collision_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\concommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\counter.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\csbase.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\de_file.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\de_mainworld.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\de_mainworld_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\de_memory.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\de_objects.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\de_objects_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\debugging.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\dhashtable.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\dplaydriver.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\dsys_interface.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\dutil.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\engine_vars.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\ftclient.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\ftserv.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\ftserv_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\fullintersectline.cpp
# ADD CPP /Od /Os /Ob1 /Gf
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\game_serialize.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\geomroutines.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\huffman.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\impl_common.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\impl_common_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\interlink.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\intersect_line.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\lasm.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\lmessage.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\lmessage_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\localdriver.cpp
# ADD CPP /Od /Os /Ob1 /Gf
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\lttimer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\model.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\moveobject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\netmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\objectmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\packet.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\parse_world_info.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\ratetracker.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\s_client.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\s_concommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\s_net.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\s_net_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\s_object.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\server_demo.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\server_extload.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\server_extradata.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\server_filemgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\server\server_interface.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\serverde_impl.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\serverde_impl_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\servermgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\shellbind.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\smoveabstract.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\sounddata.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\soundtrack.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\streamsim.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\stringmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\tcpdriver.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\timemgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\visit_pvs.cpp
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=..\..\..\engine\inc\bdefs.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\classbind.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\classmgr.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\clientmgr.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\clientshell.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\console.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\de_objects.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\de_world.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\filemgr.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\ltmessage.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\motion.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\netmgr.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\objectmgr.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\packet.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\packetdefs.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\s_client.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\server_interface_impl.h
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\inc\servermgr.h
# End Source File
# End Group
# End Target
# End Project
