// lightlmpoly_new.cpp -- d3d_LightLMPoly of the Blood II lightmapped
// world drawers (Blood II, D3D.REN). It replaces the inline
// d3d_LightLMPoly of shogosrc's drawlightmaps.cpp (#ifndef BLOOD2 there).
//
// D3D.REN 0x100378d0 (1 function, identical at the retail address):
//   0x100378d0   656  d3d_LightLMPoly
//
// In retail, this function is in the same file as drawlightmaps_new.cpp
// (between 0x10037830 and 0x10037b60). It is in a separate file only
// because of the size option. With the options of drawlightmaps_new.cpp
// it is not identical, thus the files stay separate.
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip -mGLOB_opt_for_size=1.
//
// The size option: /O1 gives mcpcom -mGLOB_opt_for_size=100. With 100,
// icl makes an ebp frame in d3d_LightLMPoly and pushes the argument of
// sqrt. Retail has no frame pointer and keeps the argument slot in the
// frame, as with the value 1. With 0 (/O2, /Ot), icl adds alignment
// padding in the loops, and retail has none. But d3d_DrawLMPoly (the
// same retail file) has the ebp frame of the value 100. Possibly Blood
// II compiled D3D.REN with profile feedback (the link order of D3D.REN
// agrees, see docs/ENGINE.md), and the profile made icl optimize the hot
// functions for speed. That is not proved. "#pragma optimize" does not
// change the result.

#include "b2_drawlightmaps.h"


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_LightLMPoly   [0x100378d0]
//
//	PURPOSE:	Adds the dynamic lights that touch a polygon to the colors
//				of its vertices. Shogo has this as an inline function of
//				drawlightmaps.cpp. Blood II calls sqrt (0x100411b0).
//
//	Identical only with -mGLOB_opt_for_size=1 (see the
//	file header). The source differs from Shogo's inline function: the
//	colors are read in the order r, g, b, the sign test is a "?:", the
//	vertex loop tests "i > 0" (jbe) and the colors are written in the
//	order r, g, b. Its only caller, d3d_DrawPanLMPoly (0x1003c3f0),
//	pushes three arguments: the third is the vertex count. The function
//	does not use it (the loop reads m_nVertices).
// ----------------------------------------------------------------------- //

void d3d_LightLMPoly(LMWorldPoly *pPoly, LMVert *pVerts, int nVerts)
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
