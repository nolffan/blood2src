// LTGUIEditCtrl.cpp: implementation of the CLTGUIEditCtrl class.
//
// Reconstructed for blood2src from the retail CShell.dll and the release's
// prebuilt LTGUIMgr.lib, with nolfsrc's later version as a guide.
//////////////////////////////////////////////////////////////////////

#include "LTGUIMgr.h"
#include "VKDefs.h"

// RETAIL: VC5 breaks ties (here: which operand of an addition it loads
// first) by the count of declarations in the translation unit. The
// retail object came from a translation unit with more declarations than
// this file has (the prebuilt LTGUIMgr.lib's copy did not). These unused
// declarations stand in for them; they make no code or data. With them,
// Render (0x10096260) is retail's.
extern int blood2src_pad1, blood2src_pad2, blood2src_pad3, blood2src_pad4,
	blood2src_pad5, blood2src_pad6, blood2src_pad7, blood2src_pad8,
	blood2src_pad9, blood2src_pad10, blood2src_pad11, blood2src_pad12,
	blood2src_pad13, blood2src_pad14, blood2src_pad15, blood2src_pad16,
	blood2src_pad17, blood2src_pad18, blood2src_pad19, blood2src_pad20;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLTGUIEditCtrl::CLTGUIEditCtrl()
{
	m_dwCommandID=0;
	m_nBufferSize=0;
	m_nTextOffset=0;
	m_pFont=DNULL;
	m_lpszString=DNULL;
	m_pStringValue=DNULL;
	m_pCommandHandler=DNULL;
	m_hDescription=DNULL;
	m_nAlignment=CF_JUSTIFY_LEFT;
}

CLTGUIEditCtrl::~CLTGUIEditCtrl()
{
	Destroy();
}

// Create the control
// pClientDE	   - Pointer to the client interface.
// dwCommandID	   - The command ID which is sent when "enter" is pressed.
// hDescription	   - The description of the edit string displayed on the left
// pFont		   - The font to use for rendering the strings.
// nTextOffset	   - The number of pixels that the edit string is offset from the left side of the control.
// nBufferSize	   - The size of the buffer to store the string in.
// pMessageCtrl    - control which receives messages when the "enter" key is pressed.
// pStringValue	   - pointer to the string to be modified in UpdateData.
DBOOL CLTGUIEditCtrl::Create ( CClientDE *pClientDE, DDWORD dwCommandID, HSTRING hDescription, CLTGUIFont *pFont,
							   int nTextOffset, int nBufferSize, CLTGUICommandHandler *pCommandHandler,
							   char *pStringValue )
{
	if ( !pClientDE || !pFont || nBufferSize < 0 )
	{
		return DFALSE;
	}

	m_pClientDE=pClientDE;
	m_dwCommandID=dwCommandID;
	m_nBufferSize=nBufferSize;
	m_pFont=pFont;
	m_pCommandHandler=pCommandHandler;
	m_pStringValue=pStringValue;
	m_nTextOffset=nTextOffset;

	if ( hDescription )
	{
		m_hDescription=m_pClientDE->CopyString(hDescription);
	}

	// Allocate the edit string
	m_lpszString=new char[m_nBufferSize];
	memset(m_lpszString, 0, m_nBufferSize);

	return DTRUE;
}

// Destroys the control
void CLTGUIEditCtrl::Destroy ( )
{
	if ( m_lpszString )
	{
		delete []m_lpszString;
		m_lpszString=DNULL;
	}

	if ( m_hDescription )
	{
		m_pClientDE->FreeString(m_hDescription);
		m_hDescription=DNULL;
	}
}

// Update data
void CLTGUIEditCtrl::UpdateData(DBOOL bSaveAndValidate)
{
	if ( !m_pStringValue )
	{
		return;
	}

	if ( bSaveAndValidate )
	{
		if ( m_lpszString )
		{
			strcpy(m_pStringValue, m_lpszString);
		}
	}
	else
	{
		SetText(m_pStringValue);
	}
}

