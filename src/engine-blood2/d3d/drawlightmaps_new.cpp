// drawlightmaps_new.cpp -- the Blood II-only code of the lightmapped
// world drawers (Blood II, D3D.REN). Staging file.
//
// D3D.REN 0x10037760 .. 0x1003da30 (6 of 7 functions written here, and
// d3d_LightLMPoly in lightlmpoly_new.cpp):
//   0x10037760    208  d3d_SetupLMVerts (name not known)
//   0x10037830    160  d3d_SetLMUVs (name not known)
//   0x100378d0    656  d3d_LightLMPoly (in lightlmpoly_new.cpp)
//   0x10037b60  13488  d3d_DrawLMPoly (near)
//   0x1003b010    144  d3d_TransformToView (name not known)
//   0x1003b0a0   4944  d3d_DrawLMOnlyPoly
//   0x1003c3f0   5696  (not written yet; d3d_DrawMultiPassPolies calls it)
//
// 0x10037b60 is one function of 13488 bytes. Before, the survey gave
// two rows: 0x10037b60 (7588) and 0x10039904 (5900, "no direct
// caller"). 0x10039904 is in the middle of an instruction of
// 0x10037b60: its second copy of the inline clippers.
//
// Evidence for the file: d3d_DrawMultiPassPolies (0x1003da30, Shogo's
// drawlightmaps.cpp) is the only caller of 0x10037b60, 0x1003b0a0 and
// 0x1003c3f0. It starts directly after 0x1003c3f0. 0x100378d0 is
// d3d_LightLMPoly, an inline function of Shogo's drawlightmaps.cpp. The
// file is thus probably Blood II's drawlightmaps.cpp. This staging file
// has another name, because the changed functions of drawlightmaps.cpp
// are in another package. Merge the two files at the import.
//
// 0x10037760 and 0x10037830 have only a register entry (icl /Qip: eax,
// edx, ecx, then the stack). Thus they are static functions of the same
// file as their caller (0x10037b60).
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip
// -mIPOPT_inline_max_total_stats=2500.
//
// The inline option: d3d_DrawLMPoly expands d3d_XFormClipLM two times
// (each with the six clippers), d3d_BindTexture and the loops. With the
// default total, icl does not expand the second d3d_XFormClipLM. With
// 4000, icl also expands d3d_SetLMUVs, and retail calls it. 2500 to 3500
// give the retail set. d3d_DrawLMOnlyPoly expands d3d_XFormClipTL with
// the six clippers, but it calls the array constructor of ClipVert. With
// 2650 or more, icl also expands the array constructor. 2450 to 2600
// give the retail set. Thus 2500 to 2600 give the retail set for the two
// functions.
//
// d3d_LightLMPoly needs -mGLOB_opt_for_size=1, and d3d_DrawLMPoly needs
// the /O1 value 100 (the ebp frame). Thus d3d_LightLMPoly is in a
// separate staging file (see lightlmpoly_new.cpp).

// STAGING: retail has no /Qip register entry for d3d_TransformToView.
// All the retail calls of extern functions in this file push the
// arguments (possibly an effect of profile feedback). A direct call
// makes icl give d3d_TransformToView a register entry, and
// STACK_ENTRY_ONLY changes its code. With this define, b2_lmclip.h
// calls it through a constant pointer (g_pfnTransformToView): a direct
// call of the stack entry, with no data.
#define B2_LMCLIP_PUSHED_TRANSFORM
#include "b2_drawlightmaps.h"


// Inlines...

// Sets the coordinates of the first texture of a vertex. Shogo's
// lmworld.cpp writes v1 first; Blood II writes u1 first.
inline void d3d_SetUV1(LMVert *pVert, float u, float v)
{
	pVert->u1 = u;
	pVert->v1 = v;
}


// Sets the scaled texture coordinates of the first texture of a vertex
// (the last loop of d3d_DrawLMPoly).
inline void d3d_ScaleUV1(LMVert *pVert, float v, float u)
{
	pVert->v1 = v;
	pVert->u1 = u;
}

// Finds the render data of a texture for a texture stage.
inline TextureData* d3d_FindTextureData(TextureData *pData, DWORD stage)
{
	while (pData)
	{
		if (pData->m_Stage == (BYTE)stage)
			return(pData);

		pData = pData->m_pNext;
	}

	return(NULL);
}

