//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Inventory items

#include "inventoryitem.h"
#include "player.h"
#include "g_phys.h"
#include "weapon.h"

class RageBox : public InventoryItem {
private:
	int savedcontroller;
	int savedscale;

public:
	RageBox();
	void Use( Event *ev );
	void Wearoff( Event *ev );
	void Effects1( Event *ev );
	void Effects2( Event *ev );
	CLASS_PROTOTYPE( RageBox );

	virtual void Archive( Archiver &arc );
};

class GrasshopperTea : public InventoryItem {
public:
	GrasshopperTea();
	void Use( Event *ev );
	void Wearoff( Event *ev );
	CLASS_PROTOTYPE( GrasshopperTea );
};

class DarkenedLookingGlass : public InventoryItem {
public:
	DarkenedLookingGlass();
	void Use( Event *ev );
	CLASS_PROTOTYPE( DarkenedLookingGlass );
};

class ShellOfTheMockTurtle : public InventoryItem {
public:
	ShellOfTheMockTurtle();
	void Use( Event *ev );
	CLASS_PROTOTYPE( ShellOfTheMockTurtle );
};

class WeaponPickup : public InventoryItem {
private:
	Animate *pickupmodel;
	Entity  *altar;

public:
	WeaponPickup();
	~WeaponPickup();
	virtual void Archive( Archiver &arc );
	virtual void Think( void );
	void         SetWeaponModel( Event *ev );
	void         AltarHide( Event *ev );
	void         Use( Event *ev );
	CLASS_PROTOTYPE( WeaponPickup );
};

Event EV_InventoryItem_Use
	(
	"useinvitem",
	EV_DEFAULT,
	NULL,
	NULL,
	"Use this inventory item."
	);

extern Event EV_WeaponPickup_SetWeaponModel;

void InventoryItem::UseEvent( Event *ev ) {
	Event *event;

	owner = (Sentient *)ev->GetEntity( 1 );
	owner->ProcessEvent( EV_Sentient_StopOnFire );

	event = new Event( EV_Player_PowerupTimer );
	event->AddInteger( poweruptimer );
	event->AddInteger( poweruptype );
	owner->ProcessEvent( event );

	if ( poweruptimer ) {
		switch ( skill->integer ) {
		case 0:
		case 1:
			timeradjust = 0;
			break;
		case 2:
			timeradjust = poweruptimer * -0.2f;
			break;
		case 3:
			timeradjust = poweruptimer * -0.4f;
			break;
		}
	}
}

static inline float GetMaxMana( Player *p ) {
	return p->max_mana;
}

static inline float GetMana( Player *p ) {
	return p->mana;
}

static inline void AddMana( Player *p, float mana_increase ) {
	p->mana += mana_increase;
	if ( p->mana > p->max_mana ) {
		p->mana = p->max_mana;
	}
}

