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
#include "BaseLib/StringHelper.h"
#include "BaseLib/TypeNames.h"
#include "BaseLib/TypeConverter.h"
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/GlobalDataTypesIO.h"
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "SupportLib/ColourARGB32.h"
#include "SupportLib/PNGWriter.h"
#include "ThreadLib/ProcessFork.h"
#include "WindowLib/ClearCanvasDraw.h"
#include "IntoOblivionTick.h"
#include "IntoOblivionApp.h"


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
	mbQuitting = false;
	mcInput.Init();
	mszScoreFile.Init();
	mszSnapshot.Init();
	mszSnapshotX.Init();
	mbSnapshotExit = false;
	mbVulkan = true;
	mbFullscreen = false;
	miSnapshotTicks = -1;

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
// The class's comment says what they are.  One it doesn't have, or that
// has no value after it, does nothing.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::ReadArguments(int argc, char* argv[])
{
	int		i;

	for (i = 1; i < argc; i++)
	{
		if (StringCompare(argv[i], INTO_OBLIVION_ARGUMENT_EXIT) == 0)
		{
			mbSnapshotExit = true;
		}
		else if (StringCompare(argv[i], INTO_OBLIVION_ARGUMENT_NO_VULKAN) == 0)
		{
			mbVulkan = false;
		}
		else if (StringCompare(argv[i], INTO_OBLIVION_ARGUMENT_FULLSCREEN) == 0)
		{
			mbFullscreen = true;
		}
		else if (i + 1 < argc)
		{
			if (StringCompare(argv[i], INTO_OBLIVION_ARGUMENT_SNAPSHOT) == 0)
			{
				mszSnapshot.Set(argv[i + 1]);
				miSnapshotTicks = INTO_OBLIVION_SNAPSHOT_TICKS;
			}
			else if (StringCompare(argv[i], INTO_OBLIVION_ARGUMENT_SNAPSHOT_X) == 0)
			{
				mszSnapshotX.Set(argv[i + 1]);
			}
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The window, the level in it, its sound and its input.  The devices are
// described by the XML in szInputDirectory; pcNativeInput (the platform's
// keyboard and mouse) is added to them.  pcSoundFactory gives the window
// its sound mixer; NULL for no sound.  Run fails if anything here did.  Call it
// once the app is in the root, so that what is made here is built under
// the root rather than as an unrooted graph.
//
//////////////////////////////////////////////////////////////////////////
bool CIntoOblivionApp::Setup(CNativeWindowFactory* pcNativeFactory, CNativeSoundFactory* pcSoundFactory, CNativeInput* pcNativeInput, const char* szInputDirectory, int argc, char* argv[])
{
	ARGB32			sBlack;
	uint32			uiSeed;

	ReadArguments(argc, argv);
	sBlack = Set32BitColour((uint8)0, (uint8)0, (uint8)0);
	mpWindow = OTMalloc<CWindow>("Into Oblivion", pcNativeFactory, pcSoundFactory, OTMalloc<CIntoOblivionTick>(this), OTMalloc<CClearCanvasDraw>(sBlack), CFT_RGBX, CCO_BGR, CRGB_24bit, ARGB_8bit);
	mpWindow->SetContinuous(true);
	mpWindow->SetCloseApprover(this, &CIntoOblivionApp::ApproveClose);

	uiSeed = (miSnapshotTicks >= 0) ? INTO_OBLIVION_SNAPSHOT_SEED : (uint32)time(NULL);
	mcGame.Init(uiSeed);
	mbGame = true;
	mpScene = OTMalloc<CIOXScene>();
	mpAudio = OTMalloc<CIOXAudio>(mpWindow->GetSoundMixer());
	mbValid = mcGame.Read(INTO_OBLIVION_MESH_DIRECTORY) && mpScene->Read(INTO_OBLIVION_MESH_DIRECTORY, INTO_OBLIVION_TEXTURE_DIRECTORY) &&
			  mpAudio->Read(INTO_OBLIVION_SOUND_DIRECTORY, INTO_OBLIVION_MUSIC_DIRECTORY);
	if (mbValid)
	{
		if (miSnapshotTicks < 0)
		{
			ReadProgramFiles();
		}
		if ((miSnapshotTicks >= 0) && !mszSnapshotX.Empty())
		{
			mcGame.mcLevel.SetX((float32)atof(mszSnapshotX.Text()));
		}
		mpScene->Update(&mcGame);

		//Nothing in the window is a widget, so the theme has no font: it only gives the scene its background.
		mpTheme = OTMalloc<CWindowTheme>(Ptr<CFont>());
		mpTheme->SetColour(TC_Editor, sBlack);
		mpDraw = OTMalloc<CIOXCanvasDraw>(mpWindow, mpTheme, mpScene, mbVulkan);
		mpCanvas = OTMalloc<CCanvas>(mpWindow, mpDraw);
		mpCanvas->SetAlignment(CSH_Stretch, CSV_Stretch);
		mpCanvas->SetCanGetFocus(true);
		mpCanvas->AddInputAction(IAF_KeyDown, "Escape", this, &CIntoOblivionApp::EscapeAction);

		mpMain = OTMalloc<CIOXScreenContainer>(mpWindow);
		mpMain->SetAlignment(CSH_Stretch, CSV_Stretch);
		mpMain->AddComponent(mpCanvas);
		mpWindow->SetContainer(mpMain);

		//noinspection DuplicatedCode: each app makes its own input, with the devices it takes.
		mpInput = OTMalloc<CInput>((CNativeInput*)NULL);
		mbValid = mpInput->Read((char*)szInputDirectory);
		mpInput->AddNativeInput(pcNativeInput);
		mpInputSource = OTMalloc<CWindowInputSource>(mpInput);
		mcComponentInput.Init(&mpInputSource, &mpWindow);
		mbInputs = true;
		mcComponentInput.AddKeyboards();
		mcComponentInput.AddMice();
		mcComponentInput.AddGamepads();
		mpWindow->SetComponentInput(&mcComponentInput);

		//Alt+Enter goes borderless fullscreen and back; --fullscreen starts it so.
		mbValid = mcComponentInput.BindKeys("Alt+Enter", CIC_ToggleFullscreen) && mbValid;
		mpWindow->SetWindowSize(INTO_OBLIVION_WIDTH, INTO_OBLIVION_HEIGHT);
		if (mbFullscreen)
		{
			mpWindow->SetFullscreen(true);
		}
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
	U_Unknown(CIOXInput, mcInput);
	M_Pointer(mpAudio);
	U_Unknown(CChars, mszScoreFile);
	U_Unknown(CChars, mszSnapshot);
	U_Unknown(CChars, mszSnapshotX);
	U_Bool(mbValid);
	U_Bool(mbInputs);
	U_Bool(mbGame);
	U_Bool(mbExit);
	U_Bool(mbQuitting);
	U_Bool(mbSnapshotExit);
	U_Bool(mbVulkan);
	U_Bool(mbFullscreen);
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
	mszSnapshotX.Kill();
	mszSnapshot.Kill();
	mszScoreFile.Kill();
	mcInput.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// cheat.txt and score.dat beside the program: cheats are allowed if
// cheat.txt is there, and the high score is read from score.dat (it's
// written there when it changes).
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::ReadProgramFiles(void)
{
	CFileUtil	cFileUtil;
	CChars		szProgram;
	CChars		szDirectory;
	CChars		szName;
	CChars		szCheatFile;

	szProgram.Init();
	if (GetThisExecutable(&szProgram))
	{
		szName.Init();
		szDirectory.Init();
		cFileUtil.SplitPath(szProgram.Text(), &szName, &szDirectory);

		szCheatFile.Init(szDirectory);
		cFileUtil.AppendToPath(&szCheatFile, INTO_OBLIVION_CHEAT_FILE);
		if (cFileUtil.Exists(szCheatFile.Text()))
		{
			mcGame.AllowCheats();
		}
		szCheatFile.Kill();

		mszScoreFile.Set(szDirectory);
		cFileUtil.AppendToPath(&mszScoreFile, INTO_OBLIVION_SCORE_FILE);
		if (cFileUtil.Exists(mszScoreFile.Text()))
		{
			mcGame.LoadHighScore(mszScoreFile.Text());
		}

		szDirectory.Kill();
		szName.Kill();
	}
	szProgram.Kill();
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
// a snapshot is waited for.  Quitting, it plays on without the keys or
// pads under the song's fade, and the window stops once that's quiet.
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
		mbExit = mbExit || (mbQuitting && mpAudio->IsQuiet());
	}
	if (mbExit)
	{
		pWindow->Stop();
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The game's controls from the keys and pads (none while quitting), the
// game advanced by iMilliseconds (CIOXGame::Advance plays a long pause as
// a short one), the scene made to show it and its sounds played (CIOXAudio
// starts none while quitting).  A new high score is saved.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Play(int64 iMilliseconds)
{
	SIOXInputState	sInput;
	float32			fSeconds;

	fSeconds = (float32)iMilliseconds / 1000.0f;
	if (mbQuitting)
	{
		mcGame.GetControls()->Init();
	}
	else
	{
		sInput.Init();
		sInput.Read(&mcComponentInput);
		mcInput.Fill(mcGame.GetControls(), &sInput);
	}

	mcGame.Advance(fSeconds);
	mpScene->Update(&mcGame);
	mpAudio->Update(mcGame.GetSounds(), fSeconds);
	if (mcGame.mbHighScoreChanged && !mszScoreFile.Empty())
	{
		mcGame.SaveHighScore(mszScoreFile.Text());
		mcGame.mbHighScoreChanged = false;
	}
	mpDraw->Redraw();
}


//////////////////////////////////////////////////////////////////////////
//
// Counts the ticks down, then saves the window as --snapshot's file.
// With --exit the window then closes.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Snapshot(Ptr<CWindow> pWindow)
{
	CFileUtil		cFileUtil;

	if (miSnapshotTicks == 0)
	{
		cFileUtil.TouchDir(mszSnapshot.Text(), true);
		SavePNG(pWindow->GetCanvas()->ReadPixels(), mszSnapshot.Text());
		mbExit = mbExit || mbSnapshotExit;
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
	Quit();
}


//////////////////////////////////////////////////////////////////////////
//
// The close button or Alt+F4: it closes once the song has faded out.
//
//////////////////////////////////////////////////////////////////////////
bool CIntoOblivionApp::ApproveClose(void)
{
	if (mpAudio.IsNull() || mpAudio->IsQuiet())
	{
		return true;
	}
	Quit();
	return false;
}


//////////////////////////////////////////////////////////////////////////
//
// The keys and pads stop and the song fades out while the game plays on;
// then the window stops.
//
//////////////////////////////////////////////////////////////////////////
void CIntoOblivionApp::Quit(void)
{
	if (mpAudio.IsNull())
	{
		mbExit = true;
		return;
	}
	mbQuitting = true;
	mpAudio->Quit();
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
//noinspection DuplicatedCode: each program ends what it started, the other way round.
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
bool RunIntoOblivionApp(CNativeWindowFactory* pcNativeFactory, CNativeSoundFactory* pcSoundFactory, CNativeInput* pcNativeInput, const char* szInputDirectory, int argc, char* argv[])
{
	Ptr<CIntoOblivionApp>	pApp;
	bool					bResult;

	pApp = OTMalloc<CIntoOblivionApp>();
	ORoot()->Add(pApp);
	bResult = pApp->Setup(pcNativeFactory, pcSoundFactory, pcNativeInput, szInputDirectory, argc, argv);
	bResult = bResult && pApp->Run();
	ORoot()->Remove(pApp);
	pApp = NULL;
	return bResult;
}