// Binds a texture to a texture stage (with d3d_FindTextureData). FALSE:
// the texture cannot be loaded.
inline BOOL d3d_BindTexture(SharedTexture *pTexture, DWORD stage)
{
	TextureData *pData, *pNew;
	float *pScale;
	float fUScale, fVScale;

	pData = pTexture->m_pRenderData;
	if (pData)
		pData = d3d_FindTextureData(pData, stage);

	if (pData)
	{
		if (pData == (TextureData*)g_pCurTexture[stage])
			return(TRUE);
	}
	else if (pData = pTexture->m_pRenderData)
	{
		pNew = (TextureData*)d3d_SetTexture(pTexture, stage, TRUE);
		if (!pNew)
			return(FALSE);

		pNew->m_pNext = pData->m_pNext;
		pData->m_pNext = pNew;
		pData = pNew;
	}
	else
	{
		pData = (TextureData*)d3d_SetTexture(pTexture, stage, FALSE);
		if (!pData)
			return(FALSE);
	}

	g_pCurTexture[pData->m_Stage] = (RTexture*)pData;
	if (pData->m_FrameCode != g_CurFrameCode)
	{
		dl_Remove(&pData->m_Link);
		dl_Insert(g_TextureList.m_pPrev, &pData->m_Link);
		g_pStruct->m_nTrisDrawn += pData->m_MemoryUse;
		pData->m_FrameCode = g_CurFrameCode;
	}

	g_pD3DDevice->SetTexture(pData->m_Stage, pData->m_pD3DTexture);
	fUScale = pData->m_UScale;
	pScale = g_TextureScale[pData->m_Stage];
	fVScale = pData->m_VScale;
	pScale[0] = fUScale;
	pScale[1] = fVScale;
	++g_nTextureBinds;
	return(TRUE);
}


// The clippers of the 0x24-byte vertices (Shogo: lmclip.cpp). Blood II
// has them as inline functions.
inline int ClipLMNear(void *pUnused, LMVert **ppVerts, int *pnVerts, LMVert **ppOut)
{
	unsigned long inside[50];
	LMVert *pV, *pEnd, *pPrev, *pCur, *pOutStart;
	unsigned long *pFlag;
	long nInside, i, iPrev;
	float t;

	nInside = 0;
	++g_nClipTests;

	pV = *ppVerts;
	pEnd = pV + *pnVerts;
	pFlag = inside;
	for (; pV != pEnd; ++pV)
	{
		unsigned long bIn = (pV->z >= g_ViewParams.m_NearZ);

		*pFlag = bIn;
		nInside += bIn;
		pFlag++;
	}

	if (nInside == 0)
		return(FALSE);

	if (nInside != *pnVerts)
	{
		pOutStart = *ppOut;
		iPrev = *pnVerts - 1;
		pPrev = &(*ppVerts)[iPrev];
		for (i = 0; i < *pnVerts; i++)
		{
			pCur = &(*ppVerts)[i];

			if (inside[iPrev])
			{
				*(*ppOut)++ = *pPrev;
			}

			if (inside[iPrev] != inside[i])
			{
				LMVert *pDest;

				t = (g_ViewParams.m_NearZ - pPrev->z) / (pCur->z - pPrev->z);
				pDest = *ppOut;
				pDest->x = (pCur->x - pPrev->x) * t + pPrev->x;
				pDest->y = (pCur->y - pPrev->y) * t + pPrev->y;
				pDest->z = g_ViewParams.m_NearZ;

				pDest = *ppOut;
				pDest->u1 = (pCur->u1 - pPrev->u1) * t + pPrev->u1;
				pDest->v1 = (pCur->v1 - pPrev->v1) * t + pPrev->v1;
				pDest->u2 = (pCur->u2 - pPrev->u2) * t + pPrev->u2;
				pDest->v2 = (pCur->v2 - pPrev->v2) * t + pPrev->v2;
				pDest->r = (unsigned char)(pPrev->r + (pCur->r - pPrev->r) * t);
				pDest->g = (unsigned char)(pPrev->g + (pCur->g - pPrev->g) * t);
				pDest->b = (unsigned char)(pPrev->b + (pCur->b - pPrev->b) * t);
				pDest->a = (unsigned char)(pPrev->a + (pCur->a - pPrev->a) * t);
				++(*ppOut);
			}

			iPrev = i;
			pPrev = pCur;
		}

		*pnVerts = *ppOut - pOutStart;
		*ppVerts = pOutStart;
		*ppOut += *pnVerts;
	}

	return(TRUE);
}

