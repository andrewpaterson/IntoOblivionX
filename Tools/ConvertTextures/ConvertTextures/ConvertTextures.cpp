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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BaseLib/ArrayChars.h"
#include "BaseLib/Chars.h"
#include "BaseLib/FileUtil.h"
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/GlobalDataTypesIO.h"
#include "BaseLib/LeakDetector.h"
#include "BaseLib/Logger.h"
#include "BaseLib/TextFile.h"
#include "BaseLib/TextParser.h"
#include "BaseLib/TypeConverter.h"
#include "BaseLib/TypeNames.h"
#include "StandardLib/Objects.h"
#include "SupportLib/Image.h"
#include "SupportLib/PNGWriter.h"


//What a .rad file says: the 2003 game's sRawTextureFile, a text header beside a .raw of pixels.
struct SRawTextureFile
{
	int64	iWidth;
	int64	iHeight;
	int64	iBitsPerPixel;
	CChars	szRawFilename;  //The .raw beside the .rad.
};


//////////////////////////////////////////////////////////////////////////
//
// Reads szRadFilename's header:
//
//   sRawTextureFile
//   {
//     iWidth        512
//     iHeight       64
//     iBitsPerPixel 32
//     acFilename    "explosion.raw"
//   }
//
// The .raw's name is made a path beside the .rad.  False if it doesn't
// say all of that.
//
//////////////////////////////////////////////////////////////////////////
bool ReadRawTextureFile(const char* szRadFilename, SRawTextureFile* psFile)
{
	CTextFile	cTextFile;
	CTextParser	cParser;
	CFileUtil	cFileUtil;
	const char*	szStart;
	CChars		szName;
	bool		bResult;

	cTextFile.Init();
	if (!cTextFile.Read(szRadFilename))
	{
		cTextFile.Kill();
		return false;
	}
	cTextFile.PassifyNewlines();
	cParser.Init(cTextFile.Text(), cTextFile.Length());

	bResult = cParser.GetExactIdentifier("sRawTextureFile") == TRITRUE;
	bResult = bResult && (cParser.GetExactCharacter('{') == TRITRUE);
	bResult = bResult && (cParser.GetHFExactIdentifierAndInteger("iWidth", &psFile->iWidth) == TRITRUE);
	bResult = bResult && (cParser.GetHFExactIdentifierAndInteger("iHeight", &psFile->iHeight) == TRITRUE);
	bResult = bResult && (cParser.GetHFExactIdentifierAndInteger("iBitsPerPixel", &psFile->iBitsPerPixel) == TRITRUE);
	bResult = bResult && (cParser.GetExactIdentifier("acFilename") == TRITRUE);
	bResult = bResult && (cParser.GetExactCharacter('"') == TRITRUE);
	if (bResult)
	{
		szStart = cParser.mszParserPos;
		bResult = cParser.FindExactCharacterSequence("\"") == TRITRUE;
		if (bResult)
		{
			szName.Init();
			szName.AppendSubString(szStart, cParser.mszParserPos);
			psFile->szRawFilename.Set(szRadFilename);
			cFileUtil.RemoveLastFromPath(&psFile->szRawFilename);
			cFileUtil.AppendToPath(&psFile->szRawFilename, szName.Text());
			szName.Kill();
			cParser.StepRight();
		}
	}
	bResult = bResult && (cParser.GetExactCharacter('}') == TRITRUE);

	cParser.Kill();
	cTextFile.Kill();
	return bResult;
}


