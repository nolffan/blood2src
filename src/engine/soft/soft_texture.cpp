// soft_texture.cpp -- textures and palette lookups.
//
// soft.ren 0x10024f20 .. 0x10025f20: 12 functions, 4096 bytes.
//
// The texture functions (BindTexture 0x5c, UnbindTexture 0x60, 0x64), the
// palette data (.data 0x10037af0 .. 0x10037b2f), the palette lookups
// ("Created palette lookup %d in %lu ticks.") and 0x10025e50 (called by
// the display setup).
//
// Evidence: Register entry 0x100255c4 is called from 0x10025620. The
// string .data1 0x10064530 ends the pool of this file.
//
// Related source: d3d.ren d3d_texture.cpp
//
// The file uses the register calls of /Qip: 0x10024f20 and 0x10025900
// are static functions with their arguments in eax and edx, and
// 0x100255c0 has a register entry (0x100255c4).
//
// Functions (retail address, size, name):
//   0x10024f20   176  soft_GetPaletteLookup (static)
//   0x10024fd0  1520  soft_BindTexture (0x5c)
//   0x100255c0    96  soft_FreeRTexture (register entry 0x100255c4)
//   0x10025620    32  soft_UnbindTexture (0x60)
//   0x10025640   224  soft_ReleaseTexture (0x64)
//   0x10025720   112  soft_SetTexture
//   0x10025790    96  soft_SetSurfTexture
//   0x100257f0    16  soft_UnsetTexture
//   0x10025800   128  soft_FreeTextures
//   0x10025880   128  soft_UpdatePaletteLookups
//   0x10025900  1360  soft_MakePaletteLookup (static)
//   0x10025e50   208  soft_InitTextures


// Includes...

#include <math.h>
#include <string.h>
#include "common_stuff.h"
#include "counter.h"
#include "soft_texture.h"
#include "soft_context.h"


// Defines...

#define NUM_SHADES			32		// The shades of a palette lookup.
#define NUM_SHADED_COLORS	246		// The colors that get darker (the last 10 are fullbrite (?)).
#define MAX_SOFT_MIPS		3		// The mipmaps of an RTexture.


// The engine's texture (SharedTexture), as this file uses it.
struct SharedTexture
{
	DWORD			m_Unknown00[2];		// 0x00
	struct RTexture	*m_pRTexture;		// 0x08
};

// One mipmap of the engine's texture data (0x14 bytes).
struct TextureMip
{
	DWORD			m_Width;			// 0x00
	DWORD			m_Height;			// 0x04
	long			m_Pitch;			// 0x08
	BYTE			*m_Data;			// 0x0c
	BYTE			*m_AlphaData;		// 0x10 (4 bits for each texel)
};

// The engine's texture data (GetTexture returns it), as this file uses it.
struct TextureData
{
	BYTE			m_Unknown00[0x10];	// 0x00
	WORD			m_nMipmaps;			// 0x10
	WORD			m_Pad12;			// 0x12
	BYTE			m_Unknown14[0x1d - 0x14];
	BYTE			m_nMipsWanted;		// 0x1d (0: 3)
	BYTE			m_AlphaRef;			// 0x1e (0x80: the low bits are the alpha reference)
	BYTE			m_Alpha;			// 0x1f (not 0: the alpha of the texture)
	BYTE			m_Unknown20[0x38 - 0x20];
	void			*m_pSharedTexture;	// 0x38
	BYTE			m_Unknown3C[0x48 - 0x3c];
	TextureMip		m_Mips[4];			// 0x48
};

// A color of a texture palette (GetTextureRect returns 256 of them).
struct PalColor
{
	BYTE			m_Flags;			// 0x00
	BYTE			m_R;				// 0x01
	BYTE			m_G;				// 0x02
	BYTE			m_B;				// 0x03
};

