// LTGUIListCtrl.cpp: implementation of the CLTGUIListCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIListCtrl::CLTGUIListCtrl()
{
	m_nCurrentIndex			= 0;
	m_nFirstDisplayedItem	= 0;
	m_bScrollWrap			= DTRUE;
	m_bEnableBoxFormat		= DTRUE;
	m_nHeight				= 100;
	m_nItemSpacing			= 10;
}

CLTGUIListCtrl::~CLTGUIListCtrl()
{
	Destroy();
}

// Creation
DBOOL CLTGUIListCtrl::Create(int nHeight)
{
	m_nHeight=nHeight;

	m_bCreated=DTRUE;
	return DTRUE;
}

// Destroy the control
void CLTGUIListCtrl::Destroy()
{
	m_controlArray.SetSize(0);
	m_bCreated=DFALSE;
}

// Render the control
void CLTGUIListCtrl::Render(HSURFACE hDestSurf)
{
	if (m_bEnableBoxFormat)
	{
		// Render the controls in a box from the start index
		DIntPt size;
		int y=m_pos.y;

		unsigned int i;
		for (i=m_nFirstDisplayedItem; i < m_controlArray.GetSize(); i++)
		{
			size.x=m_controlArray[i]->GetWidth();
			size.y=m_controlArray[i]->GetHeight();

			if (y+size.y < m_pos.y+m_nHeight)
			{
				// Keep the position of the control
				DIntPt pos=m_controlArray[i]->GetPos();

				// Render the control at its position in the box
				m_controlArray[i]->SetPos(m_pos.x, y);
				m_controlArray[i]->Render(hDestSurf);

				// Set the position back
				m_controlArray[i]->SetPos(pos);

				y+=size.y+m_nItemSpacing;
			}
			else
			{
				break;
			}
		}
	}
	else
	{
		unsigned int i;
		for (i=0; i < m_controlArray.GetSize(); i++)
		{
			m_controlArray[i]->Render(hDestSurf);
		}
	}
}

// Width/Height calculations
int CLTGUIListCtrl::GetWidth()
{
	int x=0;
	int y=0;

	DIntPt size;

	unsigned int i;
	for (i=0; i < m_controlArray.GetSize(); i++)
	{
		size.x=m_controlArray[i]->GetWidth();
		size.y=m_controlArray[i]->GetHeight();

		if (y+size.y < m_nHeight)
		{
			if (size.x > x)
			{
				x=size.x;
			}
			y+=size.y+m_nItemSpacing;
		}
		else
		{
			return x;
		}
	}
	return x;
}

int CLTGUIListCtrl::GetHeight()
{
	return m_nHeight;
}

// Handle a keypress
DBOOL CLTGUIListCtrl::HandleKeyDown(int key, int rep)
{
	if (CLTGUICtrl::HandleKeyDown(key, rep))
	{
		return DTRUE;
	}

	if (m_nCurrentIndex < (int)m_controlArray.GetSize())
	{
		return m_controlArray[m_nCurrentIndex]->HandleKeyDown(key, rep);
	}

	return DFALSE;
}

void CLTGUIListCtrl::OnUp()
{
	int nNewSel=m_nCurrentIndex;

	int nSel=m_nCurrentIndex-1;
	while (nSel != m_nCurrentIndex)
	{
		if (nSel < 0)
		{
			if (!m_bScrollWrap)
			{
				return;
			}
			if (m_controlArray.GetSize() <= 2)
			{
				return;
			}

			nSel=m_controlArray.GetSize()-1;
		}

		if (m_controlArray[nSel]->IsEnabled())
		{
			nNewSel=nSel;
			break;
		}

		nSel--;
	}

	SelectItem(nNewSel);
}

void CLTGUIListCtrl::OnDown()
{
	int nNewSel=m_nCurrentIndex;

	int nSel=m_nCurrentIndex+1;
	while (nSel != m_nCurrentIndex)
	{
		if (nSel >= (int)m_controlArray.GetSize())
		{
			if (!m_bScrollWrap)
			{
				return;
			}
			if (m_controlArray.GetSize() <= 2)
			{
				return;
			}

			nSel=0;
		}

		if (m_controlArray[nSel]->IsEnabled())
		{
			nNewSel=nSel;
			break;
		}

		nSel++;
	}

	SelectItem(nNewSel);
}

