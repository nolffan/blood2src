// ----------------------------------------------------------------------- //
//
// MODULE  : b12_detail.h
//
// PURPOSE : B-12 (docs/MODERN.md): the modern build starts with the high
//           detail level. It is Blood II's form of shogosrc's M-24.
//
//           The first autoexec.cfg is a copy of the retail one, which has
//           GlobalDetail 1 (medium). One time, when the console variable
//           DetailLayout is not 1, the client shell sets GlobalDetail 2 if
//           the variable is 1 or does not exist. It does not change 0
//           (low): no retail file has 0, thus the player selected it. Then
//           DetailLayout is 1 (autoexec.cfg keeps it), thus the player's
//           later selection stays. The launcher gives DetailLayout 1 with
//           the level that the player selects in its DETAIL dialog.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B12_DETAIL_H__
#define __B12_DETAIL_H__

// Call it before the game reads GlobalDetail (MenuSetDetail).
inline void B12_DefaultDetail(CClientDE* pClientDE)
{
	HCONSOLEVAR hVar;

	if (!pClientDE)
		return;

	hVar = pClientDE->GetConsoleVar("DetailLayout");
	if (hVar && pClientDE->GetVarValueFloat(hVar) == 1.0f)
		return;

	// "+": the engine writes the variable to autoexec.cfg.
	hVar = pClientDE->GetConsoleVar("GlobalDetail");
	if (!hVar || pClientDE->GetVarValueFloat(hVar) == 1.0f)
		pClientDE->RunConsoleString("\"+GlobalDetail\" \"2\"");

	pClientDE->RunConsoleString("\"+DetailLayout\" \"1\"");
}

#endif // __B12_DETAIL_H__
