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
#ifndef __IOX_SCENE_H__
#define __IOX_SCENE_H__
#include "StandardLib/Object.h"
#include "StandardLib/Pointer.h"
#include "SupportLib/Scene.h"


//Where the 2003 game looked from (CLevel::Start): an eye at (x, 60, 420) looking along -z with y up, at the plane
//everything moves on, z -48 (ZPOSITION).  Its lens was D3DXMatrixPerspectiveFovRH(0.441787, 4/3, 1, 1000), which is
//IOX_FIELD_OF_VIEW across the width (PortPlan.txt step 0).  The level file's own camera says 45 degrees and isn't used.
#define IOX_EYE_Y				60.0f
#define IOX_EYE_Z				420.0f
#define IOX_PLANE_Z				-48.0f
#define IOX_FIELD_OF_VIEW		0.581831f
#define IOX_LEVEL_START			150.0f	//The eye's x when a level starts.
#define IOX_LEVEL_END			6180.0f	//Where the level stops scrolling for the boss.

#define IOX_LEVEL_FILE			"LevelOne.DRG"


//What Into Oblivion looks like: a scene with the level in it, seen from where the eye is.  The game's numbers are the
//scene's: the 2003 engine was right-handed too and the converter kept every position (PortPlan.txt step 0).
class CIOXScene : public CObject
{
CONSTRUCTABLE(CIOXScene);
DESTRUCTABLE(CIOXScene);
protected:
	Ptr<CScene>		mpScene;
	float32			mfEyeX;

public:
	void			Init(void);
	void			Class(void) override;
	void			Free(void) override;

	bool			Read(const char* szMeshDirectory);

	void			SetEyeX(float32 fX);
	float32			GetEyeX(void) const;
	Ptr<CScene>		GetScene(void) const;
};


#endif // __IOX_SCENE_H__

