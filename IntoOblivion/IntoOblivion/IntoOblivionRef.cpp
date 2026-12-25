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
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/GlobalMemoryAllocator.h"
#include "StandardLib/Objects.h"
#include "WinRefLib/WinRefWindowFactory.h"
#include "WinRefLib/WinRefInput.h"
#include "IntoOblivionApp.h"


//The reference screen: a common developer's.
#define INTO_OBLIVION_REF_SCREEN_WIDTH		2560
#define INTO_OBLIVION_REF_SCREEN_HEIGHT		1440


//////////////////////////////////////////////////////////////////////////
//
// Into Oblivion on the reference screen, drawn into memory with nothing
// on any display: for looking at what it draws where there's no screen,
// with --snapshot <file> and --exit (see CIntoOblivionApp).  Run from
// the IntoOblivion directory, as on a screen.
//
//////////////////////////////////////////////////////////////////////////
int __cdecl main(int argc, char* argv[])
{
	bool	bResult;

	InitIntoOblivionGlobals();

	{
		Ptr<CWinRefWindowFactory>	pNativeFactory;
		CWinRefInput				cRefInput;
		CInt32Rect					cScreen;

		//Rooted while the game runs.  Its windows hold it too, so it's freed after the last of them.
		pNativeFactory = OTMalloc<CWinRefWindowFactory>(&gcMemoryAllocator, INTO_OBLIVION_WIDTH, INTO_OBLIVION_HEIGHT, (char*)NULL);
		ORoot()->Add(pNativeFactory);
		cScreen.Init(0, 0, INTO_OBLIVION_REF_SCREEN_WIDTH, INTO_OBLIVION_REF_SCREEN_HEIGHT);
		pNativeFactory->SetScreenArea(&cScreen);

		cRefInput.Init();
		bResult = RunIntoOblivionApp(&pNativeFactory, NULL, &cRefInput, "../../../CommonLibraries/Libraries/WinInputLib/xml", argc, argv);
		cRefInput.Kill();

		ORoot()->Remove(pNativeFactory);
		pNativeFactory = NULL;
	}

	KillIntoOblivionGlobals();
	return bResult ? 0 : 1;
}

