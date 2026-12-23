// b2_lmclip.h -- the types and the inline clippers of the 32-byte clip
// vertices (Blood II, D3D.REN).
//
// lmsurfaces.cpp (d3d_QueueLightmapPoly) and drawlightmaps_new.cpp
// (d3d_DrawLMOnlyPoly) expand the same inline functions: the six
// LM_CLIP_PLANE clippers with RoundF, LMClipPoly and d3d_XFormClipTL.
// Thus they are in this header. Probably Blood II had them in a header
// too, because the two retail files have the same code.
//
// The call of d3d_TransformToView: lmsurfaces.cpp calls it directly (it
// is in another file). drawlightmaps_new.cpp has d3d_TransformToView, and
// retail pushes the arguments. A direct call gives it a /Qip register
// entry. Thus drawlightmaps_new.cpp defines B2_LMCLIP_PUSHED_TRANSFORM
// before it includes this header, and the call goes through a constant
// function pointer (a direct call of the stack entry, no data).

#ifndef __B2_LMCLIP_H__
#define __B2_LMCLIP_H__

#include "d3d_state.h"
#include "common_draw.h"


struct TLVec
{
	float	x, y, z;
};

// The 32-byte TL vertex (D3DTLVERTEX, FVF 0x1c4) as the clippers see it.
// TLVec (not DVector, which has a constructor) as in ../shogosrc's
// lmsurfaces.cpp: with DVector, d3d_XFormClipView is not identical.
struct ClipVert
{
	// d3d_QueueLightmapPoly and d3d_DrawLMOnlyPoly call the array
	// constructor (0x100050e0) for their ClipVert arrays. TLVec has no
	// constructor, thus ClipVert has one.
	ClipVert() {}

	TLVec			m_vPos;				// +0x00
	float			m_fRHW;				// +0x0c
	union
	{
		DWORD		m_Diffuse;			// +0x10
		BYTE		m_Color[4];			// +0x10 (b, g, r, a)
	};
	DWORD			m_Specular;			// +0x14
	float			m_fU;				// +0x18
	float			m_fV;				// +0x1c
};

struct TLMatrix
{
	float	m[4][4];
};

// The view of the frame (common_draw.cpp, g_ViewParams 0x1005255c). Only
// the fields that the Blood II files use.
struct ViewParams
{
	char		m_Pad00[0x1c];
	int			m_Left;					// +0x1c
	int			m_Top;					// +0x20
	int			m_Right;				// +0x24
	int			m_Bottom;				// +0x28
	char		m_Pad2C[0x88 - 0x2c];
	float		m_NearZ;				// +0x88
	char		m_Pad8C[0x90 - 0x8c];
	float		m_FarZ;					// +0x90 (Shogo: +0x8c)
	char		m_Pad94[0xdc - 0x94];
	TLMatrix	m_mProjection;			// +0xdc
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
	char		m_Pad234[0x3b4 - 0x234];
	TLVec		m_Pos;					// +0x3b4 (d3d_skyobjects.cpp)
};

#ifndef B2_LMCLIP_OWN_TEXTURE	// (a file of shogosrc has its own SharedTexture)
struct TextureData;
struct PolyGroup;

// The texture of the engine (only the fields that the Blood II files
// use). Shogo has one group pointer at +0x18 (m_pGroup). Blood II has a
// table of groups at +0x18: 0x1000c650 reads "mov 0x18(%ebp,%edx,4),%ebx"
// with the group index in edx.
struct SharedTexture
{
	BYTE			m_Pad00[0x08];
	TextureData		*m_pRenderData;			// +0x08: the render data of each stage
	BYTE			m_Pad0C[0x18 - 0x0c];
	PolyGroup		*m_pGroups[1];			// +0x18 (the size is not known)
	BYTE			m_Pad1C[0x30 - 0x1c];
	char			m_bTranslucent;			// +0x30 (?): draw in the second pass
};
#endif

// Shogo's inline functions that icl did not expand (out-of-line copies
// with callers in many files). The name of d3d_TransformToView is not
// known. 0x1000aaf0 is d3d_ProjectTLVert of ../shogosrc's
// drawlinesystem.cpp: its TLVertex has the layout of ClipVert.
struct TLVertex;
void	d3d_TransformToView(TLVec *pVec, ViewParams *pParams);				// 0x1003b010 (drawlightmaps_new.cpp)
void	d3d_ProjectTLVert(TLVertex *pVert, ViewParams *pParams);			// 0x1000aaf0 (drawlinesystem.cpp)
#define d3d_ProjectClipVert(pVert, pParams)	d3d_ProjectTLVert((TLVertex*)(pVert), (pParams))

#ifdef B2_LMCLIP_PUSHED_TRANSFORM
static void (* const g_pfnTransformToView)(TLVec*, ViewParams*) = d3d_TransformToView;
#define LMCLIP_TRANSFORM_TO_VIEW	g_pfnTransformToView
#else
#define LMCLIP_TRANSFORM_TO_VIEW	d3d_TransformToView
#endif


