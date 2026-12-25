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
#ifdef _WIN32
#include <windows.h>
#include "BaseLib/LeakDetector.h"
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/GlobalMemoryAllocator.h"
#include "BaseLib/Chars.h"
#include "StandardLib/Objects.h"
#include "WinGdiLib/WinGDIWindowFactory.h"
#include "VulkanWindowLib/VulkanWinGDIWindowFactory.h"
#include "WinInputLib/WinInput.h"
#include "WinWaveoutLib/WinWaveoutSoundFactory.h"
#include "IntoOblivionApp.h"


//////////////////////////////////////////////////////////////////////////
//
// Into Oblivion on Windows.  Run from the IntoOblivion directory, the
// data and WinInputLib's XML are found relative to it.  The window's
// canvases are drawn with Vulkan and presented through a swapchain, if
// there's a device that can; otherwise, and with -gdi, GDI.
//
//////////////////////////////////////////////////////////////////////////
int PASCAL WinMain(HINSTANCE hInstance,	HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
{
	bool	bResult;

	BreakOnAllocation(0);
	InitIntoOblivionGlobals();

	{
		Ptr<CWinGDIWindowFactory>		pNativeFactory;
		Ptr<CWinWaveoutSoundFactory>	pSoundFactory;
		CWinInput						cWinInput;
		CChars						szCommandLine;

		//Rooted while the game runs.  Its windows hold it too, so it's freed after the last of them.
		szCommandLine.Init(lpCmdLine);
		pNativeFactory = CreateVulkanOrGDIWindowFactory(!szCommandLine.Contains("-gdi"), &gcMemoryAllocator, hInstance, hPrevInstance, nCmdShow, "IntoOblivion");
		szCommandLine.Kill();
		ORoot()->Add(pNativeFactory);
		pSoundFactory = OTMalloc<CWinWaveoutSoundFactory>(&gcMemoryAllocator);
		ORoot()->Add(pSoundFactory);

		//The app's input reads the devices from the XML, then adds these.
		cWinInput.Init(NULL, false);
		pNativeFactory->SetRawInput(WinRawInputCallback, cWinInput.GetRaw());

		bResult = RunIntoOblivionApp(&pNativeFactory, &pSoundFactory, &cWinInput, "../../../CommonLibraries/Libraries/WinInputLib/xml", __argc, __argv);

		pNativeFactory->SetRawInput(NULL, NULL);
		cWinInput.Kill();
		ORoot()->Remove(pSoundFactory);
		pSoundFactory = NULL;
		ORoot()->Remove(pNativeFactory);
		pNativeFactory = NULL;
	}

	KillIntoOblivionGlobals();
	LeakDetection();
	return bResult ? 0 : 1;
}


#endif // _WIN32

