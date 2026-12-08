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
#include "IOXEffects.h"


//////////////////////////////////////////////////////////////////////////
//
// Its colour now, 0xAARRGGBB: each byte from its birth colour to its
// death colour as its life goes.
//
//////////////////////////////////////////////////////////////////////////
uint32 SIOXEffect::GetColour(void)
{
	float32	fLeft;
	uint32	uiColour;
	int32	iShift;
	uint32	uiBirth;
	uint32	uiDeath;

	fLeft = fLife / fLifeMax;
	uiColour = 0;
	for (iShift = 0; iShift < 32; iShift += 8)
	{
		uiBirth = (uiBirthColour >> iShift) & 0xFF;
		uiDeath = (uiDeathColour >> iShift) & 0xFF;
		uiColour |= ((uint32)((float32)uiDeath * (1.0f - fLeft) + (float32)uiBirth * fLeft)) << iShift;
	}
	return uiColour;
}


//////////////////////////////////////////////////////////////////////////
//
// Which of the explosion texture's frames it shows: the first while the
// first eighth of its life goes, the last in the last eighth.
//
//////////////////////////////////////////////////////////////////////////
int32 SIOXEffect::GetFrame(void)
{
	int32	iFrame;

	iFrame = (IOX_EXPLOSION_FRAMES - 1) - (int32)((fLife / fLifeMax) * IOX_EXPLOSION_FRAMES);
	if (iFrame < 0)
	{
		iFrame = 0;
	}
	return iFrame;
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXEffects::Init(void)
{
	masParticles.Init();
	masExplosions.Init();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXEffects::Kill(void)
{
	masExplosions.Kill();
	masParticles.Kill();
}


//////////////////////////////////////////////////////////////////////////
//
// SpawnParticles: iNumParticles sparks at psPosition, flying left, down
// and away at random.
//
//////////////////////////////////////////////////////////////////////////
void CIOXEffects::AddParticles(SFloat32Vec3* psPosition, int32 iNumParticles, CRandom* pcRandom)
{
	int32		i;
	SIOXEffect*	psParticle;

	for (i = 0; i < iNumParticles; i++)
	{
		if (masParticles.NumElements() < IOX_MAX_PARTICLES)
		{
			psParticle = masParticles.Add();
			psParticle->sPosition = *psPosition;
			psParticle->sVelocity.x = (float32)pcRandom->Next(0, 49) - 50.0f;
			psParticle->sVelocity.y = (float32)pcRandom->Next(0, 49) - 100.0f;
			psParticle->sVelocity.z = (float32)pcRandom->Next(0, 399) - 800.0f;
			psParticle->fLife = IOX_PARTICLE_SECONDS;
			psParticle->fLifeMax = IOX_PARTICLE_SECONDS;
			psParticle->fSize = IOX_PARTICLE_SIZE;
			psParticle->uiBirthColour = IOX_PARTICLE_BIRTH_COLOUR;
			psParticle->uiDeathColour = IOX_PARTICLE_DEATH_COLOUR;
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// SpawnExplosion: one that stays where it is.
//
//////////////////////////////////////////////////////////////////////////
void CIOXEffects::AddExplosion(SFloat32Vec3* psPosition)
{
	SIOXEffect*	psExplosion;

	if (masExplosions.NumElements() < IOX_MAX_EXPLOSIONS)
	{
		psExplosion = masExplosions.Add();
		psExplosion->sPosition = *psPosition;
		psExplosion->sVelocity = SFloat32Vec3(0.0f, 0.0f, 0.0f);
		psExplosion->fLife = IOX_EXPLOSION_SECONDS;
		psExplosion->fLifeMax = IOX_EXPLOSION_SECONDS;
		psExplosion->fSize = IOX_EXPLOSION_SIZE;
		psExplosion->uiBirthColour = IOX_EXPLOSION_COLOUR;
		psExplosion->uiDeathColour = IOX_EXPLOSION_COLOUR;
	}
}


//////////////////////////////////////////////////////////////////////////
//
// Everything on by fSeconds; what has lived its life goes.
//
//////////////////////////////////////////////////////////////////////////
void CIOXEffects::Update(float32 fSeconds)
{
	Update(&masParticles, fSeconds);
	Update(&masExplosions, fSeconds);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXEffects::Update(CArrayIOXEffect* pasEffects, float32 fSeconds)
{
	size		i;
	SIOXEffect*	psEffect;

	i = 0;
	while (i < pasEffects->NumElements())
	{
		psEffect = pasEffects->Get(i);
		psEffect->sPosition.x += psEffect->sVelocity.x * fSeconds;
		psEffect->sPosition.y += psEffect->sVelocity.y * fSeconds;
		psEffect->sPosition.z += psEffect->sVelocity.z * fSeconds;
		psEffect->fLife -= fSeconds;
		if (psEffect->fLife <= 0.0f)
		{
			pasEffects->RemoveAt(i);
		}
		else
		{
			i++;
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
void CIOXEffects::Clear(void)
{
	masParticles.ReInit();
	masExplosions.ReInit();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
size CIOXEffects::NumParticles(void)
{
	return masParticles.NumElements();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXEffect* CIOXEffects::GetParticle(size uiIndex)
{
	return masParticles.Get(uiIndex);
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
size CIOXEffects::NumExplosions(void)
{
	return masExplosions.NumElements();
}


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
SIOXEffect* CIOXEffects::GetExplosion(size uiIndex)
{
	return masExplosions.Get(uiIndex);
}

