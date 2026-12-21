// lmsurfaces.cpp -- the lightmap pass of the two-pass lightmapped world
// (Blood II, D3D.REN). Staging file: the Blood II-only code.
//
// D3D.REN 0x1000c650 .. 0x1000e2b0 (8 of 8 functions written, all 8
// identical at the retail address):
//   0x1000c650   112  d3d_QueueTexturePass
//   0x1000c6c0   128  d3d_SetPolyLMTexture
//   0x1000c740    63  d3d_SetupClipVertsLM (name not known)
//   0x1000c780   192  d3d_SetupClipVertsLMUV (name not known)
//   0x1000c840   512  d3d_XFormClipView
//   0x1000ca40   160  d3d_SetClipVertsLMUV (name not known)
//   0x1000cae0   160  d3d_SetTLVertsLMUV (name not known)
//   0x1000cb80  5936  d3d_QueueLightmapPoly
//
// Evidence for the file: in Shogo, d3d_SetPolyLMTexture,
// d3d_QueueTexturePass and d3d_SetLMCoords are inline functions of
// lmsurfaces.cpp, and d3d_XFormClipView is its first function. icl 3.0
// did not expand these inline functions in Blood II. 0x1000c840 is
// identical to the d3d_XFormClipView of ../shogosrc. Only 0x1000cb80
// (the changed d3d_QueueLightmapPoly) calls 0x1000c650, 0x1000c740,
// 0x1000c780, 0x1000c840, 0x1000ca40 and 0x1000cae0. 0x1000c740,
// 0x1000c780, 0x1000ca40 and 0x1000cae0 have only a register entry (icl
// /Qip: eax, edx, ecx, then the stack), thus they are static functions
// of the same file as their caller. 0x1000c6c0 has a stack entry:
// 0x10039904 (another file) calls it too.
//
// The names of the static functions change the code: with some names
// (for example d3d_InitClipVertsLM), icl 3.0 gives 0x1000c740 and
// 0x1000c780 a stack entry, not the register entry. The names here give
// the retail code. They are not the original names.
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip
// -mIPOPT_inline_max_total_stats=2700.
//
// The inline option: d3d_QueueLightmapPoly expands d3d_XFormClipTL with
// the six clippers, TL_MatVMul_InPlace_H, the inline copy of
// d3d_QueueTexturePass (with two sb_Allocate) and d3d_CopyDWords, but
// not d3d_SetPolyLMTexture and the static functions. With the default
// total, icl stops before LMClipFar. With 2700 it expands the retail
// set (3000 is too large). In retail, d3d_QueueTexturePass (out of line)
// calls the out-of-line sb_Allocate, but the inline copy in
// d3d_QueueLightmapPoly expands it. Both results agree with profile
// feedback (the hot path expanded, the cold path not); see
// docs/ENGINE.md. That is not proved.

#include "b2_lmsurfaces.h"


// Inlines...

// Non-homogenous matrix multiply (matrix_ops.h MatVMul_InPlace).
inline void TL_MatVMul_InPlace(TLMatrix *pMat, TLVec *pSrc)
{
	TLVec temp;

	temp.x = pMat->m[0][0]*pSrc->x + pMat->m[0][1]*pSrc->y + pMat->m[0][2]*pSrc->z + pMat->m[0][3];
	temp.y = pMat->m[1][0]*pSrc->x + pMat->m[1][1]*pSrc->y + pMat->m[1][2]*pSrc->z + pMat->m[1][3];
	temp.z = pMat->m[2][0]*pSrc->x + pMat->m[2][1]*pSrc->y + pMat->m[2][2]*pSrc->z + pMat->m[2][3];
	pSrc->x = temp.x; pSrc->y = temp.y; pSrc->z = temp.z;
}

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

// Projects a camera-space vertex to the screen.
inline void d3d_ProjectView(ViewParams *pParams, ClipVert *pVert)
{
	float rhw;

	rhw = 1.0f / pVert->m_vPos.z;
	pVert->m_fRHW = rhw;
	pVert->m_vPos.x = (pVert->m_vPos.x*pParams->m_fProjScaleX + pVert->m_vPos.z*pParams->m_fProjCenterX) * rhw;
	pVert->m_vPos.y = (pVert->m_vPos.y*pParams->m_fProjScaleY + pVert->m_vPos.z*pParams->m_fProjCenterY) * rhw;
	pVert->m_vPos.z = (pVert->m_vPos.z*pParams->m_fProjScaleZ + pParams->m_fProjOffsetZ) * rhw;
}

