//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Header file for Weapon class.  The weapon class is the base class for
// all weapons in Sin.  Any entity created from a class derived from the weapon
// class will be usable by any Sentient (players and monsters) as a weapon.
//

#ifndef __WEAPON_H__
#define __WEAPON_H__

#include "item.h"

extern Event EV_Weapon_GiveStartingAmmo;

typedef enum {
	FT_NONE,
	FT_BULLET,
	FT_PROJECTILE,
	FT_MELEE,
	FT_SPECIAL_PROJECTILE
} firetype_t;

typedef enum {
	WEAPON_READY,
	WEAPON_FIRING,
	WEAPON_LOWERING,
	WEAPON_RAISING,
	WEAPON_HOLSTERED,
	WEAPON_RELOADING,
	WEAPON_CHANGING
} weaponstate_t;

#define INITIALIZE_WEAPONMODE_VAR(var,value) \
   { \
   int _ii; \
   for( _ii=0; _ii<MAX_FIREMODES; _ii++ ) \
      { \
      var[_ii] = value; \
      } \
   }

class Player;

class Weapon : public Item {
private:
	qboolean  attached;            // Is this weapon attached to something?
	float     nextweaponsoundtime; // The next time this weapon should sound off
	float     cycle_time[MAX_FIREMODES];
	bool      cycle;
	byte      reticletype;
	str       current_attachToTag;      // The current name of the tag to attach itself to on the owner
	str       left_attachToTag;         // Tag to use when weapon is wielded in the left hand
	str       right_attachToTag;        // ...right hand
	str       dual_attachToTag;         // ...dual handed
	str       leftholster_attachToTag;  // Tag to use when weapon is put away from left hand
	str       rightholster_attachToTag; // ...right hand
	str       dualholster_attachToTag;  // ...dual handed
	float     lastScale;                // Used for attaching to holster
	Vector    lastAngles;               // Used for attaching to holster
	qboolean  lastValid;                // Used for attaching to holster
	qboolean  auto_putaway;             // Weapon will put itself away when out of ammo
	qboolean  use_no_ammo;              // Weapon will be able to be used when it has no ammo
	qboolean  crosshair;                // Whether or not to display a crosshair with this weapon
	float     torsoaim;                 // Whether or not to torso aim with this weapon
	qboolean  special_move; // Allows special movement or not
	EntityPtr aim_target;   // Current target of the weapon
	str       default_attachToTag;
	float     thrown_time[MAX_FIREMODES];

protected:
	float             maxrange;                // maximum effective firing distance (for AI)
	float             minrange;                // minimum safe firing distance (for AI)
	str               viewmodel;               // View model of the weapon (not used in FAKK)
	str               worldmodel;              // the worldmodel of the weapon
	weaponstate_t     weaponstate;             // current state of the weapon
	int               rank;                    // rank of the weapon (relative to other weapons)
	int               order;                   // The order of this weapon in the inventory
	SafePtr<Sentient> last_owner;              // The last owner of the weapon
	float             last_owner_trigger_time; // The time when the last owner may re-pickup this weapon
	qboolean          notdroppable;            // makes the weapon not able to be dropped
	int               aimanim;                 // The aim animation to use for this weapon (so it shoots straight)
	int               aimframe;                // The aim frame to use for this weapon (so it shoots straight)
	Vector            leftHolsterAngles;       // Angles to set the weapon to when it's holstered
	Vector            rightHolsterAngles;      // Angles to set the weapon to when it's holstered
	Vector            dualHolsterAngles;       // Angles to set the weapon to when it's holstered
	float             holsterScale;            // Scale the weapon should be set to when it's holstered
	qboolean          quiet;                   // Makes the weapon not alert actors
	float             next_noise_time;         // next time weapon will alert actors
	float             next_noammo_time;        // next time we can play out of ammo sound

	// Each of these arrays is used to describe the properties of the weapon
	// in its primary(index 0) and alternate(index 1) mode

