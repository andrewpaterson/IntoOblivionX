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
#include "BaseLib/Chars.h"
#include "BaseLib/FileUtil.h"
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "SupportLib/WAVReader.h"
#include "SupportLib/XMReader.h"
#include "IOXAudio.h"


//////////////////////////////////////////////////////////////////////////
//
// Playing through pMixer, NULL for no sound.  Nothing is read yet.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::Init(Ptr<CSoundMixer> pMixer)
{
	size	i;

	PreInit();

	mpMixer = pMixer;
	mapEffects.Init();
	mapSongs.Init();
	for (i = 0; i < IOXS_Count; i++)
	{
		mapLast[i] = NULL;
		maiStarted[i] = 0;
		maiStopped[i] = 0;
	}
	meSong = IOXSONG_None;
	mpSongVoice = NULL;
	mpFadingVoice = NULL;
	mfFadeSeconds = 0.0f;
	mfFadeTime = 0.0f;
	mbQueued = false;
	meQueuedSong = IOXSONG_None;
	mfQueuedSeconds = 0.0f;
	mbQuitting = false;

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::Class(void)
{
	size	i;

	M_Pointer(mpMixer);
	M_Embedded(mapEffects);
	M_Embedded(mapSongs);
	for (i = 0; i < IOXS_Count; i++)
	{
		Pointer(mapLast[i].This(), "mapLast");
	}
	U_Int32Array(maiStarted, IOXS_Count);
	U_Int32Array(maiStopped, IOXS_Count);
	U_Enum(meSong);
	M_Pointer(mpSongVoice);
	M_Pointer(mpFadingVoice);
	U_Float32(mfFadeSeconds);
	U_Float32(mfFadeTime);
	U_Bool(mbQueued);
	U_Enum(meQueuedSong);
	U_Float32(mfQueuedSeconds);
	U_Bool(mbQuitting);
}


//////////////////////////////////////////////////////////////////////////
//
// The voices are the mixer's to let go of: it may already be freed.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::Free(void)
{
}


//////////////////////////////////////////////////////////////////////////
//
// The effects' WAVs from szSoundDirectory (Data/Sounds) and the songs'
// XMs from szMusicDirectory (Data/Music).  False if any can't be read.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXAudio::Read(const char* szSoundDirectory, const char* szMusicDirectory)
{
	CFileUtil		cFileUtil;
	CChars			szFilename;
	Ptr<CSound>		pSound;
	Ptr<CXMSong>	pSong;
	size			i;

	mapEffects.RemoveAll();
	mapSongs.RemoveAll();
	for (i = 0; i < IOXS_Count; i++)
	{
		szFilename.Init(szSoundDirectory);
		cFileUtil.AppendToPath(&szFilename, IOXSoundFilename((EIOXSound)i));
		pSound = LoadWAV(LT_Transient, szFilename.Text());
		szFilename.Kill();
		if (pSound.IsNull())
		{
			mapEffects.RemoveAll();
			return false;
		}
		mapEffects.Add(pSound);
	}
	for (i = 0; i < IOX_AUDIO_SONGS; i++)
	{
		szFilename.Init(szMusicDirectory);
		cFileUtil.AppendToPath(&szFilename, IOXSongFilename((EIOXSong)(i + 1)));
		pSong = LoadXM(LT_Transient, szFilename.Text());
		szFilename.Kill();
		if (pSong.IsNull())
		{
			mapEffects.RemoveAll();
			mapSongs.RemoveAll();
			return false;
		}
		mapSongs.Add(pSong);
	}
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
// Plays the effects pcSounds asks for, which it then forgets, starts a
// fade to its song if that changed, and moves the fade on by fSeconds.
// Nothing new starts once it's quitting.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::Update(CIOXSounds* pcSounds, float32 fSeconds)
{
	size			i;
	size			uiPlays;
	SIOXSoundPlay*	psPlay;

	if (pcSounds)
	{
		if (!mbQuitting)
		{
			uiPlays = pcSounds->NumPlays();
			for (i = 0; i < uiPlays; i++)
			{
				psPlay = pcSounds->GetPlay(i);
				PlayEffect(psPlay->eSound, psPlay->bStopLast);
			}
			if (pcSounds->TakeSongChanged())
			{
				PlaySong(pcSounds->GetSong(), pcSounds->GetFadeSeconds());
			}
		}
		pcSounds->ClearPlays();
	}
	Fade(fSeconds);
}


//////////////////////////////////////////////////////////////////////////
//
// Fades to eSong (IOXSONG_None for quiet) over fFadeSeconds, or once the
// fade going on has ended.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::PlaySong(EIOXSong eSong, float32 fFadeSeconds)
{
	if (mbQuitting)
	{
		return;
	}
	if (IsFading())
	{
		mbQueued = true;
		meQueuedSong = eSong;
		mfQueuedSeconds = fFadeSeconds;
	}
	else
	{
		StartFade(eSong, fFadeSeconds);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The song fades out, after any fade going on and what's waiting for it.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::Quit(void)
{
	if (mbQuitting)
	{
		return;
	}
	PlaySong(IOXSONG_None, IOX_AUDIO_QUIT_SECONDS);
	mbQuitting = true;
}


//////////////////////////////////////////////////////////////////////////
//
// No song plays and none is fading or waiting.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXAudio::IsQuiet(void)
{
	return mpSongVoice.IsNull() && !IsFading() && !mbQueued;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXAudio::IsFading(void)
{
	return mfFadeSeconds > 0.0f;
}


//////////////////////////////////////////////////////////////////////////
//
// A new voice of the effect, stopping the last of it first if
// bStopLast and it's still playing.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::PlayEffect(EIOXSound eSound, bool bStopLast)
{
	Ptr<CSoundCelVoice>	pVoice;

	if (((size)eSound >= mapEffects.NumElements()) || (eSound < 0))
	{
		return;
	}
	if (bStopLast && mapLast[eSound].IsNotNull() && !mapLast[eSound]->IsFinished())
	{
		mapLast[eSound]->Stop();
		maiStopped[eSound]++;
	}
	pVoice = OTMalloc<CSoundCelVoice>(mapEffects.Get(eSound), SOUND_CEL_NO_LOOP);
	mapLast[eSound] = pVoice;
	maiStarted[eSound]++;
	AddVoice(pVoice);
}


//////////////////////////////////////////////////////////////////////////
//
// The song playing becomes the one faded from (stopping the one that
// was, if a fade had been cut short), and eSong's voice starts at no
// volume.  With no time to fade over the change is made at once.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::StartFade(EIOXSong eSong, float32 fFadeSeconds)
{
	uint32	uiSampleRate;
	size	uiSong;

	if (mpFadingVoice.IsNotNull())
	{
		RemoveVoice(mpFadingVoice);
	}
	mpFadingVoice = mpSongVoice;
	mpSongVoice = NULL;
	meSong = eSong;

	uiSong = (size)eSong - 1;
	if ((eSong != IOXSONG_None) && (uiSong < mapSongs.NumElements()))
	{
		uiSampleRate = mpMixer.IsNotNull() ? mpMixer->GetSampleRate() : IOX_AUDIO_SAMPLE_RATE;
		mpSongVoice = OTMalloc<CModuleVoice>(mapSongs.Get(uiSong), uiSampleRate, true);
		mpSongVoice->SetVolume(0.0);
		AddVoice(mpSongVoice);
	}

	mfFadeTime = 0.0f;
	mfFadeSeconds = fFadeSeconds;
	if (mfFadeSeconds <= 0.0f)
	{
		EndFade();
	}
	else
	{
		Fade(0.0f);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The fade fSeconds further on: the song's volume the share of the fade
// done, the one fading out's the rest (SoundManagerHandleCrossFade).
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::Fade(float32 fSeconds)
{
	float32	fShare;

	if (!IsFading())
	{
		return;
	}
	mfFadeTime += fSeconds;
	if (mfFadeTime >= mfFadeSeconds)
	{
		EndFade();
		return;
	}
	fShare = mfFadeTime / mfFadeSeconds;
	if (mpSongVoice.IsNotNull())
	{
		mpSongVoice->SetVolume(fShare);
	}
	if (mpFadingVoice.IsNotNull())
	{
		mpFadingVoice->SetVolume(1.0f - fShare);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The song at full volume and the one faded from gone; then the song
// waiting, if there is one, starts its own fade.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::EndFade(void)
{
	if (mpFadingVoice.IsNotNull())
	{
		RemoveVoice(mpFadingVoice);
		mpFadingVoice = NULL;
	}
	if (mpSongVoice.IsNotNull())
	{
		mpSongVoice->SetVolume(1.0);
	}
	mfFadeSeconds = 0.0f;
	mfFadeTime = 0.0f;

	if (mbQueued)
	{
		mbQueued = false;
		StartFade(meQueuedSong, mfQueuedSeconds);
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::AddVoice(Ptr<CSoundVoice> pVoice)
{
	if (mpMixer.IsNotNull())
	{
		mpMixer->AddVoice(pVoice);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Stopped, and out of the mixer if it's still there.
//
//////////////////////////////////////////////////////////////////////////
void CIOXAudio::RemoveVoice(Ptr<CSoundVoice> pVoice)
{
	pVoice->Stop();
	if (mpMixer.IsNotNull())
	{
		mpMixer->RemoveVoice(pVoice);
	}
}


EIOXSong CIOXAudio::GetSong(void) { return meSong; }
Ptr<CModuleVoice> CIOXAudio::GetSongVoice(void) { return mpSongVoice; }
Ptr<CModuleVoice> CIOXAudio::GetFadingVoice(void) { return mpFadingVoice; }
Ptr<CSoundCelVoice> CIOXAudio::GetLast(EIOXSound eSound) { return mapLast[eSound]; }
int32 CIOXAudio::NumStarted(EIOXSound eSound) { return maiStarted[eSound]; }
int32 CIOXAudio::NumStopped(EIOXSound eSound) { return maiStopped[eSound]; }

