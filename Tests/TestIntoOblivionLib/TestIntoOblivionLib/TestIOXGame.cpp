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
#include <math.h>
#include "BaseLib/FileUtil.h"
#include "BaseLib/GlobalMemory.h"
#include "StandardLib/Objects.h"
#include "IntoOblivionLib/IOXGame.h"
#include "TestLib/Assert.h"


#define TEST_IOX_GAME_MESHES	".." _FS_ ".." _FS_ ".." _FS_ "Data" _FS_ "Meshes"
#define TEST_IOX_GAME_SEED		7


//////////////////////////////////////////////////////////////////////////
//
// A vector to pass by pointer: one of four in turn, so a call can take
// two.
//
//////////////////////////////////////////////////////////////////////////
static SFloat32Vec3* TestIOXVec(float32 x, float32 y, float32 z)
{
	static SFloat32Vec3	asVectors[4];
	static int32		iNext = 0;
	SFloat32Vec3*		psVector;

	psVector = &asVectors[iNext];
	iNext = (iNext + 1) % 4;
	*psVector = SFloat32Vec3(x, y, z);
	return psVector;
}


//////////////////////////////////////////////////////////////////////////
//
// A game in the demo with the level's walls.
//
//////////////////////////////////////////////////////////////////////////
static void TestIOXGameInit(CIOXGame* pcGame)
{
	pcGame->Init(TEST_IOX_GAME_SEED);
	AssertTrue(pcGame->Read(TEST_IOX_GAME_MESHES));
}


//////////////////////////////////////////////////////////////////////////
//
// The game started from the demo: one step with start pressed.
//
//////////////////////////////////////////////////////////////////////////
static void TestIOXGameStart(CIOXGame* pcGame)
{
	pcGame->GetControls()->bStart = true;
	pcGame->Step();
	AssertInt(IOXGS_Play, pcGame->meState);
}


//////////////////////////////////////////////////////////////////////////
//
// A move for an enemy array tested on its own, a step long, with the
// player at fX, fY.
//
//////////////////////////////////////////////////////////////////////////
static void TestIOXGameMove(SIOXMove* psMove, CIOXGame* pcGame, float32 fX, float32 fY)
{
	psMove->fTime = IOX_STEP_TIME;
	pcGame->mcLevel.GetRect(&psMove->sRect);
	psMove->sPlayer = SFloat32Vec3(fX, fY, IOX_PLANE_Z);
	psMove->pcBullets = &pcGame->mcBullets;
	psMove->pcSounds = &pcGame->mcSounds;
	psMove->pcRandom = &pcGame->mcRandom;
}


