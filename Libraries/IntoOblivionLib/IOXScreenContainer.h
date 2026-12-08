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
#ifndef __IOX_SCREEN_CONTAINER_H__
#define __IOX_SCREEN_CONTAINER_H__
#include "WindowLib/FillContainer.h"


#define IOX_SCREEN_ASPECT_WIDTH		4	//The 2003 screen's shape: 640 by 480.
#define IOX_SCREEN_ASPECT_HEIGHT	3


//Lays its components into the largest 4:3 rectangle in the middle of its area (PortPlan.txt question 5), so the game is
//seen as it was on a 640 by 480 screen whatever the window's shape: what's beside it, or above and below, is the
//window's background.
class CIOXScreenContainer : public CFillContainer
{
CONSTRUCTABLE(CIOXScreenContainer);
DESTRUCTABLE(CIOXScreenContainer);
public:
	void	Init(Ptr<CWindow> pWindow);
	void	Class(void) override;
	void	Layout(SInt32Vec2 sPosition, SInt32Vec2 sAreaSize) override;
};


void	IOXScreenRectangle(SInt32Vec2* psPosition, SInt32Vec2* psSize, SInt32Vec2 sAreaPosition, SInt32Vec2 sAreaSize);


#endif // __IOX_SCREEN_CONTAINER_H__