void GrasshopperTea::Use( Event *ev ) {
	Entity  *ent;
	Event   *event;
	Weapon  *weapon;
	Animate *effect;
	Animate *wings;
	Animate *headgear;

	InventoryItem::UseEvent( ev );

	ent = ev->GetEntity( 1 );

	allow_deadtime = false;
	ProcessEvent( EV_Hide );

	event = new Event( EV_Anim );
	event->AddString( "done" );
	ProcessEvent( event );

	event = new Event( EV_Player_DeadTime );
	if ( level.time < level.dead_time_end ) {
		event->AddFloat( level.dead_time_end + 6.0 - level.time );
	} else {
		event->AddFloat( 6.0f );
	}

	ent->ProcessEvent( event );

	weapon = ( (Sentient *)ent )->GetActiveWeapon( WEAPON_RIGHT );
	if ( weapon ) {
		event = new Event( EV_Resize );
		event->AddFloat( 0 );
		event->AddFloat( 1 );
		event->AddFloat( 1 );
		event->AddFloat( 0.01f );
		event->AddInteger( 1 );
		weapon->ProcessEvent( event );

		event = new Event( EV_Resize );
		event->AddFloat( 0 );
		event->AddFloat( 1 );
		event->AddFloat( 0.01f );
		event->AddFloat( 1 );
		event->AddInteger( 0 );
		weapon->PostEvent( event, 3.5f );
	}

	event = new Event( EV_CamFade );
	event->AddFloat( 0.5f );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	ent->PostEvent( event, 2.5f );

	effect = new Animate;
	effect->setModel( "w_grasshopper_pickup.tik" );
	effect->attach( ent->entnum, gi.Tag_NumForName( ent->edict->s.modelindex, "tag_03" ), qtrue, vec_zero );
	effect->allow_deadtime = false;

	event = new Event( EV_Anim );
	event->AddString( "topon" );
	effect->PostEvent( event, FRAMETIME * 15 );

	event = new Event( EV_Anim );
	event->AddString( "fronton" );
	effect->PostEvent( event, FRAMETIME * 25 );

	event = new Event( EV_Anim );
	event->AddString( "topoff" );
	effect->PostEvent( event, FRAMETIME * 45 );

	event = new Event( EV_Anim );
	event->AddString( "poof" );
	effect->PostEvent( event, FRAMETIME * 93 );

	effect->setMoveType( MOVETYPE_BOUNCE );
	effect->PostEvent( EV_Detach, FRAMETIME * 60 );
	effect->PostEvent( EV_Remove, FRAMETIME * 95 );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL1" );
	event->AddString( "+skin2" );
	ent->PostEvent( event, 2.5f );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL6" );
	event->AddString( "+skin1" );
	ent->PostEvent( event, 2.5f );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL7" );
	event->AddString( "+skin1" );
	ent->PostEvent( event, 2.5f );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL8" );
	event->AddString( "+skin1" );
	ent->PostEvent( event, 2.5f );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL19" );
	event->AddString( "+skin1" );
	ent->PostEvent( event, 2.5f );

	wings = new Animate;
	wings->allow_deadtime = false;
	wings->setModel( "wings.tik" );
	wings->attach( ent->entnum, gi.Tag_NumForName( ent->edict->s.modelindex, "tag_back" ), qtrue, vec_zero );
	wings->setScale( 0.01f );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 1.5f );
	event->AddFloat( 0.01f );
	event->AddFloat( 1.25f );
	event->AddInteger( 0 );
	wings->PostEvent( event, 3.0f );

	headgear = new Animate;
	headgear->allow_deadtime = false;
	headgear->setModel( "headgear.tik" );
	headgear->attach( ent->entnum, gi.Tag_NumForName( ent->edict->s.modelindex, "tag_head" ), qtrue, vec_zero );
	headgear->setScale( 0.01f );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 1 );
	event->AddFloat( 0.01f );
	event->AddFloat( 1 );
	event->AddInteger( 0 );
	headgear->PostEvent( event, 3.5f );

	event = new Event( EV_CamFade );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	ent->PostEvent( event, timeradjust + 23.5 );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 0.01f );
	event->AddInteger( 1 );
	headgear->PostEvent( event, timeradjust + 23.5 );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 3 );
	event->AddFloat( 1 );
	event->AddFloat( 0.01f );
	event->AddInteger( 1 );
	wings->PostEvent( event, timeradjust + 23 );

	event = new Event( EV_Detach );
	wings->PostEvent( event, timeradjust + 27 );

	event = new Event( EV_Remove );
	wings->PostEvent( event, timeradjust + 27.5 );

	event = new Event( EV_Detach );
	headgear->PostEvent( event, timeradjust + 27 );

	event = new Event( EV_Remove );
	headgear->PostEvent( event, timeradjust + 27.5 );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL1" );
	event->AddString( "-skin2" );
	ent->PostEvent( event, timeradjust + 23.5 );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL6" );
	event->AddString( "-skin1" );
	ent->PostEvent( event, timeradjust + 23.5 );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL7" );
	event->AddString( "-skin1" );
	ent->PostEvent( event, timeradjust + 23.5 );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL8" );
	event->AddString( "-skin1" );
	ent->PostEvent( event, timeradjust + 23.5 );

	event = new Event( EV_SurfaceModelEvent );
	event->AddString( "MATERIAL19" );
	event->AddString( "-skin1" );
	ent->PostEvent( event, timeradjust + 23.5 );

	PostEvent( EV_Remove, timeradjust + poweruptimer );
}

