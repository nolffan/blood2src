// ----------------------------------------------------------------------- //
//
// MODULE  : b5_pad.h
//
// PURPOSE : B-5 (docs/MODERN.md): the controller in Blood II's client
//           shell. The engine part is shogosrc's (M-17): an XInput pad is
//           the device ##gamepad (src/engine/client/m17_gamepad.h), and
//           its buttons and the left stick operate the game's commands
//           through bindings. This file adds what the bindings cannot do.
//           It is Blood II's form of shogosrc's src/modern/cshell/
//           m17_pad.h.
//
//           * B5Pad_Init: the engine reads ##gamepad only when the device
//             is enabled ("EnableDevice"; autoexec.cfg keeps it). One
//             time (when the console variable PadLayout is not 1), the
//             default bindings of the pad (below). Then PadLayout is 1,
//             and the changes of the player stay. "PadLayout 0" gives the
//             defaults again at the next start.
//           * B5Pad_GetLook: the look with the right stick, a turn rate,
//             not a position. It has a radial dead zone (PadLookDeadZone,
//             default 0.2), a curve (PadLookCurve, default 2) and a speed
//             (PadLookSpeed, default 1: 3 radians a second across and 2
//             up and down). PadInvertY 1 inverts it. The pitch applies
//             also when mouse look is off.
//           * B5Pad_Update: the menus with the pad. Out of play, the d-pad
//             or the left stick gives the arrow keys (they repeat after
//             0.4 s, then each 0.12 s), A gives Enter, B and Start give
//             Escape. In a yes/no box, A is yes and B is no. In play,
//             Start gives Escape (the menu).
//
//           The client shell reads the pad itself (m17_padread.h, its own
//           copy of the state), thus the menus do not depend on the
//           bindings. LITHTECH_PADTEST (a test pad from a file) applies
//           here too.
//
//           WinUtil.cpp defines B5_PAD_IMPLEMENTATION before it includes
//           this file, and so holds the code (it includes windows.h).
//           BloodClientShell.cpp includes it for the declarations.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B5_PAD_H__
#define __B5_PAD_H__

// The name of the engine's pad device.
#define B5_PAD_DEVICE			"##gamepad"

// The console variables.
#define B5_VAR_LAYOUT			"PadLayout"			// 1: the defaults are set
#define B5_VAR_LOOKSPEED		"PadLookSpeed"		// default 1 (0.1..5)
#define B5_VAR_LOOKDEADZONE		"PadLookDeadZone"	// default 0.2 (0..0.9)
#define B5_VAR_LOOKCURVE		"PadLookCurve"		// default 2 (1..4)
#define B5_VAR_INVERTY			"PadInvertY"		// default 0

// The turn of the right stick at full travel and PadLookSpeed 1, in
// radians a second.
#define B5_YAW_RATE				3.0f
#define B5_PITCH_RATE			2.0f

// What the pad does in B5Pad_Update.
enum
{
	B5PAD_MODE_PLAY,		// Start gives Escape
	B5PAD_MODE_MENU,		// the arrow keys, Enter and Escape
	B5PAD_MODE_YESNO,		// A is yes, B is no
	B5PAD_MODE_SKIP			// a movie or a cutscene (B-13): A gives Space, Start gives Escape
};

// A key that the pad gives: the client shell sends it to its OnKeyDown
// (bDown) or OnKeyUp.
struct B5PadKey
{
	int		nCode;		// the virtual key
	int		bDown;
	int		nRepeat;	// 1 for a repeat of a held key
};

#define B5_MAX_KEYS				16

void B5Pad_Init(CClientDE* pClientDE);
int  B5Pad_Update(int nMode, int nYesKey, int nNoKey, B5PadKey* pKeys);	// a maximum of B5_MAX_KEYS
void B5Pad_GetLook(CClientDE* pClientDE, float* pYaw, float* pPitch);

#endif // __B5_PAD_H__

