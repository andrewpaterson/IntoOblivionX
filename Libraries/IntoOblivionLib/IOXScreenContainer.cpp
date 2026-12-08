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
#include "StandardLib/ClassDefines.h"
#include "IOXScreenContainer.h"


//////////////////////////////////////////////////////////////////////////
//
// The largest 4:3 rectangle in the middle of the area at sAreaPosition,
// sAreaSize.
//
//////////////////////////////////////////////////////////////////////////
void IOXScreenRectangle(SInt32Vec2* psPosition, SInt32Vec2* psSize, SInt32Vec2 sAreaPosition, SInt32Vec2 sAreaSize)
{
	int32	iWidth;
	int32	iHeight;

	if ((int64)sAreaSize.x * IOX_SCREEN_ASPECT_HEIGHT > (int64)sAreaSize.y * IOX_SCREEN_ASPECT_WIDTH)
	{
		iHeight = sAreaSize.y;
		iWidth = (int32)(((int64)iHeight * IOX_SCREEN_ASPECT_WIDTH) / IOX_SCREEN_ASPECT_HEIGHT);
	}
	else
	{
		iWidth = sAreaSize.x;
		iHeight = (int32)(((int64)iWidth * IOX_SCREEN_ASPECT_HEIGHT) / IOX_SCREEN_ASPECT_WIDTH);
	}
	psSize->Init(iWidth, iHeight);
	psPosition->Init(sAreaPosition.x + (sAreaSize.x - iWidth) / 2, sAreaPosition.y + (sAreaSize.y - iHeight) / 2);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXScreenContainer::Init(Ptr<CWindow> pWindow)
{
	PreInit();

	CFillContainer::Init(pWindow);

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXScreenContainer::Class(void)
{
	CFillContainer::Class();
}


//////////////////////////////////////////////////////////////////////////
//
// Its components fill the 4:3 rectangle, and it is that rectangle.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScreenContainer::Layout(SInt32Vec2 sPosition, SInt32Vec2 sAreaSize)
{
	SInt32Vec2	sScreenPosition;
	SInt32Vec2	sScreenSize;

	IOXScreenRectangle(&sScreenPosition, &sScreenSize, sPosition, sAreaSize);
	CFillContainer::Layout(sScreenPosition, sScreenSize);
}