// Sets the texture coordinates of a clip vertex. The retail code
// calculates u and v before it writes pVert.
inline void d3d_SetClipVertUV(ClipVert *pVert, float u, float v)
{
	pVert->m_fU = u;
	pVert->m_fV = v;
}

// Sets the lightmap texture coordinates of a vertex from the lightmap
// vectors of the surface (Shogo: inline d3d_SetLMCoords).
inline void d3d_SetLMCoords(WorldPoly *pPoly, SPolyVertex *pVert, ClipVert *pOut)
{
	DVector d;

	d.x = pVert->m_pVec[0] - pPoly->m_LMOrigin.x;
	d.y = pVert->m_pVec[1] - pPoly->m_LMOrigin.y;
	d.z = pVert->m_pVec[2] - pPoly->m_LMOrigin.z;
	d3d_SetClipVertUV(pOut,
		((d.x*pPoly->m_pSurface->m_LMP.x + d.y*pPoly->m_pSurface->m_LMP.y + d.z*pPoly->m_pSurface->m_LMP.z) * 0.05f + 0.5f) * g_TextureScale[0][0],
		((d.x*pPoly->m_pSurface->m_LMQ.x + d.y*pPoly->m_pSurface->m_LMQ.y + d.z*pPoly->m_pSurface->m_LMQ.z) * 0.05f + 0.5f) * g_TextureScale[0][1]);
}


// Defines...

#define CPLANE_NEAR		0x01
#define CPLANE_FAR		0x02
#define CPLANE_LEFT		0x04
#define CPLANE_TOP		0x08
#define CPLANE_RIGHT	0x10
#define CPLANE_BOTTOM	0x20

#define MAX_LMPOLY_VERTS	80
#define TLPOOL_GROWBY		1500

// Retail has no /Qip register entry for d3d_SetPolyLMTexture and
// d3d_XFormClipView: d3d_QueueLightmapPoly
// pushes the arguments. icl /Qip does not make a register entry for a
// function that takes the address of a parameter. This expression takes
// the address and makes no code (as in ../shogosrc's drawmodel_tri.cpp).
#define STACK_ENTRY_ONLY(param)		if (0) (void)&(param)
// d3d_QueueTexturePass gets only the stack entry without this
// expression. With it, its code changes.


// Functions of this file (the definitions are below).

DeferredPoly*	d3d_QueueTexturePass(WorldPoly *pPoly, PolyGroup **ppGroups, DWORD iGroup);
BOOL			d3d_SetPolyLMTexture(WorldPoly *pPoly);
BOOL			d3d_XFormClipView(ClipVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused);


// Round to the nearest integer in the mode of the FPU.
inline long RoundF(float f)
{
	long n;
	__asm fld f
	__asm fistp n
	return n;
}

#define CLR(p, i)	(((unsigned char*)&(p)->m_Diffuse)[i])

// Copies nCount DWORDs from pSrc to pDest (inline assembly with the
// "repnz" prefix, as in ../shogosrc).
__inline void d3d_CopyDWords(void *pDest, void *pSrc, DWORD nCount)
{
	__asm
	{
		mov		ecx, nCount
		mov		edi, pDest
		mov		esi, pSrc
		repnz movsd
	}
}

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

