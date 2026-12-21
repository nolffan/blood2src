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


// StdLith struct_bank.h. d3d_QueueTexturePass calls the out-of-line copy
// of the inline sb_Allocate (0x10008ec0), and d3d_QueueLightmapPoly
// expands it. Probably profile feedback gave these two results (see
// docs/ENGINE.md). Here sb_Allocate is a function, and sb_AllocateInline
// is the inline function with the same code.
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

void* sb_Allocate(StructBank *pBank);									// 0x10008ec0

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


struct TLVec
{
	float	x, y, z;
};

// The 32-byte TL vertex (D3DTLVERTEX, FVF 0x1c4) as the clippers see it.
// TLVec (not DVector, which has a constructor) as in ../shogosrc's
// lmsurfaces.cpp: with DVector, d3d_XFormClipView is not identical.
struct ClipVert
{
	// d3d_QueueLightmapPoly calls the array constructor (0x100050e0)
	// for its ClipVert array. TLVec has no constructor, thus ClipVert
	// has one.
	ClipVert() {}

	TLVec			m_vPos;				// +0x00
	float			m_fRHW;				// +0x0c
	DWORD			m_Diffuse;			// +0x10
	DWORD			m_Specular;			// +0x14
	float			m_fU;				// +0x18
	float			m_fV;				// +0x1c
};

struct TLMatrix
{
	float	m[4][4];
};

// The view of the frame (common_draw.cpp, g_ViewParams 0x1005255c). Only
// the fields that this file uses.
struct ViewParams
{
	char		m_Pad00[0x88];
	float		m_NearZ;				// +0x88
	char		m_Pad8C[0x90 - 0x8c];
	float		m_FarZ;					// +0x90 (Shogo: +0x8c)
	char		m_Pad94[0x11c - 0x94];
	TLMatrix	m_mWorldToCamera;		// +0x11c
	TLMatrix	m_m15C;					// +0x15c
	TLMatrix	m_m19C;					// +0x19c
	TLMatrix	m_mFullTransform;		// +0x1dc
	float		m_fProjScaleX;			// +0x21c
	float		m_fProjCenterX;			// +0x220
	float		m_fProjScaleY;			// +0x224
	float		m_fProjCenterY;			// +0x228
	float		m_fProjScaleZ;			// +0x22c
	float		m_fProjOffsetZ;			// +0x230
};

struct PolyGroup;

// The render data of a texture. Shogo has one group pointer at +0x18.
// Blood II has a table of groups at +0x18: 0x1000c650 reads
// "mov 0x18(%ebp,%edx,4),%ebx" with the group index in edx.
struct SharedTexture
{
	BYTE			m_Pad00[0x18];
	PolyGroup		*m_pGroups[1];			// +0x18 (the size is not known)
};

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

// Shogo's inline functions that icl did not expand (out-of-line copies
// with callers in many files; the names are not known).
void	d3d_TransformToView(TLVec *pVec, ViewParams *pParams);				// 0x1003b010
void	d3d_ProjectClipVert(ClipVert *pVert, ViewParams *pParams);			// 0x1000aaf0

#endif
