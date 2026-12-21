// b2_lmsurfaces.h -- the types of Blood II's lmsurfaces.cpp (D3D.REN).
//
// ../shogosrc keeps these types in its lmsurfaces.cpp (not in a header).
// This header has the same layouts, with the Blood II changes. The proof
// for each change is in the comment of the field.
//
// The globals: Blood II puts the .data of D3D.REN 0xd040 bytes after
// Shogo's d3d.ren for the globals of d3d_state.h and common_draw.h. For
// example g_pD3DDevice is 0x100461f8 in Shogo and 0x10053238 in Blood II,
// g_pCurTexture is 0x10046520 and 0x10053560.

#ifndef __B2_LMSURFACES_H__
#define __B2_LMSURFACES_H__

#include <string.h>
#include "d3d_state.h"
#include "common_draw.h"
#include "b2_lmclip.h"


// StdLith struct_bank.h. d3d_QueueTexturePass calls the out-of-line copy
// of the inline sb_Allocate (0x10008ec0), and d3d_QueueLightmapPoly
// expands it. Probably profile feedback gave these two results (see
// docs/ENGINE.md). Here sb_Allocate is a function, and sb_AllocateInline
// is the inline function with the same code. The link takes sb_Allocate
// from the out-of-line copy (COMDAT) of drawoverlays.obj.
typedef struct StructLink_t
{
	struct StructLink_t *m_pSLNext;
} StructLink;

typedef struct StructBank_t
{
	unsigned long	m_StructSize;
	unsigned long	m_AlignedStructSize;
	unsigned long	m_CacheSize;
	unsigned long	m_nPages;
	unsigned long	m_nTotalObjects;
	void			*m_PageHead;
	StructLink		*m_FreeListHead;
} StructBank;

int sb_AllocateNewStructPage(StructBank *pBank, unsigned long nAllocations);	// 0x10041150 (StdLith)

#ifdef BLOOD2SRC_DEBUG
// With /Z7 /Oy-, icl expands all the sb_Allocate calls in
// drawoverlays.obj and does not write the out-of-line copy. Then the link
// of D3D.REN cannot find sb_Allocate. The debug variants use the inline
// function here. This changes no byte of the release build.
#define sb_Allocate sb_AllocateInline
#else
void* sb_Allocate(StructBank *pBank);									// 0x10008ec0
#endif

inline void* sb_AllocateInline(StructBank *pBank)
{
	StructLink *pRet;

	pRet = pBank->m_FreeListHead;
	if (!pRet)
	{
		sb_AllocateNewStructPage(pBank, pBank->m_CacheSize);
		pRet = pBank->m_FreeListHead;
		if (!pRet)
			return 0;
	}

	pBank->m_FreeListHead = pRet->m_pSLNext;
	return pRet;
}


struct PolyGroup;

// A surface of the world.
struct WorldSurface
{
	BYTE			m_Pad00[0x24];
	DVector			m_LMP;					// +0x24: the lightmap U vector
	DVector			m_LMQ;					// +0x30: the lightmap V vector
	BYTE			m_Pad3C[0x48 - 0x3c];
	SharedTexture	*m_pTexture;			// +0x48
};

// The lightmap texture of a polygon (d3d_texture.cpp).
struct LMTexture
{
	BYTE			m_Pad00[0x08];
	DWORD			m_MemoryUse;			// +0x08
	DWORD			m_FrameCode;			// +0x0c
	BYTE			m_Pad10[0x14 - 0x10];
	LPDIRECT3DTEXTURE2	m_pD3DTexture;		// +0x14
};

// The vertex of a world polygon (0x18 bytes).
struct SPolyVertex
{
	float			*m_pVec;				// +0x00 (x, y, z)
	float			m_TexU, m_TexV;			// +0x04: the texture coordinates
	float			m_LMU, m_LMV;			// +0x0c: the lightmap coordinates
	float			m_Unknown14;			// +0x14
};

struct WorldPoly
{
	BYTE			m_Pad00[0x10];
	WorldSurface	*m_pSurface;			// +0x10
	BYTE			m_Pad14[0x18 - 0x14];
	void			*m_pLightmapData;		// +0x18
	BYTE			m_Pad1C[0x20 - 0x1c];
	DVector			m_LMOrigin;				// +0x20
	LMTexture		*m_pLMTexture;			// +0x2c
	BYTE			m_Pad30[0x40 - 0x30];
	WORD			m_nVertices;			// +0x40
	WORD			m_nExtraVertices;		// +0x42
	SPolyVertex		m_Vertices[1];			// +0x44
};

// A polygon of the texture pass (bank g_DeferredPolyBank, 0x18 bytes).
struct DeferredPoly
{
	WorldPoly		*m_pPoly;				// +0x00
	DWORD			m_iVert;				// +0x04
	DWORD			m_nVerts;				// +0x08
	DWORD			m_bTransform;			// +0x0c
	DWORD			m_ClipFlags;			// +0x10
	DeferredPoly	*m_pNext;				// +0x14
};

// The polygons of one texture (bank g_PolyGroupBank, 0x0c bytes).
struct PolyGroup
{
	SharedTexture	*m_pTexture;			// +0x00
	DeferredPoly	*m_pPolies;				// +0x04
	PolyGroup		*m_pNext;				// +0x08
};

// d3d_draw.cpp
extern PolyGroup	*g_pPolyGroups;			// 0x10052ff8: the texture groups of the texture pass
extern StructBank	g_PolyGroupBank;		// 0x10052ffc: the PolyGroup bank
extern StructBank	g_DeferredPolyBank;		// 0x10053018: the DeferredPoly bank
extern ClipVert		*g_TLVertPool;			// 0x10053058 (g_nTLVertPool 0x10053050, g_nTLVertPool14 0x10053054)

BOOL	d3d_ClipPoly(DWORD nClipFlags, ClipVert **ppVerts, int *pnVerts);	// 0x10009290
void	d3d_DeferPoly(WorldPoly *pPoly);										// 0x100169e0
void	d3d_GetPolyVertices(WorldPoly *pPoly, SPolyVertex **ppVerts, DWORD *pnVerts);	// 0x10008f20

#endif
