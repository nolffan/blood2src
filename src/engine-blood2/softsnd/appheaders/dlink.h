// This is for simple but very convenient doubly linked lists..
// You need a DLink for the list head, and this just defines
// really common routines to insert, remove, and tie off.

//------------------------------------------------------------------
// blood2src: the dlink.h of the LithTech developer pack of May 1998
// (appheaders\dlink.h), for softsnd.cpp in Blood II's SOFTSND.DLL
// only. The other files of this directory are copies of
// src/Shogo/AppHeaders/basedefs_de.h and basetypes_de.h: basetypes_de.h
// includes "dlink.h" from its own directory, so it gets this file. The
// other headers come from src/Shogo/AppHeaders (SoftSnd.dsp's /I).
//
// In this DLink, m_pNext is at +0 and m_pPrev at +4. In the DLink of
// Shogo's and Blood II's game SDK (src/Shogo/AppHeaders/dlink.h,
// src/Blood2/AppHeaders/dlink.h), m_pPrev is at +0. With this DLink,
// 13 more functions of SOFTSND.DLL are identical (130 to 143: si_
// functions, CSoundStream::Read, the lists of the sound manager), and
// the constructor of g_SoundMgr (_$E14, 0x10001050) is dl_InitList, as
// in Shogo. With Shogo's DLink, it needed stores in another order. No
// function is lost. Blood II's SOFTSND.DLL (1998-10-30) is older than
// its CLIENT.EXE (1999-02-24).
//
// Tested and not kept: (1) all the headers of May 1998 (basedefs_de.h,
// basetypes_de.h, ...): 142, not more, and softsnd.cpp needs changes to
// compile with them (their DVector is a C struct, and they have no
// DStream); (2) this file given first with /FI: 142, because
// CSoundStream::Read (0x10002ff0) needs the declarations in this order
// (progress/COMPILERS.md, "Ties: the count of declarations").
//
// One change from May 1998: CheapDLink, which basetypes_de.h of the SDK
// headers uses. Its links are in the order of DLink.
//------------------------------------------------------------------

#ifndef __DLINK_H__
#define __DLINK_H__


	#include "basetypes_de.h"


	// This goes thru and C++ deletes everything in a list.
	// You need a DLink *pCur, *pNext;
	#define CPP_DELETELIST(_list_pointer, type) \
	{\
		pCur = (_list_pointer)->m_Head.m_pNext;\
		while(pCur != &(_list_pointer)->m_Head)\
		{\
			pNext = pCur->m_pNext;\
			delete ((type*)pCur->m_pData);\
			pCur = pNext;\
		}\
		dl_InitList(_list_pointer);\
	}


	// Use these to declare blank DLinks and DLists.
	#define DECLARE_DLINK(name) \
		DLink name = {&(name), &(name), 0};

	#define DECLARE_DLIST(name) \
		DList name = {0, &name.m_Head, &name.m_Head, 0};


	typedef struct DLink_t
	{
		struct DLink_t *m_pNext, *m_pPrev;
		void *m_pData;
	} DLink;

	typedef struct CheapDLink_t
	{
		DLink *m_pNext, *m_pPrev;
	} CheapDLink;

	INLINE_FN void dl_TieOff(DLink *pLink)
	{
		pLink->m_pNext = pLink->m_pPrev = pLink;
	}

	INLINE_FN void dl_Insert(DLink *pAfter, DLink *pLink)
	{
		pLink->m_pPrev = pAfter;
		pLink->m_pNext = pAfter->m_pNext;
		pLink->m_pPrev->m_pNext = pLink->m_pNext->m_pPrev = pLink;
	}

	INLINE_FN void dl_Remove(DLink *pLink)
	{
		pLink->m_pPrev->m_pNext = pLink->m_pNext;
		pLink->m_pNext->m_pPrev = pLink->m_pPrev;
	}


	// You can use this list structure to wrap up a linked list
	// if you want to keep a count of the elements.
	typedef struct DList_t
	{
		unsigned long	m_nElements;
		DLink			m_Head;
	} DList;

	INLINE_FN void dl_InitList(DList *pList)
	{
		dl_TieOff(&pList->m_Head);
		pList->m_nElements = 0;
	}

	INLINE_FN void dl_AddAfter(DList *pList, DLink *pAfter, DLink *pLink, void *pObj)
	{
		pLink->m_pData = pObj;
		dl_Insert(pAfter, pLink);
		++pList->m_nElements;
	}

	INLINE_FN void dl_AddBefore(DList *pList, DLink *pBefore, DLink *pLink, void *pObj)
	{
		dl_AddAfter(pList, pBefore->m_pPrev, pLink, pObj);
	}

	INLINE_FN void dl_AddHead(DList *pList, DLink *pLink, void *pObj)
	{
		dl_AddAfter(pList, &pList->m_Head, pLink, pObj);
	}

	INLINE_FN void dl_AddTail(DList *pList, DLink *pLink, void *pObj)
	{
		dl_AddAfter(pList, pList->m_Head.m_pPrev, pLink, pObj);
	}

	INLINE_FN void dl_RemoveAt(DList *pList, DLink *pLink)
	{
		dl_Remove(pLink);
		--pList->m_nElements;
	}


#endif
