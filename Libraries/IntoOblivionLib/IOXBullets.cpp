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
#include "IOXBullets.h"


//////////////////////////////////////////////////////////////////////////
//
// How big it is when it hits the player, or the level for the player's.
//
//////////////////////////////////////////////////////////////////////////
float32 SIOXBullet::GetRadius(void)
{
	switch (eType)
	{
	case IOXBT_Player:
		return IOX_PLAYER_BULLET_RADIUS;
	case IOXBT_Glow:
		return IOX_GLOW_BULLET_RADIUS;
	case IOXBT_Flash:
		return IOX_FLASH_BULLET_RADIUS;
	case IOXBT_SmallBoss:
		return IOX_SMALL_BOSS_BULLET_RADIUS;
	case IOXBT_BigBoss:
		return IOX_BIG_BOSS_BULLET_RADIUS;
	}
	return 0.0f;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXBullets::Init(void)
{
	masBullets.Init();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXBullets::Kill(void)
{
	masBullets.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// One at psPosition going psVelocity units a fiftieth.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBullets::Add(EIOXBulletType eType, SFloat32Vec3* psPosition, SFloat32Vec3* psVelocity)
{
	SIOXBullet*	psBullet;

	psBullet = masBullets.Add();
	psBullet->eType = eType;
	psBullet->sPosition = *psPosition;
	psBullet->sVelocity = *psVelocity;
	psBullet->bGone = false;
}


//////////////////////////////////////////////////////////////////////////
//
// AddAndCalculate: one going from psFrom towards psTarget, at twice
// fSpeed, plus one to the right for the level going by.  It starts
// eight units out, so it isn't in what fired it.  An inaccurate one is
// aimed up to twenty units off in x and in y.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBullets::AddAimed(EIOXBulletType eType, SFloat32Vec3* psFrom, SFloat32Vec3* psTarget, bool bInaccurate, float32 fSpeed, CRandom* pcRandom)
{
	SFloat32Vec3	sDirection;
	SFloat32Vec3	sPosition;
	SFloat32Vec3	sVelocity;

	Float32Vec3Subtract(&sDirection, psTarget, psFrom);
	if (bInaccurate)
	{
		sDirection.x += (float32)(pcRandom->Next(0, 40) - 20);
		sDirection.y += (float32)(pcRandom->Next(0, 40) - 20);
	}
	sDirection.Normalize();
	sPosition.x = psFrom->x + sDirection.x * 8.0f;
	sPosition.y = psFrom->y + sDirection.y * 8.0f;
	sPosition.z = psFrom->z + sDirection.z * 8.0f;
	Float32Vec3Scale(&sVelocity, &sDirection, IOX_BULLET_SPEED * fSpeed);
	sVelocity.x += 1.0f;
	Add(eType, &sPosition, &sVelocity);
}


//////////////////////////////////////////////////////////////////////////
//
// Every bullet on by fTime fiftieths.  Those that are gone, or more
// than IOX_BULLET_EDGE off the screen, are taken away; each of the
// player's taken away is one less in *piPlayerBullets.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBullets::Move(float32 fTime, SIOXRect* psRect, int32* piPlayerBullets)
{
	size		i;
	SIOXBullet*	psBullet;

	i = 0;
	while (i < masBullets.NumElements())
	{
		psBullet = masBullets.Get(i);
		psBullet->sPosition.x += psBullet->sVelocity.x * fTime;
		psBullet->sPosition.y += psBullet->sVelocity.y * fTime;
		psBullet->sPosition.z += psBullet->sVelocity.z * fTime;
		if (psBullet->bGone || !psRect->Contains(&psBullet->sPosition, IOX_BULLET_EDGE))
		{
			if (psBullet->eType == IOXBT_Player)
			{
				(*piPlayerBullets)--;
			}
			masBullets.RemoveAt(i);
		}
		else
		{
			i++;
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Every bullet taken away at once, as when a game ends.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBullets::Clear(void)
{
	masBullets.ReInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
size CIOXBullets::NumBullets(void)
{
	return masBullets.NumElements();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXBullet* CIOXBullets::GetBullet(size uiIndex)
{
	return masBullets.Get(uiIndex);
}


//////////////////////////////////////////////////////////////////////////
//
// How many of eType there are, gone or not.
//
//////////////////////////////////////////////////////////////////////////
size CIOXBullets::NumBullets(EIOXBulletType eType)
{
	size	i;
	size	uiCount;

	uiCount = 0;
	for (i = 0; i < masBullets.NumElements(); i++)
	{
		if (masBullets.Get(i)->eType == eType)
		{
			uiCount++;
		}
	}
	return uiCount;
}


//////////////////////////////////////////////////////////////////////////
//
// What happened one in iOneInAFrame frames at 60 a second happens one
// in twice that many steps.
//
//////////////////////////////////////////////////////////////////////////
bool SIOXMove::Chance(int32 iOneInAFrame)
{
	return pcRandom->Next(0, (int32)((float32)iOneInAFrame / IOX_FRAME_SHARE) - 1) == 0;
}