CLASS_DECLARATION( Item, InventoryItem, NULL ) {
	{ &EV_InventoryItem_Use, &InventoryItem::UseEvent },
	{ NULL, NULL }
};
InventoryItem::InventoryItem() {
	if ( LoadingSavegame ) {
		return;
	}

	altarDetach();
	poweruptype = 0;
	poweruptimer = 0;

	// All powerups are inventory items
	if ( DM_FLAG( DF_NO_POWERUPS ) ) {
		PostEvent( EV_Remove, EV_REMOVE );
	}
}


Event EV_GrasshopperTea_Wearoff
	(
	"grasshoppertea_wearoff",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is called when the effect wears off."
	);

CLASS_DECLARATION( InventoryItem, GrasshopperTea, "GrasshopperTea" ) {
	{ &EV_GrasshopperTea_Wearoff, &GrasshopperTea::Wearoff },
	{ &EV_InventoryItem_Use, &GrasshopperTea::Use },
	{ NULL, NULL }
};
GrasshopperTea::GrasshopperTea() {
	poweruptype = POWERUP_GRASSHOPPERTEA;
	poweruptimer = 26;
}

void GrasshopperTea::Wearoff( Event *ev ) {
	CancelPendingEvents();
	ProcessEvent( EV_Remove );
}


Event EV_RageBox_Wearoff
	(
	"ragebox_wearoff",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is called when the effect wears off."
	);

Event EV_RageBox_Effects1
	(
	"ragebox_effects1",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is called to change player."
	);

Event EV_RageBox_Effects2
	(
	"ragebox_effects2",
	EV_DEFAULT,
	NULL,
	NULL,
	"Is called to change player."
	);

CLASS_DECLARATION( InventoryItem, RageBox, "RageBox" ) {
	{ &EV_RageBox_Wearoff, &RageBox::Wearoff },
	{ &EV_RageBox_Effects1, &RageBox::Effects1 },
	{ &EV_RageBox_Effects2, &RageBox::Effects2 },
	{ &EV_InventoryItem_Use, &RageBox::Use },
	{ NULL, NULL }
};
RageBox::RageBox() {
	poweruptype = POWERUP_RAGEBOX;
	poweruptimer = 42;
}

void RageBox::Archive( Archiver &arc ) {
	InventoryItem::Archive( arc );
	arc.ArchiveInteger( &savedcontroller );
	arc.ArchiveInteger( &savedscale );
}

void RageBox::Effects2( Event *ev ) {
	PostEvent( EV_Remove, poweruptimer + timeradjust );
}

DarkenedLookingGlass::DarkenedLookingGlass() {
	poweruptype = POWERUP_LOOKINGGLASS;
	poweruptimer = 45;
}


CLASS_DECLARATION( InventoryItem, DarkenedLookingGlass, "DarkenedLookingGlass" ) {
	{ &EV_InventoryItem_Use, &DarkenedLookingGlass::Use },
	{ NULL, NULL }
};
ShellOfTheMockTurtle::ShellOfTheMockTurtle() {
	poweruptype = POWERUP_MOCKTURTLESHELL;
	poweruptimer = 0;
}


CLASS_DECLARATION( InventoryItem, ShellOfTheMockTurtle, "ShellOfTheMockTurtle" ) {
	{ &EV_InventoryItem_Use, &ShellOfTheMockTurtle::Use },
	{ NULL, NULL }
};
WeaponPickup::WeaponPickup() {
	Entity *ent = g_entities[0].entity;

	poweruptype = POWERUP_WEAPONPICKUP;
	poweruptimer = 0;
	pickupmodel = NULL;

	if ( !ent ) {
		PostEvent( EV_WeaponPickup_SetWeaponModel, FRAMETIME );
	}
}

