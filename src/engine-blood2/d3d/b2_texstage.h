// b2_texstage.h -- the inline functions that put a texture on a texture
// stage (Blood II, D3D.REN).
//
// The files that use them: texstage.cpp, drawoverlays.cpp,
// drawmodelshadows.cpp, drawpolygrid.cpp and drawsprite.cpp of
// src/engine/d3d (#ifdef BLOOD2). icl expands them in some functions and
// calls them in others. D3D.REN keeps one copy of each:
//   0x10008f60   160  d3d_SetTextureDirect
//   0x1000ae40   176  d3d_SetTextureStage
//
// It has no includes: the file that includes it declares RTexture,
// SharedTexture and the globals first.

#ifndef __B2_TEXSTAGE_H__
#define __B2_TEXSTAGE_H__


// The copy of a texture for a texture stage, or NULL.
inline RTexture* d3d_FindStageTexture(RTexture *pTexture, DWORD iStage)
{
	while(pTexture)
	{
		if(pTexture->m_Stage == (BYTE)iStage)
			return pTexture;

		pTexture = pTexture->m_pNext;
	}

	return NULL;
}

// Puts a texture on its stage. The first use in a frame moves it to the
// end of the texture list (most recently used) and counts its memory.
inline void d3d_SetTextureDirect(RTexture *pTexture)
{
	float *pScale;
	float fInvWidth, fInvHeight;

	g_pCurTexture[pTexture->m_Stage] = pTexture;
	if(pTexture->m_FrameCode != g_CurFrameCode)
	{
		dl_Remove(&pTexture->m_Link);
		dl_Insert(g_TextureList.m_pPrev, &pTexture->m_Link);
		g_pStruct->m_nTrisDrawn += pTexture->m_MemoryUse;
		pTexture->m_FrameCode = g_CurFrameCode;
	}

	g_pD3DDevice->SetTexture(pTexture->m_Stage, pTexture->m_pD3DTexture);

	fInvWidth = pTexture->m_fInvWidth;
	pScale = g_TextureScale[pTexture->m_Stage];
	fInvHeight = pTexture->m_fInvHeight;
	pScale[0] = fInvWidth;
	pScale[1] = fInvHeight;
	g_nTextureBinds++;
}

// Binds a texture to a stage: its copy for that stage, made (and chained
// to the others) if there is none yet. FALSE: the texture cannot be
// loaded.
inline int d3d_SetTextureStage(SharedTexture *pTexture, DWORD iStage)
{
	RTexture *pRenderData, *pCur, *pNew;

	pRenderData = pTexture->m_pRenderData;
	if(pRenderData && (pCur = d3d_FindStageTexture(pRenderData, iStage)))
	{
		if(pCur == g_pCurTexture[iStage])
			return(TRUE);
	}
	else if(pRenderData = pTexture->m_pRenderData)
	{
		pNew = (RTexture*)d3d_SetTexture(pTexture, iStage, TRUE);
		if(!pNew)
			return(FALSE);

		pNew->m_pNext = pRenderData->m_pNext;
		pRenderData->m_pNext = pNew;
		pCur = pNew;
	}
	else
	{
		pCur = (RTexture*)d3d_SetTexture(pTexture, iStage, FALSE);
		if(!pCur)
			return(FALSE);
	}

	d3d_SetTextureDirect(pCur);
	return(TRUE);
}


#endif  // __B2_TEXSTAGE_H__
