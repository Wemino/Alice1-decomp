//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Source file for Weapon class.  The weapon class is the base class for
// all weapons in Sin.  Any entity created from a class derived from the weapon
// class will be usable by any Sentient (players and monsters) as a weapon.
//

#include "weapon.h"
#include "item.h"
#include "player.h"
#include "sentient.h"
#include "weaputils.h"
#include "worldspawn.h"
#include "debuglines.h"
#include "g_phys.h"

Event EV_Weapon_Shoot
	(
	"shoot",
	EV_DEFAULT,
	"S",
	"mode",
	"Shoot the weapon"
	);

Event EV_Weapon_DoneRaising
	(
	"ready",
	EV_DEFAULT,
	NULL,
	NULL,
	"Signals the end of the ready animation so the weapon can be used"
	);

Event EV_Weapon_DoneFiring
	(
	"donefiring",
	EV_DEFAULT,
	NULL,
	NULL,
	"Signals the end of the fire animation"
	);

Event EV_Weapon_Idle
	(
	"idle",
	EV_DEFAULT,
	NULL,
	NULL,
	"Puts the weapon into an idle state"
	);

Event EV_Weapon_SecondaryUse
	(
	"secondaryuse",
	EV_DEFAULT,
	NULL,
	NULL,
	"Puts the weapon into its secondary mode of operation"
	);

Event EV_Weapon_DoneReloading
	(
	"donereloading",
	EV_DEFAULT,
	NULL,
	NULL,
	"Signals the end of the reload animation"
	);

Event EV_Weapon_SetAmmoClipSize
	(
	"clipsize",
	EV_DEFAULT,
	"i",
	"ammoClipSize",
	"Set the amount of rounds a clip of the weapon holds"
	);

Event EV_Weapon_SetAmmoInClip
	(
	"ammo_in_clip",
	EV_DEFAULT,
	"i",
	"ammoInClip",
	"Set the amount of ammo in the clip"
	);

Event EV_Weapon_ProcessModelCommands
	(
	"process_mdl_cmds",
	EV_DEFAULT,
	NULL,
	NULL,
	"Forces a processing of the init commands for the model"
	);

Event EV_Weapon_SetMaxRange
	(
	"maxrange",
	EV_DEFAULT,
	"f",
	"maxRange",
	"Set the maximum range of a weapon so the AI knows how to use it"
	);

Event EV_Weapon_SetMinRange
	(
	"minrange",
	EV_DEFAULT,
	"f",
	"minRange",
	"Set the minimum range of a weapon so the AI knows how to use it"
	);

Event EV_Weapon_ActionIncrement
	(
	"actionincrement",
	EV_DEFAULT,
	"i",
	"actionLevelIncrement",
	"Set the action level increment of the weapon.\nWhen the weapon is fired, it will raise the action level by this amount"
	);

Event EV_Weapon_NotDroppable
	(
	"notdroppable",
	EV_DEFAULT,
	NULL,
	NULL,
	"Makes a weapon not droppable"
	);

Event EV_Weapon_SetAimAnim
	(
	"setaimanim",
	EV_DEFAULT,
	"si",
	"aimAnimation aimFrame",
	"Set the aim animation and frame for when a weapon fires"
	);

Event EV_Weapon_SetFireType
	(
	"firetype",
	EV_DEFAULT,
	"s",
	"firingType",
	"Set the firing type of the weapon (projectile or bullet)"
	);

Event EV_Weapon_SetProjectile
	(
	"projectile",
	EV_DEFAULT,
	"s",
	"projectileModel",
	"Set the model of the projectile that this weapon fires"
	);

Event EV_Weapon_SetBulletDamage
	(
	"bulletdamage",
	EV_DEFAULT,
	"f",
	"bulletDamage",
	"Set the damage that the bullet causes"
	);

Event EV_Weapon_SetBulletKnockback
	(
	"bulletknockback",
	EV_DEFAULT,
	"f",
	"bulletKnockback",
	"Set the knockback that the bullet causes"
	);

Event EV_Weapon_SetBulletCount
	(
	"bulletcount",
	EV_DEFAULT,
	"f",
	"bulletCount",
	"Set the number of bullets this weapon shoots when fired"
	);

Event EV_Weapon_SetBulletRange
	(
	"bulletrange",
	EV_DEFAULT,
	"f",
	"bulletRange",
	"Set the range of the bullets"
	);

Event EV_Weapon_SetBulletSpread
	(
	"bulletspread",
	EV_DEFAULT,
	"ff",
	"bulletSpreadX bulletSpreadY",
	"Set the max spread of the bullet in the x and y axis"
	);

Event EV_Weapon_SetRange
	(
	"range",
	EV_DEFAULT,
	"f",
	"range",
	"Set the range of the weapon"
	);

Event EV_Weapon_Hand
	(
	"hand",
	EV_DEFAULT,
	"s",
	"weaponHand",
	"Set the hand the weapon can be wielded in (lefthand, righthand, both, or any)"
	);

Event EV_Weapon_Alternate
	(
	"alternate",
	EV_DEFAULT,
	"SSSSSSSS",
	"arg1 arg2 arg3 arg4 arg5 arg6 arg7 arg8",
	"Set the alternate mode of the weapon, by passing commands through"
	);

Event EV_Weapon_AmmoType
	(
	"ammotype",
	EV_DEFAULT,
	"s",
	"name",
	"Set the type of ammo this weapon uses"
	);

Event EV_Weapon_StartAmmo
	(
	"startammo",
	EV_DEFAULT,
	"i",
	"amount",
	"Set the starting ammo of this weapon"
	);

Event EV_Weapon_AmmoRequired
	(
	"ammorequired",
	EV_DEFAULT,
	"f",
	"amount",
	"Set the amount of ammo this weapon requires to fire"
	);

Event EV_Weapon_MaxChargeTime
	(
	"maxchargetime",
	EV_DEFAULT,
	"i",
	"time",
	"Set the maximum time the weapon may be charged up"
	);

Event EV_Weapon_GiveStartingAmmo
	(
	"startingammotoowner",
	EV_DEFAULT,
	NULL,
	NULL,
	"Internal event used to give ammo to the owner of the weapon"
	);

Event EV_Weapon_AutoAim
	(
	"autoaim",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turn on auto aiming for the weapon"
	);

Event EV_Weapon_Crosshair
	(
	"crosshair",
	EV_DEFAULT,
	"b",
	"bool",
	"Turn on/off the crosshair for this weapon"
	);

Event EV_Weapon_TorsoAim
	(
	"torsoaim",
	EV_DEFAULT,
	"f",
	"range",
	"Turn on/off the torsoaim for this weapon (0/1) or set ballistic range(>1)"
	);

Event EV_Weapon_SetQuiet
	(
	"quiet",
	EV_DEFAULT,
	NULL,
	NULL,
	"Makes the weapon make no noise."
	);

Event EV_Weapon_SetLoopFire
	(
	"loopfire",
	EV_DEFAULT,
	NULL,
	NULL,
	"Makes the weapon fire by looping the fire animation."
	);

Event EV_Weapon_LeftAttachToTag
	(
	"leftattachtotag",
	EV_DEFAULT,
	"s",
	"tagname",
	"Set the name of the tag to attach this to it's owner when wielded in the left hand."
	);

Event EV_Weapon_RightAttachToTag
	(
	"rightattachtotag",
	EV_DEFAULT,
	"s",
	"tagname",
	"Set the name of the tag to attach this to it's owner when wielded in the right hand."
	);

Event EV_Weapon_DualAttachToTag
	(
	"dualattachtotag",
	EV_DEFAULT,
	"s",
	"tagname",
	"Set the name of the tag to attach this to it's owner when wielded dual handed."
	);

Event EV_Weapon_HolsterTagLeft
	(
	"leftholstertag",
	EV_DEFAULT,
	"s",
	"tagname",
	"Set the name of the tag to attach this to when the weapon is put away from the left hand."
	);

Event EV_Weapon_HolsterTagRight
	(
	"rightholstertag",
	EV_DEFAULT,
	"s",
	"tagname",
	"Set the name of the tag to attach this to when the weapon is put away from the right hand."
	);

Event EV_Weapon_HolsterTagDual
	(
	"dualholstertag",
	EV_DEFAULT,
	"s",
	"tagname",
	"Set the name of the tag to attach this to when the weapon is put away from dual handed"
	);

Event EV_Weapon_LeftHolsterAngles
	(
	"leftholsterangles",
	EV_DEFAULT,
	"v",
	"angles",
	"Set the angles of this weapon when it's attached to the left holster"
	);

Event EV_Weapon_RightHolsterAngles
	(
	"rightholsterangles",
	EV_DEFAULT,
	"v",
	"angles",
	"Set the angles of this weapon when it's attached to the right holster"
	);

Event EV_Weapon_DualHolsterAngles
	(
	"dualholsterangles",
	EV_DEFAULT,
	"v",
	"angles",
	"Set the angles of this weapon when it's attached to the dual holster"
	);

