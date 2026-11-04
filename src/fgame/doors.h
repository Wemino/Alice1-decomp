//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Doors are environment objects that slide open when activated by triggers
// or when used by the player.
//

#ifndef __DOORS_H__
#define __DOORS_H__

#include "g_local.h"
#include "entity.h"
#include "trigger.h"
#include "scriptslave.h"

class Door;

typedef SafePtr<Door> DoorPtr;

class Door : public ScriptSlave {
protected:
	str     sound_stop;
	str     sound_move;
	str     sound_message;
	str     sound_locked;
	float   lastblocktime;
	float   angle;
	Vector  dir;
	float   diropened;
	int     state;
	int     previous_state;
	int     trigger;
	int     nextdoor;
	DoorPtr master;
	float   next_locked_time;

	void     SetDir( Event *ev );
	qboolean DoorTouches( Door *e1 );
	void     SetTime( Event *ev );
	void     LockDoor( Event *ev );
	void     UnlockDoor( Event *ev );
	void     SetStopSound( str sound );
	void     SetStopSound( Event *ev );
	void     SetMoveSound( str sound );
	void     SetMoveSound( Event *ev );
	void     SetMessageSound( str sound );
	void     SetMessageSound( Event *ev );
	void     SetLockedSound( str sound );
	void     SetLockedSound( Event *ev );
	void     SetWait( Event *ev );
	void     SetDmg( Event *ev );

	void     OpenEnd( Event *ev );
	void     CloseEnd( Event *ev );
	void     Close( Event *ev );
	void     Open( Event *ev );
	void     DoorUse( Event *ev );
	void     DoorFire( Event *ev );
	void     DoorBlocked( Event *ev );
	void     FieldTouched( Event *ev );
	void     TryOpen( Event *ev );
	void     SpawnTriggerField( Vector fmins, Vector fmaxs );
	void     LinkDoors( Event *ev );

public:
	qboolean locked;

	Door();
	qboolean     isOpen( void );
	qboolean     isCompletelyClosed( void );
	qboolean     CanBeOpenedBy( Entity *ent );
	virtual void Archive( Archiver &arc );
	CLASS_PROTOTYPE( Door );
};

inline void Door::Archive( Archiver &arc ) {
	ScriptSlave::Archive( arc );

	arc.ArchiveString( &sound_stop );
	arc.ArchiveString( &sound_move );
	arc.ArchiveString( &sound_message );
	arc.ArchiveString( &sound_locked );
	if ( arc.Loading() ) {
		SetStopSound( sound_stop );
		SetMoveSound( sound_move );
		SetMessageSound( sound_message );
		SetLockedSound( sound_locked );
	}
	arc.ArchiveFloat( &lastblocktime );
	arc.ArchiveFloat( &angle );
	arc.ArchiveVector( &dir );
	arc.ArchiveFloat( &diropened );
	arc.ArchiveInteger( &state );
	arc.ArchiveInteger( &previous_state );
	arc.ArchiveInteger( &trigger );
	arc.ArchiveInteger( &nextdoor );
	arc.ArchiveSafePointer( &master );
	arc.ArchiveBoolean( &locked );
	arc.ArchiveFloat( &next_locked_time );
}

class RotatingDoor : public Door {
protected:
	float  angle;
	Vector startangle;
	int    init_door_direction;

public:
	void         DoOpen( Event *ev );
	void         DoClose( Event *ev );
	void         OpenAngle( Event *ev );
	virtual void Archive( Archiver &arc );

	RotatingDoor();
	CLASS_PROTOTYPE( RotatingDoor );
};

inline void RotatingDoor::Archive( Archiver &arc ) {
	Door::Archive( arc );

	arc.ArchiveFloat( &angle );
	arc.ArchiveVector( &startangle );
	arc.ArchiveInteger( &init_door_direction );
}

class SlidingDoor : public Door {
protected:
	float  totalmove;
	float  lip;
	Vector pos1;
	Vector pos2;
	float  basespeed;
	Vector movedir;

public:
	void         SetMoveDir( Event *ev );
	void         Setup( Event *ev );
	void         SetLip( Event *ev );
	void         SetSpeed( Event *ev );
	void         DoOpen( Event *ev );
	void         DoClose( Event *ev );
	virtual void Archive( Archiver &arc );

	SlidingDoor();
	CLASS_PROTOTYPE( SlidingDoor );
};

inline void SlidingDoor::Archive( Archiver &arc ) {
	Door::Archive( arc );

	arc.ArchiveFloat( &totalmove );
	arc.ArchiveFloat( &lip );
	arc.ArchiveVector( &pos1 );
	arc.ArchiveVector( &pos2 );
	arc.ArchiveVector( &movedir );
	arc.ArchiveFloat( &basespeed );
}

#endif /* doors.h */
