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
#include "IOXEnemy.h"


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void SIOXEnemy::Init(EIOXEnemyType eEnemyType, SFloat32Vec3* psPosition)
{
	eType = eEnemyType;
	Float4x4Identity(&sMatrix);
	SetPosition(psPosition);
	bGone = false;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SFloat32Vec3 SIOXEnemy::GetPosition(void)
{
	return SFloat32Vec3(sMatrix.pos.x, sMatrix.pos.y, sMatrix.pos.z);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void SIOXEnemy::SetPosition(SFloat32Vec3* psPosition)
{
	sMatrix.pos.x = psPosition->x;
	sMatrix.pos.y = psPosition->y;
	sMatrix.pos.z = psPosition->z;
}

