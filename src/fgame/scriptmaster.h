//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Script masters are invisible entities that are spawned at the begining of each
// map.  They simple parse the script and send commands to the specified objects
// at the apropriate time.  Using a combination of simple commands, very complex
// scripted events can occur.
//

#ifndef __SCRIPTMASTER_H__
#define __SCRIPTMASTER_H__

#include "listener.h"

#define MAX_COMMANDS 20

typedef SafePtr<CThread> ThreadPtr;

class ScriptMaster : public Listener {
protected:
	CThread             *currentThread;
	Container<CThread *> Threads;

	int      threadIndex;
	qboolean player_ready;

public:
	ScriptMaster();
	~ScriptMaster();
	CLASS_PROTOTYPE( ScriptMaster );

	virtual void Archive( Archiver &arc );
	void         KillThreads( void );
	void         CloseScript( void );
	void         PlayerSpawned( void );
	qboolean     PlayerReady( void );
	void         PlayerNotReady( void );
	CThread     *CreateThread( const char *label );
	CThread     *CreateThread( void );
	CThread     *GetThread( int num );
	int          GetUniqueThreadNumber( void );
	void         DeathMessage( const char *name );
	qboolean     KillThread( int num );
	int          KillThread( str name );
	qboolean     RemoveThread( int num );
	qboolean     NotifyOtherThreads( int num );
	CThread     *CurrentThread( void );
	void         SetCurrentThread( CThread *thread );
};

inline qboolean ScriptMaster::PlayerReady( void ) {
	return player_ready;
}

inline void ScriptMaster::PlayerNotReady( void ) {
	player_ready = qfalse;
}

extern ScriptMaster Director;

#endif /* scriptmaster.h */
