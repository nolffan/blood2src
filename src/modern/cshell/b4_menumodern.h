// ----------------------------------------------------------------------- //
//
// MODULE  : b4_menumodern.h
//
// PURPOSE : B-4 (docs/MODERN.md): the "Modern" page of the Options menu.
//           It sets the console variables of the modern build. It is
//           Blood II's form of shogosrc's src/modern/cshell/
//           m9_displaymenu.h, made with Blood II's own menu controls (each
//           line is a CLTGUITextItemCtrl that cycles its values, as the
//           Display page does).
//
//           Line                Console variable(s)        Item
//           window mode         windowed, WindowMode       M-6
//           field of view       FieldOfView                B-3
//           cinematics          RestrictCinematicsTo4x3    B-3
//           anisotropic filter  Anisotropic                M-8
//           trilinear filter    Trilinear                  M-8
//           antialiasing        Antialiasing               M-21
//           gamma               Gamma                      M-26
//           frame rate limit    FramerateLimit             M-10
//           vertical sync       VSync                      M-20
//           HUD scale           HUDScale                   B-11 (M-22)
//           menu scale          MenuScale                  B-11 (M-22)
//           pad look speed      PadLookSpeed               B-5
//           pad look y axis     PadInvertY                 B-5
//
//           The page writes the values when it closes, with "+" (the
//           engine keeps them in autoexec.cfg). When the window mode or
//           the antialiasing changes, the renderer starts again in the
//           same mode (it reads them only when it starts), as the Display
//           page does. Only d3d9.ren (M-21) has antialiasing.
//
//           MenuOptions.cpp defines B4_MENU_IMPLEMENTATION before it
//           includes this file, and so holds the code. MainMenus.h
//           includes it for the class.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B4_MENUMODERN_H__
#define __B4_MENUMODERN_H__

#include "MenuBase.h"

// The menu id and the command of the line on the Options page.
#define MENU_ID_B4_MODERN		64
#define MENU_CMD_B4_MODERN		306

#define B4_MAX_SETTINGS			13
#define B4_MAX_VALUES			12

struct B4Setting
{
	char	*pLabel;					// the text in front of the value
	char	*pVar;						// the console variable (DNULL: window mode)
	float	fDefault;					// the value when there is no variable
	int		nValues;
	float	aValues[B4_MAX_VALUES];
	char	*aNames[B4_MAX_VALUES];
};

class CB4MenuModern : public CMenuBase
{
public:
	CB4MenuModern();

	// Build the menu
	void	Build();

	// Reads the values when the page opens; writes them when it closes
	void	OnFocus(DBOOL bFocus);

protected:
	DDWORD	OnCommand(DDWORD dwCommand, DDWORD dwParam1, DDWORD dwParam2)	{ return 0; }

	void	AddSetting(char *pLabel, char *pVar, float fDefault);
	void	AddValue(float fValue, char *pName);

	// The index of the value that the console variables hold now
	int		GetValueIndex(int nSetting);

	// Writes the value of a setting. Returns TRUE if the value changed.
	DBOOL	SetValueIndex(int nSetting, int nIndex);

protected:
	B4Setting	m_settings[B4_MAX_SETTINGS];
	int			m_nSettings;
	int			m_nIndex[B4_MAX_SETTINGS];		// the selected values (the controls write them)
};

#endif // __B4_MENUMODERN_H__

// The code: outside the guard above, because MainMenus.h includes this
// file before MenuOptions.cpp includes it again for the code.
#if defined(B4_MENU_IMPLEMENTATION) && !defined(__B4_MENUMODERN_IMPL__)
#define __B4_MENUMODERN_IMPL__

#include <stdio.h>
#include <string.h>
#include <memory.h>
#include "MainMenus.h"

// The setting of the window mode: 0 full screen, 1 window, 2 borderless
// window ("windowed" and "WindowMode", M-6).
#define B4_SETTING_WINDOW		0

static float B4_GetConsoleFloat(CClientDE *pClientDE, char *pName, float fDefault)
{
	HCONSOLEVAR hVar = pClientDE->GetConsoleVar(pName);
	if (!hVar) return fDefault;

	return pClientDE->GetVarValueFloat(hVar);
}

CB4MenuModern::CB4MenuModern()
{
	memset(m_settings, 0, sizeof(m_settings));
	memset(m_nIndex, 0, sizeof(m_nIndex));
	m_nSettings = 0;
}

void CB4MenuModern::AddSetting(char *pLabel, char *pVar, float fDefault)
{
	if (m_nSettings >= B4_MAX_SETTINGS) return;

	B4Setting *pSetting = &m_settings[m_nSettings++];
	pSetting->pLabel = pLabel;
	pSetting->pVar = pVar;
	pSetting->fDefault = fDefault;
	pSetting->nValues = 0;
}

