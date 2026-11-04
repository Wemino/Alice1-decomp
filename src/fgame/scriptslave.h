//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Standard scripted objects.  Controlled by scriptmaster.  These objects
// are bmodel objects created in the editor and controlled by an external
// text based script.  Commands are interpretted on by one and executed
// upon a signal from the script master.  The base script object can
// perform several different relative and specific rotations and translations
// and can cause other parts of the script to be executed when touched, damaged,
// touched, or used.
//

#ifndef __SCRIPTSLAVE_H__
#define __SCRIPTSLAVE_H__

#include "mover.h"
#include "scriptmaster.h"
#include "bspline.h"
#include "explosion.h"

class Waypoint;

extern Event EV_ScriptSlave_NewOrders;

class ScriptSlave : public Mover {
protected:
	ThreadPtr touchthread;
	ThreadPtr blockthread;
	ThreadPtr triggerthread;
	ThreadPtr usethread;
	ThreadPtr damagethread;
	ThreadPtr movethread;

	str touchlabel;
	str uselabel;
	str blocklabel;
	str triggerlabel;
	str damagelabel;

	float attack_finished;
	int   dmg;
	int   dmg_means_of_death;

public:
	qboolean      commandswaiting;
	Vector        TotalRotation;
	Vector        NewAngles;
	Vector        NewPos;
	Vector        aaccel_rate;
	Vector        accel_rate;
	Vector        ForwardDir;
	float         speed;
	Waypoint     *waypoint;
	float         traveltime;
	BSpline      *splinePath;
	float         splineTime;
	SplinePathPtr currentNode;
	SplinePathPtr loopNode;
	int           lastsplinenode;
	int           splinenode;
	qboolean      splineangles;
	qboolean      ignoreangles;
	qboolean      moving; // is the script object currently moving?

	ScriptSlave();
	~ScriptSlave();
	virtual void Archive( Archiver &arc );

	void NewOrders( Event *ev );
	void SetModelEvent( Event *ev );
	void ResetSlave( Event *ev );
	void SetSpeed( Event *ev );
	void SetTime( Event *ev );
	void BindEvent( Event *ev );
	void SetAnglesEvent( Event *ev );
	void SetAngleEvent( Event *ev );
	void JumpTo( Event *ev );
	void MoveToEvent( Event *ev );
	void MoveForward( Event *ev );
	void MoveBackward( Event *ev );
	void MoveLeft( Event *ev );
	void MoveRight( Event *ev );
	void SetDamage( Event *ev );
	void MoveUp( Event *ev );
	void MoveDown( Event *ev );
	void MoveNorth( Event *ev );
	void MoveSouth( Event *ev );
	void MoveEast( Event *ev );
	void MoveWest( Event *ev );
	void RotateXdown( Event *ev );
	void RotateYdown( Event *ev );
	void RotateZdown( Event *ev );
	void RotateXup( Event *ev );
	void RotateYup( Event *ev );
	void RotateZup( Event *ev );
	void RotateAxisdownto( Event *ev );
	void RotateAxisupto( Event *ev );
	void RotateXdownto( Event *ev );
	void RotateXupto( Event *ev );
	void RotateYdownto( Event *ev );
	void RotateYupto( Event *ev );
	void RotateZdownto( Event *ev );
	void RotateZupto( Event *ev );
	void RotateX( Event *ev );
	void RotateY( Event *ev );
	void EventUnbind( Event *ev );
	void RotateZ( Event *ev );
	void Rotatedownto( Event *ev );
	void Rotateupto( Event *ev );
	void Rotateto( Event *ev );
	void RotateAxisdown( Event *ev );
	void RotateAxisup( Event *ev );
	void RotateAxis( Event *ev );
	void SetMeansOfDeath( Event *ev );
	void NoUse( Event *ev );
	void NoBlock( Event *ev );
	void NoTrigger( Event *ev );
	void NoDamage( Event *ev );
	void EndPath( Event *ev );
	void NotShootable( Event *ev );
	void ClosePortal( Event *ev );
	void OpenPortal( Event *ev );
	void GotoNextWaypoint( Event *ev );
	void NoTouch( Event *ev );
	void PhysicsOn( Event *ev );
	void Explode( Event *ev );
	void PhysicsVelocity( Event *ev );
	void StopMotion( Event *ev );
	void CreatePath( SplinePath *path, splinetype_t type );
	void PlayerDistFade( Event *ev );
	void AAccelX( Event *ev );
	void AAccelY( Event *ev );
	void AAccelZ( Event *ev );
	void AccelX( Event *ev );
	void AccelY( Event *ev );
	void AccelZ( Event *ev );
	void Pendulum( Event *ev );
	void Bob( Event *ev );
	void WarpTo( Event *ev );
	void DoMove( Event *ev );
	void FollowPath( Event *ev );
	void FollowingPath( Event *ev );
	void OnTouch( Event *ev );
	void OnBlock( Event *ev );
	void OnTrigger( Event *ev );
	void OnUse( Event *ev );
	void OnDamage( Event *ev );
	void MoveEnd( Event *ev );
	void TriggerEvent( Event *ev );
	void TouchFunc( Event *ev );
	void BlockFunc( Event *ev );
	void TriggerFunc( Event *ev );
	void UseFunc( Event *ev );
	void DamageFunc( Event *ev );
	void PhysicsOff( Event *ev );