void CLTGUIListCtrl::OnLeft()
{
	if (m_nCurrentIndex < (int)m_controlArray.GetSize())
	{
		m_controlArray[m_nCurrentIndex]->OnLeft();
	}
}

void CLTGUIListCtrl::OnRight()
{
	if (m_nCurrentIndex < (int)m_controlArray.GetSize())
	{
		m_controlArray[m_nCurrentIndex]->OnRight();
	}
}

void CLTGUIListCtrl::OnEnter()
{
	if (m_nCurrentIndex < (int)m_controlArray.GetSize())
	{
		m_controlArray[m_nCurrentIndex]->OnEnter();
	}
}

// Add a control to the array
// RETAIL: 0x100945e0 (217 bytes) has CMoArray::Insert inline. The release's prebuilt
// LTGUIMgr.lib was compiled with an older Dynarray.h. Its copy calls Insert (55 bytes).
int CLTGUIListCtrl::AddControl(CLTGUICtrl *pControl)
{
	m_controlArray.Add(pControl);

	int nIndex=m_controlArray.GetSize()-1;
	if (nIndex == m_nCurrentIndex)
	{
		m_controlArray[m_nCurrentIndex]->Select(DTRUE);
	}

	return nIndex;
}

// Remove a control
// RETAIL: this function is not in CShell.dll (the linker removed it). The
// prebuilt copy (265 bytes) uses the older Dynarray.h.
void CLTGUIListCtrl::RemoveControl(CLTGUICtrl *pControl)
{
	unsigned int i;
	for (i=0; i < m_controlArray.GetSize(); i++)
	{
		if (m_controlArray[i] == pControl)
		{
			m_controlArray.Remove(i);
			return;
		}
	}
}

// RETAIL: 0x100946c0 (225 bytes). The release's prebuilt
// LTGUIMgr.lib was compiled with an older Dynarray.h. Its copy is 236 bytes.
void CLTGUIListCtrl::RemoveControl(int nIndex)
{
	m_controlArray.Remove(nIndex);
}

void CLTGUIListCtrl::RemoveAllControls()
{
	while (GetNum() > 0)
	{
		RemoveControl(0);
	}
}

CLTGUICtrl *CLTGUIListCtrl::GetControl(int nIndex)
{
	return m_controlArray[nIndex];
}

// Select an item
void CLTGUIListCtrl::SelectItem(int nIndex)
{
	// Deselect the current item
	if (m_nCurrentIndex < (int)m_controlArray.GetSize())
	{
		m_controlArray[m_nCurrentIndex]->Select(DFALSE);
	}

	if (m_controlArray.GetSize() == 0)
	{
		m_nFirstDisplayedItem=0;
		m_nCurrentIndex=0;
		return;
	}

	m_nCurrentIndex=nIndex;
	m_controlArray[nIndex]->Select(DTRUE);

	// Scroll up if necessary
	if (m_nCurrentIndex < m_nFirstDisplayedItem)
	{
		while (m_nCurrentIndex < m_nFirstDisplayedItem)
		{
			m_nFirstDisplayedItem--;
		}
		return;
	}

	// Scroll down if necessary
	if (GetLastDisplayedIndex(m_nFirstDisplayedItem) < m_nCurrentIndex)
	{
		while (GetLastDisplayedIndex(m_nFirstDisplayedItem) < m_nCurrentIndex)
		{
			if (m_nFirstDisplayedItem >= (int)m_controlArray.GetSize())
			{
				return;
			}
			m_nFirstDisplayedItem++;
		}
	}
}

// Returns the last displayed index while in box format
int CLTGUIListCtrl::GetLastDisplayedIndex(int nStartIndex)
{
	DIntPt size;
	int y=m_pos.y;

	unsigned int i;
	for (i=nStartIndex; i < m_controlArray.GetSize(); i++)
	{
		size.x=m_controlArray[i]->GetWidth();
		size.y=m_controlArray[i]->GetHeight();

		if (y+size.y < m_pos.y+m_nHeight)
		{
			y+=size.y+m_nItemSpacing;
		}
		else
		{
			return i-1;
		}
	}

	return m_controlArray.GetSize();
}
