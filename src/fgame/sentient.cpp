//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class of entity that can carry other entities, and use weapons.
//

#include "sentient.h"
#include "weapon.h"
#include "player.h"
#include "ammo.h"
#include "armor.h"
#include "inventoryitem.h"
#include "worldspawn.h"
#include "g_spawn.h"
#include "g_phys.h"
#include "decals.h"
#include "weaputils.h"
#include "actor.h"
#include "globalcmd.h"

// FIXME
// remove this when actor gets checked back in
Event EV_Sentient_UselessCheck
	(
	"getridofthis",
	EV_DEFAULT,
	"",
	"",
	""
	);

Event EV_Sentient_Attack
	(
	"fire",
	EV_DEFAULT,
	"s",
	"hand",
	"Fires the weapon in the specified hand."
	);

Event EV_Sentient_StopFire
	(
	"stopfire",
	EV_DEFAULT,
	"s",
	"hand",
	"Stops the firing of the weapon in the specified hand."
	);

Event EV_Sentient_Charge
	(
	"charge",
	EV_DEFAULT,
	"s",
	"hand",
	"Starts the charging of the weapon in the specified hand"
	);

Event EV_Sentient_ReleaseAttack
	(
	"releasefire",
	EV_DEFAULT,
	"f",
	"fireholdtime",
	"Releases the attack in the time specified."
	);

Event EV_Sentient_GiveWeapon
	(
	"weapon",
	EV_DEFAULT,
	"s",
	"weapon_modelname",
	"Gives the sentient the weapon specified."
	);

Event EV_Sentient_Take
	(
	"take",
	EV_DEFAULT,
	"s",
	"item_name",
	"Takes away the specified item from the sentient."
	);

Event EV_Sentient_GiveAmmo
	(
	"ammo",
	EV_DEFAULT,
	"si",
	"type amount",
	"Gives the sentient some ammo."
	);

Event EV_Sentient_GiveArmor
	(
	"armor",
	EV_DEFAULT,
	"si",
	"type amount",
	"Gives the sentient some armor."
	);

Event EV_Sentient_GiveItem
	(
	"item",
	EV_DEFAULT,
	"si",
	"type amount",
	"Gives the sentient the specified amount of the specified item."
	);

Event EV_Sentient_GiveTargetname
	(
	"give",
	EV_DEFAULT,
	"s",
	"name",
	"Gives the sentient the targeted item."
	);

Event EV_Sentient_GiveHealth
	(
	"health",
	EV_CHEAT,
	"f",
	"health",
	"Gives the sentient the specified amount health."
	);

Event EV_Sentient_SetBloodModel
	(
	"bloodmodel",
	EV_DEFAULT,
	"s",
	"bloodModel",
	"set the model to be used when showing blood"
	);

Event EV_Sentient_TurnOffShadow
	(
	"noshadow",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turns off the shadow for this sentient."
	);

Event EV_Sentient_TurnOnShadow
	(
	"shadow",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turns on the shadow for this sentient."
	);

Event EV_Sentient_AddImmunity
	(
	"immune",
	EV_DEFAULT,
	"sSSSSS",
	"immune_string1 immune_string2 immune_string3 immune_string4 immune_string5 immune_string6",
	"Adds to the immunity list for this sentient."
	);

Event EV_Sentient_RemoveImmunity
	(
	"removeimmune",
	EV_DEFAULT,
	"sSSSSS",
	"immune_string1 immune_string2 immune_string3 immune_string4 immune_string5 immune_string6",
	"Removes from the immunity list for this sentient."
	);

Event EV_Sentient_UpdateOffsetColor
	(
	"updateoffsetcolor",
	EV_DEFAULT,
	NULL,
	NULL,
	"Updates the offset color."
	);

Event EV_Sentient_JumpXY
	(
	"jumpxy",
	EV_DEFAULT,
	"fff",
	"forwardmove sidemove speed",
	"Makes the sentient jump."
	);

Event EV_Sentient_MeleeAttackStart
	(
	"meleeattackstart",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is the start of the sentient's melee attack."
	);

Event EV_Sentient_MeleeAttackEnd
	(
	"meleeattackend",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is the end of the sentient's melee attack."
	);

Event EV_Sentient_BlockStart
	(
	"blockstart",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is the start of the sentient's block."
	);

Event EV_Sentient_BlockEnd
	(
	"blockend",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is the end of the sentient's block."
	);

Event EV_Sentient_StunStart
	(
	"stunstart",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is the start of the sentient's stun."
	);

Event EV_Sentient_StunEnd
	(
	"stunend",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is the end of the sentient's stun."
	);

Event EV_Sentient_SetMouthAngle
	(
	"mouthangle",
	EV_DEFAULT,
	"f",
	"mouth_angle",
	"Sets the mouth angle of the sentient."
	);

Event EV_Sentient_SetMaxMouthAngle
	(
	"maxmouthangle",
	EV_DEFAULT,
	"f",
	"max_mouth_angle",
	"Sets the max mouth angle."
	);

Event EV_Sentient_WeaponAnimation
	(
	"weapon_anim",
	EV_DEFAULT,
	"s",
	"animname",
	"Set the sentient's weapon animation"
	);

Event EV_Sentient_WeaponScale
	(
	"weapon_scale",
	EV_DEFAULT,
	"f",
	"scale",
	"Scales current weapon to specified size."
	);

Event EV_Sentient_SetManaType
	(
	"manatype",
	EV_DEFAULT,
	"s",
	"name",
	"Sets the mana type to drop when killed."
	);

Event EV_Sentient_SetBlinkInfo
	(
	"blinkinfo",
	EV_DEFAULT,
	"sf",
	"surface delay",
	"Set surface to swap, and average delay between blinks."
	);

Event EV_Sentient_DoBlink
	(
	"doblink",
	EV_DEFAULT,
	NULL,
	NULL,
	"Not to be used in script or TIKI."
	);

Event EV_Sentient_SetPowerup
	(
	"powerup",
	EV_DEFAULT,
	"f",
	"type",
	"Set powerup for ACTORS, no timer."
	);

Event EV_Sentient_FloorDecal
	(
	"floordecal",
	EV_DEFAULT,
	"sFS",
	"decalName decalSize tagName",
	"Places a decal(default width 32) on the floor, projects down from tagname(origin if not specified)."
	);

Event EV_Sentient_WeaponHide
	(
	"hideweapon",
	EV_DEFAULT,
	"i",
	"hidetoggle",
	"Hides/Shows the current active weapon."
	);

Event EV_Sentient_ReticleSize
	(
	"reticlesize",
	EV_DEFAULT,
	"f",
	"size",
	"changes reticle size from auto-compute to specified value"
	);

Event EV_Sentient_Freeze
	(
	"freeze",
	EV_DEFAULT,
	"i",
	"freezetoggle",
	"adds/removes freeze shader from sentient"
	);

Event EV_Sentient_IceBreathe
	(
	"icebreathe",
	EV_DEFAULT,
	"i",
	"breath_toggle",
	"turns ice breathing emitter on/off"
	);

Event EV_Sentient_OnFire
	(
	"onfire",
	EV_DEFAULT,
	NULL,
	NULL,
	"Called every frame when the sentient is on fire."
	);

Event EV_Sentient_StopOnFire
	(
	"stoponfire",
	EV_DEFAULT,
	NULL,
	NULL,
	"Stops the sentient from being on fire."
	);

Event EV_Sentient_SpawnBloodyGibs
	(
	"spawnbloodygibs",
	EV_DEFAULT,
	"IF",
	"number_of_gibs scale",
	"Spawns some bloody generic gibs."
	);

Event EV_Sentient_SetMaxGibs
	(
	"maxgibs",
	EV_DEFAULT,
	"i",
	"max_number_of_gibs",
	"Sets the maximum amount of generic gibs this sentient will spawn when hit."
	);

Event EV_Sentient_CheckAnimations
	(
	"checkanims",
	EV_DEFAULT,
	NULL,
	NULL,
	"Check the animations in the .tik file versus the statefile"
	);

Event EV_Sentient_KnockbackMultiplier
	(
	"knockback_multiplier",
	EV_DEFAULT,
	"f",
	"multiplier",
	"multiplier for knockback (1.0 == 100%)"
	);

CLASS_DECLARATION( Animate, Sentient, "sentient" ) {
	{ &EV_Sentient_Attack, &Sentient::FireWeapon },
	{ &EV_Sentient_StopFire, &Sentient::StopFireWeapon },
	{ &EV_Sentient_Charge, &Sentient::ChargeWeapon },
	{ &EV_Sentient_ReleaseAttack, &Sentient::ReleaseFireWeapon },
	{ &EV_Sentient_GiveAmmo, &Sentient::EventGiveAmmo },
	{ &EV_Sentient_GiveWeapon, &Sentient::EventGiveItem },
	{ &EV_Sentient_GiveArmor, &Sentient::EventGiveItem },
	{ &EV_Sentient_GiveItem, &Sentient::EventGiveItem },
	{ &EV_Sentient_GiveHealth, &Sentient::EventGiveHealth },
	{ &EV_Sentient_Take, &Sentient::EventTake },
	{ &EV_Sentient_SetBloodModel, &Sentient::SetBloodModel },
	{ &EV_Sentient_GiveTargetname, &Sentient::EventGiveTargetname },
	{ &EV_Damage, &Sentient::ArmorDamage },
	{ &EV_Sentient_TurnOffShadow, &Sentient::TurnOffShadow },
	{ &EV_Sentient_TurnOnShadow, &Sentient::TurnOnShadow },
	{ &EV_Sentient_AddImmunity, &Sentient::AddImmunity },
	{ &EV_Sentient_RemoveImmunity, &Sentient::RemoveImmunity },
	{ &EV_Sentient_UpdateOffsetColor, &Sentient::UpdateOffsetColor },
	{ &EV_Sentient_JumpXY, &Sentient::JumpXY },
	{ &EV_Sentient_MeleeAttackStart, &Sentient::MeleeAttackStart },
	{ &EV_Sentient_MeleeAttackEnd, &Sentient::MeleeAttackEnd },
	{ &EV_Sentient_BlockStart, &Sentient::BlockStart },
	{ &EV_Sentient_BlockEnd, &Sentient::BlockEnd },
	{ &EV_Sentient_StunStart, &Sentient::StunStart },
	{ &EV_Sentient_StunEnd, &Sentient::StunEnd },
	{ &EV_Sentient_SetMaxMouthAngle, &Sentient::SetMaxMouthAngle },
	{ &EV_Sentient_OnFire, &Sentient::OnFire },
	{ &EV_Sentient_StopOnFire, &Sentient::StopOnFire },
	{ &EV_Sentient_SpawnBloodyGibs, &Sentient::SpawnBloodyGibs },
	{ &EV_Sentient_SetMaxGibs, &Sentient::SetMaxGibs },
	{ &EV_Sentient_CheckAnimations, &Sentient::CheckAnimations },
	{ &EV_Sentient_WeaponScale, &Sentient::WeaponScaleEvent },
	{ &EV_Sentient_SetManaType, &Sentient::SetManaType },
	{ &EV_Sentient_WeaponAnimation, &Sentient::WeaponAnimation },
	{ &EV_Sentient_SetBlinkInfo, &Sentient::SetBlinkInfo },
	{ &EV_Sentient_DoBlink, &Sentient::DoBlink },
	{ &EV_Sentient_SetPowerup, &Sentient::SetPowerup },
	{ &EV_Sentient_FloorDecal, &Sentient::FloorDecal },
	{ &EV_Sentient_WeaponHide, &Sentient::WeaponHideEvent },
	{ &EV_Sentient_Freeze, &Sentient::Freeze },
	{ &EV_Sentient_IceBreathe, &Sentient::IceBreathe },
	{ &EV_Sentient_ReticleSize, &Sentient::ReticleSize },
	{ &EV_Sentient_KnockbackMultiplier, &Sentient::KnockbackMultiplier },
	{ NULL, NULL }
};

