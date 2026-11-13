//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Decal entities

#include "g_local.h"
#include "bg_public.h"
#include "level.h"
#include "decals.h"

Decal::Decal() {
	edict->s.eType = ET_DECAL;
	edict->s.modelindex = 1; // must be non-zero
	edict->s.attach_use_angles = qfalse;
	allow_deadtime = false;
	PostEvent( EV_Remove, FRAMETIME );
}

CLASS_DECLARATION( Entity, Decal, NULL ) {
	{ NULL, NULL }
};
void Decal::setDirection( Vector dir ) {
	edict->s.surfaces[0] = DirToByte( dir );
}

void Decal::setShader( str decal_shader ) {
	str temp_shader;

	shader = decal_shader;
	edict->s.tag_num = gi.imageindex( shader.c_str() );

	temp_shader = shader + ".spr";
	CacheResource( temp_shader, this );
}

void Decal::setOrientation( str deg ) {
	Vector ang;

	if ( !deg.icmp( "random" ) )
		ang[2] = random() * 360;
	else
		ang[2] = atof( deg );

	setAngles( ang );
}

void Decal::setRadius( float rad ) {
	edict->s.scale = rad;
}