	str            ammo_type[MAX_FIREMODES];              // The type of ammo used
	int            startammo[MAX_FIREMODES];              // The starting amount of ammo when the weapon is picked up
	str            projectileModel[MAX_FIREMODES];        // The model of the projectile fired
	float          bulletdamage[MAX_FIREMODES];           // The amount of damate a single bullet causes
	float          bulletcount[MAX_FIREMODES];            // The number of bullets the weapon fires
	float          bulletrange[MAX_FIREMODES];            // The range of the bullet
	float          bulletknockback[MAX_FIREMODES];        // The amount of knockback a bullet causes
	float          projectilespeed[MAX_FIREMODES];        // The speed of the projectile fired
	Vector         bulletspread[MAX_FIREMODES];           // The amount of spread bullets can have
	firetype_t     firetype[MAX_FIREMODES];               // The type of fire (projectile or bullet)
	int            ammo_clip_size[MAX_FIREMODES];         // The amount of rounds the clip can hold
	int            ammo_in_clip[MAX_FIREMODES];           // The current amount of ammo in the clip
	float          max_charge_time[MAX_FIREMODES];        // The max amount of time the weapon may be charged.
	meansOfDeath_t meansofdeath[MAX_FIREMODES];           // The means of death for this mode
	qboolean       loopfire[MAX_FIREMODES];               // The weapon loopfires and will not idle when shooting
	int            action_level_increment[MAX_FIREMODES]; // Increments the action level everytime the weapon is fired
	str            worldhitspawn[MAX_FIREMODES];          // The models to spawn when the weapon strikes the world

	qboolean     autoaim;                     // Whether or not the weapon will autoaim
	float        charge_fraction;             // Fraction of a charge up time
	qboolean     putaway;                     // This is set to true by the state system to signal a weapon to be putaway
	firemode_t   firemodeindex;               // This is used as an internal index to indicate which mode to apply commands to
	weaponhand_t hand;                        // which hand the weapon may be wielded in
	float        ammorequired[MAX_FIREMODES]; // The amount of ammo required to fire this weapon

	void         SetMaxRangeEvent( Event *ev );
	void         SetMinRangeEvent( Event *ev );
	friend class Player;
	friend class EyestaffBeam;
	void         DetachGun( void );
	void         AttachGun( weaponhand_t hand, qboolean holstering = qfalse );
	void         PickupWeapon( Event *ev );
	void         DoneRaising( Event *ev );
	void         DoneFiring( Event *ev );
	void         Idle( Event *ev );
	qboolean     CheckReload( firemode_t mode );
	void         DoneReloading( Event *ev );
	void         SetAimAnim( Event *ev );
	virtual void Shoot( Event *ev );
	void         Alternate( Event *ev );
	void         SetFireType( Event *ev );
	void         SetProjectile( Event *ev );
	void         SetBulletDamage( Event *ev );
	void         SetBulletRange( Event *ev );
	void         SetBulletKnockback( Event *ev );
	void         SetBulletCount( Event *ev );
	void         SetBulletSpread( Event *ev );
	void         SetAutoPutaway( Event *ev );
	void         SetRange( Event *ev );
	void         SetSpecialMove( Event *ev );
	void         SetUseNoAmmo( Event *ev );
	void         LeftAttachToTag( Event *ev );
	void         RightAttachToTag( Event *ev );
	void         DualAttachToTag( Event *ev );
	void         LeftHolsterAttachToTag( Event *ev );
	void         RightHolsterAttachToTag( Event *ev );
	void         DualHolsterAttachToTag( Event *ev );
	void         SetLeftHolsterAngles( Event *ev );
	void         SetRightHolsterAngles( Event *ev );
	void         SetDualHolsterAngles( Event *ev );
	void         SetHolsterScale( Event *ev );
	void         SetWorldHitSpawn( Event *ev );

public:
	CLASS_PROTOTYPE( Weapon );

	Weapon();
	Weapon( const char *file );
	~Weapon();

