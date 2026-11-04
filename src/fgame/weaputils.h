//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
//

#ifndef __WEAPUTILS_H__
#define __WEAPUTILS_H__

#include "animate.h"

class FuncBeam;

#define P_BOUNCE_TOUCH  0x00000001
#define P_CHARGE_LIFE   0x00000002
#define P_CHARGE_SPEED  0x00000004
#define P_BOUNCE_ALWAYS 0x00000010
#define P_SEEKER        0x00000020

extern Event EV_Projectile_Explode;
extern Event EV_Projectile_UpdateBeam;

class Projectile : public Animate {
public:
	float   fov;
	int     owner;
	float   speed;
	float   minspeed;
	float   damage;
	int     dot_frames;
	int     dot_frequency;
	float   knockback;
	str     fragment_model;
	float   fragment_time;
	int     fragment_pieces;
	Entity *target;
	int     max_turnspeed;
	float   life;
	float   minlife;
	float   dlight_radius;
	float   charge_fraction;

	Vector         dlight_color;
	Vector         addvelocity;
	meansOfDeath_t meansofdeath;
	FuncBeam      *m_beam;
	int            projFlags;
	str            bouncesound;
	str            impactmarkshader;
	str            impactmarkorientation;
	float          impactmarkradius;
	str            explosionmodel;
	EntityPtr      lock_target;
	bool           addownervelocity;
	bool           drunk;
	bool           can_hit_owner;
	bool           remove_when_stopped;

	Projectile();
	virtual void Archive( Archiver &arc );
	virtual bool allowDeadTime( void );
	virtual void Touch( Event *ev );
	virtual void Explode( Event *ev );
	virtual void Fragment( Event *ev );
	virtual void Seek( Event *ev );
	virtual void DoDecal( void );

	float AdjustAngle( float maxadjust, float currangle, float targetangle );
	float ResolveMinimumDistance( Entity *potential_target, float currmin );
	void  ProperRemove( void );
	void  SetBounceSound( Event *ev );
	void  SetImpactMarkShader( Event *ev );
	void  SetImpactMarkOrientation( Event *ev );
	void  SetExplosionModel( Event *ev );
	void  SetSpeed( Event *ev );
	void  SetDamage( Event *ev );
	void  SetKnockback( Event *ev );
	void  SetLife( Event *ev );
	void  SetMinLife( Event *ev );
	void  SetMinSpeed( Event *ev );
	void  SetImpactMarkRadius( Event *ev );
	void  SetBounceAlways( Event *ev );
	void  SetChargeLife( Event *ev );
	void  SetChargeSpeed( Event *ev );
	void  SetCanHitOwner( Event *ev );
	void  RemoveWhenStopped( Event *ev );
	void  ClearOwner( Event *ev );
	void  SetDLight( Event *ev );
	void  SetAvelocity( Event *ev );
	void  SetMeansOfDeath( Event *ev );
	void  SetBounceTouch( Event *ev );
	void  BeamCommand( Event *ev );
	void  UpdateBeam( Event *ev );
	void  SetAddVelocity( Event *ev );
	void  AddOwnerVelocity( Event *ev );
	void  HeatSeek( Event *ev );
	void  Drunk( Event *ev );
	void  Prethink( Event *ev );
	void  Stopped( Event *ev );
	void  SetFragment( Event *ev );
	void  SetSeeker( Event *ev );
	void  SetDamageOverTime( Event *ev );

	CLASS_PROTOTYPE( Projectile );
};

inline void Projectile::Archive( Archiver &arc ) {
	Animate::Archive( arc );

	arc.ArchiveFloat( &fov );
	arc.ArchiveInteger( &owner );
	arc.ArchiveFloat( &speed );
	arc.ArchiveFloat( &minspeed );
	arc.ArchiveFloat( &damage );
	arc.ArchiveInteger( &dot_frames );
	arc.ArchiveInteger( &dot_frequency );
	arc.ArchiveFloat( &knockback );
	arc.ArchiveString( &fragment_model );
	arc.ArchiveFloat( &fragment_time );
	arc.ArchiveInteger( &fragment_pieces );
	arc.ArchiveObjectPointer( (Class **)&target );
	arc.ArchiveInteger( &max_turnspeed );
	arc.ArchiveFloat( &life );
	arc.ArchiveFloat( &minlife );
	arc.ArchiveFloat( &dlight_radius );
	arc.ArchiveFloat( &charge_fraction );
	arc.ArchiveVector( &dlight_color );
	arc.ArchiveVector( &addvelocity );
	ArchiveEnum( meansofdeath, meansOfDeath_t );
	arc.ArchiveObjectPointer( (Class **)&m_beam );
	arc.ArchiveInteger( &projFlags );
	arc.ArchiveString( &bouncesound );
	arc.ArchiveString( &impactmarkshader );
	arc.ArchiveString( &impactmarkorientation );
	arc.ArchiveFloat( &impactmarkradius );
	arc.ArchiveString( &explosionmodel );
	arc.ArchiveSafePointer( &lock_target );
	arc.ArchiveBool( &addownervelocity );
	arc.ArchiveBool( &drunk );
	arc.ArchiveBool( &can_hit_owner );
	arc.ArchiveBool( &remove_when_stopped );
}

