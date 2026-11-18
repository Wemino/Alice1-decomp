//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class for respawnable, carryable objects.
//

#include "g_local.h"
#include "item.h"
#include "sentient.h"
#include "inventoryitem.h"
#include "worldspawn.h"
#include "g_phys.h"

Event EV_Item_AltarDetach
	(
	"altardetach",
	EV_DEFAULT,
	NULL,
	NULL,
	"detach glowy altar thing"
	);

Event EV_Item_AltarAttach
	(
	"altarattach",
	EV_DEFAULT,
	NULL,
	NULL,
	"attach glowy altar thing"
	);

Event EV_Item_Pickup
	(
	"item_pickup",
	EV_DEFAULT,
	"e",
	"item",
	"Pickup the specified item."
	);

Event EV_Item_DropToFloor
	(
	"item_droptofloor",
	EV_DEFAULT,
	NULL,
	NULL,
	"Drops the item to the ground."
	);

Event EV_Item_Respawn
	(
	"respawn",
	EV_DEFAULT,
	NULL,
	NULL,
	"Respawns the item."
	);

Event EV_Item_SetRespawn
	(
	"set_respawn",
	EV_DEFAULT,
	"i",
	"respawn",
	"Turns respawn on or off."
	);

Event EV_Item_SetRespawnTime
	(
	"set_respawn_time",
	EV_DEFAULT,
	"f",
	"respawn_time",
	"Sets the respawn time."
	);

Event EV_Item_SetAmount
	(
	"amount",
	EV_DEFAULT,
	"i",
	"amount",
	"Sets the amount of the item."
	);

Event EV_Item_SetMaxAmount
	(
	"maxamount",
	EV_DEFAULT,
	"i",
	"max_amount",
	"Sets the max amount of the item."
	);

Event EV_Item_SetItemName
	(
	"name",
	EV_DEFAULT,
	"s",
	"item_name",
	"Sets the item name."
	);

Event EV_Item_RespawnSound
	(
	"respawnsound",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turns on the respawn sound for this item."
	);

Event EV_Item_DialogNeeded
	(
	"dialogneeded",
	EV_DEFAULT,
	"s",
	"dialog_needed",
	"Sets the dialog needed string."
	);

Event EV_Item_NoRemove
	(
	"no_remove",
	EV_DEFAULT,
	NULL,
	NULL,
	"Makes it so the item is not removed from the world when it is picked up."
	);

Event EV_Item_RespawnDone
	(
	"respawn_done",
	EV_DEFAULT,
	NULL,
	NULL,
	"Called when the item respawn is done."
	);

Event EV_Item_PickupDone
	(
	"pickup_done",
	EV_DEFAULT,
	NULL,
	NULL,
	"Called when the item pickup is done."
	);

Event EV_Item_SetPickupThread
	(
	"pickup_thread",
	EV_DEFAULT,
	"s",
	"labelName",
	"A thread that is called when an item is picked up."
	);

Event EV_Item_CoolItem
	(
	"coolitem",
	EV_DEFAULT,
	"SS",
	"dialog anim_to_play",
	"Specify that this is a cool item when we pick it up for the first time.\nIf dialog is specified, than the dialog will be played during the pickup.\nIf anim_to_play is specified, than the specified anim will be played after\nthe initial cinematic."
	);

Event EV_Item_ForceCoolItem
	(
	"forcecoolitem",
	EV_DEFAULT,
	"SS",
	"dialog anim_to_play",
	"Specify that this is a cool item when we pick it up regardless of whether or not we have it.\nIf dialog is specified, than the dialog will be played during the pickup.\nIf anim_to_play is specified, than the specified anim will be played after\nthe initial cinematic."
	);

int Item::GetItemIndex( void ) {
	return item_index;
}

void Item::altarDetach( void ) {
	if ( altar_ent ) {
		altar_ent->ProcessEvent( EV_Detach );
		altar_ent->ProcessEvent( EV_Remove );
		altar_ent = NULL;
	}
	altar_detached = qtrue;
}