Container<Sentient *> SentientList;

Sentient::Sentient() {
	SentientList.AddObject( (Sentient *)this );
	setContents( CONTENTS_BODY );
	inventory.ClearObjectList();
	ammo_inventory.ClearObjectList();

	syncTarget = NULL;
	newWeapon = NULL;
	next_target = NULL;
	eyeposition = "0 0 64";
	firing_frame = -1;
	firing_anim = -1;
	charge_start_time = 0;
	poweruptype = 0;
	poweruptimer = 0;
	mock_turtle_shell = false;
	reticle_size = 0;
	shell_ent = NULL;
	breath_effect = NULL;
	strcpy( fire_model, "fx_catchfire.tik" );
	mana_model = "";
	blink_state = 0;
	blink_surface = "";
	blink_delay = 4;
	// do better lighting on all sentients
	edict->s.renderfx |= RF_EXTRALIGHT;
	edict->s.renderfx |= RF_SHADOW;
	// sentients have precise shadows
	edict->s.renderfx |= RF_SHADOW_PRECISE;
	in_melee_attack = qfalse;
	in_block = qfalse;
	in_stun = qfalse;
	attack_blocked = qfalse;
	max_mouth_angle = 10;
	// touch triggers by default
	flags |= FL_TOUCH_TRIGGERS;
	on_fire = qfalse;
	on_fire_tagnums[0] = -1;
	on_fire_tagnums[1] = -1;
	on_fire_tagnums[2] = -1;
	max_gibs = 0;
	next_bleed_time = 0;
	knockback_multiplier = 1;
}

Sentient::~Sentient() {
	SentientList.RemoveObject( (Sentient *)this );
	FreeInventory();
}

// HACK HACK HACK
void Sentient::UpdateOffsetColor( Event *ev ) {
	G_SetConstantLight( &edict->s.constantLight, &offset_color[0], &offset_color[1], &offset_color[2], NULL );
	offset_color -= offset_delta;
	offset_time -= FRAMETIME;
	if ( offset_time > 0 ) {
		PostEvent( EV_Sentient_UpdateOffsetColor, FRAMETIME );
	} else {
		CancelEventsOfType( EV_Sentient_UpdateOffsetColor );
		edict->s.renderfx &= ~RF_LIGHTOFFSET;
		offset_color[0] = offset_color[1] = offset_color[2] = 0;
		G_SetConstantLight( &edict->s.constantLight, &offset_color[0], &offset_color[1], &offset_color[2], NULL );
	}
}

void Sentient::SetOffsetColor( float r, float g, float b, float time ) {
	// kill all pending events
	CancelEventsOfType( EV_Sentient_UpdateOffsetColor );

	offset_color[0] = r;
	offset_color[1] = g;
	offset_color[2] = b;

	G_SetConstantLight( &edict->s.constantLight, &offset_color[0], &offset_color[1], &offset_color[2], NULL );

	// delta is a little less so we don't go below zero
	offset_delta = offset_color * ( FRAMETIME / ( time + ( 0.5f * FRAMETIME ) ) );
	offset_time = time;

	edict->s.renderfx |= RF_LIGHTOFFSET;

	PostEvent( EV_Sentient_UpdateOffsetColor, FRAMETIME );
}

Vector Sentient::EyePosition( void ) {
	return origin + eyeposition;
}

Vector Sentient::GunPosition( void ) {
	return origin;
}

void Sentient::EventGiveHealth( Event *ev ) {
	health = ev->GetFloat( 1 );
}

void Sentient::SetBloodModel( Event *ev ) {
	str name;
	str cache_name;
	str models_dir = "models/";

	if ( ev->NumArgs() < 1 )
		return;

	blood_model = ev->GetString( 1 );
	cache_name = models_dir + blood_model;
	CacheResource( cache_name.c_str(), this );

	name = GetBloodSpurtName();
	if ( name.length() ) {
		cache_name = models_dir + name;
		CacheResource( cache_name.c_str(), this );
	}

	name = GetBloodSplatName();
	if ( name.length() )
		CacheResource( name.c_str(), this );

	name = GetGibName();
	if ( name.length() ) {
		cache_name = models_dir + name;
		CacheResource( cache_name.c_str(), this );
	}
}

void Sentient::ChargeWeapon( Event *ev ) {
	Weapon      *activeWeapon;
	firemode_t   mode = FIRE_PRIMARY;
	weaponhand_t hand = WEAPON_RIGHT;

	if ( charge_start_time ) {
		// Charging has already been started, so return
		return;
	}

	if ( ev->NumArgs() > 0 ) {
		hand = WeaponHandNameToNum( ev->GetString( 1 ) );

		if ( hand < 0 )
			return;

		if ( ev->NumArgs() == 2 ) {
			mode = WeaponModeNameToNum( ev->GetString( 2 ) );

			if ( mode < 0 )
				return;
		}
	}

	if ( hand > MAX_ACTIVE_WEAPONS ) {
		warning( "Sentient::ChargeWeapon", "Weapon hand number \"%d\" is out of bounds of 0 to MAX_ACTIVE_WEAPONS:%d\n", hand, MAX_ACTIVE_WEAPONS );
		return;
	}

	// start charging the active weapon
	activeWeapon = activeWeaponList[(int)hand];

	// Save off firing animation and frame
	firing_anim = ev->GetAnimationNumber();
	firing_frame = ev->GetAnimationFrame();

	if ( ( activeWeapon ) && activeWeapon->ReadyToFire( mode ) && activeWeapon->MuzzleClear() ) {
		charge_start_time = level.time;

		if ( mode == FIRE_PRIMARY )
			activeWeapon->RandomAnimate( "charge", NULL );
		else if ( mode == FIRE_ALTERNATE )
			activeWeapon->RandomAnimate( "alternatecharge", NULL );
	}
}

void Sentient::FireWeapon( Event *ev ) {
	Weapon    *activeWeapon;
	firemode_t mode = FIRE_PRIMARY;
	int        number = 0;
	str        modestring, side;

	if ( ev->NumArgs() > 0 ) {
		side = ev->GetString( 1 );

		if ( !Q_stricmp( side, "righthand" ) )
			number = WEAPON_RIGHT;
		else
			number = atoi( side.c_str() );
	}

	if ( ev->NumArgs() == 2 ) {
		modestring = ev->GetString( 2 );
		if ( !modestring.icmp( "primary" ) )
			mode = FIRE_PRIMARY;
		else if ( !modestring.icmp( "alternate" ) )
			mode = FIRE_ALTERNATE;
		else
			warning( "Sentient::FireWeapon", "Invalid fire mode %s\n", modestring.c_str() );
	}

	if ( ( number > MAX_ACTIVE_WEAPONS ) || ( number < 0 ) ) {
		warning( "Sentient::FireWeapon", "Weapon number \"%d\" is out of bounds of 0 to MAX_ACTIVE_WEAPONS:%d\n", number, MAX_ACTIVE_WEAPONS );
		return;
	}

	// Save off firing animation and frame
	firing_anim = ev->GetAnimationNumber();
	firing_frame = ev->GetAnimationFrame();

	activeWeapon = activeWeaponList[number];

	if ( ( activeWeapon ) && activeWeapon->ReadyToFire( mode ) ) {
		activeWeapon->Fire( mode );
	} else {
		if ( !activeWeapon )
			gi.DPrintf( "No active weapon in slot #: \"%i\"\n", number );
	}
}

void Sentient::StopFireWeapon( Event *ev ) {
	Weapon *activeWeapon;
	int     number = 0;
	str     side;

	if ( ev->NumArgs() > 0 ) {
		side = ev->GetString( 1 );

		if ( !Q_stricmp( side, "righthand" ) )
			number = WEAPON_RIGHT;
		else
			number = atoi( side.c_str() );
	}

	if ( ( number > MAX_ACTIVE_WEAPONS ) || ( number < 0 ) ) {
		warning( "Sentient::StopFireWeapon", "Weapon number \"%d\" is out of bounds of 0 to MAX_ACTIVE_WEAPONS:%d\n", number, MAX_ACTIVE_WEAPONS );
		return;
	}

	activeWeapon = activeWeaponList[number];

	if ( activeWeapon ) {
		activeWeapon->ForceIdle();
	} else {
		if ( !activeWeapon )
			gi.DPrintf( "No active weapon in slot #: \"%i\"\n", number );
	}
}

void Sentient::ReleaseFireWeapon( Event *ev ) {
	Weapon    *activeWeapon;
	float      charge_time = 0;
	firemode_t mode = FIRE_PRIMARY;
	int        number = 0;
	str        modestring, side;

	charge_time = level.time - charge_start_time;

	// Reset the down timer
	charge_start_time = 0;

	if ( ev->NumArgs() > 0 ) {
		side = ev->GetString( 1 );

		if ( !Q_stricmp( side, "righthand" ) )
			number = WEAPON_RIGHT;
		else
			number = atoi( side.c_str() );
	}

	if ( ( number > MAX_ACTIVE_WEAPONS ) || ( number < 0 ) ) {
		warning( "Sentient::FireWeapon", "Weapon number \"%d\" is out of bounds of 0 to MAX_ACTIVE_WEAPONS:%d\n", number, MAX_ACTIVE_WEAPONS );
		return;
	}

	// Save off firing animation and frame
	firing_anim = ev->GetAnimationNumber();
	firing_frame = ev->GetAnimationFrame();

	activeWeapon = activeWeaponList[number];

	if ( activeWeapon ) {
		activeWeapon->ReleaseFire( mode, charge_time );
	}
}

void Sentient::AddItem( Item *object ) {
	inventory.AddObject( object->entnum );
}

void Sentient::RemoveItem( Item *object ) {
	inventory.RemoveObject( object->entnum );

	if ( object->isSubclassOf( Weapon ) )
		DeactivateWeapon( (Weapon *)object );

	//
	// let the sent know about it
	//
	RemovedItem( object );
}

Item *Sentient::FindItemByExternalName( const char *itemname ) {
	int   num;
	int   i;
	Item *item;

	num = inventory.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		assert( item );
		if ( !Q_stricmp( item->getName(), itemname ) ) {
			return item;
		}
	}

	return NULL;
}

Item *Sentient::FindItemByModelname( const char *mdl ) {
	int   num;
	int   i;
	Item *item;
	str   tmpmdl;

	if ( Q_stricmpn( "models/", mdl, 7 ) ) {
		tmpmdl = "models/";
	}
	tmpmdl += mdl;

	num = inventory.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		assert( item );
		if ( !Q_stricmp( item->model, tmpmdl ) ) {
			return item;
		}
	}

	return NULL;
}

