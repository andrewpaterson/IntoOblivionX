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
#ifndef __IOX_POWER_UPS_H__
#define __IOX_POWER_UPS_H__
#include "IOXEnemy.h"


#define IOX_POWER_UP_HITS	4	//Shots it takes to change it.


//What a power up gives when it's picked up (EPowerUpState): a smart bomb, or a weapon upgrade, which looks like fire for
//a player with less than 3 power and like an orb otherwise.
enum EIOXPowerUpState
{
	IOXPUS_Cannister,
	IOXPUS_Fire,
	IOXPUS_Orb,
};


//A power up, which floats where it is, and which the player changes by shooting it (SPowerUpInstance).
struct SIOXPowerUp : public SIOXEnemy
{
	EIOXPowerUpState	eState;
	int32				iHits;
};


//The power ups (CPowerUpArray).  Each move it needs the player's power, which Move has from SetPlayerPower.
class CIOXPowerUps : public CIOXEnemyArray<SIOXPowerUp>
{
protected:
	int32	miPlayerPower;

public:
	void	Init(void);
	void	Add(SFloat32Vec3* psPosition);
	void	SetPlayerPower(int32 iPower);

protected:
	void	MoveEnemy(SIOXPowerUp* psPowerUp, SIOXMove* psMove) override;
};


#endif // __IOX_POWER_UPS_H__

