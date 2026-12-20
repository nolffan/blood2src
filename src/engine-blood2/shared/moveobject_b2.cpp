//------------------------------------------------------------------
//
//	FILE	  : moveobject_b2.cpp
//
//	PURPOSE	  : The Blood II change to moveobject.cpp (../shogosrc,
//              src/engine/shared/moveobject.cpp). A fragment: splice
//              it into the host file at the import (see
//              src/engine-blood2/README.md).
//
//	HOST	  : moveobject.cpp, the helper HasWorldModel (near the top
//              of the file, before the world model functions). It is
//              an inline function: it has no address of its own.
//
//	EVIDENCE  : In Blood II, HasWorldModel gives a DBOOL (char), not a
//              BOOL (int). The callers test a byte register:
//                SERVER.DLL 0x10017889 (IsWorldModel, the out-of-line
//                copy): "xor ecx,ecx / mov ecx,eax / test cl,cl".
//              With this change, msvc-5.00-7303 makes these functions
//              identical (and loses none):
//                CLIENT.EXE  0x439d50 InitialWorldModelRotate,
//                            0x43acb0 SetObjectBoundingBox,
//                            0x43ad50 DoObjectsIntersect,
//                            0x43b730 CollideAgainstWorld
//                SERVER.DLL  0x10015eda SetObjectBoundingBox,
//                            0x10016626 DoObjectsIntersect,
//                            0x10017889 IsWorldModel
//              Shogo's Client.exe and server.dll have the BOOL form.
//              The 3.x engine (AvP2, d3d/ph/fullintersectline.cpp) has
//              "inline LTBOOL HasWorldModel(LTObject *pObj)".
//
//------------------------------------------------------------------

//@ replace HasWorldModel
inline DBOOL HasWorldModel(LTObject *pObj)
{
	return pObj->m_ObjectType == OT_WORLDMODEL || pObj->m_ObjectType == OT_CONTAINER;
}