void WeaponPickup::Archive( Archiver &arc ) {
	InventoryItem::Archive( arc );
	arc.ArchiveObjectPointer( (Class **)&pickupmodel );
	arc.ArchiveObjectPointer( (Class **)&altar );
}

void WeaponPickup::Think( void ) {
	if ( level.dead_time_end < level.time ) {
		Vector pos = origin;

		pos.z = sin( level.time * 5 ) * 10 + 50 + pos.z;
		pickupmodel->setOrigin( pos );
	}
}


Event EV_WeaponPickup_SetWeaponModel
	(
	"setweaponmodel",
	EV_DEFAULT,
	NULL,
	NULL,
	"posted after level start to set the weapon model -- not for script use"
	);

Event EV_WeaponPickup_AltarHide
	(
	"altarhide",
	EV_DEFAULT,
	"I",
	"hide_switch",
	"hides weapon altar and associated model"
	);

CLASS_DECLARATION( InventoryItem, WeaponPickup, "WeaponPickup" ) {
	{ &EV_WeaponPickup_SetWeaponModel, &WeaponPickup::SetWeaponModel },
	{ &EV_WeaponPickup_AltarHide, &WeaponPickup::AltarHide },
	{ &EV_InventoryItem_Use, &WeaponPickup::Use },
	{ NULL, NULL }
};
void RageBox::Effects1( Event *ev ) {
	Vector   pos;
	Animate *gas;

	pos = owner->gunoffset;
	pos.z += 50;

	gas = new Animate;
	gas->allow_deadtime = false;
	gas->setModel( "fx_ragegas.tik" );
	gas->Ghost( NULL );
	gas->setMoveType( MOVETYPE_NONE );
	gas->RandomAnimate( "idle" );
	gas->setOrigin( pos );

	pos = pos - ( owner->origin + Vector( 0, 0, 60 ) );
	gas->setAngles( pos.toAngles() );

	gas->PostEvent( EV_Remove, 1.8f );
}

void RageBox::Wearoff( Event *ev ) {
	owner->SetControllerScale( TORSO_TAG, savedscale );
	CancelPendingEvents();
	PostEvent( EV_Remove, 0 );
}

void WeaponPickup::AltarHide( Event *ev ) {
	qboolean hide;

	hide = qtrue;
	if ( ev->NumArgs() > 0 ) {
		hide = (qboolean)ev->GetInteger( 1 );
	}

	if ( hide ) {
		ProcessEvent( EV_Hide );
		if ( pickupmodel )
			pickupmodel->ProcessEvent( EV_Hide );
		flags &= ~FL_THINK;
	} else {
		ProcessEvent( EV_Show );
		if ( pickupmodel )
			pickupmodel->ProcessEvent( EV_Show );
		flags |= FL_THINK;
	}
}

void WeaponPickup::SetWeaponModel( Event *ev ) {
	if ( !pickupmodel && ( item_name != "nothing" ) ) {
		pickupmodel = new Animate;

		str model;

		model = "a_" + item_name;
		pickupmodel->setModel( model );
		pickupmodel->setOrigin( origin );
		pickupmodel->setAngles( Vector( 0, 0, 1 ).toAngles() );
		flags |= FL_THINK;
	}
}


