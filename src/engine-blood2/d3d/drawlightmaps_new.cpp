// drawlightmaps_new.cpp -- the Blood II-only code of the lightmapped
// world drawers (Blood II, D3D.REN). Staging file.
//
// D3D.REN 0x10037760 .. 0x1003da30 (4 of 8 functions written):
//   0x10037760   208  d3d_SetupLMVerts (name not known)
//   0x10037830   160  d3d_SetLMUVs (name not known)
//   0x100378d0   656  d3d_LightLMPoly
//   0x10037b60  7588  (not written yet; d3d_DrawMultiPassPolies calls it)
//   0x10039904  5900  (not written yet; no direct caller)
//   0x1003b010   144  d3d_TransformToView (name not known)
//   0x1003b0a0  4944  (not written yet; d3d_DrawMultiPassPolies calls it)
//   0x1003c3f0  5696  (not written yet; d3d_DrawMultiPassPolies calls it)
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
// file as their callers (0x10037b60 and 0x10039904).
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip -mGLOB_opt_for_size=1.
//
// The size option: /O1 gives mcpcom -mGLOB_opt_for_size=100. With 100,
// icl makes an ebp frame in d3d_LightLMPoly and pushes the argument of
// sqrt. Retail has no frame pointer and keeps the argument slot in the
// frame, as with the value 1. With 0 (/O2, /Ot), icl adds alignment
// padding in the loops, and retail has none. The other functions of
// this file are the same with 1 and 100. Possibly Blood II compiled
// D3D.REN with profile feedback (the link order of D3D.REN agrees, see
// docs/ENGINE.md), and the profile made icl optimize the hot functions
// for speed. That is not proved.

#include "b2_drawlightmaps.h"


// Inlines...

// Sets the coordinates of the first texture of a vertex.
inline void d3d_SetUV1(LMVert *pVert, float u, float v)
{
	pVert->u1 = u;
	pVert->v1 = v;
}


// Functions...

static void d3d_SetupLMVerts(LMWorldPoly *pPoly, LMVert *pOut, LMPolyVert *pVert, int nVerts);
static void d3d_SetLMUVs(LMWorldPoly *pPoly, LMVert *pOut, LMPolyVert *pVert, int nVerts);


#ifdef B2_D3D_STAGING
// The scoring stand-in for 0x10037b60 and 0x10039904, which are not
// written yet. Without a caller in this file, icl does not emit the
// static functions. The caller must come before the static functions.
void b2_StagingCallDrawLightmaps(LMWorldPoly *pPoly, LMVert *pOut, LMPolyVert *pVert, int nVerts)
{
	d3d_SetupLMVerts(pPoly, pOut, pVert, nVerts);
	d3d_SetLMUVs(pPoly, pOut, pVert, nVerts);
	d3d_SetupLMVerts(pPoly, pOut, pVert, nVerts);
	d3d_SetLMUVs(pPoly, pOut, pVert, nVerts);
}
#endif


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
//	ROUTINE:	d3d_LightLMPoly   [0x100378d0]
//
//	PURPOSE:	Adds the dynamic lights that touch a polygon to the colors
//				of its vertices. Shogo has this as an inline function of
//				drawlightmaps.cpp. Blood II calls sqrt (0x100411b0).
//
//	Identical only with -mGLOB_opt_for_size=1 for this file (see the
//	file header). The source differs from Shogo's inline function: the
//	colors are read in the order r, g, b, the sign test is a "?:", the
//	vertex loop tests "i > 0" (jbe) and the colors are written in the
//	order r, g, b.
// ----------------------------------------------------------------------- //

void d3d_LightLMPoly(LMWorldPoly *pPoly, LMVert *pVerts)
{
	LMVert *pOut;
	DWORD i;
	LightLink *pLightLink;
	LTObject *pLight;
	DPlane *pPlane;
	DVector vLightPos, vDelta;
	float dist, radius, distSqr, scale, oneOverRadius, radiusSqr;
	float fR, fG, fB;
	DWORD r, g, b;
	long newR, newG, newB;

	for (pLightLink=pPoly->m_pLights; pLightLink; pLightLink=pLightLink->m_pNext)
	{
		pLight = pLightLink->m_pLight;
		vLightPos.x = pLight->m_Pos.x;
		vLightPos.y = pLight->m_Pos.y;
		vLightPos.z = pLight->m_Pos.z;
		r = pLight->m_ColorR;
		g = pLight->m_ColorG;
		b = pLight->m_ColorB;
		g_nLightTests++;

		pPlane = pPoly->m_pSurface->m_pPlane;
		dist = vLightPos.x*pPlane->m_Normal.x + vLightPos.y*pPlane->m_Normal.y + vLightPos.z*pPlane->m_Normal.z - pPlane->m_Dist;
		fR = (float)r - (255.0f - (float)r);
		fG = (float)g - (255.0f - (float)g);
		fB = (float)b - (255.0f - (float)b);
		dist = (dist < 0.0f) ? -dist : dist;

		radius = pLight->m_LightRadius;
		if (dist < radius)
		{
			oneOverRadius = 1.0f / radius;
			radiusSqr = radius * radius;

			pOut = pVerts;
			for (i=pPoly->m_nVertices; i > 0; i--)
			{
				vDelta.x = pOut->x - vLightPos.x;
				vDelta.y = pOut->y - vLightPos.y;
				vDelta.z = pOut->z - vLightPos.z;
				distSqr = vDelta.x*vDelta.x + vDelta.y*vDelta.y + vDelta.z*vDelta.z;
				if (radiusSqr > distSqr)
				{
					scale = 1.0f - (float)sqrt(distSqr) * oneOverRadius;
					newR = pOut->r + (long)(fR * scale);
					newG = pOut->g + (long)(fG * scale);
					newB = pOut->b + (long)(fB * scale);

					if (newR > 255) newR = 255; else if (newR < 0) newR = 0;
					if (newG > 255) newG = 255; else if (newG < 0) newG = 0;
					if (newB > 255) newB = 255; else if (newB < 0) newB = 0;

					pOut->r = (BYTE)newR;
					pOut->g = (BYTE)newG;
					pOut->b = (BYTE)newB;
				}

				pOut++;
			}
		}
	}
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
