//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Standard armor that prevents a percentage of damage per hit.
//

#include "g_local.h"
#include "armor.h"
#include "sentient.h"

CLASS_DECLARATION( Item, Armor, NULL ) {
	{ NULL, NULL }
};
Armor::Armor() {
	if ( LoadingSavegame ) {
		// no need to proceed if loading a game
		return;
	}

	if ( DM_FLAG( DF_NO_ARMOR ) ) {
		PostEvent( EV_Remove, EV_REMOVE );
		return;
	}

	setAmount( 0 );
}

void Armor::Setup( const char *model, int amount ) {
	assert( model );
	setModel( model );
	setAmount( amount );
}

void Armor::Add( int num ) {
	// Armor never adds, it only replaces
	amount = num;
	if ( amount >= MaxAmount() ) {
		amount = MaxAmount();
	}
}

qboolean Armor::Pickupable( Entity *other ) {
	if ( !other->isSubclassOf( Sentient ) ) {
		return qfalse;
	} else {
		Sentient *sent;
		Item     *item;

		sent = (Sentient *)other;
		item = sent->FindItem( getName() );

		// If our armor is > than our current armor or armor has no value, then leave it alone.
		if ( item && ( ( item->getAmount() >= this->getAmount() ) || !this->getAmount() ) ) {
			return qfalse;
		}
	}

	return qtrue;
}

