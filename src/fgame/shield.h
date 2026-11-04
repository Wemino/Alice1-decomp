//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
//

#ifndef __SHIELD_H__
#define __SHIELD_H__

#include "weapon.h"

class Shield : public Weapon {
private:
	float damage_reduction_percentage;

	float last_impact_time;

	void DamageReduction( Event *ev );

public:
	Shield();
	CLASS_PROTOTYPE( Shield );

	float        GetDamageReduction( void );
	void         Impact( void );
	virtual void Archive( Archiver &arc );
};

inline void Shield::Archive( Archiver &arc ) {
	Weapon::Archive( arc );

	arc.ArchiveFloat( &damage_reduction_percentage );
	arc.ArchiveFloat( &last_impact_time );
}

#endif // __SHIELD_H__
