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
#include "BaseLib/GlobalMemoryAllocator.h"
#include "BaseLib/Logger.h"
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "WindowLib/Canvas.h"
#include "WindowLib/GridContainer.h"
#include "WindowLib/Window.h"
#include "WindowLib/WindowTick.h"
#include "WinRefLib/WinRefWindowFactory.h"
#include "IntoOblivionLib/IOXGame.h"
#include "IntoOblivionLib/IOXScene.h"
#include "IntoOblivionLib/IOXCanvasDraw.h"
#include "TestLib/Assert.h"


#define TEST_IOX_WIDTH		640
#define TEST_IOX_HEIGHT		480
#define TEST_IOX_MESHES		".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Meshes"
#define TEST_IOX_TEXTURES	".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Textures"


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

		pScene = OTMalloc<CIOXScene>();
		AssertFloat(IOX_LEVEL_START, pScene->GetEyeX(), 3);
		AssertTrue(pScene->GetScene()->mapInstances.IsEmpty());

		sLogConfig = gcLogger.SetSilent();
		AssertFalse(pScene->Read("Nowhere", TEST_IOX_TEXTURES));
		gcLogger.SetConfig(&sLogConfig);
		AssertTrue(pScene->GetScene()->mapInstances.IsEmpty());
		AssertTrue(pScene->Read(TEST_IOX_MESHES, TEST_IOX_TEXTURES));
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
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// The scene follows the game: an instance for each thing at its matrix,
// the dragon's head and tail pieces, the slider's three parts, a laser
// only while it's on, the ship and its orbs while it's alive, the boss's
// parts as it's broken, and the sparks, explosions and stars as
// particles.  Taken away, the instances are kept by the scene hidden.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXSceneUpdate(void)
{
	ObjectsInit();
	{
		Ptr<CIOXScene>		pScene;
		Ptr<CInstance>		pInstance;
		Ptr<CConnection>	pConnection;
		Ptr<CConnection>	pTopCannon;
		CIOXGame			cGame;
		SFloat32Vec3		sPosition;
		float32				fTopX;

		pScene = OTMalloc<CIOXScene>();
		ORoot()->Add(pScene);
		AssertTrue(pScene->Read(TEST_IOX_MESHES, TEST_IOX_TEXTURES));
		AssertTrue(pScene->GetScene()->mapInstances.NumElements() > IOXBP_Count);

		cGame.Init(7);
		pScene->Update(&cGame);
		AssertSize(0, pScene->NumShown(IOXM_Player));
		AssertLong(1000, pScene->GetStars()->NumParticles());
		AssertLong(0, pScene->GetSparks()->NumParticles());
		AssertFalse(pScene->GetBossPart(IOXBP_Undamaged)->IsShown());

		cGame.GetControls()->bStart = true;
		cGame.Step();
		cGame.msPlayer.iPower = 5;
		cGame.Step();
		sPosition = SFloat32Vec3(200.0f, 80.0f, IOX_PLANE_Z);
		cGame.mcTurrets.Add(&sPosition, true);
		cGame.mcTurrets.Add(&sPosition, false);
		cGame.mcDragons.Add(&sPosition);
		cGame.mcSliders.Add(&sPosition, 190.0f, 280.0f, true);
		cGame.mcLasers.Add(&sPosition);
		cGame.mcPowerUps.Add(&sPosition);
		cGame.mcBullets.Add(IOXBT_BigBoss, &sPosition, &sPosition);
		sPosition.y = 30.0f;
		cGame.mcEffects.AddExplosion(&sPosition);
		cGame.mcEffects.AddParticles(&sPosition, 5, &cGame.mcRandom);
		pScene->Update(&cGame);

		AssertFloat(cGame.mcLevel.GetX(), pScene->GetEyeX(), 3);
		AssertSize(1, pScene->NumShown(IOXM_Player));
		AssertSize(2, pScene->NumShown(IOXM_Orb));
		AssertSize(2, pScene->NumShown(IOXM_Turret));
		AssertSize(1, pScene->NumShown(IOXM_DragonHead));
		AssertSize(13, pScene->NumShown(IOXM_DragonTail));
		AssertSize(1, pScene->NumShown(IOXM_SliderRail));
		AssertSize(1, pScene->NumShown(IOXM_SliderLeft));
		AssertSize(1, pScene->NumShown(IOXM_SliderRight));
		AssertSize(0, pScene->NumShown(IOXM_Laser));
		AssertSize(1, pScene->NumShown(IOXM_Cannister));
		AssertSize(1, pScene->NumShown(IOXM_BigBossBullet));
		AssertLong(1, pScene->GetExplosions()->NumParticles());
		AssertLong(5, pScene->GetSparks()->NumParticles());
		AssertFloat(IOX_STAR_Z, *pScene->GetStars()->mafPositions.Get(2), 3);

		//At the matrix the game has, the ship's own.
		pConnection = pScene->GetInstances(IOXM_Player)->GetShown(0)->mapConnections.Get(0);
		AssertFloat3(cGame.msPlayer.GetPosition(), (SFloat32Vec3*)&pConnection->msWorldMatrix.pos, 3);
		pConnection = pScene->GetInstances(IOXM_Turret)->GetShown(1)->mapConnections.Get(0);
		AssertFloat(-1.0f, pConnection->msLocalMatrix.y.y, 3);

		//The explosion starts on its strip's first frame, upside down, as 2003's did.
		AssertFloat(0.0f, *pScene->GetExplosions()->mafCells.Get(0), 2);
		AssertTrue(*pScene->GetExplosions()->mafCells.Get(1) > *pScene->GetExplosions()->mafCells.Get(3));

		//Gone, they're hidden spares.
		cGame.mcTurrets.Clear();
		cGame.mcDragons.Clear();
		cGame.mcEffects.Clear();
		pScene->Update(&cGame);
		AssertSize(0, pScene->NumShown(IOXM_Turret));
		AssertSize(0, pScene->NumShown(IOXM_DragonTail));
		AssertLong(0, pScene->GetExplosions()->NumParticles());
		pInstance = pScene->GetInstances(IOXM_Player)->GetShown(0);
		AssertTrue(pInstance->IsShown());

		//The boss: its body and cannons, then broken and its eye white.
		cGame.mcBoss.Spawn(6180.0f);
		pScene->Update(&cGame);
		AssertTrue(pScene->GetBossPart(IOXBP_Undamaged)->IsShown());
		AssertTrue(pScene->GetBossPart(IOXBP_TopCannon)->IsShown());
		AssertTrue(pScene->GetBossPart(IOXBP_TopBomb)->IsShown());
		AssertFalse(pScene->GetBossPart(IOXBP_Damaged)->IsShown());
		pConnection = pScene->GetBossPart(IOXBP_Undamaged)->mapConnections.Get(0);
		AssertFloat3(cGame.mcBoss.GetPosition(), (SFloat32Vec3*)&pConnection->msWorldMatrix.pos, 3);
		pTopCannon = pScene->GetBossPart(IOXBP_TopCannon)->mapConnections.Get(0);
		AssertTrue(pTopCannon->mpParent.IsNotNull());

		cGame.mcBoss.msMatrix.Identity();
		cGame.mcBoss.msMatrix.pos.Init(6100.0f, 90.0f, IOX_PLANE_Z, 1.0f);
		pScene->Update(&cGame);
		AssertFloat(6100.0f + 9.816f, pTopCannon->msWorldMatrix.pos.x, 2);
		AssertFloat(120.0f, pTopCannon->msWorldMatrix.pos.y, 2);
		fTopX = pScene->GetBossPart(IOXBP_TopBomb)->mapConnections.Get(0)->msWorldMatrix.pos.x;
		cGame.mcBoss.mfTopBombX = -20.0f;
		cGame.mcBoss.mbTopCannon = false;
		cGame.mcBoss.mbBottomCannon = false;
		cGame.mcBoss.mbFrontCannon = false;
		cGame.mcBoss.mbWhiteEyeShown = true;
		pScene->Update(&cGame);
		AssertFloat(fTopX - 20.0f, pScene->GetBossPart(IOXBP_TopBomb)->mapConnections.Get(0)->msWorldMatrix.pos.x, 2);
		AssertFalse(pScene->GetBossPart(IOXBP_Undamaged)->IsShown());
		AssertFalse(pScene->GetBossPart(IOXBP_TopCannon)->IsShown());
		AssertTrue(pScene->GetBossPart(IOXBP_Damaged)->IsShown());
		AssertTrue(pScene->GetBossPart(IOXBP_WhiteEye)->IsShown());
		pConnection = pScene->GetBossPart(IOXBP_WhiteEye)->mapConnections.Get(0);
		AssertFloat(6100.0f, pConnection->msWorldMatrix.pos.x, 3);

		cGame.mcBoss.Remove();
		cGame.msPlayer.bDead = true;
		pScene->Update(&cGame);
		AssertFalse(pScene->GetBossPart(IOXBP_Damaged)->IsShown());
		AssertSize(0, pScene->NumShown(IOXM_Player));
		AssertSize(0, pScene->NumShown(IOXM_Orb));
		AssertFalse(pInstance->IsShown());

		cGame.Kill();
		ORoot()->Remove(pScene);
	}
	ObjectsFlush();
	ObjectsKill();
}


