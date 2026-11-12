//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class of entity that can carry other entities, and use weapons.
//

#ifndef __SENTIENT_H__
#define __SENTIENT_H__

#include "container.h"
#include "animate.h"

extern Event EV_Sentient_Attack;
extern Event EV_Sentient_Charge;
extern Event EV_Sentient_ReleaseAttack;
extern Event EV_Sentient_GiveWeapon;
extern Event EV_Sentient_GiveAmmo;
extern Event EV_Sentient_GiveArmor;
extern Event EV_Sentient_GiveItem;
extern Event EV_Sentient_GiveTargetname;
extern Event EV_Sentient_GiveHealth;
extern Event EV_Sentient_SetBloodModel;
extern Event EV_Sentient_UselessCheck;
extern Event EV_Sentient_TurnOffShadow;
extern Event EV_Sentient_TurnOnShadow;
extern Event EV_Sentient_AddImmunity;
extern Event EV_Sentient_RemoveImmunity;
extern Event EV_Sentient_UpdateOffsetColor;
extern Event EV_Sentient_JumpXY;
extern Event EV_Sentient_MeleeAttackStart;
extern Event EV_Sentient_MeleeAttackEnd;
extern Event EV_Sentient_BlockStart;
extern Event EV_Sentient_BlockEnd;
extern Event EV_Sentient_SetMouthAngle;
extern Event EV_Sentient_SpawnBloodyGibs;
extern Event EV_Sentient_StopOnFire;
extern Event EV_Sentient_WeaponAnimation;
extern Event EV_Sentient_DoBlink;

// Shutup compiler
class Weapon;
class Item;
class Ammo;

#define MAX_ACTIVE_WEAPONS NUM_ACTIVE_WEAPONS

typedef SafePtr<Weapon> WeaponPtr;

#define POWERUP_GRASSHOPPERTEA     (1<<0)
#define POWERUP_RAGEBOX            (1<<1)
#define POWERUP_FROZEN             (1<<2)
#define POWERUP_MOCKTURTLESHELL    (1<<3)
#define POWERUP_LOOKINGGLASS       (1<<4)
#define POWERUP_WEAPONPICKUP       (1<<5)
#define POWERUP_CHESSPUZZLE        (1<<6)

class Sentient : public Animate {
public:
	CLASS_PROTOTYPE( Sentient );

	Sentient();
	virtual ~Sentient();
	Weapon           *GetActiveWeapon( weaponhand_t hand );
	void              ListInventory( void );
	int               AmmoCount( str ammo_type );
	int               UseAmmo( str ammo_type, float amount );
	void              GiveAmmo( str type, int amount, int max_amount = -1 );
	void              RemoveItem( Item *object );
	int               AmmoIndex( str ammo_type );
	void              ChangeWeapon( Weapon *weapon, weaponhand_t hand );
	Weapon           *BestWeapon( Weapon *ignore = NULL );
	int               NumWeapons( void );
	Item             *FindItemByClassName( const char *classname );
	Item             *FindItemByModelname( const char *modelname );
	Item             *FindItemByExternalName( const char *externalname );
	void              FreeInventory( void );
	int               MaxAmmoCount( str ammo_type );
	Ammo             *FindAmmoByName( str name );
	void              takeItem( const char *itemname );
	Item             *NextItem( Item *item );
	Item             *PrevItem( Item *item );
	void              DoubleArmor( void );
	void              SetOffsetColor( float r, float g, float b, float time );
	virtual void      setModel( const char *model );

protected:
	Container<int>    inventory;
	Container<Ammo *> ammo_inventory;

	WeaponPtr newWeapon;
	int       poweruptype;
	int       poweruptimer;
	int       firing_frame;
	int       firing_anim;
	Vector    offset_color;
	Vector    offset_delta;
	float     offset_time;
	float     charge_start_time;

	str blood_model;

	str            mana_model;
	int            blink_state;
	str            blink_surface;
	float          blink_delay;
	float          knockback_multiplier;
	Entity        *breath_effect;
	Container<int> immunities;
	WeaponPtr      activeWeaponList[MAX_ACTIVE_WEAPONS];

	void     SetBloodModel( Event *ev );
	void     AddBloodSpurt( Vector direction, Vector position, float damage );
	qboolean ShouldBleed( int meansofdeath, qboolean dead );
	qboolean ShouldGib( int meansofdeath, float damage );
	str      GetBloodSpurtName( void );
	str      GetBloodSplatName( void );
	float    GetBloodSplatSize( void );
	str      GetGibName( void );
	void     UpdateOffsetColor( Event *ev );
	void     DetachAllActiveWeapons( void );
	void     AttachAllActiveWeapons( void );
	qboolean IsActiveWeapon( Weapon *weapon );
	void     ActivateWeapon( Weapon *weapon, weaponhand_t hand );
	void     DeactivateWeapon( Weapon *weapon );
	void     DeactivateWeapon( weaponhand_t hand );
	void     CheckAnimations( Event *ev );

public:
	WeaponPtr      firing_weapon;
	Vector         gunoffset;
	Vector         eyeposition;
	int            viewheight;

