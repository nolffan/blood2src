//------------------------------------------------------------------
//
//	FILE	  : packet_b2.h
//
//	PURPOSE	  : The Blood II tie of packet.cpp (src/engine/shared/),
//              Client build only. Client.dsp (src/engine-blood2/
//              projects/) gives it to the compile of packet.cpp with
//              /FI, so it comes before the first #include of the file,
//              and the shared source does not change.
//
//	EVIDENCE  : After the synchronization to shogosrc b6bb2d1 (the
//              inline GetMsg of packet.h), CPacket::AddPacket
//              (CLIENT.EXE 0x442950) is near (a tie,
//              progress/COMPILERS.md "Ties: the count of
//              declarations"). 7 to 14, 23 or 24 unused declarations
//              before the includes make it identical again (tested 0
//              to 24). The other identical functions of the file stay
//              identical.
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's tie in
// CPacket::AddPacket. The Blood II translation unit had other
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
