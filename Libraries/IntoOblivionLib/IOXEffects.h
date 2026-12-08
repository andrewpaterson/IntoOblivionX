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
#ifndef __IOX_EFFECTS_H__
#define __IOX_EFFECTS_H__
#include "BaseLib/ArrayTemplate.h"
#include "BaseLib/Float32Vec3.h"
#include "BaseLib/StdRandom.h"


#define IOX_MAX_PARTICLES		128		//The billboard managers' sizes: more than this aren't added.
#define IOX_MAX_EXPLOSIONS		64
#define IOX_PARTICLE_SECONDS	1.0f
#define IOX_PARTICLE_SIZE		8.0f
#define IOX_EXPLOSION_SECONDS	0.7f
#define IOX_EXPLOSION_SIZE		12.0f
#define IOX_EXPLOSION_FRAMES	8		//Across the explosion texture, one after another as it ages.

//A particle is born this colour (0xAARRGGBB) and goes to its other as it dies: the 2003 billboards' colour went from
//their end colour to their start colour.  An explosion is white all its life.
#define IOX_PARTICLE_BIRTH_COLOUR	0x20FFC000
#define IOX_PARTICLE_DEATH_COLOUR	0x80FFFF00
#define IOX_EXPLOSION_COLOUR		0xFFFFFFFF


//A spark or an explosion: only seen, it touches nothing.  Times are in seconds and speeds in units a second.
struct SIOXEffect
{
	SFloat32Vec3	sPosition;
	SFloat32Vec3	sVelocity;
	float32			fLife;  //Left.
	float32			fLifeMax;
	float32			fSize;
	uint32			uiBirthColour;
	uint32			uiDeathColour;

	uint32	GetColour(void);
	int32	GetFrame(void);
};

typedef CArrayTemplate<SIOXEffect>	CArrayIOXEffect;


//The sparks (SpawnParticles) and explosions (SpawnExplosion) the game has made, as they fly and fade (the billboard
//managers' Update).
class CIOXEffects
{
protected:
	CArrayIOXEffect	masParticles;
	CArrayIOXEffect	masExplosions;

public:
	void		Init(void);
	void		Kill(void);

	void		AddParticles(SFloat32Vec3* psPosition, int32 iNumParticles, CRandom* pcRandom);
	void		AddExplosion(SFloat32Vec3* psPosition);
	void		Update(float32 fSeconds);
	void		Clear(void);

	size		NumParticles(void);
	SIOXEffect*	GetParticle(size uiIndex);
	size		NumExplosions(void);
	SIOXEffect*	GetExplosion(size uiIndex);

protected:
	void		Update(CArrayIOXEffect* pasEffects, float32 fSeconds);
};


#endif // __IOX_EFFECTS_H__

