// LTGUIColumnTextCtrl.cpp: implementation of the CLTGUIColumnTextCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIColumnTextCtrl::CLTGUIColumnTextCtrl()
{
	m_dwCommandID		= 0;
	m_pFont				= DNULL;
	m_dwWidth			= 0;
	m_dwHeight			= 0;
	m_pCommandHandler	= DNULL;
}

CLTGUIColumnTextCtrl::~CLTGUIColumnTextCtrl()
{
	Destroy();
}

// Create the control
DBOOL CLTGUIColumnTextCtrl::Create ( CClientDE *pClientDE, DDWORD dwCommandID, CLTGUIFont *pFont,
									 CLTGUICommandHandler *pCommandHandler )
{
	m_pClientDE=pClientDE;
	m_dwCommandID=dwCommandID;
	m_pCommandHandler=pCommandHandler;

	SetFont(pFont);

	return DTRUE;
}

// Destroys the control
void CLTGUIColumnTextCtrl::Destroy ( )
{
	RemoveAllColumns();
}

// Adds a column to the control
// RETAIL: 0x10095630 (285 bytes). The release's prebuilt
// LTGUIMgr.lib was compiled with an older Dynarray.h. Its copy is 301 bytes.
DBOOL CLTGUIColumnTextCtrl::AddColumn(HSTRING hString, int nWidth, short nJustify)
{
	if (!hString)
	{
		return DFALSE;
	}

	LTGUIColumn *pColumn=new LTGUIColumn;

	pColumn->m_nWidth=nWidth;
	pColumn->m_hString=m_pClientDE->CopyString(hString);
	pColumn->m_nJustify=nJustify;

	m_columnArray.Add(pColumn);

	return DTRUE;
}

DBOOL CLTGUIColumnTextCtrl::AddColumn(int messageCode, int nWidth, short nJustify)
{
	if (!messageCode)
	{
		return DFALSE;
	}

	HSTRING hString=m_pClientDE->FormatString(messageCode);
	DBOOL bResult=AddColumn(hString, nWidth, nJustify);
	m_pClientDE->FreeString(hString);

	return bResult;
}

// RETAIL: this function is not in CShell.dll (the linker removed it).
// Gets a string at a specific column index.  This returns a copy (new handle).
HSTRING CLTGUIColumnTextCtrl::GetString(int nColumnIndex)
{
	return m_pClientDE->CopyString(m_columnArray[nColumnIndex]->m_hString);
}

// Sets a string for a column.  This copies the string from hString to an internal string.
void CLTGUIColumnTextCtrl::SetString(int nColumnIndex, HSTRING hNewString)
{
	m_pClientDE->FreeString(m_columnArray[nColumnIndex]->m_hString);
	m_columnArray[nColumnIndex]->m_hString=m_pClientDE->CopyString(hNewString);
}

void CLTGUIColumnTextCtrl::SetString(int nColumnIndex, int messageCode)
{
	if (!messageCode)
	{
		return;
	}

	HSTRING hString=m_pClientDE->FormatString(messageCode);
	SetString(nColumnIndex, hString);
	m_pClientDE->FreeString(hString);
}

// Removes a column
// RETAIL: 0x10095830 (269 bytes). The release's prebuilt
// LTGUIMgr.lib was compiled with an older Dynarray.h. Its copy is 273 bytes.
void CLTGUIColumnTextCtrl::RemoveColumn(int nIndex)
{
	LTGUIColumn *pColumn=m_columnArray[nIndex];
	if (pColumn)
	{
		if (pColumn->m_hString)
		{
			m_pClientDE->FreeString(pColumn->m_hString);
			pColumn->m_hString=DNULL;
		}

		delete pColumn;
	}

	m_columnArray.Remove(nIndex);
}

// Removes all of the columns
void CLTGUIColumnTextCtrl::RemoveAllColumns()
{
	while (m_columnArray.GetSize() > 0)
	{
		RemoveColumn(0);
	}
}

// Render the control
void CLTGUIColumnTextCtrl::Render ( HSURFACE hDestSurf )
{
	if (!m_pFont)
	{
		return;
	}

	HDECOLOR color=GetCurrentColor();

	int x=m_pos.x;
	int i;
	for (i=0; i < (int)m_columnArray.GetSize(); i++)
	{
		LTGUIColumn *pColumn=m_columnArray[i];
		int y=m_pos.y;

		int nJustify=pColumn->m_nJustify;
		int nX=x;
		if (nJustify == CF_JUSTIFY_RIGHT)
		{
			nX=pColumn->m_nWidth+x;
		}

		m_pFont->DrawSolid(pColumn->m_hString, hDestSurf, nX, y, nJustify, color);

		x+=m_columnArray[i]->m_nWidth;
	}
}

// Set the font
void CLTGUIColumnTextCtrl::SetFont ( CLTGUIFont *pFont )
{
	m_pFont=pFont;

	if (pFont)
	{
		m_dwHeight=m_pFont->GetHeight();
	}
	else
	{
		m_dwHeight=0;
	}

	m_dwWidth=0;
	int i;
	for (i=0; i < (int)m_columnArray.GetSize(); i++)
	{
		m_dwWidth+=m_columnArray[i]->m_nWidth;
	}
}

// Handle the Enter key being pressed
void CLTGUIColumnTextCtrl::OnEnter ( )
{
	if (m_pCommandHandler)
	{
		m_pCommandHandler->SendCommand(m_dwCommandID, 0, 0);
	}
}

// The selection for this control has changed
void CLTGUIColumnTextCtrl::OnSelChange()
{
	if (!IsSelected())
	{
		StartFade();
	}
}
