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
	char		m_Pad00[0x88];
	float		m_NearZ;				// +0x88
	char		m_Pad8C[0x90 - 0x8c];
	float		m_FarZ;					// +0x90 (Shogo: +0x8c)
	char		m_Pad94[0x11c - 0x94];
	TLMatrix	m_mWorldToCamera;		// +0x11c
	TLMatrix	m_m15C;					// +0x15c
	TLMatrix	m_m19C;					// +0x19c
	TLMatrix	m_mFullTransform;		// +0x1dc
	float		m_fProjScaleX;			// +0x21c
	float		m_fProjCenterX;			// +0x220
	float		m_fProjScaleY;			// +0x224
	float		m_fProjCenterY;			// +0x228
	float		m_fProjScaleZ;			// +0x22c
	float		m_fProjOffsetZ;			// +0x230
};

// The render data of a texture on one texture stage (d3d_texture.cpp,
// the same layout as RTexture).
struct TextureData
{
	float			m_UScale;				// +0x00
	float			m_VScale;				// +0x04
	LPDIRECT3DTEXTURE2	m_pD3DTexture;		// +0x08
	DWORD			m_Unknown0C;			// +0x0c
	DWORD			m_MemoryUse;			// +0x10
	WORD			m_FrameCode;			// +0x14
	WORD			m_Unknown16;			// +0x16
	void			*m_pSharedTexture;		// +0x18
	DLink			m_Link;					// +0x1c (in g_TextureList)
	BYTE			m_Unknown28[0x31 - 0x28];
	BYTE			m_Stage;				// +0x31
	BYTE			m_Unknown32[0x38 - 0x32];
	TextureData		*m_pNext;				// +0x38 (the data of the other stages)
};

// The texture of the engine (only the fields that this file uses).
struct SharedTexture
{
	BYTE			m_Pad00[0x08];
	TextureData		*m_pRenderData;			// +0x08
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
	BYTE			m_Pad3C[0x48 - 0x3c];
	SharedTexture	*m_pTexture;			// +0x48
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

	// Blood II has a constructor: the local array of d3d_DrawLMPoly
	// calls the array constructor (0x100050e0).
	LMVert() {}
};

extern LMVert	*g_pLMClipBuffer;		// 0x10054f10: the clip output of the lightmapped polygons

struct WorldPoly;
int		d3d_UpdateLightmap(LMWorldPoly *pPoly);			// 0x100220d0
void	d3d_DeferPoly(WorldPoly *pPoly);					// 0x100169e0
BOOL	d3d_SetPolyLMTexture(WorldPoly *pPoly);			// 0x1000c6c0 (lmsurfaces.cpp)
void	d3d_TransformToView(TLVec *pVec, ViewParams *pParams);	// 0x1003b010

#endif