void Item::altarDetach( Event *ev ) {
	if ( altar_ent ) {
		altar_ent->ProcessEvent( EV_Detach );
		altar_ent->ProcessEvent( EV_Remove );
		altar_ent = NULL;
	}
	altar_detached = qtrue;
}

void Item::altarAttach( Event *ev ) {
	if ( altar_ent ) {
		altarDetach();
	}
	altar_detached = qfalse;

	if ( origin.length() != 0 ) {
		altar_ent = new Animate;
		altar_ent->setModel( "altar_pickup.tik" );
		altar_ent->setOrigin( origin );
	}
}

Item::Item() {
	str fullname;

	if ( LoadingSavegame ) {
		return;
	}

	altar_ent = NULL;
	altar_detached = qfalse;

	setSolidType( SOLID_NOT );

	// Set default respawn behavior
	// Derived classes should use setRespawn
	// if they want to override the default behavior
	setRespawn( deathmatch->integer ? qtrue : qfalse );
	setRespawnTime( 20 );

	//
	// we want the bounds of this model auto-rotated
	//
	flags |= FL_ROTATEDBOUNDS;

	//
	// set a minimum mins and maxs for the model
	//
	if ( size.length() < 10 ) {
		mins = "-10 -10 0";
		maxs = "10 10 20";
	}

	//
	// reset the mins and maxs to pickup the FL_ROTATEDBOUNDS flag
	//
	setSize( mins, maxs );

	if ( !LoadingSavegame ) {
		// Items can't be immediately dropped to floor, because they might
		// be on an entity that hasn't spawned yet.
		PostEvent( EV_Item_DropToFloor, EV_POSTSPAWN );
	}

	respondto = TRIGGER_PLAYERS;

	// items should collide with everything that the player does
	edict->clipmask = MASK_PLAYERSOLID;

	item_index = 0;
	maximum_amount = 1;
	playrespawn = qfalse;

	// this is an item entity
	edict->s.eType = ET_ITEM;

	amount = 1;
	no_remove = qfalse;
	setName( "Unknown Item" );

	look_at_me = qtrue;
	coolitem = qfalse;
	coolitemforced = qfalse;

	has_been_looked_at = qfalse;
}

Item::~Item() {
	if ( altar_ent ) {
		Event *ev;

		ev = new Event( EV_Anim );
		ev->AddString( "down" );
		altar_ent->PostEvent( ev, 1.0f );
		altar_ent = NULL;
	}

	if ( owner ) {
		owner->RemoveItem( this );
		owner = NULL;
	}
}

CLASS_DECLARATION( Trigger, Item, NULL ) {
	{ &EV_Trigger_Effect, &Item::ItemTouch },
	{ &EV_Item_DropToFloor, &Item::DropToFloor },
	{ &EV_Item_Respawn, &Item::Respawn },
	{ &EV_Item_SetAmount, &Item::SetAmountEvent },
	{ &EV_Item_SetMaxAmount, &Item::SetMaxAmount },
	{ &EV_Item_SetItemName, &Item::SetItemName },
	{ &EV_Item_Pickup, &Item::Pickup },
	{ &EV_Use, &Item::TriggerStuff },
	{ &EV_Item_RespawnSound, &Item::RespawnSound },
	{ &EV_Item_DialogNeeded, &Item::DialogNeeded },
	{ &EV_Item_NoRemove, &Item::SetNoRemove },
	{ &EV_Item_RespawnDone, &Item::RespawnDone },
	{ &EV_Item_PickupDone, &Item::PickupDone },
	{ &EV_Item_SetRespawn, &Item::setRespawn },
	{ &EV_Item_SetRespawnTime, &Item::setRespawnTime },
	{ &EV_Item_SetPickupThread, &Item::SetPickupThread },
	{ &EV_Item_CoolItem, &Item::CoolItemEvent },
	{ &EV_Item_ForceCoolItem, &Item::ForceCoolItemEvent },
	{ &EV_Stop, &Item::Landed },
	{ &EV_SetAngle, &Item::SetAngleEvent },
	{ &EV_Item_AltarDetach, &Item::altarDetach },
	{ &EV_Item_AltarAttach, &Item::altarAttach },
	{ NULL, NULL }
};
void Item::SetNoRemove( Event *ev ) {
	no_remove = qtrue;
}

