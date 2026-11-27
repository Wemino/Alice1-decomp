//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class for all enities that are controlled by Sin.  If you have any
// object that should be called on a periodic basis and it is not an entity,
// then you have to have an dummy entity that calls it.
//
// An entity in Sin is any object that is not part of the world.  Any non-world
// object that is visible in Sin is an entity, although it is not required that
// all entities be visible to the player.  Some objects are basically just virtual
// constructs that act as an instigator of certain actions, for example, some
// triggers are invisible and cannot be touched, but when activated by other
// objects can cause things to happen.
//
// All entities are capable of receiving messages from Sin or from other entities.
// Messages received by an entity may be ignored, passed on to their superclass,
// or acted upon by the entity itself.  The programmer must decide on the proper
// action for the entity to take to any message.  There will be many messages
// that are completely irrelevant to an entity and should be ignored.  Some messages
// may require certain states to exist and if they are received by an entity when
// it these states don't exist may indicate a logic error on the part of the
// programmer or map designer and should be reported as warnings (if the problem is
// not severe enough for the game to be halted) or as errors (if the problem should
// not be ignored at any cost).
//

#ifndef __ENTITY_H__
#define __ENTITY_H__

#include "q_shared.h"
#include "g_public.h"
#include "class.h"
#include "str.h"
#include "vector.h"
#include "listener.h"
#include "archive.h"
#include "g_utils.h"

// modification flags
#define FLAG_IGNORE  0
#define FLAG_CLEAR   1
#define FLAG_ADD     2

typedef enum {
	DAMAGE_NO,
	DAMAGE_YES, // will take damage if hit
	DAMAGE_AIM  // auto targeting recognizes this
} damage_t;

typedef enum {
	legs,
	torso,
	all
} bodypart_t;

//deadflag
#define DEAD_NO						0
#define DEAD_DYING					1
#define DEAD_DEAD						2
#define DEAD_RESPAWNABLE			3

// flags
#define	FL_FLY					(1<<0)
#define	FL_SWIM					(1<<1)      // implied immunity to drowining
#define	FL_INWATER				(1<<2)
#define	FL_GODMODE				(1<<3)
#define	FL_NOTARGET				(1<<4)
#define	FL_PARTIALGROUND		(1<<5)      // not all corners are valid
#define	FL_TEAMSLAVE			(1<<6)      // not the first on the team
#define	FL_NO_KNOCKBACK		(1<<7)
#define	FL_THINK				   (1<<8)
#define  FL_BLOOD             (1<<9)      // when hit, it should bleed.
#define  FL_DIE_GIBS          (1<<10)     // when it dies, it should gib
#define  FL_DIE_EXPLODE       (1<<11)     // when it dies, it will explode
#define  FL_ROTATEDBOUNDS     (1<<12)     // model uses rotated mins and maxs
#define  FL_DONTSAVE          (1<<13)     // don't add to the savegame
#define  FL_IMMOBILE				(1<<14)     // entity has been immobolized somehow
#define  FL_PARTIAL_IMMOBILE	(1<<15)     // entity has been immobolized somehow
#define  FL_POSTTHINK			(1<<17)     // call a think function after the physics have been run
#define  FL_TOUCH_TRIGGERS		(1<<18)     // should this entity touch triggers
#define  FL_AUTOAIM           (1<<19)     // Autoaim on this entity

#define  BIND_LOCAL_ANGLES    (1<<0)

#define  MOTION_THERMAL       (1<<0)
#define  MOTION_SLIDING       (1<<1)
#define  MOTION_SLICK         (1<<2)

// damage flags
#define DAMAGE_RADIUS			0x00000001	// damage was indirect
#define DAMAGE_NO_ARMOR			0x00000002	// armour does not protect from this damage
#define DAMAGE_NO_KNOCKBACK	0x00000008	// do not affect velocity, just view angles
#define DAMAGE_BULLET			0x00000010  // damage is from a bullet (used for ricochets)
#define DAMAGE_NO_PROTECTION	0x00000020  // armor, shields, invulnerability, and godmode have no effect
#define DAMAGE_NO_SKILL       0x00000040  // damage is not affected by skill level

