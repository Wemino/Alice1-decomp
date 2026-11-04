//-----------------------------------------------------------------------------
//
// Copyright (C) 1999 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Definitions for any cvars used by the game.
//

#include "g_local.h"
#include "gamecvars.h"

cvar_t *developer;
cvar_t *precache;
cvar_t *dedicated;
cvar_t *deathmatch;
cvar_t *skill;
cvar_t *maxclients;
cvar_t *maxentities;
cvar_t *password;
cvar_t *filterban;
cvar_t *dmflags;
cvar_t *fraglimit;
cvar_t *timelimit;
cvar_t *nomonsters;
cvar_t *flood_msgs;
cvar_t *flood_persecond;
cvar_t *flood_waitdelay;
cvar_t *detail;
cvar_t *com_blood;
cvar_t *whereami;
cvar_t *bosshealth;
cvar_t *sv_rollspeed;
cvar_t *sv_rollangle;
cvar_t *sv_maxvelocity;
cvar_t *sv_gravity;
cvar_t *sv_traceinfo;
cvar_t *sv_drawtrace;
cvar_t *sv_showbboxes;
cvar_t *sv_reticlename;
cvar_t *sv_staydead;
cvar_t *sv_showcameras;
cvar_t *sv_showentnums;
cvar_t *sv_friction;
cvar_t *sv_stopspeed;
cvar_t *sv_waterfriction;
cvar_t *sv_waterspeed;
cvar_t *sv_cheats;
cvar_t *sv_fps;
cvar_t *sv_cinematic;
cvar_t *g_showmem;
cvar_t *g_timeents;
cvar_t *g_showaxis;
cvar_t *g_showgravpath;
cvar_t *g_showplayerstate;
cvar_t *g_showplayeranim;
cvar_t *g_showaistate;
cvar_t *g_showbullettrace;
cvar_t *g_legswingspeed;
cvar_t *g_legclampangle;
cvar_t *g_legclamptolerance;
cvar_t *g_legtolerance;
cvar_t *g_numdebuglines;
cvar_t *g_playermodel;
cvar_t *g_statefile;
cvar_t *g_showautoaim;
cvar_t *g_jumpreticle;
cvar_t *g_crosshair;
cvar_t *g_crosshair_maxscale;
cvar_t *g_debugtargets;
cvar_t *g_debugdamage;
cvar_t *g_logstats;
cvar_t *csys_posx;
cvar_t *csys_posy;
cvar_t *csys_posz;
cvar_t *csys_x;
cvar_t *csys_y;
cvar_t *csys_z;
cvar_t *csys_draw;
cvar_t *s_debugmusic;
cvar_t *g_vspawndropHeight;
cvar_t *g_vspawnNewAngles;

