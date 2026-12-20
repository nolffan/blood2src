// LTGUIFont.cpp: implementation of the CLTGUIFont class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"
#include <mbstring.h>

DBOOL CLTGUIFont::s_bWrapUseSpaces=DTRUE;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIFont::CLTGUIFont()
{
	m_bBitmap=DFALSE;
	m_pCoolFont=DNULL;
	m_hFont=DNULL;
}

CLTGUIFont::~CLTGUIFont()
{
	Term();
}

// Initialize a bitmap font
DBOOL CLTGUIFont::Init(CClientDE *pClientDE, char *lpszBitmapFile, char *lpszFontWidths)
{
	m_pClientDE=pClientDE;
	if (!pClientDE)
	{
		return DFALSE;
	}

	// Create the font
	m_pCoolFont=new CoolFont;
	if (!m_pCoolFont)
	{
		return DFALSE;
	}

	// Initialize the font
	if (!m_pCoolFont->Init(pClientDE, lpszBitmapFile))
	{
		delete m_pCoolFont;
		m_pCoolFont=DNULL;

		return DFALSE;
	}

	// Load the widths
	if (!m_pCoolFont->LoadXWidths(lpszFontWidths))
	{
		m_pCoolFont->Free();
		delete m_pCoolFont;
		m_pCoolFont=DNULL;

		return DFALSE;
	}

	m_bBitmap=DTRUE;

	return DTRUE;
}

// Initialize an engine font
DBOOL CLTGUIFont::Init(CClientDE *pClientDE, char *pFontName, int nWidth, int nHeight,
					   DBOOL bItalic, DBOOL bUnderline, DBOOL bBold)
{
	m_pClientDE=pClientDE;
	if (!pClientDE)
	{
		return DFALSE;
	}

	// Create the font
	m_hFont=m_pClientDE->CreateFont(pFontName, nWidth, nHeight, bItalic, bUnderline, bBold);

	if (!m_hFont)
	{
		return DFALSE;
	}

	m_nFontHeight=nHeight;

	return DTRUE;
}

// Termination
void CLTGUIFont::Term()
{
	if (m_bBitmap && m_pCoolFont)
	{
		m_pCoolFont->Free();
		delete m_pCoolFont;
		m_pCoolFont=DNULL;
	}

	if (!m_bBitmap && m_hFont && m_pClientDE)
	{
		m_pClientDE->DeleteFont(m_hFont);
		m_hFont=DNULL;
	}
}

// Draw a string
void CLTGUIFont::Draw(HSTRING hString, HSURFACE hDest, int x, int y, int justify)
{
	if (!m_pClientDE || !hString)
	{
		return;
	}

	// Draw with the bitmap font
	if (m_bBitmap && m_pCoolFont)
	{
		m_pCoolFont->Draw(m_pClientDE->GetStringData(hString), hDest, x, y, justify);
	}

	// An engine font is always solid
	if (!m_bBitmap && m_hFont)
	{
		DrawSolid(hString, hDest, x, y, justify, SETRGB(255,255,255));
	}
}

// Draw a string with word wrap
void CLTGUIFont::DrawFormat(HSTRING hString, HSURFACE hDest, int x, int y, int nWidth)
{
	if (!m_pClientDE || !hString)
	{
		return;
	}

	// Draw with the bitmap font
	if (m_bBitmap && m_pCoolFont)
	{
		m_pCoolFont->DrawFormat(m_pClientDE->GetStringData(hString), hDest, x, y, nWidth);
	}

	// An engine font is always solid
	if (!m_bBitmap && m_hFont)
	{
		DrawSolidFormat(hString, hDest, x, y, nWidth, SETRGB(255,255,255));
	}
}

