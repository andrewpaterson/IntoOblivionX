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
#ifndef __IOX_SPINNERS_H__
#define __IOX_SPINNERS_H__
#include "IOXEnemy.h"


#define IOX_SPINNER_FIRE_DISTANCE	35.0f	//How far it goes between shots, once it's turned back (SPINNER_STUFF).


//A spinning thing that comes in fast from one side near the floor or the roof, slows, turns back, and fires up or down
//every so far as it goes (SSpinnerEnemyInstance).
struct SIOXSpinner : public SIOXEnemy
{
	SFloat32Vec3	sVelocity;
	float32			fAcceleration;  //Across, against its first way.
	float32			fRotation;
	float32			fDistance;  //Since it last fired, with the level's going taken off.
	bool			bFirstTime;  //It hasn't turned back yet.
};


//The spinners (CSpinnerEnemyArray).
class CIOXSpinners : public CIOXEnemyArray<SIOXSpinner>
{
public:
	void	Add(SFloat32Vec3* psPosition, bool bBottom, bool bLeft);

protected:
	void	MoveEnemy(SIOXSpinner* psSpinner, SIOXMove* psMove) override;
};


#endif // __IOX_SPINNERS_H__