Event EV_Weapon_HolsterScale
	(
	"holsterscale",
	EV_DEFAULT,
	"f",
	"scale",
	"Set the scale of the weapon when it's attached to the holster"
	);

Event EV_Weapon_AutoPutaway
	(
	"autoputaway",
	EV_DEFAULT,
	"b",
	"bool",
	"Set the weapon to be automatically put away when out of ammo"
	);

Event EV_Weapon_UseNoAmmo
	(
	"usenoammo",
	EV_DEFAULT,
	"b",
	"bool",
	"Set the weapon to be able to be used when it's out of ammo"
	);

Event EV_Weapon_SetMeansOfDeath
	(
	"meansofdeath",
	EV_DEFAULT,
	"s",
	"meansOfDeath",
	"Set the meansOfDeath of the weapon."
	);

Event EV_Weapon_SetWorldHitSpawn
	(
	"worldhitspawn",
	EV_DEFAULT,
	"s",
	"modelname",
	"Set a model to be spawned when the weapon strikes the world."
	);

Event EV_Weapon_MakeNoise
	(
	"makenoise",
	EV_DEFAULT,
	"FB",
	"noise_radius force",
	"Makes the weapon make noise that actors can hear."
	);

Event EV_Weapon_SpecialMove
	(
	"specialmove",
	EV_DEFAULT,
	"b",
	"bool",
	"Set the weapon whether or not the player can do special movement with it wielded"
	);

Event EV_Weapon_SetRank
	(
	"setrank",
	EV_DEFAULT,
	"f",
	"rank",
	"Set the weapon ranking, for weapon cycling."
	);

Event EV_Weapon_DeadTimeWatch
	(
	"deadtimewatch",
	EV_DEFAULT,
	NULL,
	NULL,
	"starts player deadtime watch"
	);

Event EV_Weapon_ThrownWeapon
	(
	"thrownweapon",
	EV_DEFAULT,
	"F",
	"regentime",
	"sets weapon to hide when fired, then show after (optional) float time"
	);

Event EV_Weapon_cycleTime
	(
	"cycleTime",
	EV_DEFAULT,
	"f",
	"cycleTime",
	"sets weapon minimum time between shots"
	);

Event EV_Weapon_CycleWeapon
	(
	"cycleweapon",
	EV_DEFAULT,
	"i",
	"weaponstate",
	"sets weapon ready-to-fire state (1 == ready to fire)"
	);

Event EV_Weapon_SetReticleType
	(
	"reticle",
	EV_DEFAULT,
	"i",
	"reticletype",
	"sets reticle type"
	);

CLASS_DECLARATION( Item, Weapon, "weapon" ) {
	{ &EV_Item_Pickup, &Weapon::PickupWeapon },
	{ &EV_Weapon_DoneRaising, &Weapon::DoneRaising },
	{ &EV_Weapon_DoneFiring, &Weapon::DoneFiring },
	{ &EV_Weapon_Idle, &Weapon::Idle },
	{ &EV_BroadcastSound, &Weapon::WeaponSound },
	{ &EV_Weapon_DoneReloading, &Weapon::DoneReloading },
	{ &EV_Weapon_SetAmmoClipSize, &Weapon::SetAmmoClipSize },
	{ &EV_Weapon_SetAmmoInClip, &Weapon::SetAmmoInClip },
	{ &EV_Weapon_ProcessModelCommands, &Weapon::ProcessWeaponCommandsEvent },
	{ &EV_Weapon_SetMaxRange, &Weapon::SetMaxRangeEvent },
	{ &EV_Weapon_SetMinRange, &Weapon::SetMinRangeEvent },
	{ &EV_Weapon_ActionIncrement, &Weapon::SetActionLevelIncrement },
	{ &EV_Weapon_NotDroppable, &Weapon::NotDroppableEvent },
	{ &EV_Weapon_SetAimAnim, &Weapon::SetAimAnim },
	{ &EV_Weapon_Shoot, &Weapon::Shoot },
	{ &EV_Weapon_SetFireType, &Weapon::SetFireType },
	{ &EV_Weapon_SetProjectile, &Weapon::SetProjectile },
	{ &EV_Weapon_SetBulletDamage, &Weapon::SetBulletDamage },
	{ &EV_Weapon_SetBulletCount, &Weapon::SetBulletCount },
	{ &EV_Weapon_SetBulletKnockback, &Weapon::SetBulletKnockback },
	{ &EV_Weapon_SetBulletRange, &Weapon::SetBulletRange },
	{ &EV_Weapon_SetRange, &Weapon::SetRange },
	{ &EV_Weapon_SetBulletSpread, &Weapon::SetBulletSpread },
	{ &EV_Weapon_Hand, &Weapon::SetHand },
	{ &EV_Weapon_Alternate, &Weapon::Alternate },
	{ &EV_Weapon_AmmoType, &Weapon::SetAmmoType },
	{ &EV_Weapon_StartAmmo, &Weapon::SetStartAmmo },
	{ &EV_Weapon_AmmoRequired, &Weapon::SetAmmoRequired },
	{ &EV_Weapon_MaxChargeTime, &Weapon::SetMaxChargeTime },
	{ &EV_Weapon_GiveStartingAmmo, &Weapon::GiveStartingAmmoToOwner },
	{ &EV_Weapon_AutoAim, &Weapon::AutoAim },
	{ &EV_Weapon_Crosshair, &Weapon::Crosshair },
	{ &EV_Weapon_TorsoAim, &Weapon::TorsoAim },
	{ &EV_Weapon_LeftAttachToTag, &Weapon::LeftAttachToTag },
	{ &EV_Weapon_RightAttachToTag, &Weapon::RightAttachToTag },
	{ &EV_Weapon_DualAttachToTag, &Weapon::DualAttachToTag },
	{ &EV_Weapon_HolsterTagLeft, &Weapon::LeftHolsterAttachToTag },
	{ &EV_Weapon_HolsterTagRight, &Weapon::RightHolsterAttachToTag },
	{ &EV_Weapon_HolsterTagDual, &Weapon::DualHolsterAttachToTag },
	{ &EV_Weapon_RightHolsterAngles, &Weapon::SetRightHolsterAngles },
	{ &EV_Weapon_LeftHolsterAngles, &Weapon::SetLeftHolsterAngles },
	{ &EV_Weapon_DualHolsterAngles, &Weapon::SetDualHolsterAngles },
	{ &EV_Weapon_HolsterScale, &Weapon::SetHolsterScale },
	{ &EV_Weapon_SetQuiet, &Weapon::SetQuiet },
	{ &EV_Weapon_SetLoopFire, &Weapon::SetLoopFire },
	{ &EV_Weapon_AutoPutaway, &Weapon::SetAutoPutaway },
	{ &EV_Weapon_UseNoAmmo, &Weapon::SetUseNoAmmo },
	{ &EV_Weapon_SetMeansOfDeath, &Weapon::SetMeansOfDeath },
	{ &EV_Weapon_SetWorldHitSpawn, &Weapon::SetWorldHitSpawn },
	{ &EV_Weapon_MakeNoise, &Weapon::MakeNoise },
	{ &EV_Weapon_SpecialMove, &Weapon::SetSpecialMove },
	{ &EV_Weapon_SetRank, &Weapon::SetRank },
	{ &EV_Weapon_ThrownWeapon, &Weapon::SetThrownWeapon },
	{ &EV_Weapon_cycleTime, &Weapon::SetCycleTime },
	{ &EV_Weapon_CycleWeapon, &Weapon::CycleWeapon },
	{ &EV_Weapon_SetReticleType, &Weapon::SetReticleType },
	{ &EV_Weapon_DeadTimeWatch, &Weapon::DeadTimeWatch },
	{ &EV_Show, &Weapon::WeaponShowModel },
	{ NULL, NULL }
};
float Weapon::GetTorsoAim( void ) {
	return torsoaim;
}

const char *Weapon::GetName( void ) {
	return item_name.c_str();
}

byte Weapon::GetReticle( void ) {
	return reticletype;
}


