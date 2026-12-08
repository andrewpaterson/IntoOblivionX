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
#include "BaseLib/FileUtil.h"
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/Logger.h"
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "WindowLib/Canvas.h"
#include "WindowLib/GridContainer.h"
#include "WindowLib/Window.h"
#include "WindowLib/WindowTick.h"
#include "WinRefLib/WinRefWindowFactory.h"
#include "IntoOblivionLib/IOXScene.h"
#include "IntoOblivionLib/IOXCanvasDraw.h"
#include "TestLib/Assert.h"


#define TEST_IOX_WIDTH		640
#define TEST_IOX_HEIGHT		480
#define TEST_IOX_MESHES		".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Meshes"


//Stops the window after a few ticks, by when it's been drawn.
class CTestIOXSceneTick : public CWindowTick
{
CONSTRUCTABLE(CTestIOXSceneTick);
DESTRUCTABLE(CTestIOXSceneTick);
protected:
	int32	miTicks;

public:
	void Init(void)
	{
		PreInit();
		CWindowTick::Init();
		miTicks = 0;
		PostInit();
	}

	void Class(void) override
	{
		CWindowTick::Class();
		U_Int32(miTicks);
	}

	void Tick(Ptr<CWindow> pWindow, int64 iUpdateTimeInMillieconds, int64 iTotalTimeInMillieconds) override
	{
		miTicks++;
		if (miTicks == 3)
		{
			pWindow->Stop();
		}
	}
};


//////////////////////////////////////////////////////////////////////////
//
// How many of the draw's pixels (B, G, R, X) aren't the black background.
//
//////////////////////////////////////////////////////////////////////////
static int32 TestIOXSceneLit(Ptr<CImage> pImage)
{
	uint32*	puiPixels;
	int32	iCount;
	int32	i;
	int32	iPixels;

	puiPixels = (uint32*)pImage->GetData();
	iPixels = (int32)(pImage->GetWidth() * pImage->GetHeight());
	iCount = 0;
	for (i = 0; i < iPixels; i++)
	{
		if ((puiPixels[i] & 0xFFFFFF) != 0)
		{
			iCount++;
		}
	}
	return iCount;
}


