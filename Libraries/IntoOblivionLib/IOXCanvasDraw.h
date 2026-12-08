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
#ifndef __IOX_CANVAS_DRAW_H__
#define __IOX_CANVAS_DRAW_H__
#include "SceneViewLib/SceneCanvasDraw.h"
#include "IOXScene.h"


#define IOX_BACKGROUND		0xFF000000	//Space, 0xAARRGGBB.


//Draws an IOXScene from where the 2003 game's eye was: at the scene's eye x, IOX_EYE_Y up and IOX_EYE_Z out, looking
//along -z at the plane the game moves on, with the old lens's field of view.  Nothing but the game moves the view.
//
//It is a scene canvas draw, so with bVulkan it's drawn with Vulkan on the window's device when its factory has one
//(CVulkanDeviceSource), or on one of its own; without, or with no device, by the rasteriser.
class CIOXCanvasDraw : public CSceneCanvasDraw
{
CONSTRUCTABLE(CIOXCanvasDraw);
DESTRUCTABLE(CIOXCanvasDraw);
protected:
	Ptr<CIOXScene>	mpIOXScene;

public:
	void	Init(Ptr<CWindow> pWindow, Ptr<CWindowTheme> pTheme, Ptr<CIOXScene> pScene, bool bVulkan);
	void	Class(void) override;
	void	Free(void) override;

	bool	IsVulkan(void) const;
	void	Redraw(void);
	void	PlaceView(void);
	bool	Draw(Ptr<CCanvas> pCanvas) override;
};


#endif // __IOX_CANVAS_DRAW_H__

