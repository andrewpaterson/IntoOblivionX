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
#include "IOXLevel.h"


//////////////////////////////////////////////////////////////////////////
//
// D3DVectorRectContainPoint: within fEdge of the rectangle, in x and y.
//
//////////////////////////////////////////////////////////////////////////
bool SIOXRect::Contains(SFloat32Vec3* psPoint, float32 fEdge)
{
	if ((psPoint->x > sHigh.x + fEdge) || (psPoint->x < sLow.x - fEdge))
	{
		return false;
	}
	if ((psPoint->y > sHigh.y + fEdge) || (psPoint->y < sLow.y - fEdge))
	{
		return false;
	}
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevel::Init(void)
{
	mfX = IOX_LEVEL_START;
	mfSpeed = 0.0f;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevel::Kill(void)
{
}


//////////////////////////////////////////////////////////////////////////
//
// The eye back where the level starts, going at fSpeed.
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevel::Start(float32 fSpeed)
{
	mfX = IOX_LEVEL_START;
	mfSpeed = fSpeed;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevel::SetX(float32 fX)
{
	mfX = fX;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
float32 CIOXLevel::GetX(void)
{
	return mfX;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevel::SetSpeed(float32 fSpeed)
{
	mfSpeed = fSpeed;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
float32 CIOXLevel::GetSpeed(void)
{
	return mfSpeed;
}


//////////////////////////////////////////////////////////////////////////
//
// The eye on by its speed for fTime fiftieths.
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevel::Scroll(float32 fTime)
{
	mfX += mfSpeed * fTime;
}


//////////////////////////////////////////////////////////////////////////
//
// FindScreenPosition.
//
//////////////////////////////////////////////////////////////////////////
void CIOXLevel::GetRect(SIOXRect* psRect)
{
	psRect->sLow.x = mfX - IOX_SCREEN_HALF_WIDTH;
	psRect->sLow.y = IOX_EYE_Y - IOX_SCREEN_HALF_HEIGHT;
	psRect->sHigh.x = mfX + IOX_SCREEN_HALF_WIDTH;
	psRect->sHigh.y = IOX_EYE_Y + IOX_SCREEN_HALF_HEIGHT;
}


//////////////////////////////////////////////////////////////////////////
//
// Level one's things, none of them come yet.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::Init(void)
{
	masSpawns.Init();
	AddLevelOne();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::Kill(void)
{
	masSpawns.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// Everything can come again.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::Reset(void)
{
	size	i;

	for (i = 0; i < masSpawns.NumElements(); i++)
	{
		masSpawns.Get(i)->bSpawned = false;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The next thing that hasn't come whose spawn position is less than ten
// units left of fRight (the screen's right edge, as a whole number),
// marked as come; NULL when there's no more.
//
//////////////////////////////////////////////////////////////////////////
SIOXSpawn* CIOXSpawner::NextDue(float32 fRight)
{
	size		i;
	int32		iRight;
	SIOXSpawn*	psSpawn;

	iRight = (int32)fRight;
	for (i = 0; i < masSpawns.NumElements(); i++)
	{
		psSpawn = masSpawns.Get(i);
		if (!psSpawn->bSpawned)
		{
			if ((psSpawn->iSpawnX < iRight) && (psSpawn->iSpawnX > iRight - 10))
			{
				psSpawn->bSpawned = true;
				return psSpawn;
			}
		}
	}
	return NULL;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
size CIOXSpawner::NumSpawns(void)
{
	return masSpawns.NumElements();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXSpawn* CIOXSpawner::GetSpawn(size uiIndex)
{
	return masSpawns.Get(uiIndex);
}


//////////////////////////////////////////////////////////////////////////
//
// CObjectSpawner::InitLevelone, as it was: some things come before
// they're on the screen and some after.
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddLevelOne(void)
{
	AddTurret(310, 318.0f, 32.8f, true);
	AddTurret(362, 370.0f, 32.8f, true);
	AddBlade(370, 378.0f, 80.0f, 1.4f);
	AddBlade(370, 378.0f, 80.0f, -1.4f);
	AddBlade(400, 398.0f, 80.0f, 1.1f);
	AddBlade(400, 398.0f, 80.0f, -1.1f);
	AddBlade(430, 418.0f, 80.0f, 1.4f);
	AddBlade(430, 418.0f, 80.0f, -1.4f);
	AddBlade(460, 438.0f, 80.0f, 1.1f);
	AddBlade(460, 438.0f, 80.0f, -1.1f);
	AddTurret(480, 488.0f, 126.7f, false);
	AddPowerUp(520, 528.0f, 25.0f);
	AddBomber(640, 648.0f, 80.0f);
	AddBomber(650, 658.0f, 80.0f);
	AddBomber(660, 668.0f, 80.0f);
	AddBomber(670, 678.0f, 80.0f);
	AddTurret(882, 890.0f, 126.7f, false);
	AddPowerUp(1000, 1008.0f, 142.0f);
	AddTurret(1070, 1078.0f, 126.7f, false);
	AddTurret(1123, 1131.0f, 126.7f, false);
	AddSlider(1080, 1088.0f, 42.5f, 981.0f, 1189.0f, true);
	AddBomber(1400, 1408.0f, 110.0f);
	AddBomber(1410, 1418.0f, 110.0f);
	AddBomber(1420, 1428.0f, 110.0f);
	AddBomber(1430, 1438.0f, 110.0f);
	AddBomber(1450, 1458.0f, 60.0f);
	AddBomber(1460, 1468.0f, 60.0f);
	AddBomber(1470, 1478.0f, 60.0f);
	AddBomber(1480, 1488.0f, 60.0f);
	AddSpinner(1560, 1568.0f, 10.0f, true, false);
	AddSpinner(1590, 1314.0f, 150.0f, false, true);
	AddRocket(1626, 1634.0f, 26.0f);
	AddSlider(1786, 1794.0f, 42.5f, 1740.0f, 2275.0f, true);
	AddBomber(1824, 1832.0f, 78.0f);
	AddBomber(1834, 1842.0f, 78.0f);
	AddBomber(1844, 1852.0f, 78.0f);
	AddBomber(1854, 1862.0f, 78.0f);
	AddSlider(1888, 1896.0f, 117.0f, 1862.0f, 2072.0f, false);
	AddSlider(2102, 2200.0f, 42.5f, 1740.0f, 2275.0f, true);
	AddSpinner(2220, 2228.0f, 10.0f, true, false);
	AddSpinner(2250, 2258.0f, 150.0f, false, false);
	AddPowerUp(2334, 2342.0f, 142.0f);
	AddRocket(2442, 2450.0f, 33.0f);
	AddLaser(2508, 2516.0f, 80.0f);
	AddDragon(2575, 2583.0f, 80.0f);
	AddTurret(2716, 2722.0f, 32.8f, true);
	AddTurret(2836, 2844.0f, 132.0f, false);
	AddBomber(3036, 3044.0f, 50.0f);
	AddBomber(3046, 3054.0f, 50.0f);
	AddBomber(3056, 3064.0f, 50.0f);
	AddBomber(3066, 3074.0f, 50.0f);
	AddSlider(3080, 3088.0f, 42.5f, 3058.0f, 3309.0f, true);
	AddPowerUp(3117, 3125.0f, 142.0f);
	AddTurret(3195, 3203.0f, 126.7f, false);
	AddTurret(3236, 3244.0f, 126.7f, false);
	AddSlider(3287, 3295.0f, 42.5f, 3058.0f, 3309.0f, true);
	AddLaser(3428, 3436.8f, 80.0f);
	AddSpinner(3580, 3588.0f, 150.0f, false, false);
	AddSpinner(3610, 3334.0f, 10.0f, true, true);
	AddSpinner(3680, 3404.0f, 150.0f, false, true);
	AddSpinner(3710, 3718.0f, 10.0f, true, false);
	AddPowerUp(3792, 3800.0f, 20.0f);
	AddTurret(3834, 3842.0f, 126.7f, false);
	AddDragon(3894, 3902.0f, 80.0f);
	AddTurret(4121, 4129.0f, 139.5f, false);
	AddRocket(4192, 4200.0f, 17.0f);
	AddTurret(4229, 4237.0f, 31.0f, true);
	AddRocket(4422, 4430.0f, 17.0f);
	AddLaser(4468, 4476.0f, 80.0f);
	AddBomber(4530, 4528.0f, 110.0f);
	AddBomber(4540, 4538.0f, 110.0f);
	AddBomber(4550, 4548.0f, 110.0f);
	AddBomber(4560, 4558.0f, 110.0f);
	AddBomber(4580, 4588.0f, 110.0f);
	AddBomber(4590, 4598.0f, 110.0f);
	AddBomber(4600, 4608.0f, 110.0f);
	AddBomber(4610, 4618.0f, 110.0f);
	AddRocket(4686, 4694.0f, 50.0f);
	AddRocket(4718, 4726.0f, 26.0f);
	AddTurret(4753, 4761.0f, 130.5f, false);
	AddPowerUp(4840, 4840.0f, 142.0f);
	AddTurret(4909, 4917.0f, 126.7f, false);
	AddTurret(4962, 4970.0f, 126.7f, false);
	AddSlider(4995, 5003.0f, 42.5f, 4728.0f, 5048.0f, true);
	AddRocket(5076, 5084.0f, 33.0f);
	AddSpinner(5220, 5228.0f, 10.0f, true, false);
	AddSpinner(5250, 5258.0f, 150.0f, false, false);
	AddRocket(5394, 5402.0f, 17.0f);
	AddTurret(5437, 5445.0f, 125.6f, false);
	AddTurret(5517, 5525.0f, 25.0f, true);
	AddBomber(5660, 5668.0f, 50.0f);
	AddBomber(5670, 5678.0f, 50.0f);
	AddBomber(5680, 5688.0f, 50.0f);
	AddBomber(5690, 5698.0f, 50.0f);
	AddTurret(5794, 5802.0f, 132.0f, false);
	AddLaser(5829, 5837.0f, 80.0f);
	AddPowerUp(5994, 6002.0f, 18.0f);
	AddTurret(6038, 6046.0f, 24.0f, true);
	AddTurret(6075, 6083.0f, 24.0f, true);
	AddTurret(3920, 3928.0f, 17.0f, true);
	AddTurret(4070, 4078.0f, 63.0f, true);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXSpawn* CIOXSpawner::Add(EIOXSpawnType eType, int32 iSpawnX, float32 fX, float32 fY)
{
	SIOXSpawn*	psSpawn;

	psSpawn = masSpawns.Add();
	psSpawn->eType = eType;
	psSpawn->iSpawnX = iSpawnX;
	psSpawn->bSpawned = false;
	psSpawn->sPosition = SFloat32Vec3(fX, fY, IOX_PLANE_Z);
	psSpawn->fAmplitude = 1.0f;
	psSpawn->fLeft = 0.0f;
	psSpawn->fRight = 0.0f;
	psSpawn->bBottom = false;
	psSpawn->bLeft = false;
	return psSpawn;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddPowerUp(int32 iSpawnX, float32 fX, float32 fY)
{
	Add(IOXST_PowerUp, iSpawnX, fX, fY);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddTurret(int32 iSpawnX, float32 fX, float32 fY, bool bBottom)
{
	Add(IOXST_Turret, iSpawnX, fX, fY)->bBottom = bBottom;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddBlade(int32 iSpawnX, float32 fX, float32 fY, float32 fAmplitude)
{
	Add(IOXST_Blade, iSpawnX, fX, fY)->fAmplitude = fAmplitude;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddBomber(int32 iSpawnX, float32 fX, float32 fY)
{
	Add(IOXST_Bomber, iSpawnX, fX, fY);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddSlider(int32 iSpawnX, float32 fX, float32 fY, float32 fLeft, float32 fRight, bool bBottom)
{
	SIOXSpawn*	psSpawn;

	psSpawn = Add(IOXST_Slider, iSpawnX, fX, fY);
	psSpawn->fLeft = fLeft;
	psSpawn->fRight = fRight;
	psSpawn->bBottom = bBottom;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddSpinner(int32 iSpawnX, float32 fX, float32 fY, bool bBottom, bool bLeft)
{
	SIOXSpawn*	psSpawn;

	psSpawn = Add(IOXST_Spinner, iSpawnX, fX, fY);
	psSpawn->bBottom = bBottom;
	psSpawn->bLeft = bLeft;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddRocket(int32 iSpawnX, float32 fX, float32 fY)
{
	Add(IOXST_Rocket, iSpawnX, fX, fY);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddDragon(int32 iSpawnX, float32 fX, float32 fY)
{
	Add(IOXST_Dragon, iSpawnX, fX, fY);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXSpawner::AddLaser(int32 iSpawnX, float32 fX, float32 fY)
{
	Add(IOXST_Laser, iSpawnX, fX, fY);
}