Item *Sentient::FindItemByClassName( const char *classname ) {
	int   num;
	int   i;
	Item *item;

	num = inventory.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		assert( item );
		if ( !Q_stricmp( item->edict->entname, classname ) ) {
			return item;
		}
	}

	return NULL;
}

Item *Sentient::FindItem( const char *itemname ) {
	Item *item;

	item = FindItemByExternalName( itemname );
	if ( !item ) {
		item = FindItemByModelname( itemname );
		if ( !item ) {
			item = FindItemByClassName( itemname );
		}
	}
	return item;
}

void Sentient::AttachAllActiveWeapons( void ) {
	int i;

	for ( i = 0; i < MAX_ACTIVE_WEAPONS; i++ ) {
		Weapon *weap = activeWeaponList[i];

		if ( weap )
			weap->AttachToOwner( (weaponhand_t)i );
	}

	if ( this->isSubclassOf( Player ) ) {
		Player *player = (Player *)this;
		player->UpdateWeapons();
	}
}

void Sentient::DetachAllActiveWeapons( void ) {
	int i;

	for ( i = 0; i < MAX_ACTIVE_WEAPONS; i++ ) {
		Weapon *weap = activeWeaponList[i];

		if ( weap )
			weap->DetachFromOwner();
	}
}

void Sentient::FreeInventory( void ) {
	int   num;
	int   i;
	Item *item;
	Ammo *ammo;

	// Detach all Weapons
	DetachAllActiveWeapons();

	// Delete all inventory items ( this includes weapons )
	num = inventory.NumObjects();
	for ( i = num; i > 0; i-- ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		delete item;
	}
	inventory.ClearObjectList();

	// Remove all ammo
	num = ammo_inventory.NumObjects();
	for ( i = num; i > 0; i-- ) {
		ammo = (Ammo *)ammo_inventory.ObjectAt( i );
		delete ammo;
	}
	ammo_inventory.ClearObjectList();
}

qboolean Sentient::HasItem( const char *itemname ) {
	return (qboolean)( FindItem( itemname ) != NULL );
}

int Sentient::NumWeapons( void ) {
	int   num;
	int   i;
	Item *item;
	int   numweaps;

	numweaps = 0;

	num = inventory.NumObjects();
	for ( i = 1; i <= num; i++ ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		if ( checkInheritance( &Weapon::ClassInfo, item->getClassname() ) ) {
			numweaps++;
		}
	}

	return numweaps;
}

void Sentient::ChangeWeapon( Weapon *weapon, weaponhand_t hand ) {
	if ( ( hand > MAX_ACTIVE_WEAPONS ) || ( hand < 0 ) ) {
		warning( "Sentient::ChangeWeapon", "Weapon hand number \"%d\" is out of bounds of 0 to MAX_ACTIVE_WEAPONS:%d\n", hand, MAX_ACTIVE_WEAPONS );
		return;
	}

	// Check if weapon is already active in the slot
	if ( weapon == activeWeaponList[hand] )
		return;

	if ( firing_weapon )
		DeactivateWeapon( firing_weapon );

	ActivateWeapon( weapon, hand );
}

void Sentient::DeactivateWeapon( weaponhand_t hand ) {
	if ( activeWeaponList[hand] ) {
		activeWeaponList[hand]->DetachFromOwner();
		activeWeaponList[hand]->SetPutAway( qfalse );
		activeWeaponList[hand] = NULL;
	}
}

void Sentient::DeactivateWeapon( Weapon *weapon ) {
	int i;

	for ( i = 0; i < MAX_ACTIVE_WEAPONS; i++ ) {
		if ( activeWeaponList[i] == weapon ) {
			activeWeaponList[i]->DetachFromOwner();
			activeWeaponList[i]->SetPutAway( qfalse );
			activeWeaponList[i] = NULL;
		}
	}
}

void Sentient::ActivateWeapon( Weapon *weapon, weaponhand_t hand ) {
	activeWeaponList[hand] = weapon;
	weapon->AttachToOwner( hand );
	weapon->RandomAnimate( "raise" );
}

Weapon *Sentient::BestWeapon( Weapon *ignore ) {
	Item   *next;
	int     n;
	int     j;
	int     bestrank;
	Weapon *bestweapon;

	n = inventory.NumObjects();

	// Search forewards until we find a weapon
	bestweapon = NULL;
	bestrank = -999999;
	for ( j = 1; j <= n; j++ ) {
		next = (Item *)G_GetEntity( inventory.ObjectAt( j ) );

		assert( next );

		if ( ( next != ignore ) && next->isSubclassOf( Weapon ) && ( ( (Weapon *)next )->GetRank() > bestrank ) &&
			( ( (Weapon *)next )->HasAmmo( FIRE_PRIMARY ) ) ) {
			bestweapon = (Weapon *)next;
			bestrank = bestweapon->GetRank();
		}
	}

	return bestweapon;
}

Weapon *Sentient::NextWeapon( Weapon *weapon ) {
	Item   *item;
	int     i;
	int     n;
	int     weaponorder;
	Weapon *choice;
	int     choiceorder;
	Weapon *bestchoice;
	int     bestorder;
	Weapon *worstchoice;
	int     worstorder;

	if ( !inventory.ObjectInList( weapon->entnum ) ) {
		error( "NextWeapon", "Weapon not in list" );
	}

	weaponorder = weapon->GetOrder();
	bestchoice = weapon;
	bestorder = 65535;
	worstchoice = weapon;
	worstorder = weaponorder;

	n = inventory.NumObjects();
	for ( i = 1; i <= n; i++ ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );

		assert( item );

		if ( item->isSubclassOf( Weapon ) ) {
			choice = (Weapon *)item;
			if ( !choice->HasAmmo( FIRE_PRIMARY ) || !choice->AutoChange() ) {
				continue;
			}

			choiceorder = choice->GetOrder();
			if ( ( choiceorder > weaponorder ) && ( choiceorder < bestorder ) ) {
				bestorder = choiceorder;
				bestchoice = choice;
			}

			if ( choiceorder < worstorder ) {
				worstorder = choiceorder;
				worstchoice = choice;
			}
		}
	}

	if ( bestchoice == weapon ) {
		return worstchoice;
	}

	return bestchoice;
}

Weapon *Sentient::PreviousWeapon( Weapon *weapon ) {
	Item   *item;
	int     i;
	int     n;
	int     weaponorder;
	Weapon *choice;
	int     choiceorder;
	Weapon *bestchoice;
	int     bestorder;
	Weapon *worstchoice;
	int     worstorder;

	if ( !inventory.ObjectInList( weapon->entnum ) ) {
		error( "PreviousWeapon", "Weapon not in list" );
	}

	weaponorder = weapon->GetOrder();
	bestchoice = weapon;
	bestorder = -65535;
	worstchoice = weapon;
	worstorder = weaponorder;

	n = inventory.NumObjects();
	for ( i = 1; i <= n; i++ ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );

		assert( item );

		if ( item->isSubclassOf( Weapon ) ) {
			choice = (Weapon *)item;
			if ( !choice->HasAmmo( FIRE_PRIMARY ) || !choice->AutoChange() ) {
				continue;
			}

			choiceorder = choice->GetOrder();
			if ( ( choiceorder < weaponorder ) && ( choiceorder > bestorder ) ) {
				bestorder = choiceorder;
				bestchoice = choice;
			}

			if ( choiceorder > worstorder ) {
				worstorder = choiceorder;
				worstchoice = choice;
			}
		}
	}

	if ( bestchoice == weapon ) {
		return worstchoice;
	}

	return bestchoice;
}

Weapon *Sentient::GetActiveWeapon( weaponhand_t hand ) {
	if ( ( hand > MAX_ACTIVE_WEAPONS ) || ( hand < 0 ) ) {
		warning( "Sentient::GetActiveWeapon", "Weapon hand number \"%d\" is out of bounds of 0 to MAX_ACTIVE_WEAPONS:%d\n", hand, MAX_ACTIVE_WEAPONS );
		return NULL;
	} else {
		return activeWeaponList[hand];
	}
}

qboolean Sentient::IsActiveWeapon( Weapon *weapon ) {
	int i;

	for ( i = 0; i < MAX_ACTIVE_WEAPONS; i++ ) {
		Weapon *activeWeap = activeWeaponList[i];

		if ( activeWeap == weapon )
			return qtrue;
	}

	return qfalse;
}

void Sentient::EventGiveTargetname( Event *ev ) {
	int         i;
	TargetList *tlist;
	str         name;
	const char *ptr;
	qboolean    found;

	name = ev->GetString( 1 );

	ptr = name.c_str();

	// skip over the $
	ptr++;

	found = qfalse;

	tlist = world->GetTargetList( str( ptr ) );
	for ( i = 1; i <= tlist->list.NumObjects(); i++ ) {
		Entity *ent;

		ent = tlist->list.ObjectAt( i );
		assert( ent );

		if ( ent->isSubclassOf( Item ) ) {
			Item *item;

			item = (Item *)ent;
			item->SetOwner( this );
			item->ProcessPendingEvents();
			AddItem( item );
			found = qtrue;
		}
	}

	if ( !found ) {
		ev->Error( "Could not give item with targetname %s to this sentient.\n", name.c_str() );
	}
}

Item *Sentient::giveItem( str itemname, int amount ) {
	ClassDef *cls;
	Item     *item;

	item = FindItem( itemname );
	if ( item ) {
		item->Add( amount );
		return item;
	} else {
		qboolean set_the_model = qfalse;

		// we don't have it, so lets try to resolve the item name
		// first lets see if it is a registered class name
		cls = getClass( itemname );
		if ( !cls ) {
			SpawnArgs args;

			// if that didn't work lets try to resolve it as a model
			args.setArg( "model", itemname );

			cls = args.getClassDef();
			if ( !cls ) {
				gi.DPrintf( "No item called '%s'\n", itemname.c_str() );
				return NULL;
			}
			set_the_model = qtrue;
		}
		assert( cls );
		if ( !checkInheritance( &Item::ClassInfo, cls ) ) {
			gi.DPrintf( "Could not spawn an item called '%s'\n", itemname.c_str() );
			return NULL;
		}
		item = (Item *)cls->newInstance();

		if ( !item ) {
			gi.DPrintf( "Could not spawn an item called '%s'\n", itemname.c_str() );
			return NULL;
		}

		if ( !item->isSubclassOf( Item ) ) {
			gi.DPrintf( "Could not spawn an item called '%s'\n", itemname.c_str() );
			delete item;
			return NULL;
		}

		if ( set_the_model ) {
			// Set the model
			item->setModel( itemname );
		}

		item->SetOwner( this );
		item->ProcessPendingEvents();
		item->setAmount( amount );

		AddItem( item );

		if ( item->isSubclassOf( Weapon ) ) {
			// Post an event to give the ammo to the sentient
			Event *ev1;

			ev1 = new Event( EV_Weapon_GiveStartingAmmo );
			ev1->AddEntity( this );
			item->PostEvent( ev1, FRAMETIME );
		}

		if ( item->isSubclassOf( InventoryItem ) ) {
			Event *ev1;

			ev1 = new Event( EV_InventoryItem_Use );
			ev1->AddEntity( this );
			item->ProcessEvent( ev1 );
		}

		return item;
	}
}

