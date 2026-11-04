#ifndef __DIALOG_H__
#define __DIALOG_H__

#include "listener.h"
#include "entity.h"
#include "trigger.h"

class DialogEntry : public Class {
public:
	DialogEntry();
	~DialogEntry();
	char        *name;
	char        *text;
	DialogEntry *next;

	CLASS_PROTOTYPE( DialogEntry );

	void         SetName( const char *newname );
	void         SetText( const char *newtext );
	DialogEntry *GetNext( void );
	void         SetNext( DialogEntry *entry );
	char        *GetName( void );
	char        *GetText( void );
};

inline void DialogEntry::SetName( const char *newname ) {
	if ( name ) {
		free( name );
	}
	name = (char *)malloc( strlen( newname ) + 1 );
	if ( name ) {
		strcpy( name, newname );
	}
}

inline void DialogEntry::SetText( const char *newtext ) {
	if ( text ) {
		free( text );
	}
	text = (char *)malloc( strlen( newtext ) + 1 );
	if ( text ) {
		strcpy( text, newtext );
	}
}

class DialogText : public Listener {
public:
	DialogText();
	~DialogText();
	DialogEntry *entries;
	float        fadetime;
	float        fadeoutspeed;
	float        fadeinspeed;
	int          position;
	int          size;

	CLASS_PROTOTYPE( DialogText );

	virtual void LoadEntries( const char *file );
	virtual void ClearEntries( void );
	virtual void PrintDialogText( const char *text, float time );
	virtual void ParseEntryFile( const char *filename, char *buffer );
	void         ClearText( Event *ev );
	void         ResetDialog( Event *ev );
	void         FadeTime( Event *ev );
	void         FadeOutSpeed( Event *ev );
	void         FadeInSpeed( Event *ev );
	void         SetPosition( Event *ev );
	void         SetSize( Event *ev );
	void         LoadFile( Event *ev );
};

extern DialogText dialogText;

extern Event EV_Lava_Event;
extern Event EV_Trigger_Remove;

class SmashableWall : public Entity {
protected:
	float reserved;
	int   breakValue;
	int   fieldEntnum;
	int   breakPieces;
	str   breakModel;
	str   smashSound;
	str   killThread;

public:
	SmashableWall();
	CLASS_PROTOTYPE( SmashableWall );

	void         Setup( Event *ev );
	void         SetBreakValue( Event *ev );
	void         SetBreakModel( Event *ev );
	void         SetBreakPieces( Event *ev );
	void         SetSmashSound( Event *ev );
	void         SetKillThread( Event *ev );
	void         BreakingEffect( vec3_t dir, Entity *other );
	virtual void DamageEvent( Event *ev );
	void         Touch( Event *ev );
	void         Triggered( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void SmashableWall::Archive( Archiver &arc ) {
	Entity::Archive( arc );
	arc.ArchiveFloat( &reserved );
	arc.ArchiveInteger( &breakValue );
	arc.ArchiveInteger( &fieldEntnum );
	arc.ArchiveInteger( &breakPieces );
	arc.ArchiveString( &breakModel );
	arc.ArchiveString( &killThread );
}

class LavaEffects : public Entity {
protected:
	float mintime;
	float randomTime;

public:
	LavaEffects();
	CLASS_PROTOTYPE( LavaEffects );

	virtual void LavaEvent( Event *ev );
	void         LavaRandom( Event *ev );
	virtual void Archive( Archiver &arc );
};

class SlimeEffects : public LavaEffects {
public:
	CLASS_PROTOTYPE( SlimeEffects );

	virtual void LavaEvent( Event *ev );
};

class ManaRechargeField : public Trigger {
protected:
	int manaLeft;
	int rechargeRate;

public:
	ManaRechargeField();
	CLASS_PROTOTYPE( ManaRechargeField );

	void         RechargeRate( Event *ev );
	void         Recharge( Event *ev );
	virtual void Archive( Archiver &arc );
};

class TriggerAccelerate : public Trigger {
protected:
	float speed;

public:
	TriggerAccelerate();
	CLASS_PROTOTYPE( TriggerAccelerate );

	void         SetSpeed( Event *ev );
	void         SetTriggerDir( float angle );
	void         Push( Event *ev );
	virtual void Archive( Archiver &arc );
};

class TriggerCatMessage : public Trigger {
public:
	TriggerCatMessage();
	CLASS_PROTOTYPE( TriggerCatMessage );

	void SetSpeech( Event *ev );
};

class TriggerRemove : public Trigger {
public:
	TriggerRemove();
	CLASS_PROTOTYPE( TriggerRemove );

	void RemoveStuff( Event *ev );
};

class TriggerFall : public TriggerRemove {
public:
	TriggerFall();
	CLASS_PROTOTYPE( TriggerFall );

	void FallToInfinity( Event *ev );
};

#endif