// Render the control
void CLTGUIEditCtrl::Render ( HSURFACE hDestSurf )
{
	if ( !m_pFont || !m_lpszString )
	{
		return;
	}

	// Get the color for the control
	HDECOLOR color=GetCurrentColor();

	// Draw the description
	if ( m_hDescription )
	{
		int x=m_pos.x;
		int y=m_pos.y;

		if ( m_nAlignment == CF_JUSTIFY_RIGHT )
		{
			x=m_nTextOffset+m_pos.x-25;
		}

		m_pFont->DrawSolid(m_hDescription, hDestSurf, x, y, CF_JUSTIFY_LEFT, color);
	}

	// Draw the edit string
	if ( m_lpszString )
	{
		HSTRING hString=m_pClientDE->CreateString(m_lpszString);

		m_pFont->DrawSolid(hString, hDestSurf, m_pos.x+m_nTextOffset, m_pos.y, CF_JUSTIFY_LEFT, color);
		m_pClientDE->FreeString(hString);
	}
}

// Set the font
void CLTGUIEditCtrl::SetFont ( CLTGUIFont *pFont )
{
	m_pFont=pFont;
}

// Set the text for the edit string
void CLTGUIEditCtrl::SetText(char *lpszText)
{
	if ( lpszText )
	{
		strncpy(m_lpszString, lpszText, m_nBufferSize);
	}
}

// Width/Height calculations
int CLTGUIEditCtrl::GetWidth ( )
{
	if ( !m_pFont || !m_lpszString )
	{
		return 0;
	}

	HSTRING hString=m_pClientDE->CreateString(m_lpszString);
	DIntPt size=m_pFont->GetTextExtents(hString);
	m_pClientDE->FreeString(hString);

	return size.x;
}

int CLTGUIEditCtrl::GetHeight ( )
{
	if ( !m_pFont )
	{
		return 0;
	}

	return m_pFont->GetHeight();
}

// Add a character to the end
void CLTGUIEditCtrl::AddCharacter(char c)
{
	if ( !m_lpszString )
	{
		return;
	}

	// Make sure that there is space for the character
	if ( (int)strlen(m_lpszString)+1 < m_nBufferSize-1 )
	{
		int nLength=strlen(m_lpszString);
		m_lpszString[nLength]=c;
		m_lpszString[nLength+1]='\0';
	}
}

// Remove a character from the end
void CLTGUIEditCtrl::RemoveCharacter()
{
	if ( !m_lpszString )
	{
		return;
	}

	int nIndex=strlen(m_lpszString)-1;
	if ( nIndex >= 0 )
	{
		m_lpszString[nIndex]='\0';
	}
}

// Handles a key press
DBOOL CLTGUIEditCtrl::HandleKeyDown(int key, int rep)
{
	if ( !CLTGUICtrl::HandleKeyDown(key, rep) )
	{
		// Check for the backspace key
		if ( key == VK_BACK )
		{
			RemoveCharacter();
		}
		else if ( AsciiXlate(key) )
		{
			AddCharacter(AsciiXlate(key));
		}
	}

	return DTRUE;
}

// Converts a virtual key message to an ascii character code
char CLTGUIEditCtrl::AsciiXlate(int key)
{
	char ch=0;

	// Letters
	if ( key >= VK_A && key <= VK_Z )
	{
		ch=IsShiftKeyDown() ? key : key+32;
	}
	// Numbers
	else if ( key >= VK_0 && key <= VK_9 )
	{
		ch=IsShiftKeyDown() ? ")!@#$%^&*("[key-VK_0] : key;
	}
	else
	{
		// Other characters
		switch ( key )
		{
		case VK_SPACE:	ch=' '; break;
		case 189:		ch=IsShiftKeyDown() ? '_' : '-'; break;
		case 187:		ch=IsShiftKeyDown() ? '+' : '='; break;
		case 219:		ch=IsShiftKeyDown() ? '{' : '['; break;
		case 221:		ch=IsShiftKeyDown() ? '}' : ']'; break;
		case 220:		ch=IsShiftKeyDown() ? '|' : '\\'; break;
		case 186:		ch=IsShiftKeyDown() ? ':' : ';'; break;
		case 222:		ch=IsShiftKeyDown() ? '"' : '\''; break;
		case 188:		ch=IsShiftKeyDown() ? '<' : ','; break;
		case 190:		ch=IsShiftKeyDown() ? '>' : '.'; break;
		case 191:		ch=IsShiftKeyDown() ? '?' : '/'; break;
		}
	}

	return ch;
}

// Handle the Enter key being pressed
void CLTGUIEditCtrl::OnEnter ( )
{
	if ( m_pCommandHandler )
	{
		m_pCommandHandler->SendCommand(m_dwCommandID, 0, 0);
	}
}

// The selection for this control has changed
void CLTGUIEditCtrl::OnSelChange()
{
	if ( !IsSelected() )
	{
		StartFade();
	}
}
