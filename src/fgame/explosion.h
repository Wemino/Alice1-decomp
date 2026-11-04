//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Standard explosion object that is spawned by other entites and not map designers.
// Explosion is used by many of the weapons for the blast effect, but is also used
// by the Exploder and MultiExploder triggers.  These triggers create one or more
// explosions each time they are activated.
//

#ifndef __EXPLOSION_H__
#define __EXPLOSION_H__

#include "trigger.h"

class Exploder : public Trigger {
private:
	int damage;

	void MakeExplosion( Event *ev );
	void SetDmg( Event *ev );

public:
	CLASS_PROTOTYPE( Exploder );

	Exploder();
	virtual void Archive( Archiver &arc );
};

inline void Exploder::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveInteger( &damage );
}

class MultiExploder : public Trigger {
protected:
	float explodewait;
	float explode_time;
	float duration;
	int   damage;
	float randomness;

	void MakeExplosion( Event *ev );
	void SetDmg( Event *ev );
	void SetDuration( Event *ev );
	void SetWait( Event *ev );
	void SetRandom( Event *ev );

public:
	CLASS_PROTOTYPE( MultiExploder );

	MultiExploder();
	virtual void Archive( Archiver &arc );
};

inline void MultiExploder::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveFloat( &explodewait );
	arc.ArchiveFloat( &explode_time );
	arc.ArchiveFloat( &duration );
	arc.ArchiveInteger( &damage );
	arc.ArchiveFloat( &randomness );
}

void CreateExplosion(
	Vector      pos,
	float       damage = 120,
	Entity     *inflictor = NULL,
	Entity     *attacker = NULL,
	Entity     *ignore = NULL,
	const char *explosionModel = NULL,
	float       scale = 1.0f );

class ExplodeObject : public MultiExploder {
private:
	Container<str> debrismodels;
	int            debrisamount;
	float          severity;

	void SetDebrisModel( Event *ev );
	void SetSeverity( Event *ev );
	void SetDebrisAmount( Event *ev );
	void MakeExplosion( Event *ev );

public:
	CLASS_PROTOTYPE( ExplodeObject );

	ExplodeObject();
	virtual void Archive( Archiver &arc );
};

inline void ExplodeObject::Archive( Archiver &arc ) {
	MultiExploder::Archive( arc );

	arc.ArchiveFloat( &severity );
	arc.ArchiveInteger( &debrisamount );
	debrismodels.Archive( arc );
}

#endif /* explosion.h */
