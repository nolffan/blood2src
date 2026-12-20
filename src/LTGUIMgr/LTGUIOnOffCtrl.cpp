// LTGUIOnOffCtrl.cpp: implementation of the CLTGUIOnOffCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIOnOffCtrl::CLTGUIOnOffCtrl()
{
	m_bOn=DFALSE;
}

CLTGUIOnOffCtrl::~CLTGUIOnOffCtrl()
{
	Destroy();
}

// Create the control
// pClientDE		  - Pointer to the client interface.
// hString			  - Handle of a string to copy the text from for the control.
// pFont			  - The font to use for rendering the strings.
// nRightColumnOffset - The number of pixels from the left edge that the on/off text is
// pbValue			  - Value to store the on/off status in when UpdateData is called
DBOOL CLTGUIOnOffCtrl::Create ( CClientDE *pClientDE, HSTRING hString, CLTGUIFont *pFont,
								int nRightColumnOffset, DBOOL *pbValue)
{
	if (!CLTGUIColumnTextCtrl::Create(pClientDE, 0, pFont, DNULL))
	{
		return DFALSE;
	}

	// Add the column for the description text.  The text is right
	// justified to the on/off text.
	AddColumn(hString, nRightColumnOffset-25, CF_JUSTIFY_RIGHT);

	// Add a column for spacing
	HSTRING hEmpty=m_pClientDE->CreateString(" ");
	AddColumn(hEmpty, 25, CF_JUSTIFY_LEFT);

	// Add the column for the on/off text
	AddColumn(hEmpty, 25, CF_JUSTIFY_LEFT);

	m_pClientDE->FreeString(hEmpty);

	m_pbValue=pbValue;

	SetOn(DFALSE);

	return DTRUE;
}

// Update data
void CLTGUIOnOffCtrl::UpdateData(DBOOL bSaveAndValidate)
{
	if ( !m_pbValue )
	{
		return;
	}

	if ( bSaveAndValidate )
	{
		*m_pbValue=m_bOn;
	}
	else
	{
		SetOn(*m_pbValue);
	}
}

// Sets the on/off status
void CLTGUIOnOffCtrl::SetOn(DBOOL bOn)
{
	m_bOn=bOn;

	// Set the on/off text
	if ( bOn )
	{
		SetString(2, m_pClientDE->CreateString("ON"));
	}
	else
	{
		SetString(2, m_pClientDE->CreateString("OFF"));
	}
}