/*
============
PlaceItem

Puts an item back in the world
============
*/
void Item::PlaceItem( void ) {
	setSolidType( SOLID_TRIGGER );
	setMoveType( MOVETYPE_TOSS );
	showModel();

	groundentity = NULL;
	lastgroundentity = NULL;
}

/*
============
DropToFloor

plants the object on the floor
============
*/
void Item::DropToFloor( Event *ev ) {
	Vector save;

	PlaceItem();

	addOrigin( "0 0 1" );

	save = origin;
	if ( !droptofloor( 8192 ) ) {
		gi.DPrintf( "%s (%d) stuck in world at '%5.1f %5.1f %5.1f'\n",
			getClassID(), entnum, origin.x, origin.y, origin.z );
		setOrigin( save );
	}
	setMoveType( MOVETYPE_NONE );

	if ( !altar_detached ) {
		if ( altar_ent ) {
			if ( origin.length() != 0 ) {
				altar_ent->setOrigin( origin );
			} else {
				altar_ent->ProcessEvent( EV_Remove );
				altar_ent = NULL;
			}
		} else if ( origin.length() != 0 ) {
			altar_ent = new Animate;
			altar_ent->setModel( "altar_pickup.tik" );
			altar_ent->setOrigin( origin );
		}
	}
}

qboolean Item::Drop( void ) {
	if ( !owner ) {
		return qfalse;
	}

	setOrigin( owner->origin + "0 0 40" );

	// drop the item
	PlaceItem();
	velocity = owner->velocity * 0.5 + Vector( G_CRandom( 50 ), G_CRandom( 50 ), 100 );
	setAngles( owner->angles );
	avelocity = Vector( 0, G_CRandom( 360 ), 0 );

	trigger_time = level.time + 1;

	if ( owner->isClient() ) {
		spawnflags |= DROPPED_PLAYER_ITEM;
	} else {
		spawnflags |= DROPPED_ITEM;
	}

	// Remove this from the owner's item list
	owner->RemoveItem( this );
	owner = NULL;

	return qtrue;
}

void Item::ItemTouch( Event *ev ) {
	Entity *other;
	Event  *e;

	if ( owner ) {
		// Don't respond to trigger events after item is picked up.
		// we really don't need to see this.
		//gi.DPrintf( "%s with targetname of %s was triggered unexpectedly.\n", getClassID(), TargetName() );
		return;
	}

	other = ev->GetEntity( 1 );

	e = new Event( EV_Item_Pickup );
	e->AddEntity( other );
	ProcessEvent( e );
}

void Item::SetOwner( Sentient *ent ) {
	assert( ent );
	if ( !ent ) {
		// return to avoid any buggy behaviour
		return;
	}

	owner = ent;
	setRespawn( qfalse );

	setSolidType( SOLID_NOT );
	hideModel();
	CancelEventsOfType( EV_Touch );
	CancelEventsOfType( EV_Item_DropToFloor );
	CancelEventsOfType( EV_Remove );
//	ItemPickup( ent );
}

Sentient *Item::GetOwner( void ) {
	return owner;
}