void RageBox::Use( Event *ev ) {
	Sentient *sentient;
	Weapon   *weapon;
	Animate  *effect;
	Event    *event;

	InventoryItem::UseEvent( ev );

	sentient = (Sentient *)ev->GetEntity( 1 );
	sentient->allow_deadtime = false;

	event = new Event( EV_Player_DeadTime );
	if ( level.time < level.dead_time_end ) {
		event->AddFloat( level.dead_time_end + 13 - level.time );
	} else {
		event->AddFloat( 13 );
	}
	sentient->ProcessEvent( event );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 1.0f );
	event->AddFloat( 1.0f );
	event->AddFloat( 0.01f );
	event->AddInteger( 1 );
	PostEvent( event, 9.0f );
	PostEvent( EV_Remove, 9.1f );

	weapon = sentient->GetActiveWeapon( WEAPON_RIGHT );
	if ( weapon ) {
		event = new Event( EV_Resize );
		event->AddFloat( 0 );
		event->AddFloat( 1.0f );
		event->AddFloat( 1.0f );
		event->AddFloat( 0.01f );
		event->AddInteger( 1 );
		weapon->ProcessEvent( event );

		event = new Event( EV_Resize );
		event->AddFloat( 0 );
		event->AddFloat( 1.0f );
		event->AddFloat( 0.01f );
		event->AddFloat( 1.0f );
		event->AddInteger( 0 );
		weapon->PostEvent( event, 8.0f );
	}

	event = new Event( EV_CamFade );
	event->AddFloat( 0.5f );
	event->AddFloat( 1.0f );
	event->AddFloat( 0 );
	event->AddFloat( 0 );
	event->AddFloat( 0.25f );
	sentient->PostEvent( event, timeradjust + poweruptimer );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL1" );
	ev->AddString( "+skin3" );
	sentient->PostEvent( ev, 2.5f );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL6" );
	ev->AddString( "+skin2" );
	sentient->PostEvent( ev, 2.5f );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL7" );
	ev->AddString( "+skin2" );
	sentient->PostEvent( ev, 2.5f );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL8" );
	ev->AddString( "+skin2" );
	sentient->PostEvent( ev, 2.5f );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL19" );
	ev->AddString( "+skin2" );
	sentient->PostEvent( ev, 2.5f );

	effect = new Animate;
	effect->setModel( "fx_ragebox_light.tik" );
	effect->attach( sentient->entnum, gi.Tag_NumForName( sentient->edict->s.modelindex, "origin" ), qtrue, Vector( 0, 0, 64 ) );
	effect->allow_deadtime = false;

	event = new Event( EV_Anim );
	event->AddString( "lightemup" );
	effect->PostEvent( event, 7.0f );

	event = new Event( EV_Anim );
	event->AddString( "lightdown" );
	effect->PostEvent( event, timeradjust + 39 );

	effect->PostEvent( EV_Detach, timeradjust + 43.5 );
	effect->PostEvent( EV_Remove, timeradjust + 44 );

	effect = new Animate;
	effect->setModel( "a_rage_back_left.tik" );
	effect->attach( sentient->entnum, gi.Tag_NumForName( sentient->edict->s.modelindex, "tag_back" ), qtrue, vec_zero );
	effect->setScale( 0.01f );
	effect->allow_deadtime = false;

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( G_Random( 2 ) + 3 );
	event->AddFloat( 0.01f );
	event->AddFloat( G_CRandom( 0.25f ) + 1 );
	event->AddInteger( 0 );
	effect->PostEvent( event, 3.5f );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 2.0f );
	event->AddFloat( 1.0f );
	event->AddFloat( 0.01f );
	event->AddInteger( 1 );
	effect->PostEvent( event, timeradjust + 39.5 );

	effect->PostEvent( EV_Detach, timeradjust + 42 );
	effect->PostEvent( EV_Remove, timeradjust + 42.125 );

	effect = new Animate;
	effect->setModel( "a_rage_back_right.tik" );
	effect->attach( sentient->entnum, gi.Tag_NumForName( sentient->edict->s.modelindex, "tag_back" ), qtrue, vec_zero );
	effect->setScale( 0.01f );
	effect->allow_deadtime = false;

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( G_Random( 3 ) + 4 );
	event->AddFloat( 0.01f );
	event->AddFloat( G_CRandom( 0.25f ) + 1 );
	event->AddInteger( 0 );
	effect->PostEvent( event, 3.2f );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 2.0f );
	event->AddFloat( 1.0f );
	event->AddFloat( 0.01f );
	event->AddInteger( 1 );
	effect->PostEvent( event, timeradjust + 39.5 );

	effect->PostEvent( EV_Detach, timeradjust + 42 );
	effect->PostEvent( EV_Remove, timeradjust + 42.125 );

	effect = new Animate;
	effect->setModel( "a_rage_hair.tik" );
	effect->attach( sentient->entnum, gi.Tag_NumForName( sentient->edict->s.modelindex, "tag_head" ), qtrue, vec_zero );
	effect->setScale( 0.01f );
	effect->allow_deadtime = false;

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 4.0f );
	event->AddFloat( 0.01f );
	event->AddFloat( 1.0f );
	event->AddInteger( 0 );
	effect->PostEvent( event, 3.5f );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 2.0f );
	event->AddFloat( 1.0f );
	event->AddFloat( 0.01f );
	event->AddInteger( 0 );
	effect->PostEvent( event, timeradjust + 39.5 );

	effect->PostEvent( EV_Detach, timeradjust + 42 );
	effect->PostEvent( EV_Remove, timeradjust + 42.125 );

	effect = new Animate;
	effect->setModel( "a_rage_claw.tik" );
	effect->attach( sentient->entnum, gi.Tag_NumForName( sentient->edict->s.modelindex, "tag_leftforearm" ), qtrue, vec_zero );
	effect->setScale( 0.01f );
	effect->allow_deadtime = false;

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 4.0f );
	event->AddFloat( 0.01f );
	event->AddFloat( 1.0f );
	event->AddInteger( 0 );
	effect->PostEvent( event, 3.5f );

	event = new Event( EV_Resize );
	event->AddFloat( 0 );
	event->AddFloat( 2.0f );
	event->AddFloat( 1.0f );
	event->AddFloat( 0.01f );
	event->AddInteger( 0 );
	effect->PostEvent( event, timeradjust + 39.5 );

	effect->PostEvent( EV_Detach, timeradjust + 42 );
	effect->PostEvent( EV_Remove, timeradjust + 42.125 );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL2" );
	ev->AddString( "+nodraw" );
	sentient->PostEvent( ev, 8.0f );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL19" );
	ev->AddString( "+nodraw" );
	sentient->PostEvent( ev, 7.75f );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL2" );
	ev->AddString( "-nodraw" );
	sentient->PostEvent( ev, timeradjust + 39 );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL19" );
	ev->AddString( "-nodraw" );
	sentient->PostEvent( ev, timeradjust + 38.75 );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL1" );
	ev->AddString( "-skin3" );
	sentient->PostEvent( ev, timeradjust + 37.5 );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL6" );
	ev->AddString( "-skin2" );
	sentient->PostEvent( ev, timeradjust + 37.5 );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL7" );
	ev->AddString( "-skin2" );
	sentient->PostEvent( ev, timeradjust + 37.5 );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL8" );
	ev->AddString( "-skin2" );
	sentient->PostEvent( ev, timeradjust + 37.5 );

	ev = new Event( EV_SurfaceModelEvent );
	ev->AddString( "MATERIAL19" );
	ev->AddString( "-skin2" );
	sentient->PostEvent( ev, timeradjust + 37.5 );

	PostEvent( EV_RageBox_Effects1, 1.0f );
	PostEvent( EV_Remove, timeradjust + poweruptimer );
}

