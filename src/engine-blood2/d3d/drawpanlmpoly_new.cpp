// drawpanlmpoly_new.cpp -- d3d_DrawPanLMPoly of the Blood II lightmapped
// world drawers (Blood II, D3D.REN). It replaces the d3d_DrawPanLMPoly
// of shogosrc's drawlightmaps.cpp (#ifndef BLOOD2 there).
//
// D3D.REN 0x1003c3f0 (1 function, identical at the retail address):
//   0x1003c3f0   5696  d3d_DrawPanLMPoly
//
// In retail, this function is probably in the same file as
// drawlightmaps_new.cpp: d3d_DrawMultiPassPolies (0x1003da30) is its
// only caller and starts directly after it. It is in a separate file
// only because of the inline option. With the option of
// drawlightmaps_new.cpp it is not identical, thus the files stay
// separate.
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip
// -mIPOPT_inline_max_total_stats=2000.
//
// The inline option: d3d_DrawPanLMPoly expands d3d_XFormClipLM with the
// six clippers and d3d_BindTexture, but it calls the array constructor
// of LMVert (0x100050e0). icl examines the array constructor last. It
// expands it when the statement count of the function and the
// constructor is not more than the total. With 2100 or more, icl
// expands it. With 1500 or less, icl does not expand all the clippers.
// 1700 to 2000 give the retail code. But d3d_DrawLMPoly needs 2500 to
// 3500 and d3d_DrawLMOnlyPoly needs 2450 to 2600. Thus one value cannot
// give the three functions. Possibly Blood II compiled D3D.REN with
// profile feedback (see docs/ENGINE.md). That is not proved.
//
// d3d_LightLMPoly (lightlmpoly_new.cpp) is in another file, thus
// its call pushes the arguments (as in retail).

#include "b2_drawlightmaps.h"
#include "b2_lmvclip.h"


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_DrawPanLMPoly   [0x1003c3f0]
//
//	PURPOSE:	Draws a world polygon with its texture on the current
//				stage and the global pan texture on the other stage. The
//				vertex colors come from the light tables and the dynamic
//				lights. d3d_DrawMultiPassPolies calls it.
//
//	The changes from Shogo (drawlightmaps.cpp 0x1002f7b0): a console
//	print of the pan values for each polygon (the only new string of
//	D3D.REN), d3d_LightLMPoly is a function with the vertex count as a
//	third argument, and the clippers of d3d_XFormClipLM are inline.
//	Shogo's version is near in d3d_BindTexture and the scale loop; here
//	the local pList of d3d_BindTexture (b2_lmvclip.h) and the scale loop
//	"for (i=nVerts; i; i--)" with the local pScale give the retail code.
//	The vertex loop writes v1 before u1 (d3d_ScaleUV1), and it adds the
//	pan offset to the position (the operand order of retail).
//
//	The console print (g_pStruct->ConsolePrint) runs for each polygon of
//	a pan texture surface. Possibly it is debug code that Monolith did
//	not remove.
//
//	RETAIL BUG:	The vertices go to a 64-entry local array without a test
//				of the vertex count (as in Shogo). See docs/RETAIL_BUGS.md.
// ----------------------------------------------------------------------- //

BOOL d3d_DrawPanLMPoly(LMWorldPoly *pPoly)
{
	LMVert verts[64], *pVerts, *pOut;
	LMPolyVert *pVert;
	float *pScale;
	DWORD i;
	int nVerts;

#ifdef LITHTECH_MODERN
	// RETAIL BUG (common_draw.h, M-B10): no test of the vertex count.
	if (pPoly->m_nVertices > CLIP_MAXVERTS)
		return(FALSE);
#endif

	pVert = pPoly->m_Vertices;
	pOut = verts;
	for (i=pPoly->m_nVertices; i > 0; i--)
	{
		float *pVec = pVert->m_pVec;

		pOut->x = pVec[0];
		pOut->y = pVec[1];
		pOut->z = pVec[2];
		pOut->r = g_LightTableR[pVert->m_ColorR];
		pOut->g = g_LightTableG[pVert->m_ColorG];
		pOut->b = g_LightTableB[pVert->m_ColorB];
		pOut->a = g_CurObjectAlpha;
		d3d_ScaleUV1(pOut, pVert->m_TexV, pVert->m_TexU);
		pOut->u2 = (pVec[0] + g_fPanOffsetX) * g_fPanScaleX;
		pOut->v2 = (pVec[2] + g_fPanOffsetZ) * g_fPanScaleZ;
		pVert++;
		pOut++;
	}

#ifdef BLOOD2SRC_MODERN
	// B-B13 (docs/MODERN.md): no console line for each polygon.
#else
	// RETAIL BUG: a console line for each polygon (docs/RETAIL_BUGS.md).
	g_pStruct->ConsolePrint("X: %.3f, Y: %.3f, SX: %.7f, SY: %.7f",
		g_fPanOffsetX, g_fPanOffsetZ, g_fPanScaleX, g_fPanScaleZ);
#endif

	pVerts = verts;
	nVerts = pPoly->m_nVertices;
	d3d_LightLMPoly(pPoly, pVerts, nVerts);
	if (!d3d_XFormClipLM(&pVerts, &nVerts))
		return(FALSE);

	d3d_BindTexture(pPoly->m_pSurface->m_pTexture, g_CurTextureStage);

	pScale = g_TextureScale[0];
	pOut = pVerts;
	for (i=nVerts; i; i--)
	{
		d3d_ScaleUV1(pOut, pOut->v1 * pScale[1], pScale[0] * pOut->u1);
		pOut++;
	}

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX2,
		pVerts, nVerts, D3DDP_DONOTCLIP|D3DDP_DONOTUPDATEEXTENTS|D3DDP_DONOTLIGHT);
	return(TRUE);
}