//======================
//Weapon::Weapon
//======================
Weapon::Weapon() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}

	altarDetach();

	// Owner of the weapon
	owner = NULL;

	// Starting rank of the weapon
	rank = 0;

	// Amount of ammo required for weapon
	INITIALIZE_WEAPONMODE_VAR( ammorequired, 0 );

	// Starting ammo of the weapon
	INITIALIZE_WEAPONMODE_VAR( startammo, 0 );

	// Amount of ammo the clip can hold
	INITIALIZE_WEAPONMODE_VAR( ammo_clip_size, 0 );

	// Amount of ammo in clip
	INITIALIZE_WEAPONMODE_VAR( ammo_in_clip, 0 );

	// Amount of time to pass before broadcasting a weapon sound again
	nextweaponsoundtime = 0;

	// The initial state of the weapon
	weaponstate = WEAPON_HOLSTERED;

	// Is the weapon droppable when the owner is killed
	notdroppable = qfalse;

	// Aim animation for behavior of monsters
	aimanim = -1;
	aimframe = 0;

	// start off unattached
	attached = qfalse;

	// maximum effective firing distance (for autoaim)
	maxrange = 1000;

	// minimum safe firing distance (for AI)
	minrange = 0;

	// speed of the projectile (0 == infinite speed)
	memset( projectilespeed, 0, sizeof( projectilespeed ) );

	// default action_level_increment
	INITIALIZE_WEAPONMODE_VAR( action_level_increment, 2 );

	// Weapons don't move
	setMoveType( MOVETYPE_NONE );

	// What type of ammo this weapon fires
	INITIALIZE_WEAPONMODE_VAR( firetype, (firetype_t)0 );

	// Init the bullet specs
	INITIALIZE_WEAPONMODE_VAR( bulletdamage, 0 );
	INITIALIZE_WEAPONMODE_VAR( bulletcount, 1 );
	INITIALIZE_WEAPONMODE_VAR( bulletrange, 1024 );
	INITIALIZE_WEAPONMODE_VAR( bulletknockback, 0 );
	INITIALIZE_WEAPONMODE_VAR( ammo_type, "" );
	INITIALIZE_WEAPONMODE_VAR( loopfire, qfalse );

	// Init the max amount of time a weapon may be charged (5 seconds)
	INITIALIZE_WEAPONMODE_VAR( max_charge_time, 5 );
	charge_fraction = 1.0f;

	// Tag to attach this weapon to on its owner when used in the left hand and in the right hand
	left_attachToTag = "tag_weapon_left";
	right_attachToTag = "tag_weapon_right";
	dual_attachToTag = "tag_weapon_dual";
	default_attachToTag = "tag_weapon";

	// putaway is flagged true when the weapon should be put away by state machine
	putaway = qfalse;

	// Default to being able to use the weapon in any hand
	hand = WEAPON_ANY;

	// This is used for setting alternate fire functionality when initializing stuff
	firemodeindex = FIRE_PRIMARY;

	// Name and index
	setName( "Unnamed Weapon" );

	// do better lighting on all weapons
	edict->s.renderfx |= RF_EXTRALIGHT;

	// Weapons do not auto aim automatically
	autoaim = qfalse;

	// No crosshair visible
	crosshair = qfalse;

	// Don't torsoaim
	torsoaim = 0;

	// Weapons default to making noise
	quiet = qfalse;
	next_noise_time = 0;
	next_noammo_time = 0;

	// Used to keep track of last angles and scale before holstering
	lastValid = qfalse;
	lastScale = 1.0f;
	holsterScale = 1.0f;

	// Weapon will not be putaway by default when out of ammo
	auto_putaway = qfalse;

	// Weapon will be able to be used when it has no ammo
	use_no_ammo = qtrue;
	special_move = qtrue;

	INITIALIZE_WEAPONMODE_VAR( meansofdeath, MOD_SWORD );

	PostEvent( EV_Weapon_Idle, 0 );

	int i;
	for ( i = 0; i < MAX_FIREMODES; i++ ) {
		thrown_time[i] = 0;
		cycle_time[i] = 0;
	}
	cycle = true;
	reticletype = 1;
}

//======================
//Weapon::Weapon
//======================
Weapon::Weapon( const char *file ) {
	// The tik file holds all the information available for a weapon
	Weapon();
}

//======================
//Weapon::~Weapon
//======================
Weapon::~Weapon() {
	DetachGun();
}

//======================
//Weapon::GetRank
//======================
int Weapon::GetRank( void ) {
	return rank;
}

//======================
//Weapon::GetOrder
//======================
int Weapon::GetOrder( void ) {
	return order;
}

//======================
//Weapon::SetRank
//======================
void Weapon::SetRank( Event *ev ) {
	order = rank = ev->GetInteger( 1 );
}

//======================
//Weapon::SetSpecialMove
//======================
void Weapon::SetSpecialMove( Event *ev ) {
	special_move = (qboolean)ev->GetBoolean( 1 );
}

//======================
//Weapon::SetAutoPutaway
//======================
void Weapon::SetAutoPutaway( Event *ev ) {
	auto_putaway = (qboolean)ev->GetBoolean( 1 );
}

void Weapon::SetReticleType( Event *ev ) {
	reticletype = ev->GetInteger( 1 );
}

void Weapon::DeadTimeWatch( Event *ev ) {
	if ( owner ) {
		( (Player *)(Sentient *)owner )->DeadTimeWatch( NULL );
	}
}

void Weapon::WeaponShowModel( Event *ev ) {
	if ( owner ) {
		if ( !attached ) {
			return;
		}

		if ( owner->isSubclassOf( Player ) && ( level.cinematic || ( (Player *)(Sentient *)owner )->useitem_in_use ) ) {
			return;
		}
	}

	showModel();
}

void Weapon::CycleWeapon( Event *ev ) {
	if ( ev->GetInteger( 1 ) ) {
		weaponstate = WEAPON_READY;
		cycle = true;
	} else {
		cycle = false;
		weaponstate = WEAPON_RELOADING;
	}
}

void Weapon::SetCycleTime( Event *ev ) {
	cycle_time[firemodeindex] = ev->GetFloat( 1 );
}

void Weapon::SetThrownWeapon( Event *ev ) {
	thrown_time[firemodeindex] = ev->GetFloat( 1 );
}

//======================
//Weapon::SetUseNoAmmo
//======================
void Weapon::SetUseNoAmmo( Event *ev ) {
	use_no_ammo = (qboolean)ev->GetBoolean( 1 );
}

//======================
//Weapon::SetStartAmmo
//======================
void Weapon::SetStartAmmo( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	startammo[firemodeindex] = ev->GetInteger( 1 );
}

//======================
//Weapon::SetMaxChargeTime
//======================
void Weapon::SetMaxChargeTime( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	max_charge_time[firemodeindex] = ev->GetFloat( 1 );
}

//======================
//Weapon::SetAmmoRequired
//======================
void Weapon::SetAmmoRequired( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	ammorequired[firemodeindex] = ev->GetFloat( 1 );
}

//======================
//Weapon::GetStartAmmo
//======================
int Weapon::GetStartAmmo( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) )
		return startammo[mode];
	else {
		warning( "Weapon::GetStartAmmo", "Invalid mode %d\n", mode );
		return 0;
	}
}

//======================
//Weapon::GetAmmoType
//======================
str Weapon::GetAmmoType( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) )
		return ammo_type[mode];
	else {
		warning( "Weapon::GetAmmoType", "Invalid mode %d\n", mode );
		return "UnknownAmmo";
	}
}

//======================
//Weapon::SetAmmoType
//======================
void Weapon::SetAmmoType( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );

	if ( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) )
		ammo_type[firemodeindex] = ev->GetString( 1 );
	else {
		warning( "Weapon::SetAmmoType", "Invalid mode %d\n", firemodeindex );
		return;
	}
}

//======================
//Weapon::SetAmmoAmount
//======================
void Weapon::SetAmmoAmount( int amount, firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	// If the clip can hold ammo, then set the amount in the clip to the specified amount
	if ( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) {
		if ( ammo_clip_size[mode] )
			ammo_in_clip[mode] = amount;
	} else {
		warning( "Weapon::SetAmmoAmount", "Invalid mode %d\n", mode );
		return;
	}
}

//======================
//Weapon::GetClipSize
//======================
int Weapon::GetClipSize( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) )
		return ammo_clip_size[mode];
	else {
		warning( "Weapon::GetClipSize", "Invalid mode %d\n", mode );
		return 0;
	}
}

//======================
//Weapon::UseAmmo
//======================
void Weapon::UseAmmo( float amount, firemode_t mode ) {
	if ( UnlimitedAmmo( mode ) )
		return;

	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) )
		warning( "Weapon::UseAmmo", "Invalid mode %d\n", mode );

	// Remove ammo from the clip if it's available
	if ( ammo_clip_size[mode] ) {
		ammo_in_clip[mode] -= amount;
		if ( ammo_in_clip[mode] < 0 ) {
			warning( "UseAmmo", "Used more ammo than in clip.\n" );
			ammo_in_clip[mode] = 0;
		}
	} else {
		assert( owner );
		if ( owner && owner->isClient() && !UnlimitedAmmo( mode ) ) {
			// Remove ammo from the player's inventory
			owner->UseAmmo( ammo_type[mode], ammorequired[mode] );
		}
	}
}

