//*****************************************************************//
//*****		Project:	Cool Font System
//*****		File:		CoolFont.cpp
//*****************************************************************//
//
// Reconstructed for blood2src from the retail CShell.dll and the
// release's prebuilt LTGUIMgr.lib. No later version of this file is
// known (nolfsrc's LTGUIMgr has no CoolFont), so this source comes from
// the binaries only.
//
// A font is one bitmap that holds the characters '!' to '~' in one
// row. XLocs[] holds the X position of each character in the bitmap and
// XWidths[] holds its width. A space is half the font height wide. In
// the formatted functions, '|' starts a new line and '~' is a gap of two
// font heights.
//
//*****************************************************************//

#include "CoolFont.h"

// The prebuilt object has the types of stdio.h (fpos_t, va_list). Keep
// this include: without it, the compiler gives other base and index
// registers to the string addresses in the Draw functions.
#include <stdio.h>
#include <string.h>

//*****************************************************************//

CoolFont::CoolFont()
{
	client = DNULL;
	font = DNULL;
	rect.left = rect.top = rect.right = rect.bottom = 0;

	height = 0;
	effects = 0;

	// The retail code sets the rectangle a second time. These stores go
	// through a pointer: the compiler keeps the first stores only when
	// they do.
	DRect *pRect = &rect;
	pRect->left = 0;
	pRect = &rect;
	pRect->top = 0;
	pRect->right = 0;
	pRect->bottom = 0;

	memset(XLocs, 0, sizeof(XLocs));
	memset(XWidths, 0, sizeof(XWidths));
}

//*****************************************************************//

char CoolFont::Init(CClientDE *pClient, char *szFile)
{
	client = pClient;
	font = client->CreateSurfaceFromBitmap(szFile);
	transColor = client->SetupColor1(1.0f, 0.0f, 1.0f, DFALSE);
	return 1;
}

//*****************************************************************//

void CoolFont::Free()
{
	if(font)
	{
		client->DeleteSurface(font);
		font = DNULL;
	}
	client = DNULL;
}

//*****************************************************************//

void CoolFont::Draw(const char *szString, HSURFACE hDest, short x, short y, short justify)
{
	short	j = 0;
	short	i = 0;
	short	width = 0;
	short	tempX = x;
	char	c;

	// Get the width of the string for the justification
	if(justify)
	{
		while(szString[i])
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(c == -1)
					width += height >> 1;
				else
					width += XWidths[c];
			}
		}
	}

	switch(justify)
	{
		case CF_JUSTIFY_LEFT:
			break;

		case CF_JUSTIFY_CENTER:
			width >>= 1;
			tempX = x - width;
			break;

		case CF_JUSTIFY_RIGHT:
			tempX = x - width;
			break;
	}

	while(szString[j])
	{
		c = szString[j++] - '!';

		if((c >= -1) && (c <= 93))
		{
			if(c == -1)
				tempX += height >> 1;
			else
			{
				rect.left = XLocs[c];
				rect.right = XLocs[c + 1];
				client->DrawSurfaceToSurfaceTransparent(hDest, font, &rect, tempX, y, transColor);
				tempX += XWidths[c];
			}
		}
	}
}

//*****************************************************************//
// SHP (10/1/1998)

DIntPt CoolFont::GetTextExtents(const char *szString)
{
	short	i = 0;
	short	width = 0;
	char	c;

	while(szString[i])
	{
		c = szString[i++] - '!';

		if((c >= -1) && (c <= 93))
		{
			if(c == -1)
				width += height >> 1;
			else
				width += XWidths[c];
		}
	}

	DIntPt pt;
	pt.x = width;
	pt.y = height;
	return pt;
}

//*****************************************************************//
// SHP (10/1/1998)

DIntPt CoolFont::GetTextExtentsFormat(const char *szString, short width)
{
	int		nMaxWidth, nMaxHeight;
	short	tempX = 0, tempY = 0;
	short	lines[25];
	short	curLine = 0;
	short	i = 0, lineWidth = 0, lastSpace = 0;
	char	c;

	memset(lines, 0, sizeof(lines));
	nMaxWidth = 0;
	nMaxHeight = 0;

	// Find the places to break the lines
	if(width)
	{
		while(szString[i])
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(c == -1)
				{
					lineWidth += height >> 1;
					lastSpace = i - 1;
				}
				else if(c == 91)
					lineWidth = 0;
				else if(c == 93)
					lineWidth += height << 1;
				else
					lineWidth += XWidths[c];

				if(lineWidth > width)
				{
					lineWidth = 0;
					lines[curLine++] = lastSpace;
					i = lastSpace + 1;
				}
			}
		}
	}

	i = 0;
	curLine = 0;

	while(szString[i])
	{
		c = szString[i++] - '!';

		if((c >= -1) && (c <= 93))
		{
			if(width && lines[curLine] && (lines[curLine] == i - 1))
			{
				tempX = 0;
				tempY += height;
				curLine++;
			}
			else if(c == -1)
				tempX += height >> 1;
			else if(c == 91)
			{
				tempY += height;
				tempX = 0;
			}
			else if(c == 93)
				tempX += height << 1;
			else
			{
				rect.left = XLocs[c];
				rect.right = XLocs[c + 1];

				if(nMaxWidth <= tempX + rect.right - rect.left)
					nMaxWidth = tempX + rect.right - rect.left;
				if(nMaxHeight <= tempY + (rect.bottom - rect.top))
					nMaxHeight = tempY + (rect.bottom - rect.top);

				tempX += XWidths[c];
			}
		}
	}

	DIntPt pt;
	pt.x = nMaxWidth;
	pt.y = nMaxHeight;
	return pt;
}

