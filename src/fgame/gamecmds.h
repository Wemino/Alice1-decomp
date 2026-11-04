//-----------------------------------------------------------------------------
//
// Copyright (C) 1999 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// 

#ifndef __GAMECMDS_H__
#define __GAMECMDS_H__

#include "g_local.h"

extern "C" void      G_ClientCommand( gentity_t *ent );
extern "C" qboolean  G_ConsoleCommand( void );

void     G_InitConsoleCommands( void );

qboolean G_ProcessClientCommand( gentity_t *ent );

void     G_Say( gentity_t *ent, qboolean team, qboolean arg0 );
qboolean G_CameraCmd( gentity_t *ent );
qboolean G_SoundCmd( gentity_t *ent );
qboolean G_SayCmd( gentity_t *ent );
qboolean G_EventListCmd( gentity_t *ent );
qboolean G_PendingEventsCmd( gentity_t *ent );
qboolean G_EventHelpCmd( gentity_t *ent );
qboolean G_DumpEventsCmd( gentity_t *ent );
qboolean G_ClassEventsCmd( gentity_t *ent );
qboolean G_DumpClassEventsCmd( gentity_t *ent );
qboolean G_DumpAllClassesCmd( gentity_t *ent );
qboolean G_ClassListCmd( gentity_t *ent );
qboolean G_ClassTreeCmd( gentity_t *ent );
qboolean G_ScriptCmd( gentity_t *ent );

#endif /* !__GAMECMDS_H__ */
