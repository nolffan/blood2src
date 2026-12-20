//------------------------------------------------------------------
//
//	FILE	  : localdriver_b2.cpp
//
//	PURPOSE	  : The Blood II change to localdriver.cpp (../shogosrc,
//              src/engine/shared/localdriver.cpp). A fragment: splice
//              it into the host file at the import (see
//              src/engine-blood2/README.md).
//
//	HOST	  : localdriver.cpp, at the end of the file (after
//              CLocalDriver::RecvPacket).
//
//	EVIDENCE  : The file turns the optimizer off (#pragma optimize).
//              In Blood II the optimizer is on again at the end of the
//              file. Thus the template functions that the compiler
//              makes at the end of the translation unit are optimized,
//              and the code of the file does not expand them:
//                CLocalDriver::GetPacket calls
//                CMoArray<DBYTE>::GetArray ("mov eax,[ecx] / ret")
//                CLIENT.EXE  GetPacket 0x435a90, GetArray 0x435dd0
//                SERVER.DLL  GetPacket 0x10013475, GetArray 0x1001375f
//              With this change, GetPacket is identical in the two
//              binaries (msvc-5.00-7303), and the other functions of
//              the file do not change. GetArray is too small for
//              exematch, but it is the same code. In Shogo, GetPacket
//              expands GetArray (shogosrc's source as it is).
//              The function lists had GetArray as a Blood II-only row
//              ("new? (after localdriver.cpp)").
//
//------------------------------------------------------------------

//@ append

// Blood II: the optimizer is on again after the code of this file (the
// template functions that the compiler makes here are optimized).
#pragma optimize("", on)