extern Event EV_ClientMove;
extern Event EV_ClientEndFrame;

// Generic entity events
extern Event EV_Activate;
extern Event EV_Use;
extern Event EV_FadeOut;
extern Event EV_FadeIn;
extern Event EV_Fade;
extern Event EV_Killed;
extern Event EV_GotKill;
extern Event EV_Pain;
extern Event EV_Damage;
extern Event EV_Stun;
extern Event EV_Gib;
extern Event EV_Kill;
extern Event EV_DeathSinkStart;
extern Event EV_IgnoreDeadTime;
extern Event EV_Electrocute;
extern Event EV_Resize;
extern Event EV_CamFade;

// Physics events
extern Event EV_MoveDone;
extern Event EV_Touch;
extern Event EV_Blocked;
extern Event EV_Attach;
extern Event EV_AttachModel;
extern Event EV_RemoveAttachedModel;
extern Event EV_Detach;
extern Event EV_Gravity;

// script stuff
extern Event EV_Model;
extern Event EV_Hide;
extern Event EV_Show;
extern Event EV_BecomeSolid;
extern Event EV_BecomeNonSolid;
extern Event EV_Sound;
extern Event EV_Bind;
extern Event EV_Unbind;
extern Event EV_SetHealth;
extern Event EV_SetAlpha;
extern Event EV_SetOrigin;
extern Event EV_SetAngles;
extern Event EV_SetAngle;
extern Event EV_Anim;
extern Event EV_SurfaceModelEvent;
extern Event EV_ProcessInitCommands;
extern Event EV_Stop;
extern Event EV_StopLoopSound;
extern Event EV_SetControllerAngles;

// AI sound events
extern Event EV_BroadcastSound;
extern Event EV_HeardSound;
extern Event EV_DamageType;

//
// Spawn args
//
// "spawnflags"
// "alpha" default 1.0
// "model"
// "origin"
// "targetname"
// "target"
//
#define MAX_MODEL_CHILDREN 8

class Entity;

typedef SafePtr<Entity> EntityPtr;

class Entity : public Listener {
public:
	Entity();
	virtual ~Entity();
	CLASS_PROTOTYPE( Entity );

	void SetEntNum( int num );

	// spawning variables
	int        entnum;
	gentity_t *edict;
	gclient_t *client;
	int        spawnflags;

	// standard variables
	str   model;
	bool  stealthy;
	float scale_increment;
	float endscale;

	// physics variables
	float      move_time;   // how much time total_delta will take
	Vector     total_delta; // total unprocessed movement
	Vector     mins;
	Vector     maxs;
	Vector     absmin;
	Vector     absmax;
	Vector     centroid;
	Vector     velocity;
	Vector     avelocity;
	Vector     origin;
	Vector     angles;
	Vector     size;
	int        movetype;
	int        mass;
	float      gravity; // per entity gravity multiplier (1.0 is normal)
	float      orientation[3][3];
	gentity_t *groundentity;
	gentity_t *lastgroundentity;
	cplane_t   groundplane;
	int        groundcontents;
	int        motion_flags;

	// Model Binding variables
	int numchildren;
	int children[MAX_MODEL_CHILDREN];

	// Surface variables
	int numsurfaces;

	// Light variables
	float lightRadius;

	// Team variables
	str     moveteam;
	Entity *teamchain;
	Entity *teammaster;

	// Binding variables
	Entity  *bindmaster;
	qboolean bind_use_my_angles;
	Vector   localorigin;
	Vector   localangles;
	int      bind_flags;

	// targeting variables
	str target;
	str targetname;
	str killtarget;

	// Character state
	float health;
	float min_health;
	float max_health;
	int   deadflag;
	int   flags;

	// underwater variables
	int watertype;
	int waterlevel;

	// Pain and damage variables
	damage_t  takedamage;
	EntityPtr enemy;
	float     pain_finished;
	float     damage_debounce_time;
	int       damage_type;
	qboolean  detach_at_death;
	qboolean  look_at_me;

