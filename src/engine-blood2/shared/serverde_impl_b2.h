//------------------------------------------------------------------
//
//	FILE	  : serverde_impl_b2.h
//
//	PURPOSE	  : The Blood II tie of serverde_impl.cpp
//              (src/engine/shared/), server build only. Server.dsp
//              (src/engine-blood2/projects/) gives it to the compile of
//              serverde_impl.cpp with /FI, so it comes before the first
//              #include of the file, and the shared source does not
//              change.
//
//	EVIDENCE  : After the synchronization to shogosrc 25dcd08 (new
//              declarations in netmgr.h and visit_pvs.h),
//              si_AnyPointBehind (SERVER.DLL 0x1002379f) loads the y and
//              z products of the dot product in the other order (a tie,
//              progress/COMPILERS.md "Ties: the count of
//              declarations"). 2 declarations made it identical. After
//              the synchronization to 619bae6 (GetGuid in netmgr.h),
//              0, 7, 8, 15, 16, 24, 32, 40 or 48 make it and
//              si_AnyPointInFront (0x10023756) identical (tested 0 to
//              16, 24, 32, 40, 48). After the synchronization to
//              b6bb2d1 (GetMsg in packet.h), only 4 and 5 make the two
//              identical (tested 0 to 8).
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's tie in
// si_AnyPointBehind. The Blood II translation unit had other
// declarations than this source.
extern int blood2src_pre0;
extern int blood2src_pre1;
extern int blood2src_pre2;
extern int blood2src_pre3;