//*****************************************************************//

void CoolFont::DrawFormat(const char *szString, HSURFACE hDest, short x, short y, short width)
{
	short	tempX = x, tempY = y;
	short	lines[25];
	short	curLine = 0;
	short	i = 0, lineWidth = 0, lastSpace = 0;
	char	c;

	// RETAIL: 0x10092930 has this test. The prebuilt LTGUIMgr.lib does
	// not have it.
	if(width < 0)
		return;

	memset(lines, 0, sizeof(lines));

	// Find the places to break the lines
	if(width)
	{
		while(szString[i])
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(c == -1)
				{
					lineWidth += height >> 1;
					lastSpace = i - 1;
				}
				else if(c == 91)
					lineWidth = 0;
				else if(c == 93)
					lineWidth += height << 1;
				else
					lineWidth += XWidths[c];

				if(lineWidth > width)
				{
					lineWidth = 0;
					lines[curLine++] = lastSpace;
					i = lastSpace + 1;
				}
			}
		}
	}

	i = 0;
	curLine = 0;

	while(szString[i])
	{
		c = szString[i++] - '!';

		if((c >= -1) && (c <= 93))
		{
			if(width && lines[curLine] && (lines[curLine] == i - 1))
			{
				tempY += height;
				tempX = x;
				curLine++;
			}
			else if(c == -1)
				tempX += height >> 1;
			else if(c == 91)
			{
				tempY += height;
				tempX = x;
			}
			else if(c == 93)
				tempX += height << 1;
			else
			{
				rect.left = XLocs[c];
				rect.right = XLocs[c + 1];
				client->DrawSurfaceToSurfaceTransparent(hDest, font, &rect, tempX, tempY, transColor);
				tempX += XWidths[c];
			}
		}
	}
}

//*****************************************************************//

void CoolFont::DrawFormatTimed(const char *szString, HSURFACE hDest, short x, short y, short width, DFLOAT ratio, DBOOL fromStart)
{
	short	tempX = x, tempY = y;
	short	i = 0, lineWidth = 0, lastSpace = 0;
	short	curLine = 0;
	short	j, length;
	char	c;

	// RETAIL: 0x10092b10 has this test. The prebuilt LTGUIMgr.lib does
	// not have it.
	if(width < 0)
		return;

	short	lines[25];
	memset(lines, 0, sizeof(lines));

	// Find the places to break the lines
	if(width)
	{
		while(szString[i])
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(c == -1)
				{
					lineWidth += height >> 1;
					lastSpace = i - 1;
				}
				else if(c == 91)
					lineWidth = 0;
				else if(c == 93)
					lineWidth += height << 1;
				else
					lineWidth += XWidths[c];

				if(lineWidth > width)
				{
					lineWidth = 0;
					lines[curLine++] = lastSpace;
					i = lastSpace + 1;
				}
			}
		}
	}

	i = 0;
	curLine = 0;
	length = strlen(szString);

	if(fromStart)
	{
		// Draw the first part of the string
		j = (short)(length * ratio);

		while(i < j)
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(width && lines[curLine] && (lines[curLine] == i - 1))
				{
					tempY += height;
					tempX = x;
					curLine++;
				}
				else if(c == -1)
					tempX += height >> 1;
				else if(c == 91)
				{
					tempY += height;
					tempX = x;
				}
				else if(c == 93)
					tempX += height << 1;
				else
				{
					rect.left = XLocs[c];
					rect.right = XLocs[c + 1];
					client->DrawSurfaceToSurfaceTransparent(hDest, font, &rect, tempX, tempY, transColor);
					tempX += XWidths[c];
				}
			}
		}
	}
	else
	{
		// Draw the last part of the string
		j = (short)(length * ratio);

		while(i < length)
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(width && lines[curLine] && (lines[curLine] == i - 1))
				{
					tempY += height;
					tempX = x;
					curLine++;
				}
				else if(c == -1)
					tempX += height >> 1;
				else if(c == 91)
				{
					tempY += height;
					tempX = x;
				}
				else if(c == 93)
					tempX += height << 1;
				else
				{
					rect.left = XLocs[c];
					rect.right = XLocs[c + 1];
					if(i >= j)
						client->DrawSurfaceToSurfaceTransparent(hDest, font, &rect, tempX, tempY, transColor);
					tempX += XWidths[c];
				}
			}
		}
	}
}

//*****************************************************************//

