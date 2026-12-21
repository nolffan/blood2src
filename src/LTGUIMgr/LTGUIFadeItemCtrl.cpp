// LTGUIFadeItemCtrl.cpp: implementation of the CLTGUIFadeItemCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIFadeItemCtrl::CLTGUIFadeItemCtrl()
{
	m_pSurfArray=DNULL;
	m_hDisabledSurf=DNULL;

	m_nSurfaces=0;
	m_fLastSelTime=0.0f;

	m_dwWidth=0;
	m_dwHeight=0;

	m_pCommandHandler=DNULL;
	m_dwFadeTime=300;
}

CLTGUIFadeItemCtrl::~CLTGUIFadeItemCtrl()
{
	Destroy();
}

// Create the control
// pClientDE	- Pointer to the client interface
// dwCommandID	- The command ID which is sent when "enter" is pressed.
// pSurfArray	- An array of surfaces.  The first surface is the selected surface and the last
//                is the non-selected surface.  The inbetween surfaces are used for fading when the
//				  selection changes.
// bOwnSurfaces - Set this to TRUE if you wish the control to destroy the surfaces.
// pMessageCtrl - control which receives messages when the "enter" key is pressed
DBOOL CLTGUIFadeItemCtrl::Create ( CClientDE *pClientDE, DDWORD dwCommandID, HSURFACE *pSurfArray, int nSurfaces,
								   HSURFACE hDisabledSurf, DBOOL bOwnSurfaces, CLTGUICommandHandler *pCommandHandler )
{
	m_pClientDE=pClientDE;
	m_dwCommandID=dwCommandID;
	m_hDisabledSurf=hDisabledSurf;

	// Retail bug: bOwnSurfaces is not copied to m_bOwnSurfaces, and the
	// constructor does not set m_bOwnSurfaces. Destroy() thus reads a value
	// that is not initialized.
#ifdef BLOOD2SRC_MODERN
	m_bOwnSurfaces=bOwnSurfaces;	// B-B01 (docs/MODERN.md)
#endif

	// Copy the surfaces
	m_pSurfArray=new HSURFACE[nSurfaces];
	memcpy(m_pSurfArray, pSurfArray, sizeof(HSURFACE)*nSurfaces);
	m_nSurfaces=nSurfaces;

	// Find the largest width and height of the surfaces
	DDWORD dwWidth=0;
	DDWORD dwHeight=0;

	int i;
	for (i=0; i < m_nSurfaces; i++)
	{
		m_pClientDE->GetSurfaceDims(m_pSurfArray[i], &dwWidth, &dwHeight);
		m_dwWidth=m_dwWidth > dwWidth ? m_dwWidth : dwWidth;
		m_dwHeight=m_dwHeight > dwHeight ? m_dwHeight : dwHeight;
	}

	if (m_hDisabledSurf)
	{
		m_pClientDE->GetSurfaceDims(m_hDisabledSurf, &dwWidth, &dwHeight);
		m_dwWidth=m_dwWidth > dwWidth ? m_dwWidth : dwWidth;
		m_dwHeight=m_dwHeight > dwHeight ? m_dwHeight : dwHeight;
	}

	m_pCommandHandler=pCommandHandler;

	m_bCreated=DTRUE;

	return DTRUE;
}

// Destroys the control
void CLTGUIFadeItemCtrl::Destroy ( )
{
	if ( m_pSurfArray )
	{
		// Delete the surfaces if this control owns them
		if ( m_bOwnSurfaces )
		{
			int i;
			for (i=0; i < m_nSurfaces; i++)
			{
				m_pClientDE->DeleteSurface(m_pSurfArray[i]);
				m_pSurfArray[i]=DNULL;
			}

			if (m_hDisabledSurf)
			{
				m_pClientDE->DeleteSurface(m_hDisabledSurf);
				m_hDisabledSurf=DNULL;
			}
		}

		// Delete the array
		delete []m_pSurfArray;
		m_pSurfArray=DNULL;
		m_nSurfaces=0;
	}

	m_bCreated=DFALSE;
}

// Render the control
void CLTGUIFadeItemCtrl::Render ( HSURFACE hDestSurf )
{
	HSURFACE hSurf;

	// Use the disabled surface if the control is disabled
	if ( !IsEnabled() )
	{
		hSurf=m_hDisabledSurf;

		// Use the last surface if there is not a disabled surface
		if ( !hSurf )
		{
			hSurf=m_pSurfArray[m_nSurfaces-1];
		}
	}
	else
	{
		if ( IsSelected() )
		{
			// Use the first surface if the control is selected
			hSurf=m_pSurfArray[0];
		}
		else
		{
			// Calculate the fade percentage
			float fPercent=(m_pClientDE->GetTime()-m_fLastSelTime)/(m_dwFadeTime*0.001f);

			if ( fPercent > 1.0f )
			{
				hSurf=m_pSurfArray[m_nSurfaces-1];
			}
			else
			{
				// Find the surface for this percentage
				hSurf=m_pSurfArray[(int)((m_nSurfaces-1)*fPercent)];
			}
		}
	}

	// Draw the surface
	HDECOLOR hTransColor=m_pClientDE->SetupColor1(1.0f, 0.0f, 1.0f, DFALSE);

	m_pClientDE->DrawSurfaceToSurfaceTransparent(hDestSurf, hSurf, DNULL, GetPos().x, GetPos().y, hTransColor);
}

// Commonly used keyboard messages
void CLTGUIFadeItemCtrl::OnEnter ( )
{
	if (m_pCommandHandler)
	{
		m_pCommandHandler->SendCommand(m_dwCommandID, 0, 0);
	}
}

// The selection for this control has changed
void CLTGUIFadeItemCtrl::OnSelChange()
{
	if ( !IsSelected() )
	{
		m_fLastSelTime=m_pClientDE->GetTime();
	}
}