/*
//======================
//Weapon::GetMuzzlePosition
//======================
void Weapon::GetMuzzlePosition
	(
   Vector *position,
	Vector *forward,
	Vector *right,
	Vector *up
	)

	{
   orientation_t  weap_or, barrel_or, or;
   Vector         pos;
   vec3_t         mat[3]={0,0,0,0,0,0,0,0,0};
   vec3_t         orient[3];
   int            i, mi, tagnum;
   
	assert( owner );

	// We should always have an owner
	if ( !owner )
		{
		return;
		}

   // Get the owner's weapon orientation ( this is custom code and doesn't use the GetTag function
   // because we need to use the saved off fire_frame and fire_animation indexes from the owner
   mi = owner->edict->s.modelindex;
   
   tagnum = gi.Tag_NumForName( mi, current_attachToTag.c_str() );

   if ( tagnum < 0 )
      {
      warning( "Weapon::GetMuzzlePosition", "Could not find tag \"%s\"", current_attachToTag.c_str() );
      pos = owner->centroid;
      AnglesToAxis( owner->angles, mat );
      goto out;
      }

   // Get the orientation based on the frame and anim stored off in the owner.
   // This is to prevent weird timing with getting orientations on different frames of firing
   // animations and the orientations will not be consistent.
   
   AnglesToAxis( owner->angles, owner->orientation );

   or = gi.Tag_OrientationEx( mi,
                              owner->CurrentAnim( legs ),
                              owner->CurrentFrame( legs ),
                              tagnum & TAG_MASK, 
                              owner->edict->s.scale,
                              owner->edict->s.bone_tag,
                              owner->edict->s.bone_quat,
                              0,
                              0, 
                              1.0f,
                              ( owner->edict->s.anim & ANIM_BLEND ) != 0, 
                              ( owner->edict->s.torso_anim & ANIM_BLEND ) != 0, 
                              owner->GetFiringAnim(),
                              owner->GetFiringFrame(),
                              0,
                              0,
                              1.0f
                            );
   
   // Transform the weapon's orientation through the owner's orientation
   // Player orientation is normally based on the player's view, but we need
   // it to be based on the model's orientation, so we calculate it here.
   AnglesToAxis( owner->angles, orient );
   VectorCopy( owner->origin, weap_or.origin );
   for ( i=0;  i<3; i++ ) 
      {
      VectorMA( weap_or.origin, or.origin[i], orient[i], weap_or.origin );
      }

   MatrixMultiply( or.axis, orient, weap_or.axis );

   // For debugging
   G_DrawCoordSystem( weap_or.origin, weap_or.axis[0], weap_or.axis[1], weap_or.axis[2], 50 );
   
   // Get the tag_barrel orientation from the weapon
   if ( !this->GetRawTag( "tag_barrel", &barrel_or ) )
      {
      //warning( "Weapon::GetMuzzlePosition", "Could not find tag_barrel\n" );
      pos = owner->centroid;
      AnglesToAxis( owner->angles, mat );
      goto out;      
      }
   
   //gi.DPrintf( "anim:%d frame:%d\n", this->CurrentAnim(), this->CurrentFrame() );

   // Translate the barrel's orientation through the weapon's orientation
   VectorCopy( weap_or.origin, pos );

   for ( i = 0 ; i < 3 ; i++ ) 
      {
		VectorMA( pos, barrel_or.origin[i], weap_or.axis[i], pos );
	   }

   MatrixMultiply( barrel_or.axis, weap_or.axis, mat );

#if 0
   gi.DPrintf( "own_angles: %0.2f %0.2f %0.2f\n", owner->angles[0], owner->angles[1], owner->angles[2] );
   gi.DPrintf( "own_orient: %0.2f %0.2f %0.2f\n", owner->orientation[0][0], owner->orientation[0][1], owner->orientation[0][2] );
   gi.DPrintf( "bone forward:  %0.2f %0.2f %0.2f\n", or.axis[0][0], or.axis[0][1], or.axis[0][2] );
   gi.DPrintf( "barrel forward: %0.2f %0.2f %0.2f\n", barrel_or.axis[0][0], barrel_or.axis[0][1], barrel_or.axis[0][2] );
   gi.DPrintf( "weapon forward: %0.2f %0.2f %0.2f\n", weap_or.axis[0][0], weap_or.axis[0][1], weap_or.axis[0][2] );
   gi.DPrintf( "mat forward: %0.2f %0.2f %0.2f\n \n", mat[0][0], mat[0][1], mat[0][2] );
#endif

   // For debugging
   G_DrawCoordSystem( pos, mat[0], mat[1], mat[2], 30 );

   // Ok - we now have a position, forward, right, and up
out:
   if ( position )
		{
		*position = pos;
		}

	if ( forward )
		{
		*forward = mat[0];
		}

	if ( right )
		{
		*right = mat[1];
		}

	if ( up )
		{
		*up = mat[2];
		}
   }
*/

//======================
//Weapon::GetMuzzlePosition
//======================
void Weapon::GetMuzzlePosition( Vector *position, Vector *forward, Vector *right, Vector *up ) {
	orientation_t weap_or, barrel_or, or;
	Vector        pos, f, r, u, aim_dir;
	vec3_t        mat[3] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	vec3_t        orient[3];
	int           i, mi, tagnum;
	Sentient     *owner;
	trace_t       trace;

	owner = this->owner;
	assert( owner );

	// We should always have an owner
	if ( !owner || !owner->isSubclassOf( Player ) ) {
		return;
	}

	// If this is a crosshair or torsoaim weapon, then the dir is specified by the player's torso angles
	if ( crosshair || torsoaim ) {
		Player *player;

		// Use the player's torso angles to determine direction, but use the actual barrel to determine position

		player = (Player *)owner;
		AngleVectors( player->GetVAngles(), f, r, u );

		if ( torsoaim > 1.0f ) {
			Vector dir;
			Vector aim;

			if ( player->HasAutoTarget() ) {
				Entity *target;

				target = player->right_arm_target;
				if ( target ) {
					float height;

					dir = target->centroid - player->centroid;
					dir.z = 0;
					height = dir.length() / torsoaim;
					height = height * height * 400.0;
					aim = target->centroid;
					aim.z += height;
					aim = aim - player->centroid;
					aim.normalize();
					f = aim;
				}
			}
		}

		if ( forward )
			*forward = f;
		if ( right )
			*right = r;
		if ( up )
			*up = u;
	}

	// Get the owner's weapon orientation ( this is custom code and doesn't use the GetTag function
	// because we need to use the saved off fire_frame and fire_animation indexes from the owner
	mi = owner->edict->s.modelindex;

	tagnum = gi.Tag_NumForName( mi, current_attachToTag.c_str() );

	if ( tagnum < 0 ) {
		warning( "Weapon::GetMuzzlePosition", "Could not find tag \"%s\"", current_attachToTag.c_str() );
		pos = owner->centroid;
		AnglesToAxis( owner->angles, mat );
		goto out;
	}

	// Get the orientation based on the frame and anim stored off in the owner.
	// This is to prevent weird timing with getting orientations on different frames of firing
	// animations and the orientations will not be consistent.
	AnglesToAxis( owner->angles, owner->orientation );

	or = gi.Tag_OrientationEx( mi,
		owner->CurrentAnim( legs ),
		owner->CurrentFrame( legs ),
		tagnum & TAG_MASK,
		owner->edict->s.scale,
		owner->edict->s.bonemod,
		0,
		0,
		1.0f,
		( owner->edict->s.anim & ANIM_BLEND ) != 0,
		( owner->edict->s.torso_anim & ANIM_BLEND ) != 0,
		owner->GetFiringAnim(),
		owner->GetFiringFrame(),
		0,
		0,
		1.0f );

	// Transform the weapon's orientation through the owner's orientation
	// Player orientation is normally based on the player's view, but we need
	// it to be based on the model's orientation, so we calculate it here.
	AnglesToAxis( owner->angles, orient );
	VectorCopy( owner->origin, weap_or.origin );
	for ( i = 0; i < 3; i++ ) {
		VectorMA( weap_or.origin, or.origin[i], orient[i], weap_or.origin );
	}

	MatrixMultiply( or.axis, orient, weap_or.axis );

	// For debugging
	G_DrawCoordSystem( weap_or.origin, weap_or.axis[0], weap_or.axis[1], weap_or.axis[2], 50 );

	// Get the tag_barrel orientation from the weapon
	if ( !this->GetRawTag( "tag_barrel", &barrel_or ) ) {
		//warning( "Weapon::GetMuzzlePosition", "Could not find tag_barrel\n" );
		pos = owner->centroid;

		if ( owner->isSubclassOf( Player ) ) {
			Player *player = (Player *)owner;
			AnglesToAxis( player->GetVAngles(), mat );
		} else
			AnglesToAxis( owner->angles, mat );

		goto out;
	}

	// Translate the barrel's orientation through the weapon's orientation
	VectorCopy( weap_or.origin, pos );

	for ( i = 0; i < 3; i++ ) {
		VectorMA( pos, barrel_or.origin[i], weap_or.axis[i], pos );
	}

	MatrixMultiply( barrel_or.axis, weap_or.axis, mat );

#if 0
	gi.DPrintf( "own_angles: %0.2f %0.2f %0.2f\n", owner->angles[0], owner->angles[1], owner->angles[2] );
	gi.DPrintf( "own_orient: %0.2f %0.2f %0.2f\n", owner->orientation[0][0], owner->orientation[0][1], owner->orientation[0][2] );
	gi.DPrintf( "bone forward:  %0.2f %0.2f %0.2f\n", or.axis[0][0], or.axis[0][1], or.axis[0][2] );
	gi.DPrintf( "barrel forward: %0.2f %0.2f %0.2f\n", barrel_or.axis[0][0], barrel_or.axis[0][1], barrel_or.axis[0][2] );
	gi.DPrintf( "weapon forward: %0.2f %0.2f %0.2f\n", weap_or.axis[0][0], weap_or.axis[0][1], weap_or.axis[0][2] );
	gi.DPrintf( "mat forward: %0.2f %0.2f %0.2f\n \n", mat[0][0], mat[0][1], mat[0][2] );
#endif

	trace = G_Trace( owner->centroid, vec_zero, vec_zero, pos, owner, MASK_SOLID, qfalse, "Weapon::GetMuzzlePosition" );
	if ( trace.fraction != 1.0f ) {
		pos = trace.endpos;
	}

	// If there is a target, then use the dir based on that
	if ( aim_target ) {
		aim_dir = aim_target->centroid - pos;
		aim_dir.normalize();
	}


	// For debugging
	G_DrawCoordSystem( pos, mat[0], mat[1], mat[2], 30 );

	// Ok - we now have a position, forward, right, and up
out:
	if ( position ) {
		*position = pos;
	}

	// If this weapon doesn't have a crosshair specified, then use the mat from the barrel for the directions
	if ( !crosshair && !torsoaim ) {
		if ( forward ) {
			if ( aim_target )
				*forward = aim_dir;
			else
				*forward = mat[0];
		}
		if ( right )
			*right = mat[1];
		if ( up )
			*up = mat[2];
	}
}