// The code: outside the guard above, so that a file can include this
// file again for the code.
#if defined(B5_PAD_IMPLEMENTATION) && !defined(__B5_PAD_IMPL__)
#define __B5_PAD_IMPL__

#include <math.h>
#include "..\..\engine\client\m17_padread.h"

namespace
{
	// The default bindings: the left stick moves, the right stick looks
	// (B5Pad_GetLook), and the buttons as in the shooters of today. The
	// stick ranges are 32 percent of the travel from the middle, as
	// shogosrc's (its Joystick menu makes these ranges).
	const char* const c_B5Bindings[] =
	{
		"rangebind \"##gamepad\" \"Left Stick X\" -1000 -320 \"StrafeLeft\" 320 1000 \"StrafeRight\"",
		"rangebind \"##gamepad\" \"Left Stick Y\" -1000 -320 \"Forward\" 320 1000 \"Backward\"",
		"rangebind \"##gamepad\" \"Right Trigger\" 0 0 \"Fire\"",
		"rangebind \"##gamepad\" \"Left Trigger\" 0 0 \"AltFire\"",
		"rangebind \"##gamepad\" \"A Button\" 0 0 \"Jump\"",
		"rangebind \"##gamepad\" \"B Button\" 0 0 \"Duck\"",
		"rangebind \"##gamepad\" \"X Button\" 0 0 \"Open\"",
		"rangebind \"##gamepad\" \"Y Button\" 0 0 \"UseInventory\"",
		"rangebind \"##gamepad\" \"Left Bumper\" 0 0 \"PrevWeapon\"",
		"rangebind \"##gamepad\" \"Right Bumper\" 0 0 \"NextWeapon\"",
		"rangebind \"##gamepad\" \"Back\" 0 0 \"Crosshair\"",
		"rangebind \"##gamepad\" \"Left Stick Click\" 0 0 \"RunLock\"",
		"rangebind \"##gamepad\" \"Right Stick Click\" 0 0 \"TurnAround\"",
		"rangebind \"##gamepad\" \"D-Pad Up\" 0 0 \"Detonate\"",
		"rangebind \"##gamepad\" \"D-Pad Down\" 0 0 \"Grab\"",
		"rangebind \"##gamepad\" \"D-Pad Left\" 0 0 \"InventoryLeft\"",
		"rangebind \"##gamepad\" \"D-Pad Right\" 0 0 \"InventoryRight\"",
		NULL
	};

	// The menu keys, in the order of the bits of g_dwB5Held.
	enum
	{
		B5KEY_UP,
		B5KEY_DOWN,
		B5KEY_LEFT,
		B5KEY_RIGHT,
		B5KEY_A,
		B5KEY_B,
		B5KEY_START,
		B5KEY_COUNT
	};

	const DWORD	B5_REPEAT_FIRST = 400;		// ms
	const DWORD	B5_REPEAT_NEXT	= 120;
	const SHORT	B5_MENU_STICK	= 16384;	// half of the travel

	DWORD		g_dwB5Held = 0;					// the keys held at the last update
	DWORD		g_dwB5Repeat[B5KEY_COUNT];		// the time of the next repeat
	M17PadState	g_B5Pad;						// the state of this frame
	bool		g_bB5Pad = false;				// a pad is connected

	float B5GetVar(CClientDE* pClientDE, const char* pName, float fDefault, float fMin, float fMax)
	{
		HCONSOLEVAR hVar = pClientDE->GetConsoleVar((char*)pName);
		float fValue;

		if (!hVar)
			return fDefault;

		fValue = pClientDE->GetVarValueFloat(hVar);
		if (!(fValue >= fMin && fValue <= fMax))
			return fDefault;

		return fValue;
	}

