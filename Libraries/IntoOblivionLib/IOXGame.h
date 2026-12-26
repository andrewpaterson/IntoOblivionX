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
#ifndef __IOX_GAME_H__
#define __IOX_GAME_H__
#include "BaseLib/StdRandom.h"
#include "IOXBlades.h"
#include "IOXBoss.h"
#include "IOXBullets.h"
#include "IOXControls.h"
#include "IOXDragons.h"
#include "IOXEffects.h"
#include "IOXLasers.h"
#include "IOXLevel.h"
#include "IOXLevelCollision.h"
#include "IOXPlayer.h"
#include "IOXPowerUps.h"
#include "IOXRockets.h"
#include "IOXSliders.h"
#include "IOXSounds.h"
#include "IOXSpinners.h"
#include "IOXStars.h"
#include "IOXTurrets.h"


#define IOX_LONGEST_FRAME		(2.0f / IOX_TIME_PER_SECOND)	//Seconds: a longer frame is played as this (GetFrameTime).
#define IOX_TITLE_SECONDS		10.0f	//Between the demo's two titles.
#define IOX_DEMO_SPEED			0.5f	//Units a fiftieth the demo scrolls at, either way.
#define IOX_DEMO_JUMP_TIME		400.0f	//Fiftieths before the demo jumps somewhere else along the level.
#define IOX_PLAY_SPEED			1.0f
#define IOX_DYING_TIME			75.0f	//Fiftieths from the player's death to its restart,
#define IOX_GAME_OVER_TIME		150.0f	//or to the demo when it had no lives left.
#define IOX_EXIT_EXPLOSIONS_TIME	100.0f	//Fiftieths the boss explodes for when it dies,
#define IOX_EXIT_TIME			300.0f	//and before the demo comes back.
#define IOX_PLAYER_START_X		80.0f	//Where the player starts when a game does.

//What each enemy killed by the player's bullets or a smart bomb scores.  Rockets and spinners scored nothing in 2003.
//Dragons can't be killed, so their 1500 is never given.
#define IOX_SCORE_BOMBER		100
#define IOX_SCORE_TURRET		200
#define IOX_SCORE_SLIDER		300
#define IOX_SCORE_BLADE			500
#define IOX_SCORE_DRAGON		1500
#define IOX_SCORE_ROCKET		150
#define IOX_SCORE_SPINNER		250


enum EIOXGameState
{
	IOXGS_Demo,		//The level scrolling by, waiting for start (GS_LevelDemo).
	IOXGS_Play,		//(GS_LevelPlay).
	IOXGS_Dying,	//The player has died; it restarts, or the game ends (GS_PlayerDying).
	IOXGS_Exit,		//The boss is dead and exploding (GS_LevelExit).
};


//Into Oblivion without a window (CIntoOblivion): the level, the player, everything that's after it, and the boss, moved
//on in steps of IOX_STEP_SECONDS, which are the same game every time from the same seed and controls.  The app fills
//GetControls before each Advance, and afterwards draws what's there, plays what GetSounds asks for and saves the high
//score when it's changed.
//
//Its things are reached directly, to be drawn and tested.
class CIOXGame
{
public:
	EIOXGameState		meState;
	CRandom				mcRandom;
	CIOXLevel			mcLevel;
	CIOXSpawner			mcSpawner;
	CIOXLevelCollision	mcCollision;
	SIOXPlayer			msPlayer;
	CIOXBullets			mcBullets;
	CIOXBlades			mcBlades;
	CIOXTurrets			mcTurrets;
	CIOXSliders			mcSliders;
	CIOXSpinners		mcSpinners;
	CIOXLasers			mcLasers;
	CIOXRockets			mcRockets;
	CIOXDragons			mcDragons;
	CIOXPowerUps		mcPowerUps;
	CIOXBoss			mcBoss;
	CIOXEffects			mcEffects;
	CIOXStars			mcStars;
	CIOXSounds			mcSounds;
	SIOXControls		msControls;

	float32				mfUnstepped;  //Seconds not yet stepped.
	int64				miSteps;
	float32				mfStateTime;  //Fiftieths: the demo's since it jumped, or the dying's left.
	float32				mfExitTime;  //Fiftieths since the boss died.
	SFloat32Vec3		msBossLastPosition;
	int32				miHighScore;
	bool				mbHighScoreChanged;  //Since the app last saved it.
	bool				mbCheats;
	bool				mbGodMode;
	int32				miTitle;  //Which title the demo shows, 0 or 1.
	float32				mfTitleTime;  //Seconds until it changes.

public:
	void			Init(uint32 uiSeed);
	void			Kill(void);

	bool			Read(const char* szMeshDirectory);
	void			AllowCheats(void);
	bool			LoadHighScore(const char* szFilename);
	bool			SaveHighScore(const char* szFilename);

	SIOXControls*	GetControls(void);
	CIOXSounds*		GetSounds(void);
	void			Advance(float32 fSeconds);
	void			Step(void);

	bool			IsPlaying(void);
	CIOXEnemies*	GetEnemies(EIOXEnemyType eType);

protected:
	void			StepDemo(float32 fTime);
	void			StepPlay(float32 fTime);
	void			StepExit(float32 fTime);
	void			StartGame(void);
	void			EndGame(void);
	void			RestartPlayer(void);
	void			PlayerControl(float32 fTime, SIOXRect* psRect);
	void			MoveEnemies(float32 fTime, SIOXRect* psRect);
	void			Spawn(SIOXSpawn* psSpawn);

	void			CheckBulletCollisions(void);
	void			CheckPlayerWorldCollisions(void);
	void			CheckPlayerEnemyCollisions(void);
	bool			PlayerBulletHits(SIOXBullet* psBullet);
	bool			PlayerBulletHitsBoss(SIOXBullet* psBullet);
	SIOXEnemy*		Collide(SFloat32Vec3* psPosition, float32 fRadius, CIOXEnemies* pcEnemies, float32 fEnemyRadius, bool bKill, bool bScore);
	void			PlayerHit(void);
	void			CollectPowerUp(SIOXPowerUp* psPowerUp);

	void			KillEnemy(SIOXEnemy* psEnemy, bool bScore);
	void			KillAllEnemies(bool bScore);
	void			KillAllBullets(void);
	void			AddScore(EIOXEnemyType eType);
	void			ClearAll(void);
};


#endif // __IOX_GAME_H__