//////////////////////////////////////////////////////////////////////////
//
// The screen's rectangle is the 2003 game's: 273 across and 202 up
// round the eye's x and 60.  The level scrolls by its speed.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameLevel(void)
{
	CIOXLevel		cLevel;
	SIOXRect		sRect;
	SFloat32Vec3	sPoint;

	cLevel.Init();
	cLevel.Start(1.0f);
	AssertFloat(IOX_LEVEL_START, cLevel.GetX(), 3);
	cLevel.GetRect(&sRect);
	AssertFloat(13.487f, sRect.sLow.x, 3);
	AssertFloat(286.513f, sRect.sHigh.x, 3);
	AssertFloat(-41.053f, sRect.sLow.y, 3);
	AssertFloat(161.053f, sRect.sHigh.y, 3);

	sPoint = SFloat32Vec3(sRect.sHigh.x + 5.0f, 60.0f, 1000.0f);
	AssertTrue(sRect.Contains(&sPoint, 6.0f));
	sPoint.x += 2.0f;
	AssertFalse(sRect.Contains(&sPoint, 6.0f));
	sPoint = SFloat32Vec3(150.0f, sRect.sLow.y - 19.0f, 0.0f);
	AssertTrue(sRect.Contains(&sPoint, 20.0f));
	AssertFalse(sRect.Contains(&sPoint, 18.0f));

	cLevel.Scroll(10.0f);
	AssertFloat(160.0f, cLevel.GetX(), 3);
	cLevel.SetSpeed(-0.5f);
	cLevel.Scroll(10.0f);
	AssertFloat(155.0f, cLevel.GetX(), 3);
	cLevel.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// Level one's 101 things, each due once when the screen's right edge
// has just passed it, until they're reset.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameSpawner(void)
{
	CIOXSpawner	cSpawner;
	SIOXSpawn*	psSpawn;
	size		i;
	int32		aiCounts[IOXST_Laser + 1];

	cSpawner.Init();
	AssertSize(101, cSpawner.NumSpawns());
	for (i = 0; i <= IOXST_Laser; i++)
	{
		aiCounts[i] = 0;
	}
	for (i = 0; i < cSpawner.NumSpawns(); i++)
	{
		aiCounts[cSpawner.GetSpawn(i)->eType]++;
	}
	AssertInt(7, aiCounts[IOXST_PowerUp]);
	AssertInt(8, aiCounts[IOXST_Blade]);
	AssertInt(23, aiCounts[IOXST_Turret]);
	AssertInt(32, aiCounts[IOXST_Bomber]);
	AssertInt(7, aiCounts[IOXST_Slider]);
	AssertInt(10, aiCounts[IOXST_Spinner]);
	AssertInt(8, aiCounts[IOXST_Rocket]);
	AssertInt(2, aiCounts[IOXST_Dragon]);
	AssertInt(4, aiCounts[IOXST_Laser]);

	AssertNull(cSpawner.NextDue(310.9f));
	psSpawn = cSpawner.NextDue(311.0f);
	AssertNotNull(psSpawn);
	AssertInt(IOXST_Turret, psSpawn->eType);
	AssertInt(310, psSpawn->iSpawnX);
	AssertFloat3(SFloat32Vec3(318.0f, 32.8f, IOX_PLANE_Z), &psSpawn->sPosition, 3);
	AssertTrue(psSpawn->bBottom);
	AssertNull(cSpawner.NextDue(311.0f));
	AssertNull(cSpawner.NextDue(320.0f));

	AssertNotNull(cSpawner.NextDue(371.0f));
	psSpawn = cSpawner.NextDue(371.0f);
	AssertInt(IOXST_Blade, psSpawn->eType);
	AssertFloat(1.4f, psSpawn->fAmplitude, 3);
	psSpawn = cSpawner.NextDue(371.0f);
	AssertInt(IOXST_Blade, psSpawn->eType);
	AssertFloat(-1.4f, psSpawn->fAmplitude, 3);
	AssertNull(cSpawner.NextDue(371.0f));

	cSpawner.Reset();
	psSpawn = cSpawner.NextDue(312.0f);
	AssertInt(310, psSpawn->iSpawnX);
	cSpawner.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// The walls from LevelOneCollision.DRG: the floor at x 340 is 22.6 up,
// the roof from x 463 to 543 is 133.6 up, and there's open tunnel
// between.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameCollision(void)
{
	ObjectsInit();
	{
		CIOXLevelCollision	cCollision;
		SFloat32Vec3		sCentre;

		cCollision.Init();
		AssertFalse(cCollision.IsSphereColliding(TestIOXVec(340.0f, 22.0f, 0.0f), 8.0f));
		AssertTrue(cCollision.Read(TEST_IOX_GAME_MESHES));
		AssertTrue(cCollision.NumEdges() > 500);

		sCentre = SFloat32Vec3(340.0f, 30.0f, IOX_PLANE_Z);
		AssertTrue(cCollision.IsSphereColliding(&sCentre, 8.0f));
		sCentre.y = 31.0f;
		AssertFalse(cCollision.IsSphereColliding(&sCentre, 8.0f));
		sCentre.y = 80.0f;
		AssertFalse(cCollision.IsSphereColliding(&sCentre, 8.0f));
		sCentre.y = 22.0f;
		AssertTrue(cCollision.IsSphereColliding(&sCentre, 1.0f));
		sCentre.y = 18.0f;
		AssertFalse(cCollision.IsSphereColliding(&sCentre, 1.0f));  //Inside the wall isn't touching it.

		sCentre = SFloat32Vec3(500.0f, 126.0f, IOX_PLANE_Z);
		AssertTrue(cCollision.IsSphereColliding(&sCentre, 8.0f));
		sCentre.y = 125.0f;
		AssertFalse(cCollision.IsSphereColliding(&sCentre, 8.0f));
		sCentre = SFloat32Vec3(200.0f, 126.0f, IOX_PLANE_Z);
		AssertFalse(cCollision.IsSphereColliding(&sCentre, 8.0f));

		cCollision.Kill();
	}
	ObjectsFlush();
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// The ship speeds up by half a frame's push a step, to 1.5 a fiftieth,
// and stops in four steps when let go.  It's kept 16 in from the
// screen's edges.  Its power says how many bullets it can have flying.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGamePlayer(void)
{
	SIOXPlayer		sPlayer;
	CIOXBullets		cBullets;
	SIOXRect		sRect;
	CIOXLevel		cLevel;
	int32			i;
	float32			fX;
	SFloat32Vec3	sPosition;
	float32			fOrbX;
	float32			fOrbY;

	cLevel.Init();
	cLevel.Start(0.0f);
	cLevel.GetRect(&sRect);
	cBullets.Init();
	sPlayer.Init();
	AssertTrue(sPlayer.bDead);
	AssertInt(IOX_PLAYER_LIVES, sPlayer.iLives);
	sPlayer.Restart(IOX_PLAYER_START_X);
	AssertFalse(sPlayer.bDead);
	sPosition = sPlayer.GetPosition();
	AssertFloat3(SFloat32Vec3(80.0f, 80.0f, IOX_PLANE_Z), &sPosition, 3);

	sPlayer.Move(IOX_STEP_TIME, &sRect, 1.0f, 0.0f, 0.0f);
	AssertFloat(0.5f, sPlayer.fXVelocity, 3);
	AssertFloat(80.0f + 0.5f * IOX_STEP_TIME, sPlayer.sMatrix.pos.x, 3);
	sPlayer.Move(IOX_STEP_TIME, &sRect, 1.0f, 0.0f, 0.0f);
	sPlayer.Move(IOX_STEP_TIME, &sRect, 1.0f, 0.0f, 0.0f);
	AssertFloat(1.5f, sPlayer.fXVelocity, 3);
	sPlayer.Move(IOX_STEP_TIME, &sRect, 1.0f, 0.0f, 0.0f);
	AssertFloat(1.5f, sPlayer.fXVelocity, 3);
	sPlayer.Move(IOX_STEP_TIME, &sRect, 0.0f, 0.0f, 0.0f);
	AssertFloat(1.2f, sPlayer.fXVelocity, 3);
	sPlayer.Move(IOX_STEP_TIME, &sRect, 0.0f, 0.0f, 0.0f);
	sPlayer.Move(IOX_STEP_TIME, &sRect, 0.0f, 0.0f, 0.0f);
	AssertFloat(0.6f, sPlayer.fXVelocity, 3);
	sPlayer.Move(IOX_STEP_TIME, &sRect, 0.0f, 0.0f, 0.0f);
	AssertFloat(0.0f, sPlayer.fXVelocity, 3);

	for (i = 0; i < 500; i++)
	{
		sPlayer.Move(IOX_STEP_TIME, &sRect, -1.0f, 1.0f, 0.0f);
	}
	AssertFloat(sRect.sLow.x + IOX_PLAYER_EDGE, sPlayer.sMatrix.pos.x, 3);
	AssertFloat(sRect.sHigh.y - IOX_PLAYER_EDGE, sPlayer.sMatrix.pos.y, 3);
	AssertFloat(0.0f, sPlayer.fXVelocity, 3);

	//Level for more than 70 fiftieths, it rolls.
	sPlayer.Restart(150.0f);
	for (i = 0; i < 200; i++)
	{
		sPlayer.Move(IOX_STEP_TIME, &sRect, 0.0f, 0.0f, 0.0f);
	}
	AssertTrue(sPlayer.fTimeLevel > 70.0f);
	AssertTrue(sPlayer.fRotation > 0.1f);
	AssertTrue(sPlayer.sMatrix.y.y < 1.0f);

	AssertTrue(sPlayer.Fire(&cBullets));
	AssertInt(1, sPlayer.iBullets);
	AssertFalse(sPlayer.Fire(&cBullets));
	AssertSize(1, cBullets.NumBullets());
	AssertFloat3(SFloat32Vec3(IOX_PLAYER_BULLET_SPEED, 0.0f, 0.0f), &cBullets.GetBullet(0)->sVelocity, 3);

	sPlayer.iPower = 5;
	sPlayer.Move(IOX_STEP_TIME, &sRect, 0.0f, 0.0f, 0.0f);
	AssertInt(9, sPlayer.iMaxBullets);
	AssertInt(2, sPlayer.iOrbs);
	//The orbs are their distance from the ship, one above and one below.  They lean a little by the orbs' speed
	//across, which wobbles by a step about the ship's (as 2003's did), ending wherever the compiler's rounding leaves it.
	fOrbX = sPlayer.asOrbs[0].x - sPlayer.sMatrix.pos.x;
	fOrbY = sPlayer.asOrbs[0].y - sPlayer.sMatrix.pos.y;
	AssertFloat(IOX_ORB_DISTANCE, sqrtf(fOrbX * fOrbX + fOrbY * fOrbY), 3);
	AssertTrue(fOrbY > IOX_ORB_DISTANCE * 0.99f);
	AssertFloat(fOrbX, sPlayer.asOrbs[1].x - sPlayer.sMatrix.pos.x, 3);
	AssertFloat(-fOrbY, sPlayer.asOrbs[1].y - sPlayer.sMatrix.pos.y, 3);
	AssertTrue(sPlayer.Fire(&cBullets));
	AssertInt(4, sPlayer.iBullets);
	AssertSize(4, cBullets.NumBullets(IOXBT_Player));

	//Bullets off the screen are gone, and the player can fire again.
	fX = sPlayer.sMatrix.pos.x;
	for (i = 0; i < 200; i++)
	{
		cBullets.Move(IOX_STEP_TIME, &sRect, &sPlayer.iBullets);
	}
	AssertSize(0, cBullets.NumBullets());
	AssertInt(0, sPlayer.iBullets);

	sPlayer.bDead = true;
	sPlayer.Move(IOX_STEP_TIME, &sRect, 1.0f, 0.0f, 0.0f);
	AssertInt(0, sPlayer.iPower);
	AssertFloat(fX, sPlayer.sMatrix.pos.x, 3);
	AssertFalse(sPlayer.Fire(&cBullets));

	cBullets.Kill();
	cLevel.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// Each kind of enemy on its own, moved as the game moves it.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameEnemies(void)
{
	CIOXGame		cGame;
	SIOXMove		sMove;
	int32			i;
	SIOXTurret*		psTurret;
	SIOXSiner*		psBlade;
	SIOXLaser*		psLaser;
	SIOXRocket*		psRocket;
	SIOXDragon*		psDragon;
	SIOXSlider*		psSlider;
	SIOXSpinner*	psSpinner;
	SIOXPowerUp*	psPowerUp;
	SFloat32Vec3	sHead;

	cGame.Init(TEST_IOX_GAME_SEED);

	//A turret faces the player across and up, and first fires 20 fiftieths after it comes, straight at it.
	cGame.mcLevel.SetX(300.0f);
	TestIOXGameMove(&sMove, &cGame, 200.0f, 80.0f);
	cGame.mcTurrets.Add(TestIOXVec(318.0f, 32.8f, IOX_PLANE_Z), true);
	psTurret = cGame.mcTurrets.Get(0);
	AssertFloat(1.0f, psTurret->sMatrix.y.y, 3);
	for (i = 0; i < 47; i++)
	{
		cGame.mcTurrets.Move(&sMove);
	}
	AssertSize(0, cGame.mcBullets.NumBullets());
	AssertFloat(118.0f / sqrtf(118.0f * 118.0f + 47.2f * 47.2f), psTurret->sMatrix.x.x, 3);
	AssertFloat(-47.2f / sqrtf(118.0f * 118.0f + 47.2f * 47.2f), psTurret->sMatrix.x.z, 3);
	for (i = 0; i < 3; i++)
	{
		cGame.mcTurrets.Move(&sMove);
	}
	AssertSize(1, cGame.mcBullets.NumBullets(IOXBT_Flash));
	AssertInt(1, cGame.mcSounds.GetCount(IOXS_TurretFire));
	AssertTrue(cGame.mcBullets.GetBullet(0)->sVelocity.x < 0.0f);
	AssertTrue(cGame.mcBullets.GetBullet(0)->sVelocity.y > 0.0f);
	cGame.mcTurrets.Add(TestIOXVec(488.0f, 126.7f, IOX_PLANE_Z), false);
	AssertFloat(-1.0f, cGame.mcTurrets.Get(1)->sMatrix.y.y, 3);
	cGame.mcTurrets.Clear();
	cGame.mcBullets.Clear();

	//A blade starts at the top of its wave, runs flat and fast, then weaves.
	cGame.mcBlades.AddBlade(TestIOXVec(378.0f, 80.0f, IOX_PLANE_Z), 1.4f);
	psBlade = cGame.mcBlades.Get(0);
	cGame.mcBlades.Move(&sMove);
	AssertFloat(80.0f + 30.0f * 1.4f, psBlade->sMatrix.pos.y, 2);
	AssertFloat(378.0f - 1.2f * 3.0f * IOX_STEP_TIME, psBlade->sMatrix.pos.x, 3);
	for (i = 0; i < 120; i++)
	{
		cGame.mcBlades.Move(&sMove);
	}
	AssertTrue(psBlade->fFlatTime <= 0.0f);
	AssertTrue(psBlade->sMatrix.pos.y < 100.0f);
	cGame.mcBlades.Clear();

	//A laser is off for 38 fiftieths, then on for 9.5, sounding once.
	cGame.mcLasers.Add(TestIOXVec(400.0f, 80.0f, IOX_PLANE_Z));
	psLaser = cGame.mcLasers.Get(0);
	for (i = 0; i < 91; i++)
	{
		cGame.mcLasers.Move(&sMove);
	}
	AssertFalse(psLaser->bOn);
	cGame.mcLasers.Move(&sMove);
	AssertTrue(psLaser->bOn);
	AssertInt(1, cGame.mcSounds.GetCount(IOXS_LaserFire));
	for (i = 0; i < 22; i++)
	{
		cGame.mcLasers.Move(&sMove);
	}
	AssertTrue(psLaser->bOn);
	cGame.mcLasers.Move(&sMove);
	AssertFalse(psLaser->bOn);
	AssertInt(1, cGame.mcSounds.GetCount(IOXS_LaserFire));
	cGame.mcLasers.Clear();

	//A rocket waits until the player is within 40 across, then goes up 0.9 a step.
	cGame.mcRockets.Add(TestIOXVec(300.0f, 26.0f, IOX_PLANE_Z));
	psRocket = cGame.mcRockets.Get(0);
	cGame.mcRockets.Move(&sMove);
	AssertFloat(26.0f, psRocket->sMatrix.pos.y, 3);
	TestIOXGameMove(&sMove, &cGame, 270.0f, 80.0f);
	cGame.mcRockets.Move(&sMove);
	cGame.mcRockets.Move(&sMove);
	AssertFloat(27.8f, psRocket->sMatrix.pos.y, 3);
	TestIOXGameMove(&sMove, &cGame, 200.0f, 80.0f);
	cGame.mcRockets.Move(&sMove);
	AssertFloat(28.7f, psRocket->sMatrix.pos.y, 3);
	cGame.mcRockets.Clear();

	//A dragon's pieces follow its head, ten steps apart; it starts curled up 55 right of where it goes round.
	cGame.mcDragons.Add(TestIOXVec(300.0f, 80.0f, IOX_PLANE_Z));
	psDragon = cGame.mcDragons.Get(0);
	AssertFloat(355.0f, psDragon->sMatrix.pos.x, 3);
	for (i = 0; i < 40; i++)
	{
		cGame.mcDragons.Move(&sMove);
	}
	sHead = psDragon->asSegments[0];
	for (i = 0; i < 9; i++)
	{
		cGame.mcDragons.Move(&sMove);
	}
	AssertFloat3(sHead, &psDragon->asSegments[1], 3);
	sHead = psDragon->GetPosition();
	AssertFloat3(psDragon->asSegments[0], &sHead, 3);
	AssertTrue(psDragon->sMatrix.pos.y < 80.0f);
	AssertFloat3(SFloat32Vec3(355.0f, 80.0f, IOX_PLANE_Z), &psDragon->asSegments[13], 3);
	cGame.mcDragons.Clear();

	//A slider goes left along its rail and turns back at its end.
	cGame.mcSliders.Add(TestIOXVec(300.0f, 42.5f, IOX_PLANE_Z), 290.0f, 400.0f, true);
	psSlider = cGame.mcSliders.Get(0);
	for (i = 0; i < 20; i++)
	{
		cGame.mcSliders.Move(&sMove);
	}
	AssertFloat(290.0f + 1.3f * IOX_STEP_TIME, psSlider->sMatrix.pos.x, 2);
	AssertFloat(1.3f, psSlider->fVelocity, 3);
	AssertFloat3(SFloat32Vec3(psSlider->sMatrix.pos.x, psSlider->sMatrix.pos.y, psSlider->sMatrix.pos.z), (SFloat32Vec3*)&psSlider->sLeft.pos, 3);
	cGame.mcSliders.Clear();

	//A spinner from the left slows, turns back, and fires up or down as it goes.
	TestIOXGameMove(&sMove, &cGame, 100.0f, 80.0f);
	sMove.sRect.sLow.x = 0.0f;
	sMove.sRect.sHigh.x = 2000.0f;
	cGame.mcSpinners.Add(TestIOXVec(250.0f, 10.0f, IOX_PLANE_Z), true, true);
	psSpinner = cGame.mcSpinners.Get(0);
	for (i = 0; i < 400; i++)
	{
		cGame.mcSpinners.Move(&sMove);
		if (cGame.mcSounds.GetCount(IOXS_SpinnerFire) > 0)
		{
			break;
		}
	}
	AssertInt(1, cGame.mcSounds.GetCount(IOXS_SpinnerFire));
	AssertTrue(psSpinner->sVelocity.x < 0.0f);
	AssertSize(1, cGame.mcBullets.NumBullets(IOXBT_Glow));
	if (cGame.mcBullets.NumBullets() == 1)
	{
		AssertFloat(-0.75f, cGame.mcBullets.GetBullet(0)->sVelocity.y, 3);
	}
	cGame.mcSpinners.Clear();
	cGame.mcBullets.Clear();

	//A power up shot four times becomes an upgrade, and four more a smart bomb again.
	cGame.mcPowerUps.Add(TestIOXVec(300.0f, 25.0f, IOX_PLANE_Z));
	psPowerUp = cGame.mcPowerUps.Get(0);
	psPowerUp->iHits = 4;
	cGame.mcPowerUps.SetPlayerPower(1);
	cGame.mcPowerUps.Move(&sMove);
	AssertInt(IOXPUS_Fire, psPowerUp->eState);
	psPowerUp->iHits = 4;
	cGame.mcPowerUps.Move(&sMove);
	AssertInt(IOXPUS_Cannister, psPowerUp->eState);
	psPowerUp->iHits = 4;
	cGame.mcPowerUps.SetPlayerPower(3);
	cGame.mcPowerUps.Move(&sMove);
	AssertInt(IOXPUS_Orb, psPowerUp->eState);

	//Off the screen by more than 20, it's gone.
	cGame.mcLevel.SetX(1000.0f);
	TestIOXGameMove(&sMove, &cGame, 1000.0f, 80.0f);
	cGame.mcPowerUps.Move(&sMove);
	AssertSize(0, cGame.mcPowerUps.NumEnemies());

	cGame.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// The player's bullets kill and score; flying into things kills them
// without scoring, and hurts the player unless god mode is on.  A
// smart bomb kills everything, scoring.  Below 3 power the player
// dies, and starts again from the last restart point it passed.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameHits(void)
{
	ObjectsInit();
	{
		CIOXGame		cGame;
		SFloat32Vec3	sPlayer;
		int32			i;

		TestIOXGameInit(&cGame);
		TestIOXGameStart(&cGame);
		AssertFalse(cGame.msPlayer.bDead);
		AssertInt(3, cGame.msPlayer.iLives);
		AssertInt(0, cGame.msPlayer.iScore);

		//Shot.
		sPlayer = cGame.msPlayer.GetPosition();
		cGame.mcTurrets.Add(TestIOXVec(sPlayer.x + 30.0f, sPlayer.y, IOX_PLANE_Z), true);
		cGame.GetControls()->bFire = true;
		for (i = 0; i < 20; i++)
		{
			cGame.Step();
		}
		AssertInt(200, cGame.msPlayer.iScore);
		AssertInt(200, cGame.miHighScore);
		AssertSize(0, cGame.mcTurrets.NumEnemies());
		AssertInt(1, cGame.mcSounds.GetCount(IOXS_TurretDeath));
		AssertInt(1, cGame.mcSounds.GetCount(IOXS_PlayerFire));
		AssertSize(1, cGame.mcEffects.NumExplosions());
		AssertInt(0, cGame.msPlayer.iBullets);

		//Rammed in god mode: the blade dies, scoring nothing, and the player feels nothing.
		cGame.mbGodMode = true;
		sPlayer = cGame.msPlayer.GetPosition();
		cGame.mcBlades.AddBomber(TestIOXVec(sPlayer.x + 5.0f, sPlayer.y, IOX_PLANE_Z));
		cGame.Step();
		cGame.Step();
		AssertSize(0, cGame.mcBlades.NumEnemies());
		AssertInt(200, cGame.msPlayer.iScore);
		AssertInt(1, cGame.msPlayer.iPower);
		cGame.mbGodMode = false;

		//An upgrade gives a power.
		sPlayer = cGame.msPlayer.GetPosition();
		cGame.mcPowerUps.Add(TestIOXVec(sPlayer.x + 5.0f, sPlayer.y, IOX_PLANE_Z));
		cGame.mcPowerUps.Get(0)->eState = IOXPUS_Fire;
		cGame.Step();
		AssertInt(2, cGame.msPlayer.iPower);
		AssertInt(1, cGame.mcSounds.GetCount(IOXS_WeaponUpgrade));
		cGame.Step();
		AssertSize(0, cGame.mcPowerUps.NumEnemies());

		//A smart bomb kills what's there, scoring, and the bullets.
		sPlayer = cGame.msPlayer.GetPosition();
		cGame.mcTurrets.Add(TestIOXVec(sPlayer.x + 100.0f, sPlayer.y + 40.0f, IOX_PLANE_Z), true);
		cGame.mcSpinners.Add(TestIOXVec(sPlayer.x + 100.0f, sPlayer.y - 40.0f, IOX_PLANE_Z), true, false);
		cGame.mcLasers.Add(TestIOXVec(sPlayer.x + 120.0f, 80.0f, IOX_PLANE_Z));
		cGame.mcBullets.Add(IOXBT_Glow, TestIOXVec(sPlayer.x + 50.0f, sPlayer.y + 50.0f, IOX_PLANE_Z), TestIOXVec(0.0f, 0.0f, 0.0f));
		cGame.mcPowerUps.Add(TestIOXVec(sPlayer.x + 5.0f, sPlayer.y, IOX_PLANE_Z));
		cGame.Step();
		AssertInt(1, cGame.mcSounds.GetCount(IOXS_SmartBomb));
		AssertInt(200 + 200 + 250, cGame.msPlayer.iScore);
		cGame.Step();
		AssertSize(0, cGame.mcTurrets.NumEnemies());
		AssertSize(0, cGame.mcSpinners.NumEnemies());
		AssertSize(1, cGame.mcLasers.NumEnemies());
		AssertSize(0, cGame.mcBullets.NumBullets());
		cGame.mcLasers.Clear();

		//Shot by a turret's bullet at power 2: dead.
		sPlayer = cGame.msPlayer.GetPosition();
		cGame.mcTurrets.Add(TestIOXVec(sPlayer.x + 100.0f, sPlayer.y + 40.0f, IOX_PLANE_Z), true);
		cGame.mcBullets.Add(IOXBT_Flash, TestIOXVec(sPlayer.x + 10.0f, sPlayer.y, IOX_PLANE_Z), TestIOXVec(0.0f, 0.0f, 0.0f));
		cGame.Step();
		AssertTrue(cGame.msPlayer.bDead);
		AssertInt(IOXGS_Dying, cGame.meState);
		AssertInt(2, cGame.msPlayer.iLives);
		AssertInt(650, cGame.msPlayer.iScore);
		AssertInt(1, cGame.mcSounds.GetCount(IOXS_PlayerDeath));
		cGame.Step();
		AssertSize(0, cGame.mcTurrets.NumEnemies());

		//75 fiftieths later it's back where the level starts.
		cGame.mcLevel.SetX(1000.0f);
		for (i = 0; i < 178; i++)
		{
			cGame.Step();
		}
		AssertInt(IOXGS_Dying, cGame.meState);
		cGame.Step();
		AssertInt(IOXGS_Play, cGame.meState);
		AssertFalse(cGame.msPlayer.bDead);
		AssertInt(1, cGame.msPlayer.iPower);
		AssertFloat(IOX_LEVEL_START + IOX_STEP_TIME, cGame.mcLevel.GetX(), 3);

		//The level's walls hurt it; past 1700 it starts again at 1650.
		cGame.msPlayer.iPower = 4;
		cGame.mcLevel.SetX(1800.0f);
		cGame.msPlayer.SetPosition(TestIOXVec(1775.0f, 134.0f, IOX_PLANE_Z));  //Against the roof.
		cGame.Step();
		AssertInt(3, cGame.msPlayer.iPower);
		AssertFalse(cGame.msPlayer.bDead);
		AssertInt(1, cGame.mcSounds.GetCount(IOXS_DragonHit1));
		cGame.Step();
		AssertTrue(cGame.msPlayer.bDead);
		AssertInt(1, cGame.msPlayer.iLives);
		for (i = 0; i < 180; i++)
		{
			cGame.Step();
		}
		AssertInt(IOXGS_Play, cGame.meState);
		AssertFloat(1650.0f + IOX_STEP_TIME, cGame.mcLevel.GetX(), 3);
		AssertFloat(1570.0f, cGame.msPlayer.sMatrix.pos.x, 0);

		//The last life lost, the game ends after 150 fiftieths, with the theme and the high score to save.
		cGame.msPlayer.SetPosition(TestIOXVec(1775.0f, 134.0f, IOX_PLANE_Z));
		cGame.Step();
		AssertInt(0, cGame.msPlayer.iLives);
		cGame.GetSounds()->TakeSongChanged();
		for (i = 0; i < 359; i++)
		{
			cGame.Step();
		}
		AssertInt(IOXGS_Dying, cGame.meState);
		for (i = 0; i < 2; i++)
		{
			cGame.Step();
		}
		AssertInt(IOXGS_Demo, cGame.meState);
		AssertTrue(cGame.GetSounds()->TakeSongChanged());
		AssertInt(IOXSONG_Theme, cGame.GetSounds()->GetSong());
		AssertTrue(cGame.mbHighScoreChanged);
		AssertInt(650, cGame.miHighScore);
		AssertInt(1, cGame.miTitle);
		AssertFloat(IOX_LEVEL_START, cGame.mcLevel.GetX(), 3);

		cGame.Kill();
	}
	ObjectsFlush();
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
// The boss comes when the screen reaches the level's end, and is beaten
// by shooting its side cannons, then its eye.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameBoss(void)
{
	CIOXGame	cGame;
	int32		i;

	cGame.Init(TEST_IOX_GAME_SEED);
	TestIOXGameStart(&cGame);
	cGame.mbGodMode = true;
	cGame.mcLevel.SetX(IOX_LEVEL_END - IOX_SCREEN_HALF_WIDTH - 0.1f);
	cGame.msPlayer.SetPosition(TestIOXVec(5950.0f, 120.0f, IOX_PLANE_Z));
	cGame.Step();
	AssertTrue(cGame.mcBoss.mbSpawned);
	AssertFloat(0.0f, cGame.mcLevel.GetSpeed(), 3);
	AssertFloat(6090.0f + IOX_BOSS_DISTANCE, cGame.mcBoss.msMatrix.pos.x, 3);
	AssertTrue(cGame.mcBoss.IsUndamagedShown());
	AssertFalse(cGame.mcBoss.IsDamagedShown());

	for (i = 0; i < 2000; i++)
	{
		cGame.Step();
		if (cGame.mcBoss.mfXSpeed == 0.0f)
		{
			break;
		}
	}
	AssertFloat(0.0f, cGame.mcBoss.mfXSpeed, 3);
	AssertTrue(cGame.mcBoss.msMatrix.pos.x < 6090.0f);
	AssertTrue(cGame.mcBoss.msMatrix.pos.x > 6080.0f);
	cGame.Step();
	AssertSize(2, cGame.mcBullets.NumBullets(IOXBT_BigBoss));
	AssertSize(2, cGame.mcBullets.NumBullets(IOXBT_SmallBoss));
	AssertSize(1, cGame.mcBullets.NumBullets(IOXBT_Glow));

	//The front only clangs; the top cannon goes after 11 hits, its bomb falling away.
	cGame.mcBullets.Add(IOXBT_Player, TestIOXVec(6100.0f, 90.0f, IOX_PLANE_Z), TestIOXVec(0.0f, 0.0f, 0.0f));
	cGame.Step();
	AssertInt(IOX_BOSS_CANNON_POWER, cGame.mcBoss.miTopCannonPower);
	AssertInt(1, cGame.mcSounds.GetCount(IOXS_DragonHit2));
	for (i = 0; i <= IOX_BOSS_CANNON_POWER; i++)
	{
		cGame.mcBullets.Add(IOXBT_Player, TestIOXVec(6100.0f, 120.0f, IOX_PLANE_Z), TestIOXVec(0.0f, 0.0f, 0.0f));
		cGame.Step();
	}
	AssertInt(-1, cGame.mcBoss.miTopCannonPower);
	cGame.Step();
	AssertFalse(cGame.mcBoss.mbTopCannon);
	AssertFalse(cGame.mcBoss.IsTopCannonShown());
	AssertTrue(cGame.mcBoss.mfTopBombX < 0.0f);
	AssertTrue(cGame.mcBoss.mbFrontCannon);

	//Then the bottom one, and the front breaks.
	cGame.mcBoss.miBottomCannonPower = 0;
	cGame.mcBullets.Add(IOXBT_Player, TestIOXVec(6100.0f, 60.0f, IOX_PLANE_Z), TestIOXVec(0.0f, 0.0f, 0.0f));
	cGame.Step();
	cGame.Step();
	AssertFalse(cGame.mcBoss.mbFrontCannon);
	AssertTrue(cGame.mcBoss.IsDamagedShown());
	AssertFalse(cGame.mcBoss.IsUndamagedShown());
	AssertInt(2, cGame.mcSounds.GetCount(IOXS_SliderDeath));

	//Its eye flashes white when it's hit; at no power it dies, the screen is cleared, and the level's done.
	cGame.mcBullets.Add(IOXBT_Player, TestIOXVec(6140.0f, 90.0f, IOX_PLANE_Z), TestIOXVec(0.0f, 0.0f, 0.0f));
	cGame.Step();
	AssertInt(IOX_BOSS_POWER - 1, cGame.mcBoss.miPower);
	AssertTrue(cGame.mcBoss.IsWhiteEyeShown());
	for (i = 0; i < 10; i++)
	{
		cGame.Step();
	}
	AssertFalse(cGame.mcBoss.IsWhiteEyeShown());
	cGame.mcBoss.miPower = 1;
	cGame.mcBullets.Add(IOXBT_Player, TestIOXVec(6140.0f, 90.0f, IOX_PLANE_Z), TestIOXVec(0.0f, 0.0f, 0.0f));
	cGame.Step();
	AssertInt(IOXGS_Exit, cGame.meState);
	AssertFalse(cGame.mcBoss.mbSpawned);
	AssertTrue(cGame.mcEffects.NumExplosions() > 0);

	//The wreck explodes for 100 fiftieths, then after 300 the demo's back, with the theme.
	for (i = 0; i < 719; i++)
	{
		cGame.Step();
	}
	AssertInt(IOXGS_Exit, cGame.meState);
	cGame.Step();
	cGame.Step();
	AssertInt(IOXSONG_Theme, cGame.GetSounds()->GetSong());
	AssertInt(IOXGS_Demo, cGame.meState);
	AssertTrue(cGame.mbHighScoreChanged);
	AssertTrue(cGame.msPlayer.bDead);
	AssertSize(0, cGame.mcEffects.NumExplosions());
	AssertSize(0, cGame.mcBullets.NumBullets());

	cGame.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// The high score is four bytes in a file, saved and loaded.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameHighScore(void)
{
	CIOXGame	cGame;
	CFileUtil	cFileUtil;
	char		szDirectory[] = "Output" _FS_ "IOXGame";
	char		szFilename[] = "Output" _FS_ "IOXGame" _FS_ "score.dat";

	cFileUtil.RemoveDir(szDirectory);
	cFileUtil.TouchDir(szDirectory);
	cGame.Init(TEST_IOX_GAME_SEED);
	AssertFalse(cGame.LoadHighScore(szFilename));
	AssertInt(0, cGame.miHighScore);
	cGame.miHighScore = 12345;
	cGame.mbHighScoreChanged = true;
	AssertTrue(cGame.SaveHighScore(szFilename));
	AssertFalse(cGame.mbHighScoreChanged);
	AssertLong(4, cFileUtil.Size(szFilename));
	cGame.miHighScore = 0;
	AssertTrue(cGame.LoadHighScore(szFilename));
	AssertInt(12345, cGame.miHighScore);
	cGame.Kill();
	cFileUtil.RemoveDir(szDirectory);
}


//////////////////////////////////////////////////////////////////////////
//
// The time a frame took is cut into steps, the rest kept for the next;
// a frame longer than two fiftieths is played as two fiftieths.  The
// cheats change the time while playing.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameAdvance(void)
{
	CIOXGame	cGame;

	cGame.Init(TEST_IOX_GAME_SEED);
	cGame.Advance(1.0f / 60.0f);
	AssertLong(2, cGame.miSteps);
	cGame.Advance(1.0f / 240.0f);
	AssertLong(2, cGame.miSteps);
	cGame.Advance(1.0f / 240.0f);
	AssertLong(3, cGame.miSteps);
	cGame.Advance(1.0f);
	AssertLong(7, cGame.miSteps);

	cGame.GetControls()->bStart = true;
	cGame.Advance(1.0f / 120.0f);
	AssertInt(IOXGS_Play, cGame.meState);
	AssertFalse(cGame.GetControls()->bStart);
	cGame.GetControls()->bFast = true;
	cGame.Advance(1.0f / 60.0f);
	AssertLong(10, cGame.miSteps);
	cGame.AllowCheats();
	AssertTrue(cGame.mbGodMode);
	cGame.Advance(1.0f / 60.0f);
	AssertLong(30, cGame.miSteps);
	cGame.GetControls()->bFast = false;
	cGame.GetControls()->bGodMode = true;
	cGame.Advance(1.0f / 120.0f);
	AssertFalse(cGame.mbGodMode);
	cGame.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// The pilot for the whole run: in the middle of the tunnel, firing as
// fast as it can; at the boss, at its top cannon, its bottom cannon,
// then its eye.
//
//////////////////////////////////////////////////////////////////////////
static void TestIOXGamePilot(CIOXGame* pcGame)
{
	SIOXControls*	psControls;
	float32			fTarget;
	float32			fY;

	psControls = pcGame->GetControls();
	fTarget = 80.0f;
	if (pcGame->mcBoss.mbSpawned)
	{
		if (pcGame->mcBoss.mbTopCannon)
		{
			fTarget = 120.0f;
		}
		else if (pcGame->mcBoss.mbBottomCannon)
		{
			fTarget = 60.0f;
		}
		else
		{
			fTarget = 90.0f;
		}
	}
	fY = pcGame->msPlayer.sMatrix.pos.y;
	psControls->fX = 0.0f;
	psControls->fY = 0.0f;
	if (fY < fTarget - 1.0f)
	{
		psControls->fY = 1.0f;
	}
	else if (fY > fTarget + 1.0f)
	{
		psControls->fY = -1.0f;
	}
	psControls->bFire = (pcGame->miSteps % 6) == 0;
}


//////////////////////////////////////////////////////////////////////////
//
// A whole game in god mode, stepping only the game: the demo, then
// level one from its start to the boss's death, and the demo again.
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGameRun(void)
{
	ObjectsInit();
	{
		CIOXGame	cGame;
		int32		i;
		int64		iStart;
		size		uiSpawned;
		bool		bBoss;
		float32		fFirstX;

		TestIOXGameInit(&cGame);
		cGame.AllowCheats();

		//The demo jumps somewhere at once, and scrolls half a unit a fiftieth.
		cGame.Step();
		fFirstX = cGame.mcLevel.GetX();
		AssertTrue((fFirstX >= 500.0f) && (fFirstX < 6200.0f));
		AssertFloat(IOX_DEMO_SPEED, (float32)fabs(cGame.mcLevel.GetSpeed()), 3);
		for (i = 0; i < 1199; i++)
		{
			cGame.Step();
		}
		AssertInt(IOXGS_Demo, cGame.meState);
		AssertFloat(IOX_TITLE_SECONDS - 10.0f, cGame.mfTitleTime, 1);
		AssertTrue(cGame.mcLevel.GetX() != fFirstX);

		TestIOXGameStart(&cGame);
		AssertInt(IOXSONG_InGame, cGame.GetSounds()->GetSong());
		iStart = cGame.miSteps;
		bBoss = false;
		for (i = 0; i < 40000; i++)
		{
			TestIOXGamePilot(&cGame);
			cGame.Step();
			if (!bBoss && cGame.mcBoss.mbSpawned)
			{
				//The screen's right edge has just passed 6180 at a unit a fiftieth, and everything has come.
				bBoss = true;
				AssertFloat(IOX_LEVEL_END - IOX_SCREEN_HALF_WIDTH, cGame.mcLevel.GetX(), 0);
				AssertLong((int64)((IOX_LEVEL_END - IOX_SCREEN_HALF_WIDTH - IOX_LEVEL_START) / IOX_STEP_TIME) + 2, cGame.miSteps - iStart);
				uiSpawned = 0;
				for (size j = 0; j < cGame.mcSpawner.NumSpawns(); j++)
				{
					uiSpawned += cGame.mcSpawner.GetSpawn(j)->bSpawned ? 1 : 0;
				}
				AssertSize(101, uiSpawned);
				AssertFalse(cGame.msPlayer.bDead);
				AssertInt(3, cGame.msPlayer.iLives);
			}
			if (cGame.meState == IOXGS_Exit)
			{
				break;
			}
		}
		AssertTrue(bBoss);
		AssertInt(IOXGS_Exit, cGame.meState);
		AssertInt(3, cGame.msPlayer.iLives);
		AssertTrue(cGame.msPlayer.iScore > 2000);
		AssertInt(0, cGame.msPlayer.iScore % 50);
		AssertInt(cGame.msPlayer.iScore, cGame.miHighScore);
		AssertTrue(cGame.mcSounds.GetCount(IOXS_BomberDeath) > 5);
		AssertTrue(cGame.mcSounds.GetCount(IOXS_RocketDeath) > 0);
		AssertTrue(cGame.mcSounds.GetCount(IOXS_TurretFire) > 10);
		AssertTrue(cGame.mcSounds.GetCount(IOXS_DragonHit2) >= (IOX_BOSS_CANNON_POWER + 1) * 2);
		AssertTrue(cGame.mcSounds.GetCount(IOXS_DragonHit1) >= IOX_BOSS_POWER);
		AssertInt(0, cGame.mcSounds.GetCount(IOXS_PlayerDeath));

		for (i = 0; i < 800; i++)
		{
			TestIOXGamePilot(&cGame);
			cGame.Step();
		}
		AssertInt(IOXGS_Demo, cGame.meState);
		AssertTrue(cGame.mbHighScoreChanged);
		AssertTrue(cGame.mcSounds.GetCount(IOXS_PlayerDeath) > 0);
		cGame.Kill();
	}
	ObjectsFlush();
	ObjectsKill();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void TestIOXGame(void)
{
	BeginTests();
	TestIOXGameLevel();
	TestIOXGameSpawner();
	TestIOXGameCollision();
	TestIOXGamePlayer();
	TestIOXGameEnemies();
	TestIOXGameHits();
	TestIOXGameBoss();
	TestIOXGameHighScore();
	TestIOXGameAdvance();
	TestIOXGameRun();
	TestStatistics();
}

