//------------------------------------------------------------------
//
//	FILE	  : de_mainworld_b2.h
//
//	PURPOSE	  : The Blood II tie of de_mainworld.cpp
//              (src/engine/shared/), server build only. Server.dsp
//              (src/engine-blood2/projects/) gives it to the compile of
//              de_mainworld.cpp with /FI, so it comes before the first
//              #include of the file, and the shared source does not
//              change.
//
//	EVIDENCE  : After the synchronization to shogosrc b6bb2d1 (the
//              inline GetMsg of packet.h), w_InitLightTable (SERVER.DLL
//              0x1000723c) is identical with 11 to 24 or 48 unused
//              declarations before the includes (tested 0 to 24, 32,
//              40, 48, 64, 96, 128; a tie, progress/COMPILERS.md "Ties:
//              the count of declarations"). Before, it was near with
//              each count.
//              w_TransformWorldModel (0x10007b5d) is near with each of
//              these counts, also with declarations before the function
//              (1 to 16) and with shogosrc's parentheses. Without GetMsg
//              it is identical. Thus GetMsg moved it.
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's tie in
// w_InitLightTable. The Blood II translation unit had other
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
extern int blood2src_pre10;
extern int blood2src_pre11;
extern int blood2src_pre12;
extern int blood2src_pre13;