Item *Item::ItemPickup( Entity *other, qboolean add_to_inventory ) {
	Sentient *sent;
	Item     *item = NULL;
	str       realname;

	if ( !Pickupable( other ) ) {
		return NULL;
	}

	sent = (Sentient *)other;

	if ( add_to_inventory ) {
		sent->gunoffset = origin;
		item = sent->giveItem( model, getAmount() );

		if ( !item )
			return NULL;
	} else {
		item = this;
	}

	//
	// make sure to copy over the coolness factor :)
	//
	item->coolitem = coolitem;
	item->cool_dialog = cool_dialog;
	item->cool_anim = cool_anim;
	item->coolitemforced = coolitemforced;

	//
	// let our sent know they received it
	// we put this here so we can transfer information from the original item we picked up
	//
	sent->ReceivedItem( item );

	realname = GetRandomAlias( "snd_pickup" );
	if ( !altar_detached && ( realname.length() > 1 ) )
		sent->Sound( realname, CHAN_ITEM );

	if ( !Removable() ) {
		// leave the item for others to pickup
		return item;
	}

	look_at_me = qfalse;

	CancelEventsOfType( EV_Item_DropToFloor );
	CancelEventsOfType( EV_Item_Respawn );
	CancelEventsOfType( EV_FadeOut );

	setSolidType( SOLID_NOT );

	if ( HasAnim( "pickup" ) )
		RandomAnimate( "pickup", EV_Item_PickupDone );
	else {
		if ( !no_remove ) {
			hideModel();

			if ( !Respawnable() )
				PostEvent( EV_Remove, FRAMETIME );
		}
	}

	if ( Respawnable() )
		PostEvent( EV_Item_Respawn, RespawnTime() );

	// fire off any pickup_thread's
	if ( pickup_thread.length() ) {
		if ( !pickup_thread.cmp( "dice_cat" ) ) {
			level.playerfrozen = qtrue;
		}
		ExecuteThread( pickup_thread );
	}

	if ( item && DM_FLAG( DF_INSTANT_ITEMS ) ) {
		Event *ev;

		ev = new Event( EV_InventoryItem_Use );
		ev->AddEntity( other );

		item->ProcessEvent( ev );
	}

	return item;
}

void Item::Respawn( Event *ev ) {
	showModel();

	// allow it to be touched again
	setSolidType( SOLID_TRIGGER );

	// play respawn sound
	if ( playrespawn ) {
		Sound( "snd_itemspawn" );
	}

	setOrigin();

	if ( HasAnim( "respawn" ) )
		RandomAnimate( "respawn", EV_Item_RespawnDone );

	look_at_me = qtrue;
	has_been_looked_at = qfalse;
}

void Item::setRespawn( Event *ev ) {
	if ( ev->NumArgs() < 1 )
		return;

	setRespawn( (qboolean)ev->GetInteger( 1 ) );
}

void Item::setRespawnTime( Event *ev ) {
	if ( ev->NumArgs() < 1 )
		return;

	setRespawnTime( ev->GetFloat( 1 ) );
}

void Item::RespawnDone( Event *ev ) {
	RandomAnimate( "idle" );
}

void Item::PickupDone( Event *ev ) {
	if ( !no_remove ) {
		hideModel();

		if ( !Respawnable() )
			PostEvent( EV_Remove, FRAMETIME );
	} else {
		if ( HasAnim( "pickup_idle" ) )
			RandomAnimate( "pickup_idle" );
		else
			RandomAnimate( "pickup" );
	}
}

void Item::setRespawn( qboolean flag ) {
	respawnable = flag;
}

qboolean Item::Respawnable( void ) {
	return respawnable;
}

void Item::setRespawnTime( float time ) {
	respawntime = time;
}

float Item::RespawnTime( void ) {
	return respawntime;
}

int Item::getAmount( void ) {
	return amount;
}

int Item::MaxAmount( void ) {
	return maximum_amount;
}