inline int ClipLMLeft(void *pUnused, LMVert **ppVerts, int *pnVerts, LMVert **ppOut)
{
	unsigned long inside[50];
	LMVert *pV, *pEnd, *pPrev, *pCur, *pOutStart;
	unsigned long *pFlag;
	long nInside, i, iPrev;
	float t;

	nInside = 0;
	++g_nClipTests;

	pV = *ppVerts;
	pEnd = pV + *pnVerts;
	pFlag = inside;
	for (; pV != pEnd; ++pV)
	{
		unsigned long bIn = (-pV->z < pV->x);

		*pFlag = bIn;
		nInside += bIn;
		pFlag++;
	}

	if (nInside == 0)
		return(FALSE);

	if (nInside != *pnVerts)
	{
		pOutStart = *ppOut;
		iPrev = *pnVerts - 1;
		pPrev = &(*ppVerts)[iPrev];
		for (i = 0; i < *pnVerts; i++)
		{
			pCur = &(*ppVerts)[i];

			if (inside[iPrev])
			{
				*(*ppOut)++ = *pPrev;
			}

			if (inside[iPrev] != inside[i])
			{
				LMVert *pDest;

				t = -(pPrev->z + pPrev->x) / ((pCur->x - pPrev->x) + pCur->z - pPrev->z);
				pDest = *ppOut;
				pDest->y = (pCur->y - pPrev->y) * t + pPrev->y;
				pDest->z = (pCur->z - pPrev->z) * t + pPrev->z;
				pDest->x = -pDest->z;

				pDest = *ppOut;
				pDest->u1 = (pCur->u1 - pPrev->u1) * t + pPrev->u1;
				pDest->v1 = (pCur->v1 - pPrev->v1) * t + pPrev->v1;
				pDest->u2 = (pCur->u2 - pPrev->u2) * t + pPrev->u2;
				pDest->v2 = (pCur->v2 - pPrev->v2) * t + pPrev->v2;
				pDest->r = (unsigned char)(pPrev->r + (pCur->r - pPrev->r) * t);
				pDest->g = (unsigned char)(pPrev->g + (pCur->g - pPrev->g) * t);
				pDest->b = (unsigned char)(pPrev->b + (pCur->b - pPrev->b) * t);
				pDest->a = (unsigned char)(pPrev->a + (pCur->a - pPrev->a) * t);
				++(*ppOut);
			}

			iPrev = i;
			pPrev = pCur;
		}

		*pnVerts = *ppOut - pOutStart;
		*ppVerts = pOutStart;
		*ppOut += *pnVerts;
	}

	return(TRUE);
}

inline int ClipLMTop(void *pUnused, LMVert **ppVerts, int *pnVerts, LMVert **ppOut)
{
	unsigned long inside[50];
	LMVert *pV, *pEnd, *pPrev, *pCur, *pOutStart;
	unsigned long *pFlag;
	long nInside, i, iPrev;
	float t;

	nInside = 0;
	++g_nClipTests;

	pV = *ppVerts;
	pEnd = pV + *pnVerts;
	pFlag = inside;
	for (; pV != pEnd; ++pV)
	{
		unsigned long bIn = (pV->y < pV->z);

		*pFlag = bIn;
		nInside += bIn;
		pFlag++;
	}

	if (nInside == 0)
		return(FALSE);

	if (nInside != *pnVerts)
	{
		pOutStart = *ppOut;
		iPrev = *pnVerts - 1;
		pPrev = &(*ppVerts)[iPrev];
		for (i = 0; i < *pnVerts; i++)
		{
			pCur = &(*ppVerts)[i];

			if (inside[iPrev])
			{
				*(*ppOut)++ = *pPrev;
			}

			if (inside[iPrev] != inside[i])
			{
				LMVert *pDest;

				t = -(pPrev->y - pPrev->z) / ((pCur->y - pPrev->y) - pCur->z + pPrev->z);
				pDest = *ppOut;
				pDest->x = (pCur->x - pPrev->x) * t + pPrev->x;
				pDest->z = (pCur->z - pPrev->z) * t + pPrev->z;
				pDest->y = pDest->z;

				pDest = *ppOut;
				pDest->u1 = (pCur->u1 - pPrev->u1) * t + pPrev->u1;
				pDest->v1 = (pCur->v1 - pPrev->v1) * t + pPrev->v1;
				pDest->u2 = (pCur->u2 - pPrev->u2) * t + pPrev->u2;
				pDest->v2 = (pCur->v2 - pPrev->v2) * t + pPrev->v2;
				pDest->r = (unsigned char)(pPrev->r + (pCur->r - pPrev->r) * t);
				pDest->g = (unsigned char)(pPrev->g + (pCur->g - pPrev->g) * t);
				pDest->b = (unsigned char)(pPrev->b + (pCur->b - pPrev->b) * t);
				pDest->a = (unsigned char)(pPrev->a + (pCur->a - pPrev->a) * t);
				++(*ppOut);
			}

			iPrev = i;
			pPrev = pCur;
		}

		*pnVerts = *ppOut - pOutStart;
		*ppVerts = pOutStart;
		*ppOut += *pnVerts;
	}

	return(TRUE);
}

