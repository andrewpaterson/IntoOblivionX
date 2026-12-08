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
#include <math.h>
#include "IOXPlayer.h"


//////////////////////////////////////////////////////////////////////////
//
// What once a frame took a speed by 0.6 towards nothing, a step takes
// it by half that, and once it's within (half of) 0.7 of nothing it
// stops (ShiftToZero).
//
//////////////////////////////////////////////////////////////////////////
static void IOXShiftToZero(float32* pfVelocity)
{
	float32	fShift;

	fShift = 0.6f * IOX_FRAME_SHARE;
	if (*pfVelocity < -0.1f)
	{
		*pfVelocity += fShift;
	}
	if (*pfVelocity > 0.1f)
	{
		*pfVelocity -= fShift;
	}
	if ((*pfVelocity < 0.7f * IOX_FRAME_SHARE) && (*pfVelocity > -0.7f * IOX_FRAME_SHARE))
	{
		*pfVelocity = 0.0f;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// A ship that hasn't started, so it isn't seen, with the lives a game
// starts with (the HUD shows them before the first game).
//
//////////////////////////////////////////////////////////////////////////
void SIOXPlayer::Init(void)
{
	Float4x4Identity(&sMatrix);
	sMatrix.pos.y = IOX_PLAYER_START_Y;
	sMatrix.pos.z = IOX_PLANE_Z;
	asOrbs[0] = GetPosition();
	asOrbs[1] = GetPosition();
	fXVelocity = 0.0f;
	fYVelocity = 0.0f;
	fRotation = 0.0f;
	fTimeLevel = 0.0f;
	fOrbVelocity = 0.0f;
	iPower = 1;
	iLives = IOX_PLAYER_LIVES;
	iScore = 0;
	iBullets = 0;
	iMaxBullets = 1;
	iOrbs = 0;
	bDead = true;
}


//////////////////////////////////////////////////////////////////////////
//
// Alive at fX with its least power, standing still.
//
//////////////////////////////////////////////////////////////////////////
void SIOXPlayer::Restart(float32 fX)
{
	sMatrix.pos.x = fX;
	sMatrix.pos.y = IOX_PLAYER_START_Y;
	sMatrix.pos.z = IOX_PLANE_Z;
	iBullets = 0;
	iMaxBullets = 1;
	iOrbs = 0;
	iPower = 1;
	bDead = false;
	fTimeLevel = 0.0f;
	fXVelocity = 0.0f;
	fYVelocity = 0.0f;
}


//////////////////////////////////////////////////////////////////////////
//
// The ship on by fTime fiftieths, pushed by the stick (-1 to 1 each
// way) and carried along at the level's speed, kept IOX_PLAYER_EDGE in
// from the screen's edges; its orbs follow it.  A dead ship has no
// power.
//
//////////////////////////////////////////////////////////////////////////
void SIOXPlayer::Move(float32 fTime, SIOXRect* psRect, float32 fXAcceleration, float32 fYAcceleration, float32 fLevelSpeed)
{
	SFloat32Vec3	sOffset;
	SFloat32Vec3	sPosition;

	if (bDead)
	{
		iPower = 0;
		return;
	}

	SetPower();
	fXVelocity += fXAcceleration * IOX_FRAME_SHARE;
	fYVelocity += fYAcceleration * IOX_FRAME_SHARE;
	fXVelocity = (fXVelocity < -IOX_PLAYER_MAX_VELOCITY) ? -IOX_PLAYER_MAX_VELOCITY : fXVelocity;
	fXVelocity = (fXVelocity > IOX_PLAYER_MAX_VELOCITY) ? IOX_PLAYER_MAX_VELOCITY : fXVelocity;
	fYVelocity = (fYVelocity < -IOX_PLAYER_MAX_VELOCITY) ? -IOX_PLAYER_MAX_VELOCITY : fYVelocity;
	fYVelocity = (fYVelocity > IOX_PLAYER_MAX_VELOCITY) ? IOX_PLAYER_MAX_VELOCITY : fYVelocity;

	if (fabsf(fXAcceleration) < 0.05f)
	{
		IOXShiftToZero(&fXVelocity);
	}
	if (fabsf(fYAcceleration) < 0.05f)
	{
		IOXShiftToZero(&fYVelocity);
		fTimeLevel += fTime;
	}
	else
	{
		fTimeLevel = 0.0f;
	}
	Rotate(fTime);

	sMatrix.pos.x += (fXVelocity + fLevelSpeed) * fTime;
	sMatrix.pos.y += fYVelocity * fTime;
	if (sMatrix.pos.x < psRect->sLow.x + IOX_PLAYER_EDGE)
	{
		sMatrix.pos.x = psRect->sLow.x + IOX_PLAYER_EDGE;
		fXVelocity = 0.0f;
	}
	if (sMatrix.pos.x > psRect->sHigh.x - IOX_PLAYER_EDGE)
	{
		sMatrix.pos.x = psRect->sHigh.x - IOX_PLAYER_EDGE;
		fXVelocity = 0.0f;
	}
	if (sMatrix.pos.y < psRect->sLow.y + IOX_PLAYER_EDGE)
	{
		sMatrix.pos.y = psRect->sLow.y + IOX_PLAYER_EDGE;
		fYVelocity = 0.0f;
	}
	if (sMatrix.pos.y > psRect->sHigh.y - IOX_PLAYER_EDGE)
	{
		sMatrix.pos.y = psRect->sHigh.y - IOX_PLAYER_EDGE;
		fYVelocity = 0.0f;
	}

	if (fXVelocity > fOrbVelocity)
	{
		fOrbVelocity += 0.07f * fTime;
	}
	if (fXVelocity < fOrbVelocity)
	{
		fOrbVelocity -= 0.07f * fTime;
	}
	sOffset = SFloat32Vec3(-fOrbVelocity * 1.5f, IOX_PLAYER_MAX_VELOCITY, 0.0f);
	sOffset.Normalize();
	Float32Vec3Scale(&sOffset, &sOffset, IOX_ORB_DISTANCE);
	sPosition = GetPosition();
	Float32Vec3Add(&asOrbs[0], &sPosition, &sOffset);
	sOffset.y = -sOffset.y;
	Float32Vec3Add(&asOrbs[1], &sPosition, &sOffset);
}


//////////////////////////////////////////////////////////////////////////
//
// SetPlayerRotation: it leans into climbs and dives, and once it's been
// level for 70 fiftieths it rolls right round, slowly, until it climbs
// or dives again.
//
//////////////////////////////////////////////////////////////////////////
void SIOXPlayer::Rotate(float32 fTime)
{
	SFloat4x4	sRotation;
	float32		fAngle;

	if (fTimeLevel > 70.0f)
	{
		fRotation += 0.04f * fTime;
		if (fRotation > IOX_PLAYER_MAX_VELOCITY * 2.0f)
		{
			fRotation -= IOX_PLAYER_MAX_VELOCITY * 4.0f;
		}
	}
	else
	{
		if (fRotation < fYVelocity)
		{
			fRotation += 0.05f * fTime;
		}
		if (fRotation > fYVelocity)
		{
			fRotation -= 0.05f * fTime;
		}
	}
	fAngle = -((3.141592f / 2.0f) * (fRotation / IOX_PLAYER_MAX_VELOCITY));
	Float4x4RotationX(&sRotation, fAngle);
	sMatrix.x = sRotation.x;
	sMatrix.y = sRotation.y;
	sMatrix.z = sRotation.z;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void SIOXPlayer::SetPower(void)
{
	switch (iPower)
	{
	case 1:
		iMaxBullets = 1;
		iOrbs = 0;
		break;
	case 2:
		iMaxBullets = 2;
		iOrbs = 0;
		break;
	case 3:
		iMaxBullets = 3;
		iOrbs = 0;
		break;
	case 4:
		iMaxBullets = 6;
		iOrbs = 1;
		break;
	case 5:
		iMaxBullets = 9;
		iOrbs = 2;
		break;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// A bullet from the ship and one from each orb, if it has fewer flying
// than its power lets it.  False if it didn't fire.
//
//////////////////////////////////////////////////////////////////////////
bool SIOXPlayer::Fire(CIOXBullets* pcBullets)
{
	SFloat32Vec3	sVelocity;
	SFloat32Vec3	sPosition;

	if (bDead || (iBullets >= iMaxBullets))
	{
		return false;
	}
	sVelocity = SFloat32Vec3(IOX_PLAYER_BULLET_SPEED, 0.0f, 0.0f);
	sPosition = GetPosition();
	pcBullets->Add(IOXBT_Player, &sPosition, &sVelocity);
	if (iOrbs > 0)
	{
		pcBullets->Add(IOXBT_Player, &asOrbs[0], &sVelocity);
		iBullets++;
	}
	if (iOrbs == 2)
	{
		pcBullets->Add(IOXBT_Player, &asOrbs[1], &sVelocity);
		iBullets++;
	}
	iBullets++;
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SFloat32Vec3 SIOXPlayer::GetPosition(void)
{
	return SFloat32Vec3(sMatrix.pos.x, sMatrix.pos.y, sMatrix.pos.z);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void SIOXPlayer::SetPosition(SFloat32Vec3* psPosition)
{
	sMatrix.pos.x = psPosition->x;
	sMatrix.pos.y = psPosition->y;
	sMatrix.pos.z = psPosition->z;
}


//////////////////////////////////////////////////////////////////////////
//
// The middle of its mesh where it is and as it's turned: what the level
// is tested against (CGraphicsInstance::GetBoundingSphere).
//
//////////////////////////////////////////////////////////////////////////
SFloat32Vec3 SIOXPlayer::GetMiddle(void)
{
	SFloat32Vec3	sMiddle;
	SFloat32Vec3	sOut;

	sMiddle = SFloat32Vec3(IOX_PLAYER_MIDDLE_X, 0.0f, IOX_PLAYER_MIDDLE_Z);
	Float32Vec3TransformCoord(&sOut, &sMiddle, &sMatrix);
	return sOut;
}