	void        EventUnbind( Event *ev );
	void        Bind_LocalAngles( Event *ev );
	qboolean    isBoundTo( Entity *master );
	qboolean    isClient( void );
	const char *Target( void );
	const char *TargetName( void );
	const char *KillTarget( void );
	qboolean    Targeted( void );
	void        setMoveType( int type );
	void        setContents( int type );
	void        Damage( Entity *inflictor, Entity *attacker, float damage, Vector position, Vector direction, Vector normal, int knockback, int flags, int meansofdeath );
	int         getMoveType( void );

	virtual void     setModel( const char *model );
	void             setModel( str &mdl );
	void             SetModelEvent( Event *ev );
	virtual void     TriggerEvent( Event *ev );
	virtual void     showModel( void );
	virtual Vector   getParentVector( Vector vec );
	virtual void     setSize( Vector min, Vector max );
	virtual void     setOrigin( Vector org );
	virtual void     setOrigin( void );
	virtual void     addOrigin( Vector org );
	virtual int      CurrentFrame( bodypart_t part = legs );
	virtual int      CurrentAnim( bodypart_t part = legs );
	virtual void     setAngles( Vector ang );
	virtual void     setAngles( void );
	virtual void     SetDeltaAngles( void );
	virtual void     DamageEvent( Event *event );
	virtual qboolean CanDamage( Entity *target, Entity *skip_ent = NULL );
	virtual void     CheckGround( void );
	virtual qboolean HitSky( trace_t *trace );
	virtual qboolean HitSky( void );
	virtual void     Sound( str sound_name, int channel = CHAN_BODY, float volume = -1.0,
		float min_dist = -1.0, Vector *origin = NULL );
	virtual void     Postthink( void );
	virtual void     Think( void );
	virtual void     bind( Entity *master, qboolean use_my_angles = qfalse );
	virtual void     unbind( void );
	virtual void     addAngles( Vector add );
	virtual void     VelocityModified( void );
	virtual void     Archive( Archiver &arc );

	void     link( void );
	void     unlink( void );
	void     NoLerpThisFrame( void );
	void     LoopSound( str sound_name, float volume = -1.0, float min_dist = -1.0 );
	void     StopLoopSound( void );
	void     StopLoopSound( Event *ev );
	void     StopSound( int channel );
	void     setAlpha( float alpha );
	void     setScale( float scale );
	str      GetRandomAlias( str name );
	void     ProcessInitCommands( int index, qboolean cache = qfalse );
	Vector   getLocalVector( Vector vec );
	int      DistanceTo( Vector pos );
	int      DistanceTo( Entity *ent );
	qboolean WithinDistance( Vector pos, float dist );
	qboolean WithinDistance( Entity *ent, float dist );
	qboolean IsTouching( Entity *e1 );
	qboolean GetTag( const char *name, Vector *pos, Vector *forward = NULL, Vector *left = NULL, Vector *up = NULL );
	qboolean GetRawTag( const char *tagname, orientation_t *orient );
	void     GetRawTag( int tagnum, orientation_t *orient );
	void     SetTargetName( const char *target );
	void     SetTarget( const char *target );
	void     SetKillTarget( const char *killtarget );
	void     quitTeam( void );
	void     setSolidType( solid_t type );
	int      getSolidType( void );
	qboolean attach( int parent_entity_num, int tag_num, qboolean use_angles = qtrue, Vector attach_offset = "0 0 0" );
	void     BroadcastSound( float pos = SOUND_RADIUS );
	void     SurfaceCommand( const char *surf_name, const char *token );
	Vector   GetControllerAngles( int num );
	void     SetControllerAngles( int num, vec3_t angles );
	float    GetControllerScale( int num );
	void     SetControllerScale( int num, float scale );
	void     SetControllerScale( Event *ev );
	void     SetControllerTag( int num, int tag_num );
	void     detach( void );
	void     hideModel( void );
	void     EventHideModel( Event *ev );
	void     EventShowModel( Event *ev );
	void     BecomeNonSolid( Event *ev );
	void     Ghost( Event *ev );
	void     DetachEvent( Event *ev );
	void     SetTeamEvent( Event *ev );
	void     Gravity( Event *ev );
	void     TakeDamageEvent( Event *ev );
	void     TouchTriggersEvent( Event *ev );
	void     UseBoundingBoxEvent( Event *ev );
	void     NoDamageEvent( Event *ev );
	void     StationaryEvent( Event *ev );
	void     EventQuitTeam( Event *ev );

