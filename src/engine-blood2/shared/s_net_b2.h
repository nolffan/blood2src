//------------------------------------------------------------------
//
//	FILE	  : s_net_b2.h
//
//	PURPOSE	  : The Blood II tie of s_net.cpp (src/engine/shared/),
//              server build only. Server.dsp
//              (src/engine-blood2/projects/) gives it to the compile of
//              s_net.cpp with /FI, so it comes before the first #include
//              of the file, and the shared source does not change.
//
//	EVIDENCE  : After the synchronization to shogosrc 619bae6 (GetGuid
//              in netmgr.h), OnSoundUpdatePacket (SERVER.DLL 0x1001e98d)
//              has 6 instructions with other operands (a tie,
//              progress/COMPILERS.md "Ties: the count of declarations").
//              7 to 14, 24 or 40 unused declarations before the includes
//              make it identical again (tested 0 to 16, 24, 32, 40, 48).
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's tie in
// OnSoundUpdatePacket. The Blood II translation unit had other
// declarations than this source.
extern int blood2src_pre0;
extern int blood2src_pre1;
extern int blood2src_pre2;
extern int blood2src_pre3;
extern int blood2src_pre4;
extern int blood2src_pre5;
extern int blood2src_pre6;
extern int blood2src_pre7;
extern int blood2src_pre8;
extern int blood2src_pre9;
