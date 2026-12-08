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
#ifndef __IOX_CONTROLS_H__
#define __IOX_CONTROLS_H__
#include "BaseLib/PrimitiveTypes.h"


//What the player is doing, filled by the app from the keys and the pad (PlayerControl).  The stick is held: -1 to 1
//across and up.  Fire, start and god mode are presses: the app sets them when they happen and the game takes each on its
//next step, so none is lost or seen twice however the steps fall in a frame.  Fast and slow are held, and like god mode
//only count when cheats are allowed (cheat.txt).
struct SIOXControls
{
	float32	fX;
	float32	fY;
	bool	bFire;
	bool	bStart;
	bool	bFast;  //Ten times the speed (space).
	bool	bSlow;  //A third (enter).
	bool	bGodMode;  //God mode on or off (F1).

	void	Init(void);
};


#endif // __IOX_CONTROLS_H__