qboolean Item::Pickupable( Entity *other ) {
	if ( !other->isSubclassOf( Sentient ) ) {
		return qfalse;
	} else {
		Sentient *sent;
		Item     *item;

		sent = (Sentient *)other;

		item = sent->FindItem( getName() );

		if ( item && ( item->getAmount() >= item->MaxAmount() ) ) {
			return qfalse;
		}

		// If deathmatch and already in a powerup, don't pickup anymore when DF_INSTANT_ITEMS is on
		if ( DM_FLAG( DF_INSTANT_ITEMS ) &&
			this->isSubclassOf( InventoryItem ) &&
			sent->PowerupActive() ) {
			return qfalse;
		}
	}
	return qtrue;
}

void Item::Pickup( Event *ev ) {
	ItemPickup( ev->GetEntity( 1 ) );
}

void Item::setName( const char *i ) {
	item_name = i;
	item_index = gi.itemindex( i );
	Q_strncpyz( edict->entname, i, sizeof( edict->entname ) );
}

str Item::getName( void ) {
	return item_name;
}

int Item::getIndex( void ) {
	return item_index;
}

void Item::setAmount( int startamount ) {
	amount = startamount;
	if ( amount >= MaxAmount() ) {
		SetMax( amount );
	}
}

void Item::SetMax( int maxamount ) {
	maximum_amount = maxamount;
}

void Item::SetAmountEvent( Event *ev ) {
	setAmount( ev->GetInteger( 1 ) );
}

void Item::SetMaxAmount( Event *ev ) {
	SetMax( ev->GetInteger( 1 ) );
}

void Item::SetItemName( Event *ev ) {
	setName( ev->GetString( 1 ) );
}

void Item::Add( int num ) {
	amount += num;
	if ( amount >= MaxAmount() )
		amount = MaxAmount();
}

void Item::Remove( int num ) {
	amount -= num;
	if ( amount < 0 )
		amount = 0;
}

qboolean Item::Use( int num ) {
	if ( num > amount ) {
		return qfalse;
	}

	amount -= num;
	return qtrue;
}

qboolean Item::Removable( void ) {
	return qtrue;
}

void Item::RespawnSound( Event *ev ) {
	playrespawn = qtrue;
}

bool Item::allowDeadTime( void ) {
	return false;
}

void Item::DialogNeeded( Event *ev ) {
	//
	// if this item is needed for a trigger, play this dialog
	//
	dialog_needed = ev->GetString( 1 );
}

str Item::GetDialogNeeded( void ) {
	return dialog_needed;
}

//
// once item has landed on the floor, go to movetype none
//
void Item::Landed( Event *ev ) {
	if ( groundentity && ( groundentity->entity != world ) ) {
		warning( "Item::Landed", "Item %d has landed on an entity that might move\n", entnum );
	}
	setMoveType( MOVETYPE_NONE );
}

void Item::SetPickupThread( Event *ev ) {
	pickup_thread = ev->GetString( 1 );
}

void Item::SetCoolItem( qboolean cool, str &dialog, str &anim ) {
	coolitem = cool;
	cool_dialog = dialog;
	if ( cool_dialog.length() ) {
		CacheResource( cool_dialog, this );
	}

	CacheResource( "models/fx_coolitem.tik", this );
	CacheResource( "models/fx_coolitem_reverse.tik", this );

	cool_anim = anim;
}

void Item::CoolItemEvent( Event *ev ) {
	qboolean cool;
	str      dialog, anim;

	cool = qtrue;
	if ( ev->NumArgs() > 0 ) {
		dialog = ev->GetString( 1 );
	}
	if ( ev->NumArgs() > 1 ) {
		anim = ev->GetString( 2 );
	}
	SetCoolItem( cool, dialog, anim );
}

void Item::ForceCoolItemEvent( Event *ev ) {
	coolitemforced = qtrue;
	CoolItemEvent( ev );
}

qboolean Item::IsItemCool( str *dialog, str *anim, qboolean *forced ) {
	*dialog = cool_dialog;
	*anim = cool_anim;
	*forced = coolitemforced;
	return coolitem;
}