//////////////////////////////////////////////////////////////////////////
//
// The .rad's picture as a PNG in szDirectory, named as the .rad is.  Its
// pixels are B, G, R, A bytes, the top row first, so they're written as
// they are: the 2003 loader turned them upside down as it read them, and
// the game's quads turned them back.
//
//////////////////////////////////////////////////////////////////////////
bool ConvertTexture(const char* szRadFilename, const char* szDirectory)
{
	SRawTextureFile	sFile;
	CFileUtil		cFileUtil;
	CChars			szPngFilename;
	CChars			szName;
	void*			pvPixels;
	size			uiSize;
	size			uiExpected;
	Ptr<CImage>		pImage;
	bool			bResult;

	sFile.szRawFilename.Init();
	if (!ReadRawTextureFile(szRadFilename, &sFile))
	{
		printf("%s isn't a 2003 sRawTextureFile.\n", szRadFilename);
		sFile.szRawFilename.Kill();
		return false;
	}
	if ((sFile.iBitsPerPixel != 32) || (sFile.iWidth <= 0) || (sFile.iHeight <= 0))
	{
		printf("%s isn't 32 bits a pixel.\n", szRadFilename);
		sFile.szRawFilename.Kill();
		return false;
	}

	uiExpected = (size)sFile.iWidth * (size)sFile.iHeight * 4;
	pvPixels = cFileUtil.ReadAll(sFile.szRawFilename.Text(), &uiSize);
	if ((pvPixels == NULL) || (uiSize != uiExpected))
	{
		printf("%s isn't %d by %d pixels.\n", sFile.szRawFilename.Text(), (int)sFile.iWidth, (int)sFile.iHeight);
		if (pvPixels)
		{
			free(pvPixels);
		}
		sFile.szRawFilename.Kill();
		return false;
	}

	pImage = OTMalloc<CImage>((uint32)sFile.iWidth, (uint32)sFile.iHeight, PT_uint8, IMAGE_DIFFUSE_BLUE, IMAGE_DIFFUSE_GREEN, IMAGE_DIFFUSE_RED, IMAGE_OPACITY, CHANNEL_STOP);
	memcpy(pImage->GetData(), pvPixels, uiExpected);
	free(pvPixels);

	szName.Init();
	cFileUtil.GetFileName(&szName, szRadFilename);
	cFileUtil.RemoveExtension(&szName);
	szName.Append(".png");
	szPngFilename.Init(szDirectory);
	cFileUtil.AppendToPath(&szPngFilename, szName.Text());
	szName.Kill();
	bResult = SavePNG(pImage, szPngFilename.Text());
	printf("%s -> %s\n", szRadFilename, szPngFilename.Text());

	pImage = NULL;
	szPngFilename.Kill();
	sFile.szRawFilename.Kill();
	return bResult;
}


//////////////////////////////////////////////////////////////////////////
//
// Every .rad in szSource as a PNG in szDestination.
//
//////////////////////////////////////////////////////////////////////////
bool ConvertTextures(const char* szSource, const char* szDestination)
{
	CFileUtil	cFileUtil;
	CArrayChars	aszFiles;
	size		i;
	bool		bResult;

	aszFiles.Init();
	cFileUtil.FindFilesWithExtension(szSource, "rad", &aszFiles);
	cFileUtil.TouchDir(szDestination);
	bResult = aszFiles.NumElements() > 0;
	for (i = 0; i < aszFiles.NumElements(); i++)
	{
		bResult = ConvertTexture(aszFiles.GetText(i), szDestination) && bResult;
	}
	aszFiles.Kill();
	return bResult;
}


//////////////////////////////////////////////////////////////////////////
//
// The 2003 game's textures (IOX2021\data\textures: .rad and .raw) as
// PNGs.
//
//////////////////////////////////////////////////////////////////////////
//noinspection DuplicatedCode: each program ends what it started, the other way round.
int __cdecl main(int argc, char* argv[])
{
	bool	bResult;

	if (argc != 3)
	{
		printf("ConvertTextures <folder of .rad and .raw> <folder for the .png>\n");
		return 1;
	}

	gcLogger.Init();
	TypesInit();
	TypeConverterInit();
	MemoryInit();
	DataIOInit();
	ObjectsInit();

	bResult = ConvertTextures(argv[1], argv[2]);

	ObjectsFlush();
	ObjectsKill();
	DataIOKill();
	MemoryKill();
	TypeConverterKill();
	TypesKill();
	LeakDetection();
	gcLogger.Kill();
	return bResult ? 0 : 1;
}