// The 16-bit colors of a texture palette in 32 shades (0x4010 bytes).
struct PaletteLookup
{
	WORD			m_Colors[NUM_SHADES][256];	// 0x0000 (shade 31 is the brightest)
	DLink			m_Link;				// 0x4000 (in g_PaletteLookups)
	void			*m_pTexture;		// 0x400c (the SharedTexture)
};

// One mipmap of an RTexture (12 bytes). The texels are in 4x4 tiles.
struct RMip
{
	DWORD			m_Width;			// 0x00
	DWORD			m_Height;			// 0x04
	BYTE			*m_pData;			// 0x08
};

// The texture of the software renderer (0x4c bytes, then the texels).
struct RTexture
{
	DLink			m_Link;				// 0x00 (in g_RTextures)
	SharedTexture	*m_pTexture;		// 0x0c
	PaletteLookup	*m_pLookup;			// 0x10
	RMip			m_Mips[MAX_SOFT_MIPS];	// 0x14
	DWORD			m_Unknown38[3];		// 0x38
	DWORD			m_Alpha;			// 0x44 (0 .. 15)
	int				m_nMips;			// 0x48
};

// The texture that the rasterizer uses (.bss 0x1005c640).
struct SoftTexture
{
	RTexture		*m_pRTexture;		// 0x00
	DWORD			m_iMip;				// 0x04
	float			m_ScaleV;			// 0x08
	float			m_ScaleU;			// 0x0c
};

// A surface of the span rasterizer (tagnodes.cpp), as soft_SetSurfTexture
// uses it.
struct SSurf
{
	BYTE			m_Pad00[0x40];
	RTexture		*m_pRTexture;		// 0x40
	DWORD			m_iMip;				// 0x44
};


// Defined in other files (to headers at integration)

#include "soft_context.h"


// Globals...

// The .data of this file (0x10037af0 .. 0x10037b23).
float			g_MipScales[4] = {1.0f, 0.5f, 0.25f, 0.125f};	// 0x10037af0
DECLARE_DLIST(g_PaletteLookups);								// 0x10037b00
DECLARE_DLINK(g_RTextures);										// 0x10037b10
float			g_LastBrightScale = 1.0f;						// 0x10037b1c
SoftTexture		*g_pCurTexture = &g_CurTexture;					// 0x10037b20

// .bss (from the high address to the low address). The offsets of a
// texel in a texture of 4x4 tiles.
DWORD			g_TexColOffsets[256];									// 0x10060254
DWORD			g_TexRowOffsets[15][256];								// 0x1005c654 ([width shift][y])
SoftTexture		g_CurTexture;									// 0x1005c640


static void soft_MakePaletteLookup(PaletteLookup *pLookup, PalColor *pColors);


// ------------------------------------------------------------------ //
// Functions.
// ------------------------------------------------------------------ //

// 0x10024f20: gets the palette lookup of a texture. It makes the lookup
// when the texture has none.
static PaletteLookup* soft_GetPaletteLookup(void *pTexture)
{
	PaletteLookup *pLookup;
	PalColor *pColors;

	pLookup = (PaletteLookup*)g_pStruct->GetTextureRenderData(pTexture);
	if(!pLookup)
	{
		pColors = (PalColor*)g_pStruct->GetTextureRect(pTexture);
		if(!pColors)
			return(NULL);

		pLookup = (PaletteLookup*)dalloc(sizeof(PaletteLookup));
		if(!pLookup)
			return(NULL);

		soft_MakePaletteLookup(pLookup, pColors);
		g_pStruct->SetTextureRenderData(pTexture, pLookup);
		dl_AddHead(&g_PaletteLookups, &pLookup->m_Link, pLookup);
		pLookup->m_pTexture = pTexture;
	}

	return(pLookup);
}


