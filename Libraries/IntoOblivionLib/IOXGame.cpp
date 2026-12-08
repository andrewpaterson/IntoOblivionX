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
#include "BaseLib/DiskFile.h"
#include "BaseLib/FileBasic.h"
#include "IOXGame.h"


//////////////////////////////////////////////////////////////////////////
//
// The demo, about to jump somewhere along the level, with the theme
// starting.  Its chances come from uiSeed.  It has no walls until Read.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::Init(uint32 uiSeed)
{
	mcRandom.Init(uiSeed);
	mcLevel.Init();
	mcLevel.Start(IOX_DEMO_SPEED);
	mcSpawner.Init();
	mcCollision.Init();
	msPlayer.Init();
	mcBullets.Init();
	mcBlades.Init();
	mcTurrets.Init();
	mcSliders.Init();
	mcSpinners.Init();
	mcLasers.Init();
	mcRockets.Init();
	mcDragons.Init();
	mcPowerUps.Init();
	mcBoss.Init();
	mcEffects.Init();
	mcStars.Init(&mcRandom);
	mcSounds.Init();
	msControls.Init();

	meState = IOXGS_Demo;
	mfUnstepped = 0.0f;
	miSteps = 0;
	mfStateTime = 10000.0f;
	mfExitTime = 0.0f;
	msBossLastPosition = SFloat32Vec3(0.0f, 0.0f, 0.0f);
	miHighScore = 0;
	mbHighScoreChanged = false;
	mbCheats = false;
	mbGodMode = false;
	miTitle = 0;
	mfTitleTime = IOX_TITLE_SECONDS;
	mcSounds.PlaySong(IOXSONG_Theme, 2.0f);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::Kill(void)
{
	mcSounds.Kill();
	mcStars.Kill();
	mcEffects.Kill();
	mcBoss.Kill();
	mcPowerUps.Kill();
	mcDragons.Kill();
	mcRockets.Kill();
	mcLasers.Kill();
	mcSpinners.Kill();
	mcSliders.Kill();
	mcTurrets.Kill();
	mcBlades.Kill();
	mcBullets.Kill();
	mcCollision.Kill();
	mcSpawner.Kill();
	mcLevel.Kill();
	mcRandom.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// The level's walls, from szMeshDirectory (Data/Meshes).  The objects
// must be running.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXGame::Read(const char* szMeshDirectory)
{
	return mcCollision.Read(szMeshDirectory);
}


//////////////////////////////////////////////////////////////////////////
//
// What cheat.txt beside the program does: the cheat keys work, and god
// mode starts on.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::AllowCheats(void)
{
	mbCheats = true;
	mbGodMode = true;
}


//////////////////////////////////////////////////////////////////////////
//
// The high score from szFilename, four bytes as the 2003 game wrote
// them.  False, and no high score, if there's none.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXGame::LoadHighScore(const char* szFilename)
{
	CFileBasic	cFile;
	int32		iScore;
	bool		bResult;

	cFile.Init(DiskFile(szFilename));
	bResult = cFile.Open(EFM_Read);
	if (bResult)
	{
		bResult = cFile.ReadData(&iScore, sizeof(int32));
		cFile.Close();
	}
	cFile.Kill();
	miHighScore = bResult ? iScore : 0;
	return bResult;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
bool CIOXGame::SaveHighScore(const char* szFilename)
{
	CFileBasic	cFile;
	bool		bResult;

	cFile.Init(DiskFile(szFilename));
	bResult = cFile.Open(EFM_Write_Replace);
	if (bResult)
	{
		bResult = cFile.WriteData(&miHighScore, sizeof(int32));
		cFile.Close();
	}
	cFile.Kill();
	mbHighScoreChanged = false;
	return bResult;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXControls* CIOXGame::GetControls(void)
{
	return &msControls;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
CIOXSounds* CIOXGame::GetSounds(void)
{
	return &mcSounds;
}


//////////////////////////////////////////////////////////////////////////
//
// The game on by the fSeconds a frame took, at most
// IOX_LONGEST_FRAME: a slower machine plays slower rather than missing
// things.  While playing, the cheats speed it up or slow it down.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::Advance(float32 fSeconds)
{
	if (fSeconds > IOX_LONGEST_FRAME)
	{
		fSeconds = IOX_LONGEST_FRAME;
	}
	if (mbCheats && ((meState == IOXGS_Play) || (meState == IOXGS_Dying)))
	{
		if (msControls.bFast)
		{
			fSeconds *= 10.0f;
		}
		if (msControls.bSlow)
		{
			fSeconds *= 0.333f;
		}
	}

	//A step is taken when all but a rounding's worth of it has arrived, so that the same time in pieces takes as many.
	mfUnstepped += fSeconds;
	while (mfUnstepped >= IOX_STEP_SECONDS * 0.999f)
	{
		Step();
		mfUnstepped = (mfUnstepped > IOX_STEP_SECONDS) ? mfUnstepped - IOX_STEP_SECONDS : 0.0f;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// One step, which takes the presses.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::Step(void)
{
	switch (meState)
	{
	case IOXGS_Demo:
		StepDemo(IOX_STEP_TIME);
		break;
	case IOXGS_Play:
	case IOXGS_Dying:
		StepPlay(IOX_STEP_TIME);
		break;
	case IOXGS_Exit:
		StepExit(IOX_STEP_TIME);
		break;
	}
	msControls.bFire = false;
	msControls.bStart = false;
	msControls.bGodMode = false;
	miSteps++;
}


//////////////////////////////////////////////////////////////////////////
//
// RunDemo: start begins a game.  Otherwise the level scrolls by, and
// every IOX_DEMO_JUMP_TIME it jumps somewhere else, going one way or
// the other.  The titles take turns.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::StepDemo(float32 fTime)
{
	if (msControls.bStart)
	{
		StartGame();
		return;
	}

	mcStars.Move(fTime * mcLevel.GetSpeed());
	mcLevel.Scroll(fTime);
	mfStateTime += fTime;
	if (mfStateTime > IOX_DEMO_JUMP_TIME)
	{
		mcLevel.SetSpeed((mcRandom.Next(0, 1) == 0) ? IOX_DEMO_SPEED : -IOX_DEMO_SPEED);
		mcLevel.SetX((float32)(mcRandom.Next(0, 5699) + 500));
		mfStateTime = 0.0f;
		mcStars.Move(fTime * 300.0f);
	}

	mfTitleTime -= IOX_STEP_SECONDS;
	if (mfTitleTime <= 0.0f)
	{
		miTitle = 1 - miTitle;
		mfTitleTime = IOX_TITLE_SECONDS;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Run, playing or dying: what's hit, then everything moves.  When the
// screen reaches the level's end the level stops and the boss comes;
// when the boss dies the level's done.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::StepPlay(float32 fTime)
{
	SIOXRect	sRect;
	SIOXSpawn*	psSpawn;

	if (mbCheats && msControls.bGodMode)
	{
		mbGodMode = !mbGodMode;
	}
	if (meState == IOXGS_Dying)
	{
		mfStateTime -= fTime;
		if (mfStateTime < 0.0f)
		{
			mcSpawner.Reset();
			if (msPlayer.iLives == 0)
			{
				EndGame();
				return;
			}
			RestartPlayer();
		}
	}

	CheckBulletCollisions();
	CheckPlayerWorldCollisions();
	CheckPlayerEnemyCollisions();

	mcEffects.Update(fTime / IOX_TIME_PER_SECOND);
	mcStars.Move(fTime);
	mcLevel.Scroll(fTime);
	mcLevel.GetRect(&sRect);
	PlayerControl(fTime, &sRect);
	mcBullets.Move(fTime, &sRect, &msPlayer.iBullets);
	if (!msPlayer.bDead)
	{
		for (;;)
		{
			psSpawn = mcSpawner.NextDue(sRect.sHigh.x);
			if (psSpawn == NULL)
			{
				break;
			}
			Spawn(psSpawn);
		}
	}
	MoveEnemies(fTime, &sRect);
}


//////////////////////////////////////////////////////////////////////////
//
// RunExit: the boss's wreck explodes, less and less, while the player
// flies on; then the demo comes back.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::StepExit(float32 fTime)
{
	SIOXRect		sRect;
	int32			iExplosions;
	int32			i;
	SFloat32Vec3	sPosition;

	mcLevel.GetRect(&sRect);
	PlayerControl(fTime, &sRect);
	mcBullets.Move(fTime, &sRect, &msPlayer.iBullets);

	if (mfExitTime < IOX_EXIT_EXPLOSIONS_TIME)
	{
		//Explosions came once a frame: every other step.
		if ((miSteps % 2) == 0)
		{
			iExplosions = (10 - (int32)mfExitTime) / 2;
			if (iExplosions < 1)
			{
				iExplosions = 1;
			}
			for (i = 0; i < iExplosions; i++)
			{
				sPosition = msBossLastPosition;
				sPosition.x += (float32)mcRandom.Next(0, 59);
				sPosition.y += (float32)(mcRandom.Next(0, 60) - 30);
				mcEffects.AddExplosion(&sPosition);
			}
		}
		if (mcRandom.Next(0, (int32)(15.0f / IOX_FRAME_SHARE) - 1) == 0)
		{
			mcSounds.Play(IOXS_PlayerDeath, false);
		}
	}
	if (mfExitTime > IOX_EXIT_TIME)
	{
		mcSpawner.Reset();
		msPlayer.iLives = 0;
		msPlayer.iPower = 1;
		mbHighScoreChanged = true;
		meState = IOXGS_Demo;
		mcLevel.Start(IOX_DEMO_SPEED);
		mcSounds.PlaySong(IOXSONG_Theme, 2.0f);  //The 2003 game kept the in-game song (question 17).
		ClearAll();
		return;
	}

	mcEffects.Update(fTime / IOX_TIME_PER_SECOND);
	mcStars.Move(fTime * mcLevel.GetSpeed());
	mcLevel.Scroll(fTime);
	mfExitTime += fTime;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::StartGame(void)
{
	mcSounds.PlaySong(IOXSONG_InGame, 2.0f);
	mcLevel.Start(IOX_PLAY_SPEED);
	meState = IOXGS_Play;
	msPlayer.Restart(IOX_PLAYER_START_X);
	msPlayer.iLives = IOX_PLAYER_LIVES;
	msPlayer.iScore = 0;
}


//////////////////////////////////////////////////////////////////////////
//
// The player is out of lives: back to the demo, showing the second
// title, with the theme and the high score to save.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::EndGame(void)
{
	mfTitleTime = IOX_TITLE_SECONDS;
	miTitle = 1;
	mcSounds.PlaySong(IOXSONG_Theme, 2.0f);
	mbHighScoreChanged = true;
	meState = IOXGS_Demo;
	mcLevel.Start(IOX_DEMO_SPEED);
	ClearAll();
}


//////////////////////////////////////////////////////////////////////////
//
// After dying, from the last restart point the player had passed.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::RestartPlayer(void)
{
	float32	fLevelX;
	float32	fPlayerX;

	if (msPlayer.sMatrix.pos.x > 5200.0f)
	{
		fLevelX = 5200.0f;
		fPlayerX = 5120.0f;
	}
	else if (msPlayer.sMatrix.pos.x > 3300.0f)
	{
		fLevelX = 3300.0f;
		fPlayerX = 3220.0f;
	}
	else if (msPlayer.sMatrix.pos.x > 1700.0f)
	{
		fLevelX = 1650.0f;
		fPlayerX = 1570.0f;
	}
	else
	{
		fLevelX = IOX_LEVEL_START;
		fPlayerX = IOX_PLAYER_START_X;
	}
	mcLevel.SetX(fLevelX);
	meState = IOXGS_Play;
	mcLevel.SetSpeed(IOX_PLAY_SPEED);
	msPlayer.Restart(fPlayerX);
}


//////////////////////////////////////////////////////////////////////////
//
// The player fires if fire was pressed, then moves as the stick says.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::PlayerControl(float32 fTime, SIOXRect* psRect)
{
	if (msControls.bFire && msPlayer.Fire(&mcBullets))
	{
		mcSounds.Play(IOXS_PlayerFire, true);
	}
	msPlayer.Move(fTime, psRect, msControls.fX, msControls.fY, mcLevel.GetSpeed());
}


//////////////////////////////////////////////////////////////////////////
//
// Every kind of enemy, then the boss, which comes when the screen
// reaches the level's end and goes when it dies.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::MoveEnemies(float32 fTime, SIOXRect* psRect)
{
	SIOXMove	sMove;

	sMove.fTime = fTime;
	sMove.sRect = *psRect;
	sMove.sPlayer = msPlayer.GetPosition();
	sMove.pcBullets = &mcBullets;
	sMove.pcSounds = &mcSounds;
	sMove.pcRandom = &mcRandom;

	mcBlades.Move(&sMove);
	mcTurrets.Move(&sMove);
	mcSliders.Move(&sMove);
	mcSpinners.Move(&sMove);
	mcLasers.Move(&sMove);
	mcRockets.Move(&sMove);
	mcDragons.Move(&sMove);
	mcPowerUps.SetPlayerPower(msPlayer.iPower);
	mcPowerUps.Move(&sMove);

	if ((psRect->sHigh.x > IOX_LEVEL_END) && !msPlayer.bDead)
	{
		mcLevel.SetSpeed(0.0f);
		mcBoss.Spawn(IOX_LEVEL_END);
	}
	if (mcBoss.mbSpawned && (mcBoss.miPower <= 0))
	{
		mcBoss.Remove();
		KillAllEnemies(true);
		KillAllBullets();
		msBossLastPosition = mcBoss.GetPosition();
		meState = IOXGS_Exit;
		mfExitTime = 0.0f;
	}
	mcBoss.Move(&sMove);
}


//////////////////////////////////////////////////////////////////////////
//
// What the spawner says comes now.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::Spawn(SIOXSpawn* psSpawn)
{
	switch (psSpawn->eType)
	{
	case IOXST_PowerUp:
		mcPowerUps.Add(&psSpawn->sPosition);
		break;
	case IOXST_Blade:
		mcBlades.AddBlade(&psSpawn->sPosition, psSpawn->fAmplitude);
		break;
	case IOXST_Turret:
		mcTurrets.Add(&psSpawn->sPosition, psSpawn->bBottom);
		break;
	case IOXST_Bomber:
		mcBlades.AddBomber(&psSpawn->sPosition);
		break;
	case IOXST_Slider:
		mcSliders.Add(&psSpawn->sPosition, psSpawn->fLeft, psSpawn->fRight, psSpawn->bBottom);
		break;
	case IOXST_Spinner:
		mcSpinners.Add(&psSpawn->sPosition, psSpawn->bBottom, psSpawn->bLeft);
		break;
	case IOXST_Rocket:
		mcRockets.Add(&psSpawn->sPosition);
		break;
	case IOXST_Dragon:
		mcDragons.Add(&psSpawn->sPosition);
		break;
	case IOXST_Laser:
		mcLasers.Add(&psSpawn->sPosition);
		break;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// CheckBulletObjectCollisions: the player's bullets against everything
// and then the walls, where they spark; everybody else's against the
// player.  A bullet that hits is gone.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::CheckBulletCollisions(void)
{
	size			i;
	SIOXBullet*		psBullet;
	SFloat32Vec3	sMiddle;
	SFloat32Vec3	sPlayer;
	SFloat32Vec3	sAway;

	for (i = 0; i < mcBullets.NumBullets(); i++)
	{
		psBullet = mcBullets.GetBullet(i);
		if (psBullet->bGone)
		{
			continue;
		}

		if (psBullet->eType == IOXBT_Player)
		{
			if (PlayerBulletHits(psBullet))
			{
				psBullet->bGone = true;
			}
			else
			{
				sMiddle = psBullet->sPosition;
				sMiddle.x += IOX_PLAYER_BULLET_MIDDLE_X;
				if (mcCollision.IsSphereColliding(&sMiddle, psBullet->GetRadius()))
				{
					mcEffects.AddParticles(&psBullet->sPosition, 4, &mcRandom);
					psBullet->bGone = true;
				}
			}
		}
		else
		{
			sPlayer = msPlayer.GetPosition();
			Float32Vec3Subtract(&sAway, &psBullet->sPosition, &sPlayer);
			if (sAway.Magnitude() < IOX_PLAYER_RADIUS + psBullet->GetRadius())
			{
				psBullet->bGone = true;
				PlayerHit();
			}
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// IsBulletCollidingWithAnyObject: the first thing a player's bullet
// hits, in the 2003 game's order.  What it kills scores.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXGame::PlayerBulletHits(SIOXBullet* psBullet)
{
	SFloat32Vec3*	psPosition;
	float32			fRadius;
	SIOXEnemy*		psHit;

	psPosition = &psBullet->sPosition;
	fRadius = IOX_PLAYER_BULLET_HIT;
	if (Collide(psPosition, fRadius, &mcTurrets, IOX_ENEMY_RADIUS, true, true))
	{
		mcSounds.Play(IOXS_TurretDeath, true);
		return true;
	}
	if (Collide(psPosition, fRadius, &mcSliders, IOX_ENEMY_RADIUS, true, true))
	{
		mcSounds.Play(IOXS_SliderDeath, true);
		return true;
	}
	psHit = Collide(psPosition, fRadius, &mcBlades, IOX_ENEMY_RADIUS, true, true);
	if (psHit)
	{
		mcSounds.Play((psHit->eType == IOXET_Bomber) ? IOXS_BomberDeath : IOXS_BladeDeath, true);
		return true;
	}
	if (Collide(psPosition, fRadius, &mcSpinners, IOX_ENEMY_RADIUS, true, true))
	{
		mcSounds.Play(IOXS_SpinnerDeath, true);
		return true;
	}
	if (Collide(psPosition, fRadius, &mcRockets, IOX_ENEMY_RADIUS, true, true))
	{
		mcSounds.Play(IOXS_RocketDeath, true);
		return true;
	}
	if (Collide(psPosition, fRadius, &mcDragons, IOX_ENEMY_RADIUS, false, false))
	{
		mcEffects.AddParticles(psPosition, 2, &mcRandom);
		mcSounds.Play(IOXS_DragonHit1, true);
		return true;
	}
	psHit = Collide(psPosition, fRadius, &mcPowerUps, IOX_ENEMY_RADIUS, false, false);
	if (psHit)
	{
		mcEffects.AddParticles(psPosition, 4, &mcRandom);
		mcSounds.Play(IOXS_PowerUpHit, true);
		((SIOXPowerUp*)psHit)->iHits++;
		return true;
	}
	return PlayerBulletHitsBoss(psBullet);
}


//////////////////////////////////////////////////////////////////////////
//
// Once the boss has stopped: its side cannons from the right of it,
// above and below; its front, which only clangs, while it's whole; and
// then its eye.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXGame::PlayerBulletHitsBoss(SIOXBullet* psBullet)
{
	float32	fX;
	float32	fY;

	if (!mcBoss.mbSpawned || (mcBoss.mfXSpeed != 0.0f))
	{
		return false;
	}

	fX = psBullet->sPosition.x;
	fY = psBullet->sPosition.y;
	if ((fY < IOX_BOSS_Y + 39.0f) && (fY > IOX_BOSS_Y + 20.0f) && mcBoss.mbTopCannon && (fX > mcBoss.mfXPosition))
	{
		mcBoss.miTopCannonPower--;
		mcSounds.Play(IOXS_DragonHit2, true);
		return true;
	}
	if ((fY > IOX_BOSS_Y - 39.0f) && (fY < IOX_BOSS_Y - 20.0f) && mcBoss.mbBottomCannon && (fX > mcBoss.mfXPosition))
	{
		mcBoss.miBottomCannonPower--;
		mcSounds.Play(IOXS_DragonHit2, true);
		return true;
	}
	if ((fY > IOX_BOSS_Y - 20.0f) && (fY < IOX_BOSS_Y + 20.0f) && mcBoss.mbFrontCannon && (fX > mcBoss.mfXPosition - 70.0f))
	{
		mcSounds.Play(IOXS_DragonHit2, true);
		return true;
	}
	if ((fY > IOX_BOSS_Y - 4.0f) && (fY < IOX_BOSS_Y + 4.0f) && !mcBoss.mbFrontCannon && (fX > mcBoss.mfXPosition + 40.0f))
	{
		mcSounds.Play(IOXS_DragonHit1, true);
		mcBoss.miPower--;
		mcBoss.mfWhiteEye = IOX_BOSS_WHITE_EYE;
		return true;
	}
	return false;
}


//////////////////////////////////////////////////////////////////////////
//
// IsObjectCollidingWithEnemyArray: the first of pcEnemies that a
// sphere at psPosition hits, NULL if none.  A dragon is hit anywhere
// along it and is never killed; a laser is hit by crossing its x while
// it's on.  Anything else hit is killed if bKill, and scores if bScore.
//
//////////////////////////////////////////////////////////////////////////
SIOXEnemy* CIOXGame::Collide(SFloat32Vec3* psPosition, float32 fRadius, CIOXEnemies* pcEnemies, float32 fEnemyRadius, bool bKill, bool bScore)
{
	size			i;
	int32			j;
	SIOXEnemy*		psEnemy;
	SIOXDragon*		psDragon;
	SIOXLaser*		psLaser;
	SFloat32Vec3	sAway;
	SFloat32Vec3	sEnemy;

	for (i = 0; i < pcEnemies->NumEnemies(); i++)
	{
		psEnemy = pcEnemies->GetEnemy(i);
		if (psEnemy->bGone)
		{
			continue;
		}

		if (psEnemy->eType == IOXET_Dragon)
		{
			psDragon = (SIOXDragon*)psEnemy;
			for (j = 0; j < IOX_DRAGON_SEGMENTS; j++)
			{
				Float32Vec3Subtract(&sAway, &psDragon->asSegments[j], psPosition);
				if (sAway.Magnitude() < fEnemyRadius + fRadius)
				{
					return psEnemy;
				}
			}
		}
		else if (psEnemy->eType == IOXET_Laser)
		{
			psLaser = (SIOXLaser*)psEnemy;
			if (psLaser->bOn)
			{
				if ((psPosition->x > psLaser->sMatrix.pos.x - fRadius) && (psPosition->x < psLaser->sMatrix.pos.x + fRadius))
				{
					return psEnemy;
				}
			}
		}
		else
		{
			sEnemy = psEnemy->GetPosition();
			Float32Vec3Subtract(&sAway, &sEnemy, psPosition);
			if (sAway.Magnitude() < fEnemyRadius + fRadius)
			{
				if (bKill)
				{
					KillEnemy(psEnemy, bScore);
				}
				return psEnemy;
			}
		}
	}
	return NULL;
}


//////////////////////////////////////////////////////////////////////////
//
// CheckPlayerWorldCollisions.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::CheckPlayerWorldCollisions(void)
{
	SFloat32Vec3	sMiddle;

	if (!msPlayer.bDead)
	{
		sMiddle = msPlayer.GetMiddle();
		if (mcCollision.IsSphereColliding(&sMiddle, IOX_PLAYER_RADIUS))
		{
			PlayerHit();
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// CheckPlayerObjectCollisions: what the player flies into hurts it, and
// what it can be killed by dies without scoring.  A power up is picked
// up.  Only the first thing touched counts.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::CheckPlayerEnemyCollisions(void)
{
	SFloat32Vec3	sPosition;
	SIOXEnemy*		psPowerUp;

	if (msPlayer.bDead)
	{
		return;
	}

	sPosition = msPlayer.GetPosition();
	if (Collide(&sPosition, IOX_PLAYER_RADIUS, &mcTurrets, IOX_TURRET_RADIUS, true, false) ||
		Collide(&sPosition, IOX_PLAYER_RADIUS, &mcSliders, IOX_ENEMY_RADIUS, true, false) ||
		Collide(&sPosition, IOX_PLAYER_RADIUS, &mcBlades, IOX_ENEMY_RADIUS, true, false) ||
		Collide(&sPosition, IOX_PLAYER_RADIUS, &mcSpinners, IOX_ENEMY_RADIUS, true, false) ||
		Collide(&sPosition, IOX_PLAYER_RADIUS, &mcRockets, IOX_ENEMY_RADIUS, true, false) ||
		Collide(&sPosition, IOX_PLAYER_RADIUS, &mcDragons, IOX_ENEMY_RADIUS, true, false) ||
		Collide(&sPosition, IOX_PLAYER_RADIUS, &mcLasers, IOX_ENEMY_RADIUS, true, false))
	{
		PlayerHit();
		return;
	}
	psPowerUp = Collide(&sPosition, IOX_PLAYER_RADIUS, &mcPowerUps, IOX_ENEMY_RADIUS, true, false);
	if (psPowerUp)
	{
		CollectPowerUp((SIOXPowerUp*)psPowerUp);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The player loses a power.  Below 3 it dies, and everything on the
// screen goes with it, scoring nothing.  God mode feels nothing.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::PlayerHit(void)
{
	SFloat32Vec3	sPosition;

	if (mbGodMode || msPlayer.bDead)
	{
		return;
	}

	msPlayer.iPower--;
	if (msPlayer.iPower < 3)
	{
		sPosition = msPlayer.GetPosition();
		mcEffects.AddExplosion(&sPosition);
		mcSounds.Play(IOXS_PlayerDeath, false);
		msPlayer.iLives--;
		msPlayer.bDead = true;
		meState = IOXGS_Dying;
		KillAllEnemies(false);
		KillAllBullets();
		mcBoss.Remove();
		mfStateTime = (msPlayer.iLives == 0) ? IOX_GAME_OVER_TIME : IOX_DYING_TIME;
	}
	else
	{
		mcSounds.Play(IOXS_DragonHit1, true);
	}
	if (msPlayer.iPower == 0)
	{
		msPlayer.iPower = 1;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// PowerupCollect: a smart bomb kills everything on the screen, scoring,
// and its bullets; an upgrade gives a power.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::CollectPowerUp(SIOXPowerUp* psPowerUp)
{
	if (psPowerUp->eState == IOXPUS_Cannister)
	{
		mcSounds.Play(IOXS_SmartBomb, false);
		KillAllEnemies(true);
		KillAllBullets();
	}
	else
	{
		mcSounds.Play(IOXS_WeaponUpgrade, true);
		msPlayer.iPower++;
		if (msPlayer.iPower > IOX_PLAYER_MAX_POWER)
		{
			msPlayer.iPower = IOX_PLAYER_MAX_POWER;
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// It explodes, unless it's a power up, and is gone.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::KillEnemy(SIOXEnemy* psEnemy, bool bScore)
{
	SFloat32Vec3	sPosition;

	if (psEnemy->eType != IOXET_PowerUp)
	{
		sPosition = psEnemy->GetPosition();
		mcEffects.AddExplosion(&sPosition);
	}
	if (bScore)
	{
		AddScore(psEnemy->eType);
	}
	psEnemy->bGone = true;
}


//////////////////////////////////////////////////////////////////////////
//
// KillAllEnemies: everything that can be killed.  Lasers, dragons and
// power ups stay.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::KillAllEnemies(bool bScore)
{
	CIOXEnemies*	apcEnemies[5];
	int32			i;
	size			j;
	SIOXEnemy*		psEnemy;

	apcEnemies[0] = &mcBlades;
	apcEnemies[1] = &mcTurrets;
	apcEnemies[2] = &mcSliders;
	apcEnemies[3] = &mcSpinners;
	apcEnemies[4] = &mcRockets;
	for (i = 0; i < 5; i++)
	{
		for (j = 0; j < apcEnemies[i]->NumEnemies(); j++)
		{
			psEnemy = apcEnemies[i]->GetEnemy(j);
			if (!psEnemy->bGone)
			{
				KillEnemy(psEnemy, bScore);
			}
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Every bullet explodes, scoring nothing.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::KillAllBullets(void)
{
	size		i;
	SIOXBullet*	psBullet;

	for (i = 0; i < mcBullets.NumBullets(); i++)
	{
		psBullet = mcBullets.GetBullet(i);
		if (!psBullet->bGone)
		{
			mcEffects.AddExplosion(&psBullet->sPosition);
			psBullet->bGone = true;
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::AddScore(EIOXEnemyType eType)
{
	switch (eType)
	{
	case IOXET_Bomber:
		msPlayer.iScore += IOX_SCORE_BOMBER;
		break;
	case IOXET_Turret:
		msPlayer.iScore += IOX_SCORE_TURRET;
		break;
	case IOXET_Blade:
		msPlayer.iScore += IOX_SCORE_BLADE;
		break;
	case IOXET_Dragon:
		msPlayer.iScore += IOX_SCORE_DRAGON;
		break;
	case IOXET_Slider:
		msPlayer.iScore += IOX_SCORE_SLIDER;
		break;
	case IOXET_Rocket:
		msPlayer.iScore += IOX_SCORE_ROCKET;
		break;
	case IOXET_Spinner:
		msPlayer.iScore += IOX_SCORE_SPINNER;
		break;
	default:
		break;
	}
	if (msPlayer.iScore > miHighScore)
	{
		miHighScore = msPlayer.iScore;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Nothing left from a game when the demo comes back: no enemies,
// bullets, sparks or boss, and no ship.
//
//////////////////////////////////////////////////////////////////////////
void CIOXGame::ClearAll(void)
{
	mcBlades.Clear();
	mcTurrets.Clear();
	mcSliders.Clear();
	mcSpinners.Clear();
	mcLasers.Clear();
	mcRockets.Clear();
	mcDragons.Clear();
	mcPowerUps.Clear();
	mcBullets.Clear();
	mcEffects.Clear();
	mcBoss.Remove();
	msPlayer.bDead = true;
	msPlayer.iBullets = 0;
}


//////////////////////////////////////////////////////////////////////////
//
// Whether a game is on, not the demo.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXGame::IsPlaying(void)
{
	return meState != IOXGS_Demo;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
CIOXEnemies* CIOXGame::GetEnemies(EIOXEnemyType eType)
{
	switch (eType)
	{
	case IOXET_Blade:
	case IOXET_Bomber:
		return &mcBlades;
	case IOXET_Slider:
		return &mcSliders;
	case IOXET_Laser:
		return &mcLasers;
	case IOXET_Rocket:
		return &mcRockets;
	case IOXET_Turret:
		return &mcTurrets;
	case IOXET_Dragon:
		return &mcDragons;
	case IOXET_Spinner:
		return &mcSpinners;
	case IOXET_PowerUp:
		return &mcPowerUps;
	}
	return NULL;
}

