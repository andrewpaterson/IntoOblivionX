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
#include "StandardLib/Objects.h"
#include "VulkanLib/VulkanDeviceSource.h"
#include "WindowLib/Canvas.h"
#include "WindowLib/NativeWindowFactory.h"
#include "WindowLib/Window.h"
#include "IOXCanvasDraw.h"


//////////////////////////////////////////////////////////////////////////
//
// pScene's level drawn on a black background, for a canvas in pWindow.
//
//////////////////////////////////////////////////////////////////////////
void CIOXCanvasDraw::Init(Ptr<CWindow> pWindow, Ptr<CWindowTheme> pTheme, Ptr<CIOXScene> pScene, bool bVulkan)
{
	CVulkanDeviceSource*	pcDeviceSource;

	PreInit();

	CSceneCanvasDraw::Init(pTheme, NULL);
	muiBackground = IOX_BACKGROUND;
	UseVulkan(bVulkan);
	pcDeviceSource = dynamic_cast<CVulkanDeviceSource*>(pWindow->GetFactory());
	if (bVulkan && pcDeviceSource)
	{
		SetVulkanDevice(pcDeviceSource->GetVulkanDevice());
	}
	mpIOXScene = pScene;
	SetScene(mpIOXScene->GetScene(), IOX_LEVEL_FILE);
	PlaceView();

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXCanvasDraw::Class(void)
{
	CSceneCanvasDraw::Class();

	M_Pointer(mpIOXScene);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXCanvasDraw::Free(void)
{
	CSceneCanvasDraw::Free();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXCanvasDraw::IsVulkan(void) const
{
	return mbVulkan;
}


//////////////////////////////////////////////////////////////////////////
//
// The scene has moved: the canvas is drawn again at the next paint.
//
//////////////////////////////////////////////////////////////////////////
void CIOXCanvasDraw::Redraw(void)
{
	Changed();
}


//////////////////////////////////////////////////////////////////////////
//
// The view where the scene's eye is: IOX_EYE_Z - IOX_PLANE_Z in front of
// a target on the game's plane, looking straight along -z.
//
//////////////////////////////////////////////////////////////////////////
void CIOXCanvasDraw::PlaceView(void)
{
	msView.sTarget.Init(mpIOXScene->GetEyeX(), IOX_EYE_Y, IOX_PLANE_Z);
	msView.fYaw = 0.0f;
	msView.fPitch = 0.0f;
	msView.fRoll = 0.0f;
	msView.fDistance = IOX_EYE_Z - IOX_PLANE_Z;
	msView.fFOV = IOX_FIELD_OF_VIEW;
	PlaceCamera();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXCanvasDraw::Draw(Ptr<CCanvas> pCanvas)
{
	PlaceView();
	if (!CSceneCanvasDraw::Draw(pCanvas))
	{
		return false;
	}
	mpIOXScene->GetHud()->Draw(pCanvas);
	return true;
}