void CVAR_Init( void ) {
	developer = gi.cvar( "developer", "0", 0 );
	precache = gi.cvar( "sv_precache", "1", 0 );
	dedicated = gi.cvar( "dedicated", "0", CVAR_INIT );
	deathmatch = gi.cvar( "deathmatch", "0", CVAR_SERVERINFO | CVAR_LATCH );
	skill = gi.cvar( "skill", "1", CVAR_SERVERINFO | CVAR_LATCH );
	maxclients = gi.cvar( "sv_maxclients", "1", 0 );
	maxentities = gi.cvar( "maxentities", "1024", CVAR_LATCH );
	password = gi.cvar( "password", "", CVAR_USERINFO );
	filterban = gi.cvar( "filterban", "1", 0 );
	dmflags = gi.cvar( "dmflags", "0", CVAR_SERVERINFO );
	fraglimit = gi.cvar( "fraglimit", "0", CVAR_SERVERINFO );
	timelimit = gi.cvar( "timelimit", "0", CVAR_SERVERINFO );
	nomonsters = gi.cvar( "nomonsters", "0", CVAR_SERVERINFO );
	flood_msgs = gi.cvar( "flood_msgs", "4", 0 );
	flood_persecond = gi.cvar( "flood_persecond", "4", 0 );
	flood_waitdelay = gi.cvar( "flood_waitdelay", "10", 0 );
	detail = gi.cvar( "detail", "1", CVAR_ARCHIVE );
	com_blood = gi.cvar( "com_blood", "1", CVAR_USERINFO | CVAR_SERVERINFO | CVAR_ARCHIVE );
	whereami = gi.cvar( "whereami", "0", 0 );

	bosshealth = gi.cvar( "bosshealth", "0", 0 );

	sv_rollspeed = gi.cvar( "sv_rollspeed", "200", 0 );
	sv_rollangle = gi.cvar( "sv_rollangle", "2", 0 );
	sv_maxvelocity = gi.cvar( "sv_maxvelocity", "2000", 0 );
	sv_gravity = gi.cvar( "sv_gravity", "800", 0 );
	sv_traceinfo = gi.cvar( "sv_traceinfo", "0", 0 );
	sv_drawtrace = gi.cvar( "sv_drawtrace", "0", 0 );
	sv_showbboxes = gi.cvar( "sv_showbboxes", "0", 0 );
	sv_reticlename = gi.cvar( "sv_reticlename", "fx_emitter_target.tik", 0 );
	sv_staydead = gi.cvar( "sv_staydead", "0", 0 );
	sv_showcameras = gi.cvar( "sv_showcameras", "0", 0 );
	sv_showentnums = gi.cvar( "sv_showentnums", "0", 0 );
	sv_friction = gi.cvar( "sv_friction", "4", CVAR_SERVERINFO );
	sv_stopspeed = gi.cvar( "sv_stopspeed", "100", CVAR_SERVERINFO );
	sv_waterfriction = gi.cvar( "sv_waterfriction", "1", CVAR_SERVERINFO );
	sv_waterspeed = gi.cvar( "sv_waterspeed", "400", CVAR_SERVERINFO );
	sv_cheats = gi.cvar( "cheats", "0", CVAR_SERVERINFO | CVAR_LATCH );
	sv_fps = gi.cvar( "sv_fps", "20", CVAR_SERVERINFO );
	sv_cinematic = gi.cvar( "sv_cinematic", "0", CVAR_SERVERINFO | CVAR_ROM );

	g_showmem = gi.cvar( "g_showmem", "0", 0 );
	g_timeents = gi.cvar( "g_timeents", "0", 0 );
	g_showaxis = gi.cvar( "g_showaxis", "0", 0 );
	g_showgravpath = gi.cvar( "g_drawgravpath", "0", 0 );
	g_showplayerstate = gi.cvar( "g_showplayerstate", "0", 0 );
	g_showplayeranim = gi.cvar( "g_showplayeranim", "0", 0 );
	g_showaistate = gi.cvar( "g_showaistate", "0", 0 );
	g_showbullettrace = gi.cvar( "g_showbullettrace", "0", 0 );

	g_legswingspeed = gi.cvar( "g_legswingspeed", "200", 0 );
	g_legclampangle = gi.cvar( "g_legclampangle", "65", 0 );
	g_legclamptolerance = gi.cvar( "g_legclamptolerance", "65", 0 );
	g_legtolerance = gi.cvar( "g_legtolerance", "40", 0 );

	g_numdebuglines = gi.cvar( "g_numdebuglines", "4096", CVAR_LATCH );
	g_playermodel = gi.cvar( "g_playermodel", "alice", 0 );
	g_statefile = gi.cvar( "g_statefile", "global/alice", 0 );
	g_showautoaim = gi.cvar( "g_showautoaim", "0", 0 );
	g_jumpreticle = gi.cvar( "ui_jumpreticle", "1", CVAR_ARCHIVE );
	g_crosshair = gi.cvar( "ui_crosshair", "1", CVAR_ARCHIVE );
	g_crosshair_maxscale = gi.cvar( "g_crosshair_maxscale", "8", CVAR_ARCHIVE );
	g_debugtargets = gi.cvar( "g_debugtargets", "0", 0 );
	g_debugdamage = gi.cvar( "g_debugdamage", "0", 0 );
	g_logstats = gi.cvar( "g_logstats", "0", 0 );

	csys_posx = gi.cvar( "csys_posx", "0", 0 );
	csys_posy = gi.cvar( "csys_posy", "0", 0 );
	csys_posz = gi.cvar( "csys_posz", "0", 0 );
	csys_x = gi.cvar( "csys_x", "0", 0 );
	csys_y = gi.cvar( "csys_y", "0", 0 );
	csys_z = gi.cvar( "csys_z", "0", 0 );
	csys_draw = gi.cvar( "csys_draw", "0", 0 );

	s_debugmusic = gi.cvar( "s_debugmusic", "0", 0 );
	g_vspawndropHeight = gi.cvar( "g_vspawndropHeight", "256", 0 );
	g_vspawnNewAngles = gi.cvar( "g_vspawnNewAngles", "0", 0 );
}
