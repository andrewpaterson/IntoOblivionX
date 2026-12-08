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
#ifndef __IOX_SCENE_H__
#define __IOX_SCENE_H__
#include "StandardLib/Array.h"
#include "StandardLib/Object.h"
#include "StandardLib/Pointer.h"
#include "SupportLib/Scene.h"
#include "IOXHud.h"
#include "IOXLevel.h"


#define IOX_LEVEL_FILE			"LevelOne.DRG"
#define IOX_BOSS_FILE			"Boss.DRG"
#define IOX_SPARK_TEXTURE		"particleflare.png"
#define IOX_EXPLOSION_TEXTURE	"explosion.png"
#define IOX_STAR_Z				-400.0f		//The stars' plane, behind the level (whose walls are within 44 of z -48).


class CIOXGame;


//The meshes of what comes and goes, each from its file in Data/Meshes, found there by the 2003 name (PortPlan.txt
//step 0).  The bullets are in EIOXBulletType's order and the power-ups in EIOXPowerUpState's.
enum EIOXMesh
{
	IOXM_Player,
	IOXM_Orb,
	IOXM_PlayerBullet,
	IOXM_GlowBullet,
	IOXM_FlashBullet,
	IOXM_SmallBossBullet,
	IOXM_BigBossBullet,
	IOXM_Blade,
	IOXM_Bomber,
	IOXM_Turret,
	IOXM_SliderRail,
	IOXM_SliderLeft,
	IOXM_SliderRight,
	IOXM_Spinner,
	IOXM_Laser,
	IOXM_Rocket,
	IOXM_DragonHead,
	IOXM_DragonTail,
	IOXM_Cannister,
	IOXM_WeaponPowerUp,
	IOXM_OrbPowerUp,

	IOXM_Count
};


//The boss's parts, in Boss.DRG: its body, the cannons and bombs that hang from it, the body broken, and its eye white.
enum EIOXBossPart
{
	IOXBP_Undamaged,
	IOXBP_TopCannon,
	IOXBP_TopBomb,
	IOXBP_BottomCannon,
	IOXBP_BottomBomb,
	IOXBP_Damaged,
	IOXBP_WhiteEye,

	IOXBP_Count
};


//Instances of one mesh that come and go, as StarControlRedux's CBattleInstances: between Begin and End each Place
//moves the next of those shown to where it's told, or adds one to the scene (CScene::AddInstance) if all are placed;
//End removes those that weren't placed this time (CScene::RemoveInstance), which the scene keeps hidden as spares.
class CIOXInstances : public CObject
{
CONSTRUCTABLE(CIOXInstances);
DESTRUCTABLE(CIOXInstances);
protected:
	Ptr<CScene>			mpScene;
	Ptr<CMeshEditor>	mpEditor;
	CArray<CInstance>	mapShown;
	size				muiPlaced;  //How many have been placed since Begin.

public:
	void				Init(Ptr<CScene> pScene, Ptr<CMeshEditor> pEditor);
	void				Class(void) override;
	void				Free(void) override;

	void				Begin(void);
	void				Place(SFloat4x4* psWorld);
	void				Place(SFloat32Vec3* psPosition);
	void				End(void);

	size				NumShown(void);
	Ptr<CInstance>		GetShown(size uiIndex);
};


//What Into Oblivion looks like: a scene with the level in it, seen from where the eye is, and Update puts what the game
//has where it has it.  The game's numbers are the scene's: the 2003 engine was right-handed too and the converter kept
//every position (PortPlan.txt step 0).
//
//Everything that comes and goes is an instance of its mesh placed with the 2003 object's matrix, as the old engine
//replaced an instance's first matrix with the object's.  The boss is Boss.DRG's seven instances, its cannons and bombs
//hanging from its body's connection, which Update moves (the scene's connections are updated as it's drawn).  The
//sparks and explosions are particles added together over what's behind (the 2003 billboards blended by alpha, which
//the textures' brightness is), and the stars are particles on a plane behind the level.  The HUD, which is drawn over
//the scene, is updated with it.
class CIOXScene : public CObject
{
CONSTRUCTABLE(CIOXScene);
DESTRUCTABLE(CIOXScene);
protected:
	Ptr<CScene>				mpScene;
	float32					mfEyeX;
	CArray<CIOXInstances>	mapMeshes;  //In EIOXMesh's order.
	CArray<CInstance>		mapBoss;  //In EIOXBossPart's order.
	float32					mafBombX[2];  //Where the top and bottom bombs hang from the body, across.
	Ptr<CSceneParticles>	mpSparks;
	Ptr<CSceneParticles>	mpExplosions;
	Ptr<CSceneParticles>	mpStars;
	Ptr<CIOXHud>			mpHud;  //Drawn over the scene.

public:
	void					Init(void);
	void					Class(void) override;
	void					Free(void) override;

	bool					Read(const char* szMeshDirectory, const char* szTextureDirectory);
	void					Update(CIOXGame* pcGame);

	void					SetEyeX(float32 fX);
	float32					GetEyeX(void) const;
	Ptr<CScene>				GetScene(void) const;
	size					NumShown(EIOXMesh eMesh);
	Ptr<CIOXInstances>		GetInstances(EIOXMesh eMesh);
	Ptr<CInstance>			GetBossPart(EIOXBossPart ePart);
	Ptr<CSceneParticles>	GetSparks(void) const;
	Ptr<CSceneParticles>	GetExplosions(void) const;
	Ptr<CSceneParticles>	GetStars(void) const;
	Ptr<CIOXHud>			GetHud(void) const;

protected:
	bool					ReadMeshes(const char* szMeshDirectory);
	bool					ReadBoss(const char* szMeshDirectory);
	bool					ReadParticles(const char* szTextureDirectory);
	void					PlacePlayer(CIOXGame* pcGame);
	void					PlaceBullets(CIOXGame* pcGame);
	void					PlaceEnemies(CIOXGame* pcGame);
	void					PlaceSliders(CIOXGame* pcGame);
	void					PlaceDragons(CIOXGame* pcGame);
	void					PlaceBoss(CIOXGame* pcGame);
	void					PlaceEffects(CIOXGame* pcGame);
	void					PlaceStars(CIOXGame* pcGame);
};


#endif // __IOX_SCENE_H__

