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

#include "scriptmaster.h"
#include "level.h"
#include "navigate.h"
#include "globalcmd.h"
#include "gamescript.h"

Program program;

ScriptMaster Director;

CLASS_DECLARATION( Listener, ScriptMaster, NULL ) {
	{ NULL, NULL }
};
ScriptMaster::ScriptMaster() {
	threadIndex = 0;
	currentThread = NULL;
	player_ready = qfalse;
}

void ScriptMaster::Archive( Archiver &arc ) {
	CThread *ptr;
	int      i, num;

	Listener::Archive( arc );

	arc.ArchiveObjectPointer( (Class **)&currentThread );
	arc.ArchiveInteger( &threadIndex );
	arc.ArchiveBoolean( &player_ready );

	if ( arc.Saving() ) {
		num = Threads.NumObjects();
	} else {
		Threads.FreeObjectList();
	}

	arc.ArchiveInteger( &num );

	for ( i = 1; i <= num; i++ ) {
		if ( arc.Loading() ) {
			ptr = new CThread;
			Threads.AddObject( ptr );
		} else {
			ptr = Threads.ObjectAt( i );
		}

		arc.ArchiveObject( ptr );
	}
}

ScriptMaster::~ScriptMaster() {
	CloseScript();
}

void ScriptMaster::CloseScript( void ) {
	KillThreads();
	ScriptLib.CloseScripts();
}

void ScriptMaster::KillThreads( void ) {
	int i;
	int num;

	num = Threads.NumObjects();

	// Clear the waitfor's from each thread before deleting
	// so they don't get triggered.
	for ( i = num; i > 0; i-- ) {
		Threads.ObjectAt( i )->ClearWaitFor();
	}

	for ( i = num; i > 0; i-- ) {
		delete Threads.ObjectAt( i );
	}

	Threads.FreeObjectList();

	threadIndex = 0;
	currentThread = NULL;
}

qboolean ScriptMaster::NotifyOtherThreads( int num ) {
	CThread *thread1;
	CThread *thread2;
	int      i;
	int      n;
	Event   *ev;

	thread1 = GetThread( num );
	assert( thread1 );
	n = Threads.NumObjects();
	for ( i = 1; i <= n; i++ ) {
		thread2 = Threads.ObjectAt( i );
		assert( thread2 );
		if ( thread2->WaitingOnThread() == thread1 ) {
			ev = new Event( EV_ScriptThread_ThreadCallback );
			ev->SetThread( thread1 );
			thread2->ProcessEvent( ev );

			return qtrue;
		}
	}

	return qfalse;
}

void ScriptMaster::DeathMessage( const char *name ) {
	CThread *thread;
	Event   *ev;
	int      i, n;

	// Look for threads that are waiting for this name
	n = Threads.NumObjects();
	for ( i = 1; i <= n; i++ ) {
		const char *waiting;
		thread = Threads.ObjectAt( i );
		assert( thread );
		if ( thread ) {
			waiting = thread->WaitingOnDeath();
			if ( waiting ) {
				if ( !strcmp( waiting, name ) ) {
					ev = new Event( EV_ScriptThread_DeathCallback );
					thread->ProcessEvent( ev );
				}
			}
		}
	}
}

void ScriptMaster::PlayerSpawned( void ) {
	CThread *thread;
	int      i, n;

	player_ready = qtrue;
	// Look for threads that are waiting for the player
	n = Threads.NumObjects();
	for ( i = 1; i <= n; i++ ) {
		thread = Threads.ObjectAt( i );
		assert( thread );
		if ( thread ) {
			if ( thread->WaitingOnPlayer() ) {
				thread->ClearWaitFor();
				thread->DelayedStart( 0 );
			}
		}
	}
}

int ScriptMaster::KillThread( str name ) {
	int         i;
	int         num;
	int         len;
	const char *ptr;
	CThread    *thread;
	bool        killed;

	// see if the name uses a wild card
	ptr = strchr( name.c_str(), '*' );
	if ( ptr ) {
		len = ptr - name.c_str();
	} else {
		len = name.length();
	}

	// kill only those threads whose name matches name
	num = Threads.NumObjects();
	killed = false;

	// Clear the waitfor's from each thread before deleting
	// so they don't get triggered.
	for ( i = num; i > 0; i-- ) {
		thread = Threads.ObjectAt( i );
		if ( !Q_stricmpn( thread->ThreadName(), name.c_str(), len ) ) {
			thread->ClearWaitFor();
			thread->CancelEventsOfType( EV_ScriptThread_Execute );
			if ( currentThread == thread ) {
				SetCurrentThread( NULL );
			}

			delete thread;
			killed = true;
		}
	}

	return killed;
}

qboolean ScriptMaster::KillThread( int num ) {
	CThread *thread;

	// Must be safely reentryable so that the thread destructor can tell us that it's being deleted.
	thread = GetThread( num );
	if ( thread ) {
		thread->ClearWaitFor();
		if ( currentThread == thread ) {
			SetCurrentThread( NULL );
		}
		delete thread;

		return qtrue;
	}

	return qfalse;
}

qboolean ScriptMaster::RemoveThread( int num ) {
	CThread *thread;
	int      i;
	int      n;

	// Must be safely reentryable so that the thread destructor can tell us that it's being deleted.
	n = Threads.NumObjects();
	for ( i = 1; i <= n; i++ ) {
		thread = Threads.ObjectAt( i );
		assert( thread );
		if ( thread ) {
			if ( thread->ThreadNum() == num ) {
				Threads.RemoveObjectAt( i );
				if ( currentThread == thread ) {
					SetCurrentThread( NULL );
				}
				return qtrue;
			}
		}
	}

	return qfalse;
}

CThread *ScriptMaster::CurrentThread( void ) {
	return currentThread;
}

void ScriptMaster::SetCurrentThread( CThread *thread ) {
	currentThread = thread;
}


CThread *ScriptMaster::CreateThread( void ) {
	CThread *thread;

	thread = new CThread;
	thread->SetThreadNum( GetUniqueThreadNumber() );
	Threads.AddObject( thread );
	return thread;
}

CThread *ScriptMaster::CreateThread( const char *label ) {
	CThread *thread;
	int      threadnum;

	thread = new CThread;
	threadnum = GetUniqueThreadNumber();
	Threads.AddObject( thread );

	if ( !thread->Setup( threadnum, label ) ) {
		KillThread( threadnum );
		return NULL;
	}

	return thread;
}

CThread *ScriptMaster::GetThread( int num ) {
	int      i;
	int      n;
	CThread *thread;

	n = Threads.NumObjects();
	for ( i = 1; i <= n; i++ ) {
		thread = Threads.ObjectAt( i );
		assert( thread );
		if ( thread ) {
			if ( thread->ThreadNum() == num ) {
				return thread;
			}
		}
	}

	return NULL;
}

int ScriptMaster::GetUniqueThreadNumber( void ) {
	do {
		threadIndex++;
		if ( threadIndex == 0 ) {
			threadIndex = 1;
		}
	} while ( GetThread( threadIndex ) );

	return threadIndex;
}