// A clipper of this file: clips the polygon *ppVerts (*pnVerts
// vertices) against one plane into *ppOut. FALSE: nothing is left. The
// same as the clippers of drawmodel_tri.cpp (ClipNear .. ClipFar), but
// it copies an inside vertex as a structure (rep movsd).
#define LM_CLIP_PLANE(NAME, INSIDE, EDGE) \
inline int NAME(void *pUnused, ClipVert **ppVerts, int *pnVerts, ClipVert **ppOut) \
{ \
	unsigned long inside[50]; \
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

// The inline copy of d3d_QueueTexturePass (the same code, with the
// inline sb_Allocate).
inline DeferredPoly* d3d_QueueTexturePassInline(WorldPoly *pPoly, PolyGroup **ppGroups, DWORD iGroup)
{
	SharedTexture *pTexture;
	PolyGroup *pGroup;
	DeferredPoly *pRef;

	pTexture = pPoly->m_pSurface->m_pTexture;
	pGroup = pTexture->m_pGroups[iGroup];
	if (pGroup)
	{
	}
	else
	{
		pGroup = (PolyGroup*)sb_AllocateInline(&g_PolyGroupBank);
		pGroup->m_pTexture = pTexture;
		pTexture->m_pGroups[iGroup] = pGroup;
		pGroup->m_pPolies = NULL;
		pGroup->m_pNext = *ppGroups;
		*ppGroups = pGroup;
	}

	pRef = (DeferredPoly*)sb_AllocateInline(&g_DeferredPolyBank);
	pRef->m_pNext = pGroup->m_pPolies;
	pGroup->m_pPolies = pRef;
	pRef->m_pPoly = pPoly;
	return(pRef);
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
			d3d_TransformToView(&pVert->m_vPos, &g_ViewParams);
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


// Functions...

static void d3d_SetupClipVertsLM(ClipVert *pOut, SPolyVertex *pVert, int nVerts);
static void d3d_SetupClipVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts);
static void d3d_SetClipVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts, DWORD iStage);
static void d3d_SetTLVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts, DWORD iStage);


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueLightmapPoly   [0x1000cb80]
//
//	PURPOSE:	Draws the lightmap pass of a world polygon, and queues the
//				polygon for the texture pass. The vertices of the texture
//				pass go into the TL vertex pool.
//
//	The changes from Shogo (0x1002bc20): the loops are static functions,
//	the clippers of d3d_XFormClipTL are in this file (inline, with a
//	structure copy), the clip path uses d3d_XFormClipView twice, the
//	caller defers the polygon when d3d_SetPolyLMTexture fails, and
//	d3d_QueueTexturePass gets the group list and the group index.
//	The array of ClipVert calls the array constructor (0x100050e0).
// ----------------------------------------------------------------------- //

void d3d_QueueLightmapPoly(WorldPoly *pPoly)
{
	ClipVert verts[MAX_LMPOLY_VERTS];
	ClipVert *pBase, *pVerts;
	DWORD nPolyVerts;
	SPolyVertex *pPolyVerts;
	int nVerts;
	DeferredPoly *pRef;

	d3d_GetPolyVertices(pPoly, &pPolyVerts, &nPolyVerts);
	nVerts = nPolyVerts;

	if (g_ClipFlags)
	{
		// Clipped: the vertices are made here. The texture pass uses
		// them again only when the clip did not change them.
		pBase = verts;
		pVerts = pBase;
		d3d_SetupClipVertsLM(verts, pPolyVerts, nVerts);

		if (d3d_XFormClipView(&pVerts, &nVerts, &g_ViewParams, 0))
		{

			if (pPoly->m_pLightmapData)
			{
				if (d3d_UpdateLightmap((LMWorldPoly*)pPoly))
				{
					if (pVerts == pBase)
					{
						d3d_SetClipVertsLMUV(pPoly, pVerts, pPolyVerts, nVerts, 0);
					}
					else
					{
						// Clipped: make the vertices again with the lightmap
						// coordinates, and clip them again.
						nVerts = nPolyVerts;
						pVerts = pBase;
						d3d_SetupClipVertsLMUV(pPoly, verts, pPolyVerts, nVerts);
						if (!d3d_XFormClipView(&pVerts, &nVerts, &g_ViewParams, 0))
							return;
					}
				}
				else if (!d3d_SetPolyLMTexture(pPoly))
				{
					d3d_DeferPoly(pPoly);
					return;
				}
			}
			else if (!d3d_SetPolyLMTexture(pPoly))
			{
				d3d_DeferPoly(pPoly);
				return;
			}

			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
				D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);

			pRef = d3d_QueueTexturePass(pPoly, &g_pPolyGroups, 0);
			pRef->m_iVert = g_nTLVertPool14;
			pRef->m_nVerts = nVerts;
			if (pVerts != pBase)
				pRef->m_bTransform = TRUE;
			else
				pRef->m_bTransform = FALSE;
			pRef->m_ClipFlags = g_ClipFlags;

			if (g_nTLVertPool14 + nVerts > g_nTLVertPool)
			{
				if (!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + TLPOOL_GROWBY))
					return;
			}

			d3d_CopyDWords(&g_TLVertPool[g_nTLVertPool14], pVerts, nVerts * (sizeof(ClipVert) / 4));
			g_nTLVertPool14 += nVerts;
			g_nWorldPoliesDrawn += 1;
		}
	}
	else
	{
		// Not clipped: the vertices go into the TL vertex pool, and the
		// texture pass uses them again.
		if (g_nTLVertPool14 + nVerts > g_nTLVertPool)
		{
			if (!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + TLPOOL_GROWBY))
				return;
		}

		pVerts = &g_TLVertPool[g_nTLVertPool14];
		d3d_SetupClipVertsLM(pVerts, pPolyVerts, nVerts);

		if (pPoly->m_pLightmapData)
		{
			if (d3d_UpdateLightmap((LMWorldPoly*)pPoly))
			{
				d3d_SetTLVertsLMUV(pPoly, pVerts, pPolyVerts, nVerts, 0);
			}
			else if (!d3d_SetPolyLMTexture(pPoly))
			{
				d3d_DeferPoly(pPoly);
				return;
			}
		}
		else if (!d3d_SetPolyLMTexture(pPoly))
		{
			d3d_DeferPoly(pPoly);
			return;
		}

		d3d_XFormClipTL(&pVerts, &nVerts);

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
			D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);

		pRef = d3d_QueueTexturePassInline(pPoly, &g_pPolyGroups, 0);
		pRef->m_iVert = g_nTLVertPool14;
		pRef->m_nVerts = nVerts;
		pRef->m_bTransform = FALSE;
		pRef->m_ClipFlags = g_ClipFlags;

		g_nWorldPoliesDrawn++;
		g_nTLVertPool14 += nVerts;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_QueueTexturePass   [0x1000c650]
