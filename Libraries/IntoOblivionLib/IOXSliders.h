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
#ifndef __IOX_SLIDERS_H__
#define __IOX_SLIDERS_H__
#include "IOXEnemy.h"


#define IOX_SLIDER_FIRE_TIME	30.0f	//Fiftieths its doors take to open and shut (FIRE_STUFF); it fires half way.
#define IOX_SLIDER_FIRE_CHANCE	100		//It starts opening one frame in this many.
#define IOX_SLIDER_SPEED		-1.3f


//A gun sliding to and fro along a rail on the floor or the roof (a top one is upside down), which now and then opens
//its two doors and fires at the player (SSliderEnemyInstance).  Its matrix is its body's; the doors are at the same
//place, turned about z by their own.
struct SIOXSlider : public SIOXEnemy
{
	SFloat4x4	sLeft;
	SFloat4x4	sRight;
	float32		fLeft;  //The rail's ends.
	float32		fRight;
	float32		fVelocity;
	float32		fTime;  //Fiftieths since its doors started opening, 0 while they're shut.
	bool		bFired;
	bool		bBottom;
};


//The sliders (CSliderEnemyArray).
class CIOXSliders : public CIOXEnemyArray<SIOXSlider>
{
public:
	void	Add(SFloat32Vec3* psPosition, float32 fLeft, float32 fRight, bool bBottom);

protected:
	void	MoveEnemy(SIOXSlider* psSlider, SIOXMove* psMove) override;
};


#endif // __IOX_SLIDERS_H__