void Sentient::takeItem( const char *name ) {
	Item *item;

	item = FindItem( name );
	if ( item ) {
		gi.DPrintf( "Taking item %s away from player\n", item->getName().c_str() );

		item->PostEvent( EV_Remove, 0 );
		return;
	}

	Ammo *ammo;
	ammo = FindAmmoByName( name );
	if ( ammo ) {
		gi.DPrintf( "Taking ammo %s away from player\n", name );

		ammo->setAmount( 0 );
	}
}

void Sentient::useWeapon( const char *weaponname, weaponhand_t hand ) {
	Weapon *weapon;

	assert( weaponname );

	if ( !weaponname ) {
		warning( "Sentient::useWeapon", "weaponname is NULL\n" );
		return;
	}

	// Find the item in the sentient's inventory
	weapon = (Weapon *)FindItem( weaponname );

	// If it exists, then make the change to the slot number specified
	if ( weapon && weapon->isSubclassOf( Weapon ) ) {
		ChangeWeapon( weapon, hand );
	}
}

void Sentient::EventTake( Event *ev ) {
	takeItem( ev->GetString( 1 ) );
}

void Sentient::EventGiveAmmo( Event *ev ) {
	int         amount, maxamount = -1;
	const char *type;

	type = ev->GetString( 1 );
	amount = ev->GetInteger( 2 );

	if ( ev->NumArgs() == 3 )
		maxamount = ev->GetInteger( 3 );

	GiveAmmo( type, amount, maxamount );
}

void Sentient::EventGiveItem( Event *ev ) {
	const char *type;
	float       amount;

	type = ev->GetString( 1 );
	if ( ev->NumArgs() > 1 )
		amount = ev->GetInteger( 2 );
	else
		amount = 1;

	giveItem( type, amount );
}

qboolean Sentient::DoGib( int meansofdeath, Entity *inflictor ) {
	if ( !com_blood->integer ) {
		return qfalse;
	}

	if (
		( meansofdeath == MOD_TELEFRAG ) ||
		( meansofdeath == MOD_LAVA ) ) {
		return qtrue;
	}

	if ( health > -75 ) {
		return qfalse;
	}

	// Impact and Crush < -75 health
	if ( ( meansofdeath == MOD_IMPACT ) || ( meansofdeath == MOD_CRUSH ) ) {
		return qtrue;
	}

	return qfalse;
}

void Sentient::SpawnEffect( str modelname, Vector pos ) {
	Animate *block;

	block = new Animate;
	block->setModel( modelname );
	block->setOrigin( pos );
	block->setSolidType( SOLID_NOT );
	block->setMoveType( MOVETYPE_NONE );
	block->RandomAnimate( "idle" );
	block->PostEvent( EV_Remove, 1 );
}

void Sentient::ArmorDamage( Event *ev ) {
	Sentient *self = this;
	Entity   *inflictor;
	Entity   *attacker;
	float     damage;
	Vector    momentum;
	Vector    position;
	Vector    normal;
	Vector    direction;
	Event    *event;
	int       dflags;
	int       meansofdeath;
	int       knockback;
	float     damage_red;
	float     damage_green;
	float     damage_time;
	qboolean  set_means_of_death;
	CThread  *thread;

	damage = ev->GetFloat( 1 );
	inflictor = ev->GetEntity( 2 );
	attacker = ev->GetEntity( 3 );
	position = ev->GetVector( 4 );
	direction = ev->GetVector( 5 );
	normal = ev->GetVector( 6 );
	knockback = ev->GetInteger( 7 );
	dflags = ev->GetInteger( 8 );
	meansofdeath = ev->GetInteger( 9 );

	if ( ( takedamage == DAMAGE_NO ) || ( movetype == MOVETYPE_NOCLIP ) ) {
		return;
	}

	// See if we should set means of death

	set_means_of_death = qtrue;

	if ( this->isSubclassOf( Actor ) ) {
		Actor *act = (Actor *)this;

		if ( ( act->state_flags & STATE_FLAG_SMALL_PAIN ) && ( meansofdeath == MOD_ON_FIRE || Immune( meansofdeath ) ) )
			set_means_of_death = qfalse;
	}

	// See if sentient is immune to this type of damage

	if ( Immune( meansofdeath ) ) {
		if ( set_means_of_death )
			means_of_death = meansofdeath;

		// Send pain event
		event = new Event( EV_Pain );
		event->AddFloat( 0 );
		event->AddEntity( attacker );
		event->AddInteger( meansofdeath );
		event->AddVector( position );
		event->AddVector( direction );
		ProcessEvent( event );
		return;
	}

	if ( meansofdeath == MOD_FROZEN ) {
		event = new Event( EV_Sentient_Freeze );
		event->AddInteger( 1 );
		ProcessEvent( event );

		event = new Event( EV_Sentient_Freeze );
		event->AddInteger( 0 );
		PostEvent( event, 4 );
	} else if ( meansofdeath == MOD_ELECTRIC ) {
		CancelEventsOfType( EV_Electrocute );

		event = new Event( EV_Electrocute );
		event->AddInteger( 1 );
		ProcessEvent( event );

		event = new Event( EV_Electrocute );
		event->AddInteger( 0 );
		PostEvent( event, 3 );
	}

	// See if the damage is melee and high enough on actor

	if ( this->isSubclassOf( Actor ) ) {
		Actor *act = (Actor *)this;

		// Check the attack if it is melee

		if ( meansofdeath == MOD_SWORD || meansofdeath == MOD_CHAINSWORD || meansofdeath == MOD_AXE || meansofdeath == MOD_FIRESWORD ) {
			// Make sure attack is high enough

			if ( position.z - origin.z < act->minimum_melee_height ) {
				SpawnEffect( "fx_sparkblock.tik", position );
				return;
			}

			// Make sure attack is within the damage angles

			if ( act->damage_angles ) {
				Vector attack_angle;
				float  yaw_diff;

				attack_angle = direction.toAngles();

				yaw_diff = angles[YAW] - attack_angle[YAW] + 180;

				yaw_diff = AngleNormalize180( yaw_diff );

				if ( yaw_diff < -act->damage_angles || yaw_diff > act->damage_angles ) {
					SpawnEffect( "fx_sparkblock.tik", position );
					return;
				}
			}
		}
	}

	if ( deadflag ) {
		// Spawn a blood spurt if this model has one
		if ( ShouldBleed( meansofdeath, qtrue ) ) {
			AddBloodSpurt( direction, vec_zero, 0 );

			if ( ShouldGib( meansofdeath, damage ) )
				ProcessEvent( EV_Sentient_SpawnBloodyGibs );
		}

		if ( set_means_of_death )
			means_of_death = meansofdeath;

		if ( meansofdeath == MOD_FIRE || meansofdeath == MOD_EYEBEAM || meansofdeath == MOD_FIRESWORD || meansofdeath == MOD_FIRE_BLOCKABLE ||
			meansofdeath == MOD_LAVA || meansofdeath == MOD_BLUNDERBUSS )
			TryLightOnFire( meansofdeath, attacker );

		// Send pain event
		event = new Event( EV_Pain );
		event->AddFloat( damage );
		event->AddEntity( attacker );
		event->AddInteger( meansofdeath );
		event->AddVector( position );
		event->AddVector( direction );
		ProcessEvent( event );

		return;
	}

	if ( flags & FL_GODMODE ) {
		return;
	}

	if ( isSubclassOf( Actor ) && poweruptype == 1 ) {
		event = new Event( EV_Actor_BounceOff );
		event->AddVector( position );
		event->AddVector( ( -1 * direction ).toAngles() );
		PostEvent( event, 0 );
	}

	if ( isSubclassOf( Player ) && meansofdeath == MOD_POISON && !level.cinematic ) {
		thread = ExecuteThread( "DrugFade", qfalse );
		if ( thread ) {
			thread->allow_deadtime = false;
			thread->Start();
		}
	}

	// Do the kick
	if ( !( dflags & DAMAGE_NO_KNOCKBACK ) && knockback ) {
		if ( ( movetype != MOVETYPE_NONE ) &&
			( movetype != MOVETYPE_STATIONARY ) &&
			( movetype != MOVETYPE_BOUNCE ) &&
			( movetype != MOVETYPE_PUSH ) &&
			( movetype != MOVETYPE_STOP ) ) {
			float  m;
			Event *immunity_event;

			if ( mass < 50 )
				m = 50;
			else
				m = mass;

			direction.normalize();
			momentum = direction * ( knockback_multiplier * 500.0 * knockback / m );

			if ( isClient() && ( attacker == this ) )
				momentum = momentum * 0.25;

			if ( dflags & DAMAGE_BULLET ) {
				// Clip the z velocity for bullet weapons
				if ( momentum.z > 75 )
					momentum.z = 75;
			}
			velocity += momentum;

			// Make this sentient vulnerable to falling damage now

			if ( Immune( MOD_FALLING ) ) {
				immunity_event = new Event( EV_Sentient_RemoveImmunity );
				immunity_event->AddString( "falling" );
				ProcessEvent( immunity_event );
			}
		}
	}

	// Blocking of the attack by an enemy.
	if ( in_block && meansofdeath != MOD_ON_FIRE && meansofdeath != MOD_EXPLOSION ) {
		Vector attack_angle;
		float  yaw_diff;

		attack_angle = direction.toAngles();

		yaw_diff = angles[YAW] - attack_angle[YAW] + 180;

		yaw_diff = AngleNormalize180( yaw_diff );

		if ( yaw_diff > -45 && yaw_diff < 45 ) {
			if ( meansofdeath != MOD_FIRE && meansofdeath != MOD_LIFEDRAIN ) {
				if ( attacker->isSubclassOf( Sentient ) ) {
					Sentient *sent = (Sentient *)attacker;
					sent->SetAttackBlocked( qtrue );
				}
				if ( this->isSubclassOf( Actor ) ) {
					Actor *act = (Actor *)this;
					act->AddStateFlag( STATE_FLAG_BLOCKED_HIT );
				}

				SpawnEffect( "fx_sparkblock.tik", position );
			}

			means_of_death = meansofdeath;
			return;
		}

		in_block = qfalse;
	}

	if ( g_debugdamage->integer )
		G_DebugDamage( damage, this, attacker, inflictor );

	if ( min_health != 0 && self->health - damage < min_health )
		damage = self->health - min_health;

	health -= damage;

	if ( meansofdeath == MOD_FIRE || meansofdeath == MOD_EYEBEAM || meansofdeath == MOD_FIRESWORD || meansofdeath == MOD_FIRE_BLOCKABLE ||
		meansofdeath == MOD_LAVA || meansofdeath == MOD_BLUNDERBUSS )
		TryLightOnFire( meansofdeath, attacker );

	// Set means of death

	if ( set_means_of_death )
		means_of_death = meansofdeath;

	// Spawn a blood spurt if this model has one
	if ( ShouldBleed( meansofdeath, qfalse ) ) {
		AddBloodSpurt( direction, vec_zero, 0 );

		if ( ( this->isSubclassOf( Actor ) || damage > 10 ) && ShouldGib( meansofdeath, damage ) )
			ProcessEvent( EV_Sentient_SpawnBloodyGibs );
	}

	if ( health <= 0 ) {
		// See if we can kill this actor or not

		if ( this->isSubclassOf( Actor ) ) {
			Actor *act = (Actor *)this;

			if ( act->IsImmortal() )
				health = 1;
		}
	}


	if ( health < 0.1 ) {
		// Recalculate damage so that it is only damage needed to kill

		damage += health;

		// Make sure health is now 0

		health = 0;
		// See if we should go into limbo and get ready for a finishing move

		/* if ( this->isSubclassOf( Actor ) && attacker->isSubclassOf( Player ) )
			{
			float water_level;
			Actor *act = ( Actor * )this;
			Player *player = (Player *)attacker;

			water_level = player->GetWaterPower();

			if ( G_Random( 100 ) < water_level * 0.5 )
				{
				if ( !act->InLimbo() )
					{
					act->StartLimbo();
					return;
					}
				}
			} */

		event = new Event( EV_Killed );
		event->AddEntity( attacker );
		event->AddFloat( damage );
		event->AddEntity( inflictor );
		event->AddInteger( meansofdeath );
		ProcessEvent( event );
	}

	if (
		( meansofdeath == MOD_GAS ) ||
		( meansofdeath == MOD_GAS_BLOCKABLE ) ||
		( meansofdeath == MOD_SLIME ) ||
		( meansofdeath == MOD_POISON ) ) {
		damage_green = damage / 50;
		if ( damage_green > 1.0f )
			damage_green = 1.0f;
		if ( ( damage_green < 0.2 ) && ( damage_green > 0 ) )
			damage_green = 0.2;
		damage_red = 0;
	} else {
		damage_red = damage / 50;
		if ( damage_red > 1.0f )
			damage_red = 1.0f;
		if ( ( damage_red < 0.2 ) && ( damage_red > 0 ) )
			damage_red = 0.2;
		damage_green = 0;
	}

	damage_time = damage / 50;

	if ( damage_time > 2 )
		damage_time = 2;

	SetOffsetColor( damage_red, damage_green, 0, damage_time );

	if ( health > 0 ) {
		// Send pain event
		event = new Event( EV_Pain );
		event->AddFloat( damage );
		event->AddEntity( attacker );
		event->AddInteger( meansofdeath );
		event->AddVector( position );
		event->AddVector( direction );
		ProcessEvent( event );
	}

	return;
}