inline int ClipLMRight(void *pUnused, LMVert **ppVerts, int *pnVerts, LMVert **ppOut)
{
	unsigned long inside[50];
	LMVert *pV, *pEnd, *pPrev, *pCur, *pOutStart;
	unsigned long *pFlag;
	long nInside, i, iPrev;
	float t;

	nInside = 0;
	++g_nClipTests;

	pV = *ppVerts;
	pEnd = pV + *pnVerts;
	pFlag = inside;
	for (; pV != pEnd; ++pV)
	{
		unsigned long bIn = (pV->x < pV->z);

		*pFlag = bIn;
		nInside += bIn;
		pFlag++;
	}

	if (nInside == 0)
		return(FALSE);

	if (nInside != *pnVerts)
	{
		pOutStart = *ppOut;
		iPrev = *pnVerts - 1;
		pPrev = &(*ppVerts)[iPrev];
		for (i = 0; i < *pnVerts; i++)
		{
			pCur = &(*ppVerts)[i];

			if (inside[iPrev])
			{
				*(*ppOut)++ = *pPrev;
			}

			if (inside[iPrev] != inside[i])
			{
				LMVert *pDest;

				t = -(pPrev->x - pPrev->z) / ((pCur->x - pPrev->x) - pCur->z + pPrev->z);
				pDest = *ppOut;
				pDest->y = (pCur->y - pPrev->y) * t + pPrev->y;
				pDest->z = (pCur->z - pPrev->z) * t + pPrev->z;
				pDest->x = pDest->z;

				pDest = *ppOut;
				pDest->u1 = (pCur->u1 - pPrev->u1) * t + pPrev->u1;
				pDest->v1 = (pCur->v1 - pPrev->v1) * t + pPrev->v1;
				pDest->u2 = (pCur->u2 - pPrev->u2) * t + pPrev->u2;
				pDest->v2 = (pCur->v2 - pPrev->v2) * t + pPrev->v2;
				pDest->r = (unsigned char)(pPrev->r + (pCur->r - pPrev->r) * t);
				pDest->g = (unsigned char)(pPrev->g + (pCur->g - pPrev->g) * t);
				pDest->b = (unsigned char)(pPrev->b + (pCur->b - pPrev->b) * t);
				pDest->a = (unsigned char)(pPrev->a + (pCur->a - pPrev->a) * t);
				++(*ppOut);
			}

			iPrev = i;
			pPrev = pCur;
		}

		*pnVerts = *ppOut - pOutStart;
		*ppVerts = pOutStart;
		*ppOut += *pnVerts;
	}

	return(TRUE);
}

