// LTGUIFadeColorCtrl.cpp: implementation of the CLTGUIFadeColorCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIFadeColorCtrl::CLTGUIFadeColorCtrl()
{
	m_dwFadeTime=300;
	m_selColor=SETRGB(255,255,255);
	m_nonSelColor=SETRGB(128,128,128);
	m_disabledColor=SETRGB(96,96,96);
	m_fStartTime=0.0f;
}

CLTGUIFadeColorCtrl::~CLTGUIFadeColorCtrl()
{

}

// Sets the colors to fade to and from
void CLTGUIFadeColorCtrl::SetColor(HDECOLOR selColor, HDECOLOR nonSelColor, HDECOLOR disabledColor)
{
	m_selColor=selColor;
	m_nonSelColor=nonSelColor;
	m_disabledColor=disabledColor;
}

// Starts the fade animation
void CLTGUIFadeColorCtrl::StartFade()
{
	if (m_pClientDE)
	{
		m_fStartTime=m_pClientDE->GetTime();
	}
}

// Stops the fade animation
void CLTGUIFadeColorCtrl::StopFade()
{
	m_fStartTime=0.0f;
}

// Returns the current fade percentage.  0.0f is selected and 1.0f is non-selected
float CLTGUIFadeColorCtrl::GetCurrentFadePercentage()
{
	// Check to see if fading is disabled
	if (m_dwFadeTime == 0)
	{
		if (m_bSelected)
		{
			return 0.0f;
		}
		else
		{
			return 1.0f;
		}
	}

	// The selected control does not fade
	if (m_bSelected)
	{
		return 0.0f;
	}
	else
	{
		// Calculate the percentage
		float fPercent=(m_pClientDE->GetTime()-m_fStartTime)/(m_dwFadeTime*0.001f);

		if (fPercent > 1.0f)
		{
			return 1.0f;
		}
		return fPercent;
	}
}

// Returns the current color as it is fading
HDECOLOR CLTGUIFadeColorCtrl::GetCurrentColor()
{
	// Use the disabled color if the control is disabled
	if (!m_bEnabled)
	{
		return m_disabledColor;
	}

	float fPercent=GetCurrentFadePercentage();

	// NEAR: 0x10094dc0 (retail and prebuilt are the same) calculates the
	// green term of the selected color before the term of the non-selected
	// color (7 instructions are different: FPU operand and register order).
	// The order of the terms in the source does not change our code.
	return SETRGB((int)((int)GETR(m_selColor)*(1.0f-fPercent) + (int)GETR(m_nonSelColor)*fPercent),
				  (int)((int)GETG(m_selColor)*(1.0f-fPercent) + (int)GETG(m_nonSelColor)*fPercent),
				  (int)((int)GETB(m_selColor)*(1.0f-fPercent) + (int)GETB(m_nonSelColor)*fPercent));
}