qboolean Sentient::CanBlock( int meansofdeath, qboolean full_block ) {
	// Check to see what a full block can't even block

	switch ( meansofdeath ) {
	case MOD_DROWN:
	case MOD_TELEFRAG:
	case MOD_SLIME:
	case MOD_LAVA:
	case MOD_FALLING:
	case MOD_RADIATION:
	case MOD_IMPALE:
	case MOD_ON_FIRE:
	case MOD_ELECTRICWATER:
	case MOD_EAT:
		return qfalse;
	}

	// Full blocks block everything else

	if ( full_block )
		return qtrue;

	// Check to see what a small block can't block

	switch ( meansofdeath ) {
	case MOD_FIRE:
	case MOD_GAS:
	case MOD_CRUSH_EVERY_FRAME:
		return qfalse;
	}

	// Everything else is blocked

	return qtrue;
}

void Sentient::AddBloodSpurt( Vector direction, Vector position, float damage ) {
	Entity *blood;
	Vector  dir;
	Event  *event;
	str     blood_splat_name;
	float   blood_splat_size;
	float   length;
	trace_t trace;
	float   scale;

	if ( !com_blood->integer )
		return;

	if ( level.time - level.last_blood_spurt_time < 0.2 )
		return;

	level.last_blood_spurt_time = level.time;
	next_bleed_time = level.time + .5;

	// Calculate a good scale for the blood

	if ( mass < 50 )
		scale = .5;
	else if ( mass > 300 )
		scale = 1.5;
	else if ( mass >= 200 )
		scale = mass / 200.0;
	else
		scale = .5 + ( mass - 50 ) / 300.0f;

	// Add blood spurt

	blood = new Animate;
	blood->setModel( blood_model );

	dir[0] = -direction[0];
	dir[1] = -direction[1];
	dir[2] = -direction[2];
	blood->angles = dir.toAngles();
	blood->setAngles( blood->angles );

	if ( position != vec_zero )
		blood->setOrigin( position );
	else
		blood->setOrigin( centroid );

	blood->origin.copyTo( blood->edict->s.origin2 );
	blood->setSolidType( SOLID_NOT );
	blood->setScale( scale );

	event = new Event( EV_Remove );
	blood->PostEvent( event, .45 );

	// Add blood splats near feet

	blood_splat_name = GetBloodSplatName();
	blood_splat_size = GetBloodSplatSize();

	if ( damage > 0 ) {
		float damage_scale = damage / 30.0;

		if ( damage_scale < .3f )
			damage_scale = .3f;
		else if ( damage_scale > 2.0f )
			damage_scale = 2.0f;

		blood_splat_size *= damage_scale;
	}

	if ( blood_splat_name.length() && G_Random() > 0.5 ) {
		if ( position != vec_zero ) {
			dir = Vector( position.x, position.y, origin.z ) - position;
		} else {
			dir = origin - centroid;
			dir.z -= 50;
			dir.x += G_CRandom( 20 );
			dir.y += G_CRandom( 20 );
		}

		length = dir.length();

		dir.normalize();

		dir = dir * ( length + 10 );

		trace = G_Trace( centroid, vec_zero, vec_zero, centroid + dir, (Entity *)NULL, MASK_DEADSOLID, qfalse, "AddBloodSpurt" );

		if ( trace.fraction < 1 ) {
			Decal *decal = new Decal;
			decal->setShader( blood_splat_name );
			decal->setOrigin( Vector( trace.endpos ) + ( Vector( trace.plane.normal ) * 0.2 ) );
			decal->setDirection( trace.plane.normal );
			decal->setOrientation( blood->angles[YAW] - 90 );
			decal->setRadius( blood_splat_size + G_Random( blood_splat_size ) );
		}
	}
}

qboolean Sentient::ShouldBleed( int meansofdeath, qboolean dead ) {
	// Make sure we have a blood model

	if ( !blood_model.length() )
		return qfalse;

	// Make sure if we are dead we are allowed to bleed after death

	if ( dead && this->isSubclassOf( Actor ) ) {
		Actor *act = (Actor *)this;

		if ( !act->GetActorFlag( ACTOR_FLAG_BLEED_AFTER_DEATH ) )
			return qfalse;
	}

	// See if we can bleed now based on means of death

	switch ( meansofdeath ) {
		// Sometimes bleed (based on time)

	case MOD_BULLET:
	case MOD_STING:
	case MOD_CHAINSWORD:
	case MOD_PLASMABEAM:
	case MOD_CRUSH_EVERY_FRAME:
	case MOD_POISON:
	case MOD_ELECTRICWATER:
	case MOD_EAT:
	case MOD_CIRCLEOFPROTECTION:

		if ( next_bleed_time > level.time )
			return qfalse;

		break;

		// Sometimes bleed (based on chance)

	case MOD_PLASMASHOTGUN:

		if ( G_Random() > 0.1 )
			return qfalse;

		break;

		// Never bleed

	case MOD_LIFEDRAIN:
	case MOD_SLIME:
	case MOD_LAVA:
	case MOD_GAS:
	case MOD_GAS_BLOCKABLE:
	case MOD_FIRE:
	case MOD_FIRE_BLOCKABLE:
	case MOD_SLING:
	case MOD_DROWN:
	case MOD_EYEBEAM:
	case MOD_ON_FIRE:
	case MOD_FALLING:
	case MOD_RADIATION:
		return qfalse;
	}

	// Always bleed by default

	return qtrue;
}

// ShouldGib assumes that ShouldBleed has already been called

qboolean Sentient::ShouldGib( int meansofdeath, float damage ) {
	// See if we can gib based on means of death

	switch ( meansofdeath ) {
		// Always gib

	case MOD_CHAINSWORD:
	case MOD_CRUSH_EVERY_FRAME:
	case MOD_PLASMASHOTGUN:
	case MOD_EAT:

		return qtrue;

		break;

		// Sometimes gib

	case MOD_BULLET:
	case MOD_STING:

		if ( G_Random( 100 ) < damage * 10 )
			return qtrue;

		break;

	case MOD_BLUNDERBUSS:

		if ( G_Random( 1000 ) < damage )
			return qtrue;

		break;

	case MOD_PLASMABEAM:

		if ( G_Random( 100 ) < damage * 5 )
			return qtrue;

		break;

		// Never gib

	case MOD_LIFEDRAIN:
	case MOD_SLIME:
	case MOD_LAVA:
	case MOD_GAS:
	case MOD_GAS_BLOCKABLE:
	case MOD_POISON:
	case MOD_FIRE:
	case MOD_FIRE_BLOCKABLE:
	case MOD_SLING:
	case MOD_DROWN:
	case MOD_EYEBEAM:
	case MOD_ON_FIRE:
	case MOD_FALLING:
	case MOD_RADIATION:
	case MOD_ELECTRICWATER:
		return qfalse;
	}

	// Default is random based on how much damage done

	if ( G_Random( 100 ) < damage * 2 )
		return qtrue;

	return qfalse;
}

str Sentient::GetBloodSpurtName( void ) {
	return "blood_spray.tik";
}

str Sentient::GetBloodSplatName( void ) {
	str   blood_splat_name;
	float r = G_Random();

	if ( blood_model == "blood_spray.tik" ) {
		if ( r < 0.1666f )
			blood_splat_name = "blood1_decal";
		else if ( r < 0.333f )
			blood_splat_name = "blood2_decal";
		else if ( r < 0.5f )
			blood_splat_name = "blood3_decal";
		else if ( r < 0.666f )
			blood_splat_name = "blood4_decal";
		else if ( r < (double)0.833f )
			blood_splat_name = "blood5_decal";
		else
			blood_splat_name = "blood6_decal";
	} else if ( blood_model == "blood_spray_green.tik" ) {
		if ( r < 0.1666f )
			blood_splat_name = "g_blood1_decal";
		else if ( r < 0.333f )
			blood_splat_name = "g_blood2_decal";
		else if ( r < 0.5f )
			blood_splat_name = "g_blood3_decal";
		else if ( r < 0.666f )
			blood_splat_name = "g_blood4_decal";
		else if ( r < (double)0.833f )
			blood_splat_name = "g_blood5_decal";
		else
			blood_splat_name = "g_blood6_decal";
	} else if ( blood_model == "blood_spray_sparks.tik" ) {
		if ( r < 0.1666f )
			blood_splat_name = "o_blood1_decal";
		else if ( r < 0.333f )
			blood_splat_name = "o_blood2_decal";
		else if ( r < 0.5f )
			blood_splat_name = "o_blood3_decal";
		else if ( r < 0.666f )
			blood_splat_name = "o_blood4_decal";
		else if ( r < (double)0.833f )
			blood_splat_name = "o_blood5_decal";
		else
			blood_splat_name = "o_blood6_decal";
	}

	return blood_splat_name;
}

float Sentient::GetBloodSplatSize( void ) {
	float m;

	m = mass;

	if ( m < 50 )
		m = 50;
	else if ( m > 250 )
		m = 250;

	return ( 10 + ( m - 50 ) / 200 * 6 );
}