	CLASS_PROTOTYPE( ScriptSlave );
};

inline void ScriptSlave::Archive( Archiver &arc ) {
	int tempInt;

	Mover::Archive( arc );

	arc.ArchiveSafePointer( &touchthread );
	arc.ArchiveSafePointer( &blockthread );
	arc.ArchiveSafePointer( &triggerthread );
	arc.ArchiveSafePointer( &usethread );
	arc.ArchiveSafePointer( &damagethread );
	arc.ArchiveSafePointer( &movethread );

	arc.ArchiveString( &touchlabel );
	arc.ArchiveString( &uselabel );
	arc.ArchiveString( &blocklabel );
	arc.ArchiveString( &triggerlabel );
	arc.ArchiveString( &damagelabel );

	arc.ArchiveFloat( &attack_finished );
	arc.ArchiveInteger( &dmg );
	arc.ArchiveInteger( &dmg_means_of_death );

	arc.ArchiveBoolean( &commandswaiting );
	arc.ArchiveVector( &TotalRotation );
	arc.ArchiveVector( &NewAngles );
	arc.ArchiveVector( &NewPos );
	arc.ArchiveVector( &aaccel_rate );
	arc.ArchiveVector( &accel_rate );
	arc.ArchiveVector( &ForwardDir );
	arc.ArchiveFloat( &speed );
	arc.ArchiveObjectPointer( (Class **)&waypoint );
	arc.ArchiveFloat( &traveltime );
	if ( arc.Saving() ) {
		// if it exists, archive it, otherwise place a special NULL ptr tag
		if ( splinePath ) {
			tempInt = ARCHIVE_POINTER_VALID;
		} else {
			tempInt = ARCHIVE_POINTER_NULL;
		}
		arc.ArchiveInteger( &tempInt );
		if ( tempInt == ARCHIVE_POINTER_VALID ) {
			arc.ArchiveObject( splinePath );
		}
	} else {
		arc.ArchiveInteger( &tempInt );
		if ( tempInt == ARCHIVE_POINTER_VALID ) {
			splinePath = new BSpline;
			arc.ArchiveObject( splinePath );
		} else {
			splinePath = NULL;
		}
	}
	arc.ArchiveFloat( &splineTime );
	arc.ArchiveSafePointer( &currentNode );
	arc.ArchiveSafePointer( &loopNode );
	arc.ArchiveInteger( &lastsplinenode );
	arc.ArchiveInteger( &splinenode );
	arc.ArchiveBoolean( &splineangles );
	arc.ArchiveBoolean( &ignoreangles );
	arc.ArchiveBoolean( &moving );
}

class ScriptModel : public ScriptSlave {
private:
	void GibEvent( Event *ev );

public:
	ScriptModel();
	void SetModelEvent( Event *ev );
	void SetAnimEvent( Event *ev );
	void AnimOnceEvent( Event *ev );
	void SetAngleEvent( Event *ev );
	CLASS_PROTOTYPE( ScriptModel );
};

class ScriptOrigin : public ScriptSlave {
public:
	ScriptOrigin();
	CLASS_PROTOTYPE( ScriptOrigin );
};

class ScriptSkyOrigin : public ScriptSlave {
public:
	ScriptSkyOrigin();
	CLASS_PROTOTYPE( ScriptSkyOrigin );
};

#endif /* scriptslave.h */
