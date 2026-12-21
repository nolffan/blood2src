//------------------------------------------------------------------
//
//	FILE	  : lmessage_b2.h
//
//	PURPOSE	  : The Blood II tie of lmessage.cpp (src/engine/shared/).
//              Client.dsp and Server.dsp (src/engine-blood2/projects/)
//              give it to the compile of lmessage.cpp with /FI, so it
//              comes before the first #include of the file, and the
//              shared source does not change. The two builds need
//              different counts.
//
//	EVIDENCE  : After the synchronization to shogosrc b6bb2d1 (the
//              inline GetMsg of packet.h), some functions of the file
//              are near (a tie, progress/COMPILERS.md "Ties: the count
//              of declarations"). Tested 0 to 24:
//              CLIENT.EXE: 12 unused declarations before the includes
//              make LMessageImpl::ReadRawFL (0x433d90), ReadObjectFL
//              (0x433dd0), ReadCompVectorFL (0x433fb0) and
//              ReadCompRotationFL (0x434260) identical again, and keep
//              ReadDWordFL (0x433aa0) and ReadStringFL (0x433c00)
//              identical. ReadByteFL (0x433940) is then near (4
//              instructions with other operands); it is identical with
//              0 to 4 and 13 to 20, but these counts lose 2 to 4 of the
//              others. No count makes all seven identical.
//              SERVER.DLL: 6 to 13 or 22 to 24 make lmsg_AfterRead
//              (0x10012a8e) identical again.
//              The other identical functions of the file stay
//              identical.
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's ties in
// lmessage.cpp. The Blood II translation unit had other declarations
// than this source.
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
#ifdef LT_CLIENT_BUILD
extern int blood2src_pre10;
extern int blood2src_pre11;
#endif
