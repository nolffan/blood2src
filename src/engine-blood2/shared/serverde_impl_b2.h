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
//              declarations"). 2, 3, 10 or 11 unused declarations before
//              the includes make it identical again (tested 0 to 16).
//              The other identical functions of the file stay identical.
//
//------------------------------------------------------------------

// RETAIL: unused declarations. They give retail's tie in
// si_AnyPointBehind. The Blood II translation unit had other
// declarations than this source.
extern int blood2src_pre0;
extern int blood2src_pre1;