// Matrix multiply with the homogenous divide (MatVMul_InPlace_H).
inline float TL_MatVMul_InPlace_H(TLMatrix *pMat, TLVec *pSrc)
{
	float one_over_w = 1.0f / (pMat->m[3][0]*pSrc->x + pMat->m[3][1]*pSrc->y + pMat->m[3][2]*pSrc->z + pMat->m[3][3]);
	DVector temp;

	temp.x = one_over_w * (pMat->m[0][0]*pSrc->x + pMat->m[0][1]*pSrc->y + pMat->m[0][2]*pSrc->z + pMat->m[0][3]);
	temp.y = one_over_w * (pMat->m[1][0]*pSrc->x + pMat->m[1][1]*pSrc->y + pMat->m[1][2]*pSrc->z + pMat->m[1][3]);
	temp.z = one_over_w * (pMat->m[2][0]*pSrc->x + pMat->m[2][1]*pSrc->y + pMat->m[2][2]*pSrc->z + pMat->m[2][3]);

	pSrc->x = temp.x; pSrc->y = temp.y; pSrc->z = temp.z;
	return(one_over_w);
}


// Defines...

#define CPLANE_NEAR		0x01
#define CPLANE_FAR		0x02
#define CPLANE_LEFT		0x04
#define CPLANE_TOP		0x08
#define CPLANE_RIGHT	0x10
#define CPLANE_BOTTOM	0x20


// Round to the nearest integer in the mode of the FPU.
inline long RoundF(float f)
{
	long n;
	__asm fld f
	__asm fistp n
	return n;
}

#define CLR(p, i)	(((unsigned char*)&(p)->m_Diffuse)[i])

inline void LerpClipVert(ClipVert *a, ClipVert *b, ClipVert *dst, float t)
{
	dst->m_fU = (b->m_fU - a->m_fU) * t + a->m_fU;
	dst->m_fV = (b->m_fV - a->m_fV) * t + a->m_fV;
	CLR(dst, 2) = (unsigned char)RoundF(CLR(a, 2) + (CLR(b, 2) - CLR(a, 2)) * t);
	CLR(dst, 1) = (unsigned char)RoundF(CLR(a, 1) + (CLR(b, 1) - CLR(a, 1)) * t);
	CLR(dst, 0) = (unsigned char)RoundF(CLR(a, 0) + (CLR(b, 0) - CLR(a, 0)) * t);
	CLR(dst, 3) = (unsigned char)RoundF(CLR(a, 3) + (CLR(b, 3) - CLR(a, 3)) * t);
}

inline float ClipEdgeNear(TLVec *a, TLVec *b, TLVec *dst)
{
	float t;

	t = (g_ViewParams.m_NearZ - a->z) / (b->z - a->z);
	dst->x = (b->x - a->x) * t + a->x;
	dst->y = (b->y - a->y) * t + a->y;
	dst->z = g_ViewParams.m_NearZ;
	return(t);
}

inline float ClipEdgeLeft(TLVec *a, TLVec *b, TLVec *dst)
{
	float t, fZ;

	t = -(a->x + a->z) / (b->x - a->x + b->z - a->z);
	dst->y = (b->y - a->y) * t + a->y;
	fZ = (b->z - a->z) * t + a->z;
	dst->z = fZ;
	dst->x = -fZ;
	return(t);
}

inline float ClipEdgeTop(TLVec *a, TLVec *b, TLVec *dst)
{
	float t, fZ;

	t = -(a->y - a->z) / ((b->y - a->y) - b->z + a->z);
	dst->x = (b->x - a->x) * t + a->x;
	fZ = (b->z - a->z) * t + a->z;
	dst->z = fZ;
	dst->y = fZ;
	return(t);
}

inline float ClipEdgeRight(TLVec *a, TLVec *b, TLVec *dst)
{
	float t, fZ;

	t = -(a->x - a->z) / ((b->x - a->x) - b->z + a->z);
	dst->y = (b->y - a->y) * t + a->y;
	fZ = (b->z - a->z) * t + a->z;
	dst->z = fZ;
	dst->x = fZ;
	return(t);
}

inline float ClipEdgeBottom(TLVec *a, TLVec *b, TLVec *dst)
{
	float t, fZ;

	t = -(a->y + a->z) / (b->y - a->y + b->z - a->z);
	dst->x = (b->x - a->x) * t + a->x;
	fZ = (b->z - a->z) * t + a->z;
	dst->z = fZ;
	dst->y = -fZ;
	return(t);
}

inline float ClipEdgeFar(TLVec *a, TLVec *b, TLVec *dst)
{
	float t;

	t = (g_ViewParams.m_FarZ - a->z) / (b->z - a->z);
	dst->x = (b->x - a->x) * t + a->x;
	dst->y = (b->y - a->y) * t + a->y;
	dst->z = g_ViewParams.m_FarZ;
	return(t);
}