//======================
//Weapon::SetAmmoClipSize
//======================
void Weapon::SetAmmoClipSize( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	ammo_clip_size[firemodeindex] = ev->GetInteger( 1 );
}

//======================
//Weapon::SetAmmoInClip
//======================
void Weapon::SetAmmoInClip( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	ammo_in_clip[firemodeindex] = ev->GetInteger( 1 );
}

//======================
//Weapon::Shoot
//======================
void Weapon::Shoot( Event *ev ) {
	Vector     pos, forward, right, up, delta;
	firemode_t mode = FIRE_PRIMARY;
	qboolean   mc;

	if ( ev->NumArgs() > 0 ) {
		mode = WeaponModeNameToNum( ev->GetString( 1 ) );

		if ( mode == FIRE_ERROR )
			return;
	}

	mc = MuzzleClear();

	// If we are in loopfire, we need to keep checking ammo and using it up
	if ( loopfire[mode] ) {
		if ( HasAmmo( mode ) && mc ) {
			// Use up the appropriate amount of ammo, it's already been checked that we have enough
			UseAmmo( ammorequired[mode], mode );
		} else {
			ForceIdle();
		}
	}

	// If the muzzle is not clear, then change to a clear animation, otherwise punt out.
	if ( !mc ) {
		// If weapon has a clear animation then change to it.
		if ( HasAnim( "clear" ) ) {
			RandomAnimate( "clear", NULL );
			weaponstate = WEAPON_READY;
		} else {
			ForceIdle();
		}
		return;
	}

	GetMuzzlePosition( &pos, &forward, &right, &up );

	if ( firetype[mode] == FT_PROJECTILE ) {
		ProjectileAttack( pos,
			forward,
			owner,
			projectileModel[mode],
			charge_fraction );
	} else if ( firetype[mode] == FT_BULLET ) {
		BulletAttack( pos,
			forward,
			right,
			up,
			bulletrange[mode],
			bulletdamage[mode],
			bulletknockback[mode],
			0,
			GetMeansOfDeath( mode ),
			bulletspread[mode],
			bulletcount[mode],
			owner );
	} else if ( firetype[mode] == FT_SPECIAL_PROJECTILE ) {
		this->SpecialFireProjectile( pos,
			forward,
			right,
			up,
			owner,
			projectileModel[mode],
			charge_fraction );
	} else if ( firetype[mode] == FT_MELEE ) { // this is a weapon that fires like a sword
		Vector         melee_pos, melee_end;
		Vector         dir;
		float          damage;
		meansOfDeath_t meansofdeath;
		float          knockback;

		dir = owner->centroid - pos;
		dir.z = 0;

		melee_pos = pos - forward * dir.length();
		melee_end = melee_pos + forward * bulletrange[mode];

		damage = bulletdamage[mode];
		knockback = 0;

		meansofdeath = GetMeansOfDeath( mode );

		Container<Entity *> victimlist;

		if ( !MeleeAttack( melee_pos, melee_end, damage, owner, meansofdeath, 15, -45, 45, knockback, qtrue, &victimlist ) ) {
			// Try to hit the world since we didn't do any damage to anything
			trace_t trace = G_Trace( melee_pos, Vector( -8, -8, -8 ), Vector( 8, 8, 8 ), melee_end, owner, MASK_MELEE, qfalse, "Weapon::Shoot" );

			Entity *victim = G_GetEntity( trace.entityNum );

			if ( victim && ( ( victim == world ) || ( victim->takedamage == DAMAGE_NO ) ) ) {
				vec3_t newangles;
				vectoangles( trace.plane.normal, newangles );
				WorldHitSpawn( mode, trace.endpos, newangles, 0.1 );

				str realname = this->GetRandomAlias( "impact_world" );
				if ( realname.length() > 1 )
					this->Sound( realname, CHAN_VOICE );
			}
		}
	}

	if ( !quiet ) {
		if ( next_noise_time <= level.time ) {
			BroadcastSound();
			next_noise_time = level.time + 1;
		}
	}

	firemodeindex = mode;
	throwWeapon();
}

//======================
//Weapon::SetAimAnim
//======================
void Weapon::SetAimAnim( Event *ev ) {
	str anim;

	anim = ev->GetString( 1 );
	aimanim = gi.Anim_NumForName( edict->s.modelindex, anim.c_str() );
	aimframe = ev->GetInteger( 2 );
}

//======================
//Weapon::SetOwner
//======================
void Weapon::SetOwner( Sentient *ent ) {
	assert( ent );
	if ( !ent ) {
		// return to avoid any buggy behaviour
		return;
	}

	Item::SetOwner( ent );

	setOrigin( vec_zero );
	setAngles( vec_zero );
}

//======================
//Weapon::AmmoAvailable
//======================
int Weapon::AmmoAvailable( firemode_t mode ) {
	// Returns the amount of ammo the owner has that is available for use
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) ) {
		warning( "Weapon::AmmoAvailable", "Invalid mode %d\n", mode );
		return 0;
	}

	// Make sure there is an owner before querying the amount of ammo
	if ( owner ) {
		return owner->AmmoCount( ammo_type[mode] );
	} else {
		warning( "Weapon::AmmoAvailable", "Weapon does not have an owner.\n" );
		return 0;
	}
}

//======================
//Weapon::UnlimitedAmmo
//======================
qboolean Weapon::UnlimitedAmmo( firemode_t mode ) {
	if ( !owner ) {
		return qfalse;
	}

	if ( !owner->isClient() || ( owner->flags & FL_GODMODE ) || DM_FLAG( DF_INFINITE_AMMO ) ) {
		return qtrue;
	} else if ( !Q_stricmp( ammo_type[mode], "None" ) ) {
		return qtrue;
	}

	return qfalse;
}

//======================
//Weapon::HasAmmo
//======================
qboolean Weapon::HasAmmo( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) ) {
		warning( "Weapon::HasAmmo", "Invalid mode %d\n", mode );
		return qfalse;
	}

	if ( !owner ) {
		return qfalse;
	}

	if ( UnlimitedAmmo( mode ) ) {
		return qtrue;
	}

	// If the weapon uses a clip, check for ammo in the right clip
	if ( ammo_clip_size[mode] ) {
		return HasAmmoInClip( mode );
	} else { // Otherwise check if ammo is available in general
		if ( !ammorequired[mode] )
			return qtrue;

		return (qboolean)( AmmoAvailable( mode ) >= ammorequired[mode] );
	}
}

//======================
//Weapon::HasAmmoInClip
//======================
qboolean Weapon::HasAmmoInClip( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) )
		warning( "Weapon::HasAmmoInClip", "Invalid mode %d\n", mode );

	if ( ammo_clip_size[mode] ) {
		if ( ammo_in_clip[mode] >= ammorequired[mode] ) {
			return qtrue;
		}
	}
	return qfalse;
}

//======================
//Weapon::ForceState
//======================
void Weapon::ForceState( weaponstate_t state ) {
	weaponstate = state;
}

