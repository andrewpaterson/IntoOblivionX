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
#include "IOXRockets.h"


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXRockets::Add(SFloat32Vec3* psPosition)
{
	SIOXRocket*	psRocket;

	psRocket = AddEnemy(IOXET_Rocket, psPosition);
	psRocket->fVelocity = 0.0f;
}


//////////////////////////////////////////////////////////////////////////
//
// Up by its speed once it has launched, which the 2003 game did once a
// frame whatever the time.
//
//////////////////////////////////////////////////////////////////////////
void CIOXRockets::MoveEnemy(SIOXRocket* psRocket, SIOXMove* psMove)
{
	float32	fAcross;

	fAcross = psRocket->sMatrix.pos.x - psMove->sPlayer.x;
	if ((fAcross < IOX_ROCKET_RANGE) && (fAcross > -IOX_ROCKET_RANGE))
	{
		psRocket->fVelocity = IOX_ROCKET_SPEED;
	}
	psRocket->sMatrix.pos.y += psRocket->fVelocity * IOX_FRAME_SHARE;
}

