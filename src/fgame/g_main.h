//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Global header file for g_main.cpp
//

#ifndef __G_MAIN_H__
#define __G_MAIN_H__

#include "gamecvars.h"
#include "g_public.h"

extern Vector vec_origin;

extern qboolean LoadingSavegame;
extern qboolean LoadingServer;

extern game_import_t gi;
extern game_export_t globals;

extern gentity_t *g_entities;
extern gentity_t  active_edicts;
extern gentity_t  free_edicts;

extern int sv_numtraces;

extern usercmd_t *current_ucmd;

#define DM_FLAG( flag ) ( deathmatch->integer && ( ( int )dmflags->integer & ( flag ) ) )

void G_BeginIntermission( const char *map );
void G_MoveClientToIntermission( Entity *client );
void G_AllocGameData( void );
void G_DeAllocGameData( void );
void G_ClientDrawBoundingBoxes( void );

void G_ExitWithError( const char *error );

extern "C" {
void     G_SpawnEntities( const char *mapname, const char *entities, int time );
void     G_ClientEndServerFrames( void );
void     G_ClientThink( gentity_t *ent, usercmd_t *cmd );
char    *G_ClientConnect( int clientNum, qboolean firstTime );
void     G_ClientUserinfoChanged( gentity_t *ent, const char *userinfo );
void     G_ClientDisconnect( gentity_t *ent );
void     G_ClientBegin( gentity_t *ent, usercmd_t *cmd );
void     G_WritePersistant( const char *filename );
qboolean G_ReadPersistant( const char *filename );
void     G_WriteLevel( const char *filename, qboolean autosave );
qboolean G_ReadLevel( const char *filename );
qboolean G_LevelArchiveValid( const char *filename );
void     G_InitGame( int startTime, int randomSeed );
void     G_ShutdownGame( void );
void     G_CleanupGame( void );
void     G_RunFrame( int levelTime, int frametime );
void     G_ServerCommand( void );
}

void ClosePlayerLogFile( void );

#endif /* g_main.h */
