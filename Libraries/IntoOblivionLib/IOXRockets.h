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
#ifndef __IOX_ROCKETS_H__
#define __IOX_ROCKETS_H__
#include "IOXEnemy.h"


#define IOX_ROCKET_RANGE		40.0f	//How near the player is across when it launches.
#define IOX_ROCKET_SPEED		1.8f	//Units up a frame, at 60 frames a second.


//A rocket on the floor, which launches straight up when the player comes near (SRocketEnemyInstance).
struct SIOXRocket : public SIOXEnemy
{
	float32	fVelocity;
};


//The rockets (CRocketEnemyArray).
class CIOXRockets : public CIOXEnemyArray<SIOXRocket>
{
public:
	void	Add(SFloat32Vec3* psPosition);

protected:
	void	MoveEnemy(SIOXRocket* psRocket, SIOXMove* psMove) override;
};


#endif // __IOX_ROCKETS_H__

