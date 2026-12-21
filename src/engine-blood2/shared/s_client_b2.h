//------------------------------------------------------------------
//
//	FILE	  : s_client_b2.h
//
//	PURPOSE	  : The Blood II tie of s_client.cpp (src/engine/shared/),
//              Client build only. Client.dsp (src/engine-blood2/
//              projects/) gives it to the compile of s_client.cpp with
//              /FI, so it comes before the first #include of the file,
//              and the shared source does not change.
//
//	EVIDENCE  : After the synchronization to shogosrc 25dcd08 (new
//              declarations in netmgr.h and in s_client.cpp),
//              sm_TellClientToPreloadStuff (CLIENT.EXE 0x445df0) loads
//              two members in the other order (a tie,
//              progress/COMPILERS.md "Ties: the count of
//              declarations"). 3 to 10 unused declarations before the
//              includes make it identical again (tested 0 to 16). The
//              other identical functions of the file stay identical.
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's tie in
// sm_TellClientToPreloadStuff. The Blood II translation unit had other
// declarations than this source.
extern int blood2src_pre0;
extern int blood2src_pre1;
extern int blood2src_pre2;
extern int blood2src_pre3;
extern int blood2src_pre4;
extern int blood2src_pre5;