// Draw a string in a solid color
void CLTGUIFont::DrawSolid(HSTRING hString, HSURFACE hDest, int x, int y, int justify, HDECOLOR color)
{
	if (!m_pClientDE || !hString)
	{
		return;
	}

	// Draw with the bitmap font
	if (m_bBitmap && m_pCoolFont)
	{
		m_pCoolFont->DrawSolid(m_pClientDE->GetStringData(hString), hDest, x, y, justify, color);
	}

	// Draw with the engine font
	if (!m_bBitmap && m_hFont)
	{
		// Get the dimensions of the surface
		DDWORD dwSurfWidth=0;
		DDWORD dwSurfHeight=0;
		m_pClientDE->GetSurfaceDims(hDest, &dwSurfWidth, &dwSurfHeight);

		// Adjust the position for the justification
		DRect destRect;
		if (justify == CF_JUSTIFY_CENTER)
		{
			destRect.left=x-(GetTextExtents(hString).x/2);
		}
		else if (justify == CF_JUSTIFY_RIGHT)
		{
			destRect.left=x-GetTextExtents(hString).x;
		}
		else
		{
			destRect.left=x;
		}
		destRect.top=y;
		destRect.right=dwSurfWidth-1;
		destRect.bottom=dwSurfHeight-1;

		HDECOLOR hBackColor=m_pClientDE->SetupColor1(0.0f, 0.0f, 0.0f, DFALSE);
		m_pClientDE->DrawStringToSurface(hDest, m_hFont, hString, &destRect, color, hBackColor);
	}
}

// Draw a string in a solid color with word wrap
void CLTGUIFont::DrawSolidFormat(HSTRING hString, HSURFACE hDest, int x, int y, int nWidth, HDECOLOR color)
{
	if (!m_pClientDE || !hString)
	{
		return;
	}

	// Draw with the bitmap font
	if (m_bBitmap && m_pCoolFont)
	{
		m_pCoolFont->DrawSolidFormat(m_pClientDE->GetStringData(hString), hDest, x, y, nWidth, color);
	}

	// Draw with the engine font
	if (!m_bBitmap && m_hFont)
	{
		// Get the dimensions of the surface
		DDWORD dwSurfWidth=0;
		DDWORD dwSurfHeight=0;
		m_pClientDE->GetSurfaceDims(hDest, &dwSurfWidth, &dwSurfHeight);

		// Do not draw past the edge of the surface
		if (x+nWidth >= (int)dwSurfWidth)
		{
			nWidth=dwSurfWidth-x-1;
		}

		int nCurX=x;
		int nCurY=y;

		char *pStart=m_pClientDE->GetStringData(hString);
		char *pString=pStart;

		while (*pString)
		{
			if (s_bWrapUseSpaces)
			{
				// Find the next space
				while (*pString && *pString != ' ')
				{
					pString=(char *)_mbsinc((unsigned char *)pString);
				}

				// Include the space in this word
				if (*pString == ' ')
				{
					pString=(char *)_mbsinc((unsigned char *)pString);
				}
			}
			else
			{
				// Move to the next character
				pString=(char *)_mbsinc((unsigned char *)pString);

				// Characters that cannot start a line
				char *invalidLineStart[10]={ ".", ")", "]", "\"", ",", "?", "!", ";", ":", "/" };

				char *pNext=(char *)_mbsinc((unsigned char *)pString);

				DBOOL bBreak;
				do
				{
					bBreak=DTRUE;

					int i;
					for (i=0; i < 10; i++)
					{
						if (*pNext == *invalidLineStart[i])
						{
							pString=(char *)_mbsinc((unsigned char *)pNext);
							if (*pString)
							{
								bBreak=DFALSE;
								pNext=(char *)_mbsinc((unsigned char *)pString);
							}
							break;
						}
					}
				} while (!bBreak);
			}

			if (pString != pStart)
			{
				// Copy the word
				int nLength=pString-pStart;
				char *pWord=new char[nLength+1];
				memcpy(pWord, pStart, nLength);
				pWord[nLength]='\0';

				HSTRING hWord=m_pClientDE->CreateString(pWord);

				DIntPt size=GetTextExtents(hWord);

				// Go to the next line
				// RETAIL: 0x10093ae0 adds the operands in this order (664
				// bytes). The prebuilt LTGUIMgr.lib adds them in the other
				// order (663 bytes).
				if (nCurX+size.x > x+nWidth)
				{
					nCurX=x;
					nCurY+=GetHeight();
				}

				DrawSolid(hWord, hDest, nCurX, nCurY, CF_JUSTIFY_LEFT, color);

				nCurX+=size.x;

				m_pClientDE->FreeString(hWord);
				delete []pWord;
			}

			pStart=pString;
		}
	}
}

