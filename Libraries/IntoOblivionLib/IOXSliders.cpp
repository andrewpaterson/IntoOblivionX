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
#include "IOXSliders.h"


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSliders::Add(SFloat32Vec3* psPosition, float32 fLeft, float32 fRight, bool bBottom)
{
	SIOXSlider*	psSlider;

	psSlider = AddEnemy(IOXET_Slider, psPosition);
	psSlider->fLeft = fLeft;
	psSlider->fRight = fRight;
	psSlider->fVelocity = IOX_SLIDER_SPEED;
	psSlider->fTime = 0.0f;
	psSlider->bFired = false;
	psSlider->bBottom = bBottom;
	if (!bBottom)
	{
		psSlider->sMatrix.y.y = -1.0f;
	}
	psSlider->sLeft = psSlider->sMatrix;
	psSlider->sRight = psSlider->sMatrix;
}


//////////////////////////////////////////////////////////////////////////
//
// Along its rail, turning back at the ends; its doors as open as its
// time says.  Shut, it may start opening; half open it fires; once
// they've shut it can open again.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSliders::MoveEnemy(SIOXSlider* psSlider, SIOXMove* psMove)
{
	float32			fAngle;
	SFloat4x4		sRotation;
	SFloat32Vec3	sPosition;

	psSlider->sMatrix.pos.x += psSlider->fVelocity * psMove->fTime;
	if (psSlider->sMatrix.pos.x < psSlider->fLeft)
	{
		psSlider->sMatrix.pos.x = psSlider->fLeft;
		psSlider->fVelocity = -psSlider->fVelocity;
	}
	if (psSlider->sMatrix.pos.x > psSlider->fRight)
	{
		psSlider->sMatrix.pos.x = psSlider->fRight;
		psSlider->fVelocity = -psSlider->fVelocity;
	}

	fAngle = (psSlider->fTime / IOX_SLIDER_FIRE_TIME) * 3.142f;
	if (fAngle > 3.142f / 2.0f)
	{
		fAngle = 3.142f - fAngle;
	}
	if (!psSlider->bBottom)
	{
		fAngle = 3.142f / 2.0f - fAngle;
	}
	Float4x4RotationZ(&sRotation, -fAngle);
	sRotation.pos = psSlider->sMatrix.pos;
	psSlider->sLeft = sRotation;
	Float4x4RotationZ(&sRotation, fAngle);
	sRotation.pos = psSlider->sMatrix.pos;
	psSlider->sRight = sRotation;

	if (psSlider->fTime == 0.0f)
	{
		if (psMove->Chance(IOX_SLIDER_FIRE_CHANCE))
		{
			psSlider->fTime = 0.01f;
		}
	}
	else if (psSlider->fTime > 0.0f)
	{
		psSlider->fTime += psMove->fTime;
	}
	if (psSlider->fTime > IOX_SLIDER_FIRE_TIME / 2.0f)
	{
		if (!psSlider->bFired)
		{
			psMove->pcSounds->Play(IOXS_SliderFire, true);
			psSlider->bFired = true;
			sPosition = psSlider->GetPosition();
			psMove->pcBullets->AddAimed(IOXBT_Flash, &sPosition, &psMove->sPlayer, false, 1.5f, psMove->pcRandom);
		}
	}
	if (psSlider->fTime > IOX_SLIDER_FIRE_TIME)
	{
		psSlider->bFired = false;
		psSlider->fTime = 0.0f;
	}
}