// 0x10024fd0 (RenderStruct 0x5c): makes the RTexture of a texture.
// NEAR: 1510 bytes, retail 1515. The blocks and the start (the two clamps
// of the mip count) are those of retail: icl puts the else block first, so
// the tests are "if(m_AlphaData)", "if(width < 4 || height < 4)" and
// "if(alpha < alphaRef)" (signed), and each branch of the alpha test has its
// own store. Retail keeps pTexture in ebp and pData in ebx, ours in ebx and
// edi; then all the registers of the mip loop are different.
void soft_BindTexture(void *pTexture)
{
	TextureData *pData;
	PaletteLookup *pLookup;
	RTexture *pRTex;
	BYTE *pDest, *pSrc, *pDestLine, *pSrcLine, *pAlpha, *pAlphaLine;
	int alphaRef, alpha;
	DWORD mips, nMips, size, iMip, x, y, x1, shift, alphaTotal;
	BYTE texel;

	pData = (TextureData*)g_pStruct->GetTexture(pTexture, FALSE);
	if(!pData)
		return;

	if(pData->m_AlphaRef & 0x80)
		alphaRef = pData->m_AlphaRef & ~0x80;
	else
		alphaRef = 8;

	pLookup = soft_GetPaletteLookup(pData->m_pSharedTexture);
	if(pLookup)
	{
		mips = pData->m_nMipsWanted;
		if(mips == 0)
			mips = MAX_SOFT_MIPS;
		else
			mips = DCLAMP(mips, 1, MAX_SOFT_MIPS);
		nMips = DCLAMP(mips, 1, pData->m_nMipmaps);

		// The header, 3 bytes more, and the texels.
		size = sizeof(RTexture) + 3;
		for(iMip=0; iMip < nMips; iMip++)
			size += pData->m_Mips[iMip].m_Width * pData->m_Mips[iMip].m_Height;

		pRTex = (RTexture*)dalloc(size);
		if(pRTex)
		{
			pRTex->m_nMips = nMips;
			pRTex->m_Alpha = 15;

			pDest = (BYTE*)(pRTex + 1);
			for(iMip=0; iMip < nMips; iMip++)
			{
				pRTex->m_Mips[iMip].m_pData = pDest;
				pRTex->m_Mips[iMip].m_Width = pData->m_Mips[iMip].m_Width;
				pRTex->m_Mips[iMip].m_Height = pData->m_Mips[iMip].m_Height;
				pSrc = pData->m_Mips[iMip].m_Data;
				pDestLine = pDest;
				pSrcLine = pSrc;

				if(pData->m_Mips[iMip].m_AlphaData)
				{
					// A texel with an alpha below the reference is 0.
					shift = (BYTE)g_TexWidthShift[pRTex->m_Mips[iMip].m_Width];
					alphaTotal = 0;
					pAlphaLine = pData->m_Mips[iMip].m_AlphaData;
					for(y=0; y < pData->m_Mips[iMip].m_Height; y++)
					{
						pAlpha = pAlphaLine;
						for(x=0; x < pRTex->m_Mips[iMip].m_Width; x += 2)
						{
							alpha = *pAlpha & 0xf;
							alphaTotal += alpha;
							if(alpha < alphaRef)
								pDest[((y >> 2) << shift) + ((x >> 2) << 4) + (x & 3) + ((y & 3) << 2)] = 0;
							else
								pDest[((y >> 2) << shift) + ((x >> 2) << 4) + (x & 3) + ((y & 3) << 2)] =
									pSrc[y*pRTex->m_Mips[iMip].m_Width + x];

							x1 = x + 1;
							alpha = *pAlpha >> 4;
							alphaTotal += alpha;
							if(alpha < alphaRef)
								pDest[((y >> 2) << shift) + ((x1 >> 2) << 4) + (x1 & 3) + ((y & 3) << 2)] = 0;
							else
								pDest[((y >> 2) << shift) + ((x1 >> 2) << 4) + (x1 & 3) + ((y & 3) << 2)] =
									pSrc[y*pRTex->m_Mips[iMip].m_Width + x1];

							pAlpha++;
						}

						pAlphaLine += pData->m_Mips[iMip].m_Width >> 1;
					}

					if(iMip == 0)
					{
						pRTex->m_Alpha = alphaTotal / (pRTex->m_Mips[iMip].m_Width * pRTex->m_Mips[iMip].m_Height);
						if(pData->m_Alpha)
							pRTex->m_Alpha = DCLAMP((int)pData->m_Alpha, 0, 15);
					}
				}
				else
				{
					if(pRTex->m_Mips[iMip].m_Width < 4 || pRTex->m_Mips[iMip].m_Height < 4)
					{
						// RETAIL BUG: The destination goes forward by the pitch
						// of the source, and the source by the width.
						for(y=0; y < pData->m_Mips[iMip].m_Height; y++)
						{
							memcpy(pDestLine, pSrcLine, pData->m_Mips[iMip].m_Width);
#ifdef LITHTECH_MODERN
							pDestLine += pData->m_Mips[iMip].m_Width;
							pSrcLine += pData->m_Mips[iMip].m_Pitch;
#else
							pDestLine += pData->m_Mips[iMip].m_Pitch;
							pSrcLine += pData->m_Mips[iMip].m_Width;
#endif
						}
					}
					else
					{
						// Put the texels in 4x4 tiles.
						shift = (BYTE)g_TexWidthShift[pRTex->m_Mips[iMip].m_Width];
						for(y=0; y < pData->m_Mips[iMip].m_Height; y++)
						{
							for(x=0; x < pRTex->m_Mips[iMip].m_Width; x++)
							{
								pDest[((y >> 2) << shift) + ((x >> 2) << 4) + (x & 3) + ((y & 3) << 2)] =
									pSrc[y*pRTex->m_Mips[iMip].m_Width + x];
							}
						}
					}
				}

				pDest += pData->m_Mips[iMip].m_Width * pData->m_Mips[iMip].m_Height;
			}

			((SharedTexture*)pTexture)->m_pRTexture = pRTex;
			pRTex->m_Link.m_pData = pRTex;
			pRTex->m_pLookup = pLookup;
			pRTex->m_pTexture = (SharedTexture*)pTexture;
			dl_Insert(&g_RTextures, &pRTex->m_Link);
		}
	}

	g_pStruct->FreeTexture(pTexture);
}


