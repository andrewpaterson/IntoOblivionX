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
#include "BaseLib/Chars.h"
#include "BaseLib/FileUtil.h"
#include "StandardLib/Objects.h"
#include "SupportLib/Scene.h"
#include "IOXLevelCollision.h"


//////////////////////////////////////////////////////////////////////////
//
// The same line, either way round.
//
//////////////////////////////////////////////////////////////////////////
bool SIOXEdge::Equals(SIOXEdge* psOther)
{
	if ((sStart.x == psOther->sStart.x) && (sStart.y == psOther->sStart.y) && (sEnd.x == psOther->sEnd.x) && (sEnd.y == psOther->sEnd.y))
	{
		return true;
	}
	if ((sStart.x == psOther->sEnd.x) && (sStart.y == psOther->sEnd.y) && (sEnd.x == psOther->sStart.x) && (sEnd.y == psOther->sStart.y))
	{
		return true;
	}
	return false;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void SIOXEdge::Complete(void)
{
	sDirection.x = sEnd.x - sStart.x;
	sDirection.y = sEnd.y - sStart.y;
	fLength = sqrtf(sDirection.x * sDirection.x + sDirection.y * sDirection.y);
	if (fLength == 0.0f)
	{
		sDirection.x = 0.0f;
		sDirection.y = 0.0f;
	}
	else
	{
		sDirection.x /= fLength;
		sDirection.y /= fLength;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// How far psPoint is from the nearest point of the line.
//
//////////////////////////////////////////////////////////////////////////
float32 SIOXEdge::Distance(SFloat32Vec2* psPoint)
{
	float32	fAlong;
	float32	fX;
	float32	fY;

	fX = psPoint->x - sStart.x;
	fY = psPoint->y - sStart.y;
	fAlong = fX * sDirection.x + fY * sDirection.y;
	if ((fAlong >= 0.0f) && (fAlong <= fLength))
	{
		fX = sStart.x + sDirection.x * fAlong - psPoint->x;
		fY = sStart.y + sDirection.y * fAlong - psPoint->y;
	}
	else if (fAlong > fLength)
	{
		fX = psPoint->x - sEnd.x;
		fY = psPoint->y - sEnd.y;
	}
	return sqrtf(fX * fX + fY * fY);
}


//////////////////////////////////////////////////////////////////////////
//
// Whether the stretch from fX1 to fX2, either way round, reaches into
// the bucket's.
//
//////////////////////////////////////////////////////////////////////////
bool SIOXBucket::Overlaps(float32 fX1, float32 fX2)
{
	float32	fMin;
	float32	fMax;

	fMin = (fX1 < fX2) ? fX1 : fX2;
	fMax = (fX1 < fX2) ? fX2 : fX1;
	return !((fMax < fMinX) || (fMin > fMaxX));
}


//////////////////////////////////////////////////////////////////////////
//
// No walls.
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevelCollision::Init(void)
{
	int32	i;

	masEdges.Init();
	for (i = 0; i < IOX_COLLISION_BUCKETS; i++)
	{
		masBuckets[i].fMinX = 0.0f;
		masBuckets[i].fMaxX = 0.0f;
		masBuckets[i].aiEdges.Init();
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevelCollision::Kill(void)
{
	int32	i;

	for (i = 0; i < IOX_COLLISION_BUCKETS; i++)
	{
		masBuckets[i].aiEdges.Kill();
	}
	masEdges.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// The walls from the collision mesh in szMeshDirectory, read as a scene
// (it needs the objects running) whose meshes' positions are taken as
// they are, as the 2003 game took them.  False if it can't be read.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXLevelCollision::Read(const char* szMeshDirectory)
{
	CFileUtil				cFileUtil;
	CChars					szFilename;
	Ptr<CScene>				pScene;
	Ptr<CInstance>			pInstance;
	Ptr<CMesh>				pMesh;
	bool					bResult;
	size					i;
	size					j;
	int						k;
	int*					paiCorners;

	szFilename.Init(szMeshDirectory);
	cFileUtil.AppendToPath(&szFilename, IOX_COLLISION_FILE);
	pScene = OTMalloc<CScene>();
	bResult = pScene->ReadFile(szFilename.Text());
	szFilename.Kill();
	if (!bResult)
	{
		return false;
	}

	masEdges.ReInit();
	for (i = 0; i < pScene->mapInstances.NumElements(); i++)
	{
		pInstance = pScene->mapInstances.Get(i);
		for (j = 0; j < pInstance->mapMeshes.NumElements(); j++)
		{
			pMesh = pInstance->mapMeshes.Get(j)->mpEditor->mpMesh;
			for (k = 0; k < pMesh->NumFaces(); k++)
			{
				paiCorners = pMesh->GetFaceCorners(k);
				AddEdge(pMesh->GetPosition(paiCorners[0]), pMesh->GetPosition(paiCorners[1]));
				AddEdge(pMesh->GetPosition(paiCorners[0]), pMesh->GetPosition(paiCorners[2]));
				AddEdge(pMesh->GetPosition(paiCorners[1]), pMesh->GetPosition(paiCorners[2]));
			}
		}
	}
	Bucket();
	return masEdges.NumElements() > 0;
}


//////////////////////////////////////////////////////////////////////////
//
// The line from psStart to psEnd seen from the front, unless it's
// already there.
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevelCollision::AddEdge(SFloat32Vec3* psStart, SFloat32Vec3* psEnd)
{
	SIOXEdge	sEdge;
	size		i;

	sEdge.sStart.x = psStart->x;
	sEdge.sStart.y = psStart->y;
	sEdge.sEnd.x = psEnd->x;
	sEdge.sEnd.y = psEnd->y;
	for (i = 0; i < masEdges.NumElements(); i++)
	{
		if (masEdges.Get(i)->Equals(&sEdge))
		{
			return;
		}
	}
	sEdge.Complete();
	masEdges.Add(&sEdge);
}


//////////////////////////////////////////////////////////////////////////
//
// The buckets cut evenly from the leftmost wall (or 0, if that's
// further left) to the rightmost, with ten units more at each end.
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevelCollision::Bucket(void)
{
	float32		fMinX;
	float32		fMaxX;
	float32		fWidth;
	size		i;
	int32		j;
	SIOXEdge*	psEdge;

	fMinX = 0.0f;
	fMaxX = 0.0f;
	for (i = 0; i < masEdges.NumElements(); i++)
	{
		psEdge = masEdges.Get(i);
		fMinX = (psEdge->sStart.x < fMinX) ? psEdge->sStart.x : fMinX;
		fMinX = (psEdge->sEnd.x < fMinX) ? psEdge->sEnd.x : fMinX;
		fMaxX = (psEdge->sStart.x > fMaxX) ? psEdge->sStart.x : fMaxX;
		fMaxX = (psEdge->sEnd.x > fMaxX) ? psEdge->sEnd.x : fMaxX;
	}
	fMinX -= 10.0f;
	fMaxX += 10.0f;
	fWidth = (fMaxX - fMinX) / (float32)IOX_COLLISION_BUCKETS;
	for (j = 0; j < IOX_COLLISION_BUCKETS; j++)
	{
		masBuckets[j].fMinX = fMinX + fWidth * (float32)j;
		masBuckets[j].fMaxX = masBuckets[j].fMinX + fWidth;
		masBuckets[j].aiEdges.ReInit();
	}
	for (i = 0; i < masEdges.NumElements(); i++)
	{
		psEdge = masEdges.Get(i);
		for (j = 0; j < IOX_COLLISION_BUCKETS; j++)
		{
			if (masBuckets[j].Overlaps(psEdge->sStart.x, psEdge->sEnd.x))
			{
				masBuckets[j].aiEdges.Add((int)i);
			}
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Whether any wall is nearer psCentre (across and up) than fRadius.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXLevelCollision::IsSphereColliding(SFloat32Vec3* psCentre, float32 fRadius)
{
	SFloat32Vec2	sCentre;
	int32			i;
	size			j;
	SIOXBucket*		psBucket;

	sCentre.x = psCentre->x;
	sCentre.y = psCentre->y;
	for (i = 0; i < IOX_COLLISION_BUCKETS; i++)
	{
		psBucket = &masBuckets[i];
		if (psBucket->Overlaps(sCentre.x - fRadius, sCentre.x + fRadius))
		{
			for (j = 0; j < psBucket->aiEdges.NumElements(); j++)
			{
				if (masEdges.Get(psBucket->aiEdges.GetValue(j))->Distance(&sCentre) < fRadius)
				{
					return true;
				}
			}
		}
	}
	return false;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
size CIOXLevelCollision::NumEdges(void)
{
	return masEdges.NumElements();
}