str Sentient::GetGibName( void ) {
	str gib_name;

	if ( blood_model == "blood_spray.tik" )
		gib_name = "fx_rgib";
	else if ( blood_model == "blood_spray_green.tik" )
		gib_name = "fx_ggib";
	else if ( blood_model == "blood_spray_sparks.tik" )
		gib_name = "fx_mgib";

	return gib_name;
}

int Sentient::NumInventoryItems( void ) {
	return inventory.NumObjects();
}

Item *Sentient::NextItem( Item *item ) {
	Item    *next_item;
	int      i;
	int      n;
	qboolean item_found = qfalse;

	if ( !item ) {
		item_found = qtrue;
	} else if ( !inventory.ObjectInList( item->entnum ) ) {
		error( "NextItem", "Item not in list" );
	}

	n = inventory.NumObjects();

	for ( i = 1; i <= n; i++ ) {
		next_item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		assert( next_item );

		if ( next_item->isSubclassOf( InventoryItem ) && item_found )
			return next_item;

		if ( next_item == item )
			item_found = qtrue;
	}

	return NULL;
}

Item *Sentient::PrevItem( Item *item ) {
	Item    *prev_item;
	int      i;
	int      n;
	qboolean item_found = qfalse;

	if ( !item ) {
		item_found = qtrue;
	} else if ( !inventory.ObjectInList( item->entnum ) ) {
		error( "NextItem", "Item not in list" );
	}

	n = inventory.NumObjects();

	for ( i = n; i >= 1; i-- ) {
		prev_item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		assert( prev_item );

		if ( prev_item->isSubclassOf( InventoryItem ) && item_found )
			return prev_item;

		if ( prev_item == item )
			item_found = qtrue;
	}

	return NULL;
}

void Sentient::DropInventoryItems( void ) {
	int   num;
	int   i;
	Item *item;

	// Drop any inventory items
	num = inventory.NumObjects();
	for ( i = num; i >= 1; i-- ) {
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );
		if ( item->isSubclassOf( InventoryItem ) ) {
			item->Drop();
		}
	}
}

qboolean Sentient::PowerupActive( void ) {
	if ( poweruptype && this->client ) {
		gi.SendServerCommand( edict - g_entities, "print \"You are already using a powerup\n\"" );
	}

	return (qboolean)poweruptype;
}

void Sentient::setModel( const char *mdl ) {
	// Rebind all active weapons

	DetachAllActiveWeapons();
	Entity::setModel( mdl );
	AttachAllActiveWeapons();
}

void Sentient::TurnOffShadow( Event *ev ) {
	edict->s.renderfx &= ~RF_SHADOW;
}

void Sentient::TurnOnShadow( Event *ev ) {
	edict->s.renderfx |= RF_SHADOW;
}

void Sentient::Archive( Archiver &arc ) {
	int i;
	int num;


	Animate::Archive( arc );

	inventory.Archive( arc );
	if ( arc.Saving() ) {
		num = ammo_inventory.NumObjects();
	} else {
		ammo_inventory.ClearObjectList();
	}
	arc.ArchiveInteger( &num );
	for ( i = 1; i <= num; i++ ) {
		Ammo *ptr;

		if ( arc.Loading() ) {
			ptr = new Ammo;
			ammo_inventory.AddObject( ptr );
		} else {
			ptr = ammo_inventory.ObjectAt( i );
		}
		arc.ArchiveObject( ptr );
	}

	arc.ArchiveSafePointer( &newWeapon );
	arc.ArchiveInteger( &poweruptype );
	arc.ArchiveInteger( &poweruptimer );

	arc.ArchiveInteger( &firing_frame );
	arc.ArchiveInteger( &firing_anim );
	arc.ArchiveVector( &offset_color );
	arc.ArchiveVector( &offset_delta );
	arc.ArchiveFloat( &offset_time );
	arc.ArchiveFloat( &charge_start_time );

	arc.ArchiveString( &blood_model );
	arc.ArchiveString( &mana_model );
	arc.ArchiveInteger( &blink_state );
	arc.ArchiveString( &blink_surface );
	arc.ArchiveFloat( &blink_delay );
	arc.ArchiveFloat( &knockback_multiplier );
	arc.ArchiveObjectPointer( (Class **)&breath_effect );

	immunities.Archive( arc );

	for ( i = 0; i < MAX_ACTIVE_WEAPONS; i++ ) {
		arc.ArchiveSafePointer( &activeWeaponList[i] );
	}
	arc.ArchiveSafePointer( &firing_weapon );

	arc.ArchiveVector( &gunoffset );
	arc.ArchiveVector( &eyeposition );
	arc.ArchiveInteger( &viewheight );
	arc.ArchiveInteger( &means_of_death );
	arc.ArchiveBoolean( &in_melee_attack );
	arc.ArchiveBoolean( &in_block );
	arc.ArchiveBoolean( &in_stun );

	arc.ArchiveBoolean( &on_fire );
	arc.ArchiveFloat( &on_fire_stop_time );
	arc.ArchiveFloat( &next_catch_on_fire_time );
	arc.ArchiveInteger( &on_fire_tagnums[0] );
	arc.ArchiveInteger( &on_fire_tagnums[1] );
	arc.ArchiveInteger( &on_fire_tagnums[2] );
	arc.ArchiveSafePointer( &fire_owner );

	arc.ArchiveBoolean( &attack_blocked );
	arc.ArchiveFloat( &attack_blocked_time );

	arc.ArchiveFloat( &max_mouth_angle );
	arc.ArchiveInteger( &max_gibs );

	arc.ArchiveObjectPointer( (Class **)&next_target );
	arc.ArchiveFloat( &target_value );
	arc.ArchiveFloat( &next_bleed_time );
	arc.ArchiveObjectPointer( (Class **)&syncTarget );
	arc.ArchiveBool( &mock_turtle_shell );
	arc.ArchiveObjectPointer( (Class **)&shell_ent );
}

void Sentient::ArchivePersistantData( Archiver &arc ) {
	int i;
	int num;

	// archive the inventory
	if ( arc.Saving() ) {
		// count up the total number
		num = inventory.NumObjects();
	} else {
		inventory.ClearObjectList();
	}
	// archive the number
	arc.ArchiveInteger( &num );
	// archive each item
	for ( i = 1; i <= num; i++ ) {
		str   name;
		int   amount;
		Item *item;

		if ( arc.Saving() ) {
			Entity *ent;

			ent = G_GetEntity( inventory.ObjectAt( i ) );
			if ( ent && ent->isSubclassOf( Item ) ) {
				item = (Item *)ent;
				name = item->model;
				amount = item->getAmount();
			} else {
				error( "ArchivePersistantData", "Non Item in inventory\n" );
			}
		}
		arc.ArchiveString( &name );
		arc.ArchiveInteger( &amount );
		if ( arc.Loading() ) {
			item = giveItem( name, amount );
			item->CancelEventsOfType( EV_Weapon_GiveStartingAmmo );
		}
	}

	// archive the ammo inventory
	if ( arc.Saving() ) {
		// count up the total number
		num = ammo_inventory.NumObjects();
	} else {
		ammo_inventory.ClearObjectList();
	}
	// archive the number
	arc.ArchiveInteger( &num );
	// archive each item
	for ( i = 1; i <= num; i++ ) {
		str   name;
		int   amount;
		int   maxamount;
		Ammo *ptr;

		if ( arc.Saving() ) {
			ptr = ammo_inventory.ObjectAt( i );
			name = ptr->getName();
			amount = ptr->getAmount();
			maxamount = ptr->getMaxAmount();
		}
		arc.ArchiveString( &name );
		arc.ArchiveInteger( &amount );
		arc.ArchiveInteger( &maxamount );
		if ( arc.Loading() ) {
			GiveAmmo( name, amount, maxamount );
		}
	}

	for ( i = 0; i < MAX_ACTIVE_WEAPONS; i++ ) {
		str name;
		if ( arc.Saving() ) {
			if ( activeWeaponList[i] ) {
				name = activeWeaponList[i]->getName();
			} else {
				name = "none";
			}
		}
		arc.ArchiveString( &name );
		if ( arc.Loading() ) {
			if ( name != "none" ) {
				Weapon *weapon;
				weapon = (Weapon *)FindItem( name );
				if ( weapon && weapon->isSubclassOf( Weapon ) ) {
					ChangeWeapon( weapon, (weaponhand_t)i );
				}
			}
		}
	}

	arc.ArchiveFloat( &health );
	arc.ArchiveFloat( &max_health );
}

void Sentient::DoubleArmor( void ) {
	int i, n;

	n = inventory.NumObjects();

	for ( i = 1; i <= n; i++ ) {
		Item *item;
		item = (Item *)G_GetEntity( inventory.ObjectAt( i ) );

		if ( item->isSubclassOf( Armor ) )
			item->setAmount( item->getAmount() * 2 );
	}
}

void Sentient::WeaponKnockedFromHands( void ) {
	str realname;

	realname = GetRandomAlias( "snd_lostweapon" );
	if ( realname.length() > 1 ) {
		Sound( realname.c_str(), CHAN_VOICE );
	} else {
		Sound( "snd_pain", CHAN_VOICE );
	}
}

void Sentient::AddImmunity( Event *ev ) {
	str immune_string;
	int new_immunity;
	int number_of_immunities;
	int i;


	number_of_immunities = ev->NumArgs();

	for ( i = 1; i <= number_of_immunities; i++ ) {
		immune_string = ev->GetString( i );

		new_immunity = MOD_string_to_int( immune_string );

		if ( new_immunity != -1 )
			immunities.AddUniqueObject( new_immunity );
	}
}

void Sentient::RemoveImmunity( Event *ev ) {
	str immune_string;
	int old_immunity;
	int number_of_immunities;
	int i;


	number_of_immunities = ev->NumArgs();

	for ( i = 1; i <= number_of_immunities; i++ ) {
		immune_string = ev->GetString( i );

		old_immunity = MOD_string_to_int( immune_string );

		if ( old_immunity != -1 && immunities.ObjectInList( old_immunity ) )
			immunities.RemoveObject( old_immunity );
	}
}

qboolean Sentient::Immune( int meansofdeath ) {
	int number_of_immunities, i;

	number_of_immunities = immunities.NumObjects();

	for ( i = 1; i <= number_of_immunities; i++ ) {
		if ( meansofdeath == immunities.ObjectAt( i ) )
			return qtrue;
	}

	return qfalse;
}

Ammo *Sentient::FindAmmoByName( str name ) {
	int count, i;

	count = ammo_inventory.NumObjects();

	for ( i = 1; i <= count; i++ ) {
		Ammo *ammo = ammo_inventory.ObjectAt( i );
		if ( name == ammo->getName() ) {
			return ammo;
		}
	}
	return NULL;
}

int Sentient::AmmoIndex( str type ) {
	Ammo *ammo;

	ammo = FindAmmoByName( type );

	if ( ammo )
		return ammo->getIndex();
	else
		return 0;
}

int Sentient::AmmoCount( str type ) {
	Ammo *ammo;

	if ( isSubclassOf( Player ) ) {
		Player *player;

		player = (Player *)this;
		return player->GetMana();
	}

	if ( !type.length() )
		return 0;

	ammo = FindAmmoByName( type );

	if ( ammo )
		return ammo->getAmount();
	else
		return 0;
}

