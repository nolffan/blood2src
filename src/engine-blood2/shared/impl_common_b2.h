//------------------------------------------------------------------
//
//	FILE	  : impl_common_b2.h
//
//	PURPOSE	  : The Blood II tie of impl_common.cpp
//              (src/engine/shared/), server build only. Server.dsp
//              (src/engine-blood2/projects/) gives it to the compile of
//              impl_common.cpp with /FI, so it comes before the first
//              #include of the file, and the shared source does not
//              change.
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
//              with no declarations. Thus Client.dsp does not use it.
//
//------------------------------------------------------------------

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
