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
#include "BaseLib/Chars.h"
#include "BaseLib/FileUtil.h"
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "SupportLib/ImageAccessorCreator.h"
#include "SupportLib/ImageReader.h"
#include "IOXGame.h"
#include "IOXScene.h"


//Where each EIOXMesh is: its file, one after another by file, and its mesh's name there.
struct SIOXMeshName
{
	const char*	szFile;
	const char*	szMesh;
};


static const SIOXMeshName	gasIOXMeshNames[IOXM_Count] =
{
	{ "Player.DRG", "pPlayerCraft02" },
	{ "Player.DRG", "orb01" },
	{ "Bullets.DRG", "PlayerBullet" },
	{ "Bullets.DRG", "GlowerBullet (Orange&Brown)" },
	{ "Bullets.DRG", "FlasherBullet (Pink&Brown)" },
	{ "Bullets.DRG", "bossBullet1" },
	{ "Bullets.DRG", "Cylinder02" },
	{ "Blade.DRG", "eBlade01" },
	{ "Bomber.DRG", "eBomber01" },
	{ "Turret.DRG", "polySurface1_0Geo*02" },
	{ "Slider.DRG", "pCube1_0Geo*01" },
	{ "Slider.DRG", "eRailSliderTopRight01" },  //The 2003 code's left door is the mesh named right, and its right the left.
	{ "Slider.DRG", "eRailSliderTopLeft01" },
	{ "Spinner.DRG", "eSpinner01" },
	{ "Laser.DRG", "Cylinder01" },
	{ "Rocket.DRG", "eRocket01" },
	{ "Dragon.DRG", "eDragonHead01" },
	{ "Dragon.DRG", "eDragonTail01" },
	{ "PowerUps.DRG", "powerupCannister01" },
	{ "PowerUps.DRG", "weaponPowerup01" },
	{ "PowerUps.DRG", "orbPowerup01" },
};


