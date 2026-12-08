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
#include "IOXStars.h"


//////////////////////////////////////////////////////////////////////////
//
// IOX_STARS anywhere on the field, with speeds and brightness spread
// evenly (CStarField::Init).
//
//////////////////////////////////////////////////////////////////////////
void CIOXStars::Init(CRandom* pcRandom)
{
	int32		i;
	float32		fRatio;
	SIOXStar*	psStar;

	masStars.Init();
	for (i = 0; i < IOX_STARS; i++)
	{
		psStar = masStars.Add();
		fRatio = (float32)pcRandom->Next(0, 9999) / 10000.0f;
		psStar->fX = (float32)pcRandom->Next(0, IOX_STAR_FIELD_WIDTH - 1);
		psStar->fY = (float32)pcRandom->Next(0, IOX_STAR_FIELD_HEIGHT - 1);
		psStar->fSpeed = (1.0f - fRatio) * IOX_STAR_SLOWEST + fRatio * IOX_STAR_FASTEST;
		psStar->uiGrey = (uint8)((1.0f - fRatio) * IOX_STAR_DIMMEST + fRatio * IOX_STAR_BRIGHTEST);
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXStars::Kill(void)
{
	masStars.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// Each star left by its speed for fTime fiftieths, which is negative
// when the level goes backwards; whatever leaves one side comes in at
// the other.
//
//////////////////////////////////////////////////////////////////////////
void CIOXStars::Move(float32 fTime)
{
	size		i;
	SIOXStar*	psStar;

	for (i = 0; i < masStars.NumElements(); i++)
	{
		psStar = masStars.Get(i);
		psStar->fX -= psStar->fSpeed * fTime;
		while (psStar->fX < 0.0f)
		{
			psStar->fX += IOX_STAR_FIELD_WIDTH;
		}
		while (psStar->fX >= IOX_STAR_FIELD_WIDTH)
		{
			psStar->fX -= IOX_STAR_FIELD_WIDTH;
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
size CIOXStars::NumStars(void)
{
	return masStars.NumElements();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXStar* CIOXStars::GetStar(size uiIndex)
{
	return masStars.Get(uiIndex);
}