	// The menu keys that the pad holds now.
	DWORD B5HeldKeys()
	{
		DWORD dwHeld = 0;
		WORD  wB = g_B5Pad.wButtons;

		if ((wB & M17PAD_DPAD_UP) || g_B5Pad.sThumbLY > B5_MENU_STICK)		dwHeld |= 1 << B5KEY_UP;
		if ((wB & M17PAD_DPAD_DOWN) || g_B5Pad.sThumbLY < -B5_MENU_STICK)	dwHeld |= 1 << B5KEY_DOWN;
		if ((wB & M17PAD_DPAD_LEFT) || g_B5Pad.sThumbLX < -B5_MENU_STICK)	dwHeld |= 1 << B5KEY_LEFT;
		if ((wB & M17PAD_DPAD_RIGHT) || g_B5Pad.sThumbLX > B5_MENU_STICK)	dwHeld |= 1 << B5KEY_RIGHT;
		if (wB & M17PAD_A)		dwHeld |= 1 << B5KEY_A;
		if (wB & M17PAD_B)		dwHeld |= 1 << B5KEY_B;
		if (wB & M17PAD_START)	dwHeld |= 1 << B5KEY_START;

		return dwHeld;
	}

	// The virtual key that a menu key gives in the mode (0: none).
	int B5KeyCode(int nKey, int nMode, int nYesKey, int nNoKey)
	{
		if (nMode == B5PAD_MODE_PLAY)
			return nKey == B5KEY_START ? VK_ESCAPE : 0;

		if (nMode == B5PAD_MODE_SKIP)
		{
			if (nKey == B5KEY_A) return VK_SPACE;
			return nKey == B5KEY_START ? VK_ESCAPE : 0;
		}

		if (nMode == B5PAD_MODE_YESNO)
		{
			if (nKey == B5KEY_A) return nYesKey;
			if (nKey == B5KEY_B) return nNoKey;
			return 0;
		}

		switch (nKey)
		{
			case B5KEY_UP:		return VK_UP;
			case B5KEY_DOWN:	return VK_DOWN;
			case B5KEY_LEFT:	return VK_LEFT;
			case B5KEY_RIGHT:	return VK_RIGHT;
			case B5KEY_A:		return VK_RETURN;
			case B5KEY_B:		return VK_ESCAPE;
			case B5KEY_START:	return VK_ESCAPE;
		}

		return 0;
	}

	void B5AddKey(B5PadKey* pKeys, int* pnKeys, int nCode, int bDown, int nRepeat)
	{
		if (*pnKeys >= B5_MAX_KEYS)
			return;

		pKeys[*pnKeys].nCode   = nCode;
		pKeys[*pnKeys].bDown   = bDown;
		pKeys[*pnKeys].nRepeat = nRepeat;
		(*pnKeys)++;
	}

	// Only the arrow keys repeat.
	bool B5Repeats(int nKey)
	{
		return nKey <= B5KEY_RIGHT;
	}
}

void B5Pad_Init(CClientDE* pClientDE)
{
	char szDevice[128];
	char szCmd[160];
	int  i;

	if (!pClientDE)
		return;

	// The first joystick of the engine: ##gamepad when XInput is there.
	memset(szDevice, 0, sizeof(szDevice));
	if (pClientDE->GetDeviceName(DEVICETYPE_JOYSTICK, szDevice, sizeof(szDevice) - 1) != LT_OK)
		return;

	if (stricmp(szDevice, B5_PAD_DEVICE) != 0)
		return;

	sprintf(szCmd, "EnableDevice \"%s\"", B5_PAD_DEVICE);
	pClientDE->RunConsoleString(szCmd);

	if (B5GetVar(pClientDE, B5_VAR_LAYOUT, 0.0f, 0.0f, 1.0f) == 1.0f)
		return;

	for (i = 0; c_B5Bindings[i]; i++)
		pClientDE->RunConsoleString((char*)c_B5Bindings[i]);

	// "+": the engine writes the variable to autoexec.cfg.
	sprintf(szCmd, "\"+%s\" \"1\"", B5_VAR_LAYOUT);
	pClientDE->RunConsoleString(szCmd);
}

