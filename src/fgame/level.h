//-----------------------------------------------------------------------------
//
// Copyright (C) 1999 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
//

#ifndef __LEVEL_H__
#define __LEVEL_H__

#include "class.h"
#include "str.h"
#include "container.h"

class CThread;
class Camera;

enum fadetype_t {
	fadein,
	fadeout
};
enum fadestyle_t {
	alphablend,
	additive,
	drug,
	ice
};
enum letterboxdir_t {
	letterbox_in,
	letterbox_out
};

class Level : public Class {
public:
	Level();
	gentity_t *AllocEdict( Entity *ent );
	void       FreeEdict( gentity_t *ed );
	void       InitEdict( gentity_t *e );
	void       Restart( void );
	CLASS_PROTOTYPE( Level );

	const char *current_map;
	const char *current_entities;

	int spawn_entnum;
	int spawnflags;

	int   framenum;
	int   inttime; // level time in millisecond integer form
	float time;
	float frametime;
	float fixedframetime; // preset frame time based on sv_fps

	int      startTime; // level.time the map was started
	float    dead_time_end;
	float    last_blood_spurt_time;
	qboolean boss_level;
	str      level_name; // the descriptive name (Outer Base, etc)
	str      mapname;    // the server name (base1, etc)
	str      spawnpoint; // targetname of spawnpoint
	str      nextmap;    // go here when fraglimit is hit

	qboolean restart; // set true when game loop should restart

	// used for cinematics
	qboolean playerfrozen;

	// intermission state
	float intermissiontime; // time the intermission was started
	int   exitintermission;

	gentity_s *next_edict; // Used to keep track of the next edict to process in G_RunFrame

	int total_secrets;
	int found_secrets;
	str game_script;

	// FIXME - remove this later when it is passed in the event.
	trace_t impact_trace;

	float earthquake;
	float earthquake_magnitude;

	qboolean cinematic;

	qboolean ai_on;

	qboolean mission_failed;
	qboolean died_already;

	qboolean near_exit;

	// Blending color for water, light volumes,lava
	Vector water_color;
	Vector lava_color;
	float  water_alpha;
	float  lava_alpha;

	str current_soundtrack;
	str saved_soundtrack;

	CThread *consoleThread;

	Vector      m_fade_color;
	float       m_fade_alpha;
	float       m_fade_time;
	float       m_fade_time_start;
	fadetype_t  m_fade_type;
	fadestyle_t m_fade_style;

	float          m_letterbox_fraction;
	float          m_letterbox_time;
	float          m_letterbox_time_start;
	letterboxdir_t m_letterbox_dir;

	//
	// list of automatic_cameras on the level
	//
	Container<Camera *> automatic_cameras;

	void         CleanUp( void );
	void         NewMap( const char *mapname, const char *entities, int levelTime );
	void         SpawnEntities( const char *mapname, const char *entities, int levelTime );
	void         Init( void );
	void         Precache( void );
	void         FindTeams( void );
	void         Start( void );
	void         setSkill( int value );
	void         PlayerRestart( void );
	void         ResetEdicts( void );
	void         setTime( int levelTime, int frameTime );
	void         SetGameScript( const char *name );
	qboolean     inhibitEntity( int spawnflags );
	void         DeadTime( float time );
	void         AddAutomaticCamera( Camera *cam );
	virtual void Archive( Archiver &arc );
};

extern Level level;
extern int   g_inLevelCleanUp;

#endif /* !__LEVEL_H__ */
