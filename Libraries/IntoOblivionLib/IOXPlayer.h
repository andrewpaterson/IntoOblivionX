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
#ifndef __IOX_PLAYER_H__
#define __IOX_PLAYER_H__
#include "BaseLib/Float4x4.h"
#include "IOXBullets.h"


#define IOX_PLAYER_MAX_VELOCITY	1.5f	//Units a fiftieth, across or up, on top of the level's speed.
#define IOX_PLAYER_EDGE			16.0f	//How near the screen's edges it can go.
#define IOX_PLAYER_START_Y		80.0f
#define IOX_PLAYER_LIVES		3
#define IOX_PLAYER_MAX_POWER	5
#define IOX_PLAYER_BULLET_SPEED	6.0f	//Units a fiftieth, to the right.
#define IOX_ORB_DISTANCE		28.0f	//From the ship.

//The ship's size when it hits things is set to 8 (CIntoOblivion::Init), round its position for things and bullets and
//round its mesh's middle for the level.
#define IOX_PLAYER_RADIUS		8.0f
#define IOX_PLAYER_MIDDLE_X		-0.559f
#define IOX_PLAYER_MIDDLE_Z		-0.484f


//The player's ship (CPlayer): where it is and how it's turned (its matrix, rotated about x as it climbs and dives, and
//rolling right round when it's been level a while), how fast it's going, and its orbs.  Its power says how many bullets
//it can have flying and how many orbs fire with it:
//
//	power	1	2	3	4	5
//	bullets	1	2	3	6	9
//	orbs	0	0	0	1	2
struct SIOXPlayer
{
	SFloat4x4		sMatrix;
	SFloat32Vec3	asOrbs[2];
	float32			fXVelocity;
	float32			fYVelocity;
	float32			fRotation;  //-1.5 to 1.5 is a quarter turn each way; it goes on to 3 when rolling, and back round from -3.
	float32			fTimeLevel;  //Fiftieths since it last went up or down.
	float32			fOrbVelocity;  //Follows the ship's speed across, slowly, and swings the orbs back.
	int32			iPower;
	int32			iLives;
	int32			iScore;
	int32			iBullets;  //Of its bullets flying.
	int32			iMaxBullets;
	int32			iOrbs;
	bool			bDead;

	void			Init(void);
	void			Restart(float32 fX);
	void			Move(float32 fTime, SIOXRect* psRect, float32 fXAcceleration, float32 fYAcceleration, float32 fLevelSpeed);
	bool			Fire(CIOXBullets* pcBullets);
	SFloat32Vec3	GetPosition(void);
	void			SetPosition(SFloat32Vec3* psPosition);
	SFloat32Vec3	GetMiddle(void);

protected:
	void			SetPower(void);
	void			Rotate(float32 fTime);
};


#endif // __IOX_PLAYER_H__

