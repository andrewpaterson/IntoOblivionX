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
#include "SupportLib/ImageColourConverter.h"
#include "SupportLib/ImageReader.h"
#include "IOXGame.h"
#include "IOXHud.h"


static const char*	gaszIOXHudFiles[IOXHI_Count] = { "interfaceleft.png", "interfaceright.png", "font.png", "title1.png", "title2.png" };


//////////////////////////////////////////////////////////////////////////
//
// How many digits iNumber has written out (GetNumberOfDigits): 0 has one.
//
//////////////////////////////////////////////////////////////////////////
int32 IOXHudDigits(int32 iNumber)
{
	int32	iDigits;

	iDigits = 1;
	while (iNumber >= 10)
	{
		iNumber /= 10;
		iDigits++;
	}
	return iDigits;
}


//////////////////////////////////////////////////////////////////////////
//
// The picture szFile in szDirectory, NULL if it can't be read.
//
//////////////////////////////////////////////////////////////////////////
static Ptr<CImage> IOXHudReadImage(const char* szDirectory, const char* szFile)
{
	CFileUtil	cFileUtil;
	CChars		szFilename;
	Ptr<CImage>	pImage;

	szFilename.Init(szDirectory);
	cFileUtil.AppendToPath(&szFilename, szFile);
	pImage = ReadImage(LT_Transient, szFilename.Text());
	szFilename.Kill();
	return pImage;
}


