//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class for any object that needs to move to specific locations over a
// period of time.  This class is kept separate from most entities to keep
// class size down for objects that don't need such behavior.
//

#ifndef __MOVER_H__
#define __MOVER_H__

#include "trigger.h"

class Mover : public Trigger {
private:
	Vector finaldest;
	Vector angledest;
	Event *endevent;
	int    moveflags;

protected:
	Vector max_avelocity;
	Vector angular_accel;
	Vector max_velocity;
	Vector linear_accel;

public:
	Mover();
	virtual ~Mover();
	void         StopAcceleration( qboolean stoplinear, qboolean stopangular );
	void         MoveDone( Event *ev );
	void         MoveTo( Vector tdest, Vector angdest, float tspeed, Event &event );
	void         LinearInterpolate( Vector tdest, Vector angdest, float time, Event &event );
	void         Accelerate( Vector lin_accel, Vector ang_accel, float time, Event &event );
	virtual void Think( void );
	virtual void Archive( Archiver &arc );

	CLASS_PROTOTYPE( Mover );
};

inline void Mover::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveVector( &finaldest );
	arc.ArchiveVector( &angledest );
	arc.ArchiveEventPointer( &endevent );
	arc.ArchiveInteger( &moveflags );
	arc.ArchiveVector( &max_avelocity );
	arc.ArchiveVector( &angular_accel );
	arc.ArchiveVector( &max_velocity );
	arc.ArchiveVector( &linear_accel );
}

#endif
