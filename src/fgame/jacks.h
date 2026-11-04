#ifndef __JACKS_H__
#define __JACKS_H__

#include "weaputils.h"

extern Event EV_Jacks_MoveToTrace;
extern Event EV_Child_Spawn;

class Jacks : public Projectile {
protected:
	qboolean touched;
	Vector   seek_origin;
	float    spin_angle;
	float    last_touch_time;
	Class   *seek_target;
	Vector   bounce_point;
	qboolean landed;

public:
	Jacks();
	void         MoveToTrace( Event *ev );
	Jacks       *SpawnChild( void );
	virtual void Archive( Archiver &arc );
	void         DamageBounce( Event *ev );
	virtual void Touch( Event *ev );
	void         JackSeekEvent( Event *ev );
	void         ReturnPlayerEvent( Event *ev );
	void         ChildSpawnEvent( Event *ev );
	CLASS_PROTOTYPE( Jacks );
};

inline void Jacks::Archive( Archiver &arc ) {
	Projectile::Archive( arc );

	arc.ArchiveBoolean( &touched );
	arc.ArchiveVector( &seek_origin );
	arc.ArchiveFloat( &spin_angle );
	arc.ArchiveFloat( &last_touch_time );
	arc.ArchiveObjectPointer( &seek_target );
	arc.ArchiveVector( &bounce_point );
	arc.ArchiveBoolean( &landed );
}

#endif
