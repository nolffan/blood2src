// LTGUISliderCtrl.cpp: implementation of the CLTGUISliderCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

// RETAIL: VC5 breaks ties (here: which operand of an addition it loads
// first) by the count of declarations in the translation unit. The
// retail object came from a translation unit with more declarations than
// this file has (the prebuilt LTGUIMgr.lib's copy did not). These unused
// declarations stand in for them; they make no code or data. With them,
// RenderSliderBar (0x10095d70) and OnRight (0x10095eb0) are retail's.
extern int blood2src_pad1, blood2src_pad2, blood2src_pad3, blood2src_pad4,
	blood2src_pad5, blood2src_pad6, blood2src_pad7, blood2src_pad8,
	blood2src_pad9, blood2src_pad10, blood2src_pad11, blood2src_pad12,
	blood2src_pad13, blood2src_pad14, blood2src_pad15, blood2src_pad16,
	blood2src_pad17, blood2src_pad18, blood2src_pad19, blood2src_pad20,
	blood2src_pad21, blood2src_pad22, blood2src_pad23, blood2src_pad24,
	blood2src_pad25, blood2src_pad26, blood2src_pad27, blood2src_pad28,
	blood2src_pad29, blood2src_pad30, blood2src_pad31, blood2src_pad32,
	blood2src_pad33, blood2src_pad34, blood2src_pad35, blood2src_pad36,
	blood2src_pad37, blood2src_pad38, blood2src_pad39, blood2src_pad40,
	blood2src_pad41, blood2src_pad42, blood2src_pad43, blood2src_pad44,
	blood2src_pad45, blood2src_pad46, blood2src_pad47, blood2src_pad48,
	blood2src_pad49, blood2src_pad50, blood2src_pad51, blood2src_pad52,
	blood2src_pad53, blood2src_pad54, blood2src_pad55, blood2src_pad56,
	blood2src_pad57, blood2src_pad58, blood2src_pad59;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUISliderCtrl::CLTGUISliderCtrl()
{
	m_pFont=DNULL;

	m_dwWidth=0;
	m_dwHeight=0;

	m_hBarSurf=DNULL;
	m_hTabSurf=DNULL;

	m_nMinSlider=0;

	m_nSliderPos=0;


	m_hText=DNULL;
	m_nSliderOffset=0;

	m_nAlignment=CF_JUSTIFY_LEFT;
	m_nMaxSlider=100;
	m_nSliderIncrement=10;
}

CLTGUISliderCtrl::~CLTGUISliderCtrl()
{
	Destroy();
}

// Create the control
// pClientDE	 - Pointer to the client interface.
// hText		 - Text to display to the left of the slider bar
// pFont		 - The font to use for rendering the strings.
// nSliderOffset - The number of pixels that the slider is from the left position.  This lets you line
//				   up sliders that have different text strings.
// hBarSurf		 - The surface representing the "slider bar"
// hTabSurf		 - The surface representing the slider tab which moves over the bar
// pnValue		 - Pointer to the value to store the position in when UpdateData is called
DBOOL CLTGUISliderCtrl::Create ( CClientDE *pClientDE, HSTRING hText, CLTGUIFont *pFont, int nSliderOffset,
								 HSURFACE hBarSurf, HSURFACE hTabSurf, int *pnValue)
{
	m_pClientDE=pClientDE;
	m_hBarSurf=hBarSurf;
	m_hTabSurf=hTabSurf;
	m_nSliderOffset=nSliderOffset;
	m_pnValue=pnValue;

	if ( !pClientDE || !hBarSurf || !hTabSurf )
	{
		return DFALSE;
	}

	// Calculate the width and height of the control
	DDWORD dwBarWidth=0;
	DDWORD dwBarHeight=0;
	m_pClientDE->GetSurfaceDims(hBarSurf, &dwBarWidth, &dwBarHeight);

	m_dwWidth=dwBarWidth+nSliderOffset;
	m_dwHeight=dwBarHeight;

	SetFont(pFont);
	SetText(hText);

	return DTRUE;
}

// Destroys the control
void CLTGUISliderCtrl::Destroy ( )
{
	if ( m_hText && m_pClientDE )
	{
		m_pClientDE->FreeString(m_hText);
		m_hText=DNULL;
	}
}

// Update data
void CLTGUISliderCtrl::UpdateData(DBOOL bSaveAndValidate)
{
	if ( !m_pnValue )
	{
		return;
	}

	if ( bSaveAndValidate )
	{
		*m_pnValue=m_nSliderPos;
	}
	else
	{
		SetSliderPos(*m_pnValue);
	}
}

