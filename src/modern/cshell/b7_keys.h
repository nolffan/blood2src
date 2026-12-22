// ----------------------------------------------------------------------- //
//
// MODULE  : b7_keys.h
//
// PURPOSE : B-7 (docs/MODERN.md): the default keys and mouse buttons of
//           the modern build (W, A, S, D). It is Blood II's form of
//           shogosrc's src/modern/cshell/m19_keys.h (its M-19).
//
//           Retail binds the keyboard and the mouse from autoexec.cfg (at
//           the first start, a copy of DEFAULTS.CFG). The launcher's
//           "restore defaults" starts the engine with "-config
//           defaults.cfg". These files come from the disc: the arrow keys
//           move and turn, A jumps, D detonates, and the right mouse
//           button moves forward. The modern build does not change them
//           (build/retail-files.txt has their hashes). The client shell sets its
//           own defaults:
//
//           * B7Keys_DefaultBindings: one time, when the console variable
//             KeyLayout is not 1. It removes all of the bindings of the
//             keyboard, binds the keys of c_B7Keys, binds the mouse
//             buttons and the wheel (c_B7Mouse), and sets MouseLook 1 and
//             MouseInvertYAxis 0. Then KeyLayout is 1 (autoexec.cfg keeps
//             it), thus the changes of the player stay. "KeyLayout 0" in
//             the console gives the defaults again at the next start; so
//             does the launcher's "restore defaults" (DEFAULTS.CFG has no
//             KeyLayout). The game's controls menu has no "restore
//             defaults".
//
//           The keys are DirectInput scan codes ("##17"), thus they are
//           positions on the keyboard, not letters: on an AZERTY keyboard,
//           Z Q S D move.
//
//           One key for each action: the controls menu (CMenuControls)
//           shows one key of a device for an action, and the order of two
//           keys of one action changes each time autoexec.cfg is saved and
//           read. Thus the arrow keys Up and Down are free. The wheel has
//           two actions on one trigger; the modern controls menu shows it
//           (MenuControls.cpp).
//
//           WinUtil.cpp defines B7_KEYS_IMPLEMENTATION before it includes
//           this file, and so holds the code. BloodClientShell.cpp
//           includes it for the declaration.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B7_KEYS_H__
#define __B7_KEYS_H__

// The console variable: 1 when the defaults are set.
#define B7_VAR_LAYOUT			"KeyLayout"

void B7Keys_DefaultBindings(CClientDE* pClientDE);
void B7Keys_ClearKeyboard(CClientDE* pClientDE);

#endif // __B7_KEYS_H__

// The code: outside the guard above, so that a file can include this
// file again for the code.
#if defined(B7_KEYS_IMPLEMENTATION) && !defined(__B7_KEYS_IMPL__)
#define __B7_KEYS_IMPL__

namespace
{
	// The keys, in the order of the controls menu. One key for each
	// action.
	const char* const c_B7Keys[] =
	{
		// Movement: W, S, A, D (retail: the arrow keys, ",", ".").
		"rangebind \"##keyboard\" \"##17\" 0 0 \"Forward\"",			// W (retail: Up)
		"rangebind \"##keyboard\" \"##31\" 0 0 \"Backward\"",			// S (retail: Down)
		"rangebind \"##keyboard\" \"##203\" 0 0 \"Left\"",				// Left arrow (retail)
		"rangebind \"##keyboard\" \"##205\" 0 0 \"Right\"",			// Right arrow (retail)
		"rangebind \"##keyboard\" \"##56\" 0 0 \"Strafe\"",			// Left Alt (retail)
		"rangebind \"##keyboard\" \"##30\" 0 0 \"StrafeLeft\"",		// A (retail: Jump; ",")
		"rangebind \"##keyboard\" \"##32\" 0 0 \"StrafeRight\"",		// D (retail: Detonate; ".")
		"rangebind \"##keyboard\" \"##42\" 0 0 \"Run\"",				// Left Shift (retail)
		"rangebind \"##keyboard\" \"##58\" 0 0 \"RunLock\"",			// Caps Lock (retail)
		"rangebind \"##keyboard\" \"##57\" 0 0 \"Jump\"",				// Space (retail: Open; A)
		"rangebind \"##keyboard\" \"##46\" 0 0 \"Duck\"",				// C (retail: Z)
		"rangebind \"##keyboard\" \"##14\" 0 0 \"TurnAround\"",		// Backspace (retail)

		// Fire, the weapons and the inventory.
		"rangebind \"##keyboard\" \"##29\" 0 0 \"Fire\"",				// Left Ctrl (retail)
		"rangebind \"##keyboard\" \"##45\" 0 0 \"AltFire\"",			// X (retail)
		"rangebind \"##keyboard\" \"##16\" 0 0 \"NextWeapon\"",		// Q (retail: ')
		"rangebind \"##keyboard\" \"##39\" 0 0 \"PrevWeapon\"",		// ; (retail)
		"rangebind \"##keyboard\" \"##211\" 0 0 \"DropWeapon\"",		// Delete (retail)
		"rangebind \"##keyboard\" \"##18\" 0 0 \"Open\"",				// E (retail: Space)
		"rangebind \"##keyboard\" \"##26\" 0 0 \"InventoryLeft\"",		// [ (retail)
		"rangebind \"##keyboard\" \"##27\" 0 0 \"InventoryRight\"",	// ] (retail)
		"rangebind \"##keyboard\" \"##28\" 0 0 \"UseInventory\"",		// Enter (retail)
		"rangebind \"##keyboard\" \"##34\" 0 0 \"Grab\"",				// G (retail)
		"rangebind \"##keyboard\" \"##20\" 0 0 \"Message\"",			// T (retail)
		"rangebind \"##keyboard\" \"##21\" 0 0 \"Taunt\"",				// Y (retail)
		"rangebind \"##keyboard\" \"##201\" 0 0 \"LookUp\"",			// Page Up (retail)
		"rangebind \"##keyboard\" \"##209\" 0 0 \"LookDown\"",			// Page Down (retail)
		"rangebind \"##keyboard\" \"##22\" 0 0 \"MouseAimToggle\"",	// U (retail)
		"rangebind \"##keyboard\" \"##23\" 0 0 \"Crosshair\"",			// I (retail)
		"rangebind \"##keyboard\" \"##25\" 0 0 \"Proximities\"",		// P (retail)
		"rangebind \"##keyboard\" \"##19\" 0 0 \"Remotes\"",			// R (retail)
		"rangebind \"##keyboard\" \"##48\" 0 0 \"Time\"",				// B (retail)
		"rangebind \"##keyboard\" \"##33\" 0 0 \"Detonate\"",			// F (retail: D)
		"rangebind \"##keyboard\" \"##2\" 0 0 \"Weapon_0\"",			// 1 .. 0 (retail)
		"rangebind \"##keyboard\" \"##3\" 0 0 \"Weapon_1\"",
		"rangebind \"##keyboard\" \"##4\" 0 0 \"Weapon_2\"",
		"rangebind \"##keyboard\" \"##5\" 0 0 \"Weapon_3\"",
		"rangebind \"##keyboard\" \"##6\" 0 0 \"Weapon_4\"",
		"rangebind \"##keyboard\" \"##7\" 0 0 \"Weapon_5\"",
		"rangebind \"##keyboard\" \"##8\" 0 0 \"Weapon_6\"",
		"rangebind \"##keyboard\" \"##9\" 0 0 \"Weapon_7\"",
		"rangebind \"##keyboard\" \"##10\" 0 0 \"Weapon_8\"",
		"rangebind \"##keyboard\" \"##11\" 0 0 \"Weapon_9\"",

		// Not in the controls menu, all as in retail.
		"rangebind \"##keyboard\" \"##12\" 0 0 \"ScreenShrink\"",		// -
		"rangebind \"##keyboard\" \"##13\" 0 0 \"ScreenEnlarge\"",		// =
		"rangebind \"##keyboard\" \"##53\" 0 0 \"HolsterWeapon\"",		// /
		"rangebind \"##keyboard\" \"##67\" 0 0 \"Respawn\"",			// F9
		"rangebind \"##keyboard\" \"##59\" 0 0 \"LevelInfo\"",			// F1
		"rangebind \"##keyboard\" \"##15\" 0 0 \"Frag_Bar\"",			// Tab
		"rangebind \"##keyboard\" \"##64\" 0 0 \"QuickSave\"",			// F6
		"rangebind \"##keyboard\" \"##65\" 0 0 \"QuickLoad\"",			// F7
		NULL
	};

