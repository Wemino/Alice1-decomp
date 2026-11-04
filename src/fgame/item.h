//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class for respawnable, carryable objects.
//

#ifndef __ITEM_H__
#define __ITEM_H__

#include "trigger.h"

class Sentient;

extern Event EV_Item_Pickup;
extern Event EV_Item_DropToFloor;
extern Event EV_Item_Respawn;

#define DROPPED_ITEM					0x00008000
#define DROPPED_PLAYER_ITEM		0x00010000

class Item : public Trigger {
public:
	Item();
	~Item();
	SafePtr<Animate>  altar_ent;
	qboolean          altar_detached;

protected:
	SafePtr<Sentient> owner;
	qboolean          respawnable;
	qboolean          playrespawn;
	qboolean          coolitem;
	qboolean          coolitemforced;
	str               cool_dialog;
	str               cool_anim;
	float             respawntime;
	str               dialog_needed;
	int               item_index;
	str               item_name;
	int               maximum_amount;
	int               amount;
	str               pickup_thread;
	qboolean          no_remove;

	void ItemTouch( Event *ev );

public:
	qboolean          has_been_looked_at;

	qboolean IsItemCool( str *dialog, str *anim, qboolean *force );

	virtual bool      allowDeadTime( void );
	virtual void      PlaceItem( void );
	virtual void      SetOwner( Sentient *ent );
	virtual Sentient *GetOwner( void );
	virtual void      DropToFloor( Event *ev );
	virtual Item     *ItemPickup( Entity *other, qboolean add_to_inventory = qtrue );
	virtual void      Respawn( Event *ev );
	virtual void      setRespawn( qboolean flag );
	virtual qboolean  Respawnable( void );
	virtual void      setRespawnTime( float time );
	virtual float     RespawnTime( void );
	virtual int       GetItemIndex( void );
	virtual int       getAmount( void );
	virtual void      setAmount( int startamount );
	virtual int       MaxAmount( void );
	virtual qboolean  Pickupable( Entity *other );
	virtual void      setName( const char *i );
	virtual str       getName( void );
	virtual int       getIndex( void );
	virtual void      SetAmountEvent( Event *ev );
	virtual void      SetMaxAmount( Event *ev );
	virtual void      SetItemName( Event *ev );
	virtual void      SetPickupThread( Event *ev );
	virtual void      SetMax( int maxamount );
	virtual void      Add( int num );
	virtual void      Remove( int num );
	virtual qboolean  Use( int amount );
	virtual qboolean  Removable( void );
	virtual void      Pickup( Event *ev );
	virtual qboolean  Drop( void );
	virtual void      RespawnSound( Event *ev );
	virtual void      DialogNeeded( Event *ev );
	virtual str       GetDialogNeeded( void );

	void CoolItemEvent( Event *ev );
	void ForceCoolItemEvent( Event *ev );

	void         altarDetach( void );
	void         altarDetach( Event *ev );
	void         altarAttach( Event *ev );
	void         setRespawn( Event *ev );
	void         setRespawnTime( Event *ev );
	void         RespawnDone( Event *ev );
	void         PickupDone( Event *ev );
	void         Landed( Event *ev );
	void         SetCoolItem( qboolean cool, str &dialog, str &anim );
	void         SetNoRemove( Event *ev );
	virtual void Archive( Archiver &arc );

	CLASS_PROTOTYPE( Item );
};

inline void Item::Archive( Archiver &arc ) {
	Trigger::Archive( arc );

	arc.ArchiveSafePointer( &altar_ent );
	arc.ArchiveBoolean( &altar_detached );
	arc.ArchiveSafePointer( &owner );
	arc.ArchiveBoolean( &respawnable );
	arc.ArchiveBoolean( &playrespawn );
	arc.ArchiveBoolean( &coolitem );
	arc.ArchiveBoolean( &coolitemforced );
	arc.ArchiveString( &cool_dialog );
	arc.ArchiveString( &cool_anim );
	arc.ArchiveFloat( &respawntime );
	arc.ArchiveString( &dialog_needed );
	arc.ArchiveString( &item_name );
	if ( arc.Loading() ) {
		setName( item_name.c_str() );
	}
	arc.ArchiveInteger( &maximum_amount );
	arc.ArchiveInteger( &amount );
	arc.ArchiveString( &pickup_thread );
	arc.ArchiveBoolean( &no_remove );

	arc.ArchiveBoolean( &has_been_looked_at );
}

#endif /* item.h */
