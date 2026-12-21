//------------------------------------------------------------------
//
//	FILE	  : shellnet_b2.h
//
//	PURPOSE	  : The Blood II tie of shellnet.cpp (src/engine/client/).
//              Client.dsp (src/engine-blood2/projects/) gives it to the
//              compile of shellnet.cpp with /FI, so it comes before the
//              first #include of the file, and the shared source does
//              not change.
//
//	EVIDENCE  : After the synchronization to shogosrc 619bae6 (the inline
//              ReadObjectSubPacket of shellnet.cpp, GetGuid in netmgr.h),
//              OnMessageGroupPacket (CLIENT.EXE 0x459440) loads m_Pos and
//              m_DataLen of the expanded CPacket functions in the other
//              order (a tie, progress/COMPILERS.md "Ties: the count of
//              declarations"). 7 to 12 unused declarations before the
//              includes make it identical again (tested 0 to 12).
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's tie in
// OnMessageGroupPacket. The Blood II translation unit had other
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
