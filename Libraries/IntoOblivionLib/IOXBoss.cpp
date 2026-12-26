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
#include "IOXBoss.h"


//////////////////////////////////////////////////////////////////////////
//
// Not there.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBoss::Init(void)
{
	Float4x4Identity(&msMatrix);
	mbSpawned = false;
	mfXPosition = 0.0f;
	mfXSpeed = 0.0f;
	mfXDistance = 0.0f;
	SetParts(false, 0, 0);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXBoss::Kill(void)
{
	mbSpawned = false;
}


//////////////////////////////////////////////////////////////////////////
//
// It comes, whole, to stop 90 left of fX (the level's end), unless it's
// already there.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBoss::Spawn(float32 fX)
{
	if (!mbSpawned)
	{
		mbSpawned = true;
		mfXPosition = fX - 90.0f;
		mfXSpeed = -1.0f;
		mfXDistance = IOX_BOSS_DISTANCE;
		SetParts(true, IOX_BOSS_CANNON_POWER, IOX_BOSS_POWER);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Its cannons, all there or none, and its power, with nothing about to
// fire, its bombs where they hang and its eye not flashing.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBoss::SetParts(bool bCannons, int32 iCannonPower, int32 iPower)
{
	mbTopCannon = bCannons;
	mbBottomCannon = bCannons;
	mbFrontCannon = bCannons;
	mfSideCannonFire = 0.0f;
	mfFrontCannonFire = 0.0f;
	mfEvilCannonFire = 0.0f;
	miTopCannonPower = iCannonPower;
	miBottomCannonPower = iCannonPower;
	miPower = iPower;
	mfTopBombSpeed = 0.0f;
	mfBottomBombSpeed = 0.0f;
	mfTopBombX = 0.0f;
	mfBottomBombX = 0.0f;
	mfWhiteEye = 0.0f;
	mbWhiteEyeShown = false;
}


//////////////////////////////////////////////////////////////////////////
//
// Gone, as when the player dies or it does.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBoss::Remove(void)
{
	mbSpawned = false;
	mbWhiteEyeShown = false;
}


//////////////////////////////////////////////////////////////////////////
//
// Coming in, it spins once round x for each IOX_BOSS_DISTANCE still to
// go, slowing as it overshoots.  Stopped, it loses what's been shot
// off it and fires.
//
//////////////////////////////////////////////////////////////////////////
void CIOXBoss::Move(SIOXMove* psMove)
{
	float32			fRotation;
	SFloat4x4		sRotation;
	SFloat32Vec3	sPosition;
	SFloat32Vec3	sVelocity;

	if (!mbSpawned)
	{
		return;
	}

	if (mfXSpeed != 0.0f)
	{
		fRotation = (mfXDistance / IOX_BOSS_DISTANCE) * 3.142f * 2.0f;
		if (fRotation < 0.0f)
		{
			fRotation = 0.0f;
		}
		Float4x4RotationX(&sRotation, fRotation);
		msMatrix.x = sRotation.x;
		msMatrix.y = sRotation.y;
		msMatrix.z = sRotation.z;
		msMatrix.pos.x = mfXPosition + mfXDistance;
		msMatrix.pos.y = IOX_BOSS_Y;
		msMatrix.pos.z = IOX_PLANE_Z;
		msMatrix.pos.w = 1.0f;

		mfXDistance += (mfXSpeed * 0.3f) * psMove->fTime;
		if (mfXDistance < 0.0f)
		{
			mfXSpeed += 0.03f * psMove->fTime;
		}
		if (mfXSpeed > 0.0f)
		{
			mfXSpeed = 0.0f;
		}
		return;
	}

	if (mbTopCannon && (miTopCannonPower < 0))
	{
		mbTopCannon = false;
		psMove->pcSounds->Play(IOXS_SliderDeath, true);
		mfTopBombSpeed = IOX_BOSS_BOMB_SPEED;
	}
	if (mbBottomCannon && (miBottomCannonPower < 0))
	{
		mbBottomCannon = false;
		psMove->pcSounds->Play(IOXS_SliderDeath, true);
		mfBottomBombSpeed = IOX_BOSS_BOMB_SPEED;
	}
	if (mbFrontCannon && !mbTopCannon && !mbBottomCannon)
	{
		mbFrontCannon = false;
		mbWhiteEyeShown = false;
	}

	mfTopBombX += mfTopBombSpeed * psMove->fTime;
	mfBottomBombX += mfBottomBombSpeed * psMove->fTime;

	sVelocity = SFloat32Vec3(-6.0f, 0.0f, 0.0f);
	if (mbFrontCannon)
	{
		if (mfFrontCannonFire <= 0.0f)
		{
			sPosition = GetPosition();
			sPosition.x -= 58.0f;
			sPosition.y -= 13.0f;
			psMove->pcBullets->Add(IOXBT_BigBoss, &sPosition, &sVelocity);
			sPosition.y += 25.0f;
			psMove->pcBullets->Add(IOXBT_BigBoss, &sPosition, &sVelocity);
			mfFrontCannonFire = IOX_BOSS_FRONT_CANNON_WAIT;
		}
		mfFrontCannonFire -= psMove->fTime;
	}
	else
	{
		if (mfWhiteEye > 0.0f)
		{
			mfWhiteEye -= psMove->fTime;
			mbWhiteEyeShown = true;
		}
		else
		{
			mbWhiteEyeShown = false;
		}
	}

	if (mfSideCannonFire <= 0.0f)
	{
		if (mbTopCannon)
		{
			sPosition = GetPosition();
			sPosition.x -= 12.0f;
			sPosition.y += 30.0f;
			psMove->pcBullets->Add(IOXBT_SmallBoss, &sPosition, &sVelocity);
		}
		if (mbBottomCannon)
		{
			sPosition = GetPosition();
			sPosition.x -= 12.0f;
			sPosition.y -= 30.0f;
			psMove->pcBullets->Add(IOXBT_SmallBoss, &sPosition, &sVelocity);
		}
		mfSideCannonFire = IOX_BOSS_SIDE_CANNON_WAIT;
	}
	mfSideCannonFire -= psMove->fTime;

	if (mfEvilCannonFire <= 0.0f)
	{
		psMove->pcSounds->Play(IOXS_SpinnerFire, true);
		sPosition = GetPosition();
		psMove->pcBullets->AddAimed(IOXBT_Glow, &sPosition, &psMove->sPlayer, true, 1.2f, psMove->pcRandom);
		mfEvilCannonFire = mbFrontCannon ? IOX_BOSS_EVIL_CANNON_WAIT : IOX_BOSS_EVIL_CANNON_WAIT / 3.0f;
	}
	mfEvilCannonFire -= psMove->fTime;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SFloat32Vec3 CIOXBoss::GetPosition(void)
{
	return SFloat32Vec3(msMatrix.pos.x, msMatrix.pos.y, msMatrix.pos.z);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXBoss::IsUndamagedShown(void)
{
	return mbSpawned && mbFrontCannon;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXBoss::IsDamagedShown(void)
{
	return mbSpawned && !mbFrontCannon;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXBoss::IsTopCannonShown(void)
{
	return mbSpawned && mbTopCannon;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXBoss::IsBottomCannonShown(void)
{
	return mbSpawned && mbBottomCannon;
}


//////////////////////////////////////////////////////////////////////////
//
// The bombs stay, falling, until the boss is gone.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXBoss::AreBombsShown(void)
{
	return mbSpawned;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXBoss::IsWhiteEyeShown(void)
{
	return mbSpawned && mbWhiteEyeShown;
}

