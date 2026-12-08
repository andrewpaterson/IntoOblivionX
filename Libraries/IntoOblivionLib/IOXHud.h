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
#ifndef __IOX_HUD_H__
#define __IOX_HUD_H__
#include "StandardLib/Array.h"
#include "StandardLib/Object.h"
#include "StandardLib/Pointer.h"
#include "SupportLib/ImageCel.h"
#include "WindowLib/Canvas.h"


#define IOX_HUD_WIDTH			640.0f	//The screen the 2003 interface was laid out on; it's scaled to the canvas.
#define IOX_HUD_HEIGHT			480.0f
#define IOX_HUD_DIGIT			16		//The digits' cells in font.png, and their size on the 640 by 480 screen.
#define IOX_HUD_DIGITS			10
#define IOX_HUD_NUMBERS_Y		442.0f	//The numbers' tops: 38 up from the bottom.
#define IOX_HUD_LIVES_X			80.0f	//The lives' first digit.
#define IOX_HUD_SCORE_X			208.0f	//The score's and the high score's right edges.
#define IOX_HUD_HIGH_SCORE_X	384.0f
#define IOX_HUD_PANELS_Y		384.0f	//The panels' tops: 96 up from the bottom (the bottom 32 of their 128 are off the screen).
#define IOX_HUD_SPLIT_X			511.0f	//Where the left panel ends and the right begins.
#define IOX_HUD_TITLE_SHARE		0.5f	//A title is doubled until it's at least this share of the screen one way.


class CIOXGame;


enum EIOXHudImage
{
	IOXHI_LeftPanel,
	IOXHI_RightPanel,
	IOXHI_Font,
	IOXHI_Title1,
	IOXHI_Title2,
	IOXHI_Count
};


//The pictures the 2003 game drew over its world (DrawInterface and DrawTitles): the two interface panels along the
//bottom, the lives, score and high score in the digit font, and in the demo one of the two titles in the middle.
//Update takes what they show from the game; Draw puts them on a canvas, scaled from 640 by 480 to its size as the 2003
//quads were, blended by the pictures' alpha.  The pictures are drawn in the canvas's colour order: they're converted to
//it when it's first drawn on, and again if it changes.
class CIOXHud : public CObject
{
CONSTRUCTABLE(CIOXHud);
DESTRUCTABLE(CIOXHud);
protected:
	CArray<CImage>		mapImages;  //As read (EIOXHudImage), before they're in a canvas's colour order.
	bool				mbRead;  //Every picture was read.
	EColourOrder		meOrder;  //The colour order the cels were made in, CCO_Unknown for none yet.
	Ptr<CImageCel>		mpLeftPanel;
	Ptr<CImageCel>		mpRightPanel;
	CArray<CImageCel>	mapDigits;  //0 to 9.
	CArray<CImageCel>	mapTitles;  //The demo's two.
	int32				miLives;
	int32				miScore;
	int32				miHighScore;
	int32				miTitle;  //The title shown, -1 for none.

public:
	void			Init(void);
	void			Class(void) override;
	void			Free(void) override;

	bool			Read(const char* szTextureDirectory);
	void			Update(CIOXGame* pcGame);
	void			Draw(Ptr<CCanvas> pCanvas);

	int32			GetLives(void) const;
	int32			GetScore(void) const;
	int32			GetHighScore(void) const;
	int32			GetTitle(void) const;
	bool			IsRead(void) const;
	EColourOrder	GetColourOrder(void) const;

protected:
	void			MakeCels(EColourOrder eOrder);
	void			DrawPicture(Ptr<CCanvas> pCanvas, Ptr<CImageCel> pCel, float32 fLeft, float32 fTop, float32 fRight, float32 fBottom);
	void			DrawNumber(Ptr<CCanvas> pCanvas, float32 fX, bool bRightAligned, int32 iNumber, float32 fScaleX, float32 fScaleY);
	void			DrawTitle(Ptr<CCanvas> pCanvas, SInt32Vec2 sSize);
};


int32	IOXHudDigits(int32 iNumber);


#endif // __IOX_HUD_H__