class Explosion : public Projectile {
public:
	float flash_r,
		flash_g,
		flash_b,
		flash_a,
		flash_radius,
		flash_time;
	int   flash_type;
	float radius_damage;

	CLASS_PROTOTYPE( Explosion );

	float    radius;
	qboolean constant_damage;
	qboolean damage_every_frame;

	Explosion();
	void SetRadius( Event *ev );
	void SetRadiusDamage( Event *ev );
	void SetConstantDamage( Event *ev );
	void SetDamageEveryFrame( Event *ev );
	void SetFlash( Event *ev );

	void         DamageAgain( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void Explosion::Archive( Archiver &arc ) {
	Projectile::Archive( arc );
	arc.ArchiveFloat( &flash_r );
	arc.ArchiveFloat( &flash_g );
	arc.ArchiveFloat( &flash_b );
	arc.ArchiveFloat( &flash_a );
	arc.ArchiveFloat( &flash_radius );
	arc.ArchiveFloat( &flash_time );
	arc.ArchiveInteger( &flash_type );
	arc.ArchiveFloat( &radius_damage );
	arc.ArchiveFloat( &radius );
	arc.ArchiveBoolean( &constant_damage );
	arc.ArchiveBoolean( &damage_every_frame );
}

class DamageOverTime : public Entity {
public:
	Entity        *attacker;
	Entity        *victim;
	float          damage;
	int            dflags;
	meansOfDeath_t meansofdeath;
	int            frames;
	int            frequency;
	int            framecount;

	CLASS_PROTOTYPE( DamageOverTime );

	DamageOverTime();
	virtual void Think( void );
	virtual void Archive( Archiver &arc );
};

inline void DamageOverTime::Archive( Archiver &arc ) {
	Entity::Archive( arc );
	arc.ArchiveObjectPointer( (Class **)&attacker );
	arc.ArchiveObjectPointer( (Class **)&victim );
	arc.ArchiveFloat( &damage );
	arc.ArchiveInteger( &dflags );
	ArchiveEnum( meansofdeath, meansOfDeath_t );
	arc.ArchiveInteger( &frames );
	arc.ArchiveInteger( &frequency );
	arc.ArchiveInteger( &framecount );
}

qboolean MeleeAttack(
	Vector               pos,
	Vector               end,
	float                damage,
	Entity              *attacker,
	meansOfDeath_t       means_of_death,
	float                attack_width,
	float                attack_min_height,
	float                attack_max_height,
	float                knockback = 0,
	qboolean             hit_dead = qtrue,
	Container<Entity *> *victimlist = NULL );

Projectile *ProjectileAttack(
	Vector  start,
	Vector  dir,
	Entity *owner,
	str     projectileModel,
	float   speedfraction,
	float   real_speed = 0 );

void ExplosionAttack(
	Vector  pos,
	Entity *owner,
	str     projectileModel,
	Vector  dir = Vector( 0, 0, 0 ),
	Entity *ignore = NULL,
	float   scale = 1.0f );

void StunAttack(
	Vector  pos,
	Entity *attacker,
	Entity *inflictor,
	float   radius,
	float   time,
	Entity *ignore );

void BeamAttack(
	Vector      start,
	Vector      dir,
	float       range,
	float       life,
	float       damage,
	int         meansofdeath,
	Entity     *owner,
	const char *beamshader );

void QualifiedBeamAttack(
	Vector      start,
	Vector      dir,
	float       range,
	float       life,
	float       damage,
	int         meansofdeath,
	Entity     *owner,
	const char *beamshader,
	int         numsegments,
	float       beamlife,
	float       scale,
	const char *interceptmodel );

float BulletAttack(
	Vector  start,
	Vector  dir,
	Vector  right,
	Vector  up,
	float   range,
	float   damage,
	float   knockback,
	int     dflags,
	int     meansofdeath,
	Vector  spread,
	int     count,
	Entity *owner );

void RadiusDamage(
	Entity  *inflictor,
	Entity  *attacker,
	float    damage,
	Entity  *ignore,
	int      mod,
	float    radius = 0,
	float    knockback = 0,
	qboolean constant_damage = qfalse );

#endif // __WEAPUTILS_H__
