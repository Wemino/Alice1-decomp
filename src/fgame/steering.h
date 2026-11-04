//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Steering behaviors for AI.
//

#ifndef __STEERING_H__
#define __STEERING_H__

#include "entity.h"
#include "navigate.h"

class Actor;

class Steering : public Listener {
public:
	Steering();
	Vector steeringforce;
	Vector origin;
	Vector movedir;
	float  maxspeed;

	CLASS_PROTOTYPE( Steering );

	void             ResetForces( void );
	void             SetPosition( Vector pos );
	void             SetDir( Vector dir );
	void             SetMaxSpeed( float speed );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	virtual void     DrawForces( void );

	virtual void Archive( Archiver &arc );
};

inline void Steering::Archive( Archiver &arc ) {
	Listener::Archive( arc );

	arc.ArchiveVector( &steeringforce );
	arc.ArchiveVector( &origin );
	arc.ArchiveVector( &movedir );
	arc.ArchiveFloat( &maxspeed );
}

class Seek : public Steering {
protected:
	Vector targetposition;
	Vector targetvelocity;

public:
	Seek();
	CLASS_PROTOTYPE( Seek );

	void SetTargetPosition( Vector pos );
	void SetTargetVelocity( Vector vel );

	void         ShowInfo( Actor &self );
	qboolean     Evaluate( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void Seek::Archive( Archiver &arc ) {
	Steering::Archive( arc );

	arc.ArchiveVector( &targetposition );
	arc.ArchiveVector( &targetvelocity );
}

class ObstacleAvoidance : public Steering {
protected:
	qboolean  avoidwalls;
	EntityPtr target_ent;

public:
	ObstacleAvoidance();
	CLASS_PROTOTYPE( ObstacleAvoidance );

	void AvoidWalls( qboolean );
	void SetTargetEnt( Entity *ent );

	void         ShowInfo( Actor &self );
	qboolean     Evaluate( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void ObstacleAvoidance::Archive( Archiver &arc ) {
	Steering::Archive( arc );

	arc.ArchiveBoolean( &avoidwalls );
	arc.ArchiveSafePointer( &target_ent );
}

class Jump : public Steering {
private:
	float    endtime;
	float    jump_time;
	qboolean jump_started;
	float    speed;
	str      anim;
	int      state;
	qboolean animdone;
	Vector   goal;

public:
	Jump();
	CLASS_PROTOTYPE( Jump );

	void         SetGoal( const char *node_name );
	void         SetEntity( Entity *ent_to_jump_to );
	void         SetSpeed( float jump_speed );
	void         SetDelay( float delay );
	void         Begin( Actor &self );
	qboolean     Evaluate( Actor &self );
	void         End( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void Jump::Archive( Archiver &arc ) {
	Steering::Archive( arc );

	arc.ArchiveFloat( &endtime );
	arc.ArchiveFloat( &jump_time );
	arc.ArchiveBoolean( &jump_started );
	arc.ArchiveFloat( &speed );
	arc.ArchiveString( &anim );
	arc.ArchiveInteger( &state );
	arc.ArchiveBoolean( &animdone );
	arc.ArchiveVector( &goal );
}

class FollowPath : public Steering {
protected:
	PathPtr     path;
	Seek        seek;
	PathNodePtr currentNode;
	Jump        jump;
	qboolean    jumping;
	str         old_anim;

	void FindCurrentNode( Actor &self );

public:
	FollowPath();
	~FollowPath();
	void  SetPath( Path *newpath );
	Path *SetPath( Actor &self, Vector from, Vector to );
	CLASS_PROTOTYPE( FollowPath );

	qboolean     DoneWithPath( Actor &self );
	void         ShowInfo( Actor &self );
	void         Begin( Actor &self );
	qboolean     Evaluate( Actor &self );
	void         End( Actor &self );
	void         DrawForces( void );
	virtual void Archive( Archiver &arc );
};

inline void FollowPath::Archive( Archiver &arc ) {
	qboolean temp_bool;
	Path    *path_ptr;

	Steering::Archive( arc );

	if ( arc.Saving() ) {
		if ( path ) {
			temp_bool = qtrue;
			arc.ArchiveBoolean( &temp_bool );
			path_ptr = path;
			arc.ArchiveObject( path_ptr );
		} else {
			temp_bool = qfalse;
			arc.ArchiveBoolean( &temp_bool );
		}
	} else {
		arc.ArchiveBoolean( &temp_bool );

		if ( temp_bool )
			path = (Path *)arc.ReadObject();
		else
			path = NULL;
	}

	arc.ArchiveObject( &seek );
	arc.ArchiveSafePointer( &currentNode );
	arc.ArchiveObject( &jump );
	arc.ArchiveBoolean( &jumping );
	arc.ArchiveString( &old_anim );
}

class Chase : public Steering {
private:
	Seek              seek;
	FollowPath        follow;
	ObstacleAvoidance avoid;
	float             nextpathtime;
	float             nextwalktotime;
	PathPtr           path;
	Vector            goal;
	EntityPtr         goalent;
	PathNodePtr       goalnode;
	qboolean          usegoal;
	float             newpathrate;

	Vector wanderstart;
	int    wander_mode;
	float  wandertime;
	int    stuck;
	Vector avoidvec;
	Vector last_avoidvec;
	int    mode;

	qboolean blocked_by_door;
	str      old_anim;

	qboolean allow_fail;
	qboolean use_nearest_node;

public:
	qboolean path_failed;

	Chase();
	CLASS_PROTOTYPE( Chase );

	void         SetGoalPos( Vector pos );
	void         SetGoal( PathNode *node );
	void         SetPath( Path *newpath );
	void         SetTarget( Entity *ent );
	void         SetPathRate( float rate );
	void         AllowFail( qboolean fail );
	void         UseNearestNode( qboolean use_nearest );
	void         ShowInfo( Actor &self );
	void         Begin( Actor &self );
	qboolean     Evaluate( Actor &self );
	void         End( Actor &self );
	Vector       ChooseRandomDirection( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void Chase::Archive( Archiver &arc ) {
	Steering::Archive( arc );

	arc.ArchiveObject( &seek );
	arc.ArchiveObject( &follow );
	arc.ArchiveObject( &avoid );
	arc.ArchiveFloat( &nextpathtime );
	arc.ArchiveFloat( &nextwalktotime );

	arc.ArchiveSafePointer( &path );

	arc.ArchiveVector( &goal );
	arc.ArchiveSafePointer( &goalent );
	arc.ArchiveSafePointer( &goalnode );
	arc.ArchiveBoolean( &usegoal );
	arc.ArchiveFloat( &newpathrate );
	arc.ArchiveVector( &wanderstart );
	arc.ArchiveInteger( &wander_mode );
	arc.ArchiveFloat( &wandertime );
	arc.ArchiveInteger( &stuck );
	arc.ArchiveVector( &avoidvec );
	arc.ArchiveVector( &last_avoidvec );
	arc.ArchiveInteger( &mode );
	arc.ArchiveBoolean( &blocked_by_door );
	arc.ArchiveString( &old_anim );
	arc.ArchiveBoolean( &allow_fail );
	arc.ArchiveBoolean( &use_nearest_node );
}

#endif /* steering.h */
