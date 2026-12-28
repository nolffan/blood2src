// ----------------------------------------------------------------------- //
//
// MODULE  : b15_blood.h
//
// PURPOSE : B-15 (docs/MODERN.md): the spread of the blood particles.
//
//           Retail makes each spurt of blood with one emitter. The drops
//           start at most 0.5 units from its path, and they only drift
//           down. Thus each spurt is one thin trail. The modern build uses
//           more emitters, each with its own velocity, and the drops
//           start farther from the path and drift to the sides, thus the
//           blood is a cloud.
//
//           Retail makes 12 drops in each frame, thus four times as many
//           at 240 frames a second as at 60. The modern build makes 12
//           drops at most 80 times a second.
//
//           Only the first emitter makes the impact sound and the splat
//           on the surface, thus their number is the retail one.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B15_BLOOD_H__
#define __B15_BLOOD_H__

#define B15_EMITTERS		4			// retail: 1
#define B15_NUMPERPUFF		1			// retail: 2
#define B15_NUMSTEPS		3			// retail: 6
#define B15_PUFFTIME		(1.0f / 80.0f)	// s between puffs (retail: each frame)
#define B15_VELSPREAD		0.25f		// of the speed, to each side
#define B15_MINVELSPREAD	15.0f		// units/s, to each side
#define B15_DRIFT			30.0f		// units/s, to each side
#define B15_OFFSET			2.5f		// units, from the path of the emitter (retail: 0.5)

// Makes the range from *pMin to *pMax wider by fSpread at each end. The
// ends can be in the wrong order (a velocity that is multiplied by a
// negative number).
inline void B15_Widen(float* pMin, float* pMax, float fSpread)
{
	if (*pMin > *pMax)
	{
		float fTemp = *pMin;
		*pMin = *pMax;
		*pMax = fTemp;
	}

	*pMin -= fSpread;
	*pMax += fSpread;
}

// Call it when all the values of the spurt are set.
inline void B15_SpreadBlood(PESCREATESTRUCT* pPE)
{
	DVector vMid;
	vMid.x = (pPE->vMinVel.x + pPE->vMaxVel.x) * 0.5f;
	vMid.y = (pPE->vMinVel.y + pPE->vMaxVel.y) * 0.5f;
	vMid.z = (pPE->vMinVel.z + pPE->vMaxVel.z) * 0.5f;

	float fSpread = VEC_MAG(vMid) * B15_VELSPREAD;
	if (fSpread < B15_MINVELSPREAD) fSpread = B15_MINVELSPREAD;

	B15_Widen(&pPE->vMinVel.x, &pPE->vMaxVel.x, fSpread);
	B15_Widen(&pPE->vMinVel.y, &pPE->vMaxVel.y, fSpread);
	B15_Widen(&pPE->vMinVel.z, &pPE->vMaxVel.z, fSpread);

	pPE->vMinDriftOffset.x = pPE->vMinDriftOffset.z = -B15_DRIFT;
	pPE->vMaxDriftOffset.x = pPE->vMaxDriftOffset.z = B15_DRIFT;

	pPE->nNumEmitters	= B15_EMITTERS;
	pPE->nNumPerPuff	= B15_NUMPERPUFF;
	pPE->nNumSteps		= B15_NUMSTEPS;
	pPE->fOffsetTime	= B15_PUFFTIME;
}

#endif // __B15_BLOOD_H__