//======================
//Weapon::MuzzleClear
//======================
qboolean Weapon::MuzzleClear( void ) {
	Vector  pos;
	trace_t trace;

	if ( !owner )
		return qfalse;

	// Try to do a trace to the weapon from the owner's centroid.  This is to make sure we can't shoot through walls
	GetMuzzlePosition( &pos, NULL, NULL, NULL );

	trace = G_Trace( owner->centroid, vec_zero, vec_zero, pos, owner, MASK_SOLID, qfalse, "Weapon::MuzzleClear" );

	if ( trace.fraction != 1.0 ) {
		return qfalse;
	} else {
		return qtrue;
	}
}

//======================
//Weapon::ReadyToFire
//======================
qboolean Weapon::ReadyToFire( firemode_t mode, qboolean playsound ) {
	// Make sure the weapon is in the ready state and the weapon has ammo
	if ( ( weaponstate == WEAPON_READY ) || ( weaponstate == WEAPON_FIRING ) ) {
		if ( HasAmmo( mode ) ) {
			return qtrue;
		}
		if ( playsound && ( level.time > next_noammo_time ) ) {
			Sound( "snd_noammo" );
			next_noammo_time = level.time + 0.25f;
		}
	}
	return qfalse;
}

//======================
//Weapon::PutAway
//======================
void Weapon::PutAway( void ) {
	// set the putaway flag to true, so the state machine know to put this weapon away
	putaway = qtrue;
	CancelEventsOfType( EV_Resize );
}

//======================
//Weapon::DetachFromOwner
//======================
void Weapon::DetachFromOwner( void ) {
	StopAnimating();
	DetachGun();
	weaponstate = WEAPON_HOLSTERED;
	current_attachToTag = "";
}

//======================
//Weapon::AttachToOwner
//======================
void Weapon::AttachToOwner( weaponhand_t hand ) {
	AttachGun( hand );
	ForceIdle();
}

//======================
//Weapon::AttachToHolster
//======================
void Weapon::AttachToHolster( weaponhand_t hand ) {
	AttachGun( hand, qtrue );
	RandomAnimate( "holster", EV_Weapon_Idle );
}

void Weapon::throwWeapon( void ) {
	Event *ev;

	if ( thrown_time[firemodeindex] ) {
		Animate *fx;

		hideModel();
		PostEvent( EV_Show, thrown_time[firemodeindex] );

		ev = new Event( EV_Resize );
		ev->AddFloat( level.fixedframetime );
		ev->AddFloat( 0.3f );
		ev->AddFloat( 0.1f );
		ev->AddFloat( 1.0f );
		ev->AddInteger( 1 );
		PostEvent( ev, thrown_time[firemodeindex] );

		int mi = owner->edict->s.modelindex;
		int tagnum = gi.Tag_NumForName( mi, current_attachToTag.c_str() );
		fx = new Animate;
		fx->allow_deadtime = false;
		fx->attach( g_entities[0].entity->entnum, tagnum, qtrue, vec_zero );
		fx->setModel( "fx_thrownweapon.tik" );

		ev = new Event( EV_Anim );
		ev->AddString( "splash" );
		fx->PostEvent( ev, thrown_time[firemodeindex] - 0.5 );
		fx->PostEvent( EV_Remove, thrown_time[firemodeindex] + 1.3 );
	}

	if ( cycle_time[firemodeindex] ) {
		ev = new Event( EV_Weapon_CycleWeapon );
		ev->AddInteger( 0 );
		PostEvent( ev, level.fixedframetime );

		ev = new Event( EV_Weapon_CycleWeapon );
		ev->AddInteger( 1 );
		PostEvent( ev, cycle_time[firemodeindex] );
	}
}

//======================
//Weapon::Drop
//======================
qboolean Weapon::Drop( void ) {
	float  radius;
	Vector temp;

	if ( !owner ) {
		return qfalse;
	}

	if ( !IsDroppable() ) {
		return qfalse;
	}

	DetachGun();

	temp[2] = 40;
	if ( owner ) {
		setOrigin( owner->origin + temp );
	} else {
		setOrigin( origin + temp );
	}
	setModel( worldmodel );

	// hack to fix the bounds when the gun is dropped
	// once dropped reset the rotated bounds
	flags |= FL_ROTATEDBOUNDS;

	gi.CalculateBounds( edict->s.modelindex, edict->s.scale, mins, maxs );
	radius = ( mins - maxs ).length() * 0.25f;
	mins.x = mins.y = -radius;
	maxs.x = maxs.y = radius;
	setSize( mins, maxs );

	// stop animating
	SetFrame( 0 );

	// drop the weapon
	PlaceItem();
	if ( owner ) {
		temp[0] = G_CRandom( 50 );
		temp[1] = G_CRandom( 50 );
		temp[2] = 100;
		velocity = owner->velocity * 0.5 + temp;
		setAngles( owner->angles );
	}

	avelocity = Vector( 0, G_CRandom( 360 ), 0 );

	// FIXME - Make this work right if we need it
	/*
	if ( owner && owner->isClient() )
		{
		spawnflags |= DROPPED_PLAYER_ITEM;
      if ( ammo_clip_size )
         startammo = ammo_in_clip;
      else
         startammo = 0;

      // If owner is dead, put all his ammo of that type in the gun.
      if ( owner->deadflag )
         {
         startammo = AmmoAvailable();
         }
		}
	else
		{
		spawnflags |= DROPPED_ITEM;
      if ( ammo_clip_size && ammo_in_clip )
         startammo = ammo_in_clip;
      else
         startammo >>= 2;

      if ( startammo == 0 )
         {
         startammo = 1;
         }
		}
   */

	// Wait some time before the last owner can pickup this weapon
	last_owner = owner;
	last_owner_trigger_time = level.time + 2.5f;

	// Cancel reloading events
	CancelEventsOfType( EV_Weapon_DoneReloading );

	// Remove this from the owner's item list
	if ( owner ) {
		owner->RemoveItem( this );
	}

	owner = NULL;

	// Fade out dropped weapons, to keep down the clutter
	PostEvent( EV_FadeOut, 30 );
	return qtrue;
}

//======================
//Weapon::Charge
//======================
void Weapon::Charge( firemode_t mode ) {
}

//======================
//Weapon::ReleaseFire
//======================
void Weapon::ReleaseFire( firemode_t mode, float charge_time ) {
	// Calculate and store off the charge fraction to use when the weapon actually shoots

	// Clamp to max_charge_time
	if ( charge_time > max_charge_time[mode] )
		charge_fraction = 1.0f;
	else
		charge_fraction = charge_time / max_charge_time[mode];

	// Call regular fire function
	Fire( mode );
}

//======================
//Weapon::Fire
//======================
void Weapon::Fire( firemode_t mode ) {
	Event *done_event = NULL;
	Vector pos;

	// Sanity check the mode
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) )
		warning( "Weapon::Fire", "Invalid mode %d\n", mode );

	// If we are in loopfire mode, then we don't pass a DoneFiring event
	if ( !loopfire[mode] ) {
		// The DoneFiring event requires to know the firing mode so save that off in the event
		done_event = new Event( EV_Weapon_DoneFiring );
		done_event->AddInteger( mode );
	}

	// Check muzzle again
	if ( !MuzzleClear() ) {
		if ( HasAnim( "clear" ) ) {
			RandomAnimate( "clear", NULL );
			weaponstate = WEAPON_READY;
		}
		return;
	}

	// Use up the appropriate amount of ammo, it's already been checked that we have enough
	UseAmmo( ammorequired[mode], mode );

	// Set the state of the weapon to FIRING
	weaponstate = WEAPON_FIRING;

	// Cancel any old done firing events
	CancelEventsOfType( EV_Weapon_DoneFiring );

	// Play the correct animation
	if ( mode == FIRE_PRIMARY )
		RandomAnimate( "fire", done_event );
	else if ( mode == FIRE_ALTERNATE )
		RandomAnimate( "alternatefire", done_event );
}

//======================
//Weapon::DetachGun
//======================
void Weapon::DetachGun( void ) {
	if ( attached ) {
		StopSound( CHAN_WEAPONIDLE );
		attached = qfalse;
		detach();
		hideModel();
	}
}

//======================
//Weapon::AttachGun
//======================
void Weapon::AttachGun( weaponhand_t hand, qboolean holstering ) {
	int tag_num;

	if ( !owner ) {
		current_attachToTag = "";
		return;
	}

	if ( attached ) {
		DetachGun();
	}

	current_attachToTag = default_attachToTag;

	if ( !current_attachToTag.length() )
		return;

	tag_num = gi.Tag_NumForName( owner->edict->s.modelindex, this->current_attachToTag.c_str() );

	NoLerpThisFrame();

	if ( tag_num >= 0 ) {
		attached = qtrue;
		attach( owner->entnum, tag_num );
		if ( !EventPending( EV_Show ) ) {
			showModel();
		}
		setOrigin();
	} else {
		warning( "Weapon::AttachGun", "Attachment of weapon to tag \"%s\": Tag Not Found\n", this->current_attachToTag.c_str() );
	}
}