// 0x100255c0: frees an RTexture.
void soft_FreeRTexture(RTexture *pRTex)
{
	if(!pRTex)
		return;

	if(pRTex->m_Link.m_pData)
		dl_Remove(&pRTex->m_Link);

	if(g_pCurTexture && pRTex == g_pCurTexture->m_pRTexture)
	{
		g_pCurTexture->m_pRTexture = NULL;
		g_pCurTexture = NULL;
	}

	if(pRTex->m_pTexture)
		pRTex->m_pTexture->m_pRTexture = NULL;

	dfree(pRTex);
}


// 0x10025620 (RenderStruct 0x60)
void soft_UnbindTexture(void *pTexture)
{
	if(((SharedTexture*)pTexture)->m_pRTexture)
		soft_FreeRTexture(((SharedTexture*)pTexture)->m_pRTexture);
}


// 0x10025640 (RenderStruct 0x64): frees the palette lookup of a texture
// and the RTextures that use it.
int soft_ReleaseTexture(void *pTexture)
{
	PaletteLookup *pLookup;
	DLink *pCur, *pNext;
	RTexture *pRTex;

	pLookup = (PaletteLookup*)g_pStruct->GetTextureRenderData(pTexture);
	if(pLookup)
	{
		for(pCur=g_RTextures.m_pNext; pCur != &g_RTextures; pCur=pNext)
		{
			pNext = pCur->m_pNext;
			pRTex = (RTexture*)pCur->m_pData;

			if(pRTex->m_pLookup && pRTex->m_pLookup == pLookup)
				soft_FreeRTexture(pRTex);
		}

		dl_RemoveAt(&g_PaletteLookups, &pLookup->m_Link);
		dfree(pLookup);
	}

	return(TRUE);
}