	int                 GetRank( void );
	int                 GetOrder( void );
	void                SetRank( Event *ev );
	float               GetMaxRange( void );
	float               GetMinRange( void );
	inline qboolean     GetPutaway( void ) { return putaway; };
	inline void         SetPutAway( qboolean p ) { putaway = p; };
	void                SetMaxRange( float val );
	void                SetMinRange( float val );
	void                SetHand( Event *ev );
	inline weaponhand_t GetHand( void ) { return hand; };
	void                ForceIdle( void );
	void                SetAmmoRequired( Event *ev );
	void                SetStartAmmo( Event *ev );
	int                 GetStartAmmo( firemode_t mode );
	str                 GetAmmoType( firemode_t mode );
	firetype_t          GetFireType( firemode_t mode );
	void                SetAmmoType( Event *ev );
	void                SetAmmoAmount( int amount, firemode_t mode );
	void                UseAmmo( float amount, firemode_t mode );
	void                SetAmmoClipSize( Event *ev );
	void                SetAmmoInClip( Event *ev );
	void                SetOwner( Sentient *ent );
	void                SetMaxChargeTime( Event *ev );
	int                 AmmoAvailable( firemode_t mode );
	qboolean            UnlimitedAmmo( firemode_t mode );
	qboolean            HasAmmo( firemode_t mode );
	qboolean            HasAmmoInClip( firemode_t mode );
	int                 GetClipSize( firemode_t mode );
	qboolean            ReadyToFire( firemode_t mode, qboolean playsound = qtrue );
	qboolean            MuzzleClear( void );
	void                PutAway( void );
	qboolean            Drop( void );
	void                Fire( firemode_t mode );
	void                Charge( firemode_t mode );
	void                ReleaseFire( firemode_t mode, float chargetime );
	void                ClientFireDone( void );
	qboolean            Removable( void );
	qboolean            Pickupable( Entity *other );
	void                DetachFromOwner( void );
	void                AttachToOwner( weaponhand_t hand );
	void                WeaponSound( Event *ev );
	void                GetMuzzlePosition( Vector *position, Vector *forward = NULL, Vector *right = NULL, Vector *up = NULL );
	qboolean            AutoChange( void );
	int                 ClipAmmo( firemode_t mode );
	void                ProcessWeaponCommandsEvent( Event *ev );
	qboolean            IsDroppable( void );
	int                 ActionLevelIncrement( firemode_t mode );
	void                SetActionLevelIncrement( Event *ev );
	void                ForceState( weaponstate_t state );
	void                NotDroppableEvent( Event *ev );
	void                GiveStartingAmmoToOwner( Event *ev );
	void                AutoAim( Event *ev );
	void                Crosshair( Event *ev );
	void                TorsoAim( Event *ev );
	void                SetQuiet( Event *ev );
	void                SetLoopFire( Event *ev );
	inline virtual void SpecialFireProjectile( Vector pos, Vector forward, Vector right, Vector up, Entity *owner, str projectileModel, float charge_fraction ) {};
	void                AttachToHolster( weaponhand_t hand );
	inline str          GetCurrentAttachToTag( void ) { return current_attachToTag; };
	inline void         SetCurrentAttachToTag( str s ) { current_attachToTag = s; };
	inline str          GetLeftHolsterTag( void ) { return leftholster_attachToTag; };
	inline str          GetRightHolsterTag( void ) { return rightholster_attachToTag; };
	inline str          GetDualHolsterTag( void ) { return dualholster_attachToTag; };
	inline qboolean     GetUseNoAmmo( void ) { return use_no_ammo; };
	void                SetMeansOfDeath( Event *ev );
	meansOfDeath_t      GetMeansOfDeath( firemode_t mode );
	inline qboolean     GetSpecialMove( void ) { return special_move; };
	void                SetAimTarget( Entity * );
	void                WorldHitSpawn( firemode_t mode, Vector org, Vector angles, float life );
	void                MakeNoise( Event *ev );
	float               GetTorsoAim( void );
	byte                GetReticle( void );
	const char         *GetName( void );
	void                throwWeapon( void );
	void                SetThrownWeapon( Event *ev );
	void                SetCycleTime( Event *ev );
	void                CycleWeapon( Event *ev );
	void                SetReticleType( Event *ev );
	void                DeadTimeWatch( Event *ev );
	void                WeaponShowModel( Event *ev );
	virtual bool        allowDeadTime( void );
	void                Archive( Archiver &arc );
};
inline void Weapon::Archive( Archiver &arc ) {
	int i;

	Item::Archive( arc );

	arc.ArchiveBoolean( &attached );
	arc.ArchiveFloat( &nextweaponsoundtime );
	for ( i = 0; i < MAX_FIREMODES; i++ ) {
		arc.ArchiveFloat( &cycle_time[i] );
		arc.ArchiveFloat( &thrown_time[i] );
	}
	arc.ArchiveBool( &cycle );
	arc.ArchiveByte( &reticletype );
	arc.ArchiveString( &current_attachToTag );

	arc.ArchiveString( &left_attachToTag );
	arc.ArchiveString( &right_attachToTag );
	arc.ArchiveString( &dual_attachToTag );
	arc.ArchiveString( &leftholster_attachToTag );
	arc.ArchiveString( &rightholster_attachToTag );
	arc.ArchiveString( &dualholster_attachToTag );

	arc.ArchiveFloat( &lastScale );
	arc.ArchiveVector( &lastAngles );
	arc.ArchiveBoolean( &lastValid );
	arc.ArchiveBoolean( &auto_putaway );
	arc.ArchiveBoolean( &use_no_ammo );
	arc.ArchiveBoolean( &crosshair );
	arc.ArchiveFloat( &torsoaim );
	arc.ArchiveBoolean( &special_move );
	arc.ArchiveSafePointer( &aim_target );
	arc.ArchiveString( &default_attachToTag );

	arc.ArchiveFloat( &maxrange );
	arc.ArchiveFloat( &minrange );
	arc.ArchiveString( &viewmodel );
	arc.ArchiveString( &worldmodel );
	ArchiveEnum( weaponstate, weaponstate_t );
	arc.ArchiveInteger( &rank );
	arc.ArchiveInteger( &order );

	arc.ArchiveSafePointer( &last_owner );
	arc.ArchiveFloat( &last_owner_trigger_time );
	arc.ArchiveBoolean( &notdroppable );
	arc.ArchiveInteger( &aimanim );
	arc.ArchiveInteger( &aimframe );
	arc.ArchiveVector( &leftHolsterAngles );
	arc.ArchiveVector( &rightHolsterAngles );
	arc.ArchiveVector( &dualHolsterAngles );
	arc.ArchiveFloat( &holsterScale );
	arc.ArchiveBoolean( &quiet );
	arc.ArchiveFloat( &next_noise_time );
	arc.ArchiveFloat( &next_noammo_time );

	arc.ArchiveString( &ammo_type[0] );
	arc.ArchiveString( &ammo_type[1] );
	arc.ArchiveFloat( &ammorequired[0] );
	arc.ArchiveFloat( &ammorequired[1] );
	arc.ArchiveInteger( &startammo[0] );
	arc.ArchiveInteger( &startammo[1] );
	arc.ArchiveString( &projectileModel[0] );
	arc.ArchiveString( &projectileModel[1] );
	arc.ArchiveFloat( &bulletdamage[0] );
	arc.ArchiveFloat( &bulletdamage[1] );
	arc.ArchiveFloat( &bulletcount[0] );
	arc.ArchiveFloat( &bulletcount[1] );
	arc.ArchiveFloat( &bulletrange[0] );
	arc.ArchiveFloat( &bulletrange[1] );
	arc.ArchiveFloat( &bulletknockback[0] );
	arc.ArchiveFloat( &bulletknockback[1] );
	arc.ArchiveFloat( &projectilespeed[0] );
	arc.ArchiveFloat( &projectilespeed[1] );
	arc.ArchiveVector( &bulletspread[0] );
	arc.ArchiveVector( &bulletspread[1] );
//   arc.ArchiveString( &worldhitspawn[0] );
//   arc.ArchiveString( &worldhitspawn[1] );

	ArchiveEnum( firetype[0], firetype_t );
	ArchiveEnum( firetype[1], firetype_t );

	arc.ArchiveInteger( &ammo_clip_size[0] );
	arc.ArchiveInteger( &ammo_clip_size[1] );
	arc.ArchiveInteger( &ammo_in_clip[0] );
	arc.ArchiveInteger( &ammo_in_clip[1] );
	arc.ArchiveFloat( &max_charge_time[0] );
	arc.ArchiveFloat( &max_charge_time[1] );

	ArchiveEnum( meansofdeath[0], meansOfDeath_t );
	ArchiveEnum( meansofdeath[1], meansOfDeath_t );

	arc.ArchiveBoolean( &loopfire[0] );
	arc.ArchiveBoolean( &loopfire[1] );

	arc.ArchiveInteger( &action_level_increment[0] );
	arc.ArchiveInteger( &action_level_increment[1] );

	arc.ArchiveBoolean( &autoaim );
	arc.ArchiveFloat( &charge_fraction );
	arc.ArchiveBoolean( &putaway );
	arc.ArchiveBoolean( &special_move );

	ArchiveEnum( firemodeindex, firemode_t );

	ArchiveEnum( hand, weaponhand_t );
}

#endif /* weapon.h */
