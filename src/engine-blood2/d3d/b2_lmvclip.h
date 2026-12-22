// b2_lmvclip.h -- the inline functions of the 0x24-byte lightmapped
// vertices (LMVert): the texture bind, the clippers and
// d3d_XFormClipLM (Blood II, D3D.REN).
//
// drawlightmaps_new.cpp (d3d_DrawLMPoly) and drawpanlmpoly_new.cpp
// (d3d_DrawPanLMPoly) expand them. In retail the two functions are
// probably in one file (see drawpanlmpoly_new.cpp). Include
// b2_drawlightmaps.h first.
//
// The call of d3d_TransformToView in d3d_XFormClipLM uses
// LMCLIP_TRANSFORM_TO_VIEW of b2_lmclip.h (see there).

#ifndef __B2_LMVCLIP_H__
#define __B2_LMVCLIP_H__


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
//
// The search: retail tests the list in a temporary register and goes
// directly to the "else if" when the list is empty. When the search
// fails, it puts NULL in a register and then copies the result to pData.
// Only the "?:" with the local pList gives this code (also
// "pData = NULL; if (pList) pData = ..."). With "pData = m_pRenderData;
// if (pData) pData = d3d_FindTextureData(pData, ...)", icl puts the list
// in pData before the search (3 instructions differ).
inline BOOL d3d_BindTexture(SharedTexture *pTexture, DWORD stage)
{
	TextureData *pData, *pNew, *pList;
	float *pScale;
	float fUScale, fVScale;

	pList = pTexture->m_pRenderData;
	pData = pList ? d3d_FindTextureData(pList, stage) : NULL;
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
//
// RETAIL BUG (common_draw.h): inside[] has 50 entries, and no clipper
// tests the vertex count. CLIP_INSIDE is 50 in the legacy build; the
// modern build (M-B10) gives room for a polygon of CLIP_MAXVERTS
// vertices, and its callers skip a larger polygon.
inline int ClipLMNear(void *pUnused, LMVert **ppVerts, int *pnVerts, LMVert **ppOut)
{
	unsigned long inside[CLIP_INSIDE];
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
	unsigned long inside[CLIP_INSIDE];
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
	unsigned long inside[CLIP_INSIDE];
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
	unsigned long inside[CLIP_INSIDE];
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
	unsigned long inside[CLIP_INSIDE];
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
	unsigned long inside[CLIP_INSIDE];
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
			LMCLIP_TRANSFORM_TO_VIEW((TLVec*)&pVert->x, &g_ViewParams);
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

#endif
