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
#include "IOXDragons.h"


//////////////////////////////////////////////////////////////////////////
//
// Curled up IOX_DRAGON_SIZE right of psPosition, which it goes round.
//
//////////////////////////////////////////////////////////////////////////
void CIOXDragons::Add(SFloat32Vec3* psPosition)
{
	SIOXDragon*		psDragon;
	SFloat32Vec3	sStart;
	int32			i;

	sStart = *psPosition;
	sStart.x += IOX_DRAGON_SIZE;
	psDragon = AddEnemy(IOXET_Dragon, &sStart);
	for (i = 0; i < IOX_DRAGON_HISTORY; i++)
	{
		psDragon->asHistory[i] = sStart;
	}
	for (i = 0; i < IOX_DRAGON_SEGMENTS; i++)
	{
		psDragon->asSegments[i] = sStart;
	}
	psDragon->sRotationPoint = *psPosition;
	psDragon->fRotation = 0.0f;
	psDragon->fXModifier = 1.0f;
	psDragon->iQuarter = 0;
}


//////////////////////////////////////////////////////////////////////////
//
// The head's path moves down one; each piece where its place on it
// says; the head on round.  After three and a third turns it turns back
// the other way, and after another half turn it only goes up and down.
//
//////////////////////////////////////////////////////////////////////////
void CIOXDragons::MoveEnemy(SIOXDragon* psDragon, SIOXMove* psMove)
{
	int32	i;
	float32	fAngle;

	for (i = IOX_DRAGON_HISTORY - 1; i > 0; i--)
	{
		psDragon->asHistory[i] = psDragon->asHistory[i - 1];
	}
	for (i = 0; i < IOX_DRAGON_SEGMENTS; i++)
	{
		psDragon->asSegments[i] = psDragon->asHistory[i * IOX_DRAGON_SPACING];
	}
	psDragon->SetPosition(&psDragon->asSegments[0]);

	fAngle = -((psDragon->fRotation / IOX_DRAGON_QUARTER) * (3.142f / 2.0f));
	psDragon->asHistory[0].x = psDragon->sRotationPoint.x + cosf(fAngle) * IOX_DRAGON_SIZE * psDragon->fXModifier;
	psDragon->asHistory[0].y = psDragon->sRotationPoint.y + sinf(fAngle) * IOX_DRAGON_SIZE;
	psDragon->asHistory[0].z = psDragon->sRotationPoint.z;

	psDragon->sRotationPoint.x += 0.3f * psMove->fTime;
	psDragon->fRotation += psMove->fTime;
	if ((psDragon->fRotation > IOX_DRAGON_QUARTER * 13.5f) && (psDragon->iQuarter == 0))
	{
		psDragon->fXModifier = -1.0f;
		psDragon->fRotation = IOX_DRAGON_QUARTER * 2.5f;
		psDragon->iQuarter++;
		psDragon->sRotationPoint.x -= IOX_DRAGON_SIZE * 1.415f;
		psDragon->sRotationPoint.y -= IOX_DRAGON_SIZE * 1.415f;
	}
	if ((psDragon->fRotation > IOX_DRAGON_QUARTER * 4.0f) && (psDragon->iQuarter == 1))
	{
		psDragon->sRotationPoint.x -= 100.0f;
		psDragon->fRotation = 0.0f;
		psDragon->iQuarter++;
		psDragon->fXModifier = 0.0f;
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
float32 CIOXDragons::GetEdge(void)
{
	return IOX_DRAGON_EDGE;
}