void DarkenedLookingGlass::Use( Event *ev ) {
	Entity  *ent;
	Event   *event;
	Weapon  *weapon;
	Animate *effect;

	InventoryItem::UseEvent( ev );

	ent = ev->GetEntity( 1 );

	event = new Event( EV_Anim );
	event->AddString( "pickup" );
	ProcessEvent( event );

	weapon = ( (Sentient *)ent )->GetActiveWeapon( WEAPON_RIGHT );
	if ( weapon ) {
		event = new Event( EV_Resize );
		event->AddFloat( 0 );
		event->AddFloat( 1 );
		event->AddFloat( 1 );
		event->AddFloat( 0.01f );
		event->AddInteger( 1 );
		weapon->ProcessEvent( event );

		event = new Event( EV_Resize );
		event->AddFloat( 0 );
		event->AddFloat( 1 );
		event->AddFloat( 0.01f );
		event->AddFloat( 1 );
		event->AddInteger( 0 );
		weapon->PostEvent( event, 7 );
	}

	event = new Event( EV_Player_DeadTime );
	if ( level.time < level.dead_time_end ) {
		event->AddFloat( level.dead_time_end + 7.5 - level.time );
	} else {
		event->AddFloat( 7.5f );
	}

	ent->ProcessEvent( event );

	effect = new Animate;
	effect->setModel( "fx_lookingglass.tik" );
	effect->attach( owner->entnum, gi.Tag_NumForName( ent->edict->s.modelindex, "origin" ), qtrue, vec_zero );
	effect->allow_deadtime = false;

	event = new Event( EV_Anim );
	event->AddString( "splash" );
	effect->PostEvent( event, FRAMETIME * 148 );
	effect->PostEvent( EV_Detach, FRAMETIME * 155 );
	effect->PostEvent( EV_Remove, FRAMETIME * 156 );

	effect = new Animate;
	effect->setModel( "w_lookingglass_pickup.tik" );
	effect->attach( ent->entnum, gi.Tag_NumForName( ent->edict->s.modelindex, "tag_03" ), qtrue, vec_zero );
	effect->allow_deadtime = false;
	effect->PostEvent( EV_Detach, FRAMETIME * 173 );
	effect->PostEvent( EV_Remove, FRAMETIME * 174 );

	event = new Event( EV_Anim );
	event->AddString( "superpower" );
	effect->PostEvent( event, FRAMETIME * 92 );

	event = new Event( EV_Anim );
	event->AddString( "done" );
	PostEvent( event, FRAMETIME * 13 );

	event = new Event( EV_CamFade );
	event->AddFloat( 0.3f );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	event->AddFloat( 1 );
	ent->PostEvent( event, FRAMETIME * 152 );

	event = new Event( EV_Player_Stealth );
	event->AddInteger( 1 );
	ent->PostEvent( event, FRAMETIME * 153 );

	event = new Event( EV_Player_Stealth );
	event->AddInteger( 0 );
	ent->PostEvent( event, timeradjust + 45 );

	PostEvent( EV_Remove, 1.0f );
}

