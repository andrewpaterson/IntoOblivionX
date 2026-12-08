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
#ifndef __IOX_STARS_H__
#define __IOX_STARS_H__
#include "BaseLib/ArrayTemplate.h"
#include "BaseLib/StdRandom.h"


#define IOX_STARS				1000
#define IOX_STAR_FIELD_WIDTH	640		//The 2003 field was the screen's pixels; the port's is the 640 by 480 the game
#define IOX_STAR_FIELD_HEIGHT	480		//was drawn for, y down.
#define IOX_STAR_SLOWEST		(20.0f / 60.0f)		//Pixels a fiftieth.
#define IOX_STAR_FASTEST		(120.0f / 60.0f)
#define IOX_STAR_DIMMEST		20.0f	//Grey levels, the faster the brighter.
#define IOX_STAR_BRIGHTEST		255.0f


//A star going left across the field at its own speed: the nearer, the faster and brighter.
struct SIOXStar
{
	float32	fX;
	float32	fY;
	float32	fSpeed;
	uint8	uiGrey;
};

typedef CArrayTemplate<SIOXStar>	CArrayIOXStar;


//The 2003 star field, behind everything: Move takes them left by their speeds, round to the right again.
class CIOXStars
{
protected:
	CArrayIOXStar	masStars;

public:
	void		Init(CRandom* pcRandom);
	void		Kill(void);

	void		Move(float32 fTime);
	size		NumStars(void);
	SIOXStar*	GetStar(size uiIndex);
};


#endif // __IOX_STARS_H__

