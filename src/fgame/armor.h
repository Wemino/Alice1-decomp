//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Standard armor that prevents a percentage of damage per hit.
//

#ifndef __ARMOR_H__
#define __ARMOR_H__

#include "item.h"

class Armor : public Item {
protected:
	virtual void Setup( const char *model, int amount );
	virtual void Add( int amount );

public:
	Armor();
	CLASS_PROTOTYPE( Armor );

	virtual qboolean Pickupable( Entity *other );
};

#endif /* armor.h */
