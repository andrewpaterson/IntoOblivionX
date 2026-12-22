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
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/GlobalMemoryAllocator.h"
#include "StandardLib/Objects.h"
#include "WindowLib/NativeSoundFactory.h"
#include "WindowLib/NativeSoundMixer.h"
#include "IntoOblivionLib/IOXAudio.h"
#include "IntoOblivionLib/IOXInput.h"
#include "TestLib/Assert.h"


#define TEST_IOX_AUDIO_SOUNDS	".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Sounds"
#define TEST_IOX_AUDIO_MUSIC	".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Music"
#define TEST_IOX_AUDIO_RATE		48000


//The host's sound output for the tests: nothing is queued, and what's written is only counted.
class CTestIOXNativeSoundMixer : public CNativeSoundMixer
{
CONSTRUCTABLE(CTestIOXNativeSoundMixer);
public:
	lsize	muiWrittenFrames;

	void Init(CSoundMixer* pcMixer, CNativeSoundFactory* pcSoundFactory)
	{
		CNativeSoundMixer::Init(pcMixer, pcSoundFactory);
		muiWrittenFrames = 0;
	}

	bool Open(uint32 uiSampleRate) override { muiSampleRate = uiSampleRate; return true; }
	void Close(void) override { muiSampleRate = 0; }
	lsize NumQueuedFrames(void) override { return 0; }
	void Write(int16* paiFrames, lsize uiFrames) override { muiWrittenFrames += uiFrames; }
};


class CTestIOXSoundFactory : public CNativeSoundFactory
{
CONSTRUCTABLE(CTestIOXSoundFactory);
public:
	CNativeSoundMixer* CreateNativeSoundMixer(CSoundMixer* pcMixer) override
	{
		CTestIOXNativeSoundMixer* pcNativeMixer;

		pcNativeMixer = NativeMalloc<CTestIOXNativeSoundMixer>();
		pcNativeMixer->Init(pcMixer, this);
		return pcNativeMixer;
	}
};


