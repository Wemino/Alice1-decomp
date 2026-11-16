//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Health powerup
//

#include "health.h"
#include "sentient.h"
#include "player.h"

Event EV_Mana_Start
	(
	"mana_start",
	EV_DEFAULT,
	"f",
	"notused",
	"Causes the mana to start."
	);

Event EV_Mana_StartMorph
	(
	"mana_startmorph",
	EV_DEFAULT,
	"f",
	"notused",
	"Causes the mana to morph to next lower level."
	);

Event EV_Mana_EndMorph
	(
	"mana_endmorph",
	EV_DEFAULT,
	"f",
	"notused",
	"Causes the mana to morph to next lower level."
	);

Event EV_Mana_SetType
	(
	"mana_type",
	EV_DEFAULT,
	"s",
	"ManaType",
	"Sets the level of this mana."
	);

Event EV_Mana_SetStatic
	(
	"mana_static",
	EV_DEFAULT,
	NULL,
	NULL,
	"Sets whether this mana is static or not."
	);

Event EV_Mana_ManaOnly
	(
	"mana_only",
	EV_DEFAULT,
	NULL,
	NULL,
	"Sets this item to only boost mana."
	);

void Mana::SetTypeEvent( Event *ev ) {
	str type;

	type = ev->GetString( 1 );

	if ( !Q_stricmp( type.c_str(), "Super" ) ) {
		mana_size = 4;
	} else if ( !Q_stricmp( type.c_str(), "Large" ) ) {
		mana_size = 3;
	} else if ( !Q_stricmp( type.c_str(), "Medium" ) ) {
		mana_size = 2;
	} else if ( !Q_stricmp( type.c_str(), "Small" ) ) {
		mana_size = 1;
	}
}

void Mana::PickupMana( Event *ev ) {
	Entity *other;
	Player *player;
	int     mana_full;
	int     health_full;

	other = ev->GetEntity( 1 );
	if ( other && other->client ) {
		player = (Player *)other;
		mana_full = ( player->GetMana() >= player->GetMaxMana() );
		health_full = ( other->health >= other->max_health );

		if ( mana_only ) {
			if ( mana_full ) {
				return;
			}
		}

		if ( !mana_only ) {
			if ( mana_full && health_full ) {
				return;
			}
		}

		if ( ItemPickup( other, qfalse ) ) {
			CancelEventsOfType( EV_Mana_StartMorph );

			if ( !mana_only ) {
				other->health += amount;
				if ( other->health > other->max_health ) {
					other->health = other->max_health;
				}
			}

			player->AddMana( amount );
		}
	}
}

void Mana::MorphEndEvent( Event *ev ) {
	str   model;
	float time;

	time = 10;
	if ( mana_size == 4 ) {
		model = "w_me_large.tik";
		time = 10;
	} else if ( mana_size == 3 ) {
		model = "w_me_medium.tik";
		time = 20;
	} else if ( mana_size == 2 ) {
		model = "w_me_small.tik";
		time = 40;
	} else if ( mana_size == 1 ) {
		PostEvent( EV_Remove, 0 );
		return;
	}

	setModel( model.c_str() );
	CancelEventsOfType( EV_ProcessInitCommands );
	ProcessInitCommands( edict->s.modelindex );
	RandomAnimate( "idle" );
	PostEvent( EV_Mana_StartMorph, time );
}

void Health::PickupHealth( Event *ev ) {
	Sentient *sen;
	Entity   *other;

	other = ev->GetEntity( 1 );
	if ( !other || !other->isSubclassOf( Sentient ) ) {
		return;
	}

	sen = (Sentient *)other;

	if ( sen->health >= sen->max_health )
		return;

	if ( !ItemPickup( other, qfalse ) ) {
		return;
	}

	sen->health += amount;

	if ( sen->health > sen->max_health ) {
		sen->health = sen->max_health;
	}

	// If we are on fire stop it

	sen->ProcessEvent( EV_Sentient_StopOnFire );
}

CLASS_DECLARATION( Item, Mana, "Mana" ) {
	{ &EV_Item_Pickup, &Mana::PickupMana },
	{ &EV_Mana_SetType, &Mana::SetTypeEvent },
	{ &EV_Mana_Start, &Mana::Start },
	{ &EV_Mana_StartMorph, &Mana::MorphStartEvent },
	{ &EV_Mana_EndMorph, &Mana::MorphEndEvent },
	{ &EV_Mana_SetStatic, &Mana::SetStatic },
	{ &EV_Mana_ManaOnly, &Mana::ManaOnly },
	{ NULL, NULL }
};
Mana::Mana() {
	altarDetach();
	mana_size = 0;
	decays = qfalse;
	mana_only = qfalse;
	PostEvent( EV_Mana_Start, EV_POSTSPAWN );
}

void Mana::Archive( Archiver &arc ) {
	Item::Archive( arc );
	arc.ArchiveInteger( &mana_size );
	arc.ArchiveBoolean( &mana_only );
	arc.ArchiveBoolean( &decays );
}

Mana::Mana( qboolean decay ) {
	altarDetach();
	mana_size = 0;
	decays = decay;
	mana_only = qfalse;
	PostEvent( EV_Mana_Start, 0 );
}

void Mana::Start( Event *ev ) {
	float time;

	time = 10;
	if ( mana_size == 4 ) {
		time = 5;
	} else if ( mana_size == 3 ) {
		time = 10;
	} else if ( mana_size == 2 ) {
		time = 20;
	} else if ( mana_size == 1 ) {
		time = 40;
	}

	if ( decays ) {
		PostEvent( EV_Mana_StartMorph, time );
	} else {
		RandomAnimate( "idle" );
	}
}

void Mana::SetStatic( Event *ev ) {
	decays = qtrue;
	RandomAnimate( "idle" );
	CancelEventsOfType( EV_Mana_StartMorph );
	CancelEventsOfType( EV_Mana_EndMorph );
	CancelEventsOfType( EV_Mana_Start );
}

void Mana::ManaOnly( Event *ev ) {
	mana_only = qtrue;
}

void Mana::MorphStartEvent( Event *ev ) {
	RandomAnimate( "morph", EV_Mana_EndMorph );
}


CLASS_DECLARATION( Item, Health, "health_020" ) {
	{ &EV_Item_Pickup, &Health::PickupHealth },
	{ NULL, NULL }
};
Health::Health() {
	altarDetach();
	if ( DM_FLAG( DF_NO_HEALTH ) ) {
		PostEvent( EV_Remove, EV_REMOVE );
		return;
	}

	setAmount( 20 );
}

