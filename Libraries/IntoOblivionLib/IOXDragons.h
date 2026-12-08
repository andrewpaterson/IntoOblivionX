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
#ifndef __IOX_DRAGONS_H__
#define __IOX_DRAGONS_H__
#include "IOXEnemy.h"


#define IOX_DRAGON_SEGMENTS		14		//Its head and 13 tail pieces.
#define IOX_DRAGON_SPACING		10		//Steps of its head's path between one piece and the next.
#define IOX_DRAGON_HISTORY		((IOX_DRAGON_SEGMENTS - 1) * IOX_DRAGON_SPACING + 1)
#define IOX_DRAGON_QUARTER		16.0f	//Fiftieths for its head to go a quarter of the way round (DRAGON_ROT).
#define IOX_DRAGON_SIZE			55.0f	//How far its head is from what it goes round.
#define IOX_DRAGON_EDGE			100.0f	//How far off the screen its head goes before it's gone.


//A dragon, whose head loops round a point drifting right while its tail follows the path the head took
//(SDragonEnemyInstance).  Its matrix is its head's; asSegments are every piece's positions, the head's first.  The 2003
//game kept the head's last 66 places, one a frame, and put each piece five frames behind the one before; the port keeps
//one a step, twice as many, and puts them ten steps apart.
//
//It can't be killed: it hurts the player, and bullets that hit it only spark.
struct SIOXDragon : public SIOXEnemy
{
	SFloat32Vec3	asSegments[IOX_DRAGON_SEGMENTS];
	SFloat32Vec3	asHistory[IOX_DRAGON_HISTORY];
	SFloat32Vec3	sRotationPoint;
	float32			fRotation;
	float32			fXModifier;  //1 going round, -1 the other way round, 0 only up and down.
	int32			iQuarter;  //Which part of its loop it's on: 0, 1, then 2 for the rest of its life.
};


//The dragons (CDragonEnemyArray).
class CIOXDragons : public CIOXEnemyArray<SIOXDragon>
{
public:
	void	Add(SFloat32Vec3* psPosition);

protected:
	void	MoveEnemy(SIOXDragon* psDragon, SIOXMove* psMove) override;
	float32	GetEdge(void) override;
};


#endif // __IOX_DRAGONS_H__

