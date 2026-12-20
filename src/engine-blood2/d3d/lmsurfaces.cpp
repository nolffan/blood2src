// lmsurfaces.cpp -- the lightmap pass of the two-pass lightmapped world
// (Blood II, D3D.REN). Staging file: the Blood II-only code.
//
// D3D.REN 0x1000c650 .. 0x1000e2b0 (6 of 7 functions written, all 6
// identical at the retail address):
//   0x1000c650   112  d3d_QueueTexturePass
//   0x1000c6c0   128  d3d_SetPolyLMTexture
//   0x1000c740    63  d3d_SetupClipVertsLM (name not known)
//   0x1000c780   192  d3d_SetupClipVertsLMUV (name not known)
//   0x1000c840   512  d3d_XFormClipView
//   0x1000ca40   160  d3d_SetClipVertsLMUV (name not known)
//   0x1000cae0  6096  d3d_QueueLightmapPoly (not written yet)
//
// Evidence for the file: in Shogo, d3d_SetPolyLMTexture,
// d3d_QueueTexturePass and d3d_SetLMCoords are inline functions of
// lmsurfaces.cpp, and d3d_XFormClipView is its first function. icl 3.0
// did not expand these inline functions in Blood II. 0x1000c840 is
// identical to the d3d_XFormClipView of ../shogosrc. Only 0x1000cae0
// (probably the changed d3d_QueueLightmapPoly) calls 0x1000c650,
// 0x1000c740, 0x1000c780, 0x1000c840 and 0x1000ca40. 0x1000c740,
// 0x1000c780 and 0x1000ca40 have only a register entry (icl /Qip: eax,
// edx, ecx), thus they are static functions of the same file as their
// caller. 0x1000c6c0 has a stack entry: 0x10039904 (another file) calls
// it too.
//
// The names of the static functions change the code: with some names
// (for example d3d_InitClipVertsLM), icl 3.0 gives 0x1000c740 and
// 0x1000c780 a stack entry, not the register entry. The names here give
// the retail code. They are not the original names.
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip.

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


// Functions...

static void d3d_SetupClipVertsLM(ClipVert *pOut, SPolyVertex *pVert, int nVerts);
static void d3d_SetupClipVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts);
static void d3d_SetClipVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts);


#ifdef B2_D3D_STAGING
// The scoring stand-in for d3d_QueueLightmapPoly (0x1000cae0), which is
// not written yet. Without a caller in this file, icl does not emit the
// static functions. The caller must come before the static functions:
// then icl gives them only the register entry, as the retail code has.
void b2_StagingCallLMSurfaces(WorldPoly *pPoly, ClipVert *pOut, int nVerts)
{
	d3d_SetupClipVertsLM(pOut, pPoly->m_Vertices, nVerts);
	d3d_SetupClipVertsLMUV(pPoly, pOut, pPoly->m_Vertices, nVerts);
	d3d_SetClipVertsLMUV(pPoly, pOut, pPoly->m_Vertices, nVerts);
	d3d_SetupClipVertsLM(pOut, pPoly->m_Vertices, nVerts);
	d3d_SetupClipVertsLMUV(pPoly, pOut, pPoly->m_Vertices, nVerts);
	d3d_SetClipVertsLMUV(pPoly, pOut, pPoly->m_Vertices, nVerts);
}
#endif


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

static void d3d_SetClipVertsLMUV(WorldPoly *pPoly, ClipVert *pOut, SPolyVertex *pVert, int nVerts)
{
	for (; nVerts > 0; nVerts--)
	{
		d3d_SetLMCoords(pPoly, pVert, pOut);
		pOut++;
		pVert++;
	}
}