//////////////////////////////////////////////////////////////////////////
//
// An effect asked for with bStopLast stops the last of the same effect
// that's still playing; one without doesn't.  The plays are forgotten
// once they're played.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXAudioEffects(void)
{
	ObjectsInit();
	{
		Ptr<CIOXAudio>		pAudio;
		CIOXSounds			cSounds;
		Ptr<CSoundCelVoice>	pFirst;

		cSounds.Init();
		pAudio = OTMalloc<CIOXAudio>(Ptr<CSoundMixer>());
		AssertTrue(pAudio->Read(TEST_IOX_AUDIO_SOUNDS, TEST_IOX_AUDIO_MUSIC));
		AssertTrue(pAudio->GetLast(IOXS_PlayerFire).IsNull());

		cSounds.Play(IOXS_PlayerFire, true);
		pAudio->Update(&cSounds, 0.01f);
		AssertSize(0, cSounds.NumPlays());
		pFirst = pAudio->GetLast(IOXS_PlayerFire);
		AssertTrue(pFirst.IsNotNull());
		AssertFalse(pFirst->IsFinished());
		AssertInt(1, pAudio->NumStarted(IOXS_PlayerFire));
		AssertInt(0, pAudio->NumStopped(IOXS_PlayerFire));

		cSounds.Play(IOXS_PlayerFire, true);
		pAudio->Update(&cSounds, 0.01f);
		AssertTrue(pFirst->IsFinished());
		AssertTrue(&pFirst != &pAudio->GetLast(IOXS_PlayerFire));
		AssertFalse(pAudio->GetLast(IOXS_PlayerFire)->IsFinished());
		AssertInt(2, pAudio->NumStarted(IOXS_PlayerFire));
		AssertInt(1, pAudio->NumStopped(IOXS_PlayerFire));

		cSounds.Play(IOXS_TurretDeath, false);
		cSounds.Play(IOXS_TurretDeath, false);
		pAudio->Update(&cSounds, 0.01f);
		AssertInt(2, pAudio->NumStarted(IOXS_TurretDeath));
		AssertInt(0, pAudio->NumStopped(IOXS_TurretDeath));

		pFirst = NULL;
		pAudio = NULL;
		cSounds.Kill();
	}
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// A new song fades in as the old one fades out, its volume the share of
// the fade done.  A song asked for during a fade waits for it.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXAudioSongs(void)
{
	ObjectsInit();
	{
		Ptr<CIOXAudio>		pAudio;
		CIOXSounds			cSounds;
		Ptr<CModuleVoice>	pTheme;
		Ptr<CModuleVoice>	pInGame;

		cSounds.Init();
		pAudio = OTMalloc<CIOXAudio>(Ptr<CSoundMixer>());
		AssertTrue(pAudio->Read(TEST_IOX_AUDIO_SOUNDS, TEST_IOX_AUDIO_MUSIC));
		AssertTrue(pAudio->IsQuiet());

		//The theme fades in from nothing over 2 seconds.
		cSounds.PlaySong(IOXSONG_Theme, 2.0f);
		pAudio->Update(&cSounds, 0.0f);
		AssertInt(IOXSONG_Theme, pAudio->GetSong());
		pTheme = pAudio->GetSongVoice();
		AssertTrue(pTheme.IsNotNull());
		AssertTrue(pTheme->IsXM());
		AssertTrue(pAudio->GetFadingVoice().IsNull());
		AssertTrue(pAudio->IsFading());
		AssertDouble(0.0, pTheme->GetVolume(), 3);
		pAudio->Update(&cSounds, 0.5f);
		AssertDouble(0.25, pTheme->GetVolume(), 3);
		pAudio->Update(&cSounds, 1.0f);
		AssertDouble(0.75, pTheme->GetVolume(), 3);
		pAudio->Update(&cSounds, 0.6f);
		AssertFalse(pAudio->IsFading());
		AssertDouble(1.0, pTheme->GetVolume(), 3);
		AssertFalse(pAudio->IsQuiet());

		//The in-game song cross-fades with it.
		cSounds.PlaySong(IOXSONG_InGame, 2.0f);
		pAudio->Update(&cSounds, 0.5f);
		pInGame = pAudio->GetSongVoice();
		AssertInt(IOXSONG_InGame, pAudio->GetSong());
		AssertTrue(&pTheme == &pAudio->GetFadingVoice());
		AssertDouble(0.25, pInGame->GetVolume(), 3);
		AssertDouble(0.75, pTheme->GetVolume(), 3);

		//The theme asked for again waits; when the fade ends the theme is gone and the new theme fades in.
		cSounds.PlaySong(IOXSONG_Theme, 1.0f);
		pAudio->Update(&cSounds, 0.5f);
		AssertInt(IOXSONG_InGame, pAudio->GetSong());
		AssertDouble(0.5, pInGame->GetVolume(), 3);
		AssertFalse(pTheme->IsFinished());
		pAudio->Update(&cSounds, 1.0f);
		AssertTrue(pTheme->IsFinished());
		AssertInt(IOXSONG_Theme, pAudio->GetSong());
		AssertTrue(&pInGame == &pAudio->GetFadingVoice());
		AssertTrue(&pTheme != &pAudio->GetSongVoice());
		AssertDouble(1.0, pInGame->GetVolume(), 3);
		AssertDouble(0.0, pAudio->GetSongVoice()->GetVolume(), 3);
		pAudio->Update(&cSounds, 1.0f);
		AssertFalse(pAudio->IsFading());
		AssertTrue(pInGame->IsFinished());
		AssertTrue(pAudio->GetFadingVoice().IsNull());

		//With no time to fade over, the song changes at once.
		pTheme = pAudio->GetSongVoice();
		pAudio->PlaySong(IOXSONG_InGame, 0.0f);
		AssertFalse(pAudio->IsFading());
		AssertTrue(pTheme->IsFinished());
		AssertDouble(1.0, pAudio->GetSongVoice()->GetVolume(), 3);

		pTheme = NULL;
		pInGame = NULL;
		pAudio = NULL;
		cSounds.Kill();
	}
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// Quitting fades the song out over a second, after the fade going on,
// and nothing new is played meanwhile.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXAudioQuit(void)
{
	ObjectsInit();
	{
		Ptr<CIOXAudio>		pAudio;
		CIOXSounds			cSounds;
		Ptr<CModuleVoice>	pTheme;

		cSounds.Init();
		pAudio = OTMalloc<CIOXAudio>(Ptr<CSoundMixer>());
		AssertTrue(pAudio->Read(TEST_IOX_AUDIO_SOUNDS, TEST_IOX_AUDIO_MUSIC));

		cSounds.PlaySong(IOXSONG_Theme, 2.0f);
		pAudio->Update(&cSounds, 1.0f);
		pTheme = pAudio->GetSongVoice();
		pAudio->Quit();
		AssertFalse(pAudio->IsQuiet());

		cSounds.Play(IOXS_PlayerFire, false);
		cSounds.PlaySong(IOXSONG_InGame, 2.0f);
		pAudio->Update(&cSounds, 1.0f);
		AssertInt(0, pAudio->NumStarted(IOXS_PlayerFire));
		AssertSize(0, cSounds.NumPlays());
		AssertInt(IOXSONG_None, pAudio->GetSong());
		AssertTrue(&pTheme == &pAudio->GetFadingVoice());
		AssertDouble(1.0, pTheme->GetVolume(), 3);
		pAudio->Update(NULL, 0.5f);
		AssertDouble(0.5, pTheme->GetVolume(), 3);
		AssertFalse(pAudio->IsQuiet());
		pAudio->Update(NULL, 0.5f);
		AssertTrue(pAudio->IsQuiet());
		AssertTrue(pTheme->IsFinished());

		pTheme = NULL;
		pAudio = NULL;
		cSounds.Kill();
	}
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// Through a mixer the voices are added as they start and taken out when
// a fade ends; an effect is taken out by the mixer once it has played.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXAudioMixer(void)
{
	Ptr<CTestIOXSoundFactory>	pSoundFactory;

	ObjectsInit();
	pSoundFactory = OTMalloc<CTestIOXSoundFactory>(&gcMemoryAllocator);
	{
		Ptr<CSoundMixer>	pMixer;
		Ptr<CIOXAudio>		pAudio;
		CIOXSounds			cSounds;
		Ptr<CSoundCelVoice>	pFire;

		cSounds.Init();
		pMixer = OTMalloc<CSoundMixer>(&pSoundFactory, (uint32)TEST_IOX_AUDIO_RATE);
		AssertTrue(pMixer->IsOpen());
		pAudio = OTMalloc<CIOXAudio>(pMixer);
		AssertTrue(pAudio->Read(TEST_IOX_AUDIO_SOUNDS, TEST_IOX_AUDIO_MUSIC));

		cSounds.PlaySong(IOXSONG_Theme, 0.0f);
		cSounds.Play(IOXS_PlayerFire, true);
		pAudio->Update(&cSounds, 0.01f);
		AssertSize(2, pMixer->NumVoices());
		pFire = pAudio->GetLast(IOXS_PlayerFire);

		//A second of mixing plays the shot out; the song goes on.
		pMixer->Mix(TEST_IOX_AUDIO_RATE);
		AssertLong(TEST_IOX_AUDIO_RATE, pMixer->NumFramesMixed());
		AssertTrue(pFire->IsFinished());
		AssertFalse(pAudio->GetSongVoice()->IsFinished());
		pMixer->RemoveFinishedVoices();
		AssertSize(1, pMixer->NumVoices());

		//During a cross-fade both songs are in the mixer, after it only the new one.
		cSounds.PlaySong(IOXSONG_InGame, 1.0f);
		pAudio->Update(&cSounds, 0.5f);
		AssertSize(2, pMixer->NumVoices());
		pMixer->Mix(TEST_IOX_AUDIO_RATE / 10);
		pAudio->Update(&cSounds, 0.5f);
		AssertSize(1, pMixer->NumVoices());
		AssertTrue(&pAudio->GetSongVoice() == &pMixer->GetVoice(0));

		pAudio->Quit();
		pAudio->Update(NULL, 1.0f);
		AssertTrue(pAudio->IsQuiet());
		AssertSize(0, pMixer->NumVoices());

		pFire = NULL;
		pAudio = NULL;
		pMixer = NULL;
		cSounds.Kill();
	}
	pSoundFactory = NULL;
	ObjectsFlush();
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// The pad's stick moves the player, its D-pad overrides it and the arrow
// keys override both, an axis at a time.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXInputMove(void)
{
	CIOXInput		cInput;
	SIOXControls	sControls;
	SIOXInputState	sState;

	cInput.Init();
	sControls.Init();
	sState.Init();

	sState.fPadX = 0.5f;
	sState.fPadY = -0.25f;
	cInput.Fill(&sControls, &sState);
	AssertFloat(0.5f, sControls.fX, 3);
	AssertFloat(-0.25f, sControls.fY, 3);

	sState.bPadUp = true;
	cInput.Fill(&sControls, &sState);
	AssertFloat(0.5f, sControls.fX, 3);
	AssertFloat(1.0f, sControls.fY, 3);

	sState.bPadLeft = true;
	sState.bDown = true;
	cInput.Fill(&sControls, &sState);
	AssertFloat(-1.0f, sControls.fX, 3);
	AssertFloat(-1.0f, sControls.fY, 3);

	sState.bRight = true;
	cInput.Fill(&sControls, &sState);
	AssertFloat(1.0f, sControls.fX, 3);
	AssertFloat(-1.0f, sControls.fY, 3);

	sState.Init();
	cInput.Fill(&sControls, &sState);
	AssertFloat(0.0f, sControls.fX, 3);
	AssertFloat(0.0f, sControls.fY, 3);

	cInput.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// Right Control fires as it goes down and starts as it comes up; A fires
// as it goes down; A or Start going down starts, held it doesn't again.
// F1 is a press, space and enter are held.  A press stays until the game
// takes it.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXInputPresses(void)
{
	CIOXInput		cInput;
	SIOXControls	sControls;
	SIOXInputState	sState;

	cInput.Init();
	sControls.Init();
	sState.Init();

	sState.bFire = true;
	cInput.Fill(&sControls, &sState);
	AssertTrue(sControls.bFire);
	AssertFalse(sControls.bStart);

	//Still held: the press stays until it's taken, and no new one comes.
	cInput.Fill(&sControls, &sState);
	AssertTrue(sControls.bFire);
	sControls.bFire = false;
	cInput.Fill(&sControls, &sState);
	AssertFalse(sControls.bFire);

	sState.bFire = false;
	cInput.Fill(&sControls, &sState);
	AssertFalse(sControls.bFire);
	AssertTrue(sControls.bStart);
	sControls.bStart = false;
	cInput.Fill(&sControls, &sState);
	AssertFalse(sControls.bStart);

	//A fires and starts as it goes down; held, neither comes again.
	sState.bPadFire = true;
	sState.bPadStart = true;
	cInput.Fill(&sControls, &sState);
	AssertTrue(sControls.bFire);
	AssertTrue(sControls.bStart);
	sControls.bFire = false;
	sControls.bStart = false;
	cInput.Fill(&sControls, &sState);
	AssertFalse(sControls.bFire);
	AssertFalse(sControls.bStart);

	//Start going down starts without firing.
	sState.bPadFire = false;
	sState.bPadStart = false;
	cInput.Fill(&sControls, &sState);
	AssertFalse(sControls.bStart);
	sState.bPadStart = true;
	cInput.Fill(&sControls, &sState);
	AssertFalse(sControls.bFire);
	AssertTrue(sControls.bStart);

	sState.Init();
	sControls.Init();
	sState.bGodMode = true;
	sState.bFast = true;
	cInput.Fill(&sControls, &sState);
	AssertTrue(sControls.bGodMode);
	AssertTrue(sControls.bFast);
	AssertFalse(sControls.bSlow);
	sControls.bGodMode = false;
	sState.bFast = false;
	sState.bSlow = true;
	cInput.Fill(&sControls, &sState);
	AssertFalse(sControls.bGodMode);
	AssertFalse(sControls.bFast);
	AssertTrue(sControls.bSlow);

	cInput.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void TestIOXAudio(void)
{
	BeginTests();

	TestIOXAudioEffects();
	TestIOXAudioSongs();
	TestIOXAudioQuit();
	TestIOXAudioMixer();
	TestIOXInputMove();
	TestIOXInputPresses();

	TestStatistics();
}

