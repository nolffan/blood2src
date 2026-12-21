// ----------------------------------------------------------------------- //
//
// MODULE  : b6_frametime.h
//
// PURPOSE : B-6 (docs/MODERN.md): the movements of Blood II's client
//           shell that are for each frame, not for each second. The
//           engine part of the unlocked frame rate is shogosrc's (M-10).
//           As shogosrc's M-10, the retail amounts are for each frame of
//           30 frames a second (B6_STEP).
//
//           * B6_PerFrame: the frame time in frames of 30 frames a
//             second, for an amount that the retail code adds each frame
//             (the head tilt while the player strafes).
//           * B6ViewSpring: the springs of the view height and of the
//             weapon (CBloodClientShell::UpdateBob). Each frame, retail
//             moves the view height toward the eye level (a duck, a stand,
//             a step, a landing) by one step of a spring. At 120 frames a
//             second the view goes down 4 times as fast as at 30. The
//             modern build does the retail steps each 1/30 s, and gives
//             the view the value between the last two steps (thus it
//             moves smoothly at each frame rate).
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B6_FRAMETIME_H__
#define __B6_FRAMETIME_H__

// The time of one retail frame: 30 frames a second.
#define B6_STEP				(1.0f / 30.0f)

// A long frame (a load, a pause) counts as 0.25 s at most.
#define B6_MAX_FRAMETIME	0.25f

// The frame time in retail frames (1 at 30 frames a second).
inline float B6_PerFrame(float fFrameTime)
{
	if (fFrameTime < 0.0f) fFrameTime = 0.0f;
	if (fFrameTime > B6_MAX_FRAMETIME) fFrameTime = B6_MAX_FRAMETIME;
	return fFrameTime / B6_STEP;
}

// The steps of the view springs. The game keeps the shown values in
// m_fViewY and m_fWeaponY; this keeps the values of the last two steps.
struct B6ViewSpring
{
	float	m_fAccum;			// the time since the last step
	float	m_fViewY;			// the view height after the last step
	float	m_fViewYPrev;		// ... and after the step before it
	float	m_fWeaponY;
	float	m_fWeaponYPrev;
	float	m_fViewYShown;		// what the last frame showed
	float	m_fWeaponYShown;

	B6ViewSpring()
	{
		m_fAccum = 0.0f;
		m_fViewY = m_fViewYPrev = m_fViewYShown = 0.0f;
		m_fWeaponY = m_fWeaponYPrev = m_fWeaponYShown = 0.0f;
	}

	// The number of steps for this frame. When the game set the shown
	// values itself (a new world), the steps start from them.
	int Begin(float fFrameTime, float fViewY, float fWeaponY)
	{
		if (fViewY != m_fViewYShown)
		{
			m_fViewY = m_fViewYPrev = fViewY;
		}
		if (fWeaponY != m_fWeaponYShown)
		{
			m_fWeaponY = m_fWeaponYPrev = fWeaponY;
		}

		if (fFrameTime < 0.0f) fFrameTime = 0.0f;
		if (fFrameTime > B6_MAX_FRAMETIME) fFrameTime = B6_MAX_FRAMETIME;

		m_fAccum += fFrameTime;
		int nSteps = (int)(m_fAccum / B6_STEP);
		m_fAccum -= (float)nSteps * B6_STEP;
		if (m_fAccum < 0.0f) m_fAccum = 0.0f;

		return nSteps;
	}

	// The shown values: between the last two steps.
	void End(float* pViewY, float* pWeaponY)
	{
		float fAlpha = m_fAccum / B6_STEP;
		if (fAlpha > 1.0f) fAlpha = 1.0f;

		*pViewY = m_fViewYPrev + (m_fViewY - m_fViewYPrev) * fAlpha;
		*pWeaponY = m_fWeaponYPrev + (m_fWeaponY - m_fWeaponYPrev) * fAlpha;

		m_fViewYShown = *pViewY;
		m_fWeaponYShown = *pWeaponY;
	}
};

#endif // __B6_FRAMETIME_H__
