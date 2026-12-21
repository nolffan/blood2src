// ----------------------------------------------------------------------- //
//
// MODULE  : b3_widescreen.h
//
// PURPOSE : B-3 (docs/MODERN.md): the widescreen code of Blood II's client
//           shell. The engine part is shogosrc's (M-9, M-11, M-12).
//
//           * Hor+. The engine makes the view wider on a screen wider than
//             4:3 (the console variable "HorPlus", src/engine/client/
//             m9_horplus.h). Blood II gives each camera a fixed pair
//             (y = x * m_fovYScale, 0.8), not a pair from the shape of
//             the camera rectangle. Thus the game sets mode 1: x becomes
//             wider, y stays.
//           * "FieldOfView": the horizontal field of view of the player at
//             4:3, 75 to 120 degrees (90 is retail). Blood II's own
//             m_DefFovX takes it. m_fovYScale changes so that the
//             vertical view keeps the shape of the retail pair: tan(y/2)
//             = tan(x/2) * tan(36) / tan(45).
//           * "RestrictCinematicsTo4x3": while a cutscene camera is
//             active on a screen wider than 4:3, black bars fill the
//             screen beside the 4:3 area in the middle. With Hor+ that
//             area shows the 4:3 view.
//
//           The menus and the HUD of Blood II are not stretched in
//           retail: the menus draw into a 640x480 surface in the middle
//           of the screen, and the HUD is at the corners.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B3_WIDESCREEN_H__
#define __B3_WIDESCREEN_H__

#include <math.h>

#define B3_FOV_DEFAULT		90.0f
#define B3_FOV_MIN			75.0f
#define B3_FOV_MAX			120.0f

// The retail pair: x 90 degrees, y = x * 0.8 (72 degrees).
#define B3_RETAIL_FOVX		90.0f
#define B3_RETAIL_YSCALE	0.80f

// The value of a console variable, or fDefault if there is none.
inline float B3_GetConsoleFloat(CClientDE* pClientDE, char* pName, float fDefault)
{
	HCONSOLEVAR hVar = pClientDE->GetConsoleVar(pName);
	if (!hVar) return fDefault;

	return pClientDE->GetVarValueFloat(hVar);
}

// After the renderer starts: the engine's Hor+ for Blood II's cameras.
inline void B3_Init(CClientDE* pClientDE)
{
	pClientDE->RunConsoleString("HorPlus 1");
}

// The "FieldOfView" setting in degrees, held to 75 .. 120.
inline float B3_GetFieldOfView(CClientDE* pClientDE)
{
	float fFov = B3_GetConsoleFloat(pClientDE, "FieldOfView", B3_FOV_DEFAULT);
	if (!(fFov >= B3_FOV_MIN)) fFov = B3_FOV_MIN;
	if (fFov > B3_FOV_MAX) fFov = B3_FOV_MAX;
	return fFov;
}

// The y scale (y = x * scale) for a horizontal view of fFovX degrees,
// with the shape of the retail pair. 0.8 at 90 degrees.
inline float B3_GetYScale(float fFovX)
{
	float fHalfX = fFovX * (MATH_PI / 180.0f) * 0.5f;
	float fRetailHalfX = B3_RETAIL_FOVX * (MATH_PI / 180.0f) * 0.5f;
	float fRatio = (float)tan(fRetailHalfX * B3_RETAIL_YSCALE) / (float)tan(fRetailHalfX);
	float fHalfY = (float)atan(tan(fHalfX) * fRatio);

	if (fFovX == B3_RETAIL_FOVX) return B3_RETAIL_YSCALE;

	return fHalfY / fHalfX;
}

// The height of a 4:3 screen of this width. The under-water and the
// "wonky vision" effects measure their view against the screen's shape;
// on a wide screen they use this height, as on a 4:3 screen.
inline float B3_Height43(DDWORD dwWidth)
{
	return (float)dwWidth * 0.75f;
}

// A full-screen picture (a splash screen, a loading screen) in the middle
// of the screen with its own shape, not stretched: pDst becomes the
// largest rectangle of the shape of the picture that the screen holds.
inline void B3_FitRect(DRect* pDst, DDWORD dwScreenWidth, DDWORD dwScreenHeight, DDWORD dwPicWidth, DDWORD dwPicHeight)
{
	pDst->left = 0;
	pDst->top = 0;
	pDst->right = (int)dwScreenWidth;
	pDst->bottom = (int)dwScreenHeight;

	if (dwPicWidth == 0 || dwPicHeight == 0 || dwScreenWidth == 0 || dwScreenHeight == 0) return;

	DDWORD dwWidth = (dwScreenHeight * dwPicWidth) / dwPicHeight;
	if (dwWidth <= dwScreenWidth)
	{
		pDst->left = (int)(dwScreenWidth - dwWidth) / 2;
		pDst->right = pDst->left + (int)dwWidth;
	}
	else
	{
		DDWORD dwHeight = (dwScreenWidth * dwPicHeight) / dwPicWidth;
		pDst->top = (int)(dwScreenHeight - dwHeight) / 2;
		pDst->bottom = pDst->top + (int)dwHeight;
	}
}

// After the scene of a cutscene camera: black bars beside the 4:3 area of
// a wide screen.
inline void B3_DrawCinematicBars(CClientDE* pClientDE)
{
	if (B3_GetConsoleFloat(pClientDE, "RestrictCinematicsTo4x3", 0.0f) == 0.0f) return;

	HSURFACE hScreen = pClientDE->GetScreenSurface();
	DDWORD dwWidth = 0, dwHeight = 0;
	pClientDE->GetSurfaceDims(hScreen, &dwWidth, &dwHeight);

	int nWidth43 = (int)((dwHeight * 4) / 3);
	if (nWidth43 >= (int)dwWidth) return;

	int nBar = ((int)dwWidth - nWidth43) / 2;
	HDECOLOR hBlack = pClientDE->SetupColor1(0.0f, 0.0f, 0.0f, DFALSE);

	DRect rcBar;
	rcBar.top = 0;
	rcBar.bottom = (int)dwHeight;
	rcBar.left = 0;
	rcBar.right = nBar;
	pClientDE->FillRect(hScreen, &rcBar, hBlack);

	rcBar.left = (int)dwWidth - nBar;
	rcBar.right = (int)dwWidth;
	pClientDE->FillRect(hScreen, &rcBar, hBlack);
}

#endif // __B3_WIDESCREEN_H__
