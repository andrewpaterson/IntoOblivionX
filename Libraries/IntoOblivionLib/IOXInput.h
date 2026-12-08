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
#ifndef __IOX_INPUT_H__
#define __IOX_INPUT_H__
#include "WindowLib/ComponentInput.h"
#include "IOXControls.h"


//What the keys and the gamepad are doing at one moment.  The pad is any gamepad's (CComponentInput reads the one pushed
//furthest).
struct SIOXInputState
{
	bool	bLeft;  //The arrow keys.
	bool	bRight;
	bool	bUp;
	bool	bDown;
	bool	bFire;  //Right Control.
	bool	bFast;  //Space.
	bool	bSlow;  //Enter.
	bool	bGodMode;  //F1.
	float32	fPadX;  //The left stick, -1 to 1 across and up.
	float32	fPadY;
	bool	bPadLeft;  //The D-pad.
	bool	bPadRight;
	bool	bPadUp;
	bool	bPadDown;
	bool	bPadFire;  //A.
	bool	bPadStart;  //A or Start.

	void	Init(void);
	void	Read(CComponentInput* pcInput);
};


//Fills the game's controls from the keys and the pad each tick, as PlayerControl and RunDemo did.  The pad's stick
//moves the player, its D-pad overrides that, and the arrow keys override both, one axis at a time.  Right Control
//fires as it goes down and starts a game as it comes up; A fires as it goes down; A or Start going down starts a game
//(one held since the last game ended doesn't).
//F1 is a press too; space and enter are held.  A press is kept until the game takes it, so none is lost between steps.
class CIOXInput
{
protected:
	SIOXInputState	msLast;

public:
	void	Init(void);
	void	Kill(void);
	void	Fill(SIOXControls* psControls, SIOXInputState* psNow);
};


#endif // __IOX_INPUT_H__

