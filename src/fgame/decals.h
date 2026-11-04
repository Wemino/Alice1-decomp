//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Decal entities

#ifndef __DECAL_H__
#define __DECAL_H__

#include "entity.h"

class Decal : public Entity {
private:
	str shader;

public:
	Decal();
	CLASS_PROTOTYPE( Decal );

	void setShader( str shader );
	void setDirection( Vector dir );
	void setOrientation( str deg );
	void setRadius( float rad );

	virtual void Archive( Archiver &arc );
};

inline void Decal::Archive( Archiver &arc ) {
	Entity::Archive( arc );

	arc.ArchiveString( &shader );
	if ( arc.Loading() ) {
		setShader( shader );
	}
}

#endif // __DECAL_H__
