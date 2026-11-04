//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Player start location entity declarations
//

#ifndef __PLAYERSTART_H__
#define __PLAYERSTART_H__

#include "entity.h"
#include "camera.h"

class PlayerStart : public Entity {
private:
	str thread;

public:
	PlayerStart();
	void         SetAngle( Event *ev );
	void         SetThread( Event *ev );
	str          getThread( void );
	virtual void Archive( Archiver &arc );

	CLASS_PROTOTYPE( PlayerStart );
};

inline void PlayerStart::Archive( Archiver &arc ) {
	Entity::Archive( arc );

	arc.ArchiveString( &thread );
}

class TestPlayerStart : public PlayerStart {
public:
	CLASS_PROTOTYPE( TestPlayerStart );
};

class PlayerDeathmatchStart : public PlayerStart {
public:
	CLASS_PROTOTYPE( PlayerDeathmatchStart );
};

class PlayerIntermission : public Camera {
public:
	PlayerIntermission();
	CLASS_PROTOTYPE( PlayerIntermission );
};

#endif /* PlayerStart.h */