//////////////////////////////////////////////////////////////////////////
//
// Nothing to draw until it's read.
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::Init(void)
{
	PreInit();

	mapImages.Init();
	mbRead = false;
	meOrder = CCO_Unknown;
	mpLeftPanel = NULL;
	mpRightPanel = NULL;
	mapDigits.Init();
	mapTitles.Init();
	miLives = 0;
	miScore = 0;
	miHighScore = 0;
	miTitle = -1;

	PostInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::Class(void)
{
	M_Embedded(mapImages);
	U_Bool(mbRead);
	U_Enum(meOrder);
	M_Pointer(mpLeftPanel);
	M_Pointer(mpRightPanel);
	M_Embedded(mapDigits);
	M_Embedded(mapTitles);
	U_Int32(miLives);
	U_Int32(miScore);
	U_Int32(miHighScore);
	U_Int32(miTitle);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::Free(void)
{
}


//////////////////////////////////////////////////////////////////////////
//
// The panels, the digit font and the titles from szTextureDirectory
// (Data/Textures).  False if any can't be read.  Their cels are made
// when they're first drawn.
//
//////////////////////////////////////////////////////////////////////////
bool CIOXHud::Read(const char* szTextureDirectory)
{
	Ptr<CImage>	pImage;
	size		i;

	mapImages.RemoveAll();
	mbRead = false;
	meOrder = CCO_Unknown;
	mpLeftPanel = NULL;
	mpRightPanel = NULL;
	mapDigits.RemoveAll();
	mapTitles.RemoveAll();
	for (i = 0; i < IOXHI_Count; i++)
	{
		pImage = IOXHudReadImage(szTextureDirectory, gaszIOXHudFiles[i]);
		if (pImage.IsNull())
		{
			mapImages.RemoveAll();
			return false;
		}
		mapImages.Add(pImage);
	}
	if (mapImages.Get(IOXHI_Font)->GetWidth() < IOX_HUD_DIGIT * IOX_HUD_DIGITS)
	{
		mapImages.RemoveAll();
		return false;
	}
	mbRead = true;
	return true;
}


//////////////////////////////////////////////////////////////////////////
//
// The cels of the pictures converted to eOrder.
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::MakeCels(EColourOrder eOrder)
{
	Ptr<CImage>	apImages[IOXHI_Count];
	size		i;

	for (i = 0; i < IOXHI_Count; i++)
	{
		apImages[i] = CImageColourConverter::ConvertColour(LT_Transient, mapImages.Get(i), eOrder);
	}

	mpLeftPanel = OTMalloc<CImageCel>(apImages[IOXHI_LeftPanel]);
	mpRightPanel = OTMalloc<CImageCel>(apImages[IOXHI_RightPanel]);
	mapDigits.RemoveAll();
	for (i = 0; i < IOX_HUD_DIGITS; i++)
	{
		mapDigits.Add(OTMalloc<CImageCel>(apImages[IOXHI_Font], (int32)i * IOX_HUD_DIGIT, 0, ((int32)i + 1) * IOX_HUD_DIGIT, IOX_HUD_DIGIT));
	}
	mapTitles.RemoveAll();
	mapTitles.Add(OTMalloc<CImageCel>(apImages[IOXHI_Title1]));
	mapTitles.Add(OTMalloc<CImageCel>(apImages[IOXHI_Title2]));
	meOrder = eOrder;
}


//////////////////////////////////////////////////////////////////////////
//
// What pcGame has to show: the player's lives and score, the high
// score, and the title while it's in its demo.
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::Update(CIOXGame* pcGame)
{
	miLives = pcGame->msPlayer.iLives;
	miScore = pcGame->msPlayer.iScore;
	miHighScore = pcGame->miHighScore;
	miTitle = (pcGame->meState == IOXGS_Demo) ? pcGame->miTitle : -1;
}


//////////////////////////////////////////////////////////////////////////
//
// The title (in the demo), the panels and the numbers on pCanvas, its
// size the 2003 640 by 480 screen.
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::Draw(Ptr<CCanvas> pCanvas)
{
	SInt32Vec2	sSize;
	float32		fScaleX;
	float32		fScaleY;

	if (!IsRead())
	{
		return;
	}
	sSize = pCanvas->GetActualSize();
	if ((sSize.x <= 0) || (sSize.y <= 0))
	{
		return;
	}
	if (pCanvas->GetColourOrder() != meOrder)
	{
		MakeCels(pCanvas->GetColourOrder());
	}
	fScaleX = (float32)sSize.x / IOX_HUD_WIDTH;
	fScaleY = (float32)sSize.y / IOX_HUD_HEIGHT;

	DrawTitle(pCanvas, sSize);
	DrawPicture(pCanvas, mpRightPanel, fScaleX * IOX_HUD_SPLIT_X, fScaleY * IOX_HUD_PANELS_Y, fScaleX * (IOX_HUD_WIDTH - 1.0f), fScaleY * (IOX_HUD_PANELS_Y + 128.0f));
	DrawPicture(pCanvas, mpLeftPanel, 0.0f, fScaleY * IOX_HUD_PANELS_Y, fScaleX * IOX_HUD_SPLIT_X, fScaleY * (IOX_HUD_PANELS_Y + 128.0f));
	DrawNumber(pCanvas, IOX_HUD_LIVES_X, false, miLives, fScaleX, fScaleY);
	DrawNumber(pCanvas, IOX_HUD_SCORE_X, true, miScore, fScaleX, fScaleY);
	DrawNumber(pCanvas, IOX_HUD_HIGH_SCORE_X, true, miHighScore, fScaleX, fScaleY);
}


//////////////////////////////////////////////////////////////////////////
//
// pCel stretched over the canvas's pixels from fLeft, fTop to fRight,
// fBottom.
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::DrawPicture(Ptr<CCanvas> pCanvas, Ptr<CImageCel> pCel, float32 fLeft, float32 fTop, float32 fRight, float32 fBottom)
{
	int32	iLeft;
	int32	iTop;

	iLeft = (int32)floorf(fLeft + 0.5f);
	iTop = (int32)floorf(fTop + 0.5f);
	pCanvas->DrawCel(iLeft, iTop, (int32)floorf(fRight + 0.5f) - iLeft, (int32)floorf(fBottom + 0.5f) - iTop, pCel);
}


//////////////////////////////////////////////////////////////////////////
//
// iNumber in the digit font on the numbers' line (DrawNumber): its first
// digit at fX, or its last ending at fX when bRightAligned.
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::DrawNumber(Ptr<CCanvas> pCanvas, float32 fX, bool bRightAligned, int32 iNumber, float32 fScaleX, float32 fScaleY)
{
	float32	fDigitX;
	float32	fSize;

	fSize = (float32)IOX_HUD_DIGIT;
	if (iNumber < 0)
	{
		iNumber = 0;
	}
	if (bRightAligned)
	{
		fDigitX = fX - fSize;
	}
	else
	{
		fDigitX = fX + (float32)(IOXHudDigits(iNumber) - 1) * fSize;
	}

	do
	{
		DrawPicture(pCanvas, mapDigits.Get((size)(iNumber % 10)), fScaleX * fDigitX, fScaleY * IOX_HUD_NUMBERS_Y, fScaleX * (fDigitX + fSize), fScaleY * (IOX_HUD_NUMBERS_Y + fSize));
		iNumber /= 10;
		fDigitX -= fSize;
	}
	while (iNumber > 0);
}


//////////////////////////////////////////////////////////////////////////
//
// The title in the middle of the canvas at its own size, doubled until
// it's at least half the canvas one way (_DrawTextureCentredOnScreen).
//
//////////////////////////////////////////////////////////////////////////
void CIOXHud::DrawTitle(Ptr<CCanvas> pCanvas, SInt32Vec2 sSize)
{
	Ptr<CImageCel>	pTitle;
	float32			fWidth;
	float32			fHeight;
	float32			fCentreX;
	float32			fCentreY;

	if ((miTitle < 0) || ((size)miTitle >= mapTitles.NumElements()))
	{
		return;
	}
	pTitle = mapTitles.Get((size)miTitle);
	fWidth = (float32)pTitle->GetSubImage()->GetFullWidth();
	fHeight = (float32)pTitle->GetSubImage()->GetFullHeight();
	while ((fWidth < (float32)sSize.x * IOX_HUD_TITLE_SHARE) && (fHeight < (float32)sSize.y * IOX_HUD_TITLE_SHARE))
	{
		fWidth *= 2.0f;
		fHeight *= 2.0f;
	}
	fCentreX = (float32)sSize.x * 0.5f;
	fCentreY = (float32)sSize.y * 0.5f;
	DrawPicture(pCanvas, pTitle, fCentreX - fWidth * 0.5f, fCentreY - fHeight * 0.5f, fCentreX + fWidth * 0.5f, fCentreY + fHeight * 0.5f);
}


int32 CIOXHud::GetLives(void) const { return miLives; }
int32 CIOXHud::GetScore(void) const { return miScore; }
int32 CIOXHud::GetHighScore(void) const { return miHighScore; }
int32 CIOXHud::GetTitle(void) const { return miTitle; }
bool CIOXHud::IsRead(void) const { return mbRead; }
EColourOrder CIOXHud::GetColourOrder(void) const { return meOrder; }

