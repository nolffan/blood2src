// b2_drawgouraud.h -- the types of the Blood II gouraud world drawer
// (D3D.REN 0x10009000, drawgouraud_new.cpp).
//
// The light, light link and polygon types are the same as the types of
// the lightmap drawers (b2_drawlightmaps.h).

#ifndef __B2_DRAWGOURAUD_H__
#define __B2_DRAWGOURAUD_H__

#include "b2_drawlightmaps.h"


// The TL vertex of the gouraud world (D3DTLVERTEX, 0x20 bytes).
// 0x10009000 steps 0x20 bytes for each vertex and writes the colors at
// +0x10 (b), +0x11 (g) and +0x12 (r).
struct GouraudVert
{
	float			x, y, z;			// +0x00
	float			rhw;				// +0x0c
	unsigned char	b, g, r, a;			// +0x10
	DWORD			specular;			// +0x14
	float			u, v;				// +0x18
};

#endif
