/** ---------------- COPYRIGHT NOTICE, DISCLAIMER, and LICENSE ------------- **

Copyright (c) 2026 Andrew Paterson

This file is part of The Codaphela Project: Into Oblivion X

Into Oblivion X is free software: you can redistribute it and/or modify
it under the terms of the GNU Lesser General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Into Oblivion X is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public License
along with Into Oblivion X.  If not, see <http://www.gnu.org/licenses/>.

** ------------------------------------------------------------------------ **/
#include <math.h>
#include "IOXBlades.h"


//////////////////////////////////////////////////////////////////////////
//
// SpawnBlade.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBlades::AddBlade(SFloat32Vec3* psPosition, float32 fAmplitudeModifier)
{
	Add(IOXET_Blade, psPosition, 30.0f, -1.2f, 0.08f, 25.0f, fAmplitudeModifier);
}


//////////////////////////////////////////////////////////////////////////
//
// SpawnBomber.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBlades::AddBomber(SFloat32Vec3* psPosition)
{
	Add(IOXET_Bomber, psPosition, 15.0f, -2.0f, 0.20f, 0.0f, 1.0f);
}


//////////////////////////////////////////////////////////////////////////
//
// One starting at the top of its wave.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBlades::Add(EIOXEnemyType eType, SFloat32Vec3* psPosition, float32 fAmplitude, float32 fVelocity, float32 fFrequency, float32 fFlatTime, float32 fAmplitudeModifier)
{
	SIOXSiner*	psSiner;

	psSiner = AddEnemy(eType, psPosition);
	psSiner->fMedian = psPosition->y;
	psSiner->fAmplitude = fAmplitude;
	psSiner->fAmplitudeModifier = fAmplitudeModifier;
	psSiner->fVelocity = fVelocity;
	psSiner->fFrequency = fFrequency;
	psSiner->fFlatTime = fFlatTime;
	psSiner->fSinePosition = 3.142f / 2.0f;
	psSiner->fRotation = 0.0f;
}


//////////////////////////////////////////////////////////////////////////
//
// Its height from where it is on its wave, then on along it (once its
// flat run is over), and turned by the spin it had.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBlades::MoveEnemy(SIOXSiner* psSiner, SIOXMove* psMove)
{
	float32			fVelocity;
	float32			fRotation;
	SFloat4x4		sRotation;
	SFloat32Vec3	sPosition;

	psSiner->sMatrix.pos.y = psSiner->fMedian + sinf(psSiner->fSinePosition) * psSiner->fAmplitude * psSiner->fAmplitudeModifier;
	if (psSiner->fFlatTime > 0.0f)
	{
		psSiner->fFlatTime -= psMove->fTime;
		if (psSiner->fFlatTime < IOX_SINE_SLOWING)
		{
			fVelocity = psSiner->fVelocity * (psSiner->fFlatTime / IOX_SINE_SLOWING) * 3.0f;
		}
		else
		{
			fVelocity = psSiner->fVelocity * 3.0f;
		}
	}
	else
	{
		fVelocity = psSiner->fVelocity;
		psSiner->fSinePosition += psSiner->fFrequency * psMove->fTime;
	}
	psSiner->sMatrix.pos.x += fVelocity * psMove->fTime;

	fRotation = psSiner->fRotation;
	psSiner->fRotation += 0.17f * psMove->fTime;
	Float4x4RotationX(&sRotation, fRotation);
	psSiner->sMatrix.x = sRotation.x;
	psSiner->sMatrix.y = sRotation.y;
	psSiner->sMatrix.z = sRotation.z;

	if (psSiner->eType == IOXET_Bomber)
	{
		if (psMove->Chance(IOX_BOMBER_FIRE_CHANCE))
		{
			psMove->pcSounds->Play(IOXS_BomberFire, true);
			sPosition = psSiner->GetPosition();
			psMove->pcBullets->AddAimed(IOXBT_Flash, &sPosition, &psMove->sPlayer, true, 1.0f, psMove->pcRandom);
		}
	}
}