	// The mouse buttons and the wheel. The axes stay as retail binds
	// them (Axis1, Axis2). Retail: the left button fires, the right
	// button moves forward, the middle button is the alternative fire.
	// The wheel gives 120 for each step, down is negative; with raw
	// input (M-16) the engine gives the steps of a frame in one step
	// (M-19), thus a step is one command.
	const char* const c_B7Mouse[] =
	{
		"rangebind \"##mouse\" \"##button 0\" 0 0 \"Fire\"",
		"rangebind \"##mouse\" \"##button 1\" 0 0 \"AltFire\"",
		"rangebind \"##mouse\" \"##button 2\" 0 0 \"UseInventory\"",
		"rangebind \"##mouse\" \"##z-axis\" -1000000 -1 \"NextWeapon\" 1 1000000 \"PrevWeapon\"",

		// Mouse look, not inverted (as DEFAULTS.CFG).
		"\"MouseLook\" \"1\"",
		"\"MouseInvertYAxis\" \"0\"",
		NULL
	};

	void B7Run(CClientDE* pClientDE, const char* const* ppCommands)
	{
		for (; *ppCommands; ppCommands++)
			pClientDE->RunConsoleString((char*)*ppCommands);
	}
}

// Remove the actions of all of the keys. A binding to "" removes the
// actions of a key (as the controls menu does); the engine writes an
// error line to the console for each.
void B7Keys_ClearKeyboard(CClientDE* pClientDE)
{
	DeviceBinding* pBindings;
	DeviceBinding* ptr;
	char szCmd[256];

	if (!pClientDE)
		return;

	pBindings = pClientDE->GetDeviceBindings(DEVICETYPE_KEYBOARD);
	if (!pBindings)
		return;

	for (ptr = pBindings; ptr; ptr = ptr->pNext)
	{
		sprintf(szCmd, "rangebind \"%s\" \"%s\" 0 0 \"\"", ptr->strDeviceName, ptr->strTriggerName);
		pClientDE->RunConsoleString(szCmd);
	}

	pClientDE->FreeDeviceBindings(pBindings);
}

void B7Keys_DefaultBindings(CClientDE* pClientDE)
{
	HCONSOLEVAR hVar;
	char szCmd[64];

	if (!pClientDE)
		return;

	hVar = pClientDE->GetConsoleVar(B7_VAR_LAYOUT);
	if (hVar && pClientDE->GetVarValueFloat(hVar) == 1.0f)
		return;

	B7Keys_ClearKeyboard(pClientDE);
	B7Run(pClientDE, c_B7Keys);
	B7Run(pClientDE, c_B7Mouse);

	// "+": the engine writes the variable to autoexec.cfg.
	sprintf(szCmd, "\"+%s\" \"1\"", B7_VAR_LAYOUT);
	pClientDE->RunConsoleString(szCmd);
}

#endif // B7_KEYS_IMPLEMENTATION
