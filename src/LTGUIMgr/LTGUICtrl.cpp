// LTGUICtrl.cpp: implementation of the CLTGUICtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

DBOOL CLTGUICtrl::s_bShiftState=DFALSE;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUICtrl::CLTGUICtrl()
{
	m_pClientDE=DNULL;
	m_bSelected=DFALSE;
	m_bCreated=DFALSE;

	m_pos.x=0;
	m_pos.y=0;
	m_bEnabled=DTRUE;
}

CLTGUICtrl::~CLTGUICtrl()
{

}

// Reset the animation of the control if it has one
void CLTGUICtrl::ResetAnimation()
{

}

// Destruction
void CLTGUICtrl::Destroy()
{

}

// Handles a key press.  Returns FALSE if the key was not processed through this method.
DBOOL CLTGUICtrl::HandleKeyDown(int key, int rep)
{
	return DFALSE;
}

void CLTGUICtrl::OnLeft()
{

}

void CLTGUICtrl::OnRight()
{

}

void CLTGUICtrl::OnUp()
{

}

void CLTGUICtrl::OnDown()
{

}

void CLTGUICtrl::OnEnter()
{

}

// Select a control
void CLTGUICtrl::Select(DBOOL bSelected)
{
	if (m_bSelected != bSelected)
	{
		m_bSelected=bSelected;
		OnSelChange();
	}
}

// Handle a command
void CLTGUICtrl::OnCommand(DDWORD dwCommandID)
{

}

// Update data
void CLTGUICtrl::UpdateData(DBOOL bSaveAndValidate)
{

}
