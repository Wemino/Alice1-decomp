//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// FAKK Shields

#include "shield.h"

Event EV_Shield_DamageReduction
	(
	"damage_reduction",
	EV_CHEAT,
	"f",
	"percent",
	"Set the percentage to reduce the amount of damage a sentient takes."
	);

CLASS_DECLARATION( Weapon, Shield, NULL ) {
	{ &EV_Shield_DamageReduction, &Shield::DamageReduction },
	{ NULL, NULL }
};
Shield::Shield() {
	damage_reduction_percentage = 0.5f;
	last_impact_time = 0;
}

void Shield::DamageReduction( Event *ev ) {
	damage_reduction_percentage = ev->GetFloat( 1 );
}

float Shield::GetDamageReduction( void ) {
	return damage_reduction_percentage;
}

void Shield::Impact( void ) {
	if ( last_impact_time + 0.25 <= level.time ) {
		RandomAnimate( "impact", NULL );
		last_impact_time = level.time;
	}
}

