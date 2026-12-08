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
#ifndef __IOX_LEVEL_H__
#define __IOX_LEVEL_H__
#include "BaseLib/ArrayTemplate.h"
#include "BaseLib/Float32Vec2.h"
#include "BaseLib/Float32Vec3.h"


//The 2003 game counted time in fiftieths of a second, and its numbers are in those: speeds are units a fiftieth, waits
//are fiftieths.  The port keeps them, and moves the game on in steps of a 120th of a second, which is IOX_STEP_TIME of
//them.  What the game did once a frame, it did at 60 frames a second in its 2021 build, so a step does half of it
//(IOX_FRAME_SHARE): its chances are halved and its pushes are halved (PortPlan.txt question 1).
#define IOX_TIME_PER_SECOND		50.0f
#define IOX_STEP_SECONDS		(1.0f / 120.0f)
#define IOX_STEP_TIME			(IOX_TIME_PER_SECOND * IOX_STEP_SECONDS)
#define IOX_FRAME_SHARE			0.5f

//Where the 2003 game looked from (CLevel::Start): an eye at (x, 60, 420) looking along -z with y up, at the plane
//everything moves on, z -48 (ZPOSITION).  Its lens was D3DXMatrixPerspectiveFovRH(0.441787, 4/3, 1, 1000), which is
//IOX_FIELD_OF_VIEW across the width (PortPlan.txt step 0).  The level file's own camera says 45 degrees and isn't used.
#define IOX_EYE_Y				60.0f
#define IOX_EYE_Z				420.0f
#define IOX_PLANE_Z				-48.0f
#define IOX_FIELD_OF_VIEW		0.581831f
#define IOX_LEVEL_START			150.0f	//The eye's x when a level starts.
#define IOX_LEVEL_END			6180.0f	//Where the screen's right edge stops for the boss.

//What the game counts as on the screen (FindScreenPosition): 450 units out from the eye, across its two angles, which
//are a little wider than the lens's.  Things are taken away when they've gone a little past it.
#define IOX_SCREEN_HALF_WIDTH	136.5131f	//450 tan(0.589049 / 2).
#define IOX_SCREEN_HALF_HEIGHT	101.0525f	//450 tan(0.441787 / 2).


//The part of the plane the game is on the screen, low x and y to high (D3DVectorRect, whose top left was the low
//corner).
struct SIOXRect
{
	SFloat32Vec2	sLow;
	SFloat32Vec2	sHigh;

	bool	Contains(SFloat32Vec3* psPoint, float32 fEdge);
};


//How far along the level the eye is, and how fast it's going there, in units a fiftieth.
class CIOXLevel
{
protected:
	float32		mfX;
	float32		mfSpeed;

public:
	void		Init(void);
	void		Kill(void);

	void		Start(float32 fSpeed);
	void		SetX(float32 fX);
	float32		GetX(void);
	void		SetSpeed(float32 fSpeed);
	float32		GetSpeed(void);
	void		Scroll(float32 fTime);
	void		GetRect(SIOXRect* psRect);
};


//What level one has in it and where: each thing comes when the screen's right edge has just passed its spawn
//position (InitLevelone).  A thing comes once, until Reset, which is done when the player starts again after dying.
enum EIOXSpawnType
{
	IOXST_PowerUp,
	IOXST_Blade,
	IOXST_Turret,
	IOXST_Bomber,
	IOXST_Slider,
	IOXST_Spinner,
	IOXST_Rocket,
	IOXST_Dragon,
	IOXST_Laser,
};

struct SIOXSpawn
{
	EIOXSpawnType	eType;
	int32			iSpawnX;
	bool			bSpawned;
	SFloat32Vec3	sPosition;
	float32			fAmplitude;  //A blade's amplitude modifier.
	float32			fLeft;  //A slider's rail.
	float32			fRight;
	bool			bBottom;  //Turrets, sliders and spinners.
	bool			bLeft;  //Spinners.
};

typedef CArrayTemplate<SIOXSpawn>	CArrayIOXSpawn;

class CIOXSpawner
{
protected:
	CArrayIOXSpawn	masSpawns;

public:
	void		Init(void);
	void		Kill(void);

	void		Reset(void);
	SIOXSpawn*	NextDue(float32 fRight);
	size		NumSpawns(void);
	SIOXSpawn*	GetSpawn(size uiIndex);

protected:
	void		AddLevelOne(void);
	SIOXSpawn*	Add(EIOXSpawnType eType, int32 iSpawnX, float32 fX, float32 fY);
	void		AddPowerUp(int32 iSpawnX, float32 fX, float32 fY);
	void		AddTurret(int32 iSpawnX, float32 fX, float32 fY, bool bBottom);
	void		AddBlade(int32 iSpawnX, float32 fX, float32 fY, float32 fAmplitude);
	void		AddBomber(int32 iSpawnX, float32 fX, float32 fY);
	void		AddSlider(int32 iSpawnX, float32 fX, float32 fY, float32 fLeft, float32 fRight, bool bBottom);
	void		AddSpinner(int32 iSpawnX, float32 fX, float32 fY, bool bBottom, bool bLeft);
	void		AddRocket(int32 iSpawnX, float32 fX, float32 fY);
	void		AddDragon(int32 iSpawnX, float32 fX, float32 fY);
	void		AddLaser(int32 iSpawnX, float32 fX, float32 fY);
};


#endif // __IOX_LEVEL_H__

