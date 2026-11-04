//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Environment based triggers.
//

#ifndef __TRIGGER_H__
#define __TRIGGER_H__

#include "animate.h"

extern Event EV_Trigger_ActivateTargets;
extern Event EV_Trigger_SetWait;
extern Event EV_Trigger_SetDelay;
extern Event EV_Trigger_SetCount;
extern Event EV_Trigger_SetMessage;
extern Event EV_Trigger_SetNoise;
extern Event EV_Trigger_SetKey;
extern Event EV_Trigger_SetThread;
extern Event EV_Trigger_Effect;
extern Event EV_Trigger_StartThread;
extern Event EV_Trigger_SetTriggerable;
extern Event EV_Trigger_SetNotTriggerable;

#define TRIGGER_PLAYERS			4
#define TRIGGER_MONSTERS		8
#define TRIGGER_PROJECTILES	16

class Trigger : public Animate {
	friend class SoundManager;

protected:
	float     wait;
	float     delay;
	float     trigger_time;
	qboolean  triggerActivated;
	int       count;
	str       noise;
	str       message;
	str       key;
	str       thread;
	EntityPtr activator;
	int       respondto;
	qboolean  useTriggerDir;
	float     triggerCone;
	Vector    triggerDir;
	float     triggerDirYaw;
	qboolean  triggerable;
	qboolean  removable;     // if count is 0, should this be removed?
	qboolean  edgeTriggered; // if true, trigger only triggers when entering trigger, not when standing in it
	int       multiFaceted;  // if 0, it isn't. if 1 it is N/S oriented, if 2 it is E/W oriented

public:
	void EventSetKey( Event *ev );
	void EventSetThread( Event *ev );
	void EventSetCount( Event *ev );
	void EventSetWait( Event *ev );
	void EventSetDelay( Event *ev );
	void SetTriggerable( Event *ev );
	void SetNotTriggerable( Event *ev );
	void EventSetMessage( Event *ev );
	void EventSetNoise( Event *ev );
	void EventSetHealth( Event *ev );
	void TriggerStuff( Event *ev );
	void ActivateTargets( Event *ev );
	void StartThread( Event *ev );
	void SetModelEvent( Event *ev );
	void SetMultiFaceted( Event *ev );
	void SetEdgeTriggered( Event *ev );
	void SetTriggerCone( Event *ev );
	CLASS_PROTOTYPE( Trigger );

	Trigger();
	virtual ~Trigger();

	// override this to allow objects other than players, projectiles, and monsters to activate the trigger
	virtual qboolean respondTo( Entity *other );

	// override this to redirect messages to an entity other than the one who triggered it
	virtual Entity *getActivator( Entity *other );
	virtual void    SetTriggerDir( Event *ev );

	void         SetTriggerDir( float angle );
	void         SetMultiFaceted( int newFacet );
	void         SetEdgeTriggered( qboolean newEdge );
	int          GetMultiFaceted( void );
	Vector       GetTriggerDir( void );
	qboolean     UsingTriggerDir( void );
	str         &Message( void );
	str         &Noise( void );
	void         SetMessage( const char *message );
	void         SetNoise( const char *text );
	qboolean     GetEdgeTriggered( void );
	virtual void Archive( Archiver &arc );
};

inline void Trigger::Archive( Archiver &arc ) {
	Animate::Archive( arc );

	arc.ArchiveFloat( &wait );
	arc.ArchiveFloat( &delay );
	arc.ArchiveFloat( &trigger_time );
	arc.ArchiveBoolean( &triggerActivated );
	arc.ArchiveInteger( &count );
	arc.ArchiveString( &noise );
	if ( arc.Loading() ) {
		SetNoise( noise.c_str() );
	}
	arc.ArchiveString( &message );
	arc.ArchiveString( &key );
	arc.ArchiveString( &thread );
	arc.ArchiveSafePointer( &activator );
	arc.ArchiveInteger( &respondto );
	arc.ArchiveBoolean( &useTriggerDir );
	arc.ArchiveFloat( &triggerCone );
	arc.ArchiveVector( &triggerDir );
	arc.ArchiveFloat( &triggerDirYaw );
	arc.ArchiveBoolean( &triggerable );
	arc.ArchiveBoolean( &removable );
	arc.ArchiveBoolean( &edgeTriggered );
	arc.ArchiveInteger( &multiFaceted );
}

class TouchField : public Trigger {
private:
	Event    *ontouch;
	EntityPtr owner;

public:
	TouchField();
	CLASS_PROTOTYPE( TouchField );