	int      means_of_death;
	char     fire_model[40];
	qboolean in_melee_attack;
	qboolean in_block;
	qboolean in_stun;

	qboolean  on_fire;
	float     on_fire_stop_time;
	float     next_catch_on_fire_time;
	int       on_fire_tagnums[3];
	EntityPtr fire_owner;

	qboolean attack_blocked;
	float    attack_blocked_time;

	float max_mouth_angle;

	int max_gibs;

	Sentient *next_target;
	float     target_value;
	float     next_bleed_time;
	Sentient *syncTarget;
	bool      mock_turtle_shell;
	Entity   *shell_ent;
	float     reticle_size;

	void         AddItem( Item *object );
	Item        *giveItem( str itemname, int amount = 1 );
	Vector       EyePosition( void );
	qboolean     Immune( int meansofdeath );
	void         SetMaxMouthAngle( Event *ev );
	void         SetMaxGibs( Event *ev );
	void         SetAttackBlocked( qboolean blocked );
	void         SyncAnim( Event *ev );
	Item        *altarGiveItem( str itemname, int amount );
	void         SpawnEffect( str modelname, Vector pos );
	int          GetPowerupType( void );
	qboolean     PowerupActive( void );
	int          NumInventoryItems( void );
	Item        *FindItem( const char *itemname );
	Weapon      *NextWeapon( Weapon *weapon );
	Weapon      *PreviousWeapon( Weapon *weapon );
	virtual void Archive( Archiver &arc );
	void         ArchivePersistantData( Archiver &arc );
	void         setSyncTarget( Sentient *target );
	void         MeleeAttackStart( Event *ev );
	void         MeleeAttackEnd( Event *ev );
	void         BlockStart( Event *ev );
	void         BlockEnd( Event *ev );
	void         StunStart( Event *ev );
	void         StunEnd( Event *ev );

protected:
	virtual void     EventTake( Event *ev );
	virtual void     EventGiveAmmo( Event *ev );
	virtual void     EventGiveItem( Event *ev );
	virtual void     EventGiveHealth( Event *ev );
	virtual void     EventGiveTargetname( Event *ev );
	virtual void     ArmorDamage( Event *ev );
	virtual qboolean CanBlock( int meansofdeath, qboolean full_block );
	virtual void     TurnOffShadow( Event *ev );
	virtual void     TurnOnShadow( Event *ev );
	virtual void     WeaponKnockedFromHands( void );
	virtual void     AddImmunity( Event *ev );
	virtual void     RemoveImmunity( Event *ev );

public:
	virtual Vector   GunPosition( void );
	virtual void     useWeapon( const char *weaponname, weaponhand_t hand );
	virtual void     DropInventoryItems( void );
	virtual qboolean DoGib( int meansofdeath, Entity *inflictor );
	virtual void     ReceivedItem( Item *item );
	virtual void     RemovedItem( Item *item );
	virtual void     GetStateAnims( Container<const char *> *c );

	void FireWeapon( Event *ev );
	void StopFireWeapon( Event *ev );
	void ChargeWeapon( Event *ev );
	void ReleaseFireWeapon( Event *ev );
	void JumpXY( Event *ev );
	void OnFire( Event *ev );
	void StopOnFire( Event *ev );
	void TryLightOnFire( int meansofdeath, Entity *attacker );
	void Loaded( void );
	void SpawnBloodyGibs( Event *ev );
	void WeaponScaleEvent( Event *ev );
	void SetManaType( Event *ev );
	void WeaponAnimation( Event *ev );
	void SetBlinkInfo( Event *ev );
	void DoBlink( Event *ev );
	void SetPowerup( Event *ev );
	void FloorDecal( Event *ev );
	void WeaponHideEvent( Event *ev );
	void Freeze( Event *ev );
	void IceBreathe( Event *ev );
	void ReticleSize( Event *ev );
	void KnockbackMultiplier( Event *ev );

	qboolean   HasItem( const char *itemname );
	inline int GetFiringFrame( void ) { return firing_frame; };
	inline int GetFiringAnim( void ) { return firing_anim; };
};

typedef SafePtr<Sentient> SentientPtr;

extern Container<Sentient *> SentientList;

#endif /* sentient.h */
