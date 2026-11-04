//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Crossbow projectile

#ifndef __CROSSBOW_H__
#define __CROSSBOW_H__

#include "weapon.h"
#include "weaputils.h"

class CrossbowProjectile : public Projectile {
public:
	CrossbowProjectile();
	CLASS_PROTOTYPE( CrossbowProjectile );

	virtual void Explode( Event *ev );
	virtual void DoDecal( void );
};

#endif // __CROSSBOW_H__
