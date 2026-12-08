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
#ifndef __IOX_AUDIO_H__
#define __IOX_AUDIO_H__
#include "StandardLib/Array.h"
#include "StandardLib/Object.h"
#include "StandardLib/Pointer.h"
#include "SupportLib/Sound.h"
#include "SupportLib/XMSong.h"
#include "WindowLib/ModuleVoice.h"
#include "WindowLib/SoundCelVoice.h"
#include "WindowLib/SoundMixer.h"
#include "IOXSounds.h"


#define IOX_AUDIO_SAMPLE_RATE		44100	//The songs' when there's no mixer to ask.
#define IOX_AUDIO_QUIT_SECONDS		1.0f	//The song fades out over this when the game quits (SoundKill).
#define IOX_AUDIO_SONGS				2		//The theme and the in-game song, EIOXSong less one.


//Plays what the game's CIOXSounds asks for through a window's sound mixer, as the 2003 SoundManager did through FMOD.
//
//An effect is a voice of its own over the others; one asked for with bStopLast first stops the last of the same effect
//if it's still playing.  A song cross-fades from the one playing over the seconds asked for, the new one's volume going
//up from nothing as the old one's goes down to it, set each Update; a song asked for while a fade is going on waits
//for it to end, the last asked for being the one played (SoundManagerCrossFadeTo's queue).  Quit waits for any fade,
//then fades the song out over IOX_AUDIO_QUIT_SECONDS (SoundKill).
//
//Without a mixer (no sound on the host, or a test) the voices are made and their volumes set just the same, but
//nothing plays them.
class CIOXAudio : public CObject
{
CONSTRUCTABLE(CIOXAudio);
DESTRUCTABLE(CIOXAudio);
protected:
	Ptr<CSoundMixer>		mpMixer;  //NULL for none.
	CArray<CSound>			mapEffects;  //EIOXSound.
	CArray<CXMSong>			mapSongs;  //EIOXSong less one.
	Ptr<CSoundCelVoice>		mapLast[IOXS_Count];  //The last of each effect started, NULL before the first.
	int32					maiStarted[IOXS_Count];  //How many of each effect were started.
	int32					maiStopped[IOXS_Count];  //How many were stopped for a newer one.

	EIOXSong				meSong;  //Playing, or being faded to.
	Ptr<CModuleVoice>		mpSongVoice;  //Playing, or being faded to; NULL for none.
	Ptr<CModuleVoice>		mpFadingVoice;  //The song being faded from, NULL for none.
	float32					mfFadeSeconds;  //How long the fade going on takes, 0 for none.
	float32					mfFadeTime;  //How far into it it is.
	bool					mbQueued;  //A song waits for the fade to end:
	EIOXSong				meQueuedSong;
	float32					mfQueuedSeconds;
	bool					mbQuitting;

public:
	void				Init(Ptr<CSoundMixer> pMixer);
	void				Class(void) override;
	void				Free(void) override;

	bool				Read(const char* szSoundDirectory, const char* szMusicDirectory);
	void				Update(CIOXSounds* pcSounds, float32 fSeconds);
	void				PlaySong(EIOXSong eSong, float32 fFadeSeconds);
	void				Quit(void);
	bool				IsQuiet(void);
	bool				IsFading(void);

	EIOXSong			GetSong(void);
	Ptr<CModuleVoice>	GetSongVoice(void);
	Ptr<CModuleVoice>	GetFadingVoice(void);
	Ptr<CSoundCelVoice>	GetLast(EIOXSound eSound);
	int32				NumStarted(EIOXSound eSound);
	int32				NumStopped(EIOXSound eSound);

protected:
	void				PlayEffect(EIOXSound eSound, bool bStopLast);
	void				StartFade(EIOXSong eSong, float32 fFadeSeconds);
	void				Fade(float32 fSeconds);
	void				EndFade(void);
	void				AddVoice(Ptr<CSoundVoice> pVoice);
	void				RemoveVoice(Ptr<CSoundVoice> pVoice);
};


#endif // __IOX_AUDIO_H__

