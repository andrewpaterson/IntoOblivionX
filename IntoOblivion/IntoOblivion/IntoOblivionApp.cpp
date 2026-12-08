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
#include <stdlib.h>
#include <time.h>
#include "BaseLib/FileUtil.h"
#include "BaseLib/Logger.h"
#include "BaseLib/TypeNames.h"
#include "BaseLib/TypeConverter.h"
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/GlobalDataTypesIO.h"
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "SupportLib/ColourARGB32.h"
#include "SupportLib/PNGWriter.h"
#include "WindowLib/ClearCanvasDraw.h"
#include "IntoOblivionTick.h"
#include "IntoOblivionApp.h"


#define IOX_SNAPSHOT_VARIABLE		"IOX_SNAPSHOT"
#define IOX_SNAPSHOT_X_VARIABLE		"IOX_SNAPSHOT_X"
#define IOX_EXIT_VARIABLE			"IOX_EXIT"
#define IOX_NO_VULKAN_VARIABLE		"IOX_NO_VULKAN"


//////////////////////////////////////////////////////////////////////////
//
// Before it is set up.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Init(void)
{
	PreInit();

	mbValid = false;
	mbInputs = false;
	mbGame = false;
	mbExit = false;
	miSnapshotTicks = (getenv(IOX_SNAPSHOT_VARIABLE) != NULL) ? INTO_OBLIVION_SNAPSHOT_TICKS : -1;

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
// The window, the level in it and its input.  The devices are described
// by the XML in szInputDirectory; pcNativeInput (the platform's keyboard
// and mouse) is added to them.  Run fails if anything here did.  Call it
// once the app is in the root, so that what is made here is built under
// the root rather than as an unrooted graph.
//
//////////////////////////////////////////////////////////////////////////
bool CIntoOblivionApp::Setup(CNativeWindowFactory* pcNativeFactory, CNativeInput* pcNativeInput, const char* szInputDirectory)
{
	const char*		szSnapshotX;
	ARGB32			sBlack;
	uint32			uiSeed;

	sBlack = Set32BitColour((uint8)0, (uint8)0, (uint8)0);
	mpWindow = OMalloc<CWindow>("Into Oblivion", pcNativeFactory, OMalloc<CIntoOblivionTick>(this), OMalloc<CClearCanvasDraw>(sBlack), CFT_RGBX, CCO_BGR, CRGB_24bit, ARGB_8bit);
	mpWindow->SetContinuous(true);

	uiSeed = (miSnapshotTicks >= 0) ? INTO_OBLIVION_SNAPSHOT_SEED : (uint32)time(NULL);
	mcGame.Init(uiSeed);
	mbGame = true;
	mpScene = OMalloc<CIOXScene>();
	mbValid = mcGame.Read(INTO_OBLIVION_MESH_DIRECTORY) && mpScene->Read(INTO_OBLIVION_MESH_DIRECTORY, INTO_OBLIVION_TEXTURE_DIRECTORY);
	if (mbValid)
	{
		szSnapshotX = getenv(IOX_SNAPSHOT_X_VARIABLE);
		if ((miSnapshotTicks >= 0) && (szSnapshotX != NULL))
		{
			mcGame.mcLevel.SetX((float32)atof(szSnapshotX));
		}
		mpScene->Update(&mcGame);

		//Nothing in the window is a widget, so the theme has no font: it only gives the scene its background.
		mpTheme = OMalloc<CWindowTheme>(Ptr<CFont>());
		mpTheme->SetColour(TC_Editor, sBlack);
		mpDraw = OMalloc<CIOXCanvasDraw>(mpWindow, mpTheme, mpScene, getenv(IOX_NO_VULKAN_VARIABLE) == NULL);
		mpCanvas = OMalloc<CCanvas>(mpWindow, mpDraw);
		mpCanvas->SetAlignment(CSH_Stretch, CSV_Stretch);
		mpCanvas->SetCanGetFocus(true);
		mpCanvas->AddInputAction(IAF_KeyDown, "Escape", this, &CIntoOblivionApp::EscapeAction);

		mpMain = OMalloc<CGridContainer>(mpWindow);
		mpMain->SetAlignment(CSH_Stretch, CSV_Stretch);
		mpMain->AddComponent(mpCanvas, 0, 0, 1, 1, 1, 1);
		mpWindow->SetContainer(mpMain);

		mpInput = OMalloc<CInput>((CNativeInput*)NULL);
		mbValid = mpInput->Read((char*)szInputDirectory);
		mpInput->AddNativeInput(pcNativeInput);
		mpInputSource = OMalloc<CWindowInputSource>(mpInput);
		mcComponentInput.Init(&mpInputSource, &mpWindow);
		mbInputs = true;
		mcComponentInput.AddKeyboards();
		mcComponentInput.AddMice();
		mpWindow->SetComponentInput(&mcComponentInput);

		mpWindow->SetWindowSize(INTO_OBLIVION_WIDTH, INTO_OBLIVION_HEIGHT);
		mpWindow->GetFocus()->SetFocus(mpCanvas);
	}
	return mbValid;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Class(void)
{
	M_Pointer(mpWindow);
	M_Pointer(mpTheme);
	M_Pointer(mpMain);
	U_Unknown(CIOXGame, mcGame);
	M_Pointer(mpScene);
	M_Pointer(mpDraw);
	M_Pointer(mpCanvas);
	M_Pointer(mpInput);
	M_Pointer(mpInputSource);
	U_Data(CComponentInput, mcComponentInput);
	U_Bool(mbValid);
	U_Bool(mbInputs);
	U_Bool(mbGame);
	U_Bool(mbExit);
	U_Int32(miSnapshotTicks);
}


//////////////////////////////////////////////////////////////////////////
//
// Only this object's own members: the window and the input may already
// be freed.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Free(void)
{
	if (mbInputs)
	{
		mcComponentInput.Kill();
	}
	if (mbGame)
	{
		mcGame.Kill();
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIntoOblivionApp::Save(CObjectWriter* pcFile)
{
	return false;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIntoOblivionApp::Load(CObjectReader* pcFile)
{
	return false;
}


//////////////////////////////////////////////////////////////////////////
//
// Runs the window until it is closed (if Setup worked), then takes the
// component input out of the window.
//
//////////////////////////////////////////////////////////////////////////
bool CIntoOblivionApp::Run(void)
{
	if (mbValid)
	{
		mpWindow->Show();
	}

	if (mbInputs)
	{
		mpWindow->SetComponentInput(NULL);
	}
	return mbValid;
}


//////////////////////////////////////////////////////////////////////////
//
// The window's tick: the game goes on by the time that's passed, unless
// a snapshot is waited for.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Tick(Ptr<CWindow> pWindow, int64 iUpdateTimeInMilliseconds)
{
	if (miSnapshotTicks >= 0)
	{
		Snapshot(pWindow);
	}
	else
	{
		Play(iUpdateTimeInMilliseconds);
	}
	if (mbExit)
	{
		pWindow->Stop();
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The game advanced by iMilliseconds (CIOXGame::Advance plays a long
// pause as a short one), and the scene made to show it.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Play(int64 iMilliseconds)
{
	mcGame.Advance((float32)iMilliseconds / 1000.0f);
	mpScene->Update(&mcGame);
	mpDraw->Redraw();
}


//////////////////////////////////////////////////////////////////////////
//
// Counts the ticks down, then saves the window as IOX_SNAPSHOT's file.
// With IOX_EXIT the window then closes.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Snapshot(Ptr<CWindow> pWindow)
{
	CFileUtil		cFileUtil;
	const char*		szFilename;

	if (miSnapshotTicks == 0)
	{
		szFilename = getenv(IOX_SNAPSHOT_VARIABLE);
		cFileUtil.TouchDir(szFilename, true);
		SavePNG(pWindow->GetCanvas()->ReadPixels(), (char*)szFilename);
		mbExit = mbExit || (getenv(IOX_EXIT_VARIABLE) != NULL);
	}
	else
	{
		mpDraw->Redraw();
	}
	miSnapshotTicks--;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::EscapeAction(SComponentInputEvent* psEvent)
{
	mbExit = true;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void InitIntoOblivionGlobals(void)
{
	gcLogger.Init();
	TypesInit();
	TypeConverterInit();
	MemoryInit();
	DataIOInit();
	ObjectsInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void KillIntoOblivionGlobals(void)
{
	ObjectsFlush();
	ObjectsKill();
	DataIOKill();
	MemoryKill();
	TypeConverterKill();
	TypesKill();
	gcLogger.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// The app (its window and input) is held by the root while it runs on
// the host's window factory and input.  szInputDirectory has
// WinInputLib's XML device descriptions.
//
//////////////////////////////////////////////////////////////////////////
bool RunIntoOblivionApp(CNativeWindowFactory* pcNativeFactory, CNativeInput* pcNativeInput, const char* szInputDirectory)
{
	Ptr<CIntoOblivionApp>	pApp;
	bool					bResult;

	pApp = OMalloc<CIntoOblivionApp>();
	ORoot()->Add(pApp);
	bResult = pApp->Setup(pcNativeFactory, pcNativeInput, szInputDirectory);
	bResult = bResult && pApp->Run();
	ORoot()->Remove(pApp);
	pApp = NULL;
	return bResult;
}

