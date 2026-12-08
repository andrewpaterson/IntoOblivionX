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
#include "IOXLasers.h"


//////////////////////////////////////////////////////////////////////////
//
// Off when it comes.
//
//////////////////////////////////////////////////////////////////////////
void CIOXLasers::Add(SFloat32Vec3* psPosition)
{
	SIOXLaser*	psLaser;

	psLaser = AddEnemy(IOXET_Laser, psPosition);
	psLaser->fTime = 0.0f;
	psLaser->bOn = false;
	psLaser->bFired = true;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXLasers::MoveEnemy(SIOXLaser* psLaser, SIOXMove* psMove)
{
	psLaser->fTime += psMove->fTime;
	if ((psLaser->fTime > IOX_LASER_OFF_TIME) && !psLaser->bOn)
	{
		psLaser->bOn = true;
		psLaser->fTime = 0.0f;
	}
	else if ((psLaser->fTime > IOX_LASER_ON_TIME) && psLaser->bOn)
	{
		psLaser->bOn = false;
		psLaser->fTime = 0.0f;
	}

	if (psLaser->bOn)
	{
		if (!psLaser->bFired)
		{
			psMove->pcSounds->Play(IOXS_LaserFire, true);
			psLaser->bFired = true;
		}
	}
	else
	{
		psLaser->bFired = false;
	}
}

