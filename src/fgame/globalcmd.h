#ifndef __GLOBALCMD_H__
#define __GLOBALCMD_H__

#include "interpreter.h"

class TargetList;

class CThread : public Interpreter {
protected:
	float       waitUntil;
	CThread    *waitingForThread;
	str         waitingForDeath;
	qboolean    waitingForPlayer;
	TargetList *waitingForList;
	int         waitingNumObjects;

public:
	CLASS_PROTOTYPE( CThread );

	CThread();
	virtual void Archive( Archiver &arc );
	void         ExecuteFunc( Event *ev );
	void         CreateThread( Event *ev );
	void         TerminateThread( Event *ev );
	void         EventWait( Event *ev );
	void         EventWaitForThread( Event *ev );
	void         EventWaitForDeath( Event *ev );
	void         EventWaitForSound( Event *ev );
	void         EventWaitForDialog( Event *ev );
	void         CPrint( Event *ev );
	void         Print( Event *ev );
	void         PrintInt( Event *ev );
	void         PrintFloat( Event *ev );
	void         PrintVector( Event *ev );
	void         ScriptCallback( Event *ev );
	virtual void DoMove( void );
	const char  *WaitingOnDeath( void );
	void         CacheResourceEvent( Event *ev );
	void         RegisterAlias( Event *ev );
	void         RegisterAliasAndCache( Event *ev );
	void         MapEvent( Event *ev );
	void         SetCvarEvent( Event *ev );
	void         CueCamera( Event *ev );
	void         CuePlayer( Event *ev );
	void         Letterbox( Event *ev );
	void         ClearLetterbox( Event *ev );
	void         FadeIn( Event *ev );
	void         FadeOut( Event *ev );
	void         DrugView( Event *ev );
	void         MusicEvent( Event *ev );
	void         MusicVolumeEvent( Event *ev );
	void         RestoreMusicVolumeEvent( Event *ev );
	void         ForceMusicEvent( Event *ev );
	void         SoundtrackEvent( Event *ev );
	void         SetCinematic( Event *ev );
	void         SetLevelAI( Event *ev );
	void         SetSkipThread( Event *ev );
	void         StuffCommand( Event *ev );
	void         KillEnt( Event *ev );
	void         RemoveEnt( Event *ev );
	void         KillClass( Event *ev );
	void         RemoveClass( Event *ev );
	void         GetEntityEvent( Event *ev );
	void         RandomFloat( Event *ev );
	void         RandomInteger( Event *ev );
	void         SetLightStyle( Event *ev );
	void         KillThreadEvent( Event *ev );
	void         SetThreadName( Event *ev );
	qboolean     WaitingFor( Entity *obj );
	void         ObjectMoveDone( Event *ev );
	void         EventWaitFor( Event *ev );
	void         SendCommandToSlaves( const char *name, Event *ev );
	void         TriggerEvent( Event *ev );
	void         CameraCommand( Event *ev );
	void         ProcessCommand( int argc, const char **argv );
	void         Spawn( Event *ev );
	void         DelayedStart( float delay );
	void         ClearWaitFor( void );
	qboolean     WaitingOnPlayer( void );
	CThread     *WaitingOnThread( void );
	void         EventPause( Event *ev );
	void         EventWaitForPlayer( Event *ev );
	void         NewLine( Event *ev );
	void         Assert( Event *ev );
	void         Break( Event *ev );
	void         ThreadCallback( Event *ev );
	void         DeathCallback( Event *ev );
	void         FreezePlayer( Event *ev );
	void         ReleasePlayer( Event *ev );
	void         FakePlayer( Event *ev );
	void         RemoveFakePlayer( Event *ev );
	void         ClearFade( Event *ev );
	void         FadeIsActive( Event *ev );
	void         RestoreSoundtrackEvent( Event *ev );
	void         SetNonCinematic( Event *ev );
	void         PassToPathmanager( Event *ev );
	void         Parse( const char *filename );
	void         Start( void );
};

extern Event EV_ScriptThread_Execute;
extern Event EV_ScriptThread_ThreadCallback;
extern Event EV_ScriptThread_Callback;
extern Event EV_ScriptThread_DeathCallback;
extern Event EV_ScriptThread_Goto;

inline CThread *CThread::WaitingOnThread( void ) {
	return waitingForThread;
}

inline qboolean CThread::WaitingOnPlayer( void ) {
	return waitingForPlayer;
}

inline void CThread::DelayedStart( float delay ) {
	CancelEventsOfType( EV_ScriptThread_Execute );
	PostEvent( EV_ScriptThread_Execute, delay );
}

inline void CThread::Start( void ) {
	CancelEventsOfType( EV_ScriptThread_Execute );
	ProcessEvent( EV_ScriptThread_Execute );
}

inline const char *CThread::WaitingOnDeath( void ) {
	return waitingForDeath.c_str();
}

#endif