inline int ClipLMBottom(void *pUnused, LMVert **ppVerts, int *pnVerts, LMVert **ppOut)
{
	unsigned long inside[50];
	LMVert *pV, *pEnd, *pPrev, *pCur, *pOutStart;
	unsigned long *pFlag;
	long nInside, i, iPrev;
	float t;

	nInside = 0;
	++g_nClipTests;

	pV = *ppVerts;
	pEnd = pV + *pnVerts;
	pFlag = inside;
	for (; pV != pEnd; ++pV)
	{
		unsigned long bIn = (-pV->z < pV->y);

		*pFlag = bIn;
		nInside += bIn;
		pFlag++;
	}

	if (nInside == 0)
		return(FALSE);

	if (nInside != *pnVerts)
	{
		pOutStart = *ppOut;
		iPrev = *pnVerts - 1;
		pPrev = &(*ppVerts)[iPrev];
		for (i = 0; i < *pnVerts; i++)
		{
			pCur = &(*ppVerts)[i];

			if (inside[iPrev])
			{
				*(*ppOut)++ = *pPrev;
			}

			if (inside[iPrev] != inside[i])
			{
				LMVert *pDest;

				t = -(pPrev->z + pPrev->y) / ((pCur->y - pPrev->y) + pCur->z - pPrev->z);
				pDest = *ppOut;
				pDest->x = (pCur->x - pPrev->x) * t + pPrev->x;
				pDest->z = (pCur->z - pPrev->z) * t + pPrev->z;
				pDest->y = -pDest->z;

				pDest = *ppOut;
				pDest->u1 = (pCur->u1 - pPrev->u1) * t + pPrev->u1;
				pDest->v1 = (pCur->v1 - pPrev->v1) * t + pPrev->v1;
				pDest->u2 = (pCur->u2 - pPrev->u2) * t + pPrev->u2;
				pDest->v2 = (pCur->v2 - pPrev->v2) * t + pPrev->v2;
				pDest->r = (unsigned char)(pPrev->r + (pCur->r - pPrev->r) * t);
				pDest->g = (unsigned char)(pPrev->g + (pCur->g - pPrev->g) * t);
				pDest->b = (unsigned char)(pPrev->b + (pCur->b - pPrev->b) * t);
				pDest->a = (unsigned char)(pPrev->a + (pCur->a - pPrev->a) * t);
				++(*ppOut);
			}

			iPrev = i;
			pPrev = pCur;
		}

		*pnVerts = *ppOut - pOutStart;
		*ppVerts = pOutStart;
		*ppOut += *pnVerts;
	}

	return(TRUE);
}

inline int ClipLMFar(void *pUnused, LMVert **ppVerts, int *pnVerts, LMVert **ppOut)
{
	unsigned long inside[50];
	LMVert *pV, *pEnd, *pPrev, *pCur, *pOutStart;
	unsigned long *pFlag;
	long nInside, i, iPrev;
	float t;

	nInside = 0;
	++g_nClipTests;

	pV = *ppVerts;
	pEnd = pV + *pnVerts;
	pFlag = inside;
	for (; pV != pEnd; ++pV)
	{
		unsigned long bIn = (pV->z <= g_ViewParams.m_FarZ);

		*pFlag = bIn;
		nInside += bIn;
		pFlag++;
	}

	if (nInside == 0)
		return(FALSE);

	if (nInside != *pnVerts)
	{
		pOutStart = *ppOut;
		iPrev = *pnVerts - 1;
		pPrev = &(*ppVerts)[iPrev];
		for (i = 0; i < *pnVerts; i++)
		{
			pCur = &(*ppVerts)[i];

			if (inside[iPrev])
			{
				*(*ppOut)++ = *pPrev;
			}

			if (inside[iPrev] != inside[i])
			{
				LMVert *pDest;

				t = (g_ViewParams.m_FarZ - pPrev->z) / (pCur->z - pPrev->z);
				pDest = *ppOut;
				pDest->x = (pCur->x - pPrev->x) * t + pPrev->x;
				pDest->y = (pCur->y - pPrev->y) * t + pPrev->y;
				pDest->z = g_ViewParams.m_FarZ;

				pDest = *ppOut;
				pDest->u1 = (pCur->u1 - pPrev->u1) * t + pPrev->u1;
				pDest->v1 = (pCur->v1 - pPrev->v1) * t + pPrev->v1;
				pDest->u2 = (pCur->u2 - pPrev->u2) * t + pPrev->u2;
				pDest->v2 = (pCur->v2 - pPrev->v2) * t + pPrev->v2;
				pDest->r = (unsigned char)(pPrev->r + (pCur->r - pPrev->r) * t);
				pDest->g = (unsigned char)(pPrev->g + (pCur->g - pPrev->g) * t);
				pDest->b = (unsigned char)(pPrev->b + (pCur->b - pPrev->b) * t);
				pDest->a = (unsigned char)(pPrev->a + (pCur->a - pPrev->a) * t);
				++(*ppOut);
			}

			iPrev = i;
			pPrev = pCur;
		}

		*pnVerts = *ppOut - pOutStart;
		*ppVerts = pOutStart;
		*ppOut += *pnVerts;
	}

	return(TRUE);
}

