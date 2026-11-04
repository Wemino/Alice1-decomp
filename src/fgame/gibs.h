//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Gibs - nuff said

#ifndef __GIBS_H__
#define __GIBS_H__

#include "g_local.h"
#include "mover.h"

#define NO_FINAL_PITCH  -1000

class Gib : public Mover {
private:
	int    sprayed;
	float  scale;
	Mover *blood;
	str    blood_splat_name;
	float  blood_splat_size;
	str    blood_spurt_name;
	float  final_pitch;
	float  next_bleed_time;
public:
	qboolean fadesplat;
	Gib();
	~Gib();
	Gib( str name, qboolean blood_trail, str bloodtrailname = "", str bloodspurtname = "", str bloodsplatname = "",
		float blood_splat_size = 8, float pitch = NO_FINAL_PITCH );
	void SetVelocity( float health );
	void SprayBlood( Vector start );
	void Throw( Event *ev );
	void Splat( Event *ev );
	void Stop( Event *ev );
	void Damage( Event *ev );
	CLASS_PROTOTYPE( Gib );

	void ClipGibVelocity( void );

	virtual void Archive( Archiver &arc );
};

inline void Gib::Archive( Archiver &arc ) {
	Mover::Archive( arc );

	arc.ArchiveBoolean( (qboolean *)&sprayed );
	arc.ArchiveFloat( &scale );
	arc.ArchiveObjectPointer( (Class **)&blood );
	arc.ArchiveString( &blood_splat_name );
	arc.ArchiveFloat( &blood_splat_size );
	arc.ArchiveString( &blood_spurt_name );
	arc.ArchiveFloat( &final_pitch );
	arc.ArchiveBoolean( &fadesplat );
	arc.ArchiveFloat( &next_bleed_time );
}

void CreateGibs(
	Entity     *ent,
	float       damage = -50,
	float       scale = 1.0f,
	int         num = 1,
	const char *modelname = NULL );

extern Event EV_ThrowGib;

#endif // gibs.h