	void     ClassnameEvent( Event *ev );
	void     SpawnFlagsEvent( Event *ev );
	void     ProcessInitCommandsEvent( Event *ev );
	void     SetMassEvent( Event *ev );
	void     SetHealth( Event *ev );
	void     SetSize( Event *ev );
	void     SetMins( Event *ev );
	void     SetMaxs( Event *ev );
	void     SetScale( Event *ev );
	void     SetAlpha( Event *ev );
	void     SetOrigin( Event *ev );
	void     SetAngles( Event *ev );
	void     Flags( Event *ev );
	void     Effects( Event *ev );
	void     RenderEffects( Event *ev );
	void     SVFlags( Event *ev );
	void     SetWaterType( void );
	void     Kill( Event *ev );
	void     DropToFloorEvent( Event *ev );
	void     SetAngleEvent( Event *ev );
	void     LookAtMe( Event *ev );
	void     LightOn( Event *ev );
	void     LightOff( Event *ev );
	void     LightRed( Event *ev );
	void     LightGreen( Event *ev );
	void     LightBlue( Event *ev );
	void     LightRadius( Event *ev );
	void     LightStyle( Event *ev );
	void     SetLight( Event *ev );
	qboolean droptofloor( float maxfall );
	void     FadeNoRemove( Event *ev );
	void     FadeOut( Event *ev );
	void     FadeIn( Event *ev );
	void     Fade( Event *ev );
	void     DamageType( Event *ev );
	void     Stun( float time );
	void     Censor( Event *ev );
	void     DeathSinkStart( Event *ev );
	void     DeathSink( Event *ev );
	void     BecomeSolid( Event *ev );
	void     IfSkillEvent( Event *ev );
	void     HurtEvent( Event *ev );
	void     RegisterAlias( Event *ev );
	void     Cache( Event *ev );
	void     RegisterAliasAndCache( Event *ev );
	void     DamageSkin( trace_t *trace, float damage );
	void     BindEvent( Event *ev );
	void     JoinTeam( Event *ev );
	void     DetachAllChildren( Event *ev );
	void     joinTeam( Entity *teammember );
	void     KillAttach( Event *ev );
	void     SetTargetName( Event *ev );
	void     SetTarget( Event *ev );
	void     SetKillTarget( Event *ev );
	void     SetControllerAngles( Event *ev );
	void     StopSound( Event *ev );
	void     LoopSound( Event *ev );
	void     Sound( Event *ev );
	void     BroadcastSound( Event *ev );
	void     AttachEvent( Event *ev );
	void     AttachModelEvent( Event *ev );
	void     RemoveAttachedModelEvent( Event *ev );
	void     SurfaceModelEvent( Event *ev );
	void     GetTag( int tagnum, orientation_t *orient );
	qboolean GetTag( const char *name, orientation_t *orient );
	void     GetTag( int tagnum, Vector *pos, Vector *forward = NULL, Vector *left = NULL, Vector *up = NULL );
	void     Shader( Event *ev );
	void     Explosion( Event *ev );
	int      getContents( void );
	qboolean hidden( void );
	void     GetOrigin( Event *ev );
	void     GetAngles( Event *ev );
	void     GetHealth( Event *ev );
	void     IgnoreDeadTime( Event *ev );
	void     StealthShader( Event *ev );
	void     Electrocute( Event *ev );
	void     PlayerClip( Event *ev );
	void     ExecuteThreadEvent( Event *ev );
	void     Printf( Event *ev );
	void     QuakeAdjust( Event *ev );
	void     SetMinHealth( Event *ev );
	void     AddToSoundManager( Event *ev );
	void     Resize( Event *ev );
	void     ResizeIncrement( Event *ev );
	void     FireProjectile( Event *ev );
	void     EarthquakeEvent( Event *ev );
	void     CamFade( Event *ev );
	void     PlayerDistLightFade( Event *ev );
};