// 0x10025720: makes a texture the current texture. Retail writes m_ScaleV
// (+0x08) first, then m_ScaleU (+0x0c); our icl gives that order from
// `m_ScaleU = m_ScaleV = ...` (here and in soft_SetSurfTexture; the
// data-table check, 2026-12-22).
BOOL soft_SetTexture(void *pTexture, int iStage, int iMip)
{
	g_pCurTexture = NULL;

	if(!pTexture)
		return(FALSE);

	g_CurTexture.m_pRTexture = ((SharedTexture*)pTexture)->m_pRTexture;
	if(!g_CurTexture.m_pRTexture)
		return(FALSE);

	if(iMip >= g_CurTexture.m_pRTexture->m_nMips)
		iMip = g_CurTexture.m_pRTexture->m_nMips - 1;

	g_CurTexture.m_iMip = iMip;
	g_pCurTexture = &g_CurTexture;
	g_CurTexture.m_ScaleU = g_CurTexture.m_ScaleV = g_MipScales[iMip];
	return(TRUE);
}


// 0x10025790: gives the texture to a surface of the span rasterizer
// (tagnodes.cpp). The mip local is necessary: with iMip = DMIN(iMip, ...)
// our icl reads iMip at the start (retail reads it at the compare).
// RETAIL BUG: The function reads m_nMips of the RTexture before it tests
// the RTexture for NULL.
BOOL soft_SetSurfTexture(SSurf *pSurf, void *pTexture, DWORD flags, int iMip)
{
	int mip;

	if(pSurf && pTexture)
	{
		pSurf->m_pRTexture = ((SharedTexture*)pTexture)->m_pRTexture;
#ifdef LITHTECH_MODERN
		if(pSurf->m_pRTexture)
		{
			mip = DMIN(iMip, pSurf->m_pRTexture->m_nMips - 1);
#else
		mip = DMIN(iMip, pSurf->m_pRTexture->m_nMips - 1);
		if(pSurf->m_pRTexture)
		{
#endif
			g_CurTexture.m_ScaleU = g_CurTexture.m_ScaleV = g_MipScales[mip];
			pSurf->m_iMip = mip;
			return(TRUE);
		}
	}

	return(FALSE);
}


// 0x100257f0
void soft_UnsetTexture()
{
	g_pCurTexture = NULL;
}


// 0x10025800: frees all the palette lookups.
void soft_FreeTextures()
{
	DLink *pCur, *pNext;
	PaletteLookup *pLookup;

	for(pCur=g_PaletteLookups.m_Head.m_pNext; pCur != &g_PaletteLookups.m_Head; pCur=pNext)
	{
		pLookup = (PaletteLookup*)pCur->m_pData;
		pNext = pCur->m_pNext;

		g_pStruct->SetTextureRenderData(pLookup->m_pTexture, NULL);
		dfree(pLookup);
	}

	dl_InitList(&g_PaletteLookups);
}


// 0x10025880: makes the palette lookups again when the brightness changes.
void soft_UpdatePaletteLookups()
{
	DLink *pCur;
	PaletteLookup *pLookup;
	PalColor *pColors;

	if(fabs(g_CV_SoftBrightScale - g_LastBrightScale) > 0.01)
	{
		for(pCur=g_PaletteLookups.m_Head.m_pNext; pCur != &g_PaletteLookups.m_Head; pCur=pCur->m_pNext)
		{
			pLookup = (PaletteLookup*)pCur->m_pData;
			pColors = (PalColor*)g_pStruct->GetTextureRect(pLookup->m_pTexture);
			if(pColors)
				soft_MakePaletteLookup(pLookup, pColors);
		}

		g_LastBrightScale = g_CV_SoftBrightScale;
	}
}


// 0x10025900: makes the 32 shades of a palette.
static void soft_MakePaletteLookup(PaletteLookup *pLookup, PalColor *pColors)
{
	CBaseCounter counter;
	struct { int r, g, b; } colors[256], steps[256];	// 24.8 fixed point
	DWORD rShift, gMask, rMask, gShift;
	WORD *pOut;
	PalColor *pColor;
	float scale;
	int i, shade, r, g, b;

	cnt_StartCounter(&counter);

	if(g_ScreenFormat == 1)
	{
		// 5-5-5
		rShift = 7;
		gShift = 2;
		rMask = 0x7c00;
		gMask = 0x3e0;
	}
	else
	{
		// 5-6-5
		rShift = 8;
		gShift = 3;
		rMask = 0xf800;
		gMask = 0x7e0;
	}

	if(g_CV_BrightRamps)
	{
		// All the shades are the full color.
		// RETAIL BUG: Green comes from the blue byte.
		for(shade=0; shade < NUM_SHADES; shade++)
		{
			pOut = pLookup->m_Colors[shade];
			for(i=0; i < 256; i++)
			{
				pOut[i] = (WORD)(((pColors[i].m_R << rShift) & rMask) |
#ifdef LITHTECH_MODERN
					((pColors[i].m_G << gShift) & gMask) |
#else
					((pColors[i].m_B << gShift) & gMask) |
#endif
					(pColors[i].m_B >> 3));
			}
		}

		return;
	}

	// The colors in 24.8 fixed point. A dark color gets a larger scale.
	for(i=0; i < 256; i++)
	{
		scale = (float)(765 - (pColors[i].m_R + pColors[i].m_G + pColors[i].m_B)) * (g_CV_SoftBrightScale * 0.0013071895f);
		if(scale < 1.0f)
			scale = 1.0f;
		scale *= 256.0f;

		colors[i].r = (DWORD)(pColors[i].m_R * scale);
		colors[i].g = (DWORD)(pColors[i].m_G * scale);
		colors[i].b = (DWORD)(pColors[i].m_B * scale);
	}

	for(i=0; i < 256; i++)
	{
		steps[i].r = -colors[i].r >> 5;
		steps[i].g = -colors[i].g >> 5;
		steps[i].b = -colors[i].b >> 5;
	}

	for(shade=0; shade < NUM_SHADES; shade++)
	{
		pOut = pLookup->m_Colors[(NUM_SHADES-1) - shade];
		for(i=0; i < 256; i++)
		{
			r = (WORD)(colors[i].r >> 8);
			g = (WORD)(colors[i].g >> 8);
			b = (WORD)(colors[i].b >> 8);
			if(r > 255)
				r = 255;
			if(g > 255)
				g = 255;
			if(b > 255)
				b = 255;

			*pOut++ = (WORD)(((r << rShift) & rMask) | ((g << gShift) & gMask) | (b >> 3));
		}

		for(i=0; i < NUM_SHADED_COLORS; i++)
		{
			colors[i].r += steps[i].r;
			colors[i].g += steps[i].g;
			colors[i].b += steps[i].b;
		}
	}

	AddDebugMessage(2, "Created palette lookup %d in %lu ticks.",
		g_PaletteLookups.m_nElements, cnt_EndCounter(&counter));
}


// 0x10025e50: makes the tile offset tables and the texture lists.
BOOL soft_InitTextures()
{
	int i, shift;

	for(i=0; i < 256; i++)
		g_TexColOffsets[i] = ((i >> 2) << 4) + (i & 3);

	for(shift=0; shift <= 14; shift++)
	{
		for(i=0; i < 256; i++)
			g_TexRowOffsets[shift][i] = ((i >> 2) << shift) + ((i & 3) << 2);
	}

	dl_InitList(&g_PaletteLookups);
	dl_TieOff(&g_RTextures);
	return(TRUE);
}
