//------------------------------------------------------------------
//
//	FILE	  : impl_common_b2.cpp
//
//	PURPOSE	  : The Blood II change to impl_common.cpp (../shogosrc,
//              src/engine/shared/impl_common.cpp). A fragment: splice
//              it into the host file at the import (see
//              src/engine-blood2/README.md).
//
//	HOST	  : impl_common.cpp, before the first #include.
//
//	EVIDENCE  : SERVER.DLL 0x10010095 (194 bytes) is
//              ic_UncompressSuperRotation. With shogosrc's source it
//              is near: the two operands of one product of the dot
//              product are in the other order (a tie,
//              progress/COMPILERS.md "Ties: the count of
//              declarations"). 3, 7, 11, 15 or 19 unused declarations
//              before the includes make it identical. 11 and 15 lose
//              no other function of SERVER.DLL.
//              In CLIENT.EXE each count from 3 to 31 loses
//              gr_GetPerpendicularVector (0x428540), which is identical
//              with no declarations. Thus the declarations are only in
//              the server build.
//              Result (msvc-5.00-7303): SERVER.DLL 66 identical
//              functions (65 without); CLIENT.EXE does not change (47).
//
//	NOTE	  : The survey gave five functions of this file in
//              CLIENT.EXE as Blood II-only code. They are shogosrc's
//              functions (docs/ENGINE.md, "The Blood II-only code"):
//              0x428540 gr_GetPerpendicularVector (identical),
//              0x428fe0 ci_SetupRotationFromMatrix (near),
//              0x42b1e0 ic_UncompressRotation (near: the frame is 4
//              bytes larger),
//              0x42ba60 ci_AlignRotation (near),
//              0x42c380 IC_Matrix::Mul (near).
//
//------------------------------------------------------------------

//@ prepend
#ifdef LT_SERVER_BUILD
// RETAIL: unused declarations. They give retail's ties in
// ic_UncompressSuperRotation (server 0x10010095). The Blood II
// translation unit had more declarations than this source.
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
#endif
