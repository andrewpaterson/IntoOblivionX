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
#include "IOXPowerUps.h"


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXPowerUps::Init(void)
{
	CIOXEnemyArray<SIOXPowerUp>::Init();
	miPlayerPower = 1;
}


//////////////////////////////////////////////////////////////////////////
//
// A smart bomb when it comes.
//
//////////////////////////////////////////////////////////////////////////
void CIOXPowerUps::Add(SFloat32Vec3* psPosition)
{
	SIOXPowerUp*	psPowerUp;

	psPowerUp = AddEnemy(IOXET_PowerUp, psPosition);
	psPowerUp->eState = IOXPUS_Cannister;
	psPowerUp->iHits = 0;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXPowerUps::SetPlayerPower(int32 iPower)
{
	miPlayerPower = iPower;
}


//////////////////////////////////////////////////////////////////////////
//
// Shot IOX_POWER_UP_HITS times, a smart bomb becomes an upgrade and an
// upgrade a smart bomb.
//
//////////////////////////////////////////////////////////////////////////
void CIOXPowerUps::MoveEnemy(SIOXPowerUp* psPowerUp, SIOXMove* psMove)
{
	if (psPowerUp->iHits == IOX_POWER_UP_HITS)
	{
		psPowerUp->iHits = 0;
		if (psPowerUp->eState == IOXPUS_Cannister)
		{
			psPowerUp->eState = (miPlayerPower < 3) ? IOXPUS_Fire : IOXPUS_Orb;
		}
		else
		{
			psPowerUp->eState = IOXPUS_Cannister;
		}
	}
}