// Sets the min and max of the slider bar
void CLTGUISliderCtrl::SetSliderRange(int nMin, int nMax)
{
	m_nMinSlider=nMin;
	m_nMaxSlider=nMax;

	// Make sure that the position is in the new range
	SetSliderPos(m_nSliderPos);
}

// Sets the position of the slider bar
void CLTGUISliderCtrl::SetSliderPos(int nPos)
{
	m_nSliderPos=nPos;

	if ( m_nSliderPos > m_nMaxSlider )
	{
		m_nSliderPos=m_nMaxSlider;
	}
	if ( m_nSliderPos < m_nMinSlider )
	{
		m_nSliderPos=m_nMinSlider;
	}
}

// Sets the text for the slider bar
void CLTGUISliderCtrl::SetText(HSTRING hString)
{
	if ( m_hText && m_pClientDE )
	{
		m_pClientDE->FreeString(m_hText);
		m_hText=DNULL;
	}

	if ( hString && m_pClientDE )
	{
		m_hText=m_pClientDE->CopyString(hString);
	}
}

void CLTGUISliderCtrl::SetText(int messageCode)
{
	HSTRING hString=m_pClientDE->FormatString(messageCode);
	SetText(hString);
	m_pClientDE->FreeString(hString);
}

// Render the control
void CLTGUISliderCtrl::Render ( HSURFACE hDestSurf )
{
	// Render the text
	RenderSliderText(hDestSurf);

	// Render the slider bar
	RenderSliderBar(hDestSurf);
}

// Render the slider text
void CLTGUISliderCtrl::RenderSliderText(HSURFACE hDestSurf)
{
	HDECOLOR color=GetCurrentColor();

	if ( !m_pFont || !m_hText )
	{
		return;
	}

	int x=m_pos.x;
	int y=m_pos.y;

	if ( m_nAlignment == CF_JUSTIFY_RIGHT )
	{
		x=m_nSliderOffset+m_pos.x-25;
	}

	m_pFont->DrawSolid(m_hText, hDestSurf, x, y, m_nAlignment, color);
}

// Render the slider bar
void CLTGUISliderCtrl::RenderSliderBar(HSURFACE hDestSurf)
{
	if ( !m_hBarSurf || !m_hTabSurf )
	{
		return;
	}

	HDECOLOR hTransColor=m_pClientDE->SetupColor1(1.0f, 0.0f, 1.0f, DFALSE);

	// Draw the bar
	m_pClientDE->DrawSurfaceToSurfaceTransparent(hDestSurf, m_hBarSurf, DNULL, m_pos.x+m_nSliderOffset,
												 m_pos.y, hTransColor);

	// Get the dimensions of the surfaces
	DDWORD dwBarWidth=0;
	DDWORD dwBarHeight=0;
	DDWORD dwTabWidth=0;
	DDWORD dwTabHeight=0;
	m_pClientDE->GetSurfaceDims(m_hBarSurf, &dwBarWidth, &dwBarHeight);
	m_pClientDE->GetSurfaceDims(m_hTabSurf, &dwTabWidth, &dwTabHeight);

	// Calculate the position of the tab
	float fPercent=(float)(m_nSliderPos-m_nMinSlider)/(m_nMaxSlider-m_nMinSlider);
	int x=(int)(fPercent*(int)(dwBarWidth-dwTabWidth-10))+m_pos.x+m_nSliderOffset+5;

	// Draw the tab
	m_pClientDE->DrawSurfaceToSurfaceTransparent(hDestSurf, m_hTabSurf, DNULL, x, m_pos.y, hTransColor);
}

// Set the font
void CLTGUISliderCtrl::SetFont ( CLTGUIFont *pFont )
{
	m_pFont=pFont;
}

// Handle left and right presses
void CLTGUISliderCtrl::OnLeft()
{
	int nPos=m_nSliderPos-m_nSliderIncrement;
	if ( nPos < m_nMinSlider )
	{
		nPos=m_nMinSlider;
	}
	SetSliderPos(nPos);
}

void CLTGUISliderCtrl::OnRight()
{
	int nPos=m_nSliderPos+m_nSliderIncrement;
	if ( nPos > m_nMaxSlider )
	{
		nPos=m_nMaxSlider;
	}
	SetSliderPos(nPos);
}

// The selection for this control has changed
void CLTGUISliderCtrl::OnSelChange()
{
	if ( !IsSelected() )
	{
		StartFade();
	}
}
