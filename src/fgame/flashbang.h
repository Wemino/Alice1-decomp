//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Flashbang weapon

#ifndef __FLASHBANG_H__
#define __FLASHBANG_H__

#include "weapon.h"
#include "weaputils.h"

class Flashbang : public Weapon {
public:
	Flashbang();
	virtual void SpecialFireProjectile( Vector pos, Vector forward, Vector right, Vector up, Entity *owner, str projectileModel, float charge_fraction );
	CLASS_PROTOTYPE( Flashbang );
};

class FlashbangProjectile : public Projectile {
private:
	float stunRadius;
	float stunTime;

public:
	FlashbangProjectile();
	void StunTime( Event *ev );
	void StunRadius( Event *ev );

	CLASS_PROTOTYPE( FlashbangProjectile );

	virtual void Archive( Archiver &arc );
	virtual void Explode( Event *ev );
};

inline void FlashbangProjectile::Archive( Archiver &arc ) {
	Projectile::Archive( arc );

	arc.ArchiveFloat( &stunRadius );
	arc.ArchiveFloat( &stunTime );
}

#endif // __FLASHBANG_H__
