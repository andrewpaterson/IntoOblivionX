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
#ifndef __INTO_OBLIVION_APP_H__
#define __INTO_OBLIVION_APP_H__
#include "StandardLib/Object.h"
#include "StandardLib/Pointer.h"
#include "InputLib/Input.h"
#include "InputLib/NativeInput.h"
#include "WindowLib/Canvas.h"
#include "WindowLib/ComponentInput.h"
#include "WindowLib/NativeSoundFactory.h"
#include "WindowLib/NativeWindowFactory.h"
#include "WindowLib/Window.h"
#include "WindowLib/WindowInputSource.h"
#include "WindowLib/WindowTheme.h"
#include "IntoOblivionLib/IOXAudio.h"
#include "IntoOblivionLib/IOXGame.h"
#include "IntoOblivionLib/IOXInput.h"
#include "IntoOblivionLib/IOXScene.h"
#include "IntoOblivionLib/IOXCanvasDraw.h"
#include "IntoOblivionLib/IOXScreenContainer.h"


#define INTO_OBLIVION_WIDTH				640
#define INTO_OBLIVION_HEIGHT			480
#define INTO_OBLIVION_SNAPSHOT_SEED		1		//The game's random seed for a snapshot, so it's the same picture every time.
#define INTO_OBLIVION_SNAPSHOT_TICKS	10		//Ticks before --snapshot's image is saved, so it has been laid out and drawn.

#define INTO_OBLIVION_ARGUMENT_SNAPSHOT		"--snapshot"	//A file the window is saved to as a PNG.
#define INTO_OBLIVION_ARGUMENT_SNAPSHOT_X	"--snapshot-x"	//Where in the level the eye stands for it.
#define INTO_OBLIVION_ARGUMENT_EXIT			"--exit"		//The window closes once the snapshot is saved.
#define INTO_OBLIVION_ARGUMENT_NO_VULKAN	"--no-vulkan"	//The scene is drawn by the rasteriser.
#define INTO_OBLIVION_ARGUMENT_FULLSCREEN	"--fullscreen"	//The window starts fullscreen.

#define INTO_OBLIVION_MESH_DIRECTORY	"../../Data/Meshes"
#define INTO_OBLIVION_TEXTURE_DIRECTORY	"../../Data/Textures"
#define INTO_OBLIVION_SOUND_DIRECTORY	"../../Data/Sounds"
#define INTO_OBLIVION_MUSIC_DIRECTORY	"../../Data/Music"
#define INTO_OBLIVION_CHEAT_FILE		"cheat.txt"	//Beside the program: cheats are allowed if it's there.
#define INTO_OBLIVION_SCORE_FILE		"score.dat"	//Beside the program (question 16): the high score.


//Into Oblivion in a window: the game (CIOXGame) shown through its scene (CIOXScene).  main makes it, adds it to the
//root, runs it and removes it from the root.
//
//The window is ticked as fast as it's painted.  Each tick fills the game's controls from the keys and the gamepads
//(CIOXInput), advances the game by the time that's passed, puts it into the scene, plays what it asks for through the
//window's sound mixer (CIOXAudio) and saves the high score when it has changed.  Escape, Alt+F4 or the close button
//quit: the game stops, the song fades out, then the window closes.  cheat.txt and score.dat are beside the program.
//
//Its arguments: --snapshot <file> saves the window as a PNG there after a few ticks, with the game not advanced and the
//eye standing at --snapshot-x <x> (where the level starts without it), so it's the same picture every time; --exit then
//closes the window, which is how it's looked at on the reference screen (IntoOblivionRef).  --no-vulkan has it drawn by
//the rasteriser whatever the machine has, and --fullscreen starts it fullscreen.
class CIntoOblivionApp : public CObject
{
CONSTRUCTABLE(CIntoOblivionApp);
DESTRUCTABLE(CIntoOblivionApp);
protected:
	Ptr<CWindow>				mpWindow;
	Ptr<CWindowTheme>			mpTheme;
	Ptr<CIOXScreenContainer>	mpMain;
	CIOXGame					mcGame;
	Ptr<CIOXScene>				mpScene;
	Ptr<CIOXCanvasDraw>			mpDraw;
	Ptr<CCanvas>				mpCanvas;
	Ptr<CInput>					mpInput;
	Ptr<CWindowInputSource>		mpInputSource;
	CComponentInput				mcComponentInput;
	CIOXInput					mcInput;
	Ptr<CIOXAudio>				mpAudio;
	CChars						mszScoreFile;  //score.dat beside the program, empty for none (a snapshot).
	CChars						mszSnapshot;  //--snapshot's file, or empty.
	CChars						mszSnapshotX;  //--snapshot-x's, or empty.
	bool						mbValid;
	bool						mbInputs;  //The component input is set up.
	bool						mbGame;  //The game is set up.
	bool						mbExit;  //The window stops at the next tick.
	bool						mbQuitting;  //The song is fading out, after which the window stops.
	bool						mbSnapshotExit;  //The window stops once the snapshot is saved.
	bool						mbVulkan;  //The scene may be drawn with Vulkan.
	bool						mbFullscreen;  //The window starts so.
	int32						miSnapshotTicks;  //Ticks until the snapshot is saved, -1 once it has been or if none is asked for.

public:
	void	Init(void);
	bool	Setup(CNativeWindowFactory* pcNativeFactory, CNativeSoundFactory* pcSoundFactory, CNativeInput* pcNativeInput, const char* szInputDirectory, int argc, char* argv[]);
	void	Class(void) override;
	void	Free(void) override;

	bool	Save(CObjectWriter* pcFile) override;
	bool	Load(CObjectReader* pcFile) override;

	bool	Run(void);
	void	Tick(Ptr<CWindow> pWindow, int64 iUpdateTimeInMilliseconds);

	void	EscapeAction(SComponentInputEvent* psEvent);
	bool	ApproveClose(void);
	void	Quit(void);

protected:
	void	ReadArguments(int argc, char* argv[]);
	void	ReadProgramFiles(void);
	void	Play(int64 iMilliseconds);
	void	Snapshot(Ptr<CWindow> pWindow);
};


void	InitIntoOblivionGlobals(void);
void	KillIntoOblivionGlobals(void);
bool	RunIntoOblivionApp(CNativeWindowFactory* pcNativeFactory, CNativeSoundFactory* pcSoundFactory, CNativeInput* pcNativeInput, const char* szInputDirectory, int argc, char* argv[]);


#endif // __INTO_OBLIVION_APP_H__