void CB4MenuModern::AddValue(float fValue, char *pName)
{
	if (m_nSettings == 0) return;

	B4Setting *pSetting = &m_settings[m_nSettings - 1];
	if (pSetting->nValues >= B4_MAX_VALUES) return;

	pSetting->aValues[pSetting->nValues] = fValue;
	pSetting->aNames[pSetting->nValues] = pName;
	pSetting->nValues++;
}

void CB4MenuModern::Build()
{
	// Make sure to call the base class
	CMenuBase::Build();

	CreateTitle("interface\\mainmenus\\options.pcx", IDS_MENU_TITLE_OPTIONS, m_pMainMenus->GetTitlePos());
	SetOptionPos(m_pMainMenus->GetOptionsPos());
	SetItemSpacing(0);
	SetScrollWrap(DFALSE);

	// The settings, in the order of the page.
	m_nSettings = 0;

	AddSetting("Window mode", DNULL, 0.0f);
	AddValue(0.0f, "full screen");
	AddValue(1.0f, "window");
	AddValue(2.0f, "borderless window");

	AddSetting("Field of view", "FieldOfView", 90.0f);
	AddValue(75.0f, "75");
	AddValue(80.0f, "80");
	AddValue(85.0f, "85");
	AddValue(90.0f, "90");
	AddValue(95.0f, "95");
	AddValue(100.0f, "100");
	AddValue(105.0f, "105");
	AddValue(110.0f, "110");
	AddValue(115.0f, "115");
	AddValue(120.0f, "120");

	AddSetting("Cinematics", "RestrictCinematicsTo4x3", 0.0f);
	AddValue(0.0f, "widescreen");
	AddValue(1.0f, "4:3");

	AddSetting("Anisotropic filter", "Anisotropic", 0.0f);
	AddValue(0.0f, "off");
	AddValue(2.0f, "2x");
	AddValue(4.0f, "4x");
	AddValue(8.0f, "8x");
	AddValue(16.0f, "16x");

	AddSetting("Trilinear filter", "Trilinear", 0.0f);
	AddValue(0.0f, "off");
	AddValue(1.0f, "on");

	// M-21: multisample antialiasing (d3d9.ren). The renderer reads it
	// when it starts: a change starts it again (OnFocus).
	AddSetting("Antialiasing", "Antialiasing", 0.0f);
	AddValue(0.0f, "off");
	AddValue(2.0f, "2x");
	AddValue(4.0f, "4x");
	AddValue(8.0f, "8x");

	// M-26: the gamma of d3d9.ren. 100 is no change (retail).
	AddSetting("Gamma", "Gamma", 100.0f);
	AddValue(60.0f, "60");
	AddValue(80.0f, "80");
	AddValue(90.0f, "90");
	AddValue(100.0f, "100 (normal)");
	AddValue(110.0f, "110");
	AddValue(120.0f, "120");
	AddValue(130.0f, "130");
	AddValue(140.0f, "140");
	AddValue(160.0f, "160");
	AddValue(180.0f, "180");
	AddValue(200.0f, "200");
	AddValue(250.0f, "250");

	AddSetting("Frame rate limit", "FramerateLimit", 240.0f);
	AddValue(0.0f, "none");
	AddValue(60.0f, "60");
	AddValue(120.0f, "120");
	AddValue(144.0f, "144");
	AddValue(240.0f, "240");

	// M-20: vertical sync (full screen). Off: the frame rate is not held
	// to the refresh rate of the display.
	AddSetting("Vertical sync", "VSync", 0.0f);
	AddValue(0.0f, "off");
	AddValue(1.0f, "on");

	// B-11 (M-22): the size of the HUD and of the menus. 0 is automatic
	// (the height of the screen / 480), 1 the retail size.
	AddSetting("HUD scale", "HUDScale", 0.0f);
	AddValue(0.0f, "auto");
	AddValue(1.0f, "1 (retail)");
	AddValue(1.5f, "1.5");
	AddValue(2.0f, "2");
	AddValue(2.5f, "2.5");
	AddValue(3.0f, "3");
	AddValue(4.0f, "4");

	AddSetting("Menu scale", "MenuScale", 0.0f);
	AddValue(0.0f, "auto");
	AddValue(1.0f, "1 (retail)");
	AddValue(1.5f, "1.5");
	AddValue(2.0f, "2");
	AddValue(2.5f, "2.5");
	AddValue(3.0f, "3");
	AddValue(4.0f, "4");

	AddSetting("Pad look speed", "PadLookSpeed", 1.0f);
	AddValue(0.25f, "0.25");
	AddValue(0.5f, "0.5");
	AddValue(0.75f, "0.75");
	AddValue(1.0f, "1");
	AddValue(1.5f, "1.5");
	AddValue(2.0f, "2");
	AddValue(3.0f, "3");

	AddSetting("Pad look up and down", "PadInvertY", 0.0f);
	AddValue(0.0f, "normal");
	AddValue(1.0f, "inverted");

	// One control for each setting: it cycles "<label>: <value>".
	for (int i = 0; i < m_nSettings; i++)
	{
		CLTGUITextItemCtrl *pCtrl = AddTextItemOption(DNULL, 0, m_pMainMenus->GetSmallFont(), 1, DTRUE, &m_nIndex[i]);
		if (!pCtrl) return;

		for (int n = 0; n < m_settings[i].nValues; n++)
		{
			char szText[128];
			sprintf(szText, "%s: %s", m_settings[i].pLabel, m_settings[i].aNames[n]);

			HSTRING hText = m_pClientDE->CreateString(szText);
			pCtrl->AddString(hText);
			m_pClientDE->FreeString(hText);
		}

		m_nIndex[i] = GetValueIndex(i);
	}

	UpdateData(DFALSE);
}