int Sentient::MaxAmmoCount( str type ) {
	Ammo *ammo;

	ammo = FindAmmoByName( type );

	if ( ammo )
		return ammo->getMaxAmount();
	else
		return 0;
}

void Sentient::GiveAmmo( str type, int amount, int maxamount ) {
	if ( isSubclassOf( Player ) ) {
		Player *player;

		player = (Player *)this;
		player->mana += amount;
		if ( player->mana > player->max_mana ) {
			player->mana = player->max_mana;
		}
	}
}

int Sentient::UseAmmo( str type, float amount ) {
	int count, i;

	if ( isSubclassOf( Player ) ) {
		Player *player;

		player = (Player *)this;
		player->UseMana( amount );
		return player->GetMana();
	}

	count = ammo_inventory.NumObjects();

	for ( i = 1; i <= count; i++ ) {
		Ammo *ammo = ammo_inventory.ObjectAt( i );
		if ( type == ammo->getName() ) {
			int ammo_amount = ammo->getAmount();

			// Less ammo than what we specified to use
			if ( ammo_amount < amount ) {
				ammo->setAmount( 0 );
				return ammo_amount;
			} else {
				ammo->setAmount( ammo->getAmount() - (int)amount );
				return (int)amount;
			}
		}
	}
	return 0;
}

void Sentient::JumpXY( Event *ev ) {
	float  forwardmove;
	float  sidemove;
	float  distance;
	float  time;
	float  speed;
	Vector yaw_forward;
	Vector yaw_left;

	forwardmove = ev->GetFloat( 1 );
	sidemove = ev->GetFloat( 2 );
	speed = ev->GetFloat( 3 );

	Vector( 0, angles.y, 0 ).AngleVectors( &yaw_forward, &yaw_left );

	velocity = yaw_forward * forwardmove - yaw_left * sidemove;
	distance = velocity.length();
	velocity *= speed / distance;
	time = distance / speed;
	velocity[2] = sv_gravity->integer * time * 0.5f;
}

void Sentient::MeleeAttackStart( Event *ev ) {
	in_melee_attack = qtrue;
}

void Sentient::MeleeAttackEnd( Event *ev ) {
	in_melee_attack = qfalse;
}

void Sentient::BlockStart( Event *ev ) {
	in_block = qtrue;
}

void Sentient::BlockEnd( Event *ev ) {
	in_block = qfalse;
}

void Sentient::StunStart( Event *ev ) {
	in_stun = qtrue;
}

void Sentient::StunEnd( Event *ev ) {
	in_stun = qfalse;
}

void Sentient::ListInventory( void ) {
	int i, count;

	// Display normal inventory
	count = inventory.NumObjects();

	gi.Printf( "'Name' : 'Amount'\n" );

	for ( i = 1; i <= count; i++ ) {
		int   entnum = inventory.ObjectAt( i );
		Item *item = (Item *)G_GetEntity( entnum );
		gi.Printf( "'%s' : '%d'\n", item->getName().c_str(), item->getAmount() );
	}

	// Display ammo inventory
	count = ammo_inventory.NumObjects();

	for ( i = 1; i <= count; i++ ) {
		Ammo *ammo = ammo_inventory.ObjectAt( i );
		gi.Printf( "'%s' : '%d'\n", ammo->getName().c_str(), ammo->getAmount() );
	}
}

void Sentient::SetAttackBlocked( qboolean blocked ) {
	attack_blocked = blocked;
	attack_blocked_time = level.time;
}

void Sentient::SetMaxMouthAngle( Event *ev ) {
	max_mouth_angle = ev->GetFloat( 1 );
}

void Sentient::TryLightOnFire( int meansofdeath, Entity *attacker ) {
	float       chance;
	float       min_time;
	float       add_time;
	float       scale;
	int         i;
	int         number_of_tags;
	int         number_of_fires_to_add;
	const char *tag_name;
	Event      *event;
	char        model_name[40];

	if ( com_blood->integer ) {
		switch ( meansofdeath ) {
		case MOD_LAVA:
		case MOD_BLUNDERBUSS:
		case MOD_FIRESWORD:
			chance = 1.0;
			break;

		case MOD_EYEBEAM:
			chance = 0.05;
			break;

		default:
			chance = 0.2;
			break;
		}

		// Get some values based on whether or not the sentient is a player or an actor

		if ( this->isSubclassOf( Player ) ) {
			min_time = 4;
			add_time = 2;
		} else {
			min_time = 8;
			add_time = 4;
		}

		if ( !Immune( MOD_ON_FIRE ) && !Immune( MOD_EYEBEAM ) ) {
			// See if we should catch the victim on fire

			if ( G_Random() < chance ) {
				if ( !on_fire ) {
					if ( ( meansofdeath == MOD_FIRE ) || ( meansofdeath == MOD_FIRESWORD ) || ( meansofdeath == MOD_LAVA ) || ( meansofdeath == MOD_BLUNDERBUSS ) )
						sprintf( fire_model, "fx_catchfire.tik" );
					else
						sprintf( fire_model, "fx_eyebeamfire.tik" );
				}

				if ( mass >= 200 )
					number_of_fires_to_add = 3;
				else if ( mass >= 100 )
					number_of_fires_to_add = 2;
				else
					number_of_fires_to_add = 1;

				if ( mass >= 300 )
					scale = 1.75;
				else if ( mass > 200 )
					scale = 1.25;
				else
					scale = 1;

				number_of_tags = gi.NumTags( edict->s.modelindex );
				if ( number_of_tags ) {
					for ( i = 0; i < number_of_fires_to_add; i++ ) {
						if ( !on_fire || ( G_Random() < chance ) ) {
							if ( on_fire_tagnums[i] >= 0 ) {
								tag_name = gi.Tag_NameForNum( edict->s.modelindex, on_fire_tagnums[i] );

								event = new Event( EV_RemoveAttachedModel );
								event->AddString( tag_name );
								event->AddFloat( 0 );
								sprintf( model_name, "models/%s", fire_model );
								event->AddString( model_name );
								ProcessEvent( event );
							}

							on_fire_tagnums[i] = (int)G_Random( number_of_tags );
							tag_name = gi.Tag_NameForNum( edict->s.modelindex, on_fire_tagnums[i] );

							event = new Event( EV_AttachModel );
							event->AddString( fire_model );
							event->AddString( tag_name );
							event->AddFloat( scale );
							ProcessEvent( event );
						}
					}

					if ( !on_fire ) {
						on_fire = qtrue;
						fire_owner = attacker;
						PostEvent( EV_Sentient_OnFire, FRAMETIME );
						next_catch_on_fire_time = level.time + .15 + G_Random( .2 );
						on_fire_stop_time = level.time + min_time + G_Random( add_time );
					}
				}
			}
		}
	}
}

void Sentient::OnFire( Event *ev ) {
	float damage;

	// See if we should stop being on fire

	if ( !on_fire || on_fire_stop_time <= level.time ||
		( gi.pointcontents( origin, 0 ) & CONTENTS_WATER ) ||
		( gi.pointcontents( origin, 0 ) & CONTENTS_SLIME ) ) {
		// Stop the fire

		ProcessEvent( EV_Sentient_StopOnFire );
		return;
	}

	// Cause a little bit of damage

	if ( this->isSubclassOf( Player ) )
		damage = 0.15;
	else
		damage = 0.3;

	Damage( fire_owner, fire_owner, damage, vec_zero, vec_zero, vec_zero, 0, 0, MOD_ON_FIRE );

	// Try to set other sentients on fire

	if ( next_catch_on_fire_time <= level.time ) {
		if ( !strcmp( fire_model, "fx_catchfire.tik" ) )
			MeleeAttack( centroid, centroid, 0.05, fire_owner, MOD_FIRE, maxs[0] + 10, -maxs[2] / 2, maxs[2] / 2, 0, qfalse );
		else
			MeleeAttack( centroid, centroid, 0.05, fire_owner, MOD_EYEBEAM, maxs[0] + 10, -maxs[2] / 2, maxs[2] / 2, 0, qfalse );
		next_catch_on_fire_time = level.time + .15 + G_Random( .2 );
	}

	// Call this event again next frame

	PostEvent( EV_Sentient_OnFire, FRAMETIME );
}

void Sentient::StopOnFire( Event *ev ) {
	int         i;
	const char *tag_name;
	Event      *event;
	char        model_name[40];


	for ( i = 0; i < 3; i++ ) {
		if ( on_fire_tagnums[i] >= 0 ) {
			tag_name = gi.Tag_NameForNum( edict->s.modelindex, on_fire_tagnums[i] );

			event = new Event( EV_RemoveAttachedModel );
			event->AddString( tag_name );
			event->AddFloat( 0 );
			sprintf( model_name, "models/%s", fire_model );
			event->AddString( model_name );
			ProcessEvent( event );

			on_fire_tagnums[i] = -1;
		}
	}

	on_fire = qfalse;
	CancelEventsOfType( EV_Sentient_OnFire );
}

void Sentient::Loaded( void ) {
	Entity *ent;
	int     i, j;

	for ( i = 0; i < MAX_MODEL_CHILDREN; i++ ) {
		if ( children[i] == ENTITYNUM_NONE ) {
			continue;
		}

		ent = G_GetEntity( children[i] );
		if ( !ent || ( ( ent->model != "models/fx_eyebeamfire.tik" ) && ( ent->model != "models/fx_catchfire.tik" ) ) ) {
			continue;
		}

		for ( j = 0; j < 3; j++ ) {
			if ( ent->edict->s.tag_num == on_fire_tagnums[j] ) {
				break;
			}
		}

		if ( !on_fire || ( j == 3 ) ) {
			ent->PostEvent( EV_Remove, 0 );
		} else if ( ent->model == "models/fx_eyebeamfire.tik" ) {
			strcpy( fire_model, "fx_eyebeamfire.tik" );
		}
	}
}

void Sentient::IceBreathe( Event *ev ) {
	Event *event;

	event = new Event( EV_Anim );

	if ( !breath_effect ) {
		breath_effect = new Animate;
		breath_effect->setModel( "fx_alicebreath.tik" );
		breath_effect->attach( entnum, gi.Tag_NumForName( edict->s.modelindex, "tag_mouth" ), qtrue, vec_zero );
	}

	if ( ev->GetInteger( 1 ) )
		event->AddString( "ice_on" );
	else
		event->AddString( "ice_off" );

	breath_effect->ProcessEvent( event );
}

