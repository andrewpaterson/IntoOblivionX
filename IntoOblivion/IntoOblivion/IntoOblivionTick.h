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
#ifndef __INTO_OBLIVION_TICK_H__
#define __INTO_OBLIVION_TICK_H__
#include "WindowLib/WindowTick.h"


class CIntoOblivionApp;
//The window's tick, which the app does.
class CIntoOblivionTick : public CWindowTick
{
CONSTRUCTABLE(CIntoOblivionTick);
DESTRUCTABLE(CIntoOblivionTick);
protected:
	CIntoOblivionApp*	mpcApp;

public:
	void	Init(CIntoOblivionApp* pcApp);
	void	Class(void) override;

	void	Tick(Ptr<CWindow> pWindow, int64 iUpdateTimeInMillieconds, int64 iTotalTimeInMillieconds) override;
};


#endif // __INTO_OBLIVION_TICK_H__

