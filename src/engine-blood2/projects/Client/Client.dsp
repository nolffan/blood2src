# Microsoft Developer Studio Project File - Name="Client" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# Blood II's CLIENT.EXE (LithTech 1.0): shogosrc's engine (src/engine/,
# its client/Client.dsp), compiled with Visual C++ 5.0 SP3 (msvc-5.00-7303)
# /O2 /G5 (progress/COMPILERS.md, "The engine"). The sources are in
# src/engine/, in the order of Client.dsp (the link order). The 42 files
# of ..\shared are also in SERVER.DLL (../Server/Server.dsp, /O1).
# fullintersectline.cpp is /O1 here too (its file has no optimization,
# but the flag changes which inline functions it gives out of line):
# then retail's sb_Allocate (0x424731, 70 bytes) is identical, and the
# out-of-line ObjectBank<DLink>::Allocate and _CVector<float> constructor
# come first in the file, as in SERVER.DLL (+1 identical, no loss).
# The include path is shogosrc's, with Blood II's SDK headers
# (src/Blood2/AppHeaders, the same as Shogo's but for generic_msg_de.h)
# and Misc last: Blood II's Misc also holds StdLith headers, which must
# not hide the engine's own (src/engine/lib/StdLith). Shogo's Misc has
# only server_interface.h and GameSpyMgr.h, so each header is found in the
# same place as in shogosrc's build. BLOOD2 is defined for the forms of
# shared functions that only Blood II's build has.
# The link line names the libraries in the order of the retail image
# (as shogosrc 619bae6 does for Shogo): Miles' import libraries first,
# so that the import directory starts MSS32 WINMM DPLAYX DINPUT, then
# StdLith RezMgr Lith (src/engine/lib/) before the runtime. Blood II's
# CLIENT.EXE has the runtime after Lith (malloc.obj at 0x46c340), so
# libcmt.lib is not named here (Shogo names it after StdLith). The DLL
# order of the import directory is then the retail order; 160 of 221 IAT
# slots differ (214 before).
# build/build.mk (ENV_Client) puts the directories of Miles' import
# libraries on LIB.

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=Client - Win32 Release
!MESSAGE This is not a valid makefile.

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath "."
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "Client - Win32 Release"

# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD CPP /nologo /MT /W3 /O2 /G5 /I "..\..\..\engine\inc" /I "..\..\..\engine\shared" /I "..\..\..\Blood2\AppHeaders" /I "..\..\..\engine\lib\StdLith" /I "..\..\..\engine\lib\RezMgr" /I "..\..\..\engine\lib\Lith" /I "..\..\..\Blood2\Misc" /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "LT_CLIENT_BUILD" /D "BLOOD2" /c
# ADD RSC /l 0x409 /d "NDEBUG"
LINK32=link.exe
# ADD LINK32 mss32old.lib mss32dec.lib mss32.lib winmm.lib dplayx.lib dinput.lib kernel32.lib user32.lib gdi32.lib ole32.lib wsock32.lib dxguid.lib StdLith.lib RezMgr.lib Lith.lib /nologo /subsystem:windows /machine:I386 /out:"Release/CLIENT.EXE" /libpath:"..\..\..\engine\lib\StdLith\Release" /libpath:"..\..\..\engine\lib\RezMgr\Release" /libpath:"..\..\..\engine\lib\Lith\Release"

!ENDIF

# Begin Target

# Name "Client - Win32 Release"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=..\..\..\engine\shared\animtracker.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\bindmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\c_net.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\c_util.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\classbind.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\classmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\client.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\client_filemgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\client_ticks.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\clientde_impl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\clientmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\clientshell.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\cmoveabstract.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\collision.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\collision_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\concommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\console.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\consolecommands.cpp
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
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\de_memory.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\de_objects.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\de_objects_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\de_smacker.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\debugging.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\demomgr.cpp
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

SOURCE=..\..\..\engine\client\dtxmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\dutil.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\engine_vars.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\errorlog.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\ftclient.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\ftserv.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\fullintersectline.cpp
# ADD CPP /O1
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

SOURCE=..\..\..\engine\client\input.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\interface_helpers.cpp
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

SOURCE=..\..\..\engine\client\linesystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\lmessage.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\lmessage_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\load_pcx.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\localdriver.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\lttimer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\memorywatch.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\model.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\moveobject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\musicdriver.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\netmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\objectmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\packet.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\packet_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\parse_world_info.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\particlesystem.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\polygrid.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\predict.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\ratetracker.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\render.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\s_client.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\s_client_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\s_concommand.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\s_net.cpp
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

SOURCE=..\..\..\engine\shared\serverde_impl.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\servermgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\setupobject.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\shellbind.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\shellnet.cpp
# ADD CPP /FI"..\..\engine-blood2\shared\shellnet_b2.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\smoveabstract.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\soundbuffer.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\sounddata.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\soundinstance.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\soundmgr.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\shared\soundtrack.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\engine\client\sprite.cpp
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

SOURCE=..\..\..\engine\client\text_mgr.cpp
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
