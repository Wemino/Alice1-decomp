//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Object class
//

#ifndef __OBJECT_H__
#define __OBJECT_H__

#include "animate.h"

class Object : public Animate {
public:
	Object();
	CLASS_PROTOTYPE( Object );

	void Killed( Event *ev );
	void Setup( Event *ev );
	void SetAnim( Event *ev );
	void MakeShootable( Event *ev );
};

class ThrowObject : public Object {
private:
	int    owner;
	Vector pickup_offset;
	str    throw_sound;

public:
	ThrowObject();
	CLASS_PROTOTYPE( ThrowObject );

	void         ThrowSound( Event *ev );
	void         Touch( Event *ev );
	void         Throw( Event *ev );
	void         Pickup( Event *ev );
	void         PickupOffset( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void ThrowObject::Archive( Archiver &arc ) {
	Object::Archive( arc );

	arc.ArchiveInteger( &owner );
	arc.ArchiveVector( &pickup_offset );
	arc.ArchiveString( &throw_sound );
}

#endif /* object.h */
