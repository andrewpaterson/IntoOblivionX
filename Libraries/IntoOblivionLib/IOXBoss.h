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
#ifndef __IOX_BOSS_H__
#define __IOX_BOSS_H__
#include "BaseLib/Float4x4.h"
#include "IOXBullets.h"


#define IOX_BOSS_DISTANCE			140.0f	//How far right of where it stops it comes from, spinning.
#define IOX_BOSS_Y					90.0f
#define IOX_BOSS_FRONT_CANNON_WAIT	120.0f	//Fiftieths between its shots,
#define IOX_BOSS_SIDE_CANNON_WAIT	160.0f
#define IOX_BOSS_EVIL_CANNON_WAIT	70.0f	//and a third of this once its front is broken.
#define IOX_BOSS_CANNON_POWER		10		//Hits a side cannon takes, and one more.
#define IOX_BOSS_POWER				20		//Hits its eye takes.
#define IOX_BOSS_WHITE_EYE			3.0f	//Fiftieths its eye flashes white for when it's hit.
#define IOX_BOSS_BOMB_SPEED			-5.0f	//Of a cannon's bomb once the cannon's gone, units a fiftieth.


//Level one's boss (CBossOne): it spins in from the right and stops, then fires from its front cannon, its two side
//cannons and its middle (the evil cannon, which aims at the player).  The side cannons are shot from the right of it,
//above and below; when both are gone their bombs fall away left, its front breaks and its eye can be shot.  The eye
//flashes white when it's hit; when its power is gone the boss dies.
//
//Its matrix is where it is and how it's spun, which its parts hang from (the scene's connections, step 8).  What's
//shown of it, and how far its bombs have fallen from where they hang, are here too.
class CIOXBoss
{
public:
	SFloat4x4	msMatrix;
	bool		mbSpawned;
	float32		mfXPosition;  //Where it stops, more or less: it shoots past it a little.
	float32		mfXSpeed;  //Units a fiftieth it's coming in at, 0 once it's stopped.
	float32		mfXDistance;  //From where it stops.
	bool		mbTopCannon;
	bool		mbBottomCannon;
	bool		mbFrontCannon;  //Unbroken.
	float32		mfSideCannonFire;  //Fiftieths until each fires.
	float32		mfFrontCannonFire;
	float32		mfEvilCannonFire;
	int32		miTopCannonPower;
	int32		miBottomCannonPower;
	int32		miPower;
	float32		mfTopBombSpeed;
	float32		mfBottomBombSpeed;
	float32		mfTopBombX;  //How far left its bombs have fallen.
	float32		mfBottomBombX;
	float32		mfWhiteEye;
	bool		mbWhiteEyeShown;

public:
	void			Init(void);
	void			Kill(void);

	void			Spawn(float32 fX);
	void			Remove(void);
	void			Move(SIOXMove* psMove);
	SFloat32Vec3	GetPosition(void);

	bool			IsUndamagedShown(void);
	bool			IsDamagedShown(void);
	bool			IsTopCannonShown(void);
	bool			IsBottomCannonShown(void);
	bool			AreBombsShown(void);
	bool			IsWhiteEyeShown(void);

protected:
	void			SetParts(bool bCannons, int32 iCannonPower, int32 iPower);
};


#endif // __IOX_BOSS_H__