//======================
//Weapon::GiveStartingAmmoToOwner
//======================
void Weapon::GiveStartingAmmoToOwner( Event *ev ) {
	str ammotype;
	int mode;

	assert( owner );

	if ( !owner ) {
		warning( "Weapon::GiveStartingAmmoToOwner", "Owner not found\n" );
		return;
	}

	// Give the player the starting ammo
	for ( mode = FIRE_PRIMARY; mode < MAX_FIREMODES; mode++ ) {
		ammotype = GetAmmoType( (firemode_t)mode );
		if ( ammotype.length() ) {
			owner->GiveAmmo( ammotype, this->GetStartAmmo( (firemode_t)mode ) );
		}
	}
}

//======================
//Weapon::PickupWeapon
//======================
void Weapon::PickupWeapon( Event *ev ) {
	Sentient *sen;
	Entity   *other;
	Weapon   *weapon;
	qboolean  hasweapon;
	//qboolean       giveammo[MAX_FIREMODES];
	//int            mode;

	other = ev->GetEntity( 1 );
	assert( other );

	if ( !other->isSubclassOf( Sentient ) ) {
		return;
	}

	sen = (Sentient *)other;

	// If this is the last owner, check to see if he can pick it up
	if ( ( sen == last_owner ) && ( level.time < last_owner_trigger_time ) ) {
		return;
	}

	hasweapon = sen->HasItem( item_name );

	if ( !hasweapon ) {
		weapon = (Weapon *)ItemPickup( other );
		if ( !weapon ) {
			// Item Pickup failed, so don't give ammo either.
			return;
		}
	}
/*   else
      {
      for ( mode = FIRE_PRIMARY; mode < MAX_FIREMODES; mode++ )
         {
         giveammo[mode] = ( sen->isClient() && ammo_type[mode].length() && startammo[mode] );

         if ( !giveammo[mode] )
            {
            return;
            }

         sen->GiveAmmo( ammo_type[mode].c_str(), startammo[mode] );
         }   
      } */
}

//======================
//Weapon::ForceIdle
//======================
void Weapon::ForceIdle( void ) {
	// Force the weapon to the idle animation
	if ( cycle )
		weaponstate = WEAPON_READY;
	RandomAnimate( "idle" );
}

//======================
//Weapon::DoneRaising
//======================
void Weapon::DoneRaising( Event *ev ) {
	weaponstate = WEAPON_READY;
	ForceIdle();

	if ( !owner ) {
		PostEvent( EV_Remove, 0 );
		return;
	}
}

//======================
//Weapon::ClientFireDone
//======================
void Weapon::ClientFireDone( void ) {
	// This is called when the client's firing animation is done
}

//======================
//Weapon::DoneFiring
//======================
void Weapon::DoneFiring( Event *ev ) {
	// This is called when the weapon's firing animation is done
	ForceIdle();

	// Check to see if the auto_putaway flag is set, and the weapon is out of ammo.  If so, then putaway the
	// weapon.
	if (
		( !HasAmmo( FIRE_PRIMARY ) || ( !Q_stricmp( ammo_type[FIRE_PRIMARY], "None" ) ) ) &&
		( !HasAmmo( FIRE_ALTERNATE ) || ( !Q_stricmp( ammo_type[FIRE_ALTERNATE], "None" ) ) ) &&
		auto_putaway ) {
		PutAway();
	}
}

//======================
//Weapon::DoneReloading
//======================
void Weapon::DoneReloading( Event *ev ) {
	int        amount;
	int        amount_used;
	firemode_t mode;

	// Get the mode from the passed in event
	mode = (firemode_t)ev->GetInteger( 1 );

	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) )
		warning( "Weapon::DoneReloading", "Invalid mode %d\n", mode );

	// Calc the amount the clip should get
	amount = ammo_clip_size[mode] - ammo_in_clip[mode];

	assert( owner );
	if ( owner && owner->isClient() && !UnlimitedAmmo( mode ) ) {
		// use up the ammo from the player
		amount_used = owner->UseAmmo( ammo_type[mode], amount );

		// Stick it in the clip
		if ( ammo_clip_size[mode] )
			ammo_in_clip[mode] = amount_used + ammo_in_clip[mode];

		assert( ammo_in_clip[mode] <= ammo_clip_size[mode] );
		if ( ammo_in_clip[mode] > ammo_clip_size[mode] )
			ammo_in_clip[mode] = ammo_clip_size[mode];
	}

	ForceIdle();
}

//======================
//Weapon::CheckReload
//======================
qboolean Weapon::CheckReload( firemode_t mode ) {
	// Check to see if the weapon needs to be reloaded
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) )
		warning( "Weapon::CheckReload", "Invalid mode %d\n", mode );

	if ( weaponstate != WEAPON_READY )
		return qfalse;

	if ( putaway )
		return qfalse;

	if ( ammo_clip_size[mode] && !ammo_in_clip[mode] && AmmoAvailable( mode ) ) {
		Event *ev1;

		ev1 = new Event( EV_Weapon_DoneReloading );
		ev1->AddInteger( mode );

		if ( HasAnim( "reload" ) ) {
			weaponstate = WEAPON_RELOADING;
			RandomAnimate( "reload", ev1 );
		} else {
			ProcessEvent( ev1 );
		}
		return qtrue;
	}
	return qfalse;
}

//======================
//Weapon::Idle
//======================
void Weapon::Idle( Event *ev ) {
	ForceIdle();
}

//======================
//Weapon::GetMaxRange
//======================
float Weapon::GetMaxRange( void ) {
	return maxrange;
}

//======================
//Weapon::GetMinRange
//======================
float Weapon::GetMinRange( void ) {
	return minrange;
}

//======================
//Weapon::SetMaxRangeEvent
//======================
void Weapon::SetMaxRangeEvent( Event *ev ) {
	maxrange = ev->GetFloat( 1 );
}

//======================
//Weapon::SetMinRangeEvent
//======================
void Weapon::SetMinRangeEvent( Event *ev ) {
	minrange = ev->GetFloat( 1 );
}

//======================
//Weapon::NotDroppableEvent
//======================
void Weapon::NotDroppableEvent( Event *ev ) {
	notdroppable = qtrue;
}

//======================
//Weapon::SetMaxRange
//======================
void Weapon::SetMaxRange( float val ) {
	maxrange = val;
}

//======================
//Weapon::SetMinRange
//======================
void Weapon::SetMinRange( float val ) {
	minrange = val;
}

//======================
//Weapon::WeaponSound
//======================
void Weapon::WeaponSound( Event *ev ) {
	Event *e;

	// Broadcasting a sound can be time consuming.  Only do it once in a while on really fast guns.
	if ( nextweaponsoundtime > level.time ) {
		if ( owner ) {
			owner->BroadcastSound();
		} else {
			BroadcastSound();
		}
		return;
	}

	if ( owner ) {
		e = new Event( ev );
		owner->ProcessEvent( e );
	} else {
		Item::BroadcastSound();
	}

	// give us some breathing room
	nextweaponsoundtime = level.time + 0.4;
}

//======================
//Weapon::Removable
//======================
qboolean Weapon::Removable( void ) {
	if (
		( dmflags->integer & DF_WEAPONS_STAY ) &&
		!( spawnflags & ( DROPPED_ITEM | DROPPED_PLAYER_ITEM ) ) )
		return qfalse;
	else
		return qtrue;
}

//======================
//Weapon::Pickupable
//======================
qboolean Weapon::Pickupable( Entity *other ) {
	Sentient *sen;

	if ( !other->isSubclassOf( Sentient ) ) {
		return qfalse;
	} else if ( !other->isClient() ) {
		return qfalse;
	}

	sen = (Sentient *)other;

	//FIXME
	// This should be in player

	// If we have the weapon and weapons stay, then don't pick it up
	if ( ( dmflags->integer & DF_WEAPONS_STAY ) && !( spawnflags & ( DROPPED_ITEM | DROPPED_PLAYER_ITEM ) ) ) {
		Weapon *weapon;

		weapon = (Weapon *)sen->FindItem( getName() );

		if ( weapon )
			return qfalse;
	}

	return qtrue;
}

//======================
//Weapon::AutoChange
//======================
qboolean Weapon::AutoChange( void ) {
	return qtrue;
}

//======================
//Weapon::ClipAmmo
//======================
int Weapon::ClipAmmo( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( !( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) ) )
		warning( "Weapon::ClipAmmo", "Invalid mode %d\n", mode );

	if ( ammo_clip_size )
		return ammo_in_clip[mode];
	else
		return -1;
}

//======================
//Weapon::ProcessWeaponCommandsEvent
//======================
void Weapon::ProcessWeaponCommandsEvent( Event *ev ) {
	int index;

	index = ev->GetInteger( 1 );
	ProcessInitCommands( index );
}

