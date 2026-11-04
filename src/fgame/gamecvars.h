//-----------------------------------------------------------------------------
//
// Copyright (C) 1999 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// 

#ifndef __GAMECVARS_H__
#define __GAMECVARS_H__

extern	cvar_t	*developer;
extern	cvar_t	*deathmatch;
extern	cvar_t	*dmflags;
extern	cvar_t	*skill;
extern	cvar_t	*fraglimit;
extern	cvar_t	*timelimit;
extern	cvar_t	*password;
extern	cvar_t	*filterban;
extern	cvar_t	*flood_msgs;
extern	cvar_t	*flood_persecond;
extern	cvar_t	*flood_waitdelay;
extern	cvar_t	*maxclients;
extern	cvar_t	*maxentities;
extern	cvar_t	*nomonsters;
extern	cvar_t	*precache;
extern	cvar_t	*dedicated;
extern	cvar_t	*detail;
extern	cvar_t	*com_blood;
extern   cvar_t   *whereami;
extern	cvar_t	*bosshealth;

extern	cvar_t	*sv_maxvelocity;
extern	cvar_t	*sv_gravity;
extern	cvar_t	*sv_rollspeed;
extern	cvar_t	*sv_rollangle;
extern	cvar_t	*sv_cheats;
extern	cvar_t	*sv_showbboxes;
extern	cvar_t	*sv_showcameras;
extern	cvar_t	*sv_showentnums;
extern	cvar_t	*sv_stopspeed;
extern	cvar_t	*sv_friction;
extern	cvar_t	*sv_waterfriction;
extern	cvar_t	*sv_waterspeed;
extern	cvar_t	*sv_traceinfo;
extern	cvar_t	*sv_drawtrace;
extern	cvar_t	*sv_fps;
extern	cvar_t	*sv_cinematic;
extern	cvar_t	*sv_reticlename;
extern	cvar_t	*sv_staydead;

extern	cvar_t	*csys_posx;
extern	cvar_t	*csys_posy;
extern	cvar_t	*csys_posz;
extern	cvar_t	*csys_x;
extern	cvar_t	*csys_y;
extern	cvar_t	*csys_z;
extern	cvar_t	*csys_draw;

extern	cvar_t	*g_showmem;
extern	cvar_t	*g_timeents;
extern	cvar_t	*g_showaxis;
extern	cvar_t	*g_showgravpath;
extern	cvar_t	*g_showplayerstate;
extern	cvar_t	*g_showplayeranim;
extern	cvar_t	*g_showbullettrace;
extern	cvar_t	*g_legswingspeed;
extern	cvar_t	*g_legclampangle;
extern	cvar_t	*g_legclamptolerance;
extern	cvar_t	*g_legtolerance;
extern	cvar_t	*g_numdebuglines;
extern	cvar_t	*g_playermodel;
extern	cvar_t	*g_statefile;
extern	cvar_t	*g_showautoaim;
extern	cvar_t	*g_crosshair;
extern	cvar_t	*g_crosshair_maxscale;
extern	cvar_t	*g_jumpreticle;
extern   cvar_t   *g_debugtargets;
extern   cvar_t   *g_debugdamage;
extern	cvar_t	*s_debugmusic;
extern	cvar_t	*g_logstats;
extern	cvar_t	*g_vspawndropHeight;
extern	cvar_t	*g_vspawnNewAngles;

void CVAR_Init( void );

#endif /* !__GAMECVARS_H__ */
