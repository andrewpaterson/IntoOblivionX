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
#include "IOXTurrets.h"


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXTurrets::Add(SFloat32Vec3* psPosition, bool bBottom)
{
	SIOXTurret*	psTurret;

	psTurret = AddEnemy(IOXET_Turret, psPosition);
	psTurret->fFireTime = IOX_TURRET_FIRST_WAIT;
	if (!bBottom)
	{
		psTurret->sMatrix.y.y = -1.0f;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Turned about its up to face the player, across and up; every
// IOX_TURRET_WAIT it fires.
//
//////////////////////////////////////////////////////////////////////////
void CIOXTurrets::MoveEnemy(SIOXTurret* psTurret, SIOXMove* psMove)
{
	SFloat32Vec3	sAway;
	SFloat32Vec3	sPosition;
	float32			fUp;

	sPosition = psTurret->GetPosition();
	Float32Vec3Subtract(&sAway, &sPosition, &psMove->sPlayer);
	sAway.z = 0.0f;
	sAway.Normalize();
	fUp = psTurret->sMatrix.y.y;
	psTurret->sMatrix.x.x = sAway.x;
	psTurret->sMatrix.x.y = 0.0f;
	psTurret->sMatrix.x.z = sAway.y * fUp;
	psTurret->sMatrix.z.x = -sAway.y * fUp;
	psTurret->sMatrix.z.y = 0.0f;
	psTurret->sMatrix.z.z = sAway.x;

	psTurret->fFireTime += psMove->fTime;
	if (psTurret->fFireTime > IOX_TURRET_WAIT)
	{
		psMove->pcSounds->Play(IOXS_TurretFire, true);
		psMove->pcBullets->AddAimed(IOXBT_Flash, &sPosition, &psMove->sPlayer, false, 1.0f, psMove->pcRandom);
		psTurret->fFireTime = 0.0f;
	}
}