//
//	PURPOSE:	Puts a polygon on the group iGroup of its texture, for the
//				texture pass. A new group goes on the list *ppGroups.
//
//	Shogo has this as an inline function with one group for each
//	texture and one group list. Blood II gives the list and the group
//	index, and does not set m_iVert.
// ----------------------------------------------------------------------- //

DeferredPoly* d3d_QueueTexturePass(WorldPoly *pPoly, PolyGroup **ppGroups, DWORD iGroup)
{
	SharedTexture *pTexture;
	PolyGroup *pGroup;
	DeferredPoly *pRef;

	pTexture = pPoly->m_pSurface->m_pTexture;
	pGroup = pTexture->m_pGroups[iGroup];
	if (pGroup)
	{
		// Empty. With "if (!pGroup)", icl puts the allocation after the
		// return and keeps pTexture in the frame. The empty branch gives
		// the retail block order (perhaps the original had debug code
		// here).
	}
	else
	{
		pGroup = (PolyGroup*)sb_Allocate(&g_PolyGroupBank);
		pGroup->m_pTexture = pTexture;
		pTexture->m_pGroups[iGroup] = pGroup;
		pGroup->m_pPolies = NULL;
		pGroup->m_pNext = *ppGroups;
		*ppGroups = pGroup;
	}

	pRef = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
	pRef->m_pNext = pGroup->m_pPolies;
	pGroup->m_pPolies = pRef;
	pRef->m_pPoly = pPoly;
	return(pRef);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetPolyLMTexture   [0x1000c6c0]
//
//	PURPOSE:	Sets the lightmap texture of a polygon on the lightmap
//				texture stage. FALSE: the polygon has no lightmap texture.
//
//	Shogo has this as an inline function that also defers the polygon
//	(d3d_DeferPoly) when it has no lightmap texture. Blood II does not.
// ----------------------------------------------------------------------- //

BOOL d3d_SetPolyLMTexture(WorldPoly *pPoly)
{
	LMTexture *pTexture;

	STACK_ENTRY_ONLY(pPoly);
	pTexture = pPoly->m_pLMTexture;
	if (!pTexture)
		return(FALSE);

	if (pTexture == (LMTexture*)g_pCurTexture[g_b1PassLightmaps])
		return(TRUE);

	if (pTexture->m_FrameCode != g_CurFrameCode)
	{
		g_pStruct->m_nPolysDrawn += pTexture->m_MemoryUse;
		pTexture->m_FrameCode = g_CurFrameCode;
	}

	g_pD3DDevice->SetTexture(g_b1PassLightmaps, pTexture->m_pD3DTexture);
	g_pCurTexture[g_b1PassLightmaps] = (RTexture*)pTexture;
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupClipVertsLM   [0x1000c740] (name not known)
//
//	PURPOSE:	Makes the clip vertices of the lightmap pass from the
//				vertices of a polygon, with the lightmap coordinates of
//				the vertices.
// ----------------------------------------------------------------------- //

static void d3d_SetupClipVertsLM(ClipVert *pOut, SPolyVertex *pVert, int nVerts)
{
	for (; nVerts > 0; nVerts--)
	{
		pOut->m_vPos.x = pVert->m_pVec[0];
		pOut->m_vPos.y = pVert->m_pVec[1];
		pOut->m_vPos.z = pVert->m_pVec[2];
		pOut->m_Diffuse = g_LMColor;
		d3d_SetClipVertUV(pOut, pVert->m_LMU, pVert->m_LMV);
		pOut++;
		pVert++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupClipVertsLMUV   [0x1000c780] (name not known)
//
//	PURPOSE:	Makes the clip vertices of the lightmap pass from the
//				vertices of a polygon. It calculates the lightmap
//				coordinates from the lightmap vectors of the surface.
// ----------------------------------------------------------------------- //

static void d3d_SetupClipVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts)
{
	for (; nVerts > 0; nVerts--)
	{
		pOut->m_vPos.x = pVert->m_pVec[0];
		pOut->m_vPos.y = pVert->m_pVec[1];
		pOut->m_vPos.z = pVert->m_pVec[2];
		pOut->m_Diffuse = g_LMColor;
		d3d_SetLMCoords(pPoly, pVert, pOut);
		pOut++;
		pVert++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_XFormClipView   [0x1000c840]
//
//	PURPOSE:	Transforms a polygon to the screen with the view pParams.
//				With clip planes, it transforms it to the view, clips it
//				and projects it. FALSE: the polygon is clipped away.
//
//	The same source as ../shogosrc (Shogo d3d.ren 0x1002b9f0).
// ----------------------------------------------------------------------- //

BOOL d3d_XFormClipView(ClipVert **ppVerts, int *pnVerts, ViewParams *pParams, DWORD unused)
{
	ClipVert *pVert;
	int i;

	STACK_ENTRY_ONLY(ppVerts);
	if (!g_ClipFlags)
	{
		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			pVert->m_fRHW = TL_MatVMul_InPlace_H(&pParams->m_mFullTransform, &pVert->m_vPos);
			pVert++;
		}
	}
	else
	{
		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			TL_MatVMul_InPlace(&pParams->m_mWorldToCamera, &pVert->m_vPos);
			pVert++;
		}

		if (!d3d_ClipPoly(g_ClipFlags, ppVerts, pnVerts))
			return(FALSE);

		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			d3d_ProjectView(pParams, pVert);
			pVert++;
		}
	}

	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetClipVertsLMUV   [0x1000ca40] (name not known)
//
//	PURPOSE:	Calculates the lightmap coordinates of clip vertices from
//				the lightmap vectors of the surface.
// ----------------------------------------------------------------------- //

static void d3d_SetClipVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts, DWORD iStage)
{
	for (; nVerts > 0; nVerts--)
	{
		d3d_SetLMCoords(pPoly, pVert, pOut);
		pOut++;
		pVert++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetTLVertsLMUV   [0x1000cae0] (name not known)
//
//	PURPOSE:	Calculates the lightmap coordinates of the vertices in
//				the TL vertex pool from the lightmap vectors of the
//				surface. The code is the same as d3d_SetClipVertsLMUV.
// ----------------------------------------------------------------------- //

static void d3d_SetTLVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts, DWORD iStage)
{
	for (; nVerts > 0; nVerts--)
	{
		d3d_SetLMCoords(pPoly, pVert, pOut);
		pOut++;
		pVert++;
	}
}
