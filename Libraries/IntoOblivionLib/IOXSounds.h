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
#ifndef __IOX_SOUNDS_H__
#define __IOX_SOUNDS_H__
#include "BaseLib/ArrayTemplate.h"


//The game's sound effects (ESoundEffectIndex), each a file in Data/Sounds (IOXSoundFilename).  Level start, player
//enter and dragon death were never played.
enum EIOXSound
{
	IOXS_LevelStart,
	IOXS_PlayerEnter,
	IOXS_PlayerFire,
	IOXS_PlayerDeath,
	IOXS_TurretFire,
	IOXS_TurretDeath,
	IOXS_BladeDeath,
	IOXS_PowerUpHit,
	IOXS_SmartBomb,
	IOXS_WeaponUpgrade,
	IOXS_BomberFire,
	IOXS_BomberDeath,
	IOXS_SliderFire,
	IOXS_SliderDeath,
	IOXS_RocketDeath,
	IOXS_SpinnerFire,
	IOXS_SpinnerDeath,
	IOXS_DragonHit1,
	IOXS_DragonHit2,
	IOXS_DragonDeath,
	IOXS_LaserFire,

	IOXS_Count
};

//Its two songs (EMusicIndex), files in Data/Music (IOXSongFilename).
enum EIOXSong
{
	IOXSONG_None,
	IOXSONG_Theme,
	IOXSONG_InGame,
};

//An effect the game wants played.  With bStopLast the last of the same effect still playing stops for it
//(PlaySoundEffect's bUseLastChannel), so a fast repeated sound doesn't pile up.
struct SIOXSoundPlay
{
	EIOXSound	eSound;
	bool		bStopLast;
};

typedef CArrayTemplate<SIOXSoundPlay>	CArrayIOXSoundPlay;


//What the game wants heard: the effects asked for since the app last took them, and the song, which the app fades to
//over the seconds asked for when it changes.  Every effect asked for is also counted, for tests.
class CIOXSounds
{
protected:
	CArrayIOXSoundPlay	masPlays;
	EIOXSong			meSong;
	float32				mfFadeSeconds;
	bool				mbSongChanged;
	int32				maiCounts[IOXS_Count];

public:
	void			Init(void);
	void			Kill(void);

	void			Play(EIOXSound eSound, bool bStopLast);
	void			PlaySong(EIOXSong eSong, float32 fFadeSeconds);

	size			NumPlays(void);
	SIOXSoundPlay*	GetPlay(size uiIndex);
	void			ClearPlays(void);
	EIOXSong		GetSong(void);
	float32			GetFadeSeconds(void);
	bool			TakeSongChanged(void);
	int32			GetCount(EIOXSound eSound);
};


const char*	IOXSoundFilename(EIOXSound eSound);
const char*	IOXSongFilename(EIOXSong eSong);


#endif // __IOX_SOUNDS_H__

