// lmsurfaces.cpp -- the lightmap pass of the two-pass lightmapped world
// (Blood II, D3D.REN). Blood II's form of ../../engine/d3d/lmsurfaces.cpp:
// the D3D.REN build compiles this file in place of shogosrc's.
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
#ifdef LITHTECH_MODERN
		if (!pGroup)		// M-B66
			return(NULL);
#endif
		pGroup->m_pTexture = pTexture;
		pTexture->m_pGroups[iGroup] = pGroup;
		pGroup->m_pPolies = NULL;
		pGroup->m_pNext = *ppGroups;
		*ppGroups = pGroup;
	}

	pRef = (DeferredPoly*)sb_AllocateInline(&g_DeferredPolyBank);
#ifdef LITHTECH_MODERN
	if (!pRef)			// M-B66
		return(NULL);
#endif
	pRef->m_pNext = pGroup->m_pPolies;
	pGroup->m_pPolies = pRef;
	pRef->m_pPoly = pPoly;
	return(pRef);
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
#ifdef LITHTECH_MODERN
		// RETAIL BUG (common_draw.h, M-B10): no test of the vertex count
		// against verts[] and the clippers' inside[].
		if (nVerts > CLIP_MAXVERTS)
			return;
#endif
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
#ifdef LITHTECH_MODERN
			if (!pRef)			// M-B66
				return;
#endif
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
#ifdef LITHTECH_MODERN
		if (!pRef)			// M-B66
			return;
#endif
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
#ifdef LITHTECH_MODERN
		if (!pGroup)		// M-B66
			return(NULL);
#endif
		pGroup->m_pTexture = pTexture;
		pTexture->m_pGroups[iGroup] = pGroup;
		pGroup->m_pPolies = NULL;
		pGroup->m_pNext = *ppGroups;
		*ppGroups = pGroup;
	}

	pRef = (DeferredPoly*)sb_Allocate(&g_DeferredPolyBank);
#ifdef LITHTECH_MODERN
	if (!pRef)			// M-B66
		return(NULL);
#endif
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
	// A direct call of LMClipPoly (0x10009290), not expanded here.
	BOOL (*const pClipPoly)(DWORD, ClipVert**, int*) = LMClipPoly;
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

		if (!pClipPoly(g_ClipFlags, ppVerts, pnVerts))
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
