//------------------------------------------------------------------
//
//	FILE	  : de_objects_b2.cpp
//
//	PURPOSE	  : The Blood II change to de_objects.cpp (../shogosrc,
//              src/engine/shared/de_objects.cpp). A fragment: splice
//              it into the host file at the import (see
//              src/engine-blood2/README.md).
//
//	HOST	  : de_objects.cpp, before the first #include.
//
//	EVIDENCE  : CLIENT.EXE 0x41d2d0 (716 bytes) is MatMul of the SDK
//              (AppHeaders/matrix_ops.h, INLINE_FN). msvc-5.00-7303
//              does not expand it in de_objects.cpp, model.cpp,
//              moveobject.cpp, render.cpp and serverde_impl.cpp, and
//              the linker keeps the copy of de_objects.obj (the first
//              object). Shogo's compiler expands it, so Shogo has no
//              such function, and the survey gave it as Blood II-only
//              code ("new? (after de_objects.cpp)").
//              Without the declarations, the copy is near: the operands
//              of the first sum and the registers of pMat1 and pMat2
//              are in the other order (a tie, progress/COMPILERS.md
//              "Ties: the count of declarations"). 14, 18, 22 or 26
//              unused declarations before the includes make it
//              identical. 18 is the count that also keeps
//              MatVMul_InPlace_H of SERVER.DLL (0x10008884) identical.
//              Result (msvc-5.00-7303): CLIENT.EXE 10 identical
//              functions (9 without), SERVER.DLL 11 (11 without).
//
//------------------------------------------------------------------

//@ prepend
// RETAIL: unused declarations. They give retail's ties in MatMul
// (Client 0x41d2d0). The Blood II translation unit had more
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
extern int blood2src_pre14;
extern int blood2src_pre15;
extern int blood2src_pre16;
extern int blood2src_pre17;
