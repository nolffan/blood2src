// ----------------------------------------------------------------------- //
//
// MODULE  : b13_skip.h
//
// PURPOSE : B-13 (docs/MODERN.md): the server's part of the cutscene skip.
//
//           While the player skips a cutscene, the client shell makes the
//           server run fast (the engine's FastForward, M-23). The sounds
//           that start in that time have no volume, but the server still
//           times them: the scenes wait for the end of each line. A loop
//           keeps its volume, because it plays on after the scene.
//
//           Many ticks run in one frame, thus the server finds the end of
//           the scene, not the client (B13_Update, in each tick). It then
//           stops the ticks of the frame (FastForward -1) and sends
//           SMSG_SKIPDONE.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B13_SKIP_H__
#define __B13_SKIP_H__

// BloodServerShell.cpp: CMSG_SKIPCINEMATIC sets it.
extern DBOOL g_bB13Skip;

// BloodServerShell.cpp. The start of a skip; the test in each tick; the end
// of the skip (the scene ended, or the level ends).
void B13_Start();
void B13_Update();
void B13_Finish();

inline void B13_SkipSound(PlaySoundInfo* pInfo)
{
	if (g_bB13Skip && !(pInfo->m_dwFlags & PLAYSOUND_LOOP))
	{
		pInfo->m_nVolume = 0;
		pInfo->m_dwFlags |= PLAYSOUND_CTRL_VOL;
	}
}

#endif // __B13_SKIP_H__
