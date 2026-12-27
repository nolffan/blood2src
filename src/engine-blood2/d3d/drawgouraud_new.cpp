// drawgouraud_new.cpp -- the Blood II-only code of the gouraud world
// drawer (Blood II, D3D.REN). It replaces the inline
// d3d_LightGouraudPoly of shogosrc's drawgouraud.cpp: with BLOOD2,
// d3d_DrawGouraudPoly there calls this function.
//
// D3D.REN 0x10009000 .. 0x10009290 (1 of 1 function written):
//   0x10009000   656  d3d_LightGouraudPoly
//
// Evidence for the file: 0x10009000 is Shogo's inline
// d3d_LightGouraudPoly (drawgouraud.cpp) as a function. It is the same
// code as d3d_LightLMPoly (0x100378d0, drawlightmaps_new.cpp) for the
// 0x20-byte TL vertex. The place in .text does not tell the file (the
// link order of D3D.REN is not the order of the files). This file has
// another name, because shogosrc's drawgouraud.cpp gives the other
// functions. It is separate because of its size option
// (-mGLOB_opt_for_size=1, see drawlightmaps_new.cpp). The test with the
// option on all of drawgouraud.cpp was not done.
//
// Compiler: Intel C/C++ 3.0 (icl-3.0), /O1 /Qip -mGLOB_opt_for_size=1.
// See drawlightmaps_new.cpp for the size option.

#include "b2_drawgouraud.h"


// ----------------------------------------------------------------------- //
//	ROUTINE:	d3d_LightGouraudPoly   [0x10009000]
//
//	PURPOSE:	Adds the dynamic lights that touch a polygon to the colors
//				of its vertices. Shogo has this as an inline function of
//				drawgouraud.cpp. Blood II calls sqrt (0x100411b0).
//
//	The source is the same as d3d_LightLMPoly, with GouraudVert.
// ----------------------------------------------------------------------- //

void d3d_LightGouraudPoly(LMWorldPoly *pPoly, GouraudVert *pVerts, int nVerts)
{
	GouraudVert *pOut;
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
#ifdef LITHTECH_MODERN
			// M-B58: the count that the caller gives. With FixTJunc it is
			// not m_nVertices.
			for (i=nVerts; i > 0; i--)
#else
			for (i=pPoly->m_nVertices; i > 0; i--)
#endif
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
