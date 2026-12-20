// LTGUIMessageBox.cpp: implementation of the CLTGUIMessageBox class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIMessageBox::CLTGUIMessageBox()
{
	m_pFont=DNULL;
	m_hText=DNULL;
	m_pClientDE=DNULL;
	m_pCommandHandler=DNULL;
	m_hBackgroundSurf=DNULL;
	m_textColor=SETRGB(255,255,255);
}

CLTGUIMessageBox::~CLTGUIMessageBox()
{
	Destroy();
}

// Create the message box
DBOOL CLTGUIMessageBox::Create(CClientDE *pClientDE, char *lpszBackground, CLTGUIFont *pFont, HSTRING hText, CLTGUICommandHandler *pCommandHandler)
{
	if (!pClientDE)
	{
		return DFALSE;
	}
	if (!lpszBackground)
	{
		return DFALSE;
	}

	m_pClientDE=pClientDE;

	// Load the background surface
	m_hBackgroundSurf=m_pClientDE->CreateSurfaceFromBitmap(lpszBackground);
	if (!m_hBackgroundSurf)
	{
		return DFALSE;
	}

	m_pFont=pFont;

	// Set the text
	SetText(hText);

	m_pCommandHandler=pCommandHandler;

	return DTRUE;
}

// Destroy the message box
void CLTGUIMessageBox::Destroy()
{
	if (m_pClientDE && m_hBackgroundSurf)
	{
		m_pClientDE->DeleteSurface(m_hBackgroundSurf);
		m_hBackgroundSurf=DNULL;
	}

	if (m_hText && m_pClientDE)
	{
		m_pClientDE->FreeString(m_hText);
		m_hText=DNULL;
	}

	m_pCommandHandler=DNULL;
	m_pFont=DNULL;

	m_keyBindings.SetSize(0);

	m_pClientDE=DNULL;
}

// Render the message box
void CLTGUIMessageBox::Render(HSURFACE hDestSurf, int xPos, int yPos)
{
	if (!m_pClientDE || !m_hBackgroundSurf)
	{
		return;
	}

	// Get the dimensions of the screen
	DDWORD dwScreenWidth=0;
	DDWORD dwScreenHeight=0;
	m_pClientDE->GetSurfaceDims(hDestSurf, &dwScreenWidth, &dwScreenHeight);

	if (xPos == LTGUI_MB_CENTER)
	{
		xPos=(dwScreenWidth/2)-(GetWidth()/2);
	}

	if (yPos == LTGUI_MB_CENTER)
	{
		yPos=(dwScreenHeight/2)-(GetHeight()/2);
	}

	// Draw the background
	HDECOLOR hTransColor=m_pClientDE->SetupColor1(1.0f, 0.0f, 1.0f, DFALSE);
	m_pClientDE->DrawSurfaceToSurfaceTransparent(hDestSurf, m_hBackgroundSurf, DNULL, xPos, yPos, hTransColor);

	// Draw the text
	if (m_pFont && m_hText)
	{
		int nWidth=GetWidth()-40;

		DIntPt size=m_pFont->GetTextExtentsFormat(m_hText, nWidth);

		int x=(GetWidth()/2)-(size.x/2)+xPos;
		int y=(GetHeight()/2)-(size.y/2)+yPos;

		y+=-10;

		m_pFont->DrawSolidFormat(m_hText, hDestSurf, x, y, nWidth, m_textColor);
	}
}

// Set the text for the message box
void CLTGUIMessageBox::SetText(HSTRING hText)
{
	if (!m_pClientDE)
	{
		return;
	}

	if (m_hText)
	{
		m_pClientDE->FreeString(m_hText);
		m_hText=DNULL;
	}

	if (hText)
	{
		m_hText=m_pClientDE->CopyString(hText);
	}
}

// Add a key and tie it to a message
// RETAIL: 0x10093550 inlines retail's CMoArray::Insert (Dynarray.h), which
// increments m_nElements before it writes the new element. The prebuilt
// LTGUIMgr.lib has an older Insert (258 bytes, not 230).
void CLTGUIMessageBox::AddKey(int nVKeyCode, DDWORD dwMessageID)
{
	LTGUIKeyMessage keyMessage;
	keyMessage.m_nVKeyCode=nVKeyCode;
	keyMessage.m_dwMessageID=dwMessageID;

	m_keyBindings.Add(keyMessage);
}

// Returns the width of the message box
int CLTGUIMessageBox::GetWidth()
{
	DDWORD dwWidth=0;
	DDWORD dwHeight=0;

	if (m_hBackgroundSurf)
	{
		m_pClientDE->GetSurfaceDims(m_hBackgroundSurf, &dwWidth, &dwHeight);
		return dwWidth;
	}
	else
	{
		return 0;
	}
}

// Returns the height of the message box
int CLTGUIMessageBox::GetHeight()
{
	DDWORD dwWidth=0;
	DDWORD dwHeight=0;

	if (m_hBackgroundSurf)
	{
		m_pClientDE->GetSurfaceDims(m_hBackgroundSurf, &dwWidth, &dwHeight);
		return dwHeight;
	}
	else
	{
		return 0;
	}
}

// Process a key message
DBOOL CLTGUIMessageBox::HandleKeyDown(int key, int rep)
{
	unsigned int i;
	for (i=0; i < m_keyBindings.GetSize(); i++)
	{
		if (m_keyBindings[i].m_nVKeyCode == key && m_pCommandHandler)
		{
			// Send the message
			m_pCommandHandler->SendCommand(m_keyBindings[i].m_dwMessageID, 0, 0);
			return DTRUE;
		}
	}

	return DFALSE;
}