void CoolFont::DrawSolid(const char *szString, HSURFACE hDest, short x, short y, short justify, HDECOLOR color)
{
	short	j = 0;
	short	tempX = x;
	short	i = 0;
	short	width = 0;
	char	c;

	// Get the width of the string for the justification
	if(justify)
	{
		while(szString[i])
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(c == -1)
					width += height >> 1;
				else
					width += XWidths[c];
			}
		}
	}

	switch(justify)
	{
		case CF_JUSTIFY_LEFT:
			break;

		case CF_JUSTIFY_CENTER:
			width >>= 1;
			tempX = x - width;
			break;

		case CF_JUSTIFY_RIGHT:
			tempX = x - width;
			break;
	}

	while(szString[j])
	{
		c = szString[j++] - '!';

		if((c >= -1) && (c <= 93))
		{
			if(c == -1)
				tempX += height >> 1;
			else
			{
				rect.left = XLocs[c];
				rect.right = XLocs[c + 1];
				client->DrawSurfaceSolidColor(hDest, font, &rect, tempX, y, transColor, color);
				tempX += XWidths[c];
			}
		}
	}
}

//*****************************************************************//

void CoolFont::DrawSolidFormat(const char *szString, HSURFACE hDest, short x, short y, short width, HDECOLOR color)
{
	short	tempX = x, tempY = y;
	short	lines[25];
	short	curLine = 0;
	short	i = 0, lineWidth = 0, lastSpace = 0;
	char	c;

	memset(lines, 0, sizeof(lines));

	// RETAIL: 0x10092f10 has this test. The prebuilt LTGUIMgr.lib does
	// not have it.
	if(width < 0)
		return;

	// Find the places to break the lines
	if(width)
	{
		while(szString[i])
		{
			c = szString[i++] - '!';

			if((c >= -1) && (c <= 93))
			{
				if(c == -1)
				{
					lineWidth += height >> 1;
					lastSpace = i - 1;
				}
				else if(c == 91)
					lineWidth = 0;
				else if(c == 93)
					lineWidth += height << 1;
				else
					lineWidth += XWidths[c];

				if(lineWidth > width)
				{
					lineWidth = 0;
					lines[curLine++] = lastSpace;
					i = lastSpace + 1;
				}
			}
		}
	}

	i = 0;
	curLine = 0;

	while(szString[i])
	{
		c = szString[i++] - '!';

		if((c >= -1) && (c <= 93))
		{
			if(width && lines[curLine] && (lines[curLine] == i - 1))
			{
				tempY += height;
				tempX = x;
				curLine++;
			}
			else if(c == -1)
				tempX += height >> 1;
			else if(c == 91)
			{
				tempY += height;
				tempX = x;
			}
			else if(c == 93)
				tempX += height << 1;
			else
			{
				rect.left = XLocs[c];
				rect.right = XLocs[c + 1];
				client->DrawSurfaceSolidColor(hDest, font, &rect, tempX, tempY, transColor, color);
				tempX += XWidths[c];
			}
		}
	}
}

//*****************************************************************//

char CoolFont::LoadXLocs(char *szFontCfg)
{
	DStream	*ioStr = DNULL;
	client->OpenFile(szFontCfg, &ioStr);

	if(ioStr)
	{
		ioStr->Read(&height, sizeof(height));
		ioStr->Read(XLocs, sizeof(XLocs));
		ioStr->Release();
	}

	ioStr = DNULL;
	CalcXWidths();
	rect.bottom = height;
	return 1;
}

//*****************************************************************//

char CoolFont::LoadXWidths(char *szFontCfg)
{
	DStream	*ioStr = DNULL;
	client->OpenFile(szFontCfg, &ioStr);

	if(ioStr)
	{
		ioStr->Read(&height, sizeof(height));
		ioStr->Read(XWidths, sizeof(XWidths));
		ioStr->Release();
	}

	ioStr = DNULL;
	CalcXLocs();
	rect.bottom = height;
	return 1;
}

//*****************************************************************//

char CoolFont::CalcAll(short x, short y)
{
	height = y;

	for(short i = 0; i < 94; i++)
		XWidths[i] = x;

	CalcXLocs();
	rect.bottom = height;
	return 1;
}

//*****************************************************************//

char CoolFont::CalcAll()
{
	return 1;
}

//*****************************************************************//

char CoolFont::CalcXLocs()
{
	short	loc = 0;
	XLocs[0] = 0;

	for(short i = 1; i < 95; i++)
	{
		loc += XWidths[i - 1];
		XLocs[i] = loc;
	}

	return 1;
}

//*****************************************************************//

char CoolFont::CalcXWidths()
{
	for(short i = 0; i < 94; i++)
		XWidths[i] = XLocs[i + 1] - XLocs[i];

	return 1;
}

//*****************************************************************//

CoolFontCursor::CoolFontCursor()
{
	x = y = justify = 0;
	sourceC = tempC = destC = 0;
	startTime = totalTime = 0.0f;
}

//*****************************************************************//

void CoolFontCursor::SetColor(char type, float r, float g, float b)
{
	if(type == CF_SOURCE_COLOR)
	{
		sourceR = r;
		sourceG = g;
		sourceB = b;
	}
	else if(type == CF_DEST_COLOR)
	{
		destR = r;
		destG = g;
		destB = b;
	}
}
