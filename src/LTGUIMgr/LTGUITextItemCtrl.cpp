// LTGUITextItemCtrl.cpp: implementation of the CLTGUITextItemCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUITextItemCtrl::CLTGUITextItemCtrl()
{
	m_pCommandHandler	= DNULL;
	m_dwCommandID		= 0;
	m_dwWidth			= 0;
	m_dwHeight			= 0;
	m_nSelIndex			= 0;
}

CLTGUITextItemCtrl::~CLTGUITextItemCtrl()
{
	Destroy();
}

// Create the control
DBOOL CLTGUITextItemCtrl::Create ( CClientDE *pClientDE, DDWORD dwCommandID, HSTRING hText, CLTGUIFont *pFontArray,
								   int nNumFonts, DBOOL bDrawSolid, CLTGUICommandHandler *pCommandHandler, int *pnValue)
{
	m_pClientDE=pClientDE;
	m_dwCommandID=dwCommandID;
	m_pCommandHandler=pCommandHandler;

	// Add the initial string
	if ( hText )
	{
		AddString(hText);
	}

	// Set the font
	if ( !SetFont(pFontArray, nNumFonts, bDrawSolid) )
	{
		RemoveAll();
		return DFALSE;
	}

	m_pnValue=pnValue;

	return DTRUE;
}

// Destroys the control
void CLTGUITextItemCtrl::Destroy ( )
{
	RemoveAll();
}

// Update data
void CLTGUITextItemCtrl::UpdateData(DBOOL bSaveAndValidate)
{
	if (m_pnValue)
	{
		if (bSaveAndValidate)
		{
			*m_pnValue=m_nSelIndex;
		}
		else
		{
			SetSelIndex(*m_pnValue);
		}
	}
}

// Add more strings to the control.  These are cycled when OnLeft() and OnRight() are called
// RETAIL: 0x10095080 (232 bytes). The release's prebuilt
// LTGUIMgr.lib was compiled with an older Dynarray.h. Its copy is 253 bytes.
void CLTGUITextItemCtrl::AddString(HSTRING hString)
{
	if (!hString || !m_pClientDE)
	{
		return;
	}

	HSTRING hText=m_pClientDE->CopyString(hString);
	m_stringArray.Add(hText);
}

void CLTGUITextItemCtrl::AddString(int messageCode)
{
	if (!m_pClientDE)
	{
		return;
	}

	HSTRING hString=m_pClientDE->FormatString(messageCode);
	AddString(hString);
	m_pClientDE->FreeString(hString);
}

// Return a string at a specific index
HSTRING CLTGUITextItemCtrl::GetString(int nIndex)
{
	return m_stringArray[nIndex];
}

// Remove a string at a specific index
// RETAIL: 0x100951c0 (246 bytes). The release's prebuilt
// LTGUIMgr.lib was compiled with an older Dynarray.h. Its copy is 257 bytes.
void CLTGUITextItemCtrl::RemoveString(int nIndex)
{
	if (m_pClientDE)
	{
		m_pClientDE->FreeString(m_stringArray[nIndex]);
	}
	m_stringArray.Remove(nIndex);
}

// Remove all strings
void CLTGUITextItemCtrl::RemoveAll()
{
	while (m_stringArray.GetSize() > 0)
	{
		RemoveString(0);
	}
}

// Sets the currently selected index
void CLTGUITextItemCtrl::SetSelIndex(int nIndex)
{
	m_nSelIndex=nIndex;
}

// Set the font
DBOOL CLTGUITextItemCtrl::SetFont ( CLTGUIFont *pFontArray, int nNumFonts, DBOOL bDrawSolid )
{
	if ( !pFontArray || nNumFonts <= 0 )
	{
		return DFALSE;
	}

	m_pFontArray=pFontArray;

	// Calculate the size of the control
	if (m_stringArray.GetSize() > 0)
	{
		DIntPt size=m_pFontArray->GetTextExtents(m_stringArray[m_nSelIndex]);
		m_dwWidth=size.x;
		m_dwHeight=size.y;
	}
	else
	{
		m_dwWidth=0;
		m_dwHeight=m_pFontArray->GetHeight();
	}

	m_nNumFonts=nNumFonts;
	m_bDrawSolid=bDrawSolid;

	return DTRUE;
}

// Render the control
void CLTGUITextItemCtrl::Render ( HSURFACE hDestSurf )
{
	if ( !m_pFontArray || m_stringArray.GetSize() == 0 )
	{
		return;
	}

	if (m_bDrawSolid)
	{
		HDECOLOR color=GetCurrentColor();
		m_pFontArray->DrawSolid(m_stringArray[m_nSelIndex], hDestSurf, m_pos.x, m_pos.y, CF_JUSTIFY_LEFT, color);
		return;
	}

	int nFontIndex;
	if (!IsEnabled())
	{
		// The last font is the disabled font
		nFontIndex=m_nNumFonts-1;
	}
	else
	{
		int nFonts=m_nNumFonts-2;
		if (nFonts < 0)
		{
			nFonts=0;
		}
		nFontIndex=(int)(GetCurrentFadePercentage()*nFonts);
	}

	m_pFontArray[nFontIndex].Draw(m_stringArray[m_nSelIndex], hDestSurf, m_pos.x, m_pos.y, CF_JUSTIFY_LEFT);
}

// Handle the Enter key being pressed
void CLTGUITextItemCtrl::OnEnter ( )
{
	if (m_pCommandHandler)
	{
		m_pCommandHandler->SendCommand(m_dwCommandID, 0, 0);
	}
}

// Left was pressed
void CLTGUITextItemCtrl::OnLeft ( )
{
	if ( m_stringArray.GetSize() == 0 )
	{
		return;
	}

	m_nSelIndex--;
	if ( m_nSelIndex < 0 )
	{
		m_nSelIndex=m_stringArray.GetSize()-1;
	}
}

// Right was pressed
void CLTGUITextItemCtrl::OnRight ( )
{
	if ( m_stringArray.GetSize() == 0 )
	{
		return;
	}

	m_nSelIndex++;
	if ( m_nSelIndex >= (int)m_stringArray.GetSize() )
	{
		m_nSelIndex=0;
	}
}

// The selection for this control has changed
void CLTGUITextItemCtrl::OnSelChange()
{
	if (!IsSelected())
	{
		StartFade();
	}
}