	virtual void Setup( Entity *ownerentity, Event &ontouch, Vector min, Vector max, int respondto );
	void         SendEvent( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void TouchField::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveEventPointer( &ontouch );
	arc.ArchiveSafePointer( &owner );
}

class TriggerOnce : public Trigger {
public:
	TriggerOnce();
	CLASS_PROTOTYPE( TriggerOnce );
};

class TriggerRelay : public Trigger {
public:
	TriggerRelay();
	CLASS_PROTOTYPE( TriggerRelay );
};

class TriggerSecret : public TriggerOnce {
public:
	TriggerSecret();
	CLASS_PROTOTYPE( TriggerSecret );

	void FoundSecret( Event *ev );
};

class TriggerPush : public Trigger {
protected:
	float speed;

public:
	TriggerPush();
	void SetPushSpeed( Event *ev );
	void SetupPush( Event *ev );

	CLASS_PROTOTYPE( TriggerPush );

	void         Push( Event *ev );
	void         SetPushDir( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void TriggerPush::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveFloat( &speed );
}

class TriggerPushAny : public Trigger {
protected:
	float speed;

public:
	TriggerPushAny();
	void SetSpeed( Event *ev );

	CLASS_PROTOTYPE( TriggerPushAny );

	void         Push( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void TriggerPushAny::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveFloat( &speed );
}

#define AMBIENT_ON   ( 1 << 0 )
#define AMBIENT_OFF  ( 1 << 1 )
#define TOGGLESOUND  ( 1 << 5 )

class TriggerPlaySound : public Trigger {
	friend class SoundManager;

protected:
	int      state;
	float    min_dist;
	float    volume;
	int      channel;
	qboolean ambient;

public:
	TriggerPlaySound();
	void SetChannel( Event *ev );
	void SetVolume( Event *ev );
	void SetMinDist( Event *ev );
	void SetVolume( float vol );
	void SetMinDist( float dist );

	CLASS_PROTOTYPE( TriggerPlaySound );

	void         ToggleSound( Event *ev );
	void         StartSound( void );
	virtual void Archive( Archiver &arc );
};

inline void TriggerPlaySound::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveInteger( &state );
	arc.ArchiveFloat( &min_dist );
	arc.ArchiveFloat( &volume );
	arc.ArchiveInteger( &channel );
	arc.ArchiveBoolean( &ambient );
	if ( arc.Loading() ) {
		//
		// see if its a toggle sound, if it is, lets start its sound again
		//
		if ( spawnflags & TOGGLESOUND ) {
			//
			// invert state so that final state will be right
			//
			state = !state;
			PostEvent( EV_Trigger_Effect, EV_POSTSPAWN );
		}
	}
}

class TriggerSpeaker : public TriggerPlaySound {
public:
	TriggerSpeaker();

	CLASS_PROTOTYPE( TriggerSpeaker );
};

class RandomSpeaker : public TriggerSpeaker {
	friend class SoundManager;

protected:
	float chance;
	float mindelay;
	float maxdelay;

public:
	CLASS_PROTOTYPE( RandomSpeaker );

	RandomSpeaker();
	void SetMinDelay( Event *ev );
	void SetChance( Event *ev );
	void SetMaxDelay( Event *ev );
	void SetMinDelay( float value );
	void SetChance( float value );
	void ScheduleSound( void );
	void SetMaxDelay( float value );

	void         TriggerSound( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void RandomSpeaker::Archive( Archiver &arc ) {
	TriggerSpeaker::Archive( arc );

	arc.ArchiveFloat( &chance );
	arc.ArchiveFloat( &mindelay );
	arc.ArchiveFloat( &maxdelay );
}

class TriggerChangeLevel : public Trigger {
protected:
	str map;
	str spawnspot;
	str changethread;

public:
	TriggerChangeLevel();
	CLASS_PROTOTYPE( TriggerChangeLevel );

	void SetMap( Event *ev );
	void SetSpawnSpot( Event *ev );
	void SetThread( Event *ev );

	void         ChangeLevel( Event *ev );
	const char  *Map( void );
	const char  *SpawnSpot( void );
	virtual void Archive( Archiver &arc );
};

inline void TriggerChangeLevel::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveString( &map );
	arc.ArchiveString( &spawnspot );
	arc.ArchiveString( &changethread );
}

class TriggerExit : public Trigger {
public:
	TriggerExit();
	CLASS_PROTOTYPE( TriggerExit );