int B5Pad_Update(int nMode, int nYesKey, int nNoKey, B5PadKey* pKeys)
{
	DWORD dwHeld, dwNow;
	int   i, nCode, nKeys = 0;

	g_bB5Pad = M17PadRead_State(&g_B5Pad) ? true : false;

	dwHeld = B5HeldKeys();
	dwNow  = GetTickCount();

	for (i = 0; i < B5KEY_COUNT; i++)
	{
		DWORD dwBit = 1 << i;

		nCode = B5KeyCode(i, nMode, nYesKey, nNoKey);

		if ((dwHeld & dwBit) && !(g_dwB5Held & dwBit))
		{
			// Pushed now.
			g_dwB5Repeat[i] = dwNow + B5_REPEAT_FIRST;
			if (nCode)
				B5AddKey(pKeys, &nKeys, nCode, 1, 0);
		}
		else if ((dwHeld & dwBit) && B5Repeats(i) && (long)(dwNow - g_dwB5Repeat[i]) >= 0)
		{
			// Held: the arrow keys repeat.
			g_dwB5Repeat[i] = dwNow + B5_REPEAT_NEXT;
			if (nCode)
				B5AddKey(pKeys, &nKeys, nCode, 1, 1);
		}
		else if (!(dwHeld & dwBit) && (g_dwB5Held & dwBit))
		{
			// Released now.
			if (nCode)
				B5AddKey(pKeys, &nKeys, nCode, 0, 0);
		}
	}

	g_dwB5Held = dwHeld;
	return nKeys;
}

void B5Pad_GetLook(CClientDE* pClientDE, float* pYaw, float* pPitch)
{
	float fX, fY, fMag, fDeadZone, fCurve, fSpeed, fScale, fFrameTime;

	*pYaw = 0.0f;
	*pPitch = 0.0f;

	if (!g_bB5Pad || !pClientDE)
		return;

	fX = (float)g_B5Pad.sThumbRX / 32767.0f;
	fY = (float)g_B5Pad.sThumbRY / 32767.0f;
	if (fX < -1.0f) fX = -1.0f;
	if (fY < -1.0f) fY = -1.0f;

	// The radial dead zone, and the rest of the travel to 0..1.
	fMag = (float)sqrt(fX * fX + fY * fY);
	fDeadZone = B5GetVar(pClientDE, B5_VAR_LOOKDEADZONE, 0.2f, 0.0f, 0.9f);
	if (fMag <= fDeadZone)
		return;

	fCurve = B5GetVar(pClientDE, B5_VAR_LOOKCURVE, 2.0f, 1.0f, 4.0f);
	fSpeed = B5GetVar(pClientDE, B5_VAR_LOOKSPEED, 1.0f, 0.1f, 5.0f);

	fScale = (fMag > 1.0f ? 1.0f : fMag);
	fScale = (fScale - fDeadZone) / (1.0f - fDeadZone);
	fScale = (float)pow(fScale, fCurve) / fMag;

	// A turn rate: times the frame time, thus the same at each frame
	// rate. A long frame (a load) is limited to 0.1 s.
	fFrameTime = pClientDE->GetFrameTime();
	if (fFrameTime < 0.0f) fFrameTime = 0.0f;
	if (fFrameTime > 0.1f) fFrameTime = 0.1f;

	// Across: right is a positive yaw. Up and down: a positive pitch is
	// down, and the stick's Y is positive up.
	*pYaw = fX * fScale * B5_YAW_RATE * fSpeed * fFrameTime;
	*pPitch = -fY * fScale * B5_PITCH_RATE * fSpeed * fFrameTime;

	if (B5GetVar(pClientDE, B5_VAR_INVERTY, 0.0f, 0.0f, 1.0f) == 1.0f)
		*pPitch = -*pPitch;
}

#endif // B5_PAD_IMPLEMENTATION
