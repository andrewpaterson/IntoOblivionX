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
#ifndef __IOX_LASERS_H__
#define __IOX_LASERS_H__
#include "IOXEnemy.h"


#define IOX_LASER_OFF_TIME		38.0f	//Fiftieths it's off (LASER_STUFF),
#define IOX_LASER_ON_TIME		9.5f	//and on.


//A beam across the tunnel from floor to roof, which flashes on and off (SLaserEnemyInstance).  While it's on, whatever
//crosses its x is hit; it can't be shot.
struct SIOXLaser : public SIOXEnemy
{
	float32	fTime;
	bool	bOn;
	bool	bFired;  //Its sound has been played since it came on.
};


//The lasers (CLaserEnemyArray).
class CIOXLasers : public CIOXEnemyArray<SIOXLaser>
{
public:
	void	Add(SFloat32Vec3* psPosition);

protected:
	void	MoveEnemy(SIOXLaser* psLaser, SIOXMove* psMove) override;
};


#endif // __IOX_LASERS_H__

