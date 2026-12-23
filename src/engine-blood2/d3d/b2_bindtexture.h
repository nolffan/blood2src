// b2_bindtexture.h -- the inline texture bind of the world drawers
// (Blood II, D3D.REN).
//
// The files that expand it: drawlightmaps_new.cpp and
// drawpanlmpoly_new.cpp (through b2_lmvclip.h), and shogosrc's
// drawgouraud.cpp and d3d_draw.cpp (#ifdef BLOOD2). SharedTexture must be
// a complete type before this header (b2_lmclip.h has one).

#ifndef __B2_BINDTEXTURE_H__
#define __B2_BINDTEXTURE_H__

#include "d3d_state.h"
#include "common_draw.h"


// Finds the render data of a texture for a texture stage.
inline RTexture* d3d_FindTextureData(RTexture *pData, DWORD stage)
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
	RTexture *pData, *pNew, *pList;
	float *pScale;
	float fUScale, fVScale;

	pList = (RTexture*)pTexture->m_pRenderData;
	pData = pList ? d3d_FindTextureData(pList, stage) : NULL;
	if (pData)
	{
		if (pData == g_pCurTexture[stage])
			return(TRUE);
	}
	else if (pData = (RTexture*)pTexture->m_pRenderData)
	{
		pNew = (RTexture*)d3d_SetTexture(pTexture, stage, TRUE);
		if (!pNew)
			return(FALSE);

		pNew->m_pNext = pData->m_pNext;
		pData->m_pNext = pNew;
		pData = pNew;
	}
	else
	{
		pData = (RTexture*)d3d_SetTexture(pTexture, stage, FALSE);
		if (!pData)
			return(FALSE);
	}

	g_pCurTexture[pData->m_Stage] = pData;
	if (pData->m_FrameCode != g_CurFrameCode)
	{
		dl_Remove(&pData->m_Link);
		dl_Insert(g_TextureList.m_pPrev, &pData->m_Link);
		g_pStruct->m_nTrisDrawn += pData->m_MemoryUse;
		pData->m_FrameCode = g_CurFrameCode;
	}

	g_pD3DDevice->SetTexture(pData->m_Stage, pData->m_pD3DTexture);
	fUScale = pData->m_fInvWidth;
	pScale = g_TextureScale[pData->m_Stage];
	fVScale = pData->m_fInvHeight;
	pScale[0] = fUScale;
	pScale[1] = fVScale;
	++g_nTextureBinds;
	return(TRUE);
}

#endif
