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
#ifndef __IOX_ENEMY_H__
#define __IOX_ENEMY_H__
#include "BaseLib/ArrayTemplate.h"
#include "BaseLib/Float4x4.h"
#include "IOXBullets.h"


#define IOX_ENEMY_EDGE		20.0f	//How far off the screen an enemy goes before it's gone.
#define IOX_ENEMY_RADIUS	10.0f	//Its size when it hits things: the 2003 game used 10 for all but the turret,
#define IOX_TURRET_RADIUS	11.9962f	//which hits the player with its mesh's bounding sphere.


//What there is to hit (EEnemyType).
enum EIOXEnemyType
{
	IOXET_Blade,
	IOXET_Bomber,
	IOXET_Slider,
	IOXET_Laser,
	IOXET_Rocket,
	IOXET_Turret,
	IOXET_Dragon,
	IOXET_Spinner,
	IOXET_PowerUp,
};


//What every enemy is (SEnemyInstance): its type, and where it is and how it's turned.  One that's been killed is gone,
//and is taken away when its kind next moves.
struct SIOXEnemy
{
	EIOXEnemyType	eType;
	SFloat4x4		sMatrix;
	bool			bGone;

	void			Init(EIOXEnemyType eType, SFloat32Vec3* psPosition);
	SFloat32Vec3	GetPosition(void);
	void			SetPosition(SFloat32Vec3* psPosition);
};


//A kind of enemy, all of them, as the game sees them: to move, to hit and to clear away.
class CIOXEnemies
{
public:
	virtual size		NumEnemies(void) = 0;
	virtual SIOXEnemy*	GetEnemy(size uiIndex) = 0;
	virtual void		Move(SIOXMove* psMove) = 0;
	virtual void		Clear(void) = 0;
};


//The enemies of one kind, M: each moves (MoveEnemy) unless it's gone, and is taken away if it's gone or has left the
//screen by more than GetEdge.
template<class M>
class CIOXEnemyArray : public CIOXEnemies
{
protected:
	CArrayTemplate<M>	masEnemies;

public:
	void		Init(void);
	void		Kill(void);

	size		NumEnemies(void) override;
	SIOXEnemy*	GetEnemy(size uiIndex) override;
	M*			Get(size uiIndex);
	void		Move(SIOXMove* psMove) override;
	void		Clear(void) override;

protected:
	M*				AddEnemy(EIOXEnemyType eType, SFloat32Vec3* psPosition);
	virtual void	MoveEnemy(M* psEnemy, SIOXMove* psMove) = 0;
	virtual float32	GetEdge(void);
};


//////////////////////////////////////////////////////////////////////////
//																		//
//																		//
//////////////////////////////////////////////////////////////////////////
template<class M> void			CIOXEnemyArray<M>::Init(void) { masEnemies.Init(); }
template<class M> void			CIOXEnemyArray<M>::Kill(void) { masEnemies.Kill(); }
template<class M> size			CIOXEnemyArray<M>::NumEnemies(void) { return masEnemies.NumElements(); }
template<class M> SIOXEnemy*	CIOXEnemyArray<M>::GetEnemy(size uiIndex) { return masEnemies.Get(uiIndex); }
template<class M> M*			CIOXEnemyArray<M>::Get(size uiIndex) { return masEnemies.Get(uiIndex); }
template<class M> void			CIOXEnemyArray<M>::Clear(void) { masEnemies.ReInit(); }
template<class M> float32		CIOXEnemyArray<M>::GetEdge(void) { return IOX_ENEMY_EDGE; }


//////////////////////////////////////////////////////////////////////////
//
//
//////////////////////////////////////////////////////////////////////////
template<class M>
void CIOXEnemyArray<M>::Move(SIOXMove* psMove)
{
	size			i;
	M*				psEnemy;
	SFloat32Vec3	sPosition;

	i = 0;
	while (i < masEnemies.NumElements())
	{
		psEnemy = masEnemies.Get(i);
		if (!psEnemy->bGone)
		{
			MoveEnemy(psEnemy, psMove);
		}
		sPosition = psEnemy->GetPosition();
		if (psEnemy->bGone || !psMove->sRect.Contains(&sPosition, GetEdge()))
		{
			masEnemies.RemoveAt(i);
		}
		else
		{
			i++;
		}
	}
}


//////////////////////////////////////////////////////////////////////////
//
// One more, at psPosition and not turned; the rest of it is the
// caller's to set.
//
//////////////////////////////////////////////////////////////////////////
template<class M>
M* CIOXEnemyArray<M>::AddEnemy(EIOXEnemyType eType, SFloat32Vec3* psPosition)
{
	M*	psEnemy;

	psEnemy = masEnemies.Add();
	psEnemy->Init(eType, psPosition);
	return psEnemy;
}


#endif // __IOX_ENEMY_H__

