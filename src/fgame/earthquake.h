//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Earthquake trigger causes a localized earthquake when triggered.
// The earthquake effect is visible to the user as the shaking of his screen.
//

#ifndef __EARTHQUAKE_H__
#define __EARTHQUAKE_H__

#include "g_local.h"
#include "trigger.h"

class Earthquake : public Trigger {
protected:
	float    starttime;
	qboolean quakeactive;
	float    magnitude;
	float    duration;

public:
	Earthquake();
	CLASS_PROTOTYPE( Earthquake );

	void         SetMagnitude( Event *ev );
	void         ThinkEvent( Event *ev );
	void         Activate( Event *ev );
	void         Deactivate( Event *ev );
	void         SetDuration( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void Earthquake::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveFloat( &starttime );
	arc.ArchiveBoolean( &quakeactive );
	arc.ArchiveFloat( &magnitude );
	arc.ArchiveFloat( &duration );
}

#endif /* Earthquake.h */
