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
#include "IOXSounds.h"


static const char* gaszIOXSoundFilenames[IOXS_Count] =
{
	"sndLevelStart.wav",
	"sndPlayerEnter.wav",
	"sndPlayerFire.wav",
	"sndPlayerDeath.wav",
	"sndTurretFire.wav",
	"sndTurretDeath.wav",
	"sndBladeDeath.wav",
	"sndPowerupHit.wav",
	"sndSmartBomb.wav",
	"sndWeaponUpgrade.wav",
	"sndBomberFire.wav",
	"sndBomberDeath.wav",
	"sndRailSliderFire.wav",
	"sndRailSliderDeath.wav",
	"sndRocketDeath.wav",
	"sndSpinnerFire.wav",
	"sndSpinnerDeath.wav",
	"sndDragonHit1.wav",
	"sndDragonHit2.wav",
	"sndDragonDeath.wav",
	"sndLaserFire.wav",
};


//////////////////////////////////////////////////////////////////////////
//
// No song yet, and none of the effects asked for.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSounds::Init(void)
{
	int32	i;

	masPlays.Init();
	meSong = IOXSONG_None;
	mfFadeSeconds = 0.0f;
	mbSongChanged = false;
	for (i = 0; i < IOXS_Count; i++)
	{
		maiCounts[i] = 0;
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSounds::Kill(void)
{
	masPlays.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSounds::Play(EIOXSound eSound, bool bStopLast)
{
	SIOXSoundPlay*	psPlay;

	psPlay = masPlays.Add();
	psPlay->eSound = eSound;
	psPlay->bStopLast = bStopLast;
	maiCounts[eSound]++;
}


//////////////////////////////////////////////////////////////////////////
//
// The song faded to over fFadeSeconds (PlayMusic), even if it's the
// one playing: the 2003 game started it again.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSounds::PlaySong(EIOXSong eSong, float32 fFadeSeconds)
{
	meSong = eSong;
	mfFadeSeconds = fFadeSeconds;
	mbSongChanged = true;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
size CIOXSounds::NumPlays(void)
{
	return masPlays.NumElements();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXSoundPlay* CIOXSounds::GetPlay(size uiIndex)
{
	return masPlays.Get(uiIndex);
}


//////////////////////////////////////////////////////////////////////////
//
// The effects asked for have been played.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSounds::ClearPlays(void)
{
	masPlays.ReInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
EIOXSong CIOXSounds::GetSong(void)
{
	return meSong;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
float32 CIOXSounds::GetFadeSeconds(void)
{
	return mfFadeSeconds;
}


//////////////////////////////////////////////////////////////////////////
//
// Whether a song has been asked for since this was last called.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXSounds::TakeSongChanged(void)
{
	bool	bChanged;

	bChanged = mbSongChanged;
	mbSongChanged = false;
	return bChanged;
}


//////////////////////////////////////////////////////////////////////////
//
// How many times eSound has been asked for since Init.
//
//////////////////////////////////////////////////////////////////////////
int32 CIOXSounds::GetCount(EIOXSound eSound)
{
	return maiCounts[eSound];
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
const char* IOXSoundFilename(EIOXSound eSound)
{
	return gaszIOXSoundFilenames[eSound];
}


//////////////////////////////////////////////////////////////////////////
//
// NULL for no song.
//
//////////////////////////////////////////////////////////////////////////
const char* IOXSongFilename(EIOXSong eSong)
{
	if (eSong == IOXSONG_Theme)
	{
		return "IO-theme.xm";
	}
	else if (eSong == IOXSONG_InGame)
	{
		return "IO-ingame.xm";
	}
	return NULL;
}

