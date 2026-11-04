//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Flashbang weapon

#include "flashbang.h"
#include "g_phys.h"
#include "worldspawn.h"

Event EV_FlashbangProjectile_StunTime
	(
	"stuntime",
	EV_DEFAULT,
	"f",
	"time",
	"Amount of time to stun the target"
	);

Event EV_FlashbangProjectile_StunRadius
	(
	"stunradius",
	EV_DEFAULT,
	"f",
	"radius",
	"Radius of the stun effect"
	);

FlashbangProjectile::FlashbangProjectile() {
}

void FlashbangProjectile::StunTime( Event *ev ) {
	stunTime = ev->GetFloat( 1 );
}

void FlashbangProjectile::StunRadius( Event *ev ) {
	stunRadius = ev->GetFloat( 1 );
}

void FlashbangProjectile::Explode( Event *ev ) {
	Entity *owner;

	// Get the owner of this projectile
	owner = G_GetEntity( this->owner );

	// If the owner's not here, make the world the owner
	if ( !owner )
		owner = world;

	// When a flashbang explodes, it whites the screen and does some damage
	if ( explosionmodel.length() ) {
		ExplosionAttack( origin, owner, explosionmodel, Vector( 0, 0, 0 ), NULL );
		StunAttack( origin, owner, this, this->stunRadius, this->stunTime, NULL );
	}

	PostEvent( EV_Remove, 0 );
}

CLASS_DECLARATION( Projectile, FlashbangProjectile, NULL ) {
	{ &EV_FlashbangProjectile_StunTime, &FlashbangProjectile::StunTime },
	{ &EV_FlashbangProjectile_StunRadius, &FlashbangProjectile::StunRadius },
	{ NULL, NULL }
};

CLASS_DECLARATION( Weapon, Flashbang, NULL ) {
	{ NULL, NULL }
};
Flashbang::Flashbang() {
}

void Flashbang::SpecialFireProjectile( Vector pos, Vector forward, Vector right, Vector up, Entity *owner, str projectileModel, float charge_fraction ) {
	FlashbangProjectile *fb;
	Event               *ev;
	trace_t              trace;

	fb = new FlashbangProjectile;
	fb->setModel( projectileModel );
	fb->CancelEventsOfType( EV_ProcessInitCommands );
	fb->ProcessInitCommands( fb->edict->s.modelindex );
	fb->setMoveType( MOVETYPE_NONE );

	fb->owner = owner->entnum;
	fb->edict->ownerNum = owner->entnum;

	// Explode the flashbang after it's life expires
	ev = new Event( EV_Projectile_Explode );
	fb->PostEvent( ev, fb->life );

	// Spawn a flashbang at the player's feet.
	Vector org = owner->origin + Vector( 0, 0, 32 );
	Vector end = org + ( forward * 32 );
	trace = G_Trace( org, vec_zero, vec_zero, end, owner, MASK_SOLID, qfalse, "Flashbang::SpecialFireProjectile" );

	fb->setOrigin( trace.endpos );
	fb->setAngles( Vector( 0, owner->angles[YAW] + 180, 0 ) );
	fb->droptofloor( 64 );
	fb->RandomAnimate( "idle" );
}

