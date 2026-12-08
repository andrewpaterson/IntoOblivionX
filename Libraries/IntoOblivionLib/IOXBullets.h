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
#ifndef __IOX_BULLETS_H__
#define __IOX_BULLETS_H__
#include "BaseLib/ArrayTemplate.h"
#include "BaseLib/Float32Vec3.h"
#include "BaseLib/StdRandom.h"
#include "IOXLevel.h"
#include "IOXSounds.h"


#define IOX_BULLET_SPEED		2.0f	//Of an aimed bullet, units a fiftieth, before its speed's multiplied.
#define IOX_BULLET_EDGE			6.0f	//How far off the screen a bullet goes before it's gone.

//The bullets' sizes are their meshes' bounding spheres (CD3DSphere::SetFromPoints: round the middle of their positions,
//out to the furthest).  A player's bullet hits things with three quarters of it, and the level with all of it round its
//mesh's middle, which is a little behind it.
#define IOX_PLAYER_BULLET_RADIUS	3.9768f
#define IOX_PLAYER_BULLET_HIT		(IOX_PLAYER_BULLET_RADIUS * 0.75f)
#define IOX_PLAYER_BULLET_MIDDLE_X	-0.678f
#define IOX_GLOW_BULLET_RADIUS		2.9354f
#define IOX_FLASH_BULLET_RADIUS		2.9354f
#define IOX_SMALL_BOSS_BULLET_RADIUS	12.016f
#define IOX_BIG_BOSS_BULLET_RADIUS	11.9615f


enum EIOXBulletType
{
	IOXBT_Player,
	IOXBT_Glow,
	IOXBT_Flash,
	IOXBT_SmallBoss,
	IOXBT_BigBoss,
};

//A bullet, flying straight.  One that has hit something is gone, and is taken away when the bullets next move.
struct SIOXBullet
{
	EIOXBulletType	eType;
	SFloat32Vec3	sPosition;
	SFloat32Vec3	sVelocity;
	bool			bGone;

	float32	GetRadius(void);
};

typedef CArrayTemplate<SIOXBullet>	CArrayIOXBullet;


//Everybody's bullets (CBulletArray).
class CIOXBullets
{
protected:
	CArrayIOXBullet	masBullets;

public:
	void		Init(void);
	void		Kill(void);

	void		Add(EIOXBulletType eType, SFloat32Vec3* psPosition, SFloat32Vec3* psVelocity);
	void		AddAimed(EIOXBulletType eType, SFloat32Vec3* psFrom, SFloat32Vec3* psTarget, bool bInaccurate, float32 fSpeed, CRandom* pcRandom);
	void		Move(float32 fTime, SIOXRect* psRect, int32* piPlayerBullets);
	void		Clear(void);

	size		NumBullets(void);
	SIOXBullet*	GetBullet(size uiIndex);
	size		NumBullets(EIOXBulletType eType);
};


//What everything that moves in a step needs: how long the step is, where the screen and the player are, and where its
//bullets, sounds and chances come from.
struct SIOXMove
{
	float32			fTime;  //Fiftieths.
	SIOXRect		sRect;
	SFloat32Vec3	sPlayer;
	CIOXBullets*	pcBullets;
	CIOXSounds*		pcSounds;
	CRandom*		pcRandom;

	bool	Chance(int32 iOneInAFrame);
};


#endif // __IOX_BULLETS_H__

