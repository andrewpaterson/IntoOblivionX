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
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "SupportLib/ImageReader.h"
#include "WindowLib/Canvas.h"
#include "WindowLib/Window.h"
#include "WindowLib/WindowTick.h"
#include "WinRefLib/WinRefWindowFactory.h"
#include "IntoOblivionLib/IOXGame.h"
#include "IntoOblivionLib/IOXHud.h"
#include "IntoOblivionLib/IOXScene.h"
#include "IntoOblivionLib/IOXScreenContainer.h"
#include "IntoOblivionLib/IOXCanvasDraw.h"
#include "TestLib/Assert.h"


#define TEST_IOX_HUD_WIDTH		640
#define TEST_IOX_HUD_HEIGHT		480
#define TEST_IOX_HUD_MESHES		".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Meshes"
#define TEST_IOX_HUD_TEXTURES	".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Textures"
#define TEST_IOX_HUD_SEED		7


//Stops the window after a few ticks, by when it's been drawn.
class CTestIOXHudTick : public CWindowTick
{
CONSTRUCTABLE(CTestIOXHudTick);
DESTRUCTABLE(CTestIOXHudTick);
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
// The 8 bit channel iChannel of the pixel at x, y; iMissing if the image
// hasn't that channel.
//
//////////////////////////////////////////////////////////////////////////
static int32 TestIOXHudChannel(Ptr<CImage> pImage, int32 x, int32 y, size iChannel, int32 iMissing)
{
	CChannel*	pcChannel;
	uint8*		puiData;
	size		uiOffset;

	pcChannel = pImage->GetChannel(iChannel);
	if (pcChannel == NULL)
	{
		return iMissing;
	}
	puiData = (uint8*)pImage->GetData();
	uiOffset = ((size)y * (size)pImage->GetWidth() + (size)x) * pImage->GetPixelByteStride() + pcChannel->miByteOffset;
	return puiData[uiOffset];
}


//////////////////////////////////////////////////////////////////////////
//
// The pixel at x, y as 0xRRGGBB.
//
//////////////////////////////////////////////////////////////////////////
static int32 TestIOXHudColour(Ptr<CImage> pImage, int32 x, int32 y)
{
	return (TestIOXHudChannel(pImage, x, y, IMAGE_DIFFUSE_RED, 0) << 16) | (TestIOXHudChannel(pImage, x, y, IMAGE_DIFFUSE_GREEN, 0) << 8) | TestIOXHudChannel(pImage, x, y, IMAGE_DIFFUSE_BLUE, 0);
}


//////////////////////////////////////////////////////////////////////////
//
// Whether every pixel the texels from iLeft, iTop to iRight, iBottom of
// the picture szFile are drawn on (1 to 1, at iCanvasX, iCanvasY on
// pCanvasImage) shows the texel where the texel is opaque.  The number of
// opaque texels compared goes in piCompared.
//
//////////////////////////////////////////////////////////////////////////
static bool TestIOXHudDrawnAt(Ptr<CImage> pCanvasImage, int32 iCanvasX, int32 iCanvasY, const char* szFile, int32 iLeft, int32 iTop, int32 iRight, int32 iBottom, int32* piCompared)
{
	CFileUtil	cFileUtil;
	CChars		szFilename;
	Ptr<CImage>	pPicture;
	int32		x;
	int32		y;
	int32		iCompared;
	bool		bSame;

	szFilename.Init(TEST_IOX_HUD_TEXTURES);
	cFileUtil.AppendToPath(&szFilename, szFile);
	pPicture = ReadImage(LT_Transient, szFilename.Text());
	szFilename.Kill();
	if (pPicture.IsNull())
	{
		return false;
	}

	bSame = true;
	iCompared = 0;
	for (y = iTop; y < iBottom; y++)
	{
		for (x = iLeft; x < iRight; x++)
		{
			if (TestIOXHudChannel(pPicture, x, y, IMAGE_OPACITY, 255) == 255)
			{
				iCompared++;
				if (TestIOXHudColour(pPicture, x, y) != TestIOXHudColour(pCanvasImage, iCanvasX + x - iLeft, iCanvasY + y - iTop))
				{
					bSame = false;
				}
			}
		}
	}
	*piCompared = iCompared;
	return bSame;
}


//////////////////////////////////////////////////////////////////////////
//
// A number has as many digits as it's written with, 0 one.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXHudDigits(void)
{
	AssertInt(1, IOXHudDigits(0));
	AssertInt(1, IOXHudDigits(9));
	AssertInt(2, IOXHudDigits(10));
	AssertInt(2, IOXHudDigits(99));
	AssertInt(3, IOXHudDigits(100));
	AssertInt(5, IOXHudDigits(12345));
}


//////////////////////////////////////////////////////////////////////////
//
// The screen is the largest 4:3 rectangle in the middle of the area.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXHudScreenRectangle(void)
{
	SInt32Vec2	sPosition;
	SInt32Vec2	sSize;

	IOXScreenRectangle(&sPosition, &sSize, SInt32Vec2(0, 0), SInt32Vec2(640, 480));
	AssertInt(0, sPosition.x);
	AssertInt(0, sPosition.y);
	AssertInt(640, sSize.x);
	AssertInt(480, sSize.y);

	//Wide: black either side.
	IOXScreenRectangle(&sPosition, &sSize, SInt32Vec2(0, 0), SInt32Vec2(1920, 1080));
	AssertInt(240, sPosition.x);
	AssertInt(0, sPosition.y);
	AssertInt(1440, sSize.x);
	AssertInt(1080, sSize.y);

	//Tall: black above and below, and offset with the area.
	IOXScreenRectangle(&sPosition, &sSize, SInt32Vec2(10, 20), SInt32Vec2(800, 800));
	AssertInt(10, sPosition.x);
	AssertInt(120, sPosition.y);
	AssertInt(800, sSize.x);
	AssertInt(600, sSize.y);
}


//////////////////////////////////////////////////////////////////////////
//
// The HUD shows the player's lives and score and the high score, and the
// game's title only in the demo.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXHudUpdate(void)
{
	ObjectsInit();
	{
		CIOXGame		cGame;
		Ptr<CIOXHud>	pHud;

		cGame.Init(TEST_IOX_HUD_SEED);
		pHud = OTMalloc<CIOXHud>();
		AssertFalse(pHud->IsRead());
		AssertTrue(pHud->Read(TEST_IOX_HUD_TEXTURES));
		AssertTrue(pHud->IsRead());
		AssertInt(CCO_Unknown, pHud->GetColourOrder());

		cGame.msPlayer.iLives = 4;
		cGame.msPlayer.iScore = 1250;
		cGame.miHighScore = 20000;
		cGame.meState = IOXGS_Demo;
		cGame.miTitle = 1;
		pHud->Update(&cGame);
		AssertInt(4, pHud->GetLives());
		AssertInt(1250, pHud->GetScore());
		AssertInt(20000, pHud->GetHighScore());
		AssertInt(1, pHud->GetTitle());

		cGame.meState = IOXGS_Play;
		pHud->Update(&cGame);
		AssertInt(-1, pHud->GetTitle());
		cGame.meState = IOXGS_Dying;
		pHud->Update(&cGame);
		AssertInt(-1, pHud->GetTitle());

		pHud = NULL;
		cGame.Kill();
	}
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// Over the scene on a 640 by 480 canvas the pictures are drawn at their
// own size: the title in the middle, the panels along the bottom, and
// the numbers' digits where the 2003 game put them.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXHudDrawn(void)
{
	Ptr<CWinRefWindowFactory>	pNativeFactory;
	CFileUtil					cFileUtil;
	char						szDirectory[] = "Output" _FS_ "IOXHud";

	cFileUtil.RemoveDir(szDirectory);
	cFileUtil.TouchDir(szDirectory);

	ObjectsInit();
	{
		Ptr<CWindow>				pWindow;
		Ptr<CIOXScreenContainer>	pScreen;
		Ptr<CCanvas>				pCanvas;
		Ptr<CIOXCanvasDraw>			pDraw;
		Ptr<CIOXScene>				pScene;
		Ptr<CWindowTheme>			pTheme;
		Ptr<CImage>					pPixels;
		CPointer					pNull;
		CIOXGame					cGame;
		int32						iCompared;

		cGame.Init(TEST_IOX_HUD_SEED);
		cGame.msPlayer.iLives = 3;
		cGame.msPlayer.iScore = 1234;
		cGame.miHighScore = 98765;
		cGame.meState = IOXGS_Demo;
		cGame.miTitle = 0;

		pNativeFactory = OTMalloc<CWinRefWindowFactory>(&gcMemoryAllocator, TEST_IOX_HUD_WIDTH, TEST_IOX_HUD_HEIGHT, szDirectory);
		pWindow = OTMalloc<CWindow>("Into Oblivion", &pNativeFactory, OTMalloc<CTestIOXHudTick>(), pNull, CFT_RGBX, CCO_BGR, CRGB_24bit, ARGB_8bit);  //As the app's.
		ORoot()->Add(pWindow);

		pScene = OTMalloc<CIOXScene>();
		AssertTrue(pScene->Read(TEST_IOX_HUD_MESHES, TEST_IOX_HUD_TEXTURES));
		pScene->GetHud()->Update(&cGame);
		pTheme = OTMalloc<CWindowTheme>(Ptr<CFont>());
		pTheme->SetColour(TC_Editor, Set32BitColour((uint8)0, (uint8)0, (uint8)0));
		pDraw = OTMalloc<CIOXCanvasDraw>(pWindow, pTheme, pScene, false);

		pCanvas = OTMalloc<CCanvas>(pWindow, pDraw);
		pCanvas->SetAlignment(CSH_Stretch, CSV_Stretch);
		pScreen = OTMalloc<CIOXScreenContainer>(pWindow);
		pScreen->SetAlignment(CSH_Stretch, CSV_Stretch);
		pScreen->AddComponent(pCanvas);
		pWindow->SetContainer(pScreen);
		pWindow->Show();

		AssertInt(TEST_IOX_HUD_WIDTH, pCanvas->GetActualSize().x);
		AssertInt(TEST_IOX_HUD_HEIGHT, pCanvas->GetActualSize().y);
		AssertInt(pCanvas->GetColourOrder(), pScene->GetHud()->GetColourOrder());
		pPixels = pCanvas->ReadPixels();
		AssertTrue(pPixels.IsNotNull());

		//title1 is 256 square, already half the screen's height, so it's drawn at its own size in the middle.
		AssertTrue(TestIOXHudDrawnAt(pPixels, 192, 112, "title1.png", 0, 0, 256, 256, &iCompared));
		AssertTrue(iCompared > 1000);

		//The left panel's left half (511 pixels from 512 texels only moves the right half), above the numbers.
		AssertTrue(TestIOXHudDrawnAt(pPixels, 0, 384, "interfaceleft.png", 0, 0, 250, 58, &iCompared));
		AssertTrue(iCompared > 1000);

		//The digits: 3 lives at 80; 1234 ending at 208; 98765 ending at 384.
		AssertTrue(TestIOXHudDrawnAt(pPixels, 80, 442, "font.png", 3 * 16, 0, 4 * 16, 16, &iCompared));
		AssertTrue(iCompared > 10);
		AssertTrue(TestIOXHudDrawnAt(pPixels, 144, 442, "font.png", 1 * 16, 0, 2 * 16, 16, &iCompared));
		AssertTrue(iCompared > 10);
		AssertTrue(TestIOXHudDrawnAt(pPixels, 192, 442, "font.png", 4 * 16, 0, 5 * 16, 16, &iCompared));
		AssertTrue(iCompared > 10);
		AssertTrue(TestIOXHudDrawnAt(pPixels, 304, 442, "font.png", 9 * 16, 0, 10 * 16, 16, &iCompared));
		AssertTrue(iCompared > 10);
		AssertTrue(TestIOXHudDrawnAt(pPixels, 368, 442, "font.png", 5 * 16, 0, 6 * 16, 16, &iCompared));
		AssertTrue(iCompared > 10);

		pPixels = NULL;
		pDraw = NULL;
		pCanvas = NULL;
		pScreen = NULL;
		pTheme = NULL;
		pScene = NULL;
		ORoot()->Remove(pWindow);
		pWindow = NULL;
		cGame.Kill();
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
void TestIOXHud(void)
{
	BeginTests();

	TestIOXHudDigits();
	TestIOXHudScreenRectangle();
	TestIOXHudUpdate();
	TestIOXHudDrawn();

	TestStatistics();
}

