// lmworld.cpp -- the texture pass of the two-pass lightmapped world
// (Blood II, D3D.REN). Blood II's form of ../../engine/d3d/lmworld.cpp:
// the D3D.REN build compiles this file in place of shogosrc's.
//
// D3D.REN 0x1000e2b0 .. 0x1000fb60 (3 functions):
//   0x1000e2b0    976  d3d_DrawLMTexGroups
//   0x1000e680   5312  d3d_DrawLMTexGroup
//   0x1000fb40     32  d3d_FlushLMTexGroups
//
// Evidence for the file: the survey matches 0x1000e2b0 to Shogo's
// lmworld.cpp d3d_DrawLMTexGroups (0x1002cb70), and 0x1000fb40 is
// lmworld.cpp's d3d_FlushLMTexGroups (identical). 0x1000e680 has only a
// register entry (icl /Qip: the group in eax), and only 0x1000e2b0
// calls it. Thus it is the static d3d_DrawLMTexGroup of the same file
// (Shogo 0x1002cf60).
//
// Shogo's d3d_DrawLMPoly (lmworld.cpp) is in Blood II's
// drawlightmaps_new.cpp: its call graph and its place in .text are
// there (see that file).
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip and
// -mIPOPT_inline_max_total_stats=2500. 2300 to 2600 give the retail
// d3d_DrawLMTexGroup. With 2650 or more, icl expands the array
// constructor ??_HClipVert (retail calls it). With 2000, icl does not
// expand all the clippers.

#include "b2_lmsurfaces.h"
#include "b2_drawlightmaps.h"
#include "b2_lmvclip.h"


// Defined in other files...

void	d3d_FreeDeferredPolies(DeferredPoly *pRef);			// 0x100190d0 (d3d_draw.cpp)


// Inlines...

// StdLith struct_bank.h.
inline void sb_Free(StructBank *pBank, void *pObj)
{
	StructLink *pLink = (StructLink*)pObj;

	pLink->m_pSLNext = pBank->m_FreeListHead;
	pBank->m_FreeListHead = pLink;
}

// Sets the texture coordinates of a clip vertex (Shogo's lmworld.cpp
// d3d_SetTLVertUV). In d3d_DrawLMTexGroup, pVerts is in the frame (its
// address goes to d3d_XFormClipTL). The inline function keeps the
// pointer in a register for the two stores, as in retail. icl writes v
// first, as retail does, only with this order of the stores (u, then
// v). With "v, then u", icl writes u first. The order of the two
// products and their operands does not change the code.
inline void d3d_SetTLVertUV(ClipVert *pVert, float tu, float tv)
{
	pVert->m_fU = tu;
	pVert->m_fV = tv;
}


// Globals...

LMVert			*g_pLMClipBuffer;		// 0x10054f10: the clip output of the lightmapped polygons


// Functions...

static void d3d_DrawLMTexGroup(PolyGroup *pGroup);


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLMTexGroups   [0x1000e2b0]
//
//	PURPOSE:	Draws the queued polygons of the texture pass, one
//				texture at a time. The translucent textures are drawn last.
//
//	The changes from Shogo (lmworld.cpp 0x1002cb70): a texture has a
//	table of groups (this pass uses group 0).
//
//	NEAR:		992 bytes, retail 976 (the same instruction count). The
//				code has the same shape (the inline d3d_BindTexture is the
//				pList form, as in b2_lmvclip.h), but the registers are
//				different. Retail keeps pNext in esi, pPass2 in
//				[ebp-0x10] and the texture data in edi. Ours keeps pNext
//				in the frame. Shogo's copy is also a near.
// Also tried: a for loop (976 bytes, 317 instructions), the
// g_CV_LightmapsOnly test after the bind block, the translucent test
// inverted, and the declarations in the other order.
// ----------------------------------------------------------------------- //