inline int Entity::getSolidType( void ) {
	return edict->solid;
}

inline int Entity::DistanceTo( Vector pos ) {
	Vector delta;

	delta = origin - pos;
	return delta.length();
}

inline int Entity::DistanceTo( Entity *ent ) {
	Vector delta;

	assert( ent );

	if ( !ent ) {
		// "Infinite" distance
		return 999999;
	}

	delta = origin - ent->origin;
	return delta.length();
}

inline qboolean Entity::WithinDistance( Vector pos, float dist ) {
	Vector delta;

	delta = origin - pos;

	// check squared distance
	return (qboolean)( ( delta * delta ) < ( dist * dist ) );
}

inline qboolean Entity::WithinDistance( Entity *ent, float dist ) {
	Vector delta;

	assert( ent );

	if ( !ent ) {
		return qfalse;
	}

	delta = origin - ent->origin;

	// check squared distance
	return (qboolean)( ( delta * delta ) < ( dist * dist ) );
}

inline const char *Entity::Target( void ) {
	return target.c_str();
}

inline qboolean Entity::Targeted( void ) {
	if ( !targetname.length() ) {
		return qfalse;
	}
	return qtrue;
}

inline const char *Entity::TargetName( void ) {
	return targetname.c_str();
}

inline const char *Entity::KillTarget( void ) {
	return killtarget.c_str();
}

inline qboolean Entity::hidden( void ) {
	if ( edict->s.renderfx & RF_DONTDRAW ) {
		return qtrue;
	}
	return qfalse;
}

inline void Entity::setModel( str &mdl ) {
	setModel( mdl.c_str() );
}

inline void Entity::SetModelEvent( Event *ev ) {
	setModel( ev->GetString( 1 ) );
}

inline void Entity::hideModel( void ) {
	edict->s.renderfx |= RF_DONTDRAW;
	edict->s.renderfx2 |= RF2_HIDDEN;
	if ( getSolidType() <= SOLID_TRIGGER ) {
		edict->svflags |= SVF_NOCLIENT;
	}
}

inline void Entity::showModel( void ) {
	edict->s.renderfx &= ~RF_DONTDRAW;
	edict->s.renderfx2 &= ~RF2_HIDDEN;
	edict->svflags &= ~SVF_NOCLIENT;
}

inline void Entity::setMoveType( int type ) {
	movetype = type;
}

inline int Entity::getMoveType( void ) {
	return movetype;
}

inline void Entity::unlink( void ) {
	gi.unlinkentity( edict );
}

inline void Entity::setContents( int type ) {
	edict->contents = type;
}

inline int Entity::getContents( void ) {
	return edict->contents;
}

inline qboolean Entity::isClient( void ) {
	if ( client ) {
		return qtrue;
	}

	return qfalse;
}

inline void Entity::SetDeltaAngles( void ) {
	int i;

	if ( client ) {
		for ( i = 0; i < 3; i++ ) {
			client->ps.delta_angles[i] = ANGLE2SHORT( client->ps.viewangles[i] );
		}
	}
}

inline str Entity::GetRandomAlias( str name ) {
	str         realname;
	const char *s;

	s = gi.Alias_FindRandom( edict->s.modelindex, name.c_str() );
	if ( s ) {
		realname = s;
	} else {
		s = gi.GlobalAlias_FindRandom( name.c_str() );
		if ( s ) {
			realname = s;
		}
	}

	return realname;
}

inline int Entity::CurrentFrame( bodypart_t part ) {
	part = part;
	return 0;
}

inline int Entity::CurrentAnim( bodypart_t part ) {
	part = part;
	return 0;
}

