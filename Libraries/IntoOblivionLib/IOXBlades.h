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
#ifndef __IOX_BLADES_H__
#define __IOX_BLADES_H__
#include "IOXEnemy.h"


#define IOX_SINE_SLOWING		15.0f	//Fiftieths before its flat run ends that it starts slowing (SPEED_STUFF).
#define IOX_BOMBER_FIRE_CHANCE	500		//A bomber fires one frame in this many.


//A blade or a bomber, weaving up and down a sine wave as it comes left, and spinning (SSineEnemyInstance).  A blade
//first runs flat and fast for a while, slowing to its speed as the run ends.
struct SIOXSiner : public SIOXEnemy
{
	float32	fMedian;  //The y it weaves about.
	float32	fAmplitude;
	float32	fAmplitudeModifier;  //Which way and how far it weaves, times the amplitude.
	float32	fVelocity;  //Across, units a fiftieth.
	float32	fFrequency;
	float32	fFlatTime;  //Fiftieths left of its flat run.
	float32	fSinePosition;
	float32	fRotation;
};


//The blades and bombers (CSineEnemyArray).  Bombers fire at the player, now and then, not quite straight.
class CIOXBlades : public CIOXEnemyArray<SIOXSiner>
{
public:
	void	AddBlade(SFloat32Vec3* psPosition, float32 fAmplitudeModifier);
	void	AddBomber(SFloat32Vec3* psPosition);

protected:
	void	Add(EIOXEnemyType eType, SFloat32Vec3* psPosition, float32 fAmplitude, float32 fVelocity, float32 fFrequency, float32 fFlatTime, float32 fAmplitudeModifier);
	void	MoveEnemy(SIOXSiner* psSiner, SIOXMove* psMove) override;
};


#endif // __IOX_BLADES_H__