// Returns the height and width of a text string
DIntPt CLTGUIFont::GetTextExtents(HSTRING hString)
{
	DIntPt pt;
	pt.x=0;
	pt.y=0;

	if (!m_pClientDE || !hString)
	{
		return pt;
	}

	if (m_bBitmap && m_pCoolFont)
	{
		pt=m_pCoolFont->GetTextExtents(m_pClientDE->GetStringData(hString));
	}
	else if (!m_bBitmap && m_hFont)
	{
		m_pClientDE->GetStringDimensions(m_hFont, hString, &pt.x, &pt.y);
	}

	return pt;
}

// Returns the height and width of a text string with word wrap
DIntPt CLTGUIFont::GetTextExtentsFormat(HSTRING hString, int nWidth)
{
	DIntPt pt;
	pt.x=0;
	pt.y=0;

	if (!m_pClientDE || !hString)
	{
		return pt;
	}

	if (m_bBitmap && m_pCoolFont)
	{
		pt=m_pCoolFont->GetTextExtentsFormat(m_pClientDE->GetStringData(hString), nWidth);
	}

	if (!m_bBitmap && m_hFont)
	{
		int nCurX=0;
		int nCurY=0;

		char *pStart=m_pClientDE->GetStringData(hString);
		char *pString=pStart;

		while (*pString)
		{
			if (s_bWrapUseSpaces)
			{
				// Find the next space
				while (*pString && *pString != ' ')
				{
					pString=(char *)_mbsinc((unsigned char *)pString);
				}

				// Include the space in this word
				if (*pString == ' ')
				{
					pString=(char *)_mbsinc((unsigned char *)pString);
				}
			}
			else
			{
				// Move to the next character
				pString=(char *)_mbsinc((unsigned char *)pString);

				// Characters that cannot start a line
				char *invalidLineStart[10]={ ".", ")", "]", "\"", ",", "?", "!", ";", ":", "/" };

				char *pNext=(char *)_mbsinc((unsigned char *)pString);

				DBOOL bBreak;
				do
				{
					bBreak=DTRUE;

					int i;
					for (i=0; i < 10; i++)
					{
						if (*pNext == *invalidLineStart[i])
						{
							pString=(char *)_mbsinc((unsigned char *)pNext);
							if (*pString)
							{
								bBreak=DFALSE;
								pNext=(char *)_mbsinc((unsigned char *)pString);
							}
							break;
						}
					}
				} while (!bBreak);
			}

			if (pString != pStart)
			{
				// Copy the word
				int nLength=pString-pStart;
				char *pWord=new char[nLength+1];
				memcpy(pWord, pStart, nLength);
				pWord[nLength]='\0';

				HSTRING hWord=m_pClientDE->CreateString(pWord);

				DIntPt size=GetTextExtents(hWord);

				// Go to the next line
				if (nCurX+size.x > nWidth)
				{
					nCurX=0;
					nCurY+=GetHeight();
				}

				nCurX+=size.x;

				if (pt.x <= nCurX)
				{
					pt.x=nCurX;
				}

				m_pClientDE->FreeString(hWord);
				delete []pWord;
			}

			pStart=pString;
		}

		pt.y=nCurY+GetHeight();
	}

	return pt;
}

// Returns the height of the font
int CLTGUIFont::GetHeight()
{
	if (m_bBitmap && m_pCoolFont)
	{
		return m_pCoolFont->GetHeight();
	}
	else if (!m_bBitmap && m_hFont)
	{
		return m_nFontHeight;
	}

	return 0;
}
