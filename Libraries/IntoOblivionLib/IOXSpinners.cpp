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
#include "IOXSpinners.h"


//////////////////////////////////////////////////////////////////////////
//
// SpawnSpinner: one from the left comes right at 7 a fiftieth, one from
// the right left at 5; a bottom one rises, a top one falls.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpinners::Add(SFloat32Vec3* psPosition, bool bBottom, bool bLeft)
{
	SIOXSpinner*	psSpinner;

	psSpinner = AddEnemy(IOXET_Spinner, psPosition);
	psSpinner->sVelocity = SFloat32Vec3(7.0f, 0.75f, 0.0f);
	psSpinner->fAcceleration = -0.07f;
	if (!bBottom)
	{
		psSpinner->sVelocity.y = -psSpinner->sVelocity.y;
	}
	if (!bLeft)
	{
		psSpinner->sVelocity.x = -psSpinner->sVelocity.x + 2.0f;
		psSpinner->fAcceleration = -psSpinner->fAcceleration;
	}
	psSpinner->fRotation = 0.0f;
	psSpinner->fDistance = 0.0f;
	psSpinner->bFirstTime = true;
}


//////////////////////////////////////////////////////////////////////////
//
// Spun, moved and slowed.  Once it's going back the way it came it
// counts how far it's gone, firing at once and then every
// IOX_SPINNER_FIRE_DISTANCE.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpinners::MoveEnemy(SIOXSpinner* psSpinner, SIOXMove* psMove)
{
	SFloat4x4		sRotation;
	SFloat32Vec3	sStep;
	SFloat32Vec3	sPosition;
	SFloat32Vec3	sVelocity;

	psSpinner->fRotation += 0.2f * psMove->fTime;
	Float4x4RotationZ(&sRotation, psSpinner->fRotation);
	psSpinner->sMatrix.x = sRotation.x;
	psSpinner->sMatrix.y = sRotation.y;
	psSpinner->sMatrix.z = sRotation.z;

	Float32Vec3Scale(&sStep, &psSpinner->sVelocity, psMove->fTime);
	psSpinner->sMatrix.pos.x += sStep.x;
	psSpinner->sMatrix.pos.y += sStep.y;
	psSpinner->sMatrix.pos.z += sStep.z;
	psSpinner->sVelocity.x += psSpinner->fAcceleration * psMove->fTime;

	if (psSpinner->sVelocity.x * psSpinner->fAcceleration > 0.01f)
	{
		if (psSpinner->bFirstTime)
		{
			psSpinner->bFirstTime = false;
			if (psSpinner->sVelocity.x > 0.0f)
			{
				psSpinner->fDistance = IOX_SPINNER_FIRE_DISTANCE + 0.001f;
			}
			else
			{
				psSpinner->fDistance = -(IOX_SPINNER_FIRE_DISTANCE + 0.001f);
			}
		}
		psSpinner->fDistance += sStep.x - psMove->fTime;
	}
	if (fabsf(psSpinner->fDistance) > IOX_SPINNER_FIRE_DISTANCE)
	{
		psSpinner->fDistance = 0.0f;
		sVelocity = SFloat32Vec3(1.0f, -psSpinner->sVelocity.y, 0.0f);
		psMove->pcSounds->Play(IOXS_SpinnerFire, true);
		sPosition = psSpinner->GetPosition();
		psMove->pcBullets->Add(IOXBT_Glow, &sPosition, &sVelocity);
	}
}