void ShellOfTheMockTurtle::Use( Event *ev ) {
	InventoryItem::UseEvent( ev );
	( (Sentient *)ev->GetEntity( 1 ) )->mock_turtle_shell = true;
}

WeaponPickup::~WeaponPickup() {
	if ( pickupmodel && !g_inLevelCleanUp ) {
		Animate *flash;
		Event   *ev;

		flash = new Animate;
		flash->setModel( "altar_flash.tik" );
		flash->setOrigin( origin );
		flash->PostEvent( EV_Remove, 1.0f );

		ev = new Event( EV_Resize );
		ev->AddFloat( 0 );
		ev->AddFloat( 1 );
		ev->AddFloat( 1 );
		ev->AddFloat( 0.1f );
		ev->AddInteger( 1 );
		pickupmodel->PostEvent( ev, 0.5f );
		pickupmodel->PostEvent( EV_Remove, 1.5f );
		pickupmodel = NULL;
	}
	flags &= ~FL_THINK;
}

void WeaponPickup::Use( Event *ev ) {
	Entity *ent;
	Item   *item;
	int     amount;
	int     max;
	Player *player;

	ent = ev->GetEntity( 1 );
	flags &= ~FL_THINK;
	if ( pickupmodel ) {
		Think();
		pickupmodel->ProcessEvent( EV_Remove );
		pickupmodel = NULL;
	}

	str name;

	name = "w_" + item_name;

	amount = 0;
	max = 1;
	item = ( (Sentient *)ent )->FindItem( name.c_str() );
	if ( item ) {
		amount = item->getAmount();
		max = item->MaxAmount();
	}

	if ( Q_stricmp( item_name.c_str(), "nothing" ) ) {
		( (Sentient *)ent )->giveItem( name, 1 );
	}

	player = (Player *)ent;
	AddMana( player, GetMaxMana( player ) - GetMana( player ) );

	ent->Sound( "weapon_pickup" );

	if ( ( amount < max ) && ( mass != 42 ) ) {
		Event *e;

		e = new Event( EV_Player_UseItem );
		e->AddString( name.c_str() );
		ent->PostEvent( e, 1.5f );
	}

	PostEvent( EV_Remove, poweruptimer );
}