void d3d_DrawLMTexGroups()
{
	DWORD oldAlphaBlend;
	PolyGroup *pGroup, *pNext, *pPass2;

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, &oldAlphaBlend);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	if (g_CV_Saturate)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_DESTCOLOR);
	else
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ZERO);
	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_SRCCOLOR);

	pPass2 = NULL;
	pGroup = g_pPolyGroups;
	while (pGroup)
	{
		pNext = pGroup->m_pNext;

		if (g_CV_LightmapsOnly)
		{
			d3d_FreeDeferredPolies(pGroup->m_pPolies);
		}
		else if (pGroup->m_pPolies)
		{
			if (!d3d_BindTexture(pGroup->m_pPolies->m_pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
			{
				d3d_FreeDeferredPolies(pGroup->m_pPolies);
			}
			else if (((TextureData*)g_pCurTexture[g_CurTextureStage])->m_pSharedTexture->m_bTranslucent)
			{
				pGroup->m_pNext = pPass2;
				pPass2 = pGroup;
				pGroup = pNext;
				continue;
			}
			else
			{
				d3d_DrawLMTexGroup(pGroup);
			}
		}

		pGroup->m_pTexture->m_pGroups[0] = NULL;
		sb_Free(&g_PolyGroupBank, pGroup);
		pGroup = pNext;
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);

	for (pGroup = pPass2; pGroup; pGroup = pNext)
	{
		pNext = pGroup->m_pNext;

		if (!d3d_BindTexture(pGroup->m_pPolies->m_pPoly->m_pSurface->m_pTexture, g_CurTextureStage))
			d3d_FreeDeferredPolies(pGroup->m_pPolies);
		else
			d3d_DrawLMTexGroup(pGroup);

		pGroup->m_pTexture->m_pGroups[0] = NULL;
		sb_Free(&g_PolyGroupBank, pGroup);
	}

	g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, oldAlphaBlend);
	g_nTLVertPool14 = 0;
	g_pPolyGroups = NULL;
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawLMTexGroup   [0x1000e680]
//
//	PURPOSE:	Draws the polygons of one texture group and frees their
//				references.
//
//	The changes from Shogo (lmworld.cpp 0x1002cf60): the vertices are
//	ClipVert (with a constructor, thus the array constructor 0x100050e0),
//	d3d_GetPolyVertices (0x10008f20) gives the vertices, and the inline
//	d3d_XFormClipTL of b2_lmclip.h (the clippers of
//	d3d_QueueLightmapPoly) replaces the clippers of drawmodel_tri.cpp.
// ----------------------------------------------------------------------- //

static void d3d_DrawLMTexGroup(PolyGroup *pGroup)
{
	ClipVert verts[80];
	ClipVert *pBase, *pVerts, *pOut, *pWorld;
	DeferredPoly *pRef, *pNext;
	SPolyVertex *pVert;
	DWORD nVerts, i;
	float tu, tv;

	pBase = verts;
	for (pRef = pGroup->m_pPolies; pRef; pRef = pNext)
	{
		pNext = pRef->m_pNext;

		d3d_GetPolyVertices(pRef->m_pPoly, &pVert, &nVerts);

#ifdef LITHTECH_MODERN
		// RETAIL BUG (common_draw.h, M-B10): no test of the vertex count
		// against verts[] and the clippers' inside[].
		if (pRef->m_bTransform && nVerts > CLIP_MAXVERTS)
		{
			sb_Free(&g_DeferredPolyBank, pRef);
			continue;
		}
#endif

		if (pRef->m_bTransform)
		{
			pVerts = pBase;
			i = nVerts;
			while (i--)
			{
				pVerts->m_vPos.x = pVert->m_pVec[0];
				pVerts->m_vPos.y = pVert->m_pVec[1];
				pVerts->m_vPos.z = pVert->m_pVec[2];
				tv = g_TextureScale[0][1] * pVert->m_TexV;
				tu = pVert->m_TexU * g_TextureScale[0][0];
				d3d_SetTLVertUV(pVerts, tu, tv);
				pVerts->m_Diffuse = 0xFFFFFFFF;
				pVert++;
				pVerts++;
			}

			pVerts = pBase;
			g_ClipFlags = pRef->m_ClipFlags;
			if (d3d_XFormClipTL(&pVerts, (int*)&nVerts))
			{
				g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts,
					D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
			}
		}
		else
		{
			pWorld = &g_TLVertPool[pRef->m_iVert];
			pOut = pWorld;
			i = pRef->m_nVerts;
			while (i--)
			{
				tv = g_TextureScale[0][1] * pVert->m_TexV;
				tu = pVert->m_TexU * g_TextureScale[0][0];
				d3d_SetTLVertUV(pOut, tu, tv);
				pOut->m_Diffuse = 0xFFFFFFFF;
				pVert++;
				pOut++;
			}

			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pWorld,
				pRef->m_nVerts, D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
		}

		sb_Free(&g_DeferredPolyBank, pRef);
	}
}


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_FlushLMTexGroups   [0x1000fb40]
//
//	PURPOSE:	Draws the texture pass when polygons are queued. The same
//				source as ../shogosrc (Shogo d3d.ren 0x1002d440).
// ----------------------------------------------------------------------- //

void d3d_FlushLMTexGroups()
{
	if (g_pPolyGroups)
		d3d_DrawLMTexGroups();
}