// A clipper: clips the polygon *ppVerts (*pnVerts vertices) against one
// plane into *ppOut. FALSE: nothing is left. The same as the clippers of
// drawmodel_tri.cpp (ClipNear .. ClipFar), but it copies an inside
// vertex as a structure (rep movsd).
//
// RETAIL BUG (common_draw.h): inside[] has 50 entries, and no clipper
// tests the vertex count. CLIP_INSIDE is 50 in the legacy build; the
// modern build (M-B10) gives room for a polygon of CLIP_MAXVERTS
// vertices, and its callers skip a larger polygon.
#define LM_CLIP_PLANE(NAME, INSIDE, EDGE) \
inline int NAME(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut) \
{ \
	unsigned long inside[CLIP_INSIDE]; \
	ClipVert *pV, *pEnd, *pPrev, *pCur, *pOutStart; \
	unsigned long *pFlag; \
	long nInside, i, iPrev; \
	float t; \
 \
	nInside = 0; \
	++g_nClipTests; \
 \
	pV = *ppVerts; \
	pEnd = pV + *pnVerts; \
	pFlag = inside; \
	for (; pV != pEnd; ++pV) \
	{ \
		unsigned long bIn = INSIDE; \
 \
		*pFlag = bIn; \
		nInside += bIn; \
		pFlag++; \
	} \
 \
	if (nInside == 0) \
		return(FALSE); \
 \
	if (nInside != *pnVerts) \
	{ \
		pOutStart = *ppOut; \
		iPrev = *pnVerts - 1; \
		pPrev = &(*ppVerts)[iPrev]; \
		for (i = 0; i < *pnVerts; i++) \
		{ \
			pCur = &(*ppVerts)[i]; \
 \
			if (inside[iPrev]) \
			{ \
				ClipVert *pCopy = (*ppOut)++; \
 \
				*pCopy = *pPrev; \
			} \
 \
			if (inside[iPrev] != inside[i]) \
			{ \
				t = EDGE(&pPrev->m_vPos, &pCur->m_vPos, &(*ppOut)->m_vPos); \
				LerpClipVert(pPrev, pCur, *ppOut, t); \
				++(*ppOut); \
			} \
 \
			iPrev = i; \
			pPrev = pCur; \
		} \
 \
		*pnVerts = *ppOut - pOutStart; \
		*ppVerts = pOutStart; \
		*ppOut += *pnVerts; \
	} \
 \
	return(TRUE); \
}

LM_CLIP_PLANE(LMClipNear,	(pV->m_vPos.z >= g_ViewParams.m_NearZ),	ClipEdgeNear)
LM_CLIP_PLANE(LMClipLeft,	(-pV->m_vPos.z < pV->m_vPos.x),			ClipEdgeLeft)
LM_CLIP_PLANE(LMClipTop,	(pV->m_vPos.y < pV->m_vPos.z),			ClipEdgeTop)
LM_CLIP_PLANE(LMClipRight,	(pV->m_vPos.x < pV->m_vPos.z),			ClipEdgeRight)
LM_CLIP_PLANE(LMClipBottom,	(-pV->m_vPos.z < pV->m_vPos.y),			ClipEdgeBottom)
LM_CLIP_PLANE(LMClipFar,	(pV->m_vPos.z <= g_ViewParams.m_FarZ),	ClipEdgeFar)

// Clips a polygon against the planes in nClipFlags, into the clip scratch
// buffer. FALSE: nothing is left.
inline BOOL LMClipPoly(DWORD nClipFlags, ClipVert **ppVerts, int *pnVerts)
{
	ClipVert *pOut;
	ClipVert *pVerts;
	int nVerts;
	DWORD cNear, cLeft, cTop, cRight, cBottom, cFar;

	pOut = g_pClipScratch;
	pVerts = *ppVerts;
	nVerts = *pnVerts;

	if (nClipFlags & CPLANE_NEAR)
	{
		if (!LMClipNear(&cNear, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (nClipFlags & CPLANE_LEFT)
	{
		if (!LMClipLeft(&cLeft, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (nClipFlags & CPLANE_TOP)
	{
		if (!LMClipTop(&cTop, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (nClipFlags & CPLANE_RIGHT)
	{
		if (!LMClipRight(&cRight, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (nClipFlags & CPLANE_BOTTOM)
	{
		if (!LMClipBottom(&cBottom, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (nClipFlags & CPLANE_FAR)
	{
		if (!LMClipFar(&cFar, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}

	*ppVerts = pVerts;
	*pnVerts = nVerts;
	return(TRUE);
}

// Transforms a polygon to the screen with g_ViewParams. FALSE: the
// polygon is clipped away.
inline BOOL d3d_XFormClipTL(ClipVert **ppVerts, int *pnVerts)
{
	ClipVert *pVert;
	int i;

	if (!g_ClipFlags)
	{
		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			pVert->m_fRHW = TL_MatVMul_InPlace_H(&g_ViewParams.m_mFullTransform, &pVert->m_vPos);
			pVert++;
		}
	}
	else
	{
		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			LMCLIP_TRANSFORM_TO_VIEW(&pVert->m_vPos, &g_ViewParams);
			pVert++;
		}

		if (!LMClipPoly(g_ClipFlags, ppVerts, pnVerts))
			return(FALSE);

		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			d3d_ProjectClipVert(pVert, &g_ViewParams);
			pVert++;
		}
	}

	return(TRUE);
}

#endif
