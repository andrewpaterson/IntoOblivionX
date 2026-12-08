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
#ifndef __IOX_LEVEL_COLLISION_H__
#define __IOX_LEVEL_COLLISION_H__
#include "BaseLib/ArrayInt.h"
#include "BaseLib/ArrayTemplate.h"
#include "BaseLib/Float32Vec2.h"
#include "BaseLib/Float32Vec3.h"


#define IOX_COLLISION_FILE		"LevelOneCollision.DRG"
#define IOX_COLLISION_BUCKETS	100


//A line of the level's walls, across and up: z doesn't matter (CCollisionEdge).
struct SIOXEdge
{
	SFloat32Vec2	sStart;
	SFloat32Vec2	sEnd;
	SFloat32Vec2	sDirection;  //From start to end, one long; nothing if it has no length.
	float32			fLength;

	bool	Equals(SIOXEdge* psOther);
	void	Complete(void);
	float32	Distance(SFloat32Vec2* psPoint);
};

//The edges that reach into a stretch of x (CCollisionBucket).
struct SIOXBucket
{
	float32		fMinX;
	float32		fMaxX;
	CArrayInt	aiEdges;

	bool	Overlaps(float32 fX1, float32 fX2);
};

typedef CArrayTemplate<SIOXEdge>	CArrayIOXEdge;


//The level's walls, which hurt the player and stop its bullets (CLevelCollision).  They are every side of the faces of
//the collision mesh (LevelOneCollision.DRG), seen from the front: what's nearer a sphere's middle than its radius is
//touching it.  The level's length is cut into IOX_COLLISION_BUCKETS, each knowing its edges, so a sphere only looks at
//the edges near it.
class CIOXLevelCollision
{
protected:
	CArrayIOXEdge	masEdges;
	SIOXBucket		masBuckets[IOX_COLLISION_BUCKETS];

public:
	void		Init(void);
	void		Kill(void);

	bool		Read(const char* szMeshDirectory);
	bool		IsSphereColliding(SFloat32Vec3* psCentre, float32 fRadius);
	size		NumEdges(void);

protected:
	void		AddEdge(SFloat32Vec3* psStart, SFloat32Vec3* psEnd);
	void		Bucket(void);
};


#endif // __IOX_LEVEL_COLLISION_H__

