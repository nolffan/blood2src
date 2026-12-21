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
//	EVIDENCE  : The count of declarations before the includes decides
//              the x87 operand order of some functions (a tie,
//              progress/COMPILERS.md "Ties: the count of
//              declarations"). With shogosrc 25dcd08 the counts that
//              make these functions identical in both binaries are:
//              DoesBoxIntersectBSP (CLIENT.EXE 0x413000, SERVER.DLL
//              0x10002706): 1 to 8, 17 to 24, 33 to 40 (not 9 to 16,
//              28 to 32, 41 to 48); DoesSegmentIntersectBSP
//              (CLIENT.EXE 0x412c90, SERVER.DLL 0x10002393): 28 to 41
//              (not 0 to 24). 33 to 40 give both, thus 36.
//              DoInterObjectCollisionResponse
//              (SERVER.DLL 0x10003c19) is identical only with 28 (tested
//              0 to 48), which loses DoesBoxIntersectBSP in both
//              binaries. At dced115 the count was 1 (tested 0 to 7).
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's ties in
// DoesBoxIntersectBSP and DoesSegmentIntersectBSP. The Blood II
// translation unit had other declarations than this source.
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
extern int blood2src_pre14;
extern int blood2src_pre15;
extern int blood2src_pre16;
extern int blood2src_pre17;
extern int blood2src_pre18;
extern int blood2src_pre19;
extern int blood2src_pre20;
extern int blood2src_pre21;
extern int blood2src_pre22;
extern int blood2src_pre23;
extern int blood2src_pre24;
extern int blood2src_pre25;
extern int blood2src_pre26;
extern int blood2src_pre27;
extern int blood2src_pre28;
extern int blood2src_pre29;
extern int blood2src_pre30;
extern int blood2src_pre31;
extern int blood2src_pre32;
extern int blood2src_pre33;
extern int blood2src_pre34;
extern int blood2src_pre35;