//////////////////////////////////////////////////////////////////////////
//
// LevelOne reads with its one camera and its three lights, and the eye
// starts where the level does.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXSceneRead(void)
{
	ObjectsInit();
	{
		Ptr<CIOXScene>	pScene;
		SLogConfig		sLogConfig;

		pScene = OMalloc<CIOXScene>();
		AssertFloat(IOX_LEVEL_START, pScene->GetEyeX(), 3);
		AssertTrue(pScene->GetScene()->mapInstances.IsEmpty());

		sLogConfig = gcLogger.SetSilent();
		AssertFalse(pScene->Read("Nowhere"));
		gcLogger.SetConfig(&sLogConfig);
		AssertTrue(pScene->GetScene()->mapInstances.IsEmpty());
		AssertTrue(pScene->Read(TEST_IOX_MESHES));
		AssertTrue(pScene->GetScene()->mapInstances.NumElements() > 0);
		AssertSize(1, pScene->GetScene()->mapCameras.NumElements());
		AssertSize(3, pScene->GetScene()->mapLights.NumElements());

		pScene->SetEyeX(3300.0f);
		AssertFloat(3300.0f, pScene->GetEyeX(), 3);
	}
	ObjectsFlush();
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// The level drawn in a 640 by 480 window with no screen, by the
// rasteriser, from the 2003 eye: the screen's plane at z -48 is 280.2
// units across and 210.2 up (PortPlan.txt step 0), centred on the eye's
// x and 60 up, and something of the level is in the middle.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXSceneDrawn(void)
{
	Ptr<CWinRefWindowFactory>	pNativeFactory;
	CFileUtil					cFileUtil;
	char						szDirectory[] = "Output" _FS_ "IOXScene";

	cFileUtil.RemoveDir(szDirectory);
	cFileUtil.TouchDir(szDirectory);

	ObjectsInit();
	{
		Ptr<CWindow>			pWindow;
		Ptr<CGridContainer>		pGrid;
		Ptr<CCanvas>			pCanvas;
		Ptr<CIOXCanvasDraw>		pDraw;
		Ptr<CIOXScene>			pScene;
		Ptr<CWindowTheme>		pTheme;
		Ptr<CImage>				pImage;
		CPointer				pNull;
		SFloat32Vec3			sTopLeft;
		SFloat32Vec3			sBottomRight;

		pNativeFactory = OMalloc<CWinRefWindowFactory>(&gcMemoryAllocator, TEST_IOX_WIDTH, TEST_IOX_HEIGHT, szDirectory);
		pWindow = OMalloc<CWindow>("Into Oblivion", &pNativeFactory, OMalloc<CTestIOXSceneTick>(), pNull, CFT_RGB, CCO_RGB, CRGB_24bit, ARGB_None);
		ORoot()->Add(pWindow);

		pScene = OMalloc<CIOXScene>();
		AssertTrue(pScene->Read(TEST_IOX_MESHES));
		pTheme = OMalloc<CWindowTheme>(Ptr<CFont>());
		pTheme->SetColour(TC_Editor, Set32BitColour((uint8)0, (uint8)0, (uint8)0));
		pDraw = OMalloc<CIOXCanvasDraw>(pWindow, pTheme, pScene, false);
		AssertFalse(pDraw->IsVulkan());

		pCanvas = OMalloc<CCanvas>(pWindow, pDraw);
		pCanvas->SetAlignment(CSH_Stretch, CSV_Stretch);
		pGrid = OMalloc<CGridContainer>(pWindow);
		pGrid->SetAlignment(CSH_Stretch, CSV_Stretch);
		pGrid->AddComponent(pCanvas, 0, 0, 1, 1, 1, 1);
		pWindow->SetContainer(pGrid);
		pWindow->Show();

		pImage = pDraw->GetImage();
		AssertTrue(pImage.IsNotNull());
		AssertInt(TEST_IOX_WIDTH, (int32)pImage->GetWidth());
		AssertInt(TEST_IOX_HEIGHT, (int32)pImage->GetHeight());
		AssertTrue(TestIOXSceneLit(pImage) > (TEST_IOX_WIDTH * TEST_IOX_HEIGHT) / 10);

		//The middles of the corner pixels, half a pixel (0.44 units) in from the edges.
		AssertTrue(pDraw->ScreenToPlane(0, 0, &sTopLeft));
		AssertTrue(pDraw->ScreenToPlane(TEST_IOX_WIDTH - 1, TEST_IOX_HEIGHT - 1, &sBottomRight));
		AssertFloat3(SFloat32Vec3(10.095f, 164.874f, -48.0f), &sTopLeft, 2);
		AssertFloat3(SFloat32Vec3(289.905f, -44.874f, -48.0f), &sBottomRight, 2);

		pScene->SetEyeX(3300.0f);
		pDraw->PlaceView();
		AssertTrue(pDraw->ScreenToPlane(0, 0, &sTopLeft));
		AssertFloat3(SFloat32Vec3(3160.095f, 164.874f, -48.0f), &sTopLeft, 2);

		pImage = NULL;
		pDraw = NULL;
		pCanvas = NULL;
		pGrid = NULL;
		pTheme = NULL;
		pScene = NULL;
		ORoot()->Remove(pWindow);
		pWindow = NULL;
	}
	AssertTrue(ORoot()->RemoveAll());
	pNativeFactory = NULL;
	ObjectsFlush();
	ObjectsKill();

	cFileUtil.RemoveDir(szDirectory);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void TestIOXScene(void)
{
	BeginTests();

	TestIOXSceneRead();
	TestIOXSceneDrawn();

	TestStatistics();
}

