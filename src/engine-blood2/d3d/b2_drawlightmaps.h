// b2_drawlightmaps.h -- the types of the Blood II lightmap drawers
// (D3D.REN 0x10037760 .. 0x1003da30, drawlightmaps_new.cpp).
//
// ../shogosrc keeps these types in its drawlightmaps.cpp and lmworld.cpp
// (not in a header). This header has the same layouts. The proof for
// each Blood II field is in its comment.
//
// The globals: Blood II puts the .data of D3D.REN 0xd040 bytes after
// Shogo's d3d.ren for the globals of d3d_state.h and common_draw.h (see
// b2_lmsurfaces.h). For example g_nLightTests is 0x100459bc in Shogo
// and 0x100529fc in Blood II.

#ifndef __B2_DRAWLIGHTMAPS_H__
#define __B2_DRAWLIGHTMAPS_H__

#include <math.h>
#include "d3d_state.h"
#include "common_draw.h"


struct TLVec
{
	float	x, y, z;
};

struct TLMatrix
{
	float	m[4][4];
};

// The view of the frame (common_draw.cpp, g_ViewParams 0x1005255c). Only
// the fields that this file uses.
struct ViewParams
{
	char		m_Pad00[0x11c];
	TLMatrix	m_mWorldToCamera;		// +0x11c
};

// An object of the engine (de_objects.h): a dynamic light.
struct LTObject
{
	BYTE			m_Pad00[0x30];
	BYTE			m_ColorR;				// +0x30
	BYTE			m_ColorG;				// +0x31
	BYTE			m_ColorB;				// +0x32
	BYTE			m_ColorA;				// +0x33
	BYTE			m_Pad34[0x38 - 0x34];
	DVector			m_Pos;					// +0x38
	BYTE			m_Pad44[0x128 - 0x44];
	float			m_LightRadius;			// +0x128 (DynamicLight)
};

// A dynamic light that touches a polygon (a singly linked list).
struct LightLink
{
	LightLink		*m_pNext;				// +0x00
	LTObject		*m_pLight;				// +0x04
};

struct LMSurface
{
	BYTE			m_Pad00[0x24];
	DVector			m_LMP;					// +0x24: the lightmap U vector
	DVector			m_LMQ;					// +0x30: the lightmap V vector
	BYTE			m_Pad3C[0x4c - 0x3c];
	DPlane			*m_pPlane;				// +0x4c
};

// The vertex of a world polygon (0x18 bytes).
struct LMPolyVert
{
	float			*m_pVec;				// +0x00 (x, y, z)
	float			m_TexU, m_TexV;			// +0x04: the texture coordinates
	float			m_LMU, m_LMV;			// +0x0c: the lightmap coordinates
	DWORD			m_Color;				// +0x14
};

struct LMWorldPoly
{
	BYTE			m_Pad00[0x10];
	LMSurface		*m_pSurface;			// +0x10
	BYTE			m_Pad14[0x18 - 0x14];
	LightLink		*m_pLights;				// +0x18
	BYTE			m_Pad1C[0x20 - 0x1c];
	DVector			m_LMOrigin;				// +0x20
	BYTE			m_Pad2C[0x40 - 0x2c];
	WORD			m_nVertices;			// +0x40
	WORD			m_nExtraVertices;		// +0x42
	LMPolyVert		m_Vertices[1];			// +0x44
};

// The vertex of the lightmapped world (D3DFVF_XYZRHW | D3DFVF_DIFFUSE |
// D3DFVF_TEX2, 0x24 bytes).
struct LMVert
{
	float			x, y, z;			// +0x00
	float			rhw;				// +0x0c
	union
	{
		struct
		{
			unsigned char	b, g, r, a;
		};
		DWORD		color;
	};									// +0x10
	float			u1, v1;				// +0x14
	float			u2, v2;				// +0x1c
};

#endif