int CB4MenuModern::GetValueIndex(int nSetting)
{
	B4Setting *pSetting = &m_settings[nSetting];
	float fValue;

	if (nSetting == B4_SETTING_WINDOW)
	{
		fValue = 0.0f;
		if ((int)B4_GetConsoleFloat(m_pClientDE, "windowed", 0.0f) == 1)
		{
			fValue = ((int)B4_GetConsoleFloat(m_pClientDE, "WindowMode", 1.0f) == 2) ? 2.0f : 1.0f;
		}
	}
	else
	{
		fValue = B4_GetConsoleFloat(m_pClientDE, pSetting->pVar, pSetting->fDefault);

		// M-26: the renderer reads a gamma below 10 as a factor (retail's
		// autoexec.cfg has 1.0).
		if (strcmp(pSetting->pVar, "Gamma") == 0 && fValue < 10.0f)
			fValue = (fValue > 0.0f) ? fValue * 100.0f : 100.0f;
	}

	// The value in the list, or the nearest one below it.
	int nIndex = 0;
	for (int i = 0; i < pSetting->nValues; i++)
	{
		if (pSetting->aValues[i] <= fValue + 0.001f) nIndex = i;
	}

	return nIndex;
}

DBOOL CB4MenuModern::SetValueIndex(int nSetting, int nIndex)
{
	B4Setting *pSetting = &m_settings[nSetting];
	char szCmd[128];

	if (nIndex < 0 || nIndex >= pSetting->nValues) return DFALSE;
	if (nIndex == GetValueIndex(nSetting)) return DFALSE;

	float fValue = pSetting->aValues[nIndex];

	if (nSetting == B4_SETTING_WINDOW)
	{
		sprintf(szCmd, "+windowed %d", fValue != 0.0f ? 1 : 0);
		m_pClientDE->RunConsoleString(szCmd);
		sprintf(szCmd, "+WindowMode %d", fValue == 2.0f ? 2 : 1);
		m_pClientDE->RunConsoleString(szCmd);
	}
	else
	{
		sprintf(szCmd, "+%s %g", pSetting->pVar, fValue);
		m_pClientDE->RunConsoleString(szCmd);
	}

	return DTRUE;
}

void CB4MenuModern::OnFocus(DBOOL bFocus)
{
	if (bFocus)
	{
		// The values that the console variables hold now
		for (int i = 0; i < m_nSettings; i++)
		{
			m_nIndex[i] = GetValueIndex(i);
		}
		UpdateData(DFALSE);
		return;
	}

	UpdateData(DTRUE);

	DBOOL bResetRenderer = DFALSE;
	for (int i = 0; i < m_nSettings; i++)
	{
		if (SetValueIndex(i, m_nIndex[i]) &&
			(i == B4_SETTING_WINDOW || strcmp(m_settings[i].pVar, "Antialiasing") == 0))
		{
			bResetRenderer = DTRUE;
		}
	}

	if (bResetRenderer)
	{
		// The renderer reads the window mode and the antialiasing when it
		// starts: start it again in the same mode.
		RMode mode;
		memset(&mode, 0, sizeof(RMode));
		if (m_pClientDE->GetRenderMode(&mode) == LT_OK)
		{
			m_pClientDE->SetRenderMode(&mode);
		}
	}
}

#endif // B4_MENU_IMPLEMENTATION