inline void Entity::Archive( Archiver &arc ) {
	int tempInt;
	int i;

	Listener::Archive( arc );

	G_ArchiveEdict( arc, edict );

	arc.ArchiveInteger( &spawnflags );

	arc.ArchiveString( &model );
	if ( arc.Loading() && model.length() ) {
		tempInt = getContents();
		setModel( model );
		setContents( tempInt );
	}

	arc.ArchiveBool( &allow_deadtime );
	arc.ArchiveBool( &stealthy );
	arc.ArchiveFloat( &scale_increment );
	arc.ArchiveFloat( &endscale );
	arc.ArchiveFloat( &move_time );
	arc.ArchiveVector( &total_delta );
	arc.ArchiveVector( &mins );
	arc.ArchiveVector( &maxs );
	arc.ArchiveVector( &absmin );
	arc.ArchiveVector( &absmax );
	arc.ArchiveVector( &centroid );
	arc.ArchiveVector( &velocity );
	arc.ArchiveVector( &avelocity );
	arc.ArchiveVector( &origin );
	arc.ArchiveVector( &angles );
	arc.ArchiveVector( &size );
	arc.ArchiveInteger( &movetype );
	arc.ArchiveInteger( &mass );
	arc.ArchiveFloat( &gravity );
	arc.ArchiveRaw( orientation, sizeof( orientation ) );

	if ( arc.Saving() ) {
		if ( groundentity ) {
			tempInt = groundentity - g_entities;
		} else {
			tempInt = -1;
		}
	}

	arc.ArchiveInteger( &tempInt );

	if ( arc.Loading() ) {
		if ( ( tempInt < 0 ) || ( tempInt >= globals.max_entities ) ) {
			groundentity = NULL;
		} else {
			groundentity = &g_entities[tempInt];
		}
	}

	if ( arc.Saving() ) {
		if ( lastgroundentity ) {
			tempInt = lastgroundentity - g_entities;
		} else {
			tempInt = -1;
		}
	}

	arc.ArchiveInteger( &tempInt );

	if ( arc.Loading() ) {
		if ( ( tempInt < 0 ) || ( tempInt >= globals.max_entities ) ) {
			lastgroundentity = NULL;
		} else {
			lastgroundentity = &g_entities[tempInt];
		}
	}

	arc.ArchiveRaw( &groundplane, sizeof( groundplane ) );
	arc.ArchiveInteger( &groundcontents );

	arc.ArchiveInteger( &numchildren );
	if ( arc.Loading() && ( ( numchildren < 0 ) || ( numchildren > MAX_MODEL_CHILDREN ) ) ) {
		numchildren = 0;
		arc.FileError( "Invalid child count." );
	}
	for ( i = 0; i < MAX_MODEL_CHILDREN; i++ ) {
		arc.ArchiveInteger( &children[i] );
	}

	arc.ArchiveInteger( &numsurfaces );

	arc.ArchiveFloat( &lightRadius );

	arc.ArchiveString( &moveteam );
	arc.ArchiveObjectPointer( (Class **)&teamchain );
	arc.ArchiveObjectPointer( (Class **)&teammaster );

	arc.ArchiveObjectPointer( (Class **)&bindmaster );
	arc.ArchiveBoolean( &bind_use_my_angles );
	arc.ArchiveVector( &localorigin );
	arc.ArchiveVector( &localangles );

	arc.ArchiveInteger( &bind_flags );

	arc.ArchiveString( &target );
	arc.ArchiveString( &targetname );
	arc.ArchiveString( &killtarget );

	arc.ArchiveFloat( &health );
	arc.ArchiveFloat( &max_health );
	arc.ArchiveInteger( &deadflag );
	arc.ArchiveInteger( &flags );

	arc.ArchiveInteger( &watertype );
	arc.ArchiveInteger( &waterlevel );

	ArchiveEnum( takedamage, damage_t );

	arc.ArchiveSafePointer( &enemy );
	arc.ArchiveFloat( &pain_finished );
	arc.ArchiveFloat( &damage_debounce_time );
	arc.ArchiveInteger( &damage_type );

	arc.ArchiveBoolean( &detach_at_death );

	arc.ArchiveBoolean( &look_at_me );

	arc.ArchiveFloat( &min_health );
	arc.ArchiveInteger( &motion_flags );
}

#endif
