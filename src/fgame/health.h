//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Health powerup
//

#ifndef __HEALTH_H__
#define __HEALTH_H__

#include "item.h"

class Health : public Item {
public:
	Health();
	CLASS_PROTOTYPE( Health );

	virtual void PickupHealth( Event *ev );
};

class Mana : public Item {
private:
	int      mana_size;
	qboolean mana_only;
	qboolean decays;

public:
	Mana();
	Mana( qboolean decay );
	CLASS_PROTOTYPE( Mana );

	void         Start( Event *ev );
	void         ManaOnly( Event *ev );
	virtual void PickupMana( Event *ev );
	void         SetStatic( Event *ev );
	void         MorphEndEvent( Event *ev );
	void         MorphStartEvent( Event *ev );
	void         SetTypeEvent( Event *ev );
	virtual void Archive( Archiver &arc );
};

#endif /* health.h */