// Clips a polygon to the planes in flags, into g_pLMClipBuffer. FALSE:
// nothing is left.
inline BOOL d3d_ClipLM(DWORD flags, LMVert **ppVerts, int *pnVerts)
{
	int nVerts;
	LMVert *pVerts, *pOut;

	pOut = g_pLMClipBuffer;
	pVerts = *ppVerts;
	nVerts = *pnVerts;
	if (flags & 1)
	{
		DWORD unused;
		if (!ClipLMNear(&unused, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (flags & 4)
	{
		DWORD unused;
		if (!ClipLMLeft(&unused, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (flags & 8)
	{
		DWORD unused;
		if (!ClipLMTop(&unused, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (flags & 0x10)
	{
		DWORD unused;
		if (!ClipLMRight(&unused, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (flags & 0x20)
	{
		DWORD unused;
		if (!ClipLMBottom(&unused, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}
	if (flags & 2)
	{
		DWORD unused;
		if (!ClipLMFar(&unused, &pVerts, &nVerts, &pOut))
			return(FALSE);
	}

	*ppVerts = pVerts;
	*pnVerts = nVerts;
	return(TRUE);
}

// Transforms a polygon to the screen with g_ViewParams. FALSE: the
// polygon is clipped away.
inline BOOL d3d_XFormClipLM(LMVert **ppVerts, int *pnVerts)
{
	LMVert *pVert;
	int i;

	if (!g_ClipFlags)
	{
		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			pVert->rhw = TL_MatVMul_InPlace_H(&g_ViewParams.m_mFullTransform, (TLVec*)&pVert->x);
			pVert++;
		}
	}
	else
	{
		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			g_pfnTransformToView((TLVec*)&pVert->x, &g_ViewParams);
			pVert++;
		}

		if (!d3d_ClipLM(g_ClipFlags, ppVerts, pnVerts))
			return(FALSE);

		pVert = *ppVerts;
		for (i=*pnVerts; i; i--)
		{
			float rhw;

			rhw = 1.0f / pVert->z;
			pVert->rhw = rhw;
			pVert->x = (pVert->x*g_ViewParams.m_fProjScaleX + pVert->z*g_ViewParams.m_fProjCenterX) * rhw;
			pVert->y = (pVert->y*g_ViewParams.m_fProjScaleY + pVert->z*g_ViewParams.m_fProjCenterY) * rhw;
			pVert->z = (pVert->z*g_ViewParams.m_fProjScaleZ + g_ViewParams.m_fProjOffsetZ) * rhw;
			pVert++;
		}
	}

	return(TRUE);
}


// Functions...

static void d3d_SetupLMVerts(LMWorldPoly *pPoly, LMVert *pOut, LMPolyVert *pVert, int nVerts);
static void d3d_SetLMUVs(LMWorldPoly *pPoly, LMVert *pOut, LMPolyVert *pVert, int nVerts);


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetupLMVerts   [0x10037760] (name not known)
//
//	PURPOSE:	Makes the lightmapped vertices of a polygon. It calculates
//				the lightmap coordinates from the lightmap vectors of the
//				surface (Shogo: the clip path of d3d_DrawLMPoly).
// ----------------------------------------------------------------------- //

static void d3d_SetupLMVerts(LMWorldPoly *pPoly, LMVert *pOut, LMPolyVert *pVert, int nVerts)
{
	for (; nVerts > 0; nVerts--)
	{
		DVector d;

		pOut->x = pVert->m_pVec[0];
		pOut->y = pVert->m_pVec[1];
		pOut->z = pVert->m_pVec[2];
		pOut->color = g_LMColor;
		d3d_SetUV1(pOut, pVert->m_TexU, pVert->m_TexV);
		d.x = pVert->m_pVec[0] - pPoly->m_LMOrigin.x;
		d.y = pVert->m_pVec[1] - pPoly->m_LMOrigin.y;
		d.z = pVert->m_pVec[2] - pPoly->m_LMOrigin.z;
		pOut->u2 = ((d.x*pPoly->m_pSurface->m_LMP.x + d.y*pPoly->m_pSurface->m_LMP.y + d.z*pPoly->m_pSurface->m_LMP.z) * 0.05f + 0.5f) * g_TextureScale[1][0];
		pOut->v2 = ((d.x*pPoly->m_pSurface->m_LMQ.x + d.y*pPoly->m_pSurface->m_LMQ.y + d.z*pPoly->m_pSurface->m_LMQ.z) * 0.05f + 0.5f) * g_TextureScale[1][1];
		pOut++;
		pVert++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_SetLMUVs   [0x10037830] (name not known)
//
//	PURPOSE:	Calculates the lightmap coordinates of lightmapped
//				vertices from the lightmap vectors of the surface (Shogo:
//				the no-clip path of d3d_DrawLMPoly).
// ----------------------------------------------------------------------- //

static void d3d_SetLMUVs(LMWorldPoly *pPoly, LMVert *pOut, LMPolyVert *pVert, int nVerts)
{
	for (; nVerts > 0; nVerts--)
	{
		DVector d;

		d.x = pVert->m_pVec[0] - pPoly->m_LMOrigin.x;
		d.y = pVert->m_pVec[1] - pPoly->m_LMOrigin.y;
		d.z = pVert->m_pVec[2] - pPoly->m_LMOrigin.z;
		pOut->u2 = ((d.x*pPoly->m_pSurface->m_LMP.x + d.y*pPoly->m_pSurface->m_LMP.y + d.z*pPoly->m_pSurface->m_LMP.z) * 0.05f + 0.5f) * g_TextureScale[1][0];
		pOut->v2 = ((d.x*pPoly->m_pSurface->m_LMQ.x + d.y*pPoly->m_pSurface->m_LMQ.y + d.z*pPoly->m_pSurface->m_LMQ.z) * 0.05f + 0.5f) * g_TextureScale[1][1];
		pOut++;
		pVert++;
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLMPoly   [0x10037b60]
//
//	PURPOSE:	Draws a world polygon with its lightmap in one pass (two
//				texture stages). FALSE: the polygon is not drawn.
//				d3d_DrawMultiPassPolies calls it.
//
//	The changes from Shogo (lmworld.cpp 0x1002d460): the clippers are
//	inline functions, the clip path transforms with d3d_TransformToView,
//	the loops of the lightmap coordinates are static functions, and the
//	function defers the polygon when d3d_SetPolyLMTexture fails.
//
//	NEAR:		13488 bytes, the same as retail. In d3d_BindTexture, retail
//				puts the result of d3d_FindTextureData in edx and copies
//				it to ebx. Ours sets ebx to m_pRenderData before the
//				search (3 instructions differ). Also tried: a result
//				variable with "break", "pData = m_pRenderData ? Find :
//				NULL" (as if/else), and the search in the first "if".
//				The scale loop needs the local pScale: with
//				g_TextureScale in the expression, icl loads the scale
//				before v1 in either operand order (Shogo's NEAR).
// ----------------------------------------------------------------------- //

BOOL d3d_DrawLMPoly(LMWorldPoly *pPoly)
{
	LMVert verts[64];
	float *pScale;
	LMVert *pBase, *pOut;
	LMPolyVert *pVert;
	LMVert *pVerts;
	int nVerts;
	DWORD i;

	pBase = verts;
	pOut = pBase;
	pVert = pPoly->m_Vertices;
	for (i=pPoly->m_nVertices; i > 0; i--)
	{
		float *pVec = pVert->m_pVec;

		pOut->x = pVec[0];
		pOut->y = pVec[1];
		pOut->z = pVec[2];
		pOut->color = g_LMColor;
		d3d_SetUV1(pOut, pVert->m_TexU, pVert->m_TexV);
		pOut->u2 = pVert->m_LMU;
		pOut->v2 = pVert->m_LMV;
		pOut++;
		pVert++;
	}

	pVerts = pBase;
	nVerts = pPoly->m_nVertices;
	if (!d3d_XFormClipLM(&pVerts, &nVerts))
		return(FALSE);

	if (pPoly->m_pLights)
	{
		if (d3d_UpdateLightmap(pPoly))
		{
			if (pVerts == pBase)
			{
				d3d_SetLMUVs(pPoly, pVerts, pPoly->m_Vertices, nVerts);
			}
			else
			{
				// Clipped: make the vertices again with the lightmap
				// coordinates, and clip them again.
				pVerts = pBase;
				nVerts = pPoly->m_nVertices;
				d3d_SetupLMVerts(pPoly, verts, pPoly->m_Vertices, nVerts);
				if (!d3d_XFormClipLM(&pVerts, &nVerts))
					return(FALSE);
			}
		}
		else if (!d3d_SetPolyLMTexture((WorldPoly*)pPoly))
		{
			d3d_DeferPoly((WorldPoly*)pPoly);
			return(FALSE);
		}
	}
	else if (!d3d_SetPolyLMTexture((WorldPoly*)pPoly))
	{
		d3d_DeferPoly((WorldPoly*)pPoly);
		return(FALSE);
	}

	d3d_BindTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage);

	pScale = g_TextureScale[0];
	pOut = pVerts;
	i = nVerts;
	while (i--)
	{
		d3d_ScaleUV1(pOut, pOut->v1 * pScale[1], pScale[0] * pOut->u1);
		pOut++;
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX2,
		pVerts, nVerts, D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
	++g_nWorldPoliesDrawn;
	return(TRUE);
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_TransformToView   [0x1003b010] (name not known)
//
//	PURPOSE:	Transforms a point from the world to the camera space of
//				the view pParams (Shogo: the inline TL_MatVMul_InPlace with
//				m_mWorldToCamera). 12 calls in 9 functions.
// ----------------------------------------------------------------------- //

void d3d_TransformToView(TLVec *pVec, ViewParams *pParams)
{
	TLMatrix *pMat = &pParams->m_mWorldToCamera;
	TLVec temp;

	temp.x = pMat->m[0][0]*pVec->x + pMat->m[0][1]*pVec->y + pMat->m[0][2]*pVec->z + pMat->m[0][3];
	temp.y = pMat->m[1][0]*pVec->x + pMat->m[1][1]*pVec->y + pMat->m[1][2]*pVec->z + pMat->m[1][3];
	temp.z = pMat->m[2][0]*pVec->x + pMat->m[2][1]*pVec->y + pMat->m[2][2]*pVec->z + pMat->m[2][3];
	pVec->x = temp.x; pVec->y = temp.y; pVec->z = temp.z;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLMOnlyPoly   [0x1003b0a0]
//
//	PURPOSE:	Draws a world polygon with only its texture (the texture
//				is bound) and the color of the lightmaps. FALSE: the
//				polygon is clipped away. d3d_DrawMultiPassPolies calls it.
//
//	The changes from Shogo (lmclip.cpp 0x1002f3c0): the vertices are
//	ClipVert (with a constructor, thus the array constructor 0x100050e0),
//	and the inline d3d_XFormClipTL of b2_lmclip.h (the clippers of
//	d3d_QueueLightmapPoly) replaces the clippers of the 0x24-byte
//	vertices.
//
//	RETAIL BUG:	The vertices go to a 64-entry local array without a test
//				of the vertex count (as in Shogo). See docs/RETAIL_BUGS.md.
// ----------------------------------------------------------------------- //

BOOL d3d_DrawLMOnlyPoly(LMWorldPoly *pPoly)
{
	ClipVert verts[64], *pVerts, *pOut;
	LMPolyVert *pVert;
	DWORD i;
	int nVerts;
	float tu, tv;

	pVert = pPoly->m_Vertices;
	pOut = verts;
	for (i=pPoly->m_nVertices; i > 0; i--)
	{
		float *pVec = pVert->m_pVec;

		pOut->m_vPos.x = pVec[0];
		pOut->m_vPos.y = pVec[1];
		pOut->m_vPos.z = pVec[2];
		pOut->m_Diffuse = g_LMColor;
		tu = pVert->m_TexU * g_TextureScale[0][0];
		tv = g_TextureScale[0][1] * pVert->m_TexV;
		pOut->m_fU = tu;
		pOut->m_fV = tv;
		pVert++;
		pOut++;
	}

	pVerts = verts;
	nVerts = pPoly->m_nVertices;
	if (!d3d_XFormClipTL(&pVerts, &nVerts))
		return(FALSE);

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
		D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
	return(TRUE);
}
