//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Portals - surfaces that are mirrors or cameras

#include "g_local.h"
#include "bg_public.h"
#include "portal.h"

/*QUAKED portal_surface (1 0 1) (-8 -8 -8) (8 8 8)
The portal surface nearest this entity will show a view from the targeted portal_camera, or a mirror view if untargeted.
*/

Event EV_Portal_LocateCamera
	(
	"locatecamera",
	EV_DEFAULT,
	NULL,
	NULL,
	"Locates the camera position."
	);

/*QUAKED portal_camera (1 0 1) (-8 -8 -8) (8 8 8) slowrotate fastrotate
The target for a portal_surface.  You can set either angles or target another entity to determine the direction of view.
"roll" an angle modifier to orient the camera around the target vector;
*/

Event EV_Portal_Roll
	(
	"roll",
	EV_DEFAULT,
	"f",
	"roll",
	"Sets the portal camera's roll."
	);

void PortalSurface::Roll( Event *ev ) {
	float roll = ev->GetFloat( 1 );

	// skinNum holds the roll
	if ( roll < 0 ) {
		edict->s.skinNum = roll + 255;
	} else {
		edict->s.skinNum = roll * 0.5;
	}
}

CLASS_DECLARATION( Entity, PortalSurface, "portal_surface" ) {
	{ &EV_Portal_LocateCamera, &PortalSurface::LocateCamera },
	{ &EV_Portal_Roll, &PortalSurface::Roll },
	{ NULL, NULL }
};
void PortalSurface::LocateCamera( Event *ev ) {
	Entity *owner;
	Entity *target;
	Vector  dir;

	owner = G_FindTarget( NULL, Target() );

	if ( !owner ) {
		// No target, just a mirror
		VectorCopy( edict->s.origin, edict->s.origin2 );
		return;
	}

	// frame holds the rotate speed
	if ( owner->spawnflags & 1 ) {
		edict->s.frame = 25;
	} else if ( owner->spawnflags & 2 ) {
		edict->s.frame = 75;
	}

	// skinNum holds the rotate offset
	if ( owner->edict->s.skinNum && !edict->s.skinNum ) {
		edict->s.skinNum = owner->edict->s.skinNum;
	}

	VectorCopy( owner->origin, edict->s.origin2 );

	// see if the portal_camera has a target
	target = G_FindTarget( NULL, owner->Target() );

	if ( target ) {
		dir = target->origin - owner->origin;
		dir.normalize();
		setAngles( dir.toAngles() );
	} else {
		setAngles( owner->angles );
	}
}

PortalSurface::PortalSurface() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}

	VectorClear( edict->mins );
	VectorClear( edict->maxs );

	gi.linkentity( edict );

	edict->svflags = SVF_PORTAL | SVF_SENDPVS;
	edict->s.eType = ET_PORTAL;

	PostEvent( EV_Portal_LocateCamera, EV_POSTSPAWN );
}

void PortalCamera::Roll( Event *ev ) {
	float roll = ev->GetFloat( 1 );

	// skinNum holds the roll
	edict->s.skinNum = roll * 0.5;
}


CLASS_DECLARATION( Entity, PortalCamera, "portal_camera" ) {
	{ &EV_Portal_Roll, &PortalCamera::Roll },
	{ NULL, NULL }
};
PortalCamera::PortalCamera() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}

	VectorClear( edict->mins );
	VectorClear( edict->maxs );

	// No roll on the camera by default
	edict->s.skinNum = 0;

	gi.linkentity( edict );
}

