//------------------------------------------------------------------
//
//	FILE	  : collision_b2.h
//
//	PURPOSE	  : The Blood II tie of collision.cpp (src/engine/shared/).
//              Client.dsp and Server.dsp (src/engine-blood2/projects/)
//              give it to the compile of collision.cpp with /FI, so it
//              comes before the first #include of the file, and the
//              shared source does not change.
//
//	EVIDENCE  : shogosrc 8c4df4e adds declarations to packet.h (the
//              inline wrappers) and netmgr.h (CBaseService). With them,
//              DoesBoxIntersectBSP (CLIENT.EXE 0x413000, SERVER.DLL
//              0x10002706) loads the two products of the dot product in
//              the other order (a tie, progress/COMPILERS.md "Ties: the
//              count of declarations"). 1 to 7 unused declarations
//              before the includes make it identical in both binaries
//              (tested 0 to 7). No count makes DoesSegmentIntersectBSP
//              (Client 0x412c90, server 0x10002393) identical again.
//
//------------------------------------------------------------------

// RETAIL: an unused declaration. It gives retail's tie in
// DoesBoxIntersectBSP. The Blood II translation unit had other
// declarations than this source.
extern int blood2src_pre0;