//======================
//Weapon::SetActionLevelIncrement
//======================
void Weapon::SetActionLevelIncrement( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	action_level_increment[firemodeindex] = ev->GetInteger( 1 );
}

//======================
//Weapon::ActionLevelIncrement
//======================
int Weapon::ActionLevelIncrement( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) )
		return action_level_increment[mode];
	else {
		warning( "Weapon::ActionLevelIncrement", "Invalid mode %d\n", mode );
		return 0;
	}
}

//======================
//Weapon::IsDroppable
//======================
qboolean Weapon::IsDroppable( void ) {
	if ( notdroppable || !worldmodel.length() ) {
		return qfalse;
	} else {
		return qtrue;
	}
}

//======================
//Weapon::SetFireType
//======================
void Weapon::SetFireType( Event *ev ) {
	str ftype;

	ftype = ev->GetString( 1 );

	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );

	if ( !ftype.icmp( "projectile" ) )
		firetype[firemodeindex] = FT_PROJECTILE;
	else if ( !ftype.icmp( "bullet" ) )
		firetype[firemodeindex] = FT_BULLET;
	else if ( !ftype.icmp( "melee" ) )
		firetype[firemodeindex] = FT_MELEE;
	else if ( !ftype.icmp( "special_projectile" ) )
		firetype[firemodeindex] = FT_SPECIAL_PROJECTILE;
	else if ( !ftype.icmp( "none" ) )
		firetype[firemodeindex] = FT_NONE;
	else
		warning( "Weapon::SetFireType", "unknown firetype: %s\n", ftype.c_str() );
}

//======================
//Weapon::GetFireType
//======================
firetype_t Weapon::GetFireType( firemode_t mode ) {
	return firetype[mode];
}

//======================
//Weapon::SetProjectile
//======================
void Weapon::SetProjectile( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	projectileModel[firemodeindex] = ev->GetString( 1 );
	CacheResource( projectileModel[firemodeindex].c_str(), this );
}

//======================
//Weapon::SetBulletDamage
//======================
void Weapon::SetBulletDamage( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	bulletdamage[firemodeindex] = ev->GetFloat( 1 );
}

//======================
//Weapon::SetBulletKnockback
//======================
void Weapon::SetBulletKnockback( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	bulletknockback[firemodeindex] = ev->GetFloat( 1 );
}

//======================
//Weapon::SetBulletRange
//======================
void Weapon::SetBulletRange( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	bulletrange[firemodeindex] = ev->GetFloat( 1 );
}

//======================
//Weapon::SetRange
//======================
void Weapon::SetRange( Event *ev ) {
	SetBulletRange( ev );
}

//======================
//Weapon::SetBulletCount
//======================
void Weapon::SetBulletCount( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	bulletcount[firemodeindex] = ev->GetFloat( 1 );
}

//======================
//Weapon::SetBulletSpread
//======================
void Weapon::SetBulletSpread( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	bulletspread[firemodeindex].x = ev->GetFloat( 1 );
	bulletspread[firemodeindex].y = ev->GetFloat( 2 );
}

//======================
//Weapon::SetHand
//======================
void Weapon::SetHand( Event *ev ) {
	str side;

	side = ev->GetString( 1 );

	if ( !Q_stricmp( side.c_str(), "righthand" ) || !Q_stricmp( side.c_str(), "right" ) )
		hand = WEAPON_RIGHT;
	else if ( !Q_stricmp( side.c_str(), "any" ) )
		hand = WEAPON_ANY;
	else {
		warning( "Weapon::SetHand", "Unknown side %s\n", side.c_str() );
		assert( 0 );
	}
}

//======================
//Weapon::Alternate
//======================
void Weapon::Alternate( Event *ev ) {
	int i;

	Event *altev = new Event( ev->GetToken( 1 ) );

	firemodeindex = FIRE_ALTERNATE;

	for ( i = 2; i <= ev->NumArgs(); i++ ) {
		altev->AddToken( ev->GetToken( i ) );
	}

	ProcessEvent( altev );
	firemodeindex = FIRE_PRIMARY;
}

//====================
//Weapon::AutoAim
//====================
void Weapon::AutoAim( Event *ev ) {
	autoaim = qtrue;
}

//====================
//Weapon::Crosshair
//====================
void Weapon::Crosshair( Event *ev ) {
	crosshair = (qboolean)ev->GetBoolean( 1 );
}

//====================
//Weapon::TorsoAim
//====================
void Weapon::TorsoAim( Event *ev ) {
	torsoaim = ev->GetFloat( 1 );
}

//====================
//Weapon::LeftAttachToTag
//====================
void Weapon::LeftAttachToTag( Event *ev ) {
	left_attachToTag = ev->GetString( 1 );
}

//====================
//Weapon::RightAttachToTag
//====================
void Weapon::RightAttachToTag( Event *ev ) {
	right_attachToTag = ev->GetString( 1 );
}

//====================
//Weapon::DualAttachToTag
//====================
void Weapon::DualAttachToTag( Event *ev ) {
	dual_attachToTag = ev->GetString( 1 );
}

//====================
//Weapon::LeftHolsterAttachToTag
//====================
void Weapon::LeftHolsterAttachToTag( Event *ev ) {
	leftholster_attachToTag = ev->GetString( 1 );
}

//====================
//Weapon::RightHolsterAttachToTag
//====================
void Weapon::RightHolsterAttachToTag( Event *ev ) {
	rightholster_attachToTag = ev->GetString( 1 );
}

//====================
//Weapon::DualHolsterAttachToTag
//====================
void Weapon::DualHolsterAttachToTag( Event *ev ) {
	dualholster_attachToTag = ev->GetString( 1 );
}

//====================
//Weapon::SetLeftHolsterAngles
//====================
void Weapon::SetLeftHolsterAngles( Event *ev ) {
	leftHolsterAngles = ev->GetVector( 1 );
}

//====================
//Weapon::SetRightHolsterAngles
//====================
void Weapon::SetRightHolsterAngles( Event *ev ) {
	rightHolsterAngles = ev->GetVector( 1 );
}

//====================
//Weapon::SetDualHolsterAngles
//====================
void Weapon::SetDualHolsterAngles( Event *ev ) {
	dualHolsterAngles = ev->GetVector( 1 );
}

//====================
//Weapon::SetHolsterScale
//====================
void Weapon::SetHolsterScale( Event *ev ) {
	holsterScale = ev->GetFloat( 1 );
}

//====================
//Weapon::SetQuiet
//====================
void Weapon::SetQuiet( Event *ev ) {
	quiet = qtrue;
}

//====================
//Weapon::SetLoopFire
//====================
void Weapon::SetLoopFire( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	loopfire[firemodeindex] = qtrue;
}

//======================
//Weapon::SetMeansOfDeath
//======================
void Weapon::SetMeansOfDeath( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	meansofdeath[firemodeindex] = (meansOfDeath_t)MOD_string_to_int( ev->GetString( 1 ) );
}

//======================
//Weapon::GetMeansOfDeath
//======================
meansOfDeath_t Weapon::GetMeansOfDeath( firemode_t mode ) {
	assert( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) );

	if ( ( mode >= 0 ) && ( mode < MAX_FIREMODES ) )
		return meansofdeath[mode];
	else {
		warning( "Weapon::GetMeansOfDeath", "Invalid mode %d\n", mode );
		return MOD_NONE;
	}
}

//======================
//Weapon::SetAimTarget
//======================
void Weapon::SetAimTarget( Entity *ent ) {
	aim_target = ent;
}

//======================
//Weapon::WorldHitSpawn
//======================
void Weapon::WorldHitSpawn( firemode_t mode, Vector origin, Vector angles, float life ) {
	if ( !worldhitspawn[mode].length() )
		return;

	Animate *ent;

	ent = new Animate;
	ent->setModel( worldhitspawn[mode] );
	ent->setMoveType( MOVETYPE_NONE );
	ent->RandomAnimate( "idle" );
	ent->setOrigin( origin );
	ent->setAngles( angles );

	ent->PostEvent( EV_Remove, life );
}

bool Weapon::allowDeadTime( void ) {
	return false;
}

//======================
//Weapon::SetWorldHitSpawn
//======================
void Weapon::SetWorldHitSpawn( Event *ev ) {
	assert( ( firemodeindex >= 0 ) && ( firemodeindex < MAX_FIREMODES ) );
	worldhitspawn[firemodeindex] = ev->GetString( 1 );
}

void Weapon::MakeNoise( Event *ev ) {
	float    radius = 500;
	qboolean force = qfalse;

	if ( ev->NumArgs() > 0 )
		radius = ev->GetFloat( 1 );

	if ( ev->NumArgs() > 1 )
		force = (qboolean)ev->GetBoolean( 2 );

	if ( attached && ( next_noise_time <= level.time || force ) ) {
		BroadcastSound( radius );
		next_noise_time = level.time + 1;
	}
}
