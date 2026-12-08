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
#include <string.h>
#include "IOXInput.h"


#define IOX_INPUT_TRIGGER_DOWN		0.5f	//How far a trigger is pulled to count as a button.


static const char*	gaszIOXPadButtons[] =
{
	"Gamepad A", "Gamepad B", "Gamepad X", "Gamepad Y", "Gamepad Up", "Gamepad Down", "Gamepad Left", "Gamepad Right",
	"Gamepad Start", "Gamepad Back", "Gamepad Left Stick Button", "Gamepad Right Stick Button", "Gamepad Left Bumper",
	"Gamepad Right Bumper", NULL
};


//////////////////////////////////////////////////////////////////////////
//
// Nothing pressed.
//
//////////////////////////////////////////////////////////////////////////
void SIOXInputState::Init(void)
{
	memset(this, 0, sizeof(SIOXInputState));
}


//////////////////////////////////////////////////////////////////////////
//
// The keys and the pad now, from pcInput's keyboards and gamepads.
//
//////////////////////////////////////////////////////////////////////////
void SIOXInputState::Read(CComponentInput* pcInput)
{
	size	i;

	bLeft = pcInput->IsSourceDown("Cursor Left");
	bRight = pcInput->IsSourceDown("Cursor Right");
	bUp = pcInput->IsSourceDown("Cursor Up");
	bDown = pcInput->IsSourceDown("Cursor Down");
	bFire = pcInput->IsSourceDown("Right Control");
	bFast = pcInput->IsSourceDown("Space");
	bSlow = pcInput->IsSourceDown("Enter");
	bGodMode = pcInput->IsSourceDown("F1");

	fPadX = pcInput->GetSourceAxis("Gamepad Left Stick Left", "Gamepad Left Stick Right");
	fPadY = pcInput->GetSourceAxis("Gamepad Left Stick Down", "Gamepad Left Stick Up");
	bPadLeft = pcInput->IsSourceDown("Gamepad Left");
	bPadRight = pcInput->IsSourceDown("Gamepad Right");
	bPadUp = pcInput->IsSourceDown("Gamepad Up");
	bPadDown = pcInput->IsSourceDown("Gamepad Down");
	bPadFire = pcInput->IsSourceDown("Gamepad A");

	bPadButton = (pcInput->GetSourceValue("Gamepad Left Trigger") >= IOX_INPUT_TRIGGER_DOWN) || (pcInput->GetSourceValue("Gamepad Right Trigger") >= IOX_INPUT_TRIGGER_DOWN);
	for (i = 0; (gaszIOXPadButtons[i] != NULL) && !bPadButton; i++)
	{
		bPadButton = pcInput->IsSourceDown(gaszIOXPadButtons[i]);
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Nothing was pressed before.
//
//////////////////////////////////////////////////////////////////////////
void CIOXInput::Init(void)
{
	msLast.Init();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXInput::Kill(void)
{
}


//////////////////////////////////////////////////////////////////////////
//
// The game's controls from psNow, the presses from what changed since
// the last Fill.  Presses are added to any the game hasn't taken yet.
//
//////////////////////////////////////////////////////////////////////////
void CIOXInput::Fill(SIOXControls* psControls, SIOXInputState* psNow)
{
	float32	fX;
	float32	fY;

	fX = psNow->fPadX;
	fY = psNow->fPadY;
	if (psNow->bPadUp)
	{
		fY = 1.0f;
	}
	if (psNow->bPadDown)
	{
		fY = -1.0f;
	}
	if (psNow->bPadLeft)
	{
		fX = -1.0f;
	}
	if (psNow->bPadRight)
	{
		fX = 1.0f;
	}
	if (psNow->bUp)
	{
		fY = 1.0f;
	}
	if (psNow->bDown)
	{
		fY = -1.0f;
	}
	if (psNow->bLeft)
	{
		fX = -1.0f;
	}
	if (psNow->bRight)
	{
		fX = 1.0f;
	}
	psControls->fX = fX;
	psControls->fY = fY;

	if ((psNow->bFire && !msLast.bFire) || (psNow->bPadFire && !msLast.bPadFire))
	{
		psControls->bFire = true;
	}
	if ((!psNow->bFire && msLast.bFire) || psNow->bPadButton)
	{
		psControls->bStart = true;
	}
	if (psNow->bGodMode && !msLast.bGodMode)
	{
		psControls->bGodMode = true;
	}
	psControls->bFast = psNow->bFast;
	psControls->bSlow = psNow->bSlow;

	msLast = *psNow;
}

