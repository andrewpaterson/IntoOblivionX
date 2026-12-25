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
#ifdef LINUX_GNU
#include "BaseLib/GlobalMemory.h"
#include "BaseLib/GlobalMemoryAllocator.h"
#include "BaseLib/StringHelper.h"
#include "StandardLib/Objects.h"
#include "X11Lib/X11WindowFactory.h"
#include "X11Lib/X11Input.h"
#include "PulseAudioLib/PulseAudioSoundFactory.h"
#include "VulkanWindowLib/VulkanX11WindowFactory.h"
#include "IntoOblivionApp.h"


//////////////////////////////////////////////////////////////////////////
//
// Into Oblivion on Linux.  Run from the IntoOblivion directory, the data
// and WinInputLib's XML are found relative to it.  The window's canvases
// are drawn with Vulkan and presented through a swapchain, if there's a
// device that can; otherwise, and with -gdi, X11Lib's.
//
//////////////////////////////////////////////////////////////////////////
int main(int argc, char* argv[])
{
	bool	bResult;
	bool	bVulkan;
	int		i;

	InitIntoOblivionGlobals();
	bVulkan = true;
	for (i = 1; i < argc; i++)
	{
		if (StringCompare(argv[i], "-gdi") == 0)
		{
			bVulkan = false;
		}
	}

	{
		Ptr<CX11WindowFactory>			pNativeFactory;
		Ptr<CPulseAudioSoundFactory>	pSoundFactory;
		CX11Input						cX11Input;

		//Rooted while the game runs.  Its windows hold it too, so it's freed after the last of them.
		pNativeFactory = CreateVulkanOrX11WindowFactory(bVulkan, &gcMemoryAllocator, (const char*)NULL);
		ORoot()->Add(pNativeFactory);
		pSoundFactory = OTMalloc<CPulseAudioSoundFactory>(&gcMemoryAllocator);
		ORoot()->Add(pSoundFactory);
		bResult = pNativeFactory->IsOpen();
		if (bResult)
		{
			cX11Input.Init();
			pNativeFactory->SetInput(&cX11Input);

			bResult = RunIntoOblivionApp(&pNativeFactory, &pSoundFactory, &cX11Input, "../../../CommonLibraries/Libraries/WinInputLib/xml", argc, argv);

			pNativeFactory->SetInput(NULL);
			cX11Input.Kill();
		}
		ORoot()->Remove(pSoundFactory);
		pSoundFactory = NULL;
		ORoot()->Remove(pNativeFactory);
		pNativeFactory = NULL;
	}

	KillIntoOblivionGlobals();
	return bResult ? 0 : 1;
}


#endif // LINUX_GNU