Item *Sentient::altarGiveItem( str itemname, int amount ) {
	ClassDef *cls;
	Item     *item;
	qboolean  set_the_model = qfalse;

	cls = getClass( itemname );
	if ( !cls ) {
		SpawnArgs args;

		// if that didn't work lets try to resolve it as a model
		args.setArg( "model", itemname );

		cls = args.getClassDef();
		if ( !cls ) {
			gi.DPrintf( "No item called '%s'\n", itemname.c_str() );
			return NULL;
		}
		set_the_model = qtrue;
	}
	assert( cls );
	item = (Item *)cls->newInstance();

	if ( !item ) {
		gi.DPrintf( "Could not spawn an item called '%s'\n", itemname.c_str() );
		return NULL;
	}

	if ( !item->isSubclassOf( Item ) ) {
		gi.DPrintf( "Could not spawn an item called '%s'\n", itemname.c_str() );
		delete item;
		return NULL;
	}

	if ( set_the_model ) {
		// Set the model
		item->setModel( itemname );
	}

	item->SetOwner( this );
	item->ProcessPendingEvents();
	item->setAmount( amount );

	AddItem( item );

	if ( item->isSubclassOf( Weapon ) ) {
		// Post an event to give the ammo to the sentient
		Event *ev1;

		ev1 = new Event( EV_Weapon_GiveStartingAmmo );
		ev1->AddEntity( this );
		item->PostEvent( ev1, FRAMETIME );
	}

	if ( item->isSubclassOf( InventoryItem ) ) {
		Event *ev1;

		ev1 = new Event( EV_InventoryItem_Use );
		ev1->AddEntity( this );
		item->ProcessEvent( ev1 );
	}

	return item;
}

void Sentient::SpawnBloodyGibs( Event *ev ) {
	Vector   dir;
	str      blood_splat_name;
	str      gib_name;
	str      real_gib_name;
	int      number_of_gibs;
	float    scale;
	Animate *ent;
	float    blood_splat_size;
	float    length;
	trace_t  trace;

	if ( !com_blood->integer )
		return;

	//if ( GetActorFlag( ACTOR_FLAG_FADING_OUT ) )
	//	return;

	gib_name = GetGibName();

	if ( !gib_name.length() )
		return;

	// Determine the number of gibs to spawn

	if ( ev->NumArgs() > 0 ) {
		number_of_gibs = ev->GetInteger( 1 );
	} else {
		if ( max_gibs == 0 )
			return;

		if ( deadflag )
			number_of_gibs = (int)G_Random( max_gibs / 2 ) + 1;
		else
			number_of_gibs = (int)G_Random( max_gibs ) + 1;
	}

	// Make sure we don't have too few or too many gibs

	if ( number_of_gibs <= 0 || number_of_gibs > 9 )
		return;

	if ( ev->NumArgs() > 1 ) {
		scale = ev->GetFloat( 2 );
	} else {
		// Calculate a good scale value

		if ( mass <= 50 )
			scale = 1.0;
		else if ( mass <= 100 )
			scale = 1.1;
		else if ( mass <= 250 )
			scale = 1.2;
		else
			scale = 1.3;
	}

	// Spawn the gibs

	real_gib_name = gib_name;
	real_gib_name += number_of_gibs;
	real_gib_name += ".tik";

	ent = new Animate;
	ent->setModel( real_gib_name.c_str() );
	ent->setScale( scale );
	ent->setOrigin( centroid );
	ent->RandomAnimate( "idle" );
	ent->PostEvent( EV_Remove, 1 );

	Sound( "snd_decap", CHAN_BODY, 1, 300 );

	// Add blood splats near feet

	blood_splat_name = GetBloodSplatName();
	blood_splat_size = GetBloodSplatSize() * 2;

	if ( blood_splat_name.length() ) {
		dir = origin - centroid;
		dir.z -= 50;
		dir.x += G_CRandom( 20 );
		dir.y += G_CRandom( 20 );

		length = dir.length();

		dir.normalize();

		dir = dir * ( length + 10 );

		trace = G_Trace( centroid, vec_zero, vec_zero, centroid + dir, (Entity *)NULL, MASK_DEADSOLID, qfalse, "AddBloodSpurt" );

		if ( trace.fraction < 1 ) {
			Decal *decal = new Decal;
			decal->setShader( blood_splat_name );
			decal->setOrigin( Vector( trace.endpos ) + ( Vector( trace.plane.normal ) * 0.2 ) );
			decal->setDirection( trace.plane.normal );
			decal->setOrientation( 0 );
			decal->setRadius( blood_splat_size + G_Random( blood_splat_size ) );
		}
	}
}

void Sentient::SetMaxGibs( Event *ev ) {
	max_gibs = ev->GetInteger( 1 );
}

void Sentient::WeaponScaleEvent( Event *ev ) {
	if ( ev->NumArgs() >= 1 ) {
		Weapon *weapon = activeWeaponList[WEAPON_RIGHT];

		if ( weapon )
			weapon->edict->s.scale = ev->GetFloat( 1 );
	}
}

void Sentient::SetManaType( Event *ev ) {
	str size;

	size = ev->GetString( 1 );

	if ( !Q_stricmp( size, "small" ) )
		mana_model = "w_me_small.tik";
	else if ( !Q_stricmp( size, "medium" ) )
		mana_model = "w_me_medium.tik";
	else if ( !Q_stricmp( size, "large" ) )
		mana_model = "w_me_large.tik";
	else if ( !Q_stricmp( size, "super" ) )
		mana_model = "w_me_super.tik";
	else
		mana_model = "";

	if ( mana_model.length() ) {
		str name = "models/" + mana_model;

		CacheResource( name.c_str(), this );
	}
}

void Sentient::Freeze( Event *ev ) {
	if ( ev->GetInteger( 1 ) ) {
		Sound( "sound\\character\\shared\\freeze_death.wav" );
		edict->s.renderfx2 |= RF2_FROZEN;
		poweruptype |= POWERUP_FROZEN;
	} else {
		Sound( "sound\\character\\shared\\unfreeze.wav" );
		edict->s.renderfx2 &= ~RF2_FROZEN;
		poweruptype &= ~POWERUP_FROZEN;
	}
}

void Sentient::ReticleSize( Event *ev ) {
	reticle_size = ev->GetFloat( 1 );
}

void Sentient::KnockbackMultiplier( Event *ev ) {
	knockback_multiplier = ev->GetFloat( 1 );
}

void Sentient::WeaponAnimation( Event *ev ) {
	Animate *weapon;

	weapon = activeWeaponList[WEAPON_RIGHT];
	if ( !weapon ) {
		int num;
		int i;

		num = numchildren;
		for ( i = 0; ( i < MAX_MODEL_CHILDREN ) && num; i++ ) {
			Entity *ent;

			if ( children[i] == ENTITYNUM_NONE ) {
				continue;
			}

			ent = G_GetEntity( children[i] );
			if ( !Q_stricmp( ent->edict->entname, "weapon" ) ) {
				weapon = (Animate *)ent;
			}
			num--;
		}
	}

	if ( weapon ) {
		const char *anim;

		anim = ev->GetString( 1 );
		if ( weapon->HasAnim( anim ) ) {
			weapon->RandomAnimate( anim );
		}
	}
}

void Sentient::SetBlinkInfo( Event *ev ) {
	float blink_time;

	if ( !isSubclassOf( Player ) )
		return;

	if ( ev->NumArgs() > 0 ) {
		blink_surface = ev->GetString( 1 );

		if ( ev->NumArgs() > 1 )
			blink_delay = ev->GetFloat( 2 );

		blink_time = ( G_Random() + 0.5 ) * blink_delay;
		PostEvent( new Event( EV_Sentient_DoBlink ), blink_time );
	}
}

void Sentient::SetPowerup( Event *ev ) {
	poweruptype = ev->GetFloat( 1 );
}

void Sentient::FloorDecal( Event *ev ) {
	str           shader_name;
	str           tag_name;
	Vector        start;
	Vector        end;
	float         size = 32;
	trace_t       trace;
	orientation_t orient;

	shader_name = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		size = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 ) {
		tag_name = ev->GetString( 3 );
		GetTag( tag_name.c_str(), &orient );
		start = orient.origin;
	} else {
		start = origin;
	}

	start.z += 1;
	end = start;
	end.z -= 25;

	trace = G_Trace( start, vec_zero, vec_zero, end, this, MASK_DEADSOLID, qfalse, "FloorDecal" );

	if ( !trace.allsolid && trace.entityNum == ENTITYNUM_WORLD ) {
		Decal *decal = new Decal;
		decal->setShader( shader_name );
		decal->setOrigin( trace.endpos );
		decal->setDirection( trace.plane.normal );
		decal->setOrientation( angles[YAW] );
		decal->setRadius( size );
	}
}

void Sentient::WeaponHideEvent( Event *ev ) {
	Weapon  *weapon;
	qboolean hide;

	weapon = activeWeaponList[WEAPON_RIGHT];
	hide = qtrue;
	if ( ev->NumArgs() > 0 )
		hide = (qboolean)ev->GetBoolean( 1 );

	if ( weapon ) {
		if ( hide )
			weapon->hideModel();
		else if ( !weapon->EventPending( EV_Show ) )
			weapon->showModel();
	}
}

void Sentient::SyncAnim( Event *ev ) {
	if ( syncTarget ) {
		orientation_t orient;

		syncTarget->GetTag( ev->GetString( 1 ), &orient );
		setOrigin( orient.origin );
		MatrixToEulerAngles( orient.axis, angles );
		setAngles( angles );
		syncTarget = NULL;
	}
}

void Sentient::GetStateAnims( Container<const char *> *c ) {
}

void Sentient::CheckAnimations( Event *ev ) {
	int                     i, j;
	Container<const char *> co;
	const char             *cs;

	GetStateAnims( &co );

	gi.DPrintf( "Unused Animations in TIKI\n" );
	gi.DPrintf( "-------------------------\n" );
	for ( i = 0; i < NumAnims(); i++ ) {
		const char *c;

		c = gi.Anim_NameForNum( edict->s.modelindex, i );

		for ( j = 1; j <= co.NumObjects(); j++ ) {
			cs = co.ObjectAt( j );

			if ( !Q_stricmp( c, cs ) ) {
				goto out;
			} else if ( !Q_stricmpn( c, cs, strlen( cs ) ) ) { // partial match
				int state_len = strlen( cs );

				// Animation in tik file is longer than the state machine's anim
				if ( strlen( c ) > state_len ) {
					if ( c[state_len] != '_' ) { // If next character is an '_' then no match
						goto out;
					}
				} else {
					goto out;
				}
			}
		}
		// No match made
		gi.DPrintf( "%s used in TIK file but not statefile\n", c );
out:;
	}

	gi.DPrintf( "Unknown Animations in Statefile\n" );
	gi.DPrintf( "-------------------------------\n" );
	for ( j = 1; j <= co.NumObjects(); j++ ) {
		if ( !HasAnim( co.ObjectAt( j ) ) ) {
			gi.DPrintf( "%s in statefile is not in TIKI\n", co.ObjectAt( j ) );
		}
	}
}

void Sentient::ReceivedItem( Item *item ) {
}

void Sentient::RemovedItem( Item *item ) {
}

int Sentient::GetPowerupType( void ) {
	return poweruptype;
}

void Sentient::DoBlink( Event *ev ) {
	float blink_time;

	if ( poweruptype ) {
		PostEvent( EV_Sentient_DoBlink, blink_delay );
		return;
	}

	if ( blink_state ) {
		blink_time = ( G_Random() + 0.5 ) * blink_delay;
		SurfaceCommand( blink_surface.c_str(), "-skin1" );
		PostEvent( EV_Sentient_DoBlink, blink_time );
	} else {
		SurfaceCommand( blink_surface.c_str(), "+skin1" );
		PostEvent( EV_Sentient_DoBlink, 0.15f );
	}

	blink_state = !blink_state;
}

void Sentient::setSyncTarget( Sentient *target ) {
	syncTarget = target;
}
