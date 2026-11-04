//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
//

#ifndef __PORTAL_H__
#define __PORTAL_H__

#include "entity.h"

class PortalSurface : public Entity {
public:
	PortalSurface();
	CLASS_PROTOTYPE( PortalSurface );

	void LocateCamera( Event *ev );
	void Roll( Event *ev );
};

class PortalCamera : public Entity {
public:
	PortalCamera();
	CLASS_PROTOTYPE( PortalCamera );

	void Roll( Event *ev );
};

#endif // __PORTAL_H__
