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
#ifndef __IOX_TURRETS_H__
#define __IOX_TURRETS_H__
#include "IOXEnemy.h"


#define IOX_TURRET_FIRST_WAIT	60.0f	//Fiftieths into its wait when it comes,
#define IOX_TURRET_WAIT			80.0f	//of this between shots.


//A gun on the floor or the roof (a top one is upside down), which turns to the player and fires straight at it
//(STurretEnemyInstance).
struct SIOXTurret : public SIOXEnemy
{
	float32	fFireTime;
};


//The turrets (CTurretEnemyArray).
class CIOXTurrets : public CIOXEnemyArray<SIOXTurret>
{
public:
	void	Add(SFloat32Vec3* psPosition, bool bBottom);

protected:
	void	MoveEnemy(SIOXTurret* psTurret, SIOXMove* psMove) override;
};


#endif // __IOX_TURRETS_H__

