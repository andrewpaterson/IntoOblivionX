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
#include "BaseLib/Chars.h"
#include "BaseLib/FileUtil.h"
#include "StandardLib/ClassDefines.h"
#include "StandardLib/Objects.h"
#include "IOXScene.h"


//////////////////////////////////////////////////////////////////////////
//
// An empty scene, the eye where a level starts.
//
//////////////////////////////////////////////////////////////////////////
void CIOXScene::Init(void)
{
	PreInit();

	mpScene = OMalloc<CScene>();
	mfEyeX = IOX_LEVEL_START;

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
// The level, from szMeshDirectory (Data/Meshes).  False if it can't be
// read.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXScene::Read(const char* szMeshDirectory)
{
	CFileUtil	cFileUtil;
	CChars		szFilename;
	Ptr<CScene>	pScene;
	bool		bResult;

	szFilename.Init(szMeshDirectory);
	cFileUtil.AppendToPath(&szFilename, IOX_LEVEL_FILE);
	pScene = OMalloc<CScene>();
	bResult = pScene->ReadFile(szFilename.Text());
	szFilename.Kill();
	if (bResult)
	{
		mpScene = pScene;
	}
	return bResult;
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


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
float32 CIOXScene::GetEyeX(void) const
{
	return mfEyeX;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
Ptr<CScene> CIOXScene::GetScene(void) const
{
	return mpScene;
}

