//------------------------------------------------------------------
//
//	FILE	  : impl_common_b2.h
//
//	PURPOSE	  : The Blood II tie of impl_common.cpp
//              (src/engine/shared/). Client.dsp and Server.dsp
//              (src/engine-blood2/projects/) give it to the compile of
//              impl_common.cpp with /FI, so it comes before the first
//              #include of the file, and the shared source does not
//              change. The two builds need different counts.
//
//	EVIDENCE  : The functions below are near with some counts: the two
//              operands of a product, or the x87 order, are different
//              (a tie, progress/COMPILERS.md "Ties: the count of
//              declarations").
//              Before the synchronization to shogosrc b6bb2d1, the
//              server build had 11 declarations here, for
//              ic_UncompressSuperRotation (SERVER.DLL 0x10010095).
//              After it (the inline GetMsg of packet.h, the n[3] of
//              ic_ReadCompPos), tested 0 to 24 here:
//              SERVER.DLL: no count here makes PhysicsLT::GetStandingOn
//              (0x1000ee88), gr_GetPerpendicularVector (0x1000efec),
//              quat_ConvertFromMatrix (0x1000f670),
//              ic_UncompressSuperRotation (0x10010095) and
//              ic_GetFileList (0x100108d9) identical together. 4 here
//              make the first three identical. With them, 2 (or 6, 10)
//              declarations before ic_UncompressSuperRotation and 4 (or
//              8, 12) before ic_GetFileList in impl_common.cpp (BLOOD2,
//              LT_SERVER_BUILD) make the other two identical (tested 1
//              to 12 at each place).
//              CLIENT.EXE: 12 or 13 make quat_ConvertFromMatrix
//              (0x429970) and ci_EulerRotateX (0x429ad0) identical
//              again, and the other identical functions of the file
//              stay identical. 5 and 21 lose 0x429ba0.
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's ties in
// impl_common.cpp. The Blood II translation unit had more declarations
// than this source.
extern int blood2src_pre0;
extern int blood2src_pre1;
extern int blood2src_pre2;
extern int blood2src_pre3;
#ifdef LT_CLIENT_BUILD
extern int blood2src_pre4;
extern int blood2src_pre5;
extern int blood2src_pre6;
extern int blood2src_pre7;
extern int blood2src_pre8;
extern int blood2src_pre9;
extern int blood2src_pre10;
extern int blood2src_pre11;
#endif