static const char*	gaszIOXBossParts[IOXBP_Count] =
{
	"eBossDamage01",
	"eBossTurret02",
	"eBossRocket02",
	"eBossTurret03",
	"eBossRocket01",
	"eBossDamage02",
	"Sphere01",
};


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXInstances::Init(Ptr<CScene> pScene, Ptr<CMeshEditor> pEditor)
{
	PreInit();

	mpScene = pScene;
	mpEditor = pEditor;
	mapShown.Init();
	muiPlaced = 0;

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXInstances::Class(void)
{
	M_Pointer(mpScene);
	M_Pointer(mpEditor);
	M_Embedded(mapShown);
	U_Size(muiPlaced);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXInstances::Free(void)
{
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXInstances::Begin(void)
{
	muiPlaced = 0;
}


//////////////////////////////////////////////////////////////////////////
//
// The next instance, in the scene at psWorld.
//
//////////////////////////////////////////////////////////////////////////
void CIOXInstances::Place(SFloat4x4* psWorld)
{
	Ptr<CConnection>	pConnection;

	if (muiPlaced < mapShown.NumElements())
	{
		pConnection = mapShown.Get(muiPlaced)->mapConnections.Get(0);
		pConnection->msLocalMatrix = *psWorld;
		pConnection->msWorldMatrix = *psWorld;
	}
	else
	{
		mapShown.Add(mpScene->AddInstance(mpEditor, psWorld));
	}
	muiPlaced++;
}


//////////////////////////////////////////////////////////////////////////
//
// The next instance, at psPosition unturned, as the 2003 bullets, orbs
// and dragons' pieces were.
//
//////////////////////////////////////////////////////////////////////////
void CIOXInstances::Place(SFloat32Vec3* psPosition)
{
	SFloat4x4	sWorld;

	sWorld.Identity();
	sWorld.pos.Init(psPosition->x, psPosition->y, psPosition->z, 1.0f);
	Place(&sWorld);
}


//////////////////////////////////////////////////////////////////////////
//
// Those not placed since Begin leave the scene, kept by it as spares.
//
//////////////////////////////////////////////////////////////////////////
void CIOXInstances::End(void)
{
	size	uiLast;

	while (mapShown.NumElements() > muiPlaced)
	{
		uiLast = mapShown.NumElements() - 1;
		mpScene->RemoveInstance(mapShown.Get(uiLast));
		mapShown.RemoveAt(uiLast);
	}
}


size CIOXInstances::NumShown(void) { return mapShown.NumElements(); }
Ptr<CInstance> CIOXInstances::GetShown(size uiIndex) { return mapShown.Get(uiIndex); }


//////////////////////////////////////////////////////////////////////////
//
// The mesh editor called szName in pScene's instances, NULL if none is.
//
//////////////////////////////////////////////////////////////////////////
static Ptr<CMeshEditor> IOXSceneFindEditor(Ptr<CScene> pScene, const char* szName)
{
	Ptr<CInstance>		pInstance;
	Ptr<CMeshEditor>	pEditor;
	size				i;
	size				j;

	for (i = 0; i < pScene->mapInstances.NumElements(); i++)
	{
		pInstance = pScene->mapInstances.Get(i);
		for (j = 0; j < pInstance->mapMeshes.NumElements(); j++)
		{
			pEditor = pInstance->mapMeshes.Get(j)->mpEditor;
			if (pEditor.IsNotNull() && pEditor->mszName.Equals(szName))
			{
				return pEditor;
			}
		}
	}
	return NULL;
}


//////////////////////////////////////////////////////////////////////////
//
// The scene file szFile in szDirectory, NULL if it can't be read.
//
//////////////////////////////////////////////////////////////////////////
static Ptr<CScene> IOXSceneReadFile(const char* szDirectory, const char* szFile)
{
	CFileUtil	cFileUtil;
	CChars		szFilename;
	Ptr<CScene>	pScene;
	bool		bResult;

	szFilename.Init(szDirectory);
	cFileUtil.AppendToPath(&szFilename, szFile);
	pScene = OTMalloc<CScene>();
	bResult = pScene->ReadFile(szFilename.Text());
	szFilename.Kill();
	if (!bResult)
	{
		return NULL;
	}
	return pScene;
}


//////////////////////////////////////////////////////////////////////////
//
// A material for particles that are added over what's behind them, from
// the picture szFile in szDirectory: its colours times its alpha, so
// that added they look as the 2003 billboards did blended by it.  NULL
// if the picture can't be read.
//
//////////////////////////////////////////////////////////////////////////
static Ptr<CMaterial> IOXSceneGlowMaterial(const char* szDirectory, const char* szFile)
{
	CFileUtil		cFileUtil;
	CChars			szFilename;
	Ptr<CImage>		pSource;
	Ptr<CImage>		pImage;
	Ptr<CMaterial>	pMaterial;
	CImageAccessor*	pcAccessor;
	uint8*			puiSource;
	uint8*			puiTexel;
	uint32			x;
	uint32			y;
	uint32			uiWidth;
	uint32			uiHeight;

	szFilename.Init(szDirectory);
	cFileUtil.AppendToPath(&szFilename, szFile);
	pSource = ReadImage(LT_Transient, szFilename.Text());
	szFilename.Kill();
	if (pSource.IsNull())
	{
		return NULL;
	}

	uiWidth = pSource->GetWidth();
	uiHeight = pSource->GetHeight();
	pImage = OTMalloc<CImage>(uiWidth, uiHeight, PT_uint8, IMAGE_DIFFUSE_RED, IMAGE_DIFFUSE_GREEN, IMAGE_DIFFUSE_BLUE, IMAGE_OPACITY, CHANNEL_STOP);
	pcAccessor = CImageAccessorCreator::Create(&pSource, PT_uint8, IMAGE_DIFFUSE_RED, IMAGE_DIFFUSE_GREEN, IMAGE_DIFFUSE_BLUE, IMAGE_OPACITY, CHANNEL_STOP);
	puiTexel = (uint8*)pImage->GetData();
	for (y = 0; y < uiHeight; y++)
	{
		for (x = 0; x < uiWidth; x++)
		{
			puiSource = (uint8*)pcAccessor->Get((int32)x, (int32)y);
			puiTexel[0] = (uint8)(((uint32)puiSource[0] * puiSource[3] + 127) / 255);
			puiTexel[1] = (uint8)(((uint32)puiSource[1] * puiSource[3] + 127) / 255);
			puiTexel[2] = (uint8)(((uint32)puiSource[2] * puiSource[3] + 127) / 255);
			puiTexel[3] = 255;
			puiTexel += 4;
		}
	}
	pcAccessor->Kill();

	pMaterial = OTMalloc<CMaterial>();
	pMaterial->mszName.Append(szFile);
	pMaterial->msProperties.mcDiffuseColour.Init(1.0f, 1.0f, 1.0f, 1.0f);
	pMaterial->msProperties.meOpacity = MO_Additive;
	pMaterial->GetImage(MI_Diffuse)->mpImage = pImage;
	return pMaterial;
}


//////////////////////////////////////////////////////////////////////////
//
// A 2003 colour, 0xAARRGGBB, as a particle's colour and its alpha as the
// particle's intensity: added, it's the colour blended by its alpha.
//
//////////////////////////////////////////////////////////////////////////
static void IOXSceneSetColour(Ptr<CSceneParticles> pParticles, size uiParticle, uint32 uiColour)
{
	float32*	pfColour;

	pfColour = pParticles->mafColours.Get(uiParticle * 3);
	pfColour[0] = (float32)((uiColour >> 16) & 0xFF) / 255.0f;
	pfColour[1] = (float32)((uiColour >> 8) & 0xFF) / 255.0f;
	pfColour[2] = (float32)(uiColour & 0xFF) / 255.0f;
	*pParticles->mafIntensities.Get(uiParticle) = (float32)((uiColour >> 24) & 0xFF) / 255.0f;
}


//////////////////////////////////////////////////////////////////////////
//
// pParticles made to hold uiNum, every array but mafCells unless bCells.
//
//////////////////////////////////////////////////////////////////////////
static void IOXSceneResizeParticles(Ptr<CSceneParticles> pParticles, size uiNum, bool bCells)
{
	pParticles->mafPositions.Resize(uiNum * 3);
	pParticles->mafColours.Resize(uiNum * 3);
	pParticles->mafRadii.Resize(uiNum);
	pParticles->mafIntensities.Resize(uiNum);
	if (bCells)
	{
		pParticles->mafCells.Resize(uiNum * 4);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// An empty scene, the eye where a level starts.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::Init(void)
{
	PreInit();

	mpScene = OTMalloc<CScene>();
	mfEyeX = IOX_LEVEL_START;
	mapMeshes.Init();
	mapBoss.Init();
	mafBombX[0] = 0.0f;
	mafBombX[1] = 0.0f;
	mpSparks = NULL;
	mpExplosions = NULL;
	mpStars = NULL;
	mpHud = OTMalloc<CIOXHud>();

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::Class(void)
{
	M_Pointer(mpScene);
	U_Float32(mfEyeX);
	M_Embedded(mapMeshes);
	M_Embedded(mapBoss);
	U_Float32Array(mafBombX, 2);
	M_Pointer(mpSparks);
	M_Pointer(mpExplosions);
	M_Pointer(mpStars);
	M_Pointer(mpHud);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::Free(void)
{
}


//////////////////////////////////////////////////////////////////////////
//
// The level and everything that comes and goes, from szMeshDirectory
// (Data/Meshes), and the particles' pictures from szTextureDirectory
// (Data/Textures).  False if any can't be read, and the scene is left
// empty.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXScene::Read(const char* szMeshDirectory, const char* szTextureDirectory)
{
	mapMeshes.RemoveAll();
	mapBoss.RemoveAll();
	mpSparks = NULL;
	mpExplosions = NULL;
	mpStars = NULL;

	mpScene = IOXSceneReadFile(szMeshDirectory, IOX_LEVEL_FILE);
	if (mpScene.IsNotNull())
	{
		if (ReadMeshes(szMeshDirectory) && ReadBoss(szMeshDirectory) && ReadParticles(szTextureDirectory) && mpHud->Read(szTextureDirectory))
		{
			return true;
		}
	}

	mpScene = OTMalloc<CScene>();
	mapMeshes.RemoveAll();
	mapBoss.RemoveAll();
	mpSparks = NULL;
	mpExplosions = NULL;
	mpStars = NULL;
	return false;
}


//////////////////////////////////////////////////////////////////////////
//
// Each mesh's editor, each file read once.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXScene::ReadMeshes(const char* szMeshDirectory)
{
	Ptr<CScene>			pFile;
	Ptr<CMeshEditor>	pEditor;
	const char*			szLastFile;
	size				i;

	szLastFile = NULL;
	for (i = 0; i < IOXM_Count; i++)
	{
		if ((szLastFile == NULL) || (StringCompare(szLastFile, gasIOXMeshNames[i].szFile) != 0))
		{
			szLastFile = gasIOXMeshNames[i].szFile;
			pFile = IOXSceneReadFile(szMeshDirectory, szLastFile);
			if (pFile.IsNull())
			{
				return false;
			}
		}
		pEditor = IOXSceneFindEditor(pFile, gasIOXMeshNames[i].szMesh);
		if (pEditor.IsNull())
		{
			return false;
		}
		mapMeshes.Add(OTMalloc<CIOXInstances>(mpScene, pEditor));
	}
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
// The boss's seven instances, moved into the scene and hidden until it
// comes.  Its cannons and bombs keep their connections, which hang from
// its body's.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXScene::ReadBoss(const char* szMeshDirectory)
{
	Ptr<CScene>		pFile;
	Ptr<CInstance>	pInstance;
	Ptr<CInstance>	pFound;
	size			i;
	size			j;

	pFile = IOXSceneReadFile(szMeshDirectory, IOX_BOSS_FILE);
	if (pFile.IsNull())
	{
		return false;
	}

	for (i = 0; i < IOXBP_Count; i++)
	{
		pFound = NULL;
		for (j = 0; j < pFile->mapInstances.NumElements(); j++)
		{
			pInstance = pFile->mapInstances.Get(j);
			if ((pInstance->mapMeshes.NumElements() == 1) && (pInstance->mapConnections.NumElements() == 1) && pInstance->mapMeshes.Get(0)->mpEditor->mszName.Equals(gaszIOXBossParts[i]))
			{
				pFound = pInstance;
				break;
			}
		}
		if (pFound.IsNull())
		{
			return false;
		}
		mapBoss.Add(pFound);
	}

	pFile->mapInstances.RemoveAll();
	for (i = 0; i < IOXBP_Count; i++)
	{
		pInstance = mapBoss.Get(i);
		pInstance->Hide();
		mpScene->mapInstances.Add(pInstance);
	}
	mafBombX[0] = mapBoss.Get(IOXBP_TopBomb)->mapConnections.Get(0)->msLocalMatrix.pos.x;
	mafBombX[1] = mapBoss.Get(IOXBP_BottomBomb)->mapConnections.Get(0)->msLocalMatrix.pos.x;
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
// The sparks' and explosions' particles, with their pictures, and the
// stars', plain discs.  None until Update.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXScene::ReadParticles(const char* szTextureDirectory)
{
	Ptr<CMaterial>	pSpark;
	Ptr<CMaterial>	pExplosion;

	pSpark = IOXSceneGlowMaterial(szTextureDirectory, IOX_SPARK_TEXTURE);
	pExplosion = IOXSceneGlowMaterial(szTextureDirectory, IOX_EXPLOSION_TEXTURE);
	if (pSpark.IsNull() || pExplosion.IsNull())
	{
		return false;
	}

	mpStars = OTMalloc<CSceneParticles>();
	mpStars->mszName.Append("Stars");
	mpScene->mapParticles.Add(mpStars);

	mpSparks = OTMalloc<CSceneParticles>();
	mpSparks->mszName.Append("Sparks");
	mpSparks->mpMaterial = pSpark;
	mpScene->mapParticles.Add(mpSparks);

	mpExplosions = OTMalloc<CSceneParticles>();
	mpExplosions->mszName.Append("Explosions");
	mpExplosions->mpMaterial = pExplosion;
	mpScene->mapParticles.Add(mpExplosions);
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
// Everything put where pcGame has it now, and the eye where its level
// is.  The scene must have been read.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::Update(CIOXGame* pcGame)
{
	mfEyeX = pcGame->mcLevel.GetX();
	PlacePlayer(pcGame);
	PlaceBullets(pcGame);
	PlaceEnemies(pcGame);
	PlaceSliders(pcGame);
	PlaceDragons(pcGame);
	PlaceBoss(pcGame);
	PlaceEffects(pcGame);
	PlaceStars(pcGame);
	mpHud->Update(pcGame);
}


//////////////////////////////////////////////////////////////////////////
//
// The ship while it's alive, and as many orbs as its power gives.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlacePlayer(CIOXGame* pcGame)
{
	SIOXPlayer*			psPlayer;
	Ptr<CIOXInstances>	pPlayer;
	Ptr<CIOXInstances>	pOrbs;
	int32				i;

	psPlayer = &pcGame->msPlayer;
	pPlayer = mapMeshes.Get(IOXM_Player);
	pOrbs = mapMeshes.Get(IOXM_Orb);
	pPlayer->Begin();
	pOrbs->Begin();
	if (!psPlayer->bDead)
	{
		pPlayer->Place(&psPlayer->sMatrix);
		for (i = 0; (i < psPlayer->iOrbs) && (i < 2); i++)
		{
			pOrbs->Place(&psPlayer->asOrbs[i]);
		}
	}
	pPlayer->End();
	pOrbs->End();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlaceBullets(CIOXGame* pcGame)
{
	SIOXBullet*	psBullet;
	size		i;
	size		uiMesh;

	for (uiMesh = IOXM_PlayerBullet; uiMesh <= IOXM_BigBossBullet; uiMesh++)
	{
		mapMeshes.Get(uiMesh)->Begin();
	}
	for (i = 0; i < pcGame->mcBullets.NumBullets(); i++)
	{
		psBullet = pcGame->mcBullets.GetBullet(i);
		mapMeshes.Get(IOXM_PlayerBullet + (size)psBullet->eType)->Place(&psBullet->sPosition);
	}
	for (uiMesh = IOXM_PlayerBullet; uiMesh <= IOXM_BigBossBullet; uiMesh++)
	{
		mapMeshes.Get(uiMesh)->End();
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The enemies that are one mesh each.  A laser is seen only while it's
// on, and a power-up is the mesh of what it is now.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlaceEnemies(CIOXGame* pcGame)
{
	static const EIOXMesh	aeMeshes[] = { IOXM_Blade, IOXM_Bomber, IOXM_Turret, IOXM_Spinner, IOXM_Laser, IOXM_Rocket, IOXM_Cannister, IOXM_WeaponPowerUp, IOXM_OrbPowerUp };
	SIOXSiner*				psSiner;
	SIOXPowerUp*			psPowerUp;
	SIOXLaser*				psLaser;
	size					i;

	for (i = 0; i < sizeof(aeMeshes) / sizeof(EIOXMesh); i++)
	{
		mapMeshes.Get(aeMeshes[i])->Begin();
	}

	for (i = 0; i < pcGame->mcBlades.NumEnemies(); i++)
	{
		psSiner = pcGame->mcBlades.Get(i);
		mapMeshes.Get((psSiner->eType == IOXET_Bomber) ? IOXM_Bomber : IOXM_Blade)->Place(&psSiner->sMatrix);
	}
	for (i = 0; i < pcGame->mcTurrets.NumEnemies(); i++)
	{
		mapMeshes.Get(IOXM_Turret)->Place(&pcGame->mcTurrets.Get(i)->sMatrix);
	}
	for (i = 0; i < pcGame->mcSpinners.NumEnemies(); i++)
	{
		mapMeshes.Get(IOXM_Spinner)->Place(&pcGame->mcSpinners.Get(i)->sMatrix);
	}
	for (i = 0; i < pcGame->mcLasers.NumEnemies(); i++)
	{
		psLaser = pcGame->mcLasers.Get(i);
		if (psLaser->bOn)
		{
			mapMeshes.Get(IOXM_Laser)->Place(&psLaser->sMatrix);
		}
	}
	for (i = 0; i < pcGame->mcRockets.NumEnemies(); i++)
	{
		mapMeshes.Get(IOXM_Rocket)->Place(&pcGame->mcRockets.Get(i)->sMatrix);
	}
	for (i = 0; i < pcGame->mcPowerUps.NumEnemies(); i++)
	{
		psPowerUp = pcGame->mcPowerUps.Get(i);
		mapMeshes.Get(IOXM_Cannister + (size)psPowerUp->eState)->Place(&psPowerUp->sMatrix);
	}

	for (i = 0; i < sizeof(aeMeshes) / sizeof(EIOXMesh); i++)
	{
		mapMeshes.Get(aeMeshes[i])->End();
	}
}


//////////////////////////////////////////////////////////////////////////
//
// A slider is its rail and its two doors, each with its own matrix.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlaceSliders(CIOXGame* pcGame)
{
	Ptr<CIOXInstances>	pRails;
	Ptr<CIOXInstances>	pLefts;
	Ptr<CIOXInstances>	pRights;
	SIOXSlider*			psSlider;
	size				i;

	pRails = mapMeshes.Get(IOXM_SliderRail);
	pLefts = mapMeshes.Get(IOXM_SliderLeft);
	pRights = mapMeshes.Get(IOXM_SliderRight);
	pRails->Begin();
	pLefts->Begin();
	pRights->Begin();
	for (i = 0; i < pcGame->mcSliders.NumEnemies(); i++)
	{
		psSlider = pcGame->mcSliders.Get(i);
		pRails->Place(&psSlider->sMatrix);
		pLefts->Place(&psSlider->sLeft);
		pRights->Place(&psSlider->sRight);
	}
	pRails->End();
	pLefts->End();
	pRights->End();
}


//////////////////////////////////////////////////////////////////////////
//
// A dragon's head and its 13 tail pieces, each where its segment is.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlaceDragons(CIOXGame* pcGame)
{
	Ptr<CIOXInstances>	pHeads;
	Ptr<CIOXInstances>	pTails;
	SIOXDragon*			psDragon;
	size				i;
	int32				j;

	pHeads = mapMeshes.Get(IOXM_DragonHead);
	pTails = mapMeshes.Get(IOXM_DragonTail);
	pHeads->Begin();
	pTails->Begin();
	for (i = 0; i < pcGame->mcDragons.NumEnemies(); i++)
	{
		psDragon = pcGame->mcDragons.Get(i);
		pHeads->Place(&psDragon->asSegments[0]);
		for (j = 1; j < IOX_DRAGON_SEGMENTS; j++)
		{
			pTails->Place(&psDragon->asSegments[j]);
		}
	}
	pHeads->End();
	pTails->End();
}


//////////////////////////////////////////////////////////////////////////
//
// The boss's body where it is (BossOne moved the body's link), its
// cannons and bombs hanging from it, the bombs as far left as they've
// fallen, and the broken body and white eye where the body is (BossOne
// copied the body's matrix to them).  Each part shown as the boss says.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlaceBoss(CIOXGame* pcGame)
{
	CIOXBoss*	pcBoss;
	bool		abShown[IOXBP_Count];
	size		i;

	pcBoss = &pcGame->mcBoss;
	abShown[IOXBP_Undamaged] = pcBoss->IsUndamagedShown();
	abShown[IOXBP_TopCannon] = pcBoss->IsTopCannonShown();
	abShown[IOXBP_TopBomb] = pcBoss->AreBombsShown();
	abShown[IOXBP_BottomCannon] = pcBoss->IsBottomCannonShown();
	abShown[IOXBP_BottomBomb] = pcBoss->AreBombsShown();
	abShown[IOXBP_Damaged] = pcBoss->IsDamagedShown();
	abShown[IOXBP_WhiteEye] = pcBoss->IsWhiteEyeShown();

	for (i = 0; i < IOXBP_Count; i++)
	{
		if (abShown[i])
		{
			mapBoss.Get(i)->Show();
		}
		else
		{
			mapBoss.Get(i)->Hide();
		}
	}

	if (pcBoss->mbSpawned)
	{
		mapBoss.Get(IOXBP_Undamaged)->mapConnections.Get(0)->msLocalMatrix = pcBoss->msMatrix;
		mapBoss.Get(IOXBP_Damaged)->mapConnections.Get(0)->msLocalMatrix = pcBoss->msMatrix;
		mapBoss.Get(IOXBP_WhiteEye)->mapConnections.Get(0)->msLocalMatrix = pcBoss->msMatrix;
		mapBoss.Get(IOXBP_TopBomb)->mapConnections.Get(0)->msLocalMatrix.pos.x = mafBombX[0] + pcBoss->mfTopBombX;
		mapBoss.Get(IOXBP_BottomBomb)->mapConnections.Get(0)->msLocalMatrix.pos.x = mafBombX[1] + pcBoss->mfBottomBombX;
		mpScene->UpdateConnections();
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The sparks, each the flare, and the explosions, each the frame of the
// strip its age says.  The 2003 billboards showed their pictures upside
// down (the textures were turned over as they were read, and the
// billboards' tops were v 0), so these are too.  A cell keeps half a
// texel in from its edges, as the strip's frames touch.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlaceEffects(CIOXGame* pcGame)
{
	CIOXEffects*	pcEffects;
	SIOXEffect*		psEffect;
	size			i;
	size			uiNum;
	float32*		pfPosition;
	float32*		pfCell;
	float32			fLeft;
	float32			fWidth;
	float32			fTexelU;
	float32			fTexelV;
	Ptr<CImage>		pImage;

	pcEffects = &pcGame->mcEffects;

	uiNum = pcEffects->NumParticles();
	IOXSceneResizeParticles(mpSparks, uiNum, false);
	for (i = 0; i < uiNum; i++)
	{
		psEffect = pcEffects->GetParticle(i);
		pfPosition = mpSparks->mafPositions.Get(i * 3);
		pfPosition[0] = psEffect->sPosition.x;
		pfPosition[1] = psEffect->sPosition.y;
		pfPosition[2] = psEffect->sPosition.z;
		*mpSparks->mafRadii.Get(i) = psEffect->fSize;
		IOXSceneSetColour(mpSparks, i, psEffect->GetColour());
	}

	pImage = mpExplosions->mpMaterial->GetImage(MI_Diffuse)->mpImage;
	fTexelU = 0.5f / (float32)pImage->GetWidth();
	fTexelV = 0.5f / (float32)pImage->GetHeight();
	fWidth = 1.0f / (float32)IOX_EXPLOSION_FRAMES;
	uiNum = pcEffects->NumExplosions();
	IOXSceneResizeParticles(mpExplosions, uiNum, true);
	for (i = 0; i < uiNum; i++)
	{
		psEffect = pcEffects->GetExplosion(i);
		pfPosition = mpExplosions->mafPositions.Get(i * 3);
		pfPosition[0] = psEffect->sPosition.x;
		pfPosition[1] = psEffect->sPosition.y;
		pfPosition[2] = psEffect->sPosition.z;
		*mpExplosions->mafRadii.Get(i) = psEffect->fSize;
		IOXSceneSetColour(mpExplosions, i, psEffect->GetColour());

		fLeft = fWidth * (float32)psEffect->GetFrame();
		pfCell = mpExplosions->mafCells.Get(i * 4);
		pfCell[0] = fLeft + fTexelU;
		pfCell[1] = 1.0f - fTexelV;
		pfCell[2] = fLeft + fWidth - fTexelU;
		pfCell[3] = fTexelV;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// The stars on their plane behind the level, where the 640 by 480 field
// puts them on the screen: a pixel there is fPixel across on the plane,
// and each star is one, grey as bright as it is.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::PlaceStars(CIOXGame* pcGame)
{
	CIOXStars*	pcStars;
	SIOXStar*	psStar;
	size		i;
	size		uiNum;
	float32		fPixel;
	float32*	pfPosition;
	float32*	pfColour;
	float32		fGrey;

	pcStars = &pcGame->mcStars;
	fPixel = 2.0f * (IOX_EYE_Z - IOX_STAR_Z) * tanf(IOX_FIELD_OF_VIEW * 0.5f) / (float32)IOX_STAR_FIELD_WIDTH;
	uiNum = pcStars->NumStars();
	IOXSceneResizeParticles(mpStars, uiNum, false);
	for (i = 0; i < uiNum; i++)
	{
		psStar = pcStars->GetStar(i);
		pfPosition = mpStars->mafPositions.Get(i * 3);
		pfPosition[0] = mfEyeX + (psStar->fX - (float32)(IOX_STAR_FIELD_WIDTH / 2)) * fPixel;
		pfPosition[1] = IOX_EYE_Y + ((float32)(IOX_STAR_FIELD_HEIGHT / 2) - psStar->fY) * fPixel;
		pfPosition[2] = IOX_STAR_Z;
		*mpStars->mafRadii.Get(i) = fPixel * 0.5f;
		*mpStars->mafIntensities.Get(i) = 1.0f;
		fGrey = (float32)psStar->uiGrey / 255.0f;
		pfColour = mpStars->mafColours.Get(i * 3);
		pfColour[0] = fGrey;
		pfColour[1] = fGrey;
		pfColour[2] = fGrey;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Where along the level the eye is: the middle of what's seen.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::SetEyeX(float32 fX)
{
	mfEyeX = fX;
}


float32 CIOXScene::GetEyeX(void) const { return mfEyeX; }
Ptr<CScene> CIOXScene::GetScene(void) const { return mpScene; }
size CIOXScene::NumShown(EIOXMesh eMesh) { return mapMeshes.Get(eMesh)->NumShown(); }
Ptr<CIOXInstances> CIOXScene::GetInstances(EIOXMesh eMesh) { return mapMeshes.Get(eMesh); }
Ptr<CInstance> CIOXScene::GetBossPart(EIOXBossPart ePart) { return mapBoss.Get(ePart); }
Ptr<CSceneParticles> CIOXScene::GetSparks(void) const { return mpSparks; }
Ptr<CSceneParticles> CIOXScene::GetExplosions(void) const { return mpExplosions; }
Ptr<CSceneParticles> CIOXScene::GetStars(void) const { return mpStars; }
Ptr<CIOXHud> CIOXScene::GetHud(void) const { return mpHud; }