////////////////////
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

		pNativeFactory = OTMalloc<CWinRefWindowFactory>(&gcMemoryAllocator, TEST_IOX_WIDTH, TEST_IOX_HEIGHT, szDirectory);
		pWindow = OTMalloc<CWindow>("Into Oblivion", &pNativeFactory, OTMalloc<CTestIOXSceneTick>(), pNull, CFT_RGB, CCO_RGB, CRGB_24bit, ARGB_None);
		ORoot()->Add(pWindow);

		pScene = OTMalloc<CIOXScene>();
		AssertTrue(pScene->Read(TEST_IOX_MESHES, TEST_IOX_TEXTURES));
		pTheme = OTMalloc<CWindowTheme>(Ptr<CFont>());
		pTheme->SetColour(TC_Editor, Set32BitColour((uint8)0, (uint8)0, (uint8)0));
		pDraw = OTMalloc<CIOXCanvasDraw>(pWindow, pTheme, pScene, false);
		AssertFalse(pDraw->IsVulkan());

		pCanvas = OTMalloc<CCanvas>(pWindow, pDraw);
		pCanvas->SetAlignment(CSH_Stretch, CSV_Stretch);
		pGrid = OTMalloc<CGridContainer>(pWindow);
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
	TestIOXSceneUpdate();
	TestIOXSceneDrawn();

	TestStatistics();
}