	void TurnExitSignOff( Event *ev );
	void DisplayExitSign( Event *ev );
};

class TriggerUse : public Trigger {
public:
	TriggerUse();
	CLASS_PROTOTYPE( TriggerUse );
};

class TriggerUseOnce : public TriggerUse {
public:
	TriggerUseOnce();
	CLASS_PROTOTYPE( TriggerUseOnce );
};

class TriggerHurt : public TriggerUse {
protected:
	int   damage_type;
	float damage;

	void Hurt( Event *ev );
	void SetDamage( Event *ev );

public:
	TriggerHurt();
	CLASS_PROTOTYPE( TriggerHurt );

	void         SetDamageType( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void TriggerHurt::Archive( Archiver &arc ) {
	TriggerUse::Archive( arc );

	arc.ArchiveInteger( &damage_type );
	arc.ArchiveFloat( &damage );
}

class TriggerDamageTargets : public Trigger {
protected:
	float damage;

	void DamageTargets( Event *ev );
	void SetDamage( Event *ev );

public:
	TriggerDamageTargets();
	CLASS_PROTOTYPE( TriggerDamageTargets );

	void         PassDamage( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void TriggerDamageTargets::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveFloat( &damage );
}

class TriggerCameraUse : public TriggerUse {
public:
	CLASS_PROTOTYPE( TriggerCameraUse );

	void TriggerCamera( Event *ev );
};

class TriggerBox : public Trigger {
public:
	CLASS_PROTOTYPE( TriggerBox );

	void SetMins( Event *ev );
	void SetMaxs( Event *ev );
};

class TriggerMusic : public Trigger {
	friend class SoundManager;

private:
	qboolean oneshot;
	str      current;
	str      fallback;
	str      altcurrent;
	str      altfallback;

public:
	TriggerMusic();
	void ChangeMood( Event *ev );
	void AltChangeMood( Event *ev );
	void SetCurrentMood( Event *ev );
	void SetFallbackMood( Event *ev );
	void SetAltCurrentMood( Event *ev );
	void SetAltFallbackMood( Event *ev );

	void SetOneShot( qboolean once );
	void SetOneShot( Event *ev );

	CLASS_PROTOTYPE( TriggerMusic );
	void         SetMood( str crnt, str fback );
	void         SetAltMood( str crnt, str fback );
	virtual void Archive( Archiver &arc );
};

inline void TriggerMusic::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveBoolean( &oneshot );
	arc.ArchiveString( &current );
	arc.ArchiveString( &fallback );
	arc.ArchiveString( &altcurrent );
	arc.ArchiveString( &altfallback );
}

class TriggerReverb : public Trigger {
	friend class SoundManager;

private:
	qboolean oneshot;
	int      reverbtype;
	int      altreverbtype;
	float    reverblevel;
	float    altreverblevel;

public:
	TriggerReverb();
	void SetReverbType( Event *ev );
	void SetAltReverbType( Event *ev );
	void SetReverbLevel( Event *ev );
	void SetAltReverbLevel( Event *ev );
	void SetReverb( int type, float level );
	void SetAltReverb( int type, float level );
	void SetOneShot( qboolean once );
	void SetOneShot( Event *ev );

	CLASS_PROTOTYPE( TriggerReverb );

	void         ChangeReverb( Event *ev );
	void         AltChangeReverb( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void TriggerReverb::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveBoolean( &oneshot );
	arc.ArchiveInteger( &reverbtype );
	arc.ArchiveInteger( &altreverbtype );
	arc.ArchiveFloat( &reverblevel );
	arc.ArchiveFloat( &altreverblevel );
}

class TriggerByPushObject : public TriggerOnce {
private:
	str triggername;

	void setTriggerName( Event *event );

public:
	CLASS_PROTOTYPE( TriggerByPushObject );

	virtual qboolean respondTo( Entity *other );
	virtual Entity  *getActivator( Entity *other );
	virtual void     Archive( Archiver &arc );
};

inline void TriggerByPushObject::Archive( Archiver &arc ) {
	TriggerOnce::Archive( arc );

	arc.ArchiveString( &triggername );
}

class TriggerGivePowerup : public Trigger {
private:
	qboolean oneshot;
	str      powerup_name;

public:
	TriggerGivePowerup();
	void SetOneShot( Event *ev );
	void SetPowerupName( Event *ev );

	CLASS_PROTOTYPE( TriggerGivePowerup );

	void         GivePowerup( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void TriggerGivePowerup::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveBoolean( &oneshot );
	arc.ArchiveString( &powerup_name );
}

#endif /* trigger.h */
