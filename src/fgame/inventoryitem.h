//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Items that are visible in the player's inventory

#ifndef __INVITEM_H__
#define __INVITEM_H__

#include "item.h"

class InventoryItem : public Item {
protected:
	int poweruptype;
	int poweruptimer;
	int timeradjust;

public:
	InventoryItem();
	CLASS_PROTOTYPE( InventoryItem );

	virtual void Archive( Archiver &arc );
	virtual void UseEvent( Event *ev );
};

inline void InventoryItem::Archive( Archiver &arc ) {
	Item::Archive( arc );
	arc.ArchiveInteger( &poweruptype );
	arc.ArchiveInteger( &poweruptimer );
	arc.ArchiveInteger( &timeradjust );
}

extern Event EV_InventoryItem_Use;

#endif /* inventoryitem.h */
