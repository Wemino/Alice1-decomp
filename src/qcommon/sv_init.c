#include "server.h"
#include "tiki.h"

char		sv_worldmapName[ MAX_QPATH ];
char		last_mapname[ MAX_QPATH ];

/*
===============
SV_SetConfigstring

===============
*/
void SV_SetConfigstring (int index, const char *val) {
	if ( index < 0 || index >= MAX_CONFIGSTRINGS ) {
		Com_Error (ERR_DROP, "SV_SetConfigstring: bad index %i\n", index);
	}

	if ( !val ) {
		val = "";
	}

	// don't bother broadcasting an update if no change
	if ( sv.configstrings[ index ] && strcmp( val, sv.configstrings[ index ] ) ) {
		// change the string in sv
		Z_Free( sv.configstrings[index] );
		sv.configstrings[index] = CopyString( val );

		// send it to all the clients if we aren't
		// spawning a new server
		if ( sv.state == SS_GAME || sv.restarting ) {
			SV_SendServerCommand( NULL, "cs %i \"%s\"\n", index, val );
		}
	}
}


/*
===============
SV_GetConfigstring

===============
*/
char *SV_GetConfigstring( int index ) {
	if ( index < 0 || index >= MAX_CONFIGSTRINGS ) {
		Com_Error (ERR_DROP, "SV_GetConfigstring: bad index %i\n", index);
	}

	return sv.configstrings[index];
}

int SV_FindIndex( const char *name, int start, int max, qboolean create ) {
	int		i;

	if ( !name || !name[0] ) {
		return 0;
	}

	if ( start < 0 || start >= MAX_CONFIGSTRINGS ) {
		Com_Error( ERR_DROP, "SV_FindIndex: bad start index %i\n", start );
	}
	if ( max < 0 || max >= MAX_CONFIGSTRINGS ) {
		Com_Error( ERR_DROP, "SV_FindIndex: bad max index %i\n", max );
	}

	for ( i = 1 ; i < max && sv.configstrings[ start + i ][0] ; i++ ) {
		if ( !Q_stricmp( sv.configstrings[ start + i ], name ) ) {
			return i;
		}
	}

	if ( !create ) {
		return 0;
	}

	if ( i == max ) {
		Com_Error( ERR_DROP, "SV_FindIndex: overflow" );
	}

	SV_SetConfigstring( start + i, name );

	return i;
}

int SV_ModelIndex( const char *name ) {
	return SV_FindIndex( name, CS_MODELS, MAX_MODELS, qtrue );
}

int SV_SoundIndex( const char *name ) {
	return SV_FindIndex( name, CS_SOUNDS, MAX_SOUNDS, qtrue );
}

int SV_ImageIndex( const char *name ) {
	return SV_FindIndex( name, CS_IMAGES, MAX_IMAGES, qtrue );
}

int SV_ItemIndex( const char *name ) {
	return SV_FindIndex( name, CS_ITEMS, MAX_ITEMS, qtrue );
}

void SV_SetLightStyle( int i, const char *data ) {
	SV_SetConfigstring( CS_LIGHTSTYLES + i, data );
}

/*
===============
SV_SetUserinfo

===============
*/
void SV_SetUserinfo( int index, const char *val ) {
	if ( index < 0 || index >= sv_maxclients->integer ) {
		Com_Error (ERR_DROP, "SV_SetUserinfo: bad index %i\n", index);
	}

	if ( !val ) {
		val = "";
	}

	Q_strncpyz( svs.clients[index].userinfo, val, sizeof( svs.clients[ index ].userinfo ) );
	Q_strncpyz( svs.clients[index].name, Info_ValueForKey( val, "name" ), sizeof(svs.clients[index].name) );
}


/*
===============
SV_GetUserinfo

===============
*/
void SV_GetUserinfo( int index, char *buffer, int bufferSize ) {
	if ( bufferSize < 1 ) {
		Com_Error( ERR_DROP, "SV_GetUserinfo: bufferSize == %i", bufferSize );
	}
	if ( index < 0 || index >= sv_maxclients->integer ) {
		Com_Error (ERR_DROP, "SV_GetUserinfo: bad index %i\n", index);
	}
	Q_strncpyz( buffer, svs.clients[ index ].userinfo, bufferSize );
}


/*
================
SV_CreateBaseline

Entity baselines are used to compress non-delta messages
to the clients -- only the fields that differ from the
baseline will be transmitted
================
*/
void SV_CreateBaseline( void ) {
	gentity_t *svent;
	int				entnum;

	for ( entnum = 1; entnum < sv.num_entities ; entnum++ ) {
		sv.svEntities[entnum].baseline.number = -1;
		svent = SV_GentityNum(entnum);
		if (!svent->inuse || !svent->linked) {
			continue;
		}
		svent->s.number = entnum;

		//
		// take current state as baseline
		//
		sv.svEntities[entnum].baseline = svent->s;
	}
}


/*
===============
SV_BoundMaxClients

===============
*/
void SV_BoundMaxClients( int minimum ) {
	// get the current maxclients value
	Cvar_Get( "sv_maxclients", "8", 0 );

	sv_maxclients->modified = qfalse;

	if ( sv_maxclients->integer < minimum ) {
		Cvar_Set( "sv_maxclients", va("%i", minimum) );
	} else if ( sv_maxclients->integer > MAX_CLIENTS ) {
		Cvar_Set( "sv_maxclients", va("%i", MAX_CLIENTS) );
	}
}


/*
===============
SV_Startup

Called when a host starts a map when it wasn't running
one before.  Successive map or map_restart commands will
NOT cause this to be called, unless the game is exited to
the menu system first.
===============
*/
void SV_Startup( void ) {
	if ( svs.initialized ) {
		Com_Error( ERR_FATAL, "SV_Startup: svs.initialized" );
	}
	SV_BoundMaxClients( 1 );

	svs.clients = Z_Malloc (sizeof(client_t) * sv_maxclients->integer );
	if ( com_dedicated->integer ) {
		svs.numSnapshotEntities = sv_maxclients->integer * PACKET_BACKUP * 64;
	} else {
		svs.numSnapshotEntities = sv_maxclients->integer * PACKET_BACKUP * 64;
	}
	svs.initialized = qtrue;
	memset( last_mapname, 0, sizeof( last_mapname ) );

	Cvar_Set( "sv_running", "1" );
}


/*
==================
SV_ChangeMaxClients
==================
*/
void SV_ChangeMaxClients( void ) {
	int		oldMaxClients;
	int		i;
	client_t	*oldClients;
	int		count;

	// get the highest client number in use
	count = 0;
	for ( i = 0 ; i < sv_maxclients->integer ; i++ ) {
		if ( svs.clients[i].state >= CS_CONNECTED ) {
			count++;
		}
	}

	oldMaxClients = sv_maxclients->integer;
	// never go below the highest client number in use
	SV_BoundMaxClients( count );
	// if still the same
	if ( sv_maxclients->integer == oldMaxClients ) {
		return;
	}

	oldClients = svs.clients;

	// allocate new clients
	svs.clients = Z_Malloc ( sv_maxclients->integer * sizeof(client_t) );

	// copy the clients over
	for ( i = 0 ; i < oldMaxClients ; i++ ) {
		if ( oldClients[i].state >= CS_CONNECTED ) {
			svs.clients[i] = oldClients[i];
		}
	}

	Z_Free( oldClients );

	// allocate new snapshot entities
	if ( com_dedicated->integer ) {
		svs.numSnapshotEntities = sv_maxclients->integer * PACKET_BACKUP * 64;
	} else {
		// we don't need nearly as many when playing locally
		svs.numSnapshotEntities = sv_maxclients->integer * 4 * 64;
	}
}

void SV_SpawnServer( char *server, qboolean loadgame, qboolean restart ) {
	int			i;
	int			checksum;
	qboolean	newmap;
	char		mapname[ MAX_QPATH ];
	char		mapfile[ MAX_QPATH ];
	char		systemInfo[ MAX_INFO_STRING ];
	char		*spawnpos;

	// make sure we are not paused
	if ( paused->integer ) {
		Cvar_Set( "paused", "0" );
	}

	newmap = qtrue;
	strncpy( svs.serverName, server, sizeof( svs.serverName ) );

	// set nextmap to the same map, but it may be overriden
	// by the game startup or another console command
	Cvar_Set( "nextmap", va("map %s", server) );

	spawnpos = strchr( server, '$' );
	if ( spawnpos ) {
		Q_strncpyz( mapname, server, spawnpos - server + 1 );
	} else {
		strcpy( mapname, server );
	}
	strncpy( svs.mapName, mapname, sizeof( svs.mapName ) );

	if ( ge && !Q_stricmp( last_mapname, mapname ) && ( restart || loadgame ) ) {
		newmap = qfalse;
	}

	Com_Printf ("------ Server Initialization ------\n");
	Com_Printf ("Server: %s\n",server);

	// init client structures and svs.numSnapshotEntities
	if ( !svs.initialized ) {
		restart = qfalse;
		newmap = qtrue;
		SV_Startup();
	} else {
		// check for maxclients change
		if ( sv_maxclients->modified ) {
			SV_ChangeMaxClients();
		}
	}

	strncpy( last_mapname, mapname, sizeof( last_mapname ) );
	if ( !strcmp( svs.serverName, "wforest$wforest_start2" ) ) {
		strcpy( sv_worldmapName, "jlair2" );
	} else {
		strcpy( sv_worldmapName, last_mapname );
	}

	CL_UpdateLoadingScreen();

	// if not running a dedicated server CL_MapLoading will connect the client to the server
	// also print some status stuff
	CL_MapLoading( newmap );

	if ( newmap ) {
		// shut down the existing game if it is running
		SV_ShutdownGameProgs();
		CL_UpdateLoadingScreen();

		// clear the whole hunk because we're (re)loading the server
		Hunk_Clear();

		SV_InitGameProgs();
		CL_UpdateLoadingScreen();

		// allocate the snapshot entities on the hunk
		svs.snapshotEntities = Hunk_Alloc( sizeof(entityState_t)*svs.numSnapshotEntities );
		svs.nextSnapshotEntities = 0;

		// wipe the entire per-level structure
		for ( i = 0 ; i < MAX_CONFIGSTRINGS ; i++ ) {
			if ( sv.configstrings[i] ) {
				Z_Free( sv.configstrings[i] );
			}
		}
		memset (&sv, 0, sizeof(sv));
		for ( i = 0 ; i < MAX_CONFIGSTRINGS ; i++ ) {
			sv.configstrings[i] = CopyString("");
		}
	}

	if ( !ge ) {
		CL_UpdateLoadingScreen();
		SV_InitGameProgs();
	} else {
		ge->Cleanup();
	}

	if ( newmap ) {
		CL_UpdateLoadingScreen();
		SV_ClearGameInterface();

		Com_sprintf( mapfile, sizeof( mapfile ), "maps/%s.bsp", mapname );
		CM_LoadMap( mapfile, qfalse, &checksum );

		Cvar_Set( "sv_mapChecksum", va("%i",checksum) );

		// set serverinfo visible name
		Cvar_Set( "mapname", server );
	} else {
		sv.restartedServerId = sv.serverId;
		sv.autosaveTime = 0;
	}

	if ( newmap ) {
		sv.restartedServerId = com_frameTime;
	}

	// serverid should be different each time
	sv.serverId = com_frameTime;
	Cvar_Set( "sv_serverid", va("%i", sv.serverId ) );

	// toggle the server bit so clients can detect that a
	// server has changed
	svs.snapFlagServerBit ^= SNAPFLAG_SERVERCOUNT;

	CM_ResetAreaPortals();

	if ( !loadgame ) {
		SV_SetConfigstring( CS_SOUNDTRACK, "none" );
	}

	// clear physics interaction links
	SV_ClearWorld ();
	TIKI_FreeLevelData();

	// media configstring setting should be done during
	// the loading stage, so connected clients don't have
	// to load during actual gameplay
	sv.state = SS_LOADING;
	if ( restart ) {
		sv.restarting = qtrue;
	}

	if ( loadgame ) {
		if ( !newmap ) {
			sv.restarting = qtrue;
		}
		loadgame = SV_ArchiveLevelFile( qtrue );
		if ( !loadgame ) {
			sv.restarting = qfalse;
			if ( ge->error_message ) {
				const char *msg;

				msg = ge->error_message;
				ge->error_message = NULL;
				Com_Error( ERR_DROP, "%s", msg );
			}
		}
	}

	if ( !loadgame ) {
		svs.time = 0;

		// load and spawn all other entities
		ge->SpawnEntities( sv_mapname->string, CM_EntityString(), 0 );
		if ( ge->error_message ) {
			const char *msg;

			msg = ge->error_message;
			ge->error_message = NULL;
			Com_Error( ERR_DROP, "%s", msg );
		}

		SV_ArchivePersistantFile( qtrue );

		// don't allow a map_restart if game is modified
		sv_gametype->modified = qfalse;

		// run a few frames to allow everything to settle
		for ( i = 0 ;i < 3 ; i++ ) {
			ge->RunFrame( svs.time, 100 );
			if ( ge->error_message ) {
				const char *msg;

				msg = ge->error_message;
				ge->error_message = NULL;
				Com_Error( ERR_DROP, "%s", msg );
			}
			svs.time += 100;
		}
	}

	if ( newmap ) {
		// create a baseline for more efficient communications
		SV_CreateBaseline ();

		for (i=0 ; i<sv_maxclients->integer ; i++) {
			// send the new gamestate to all connected clients
			if (svs.clients[i].state >= CS_CONNECTED) {
				char	*denied;

				if ( svs.clients[i].netchan.remoteAddress.type == NA_BOT && Cvar_VariableValue( "g_gametype" ) == 2 ) {
					SV_DropClient( &svs.clients[i], "" );
					continue;
				}

				// connect the client again
				denied = ge->ClientConnect( i, qfalse );	// firstTime = qfalse
				if ( ge->error_message ) {
					const char *msg;

					msg = ge->error_message;
					ge->error_message = NULL;
					Com_Error( ERR_DROP, "%s", msg );
				}
				if ( denied ) {
					// this generally shouldn't happen, because the client
					// was connected before the level change
					SV_DropClient( &svs.clients[i], denied );
				} else {
					// when we get the next packet from a connected client,
					// the new gamestate will be sent
					svs.clients[i].state = CS_CONNECTED;
				}
			}
		}

		if ( sv_pure->integer ) {
			// the server sends these to the clients so they will only
			// load pk3s also loaded at the server
			Cvar_Set( "sv_paks", FS_PureServerString() );
		} else {
			Cvar_Set( "sv_paks", "" );
		}

		// save systeminfo and serverinfo strings
		Q_strncpyz( systemInfo, Cvar_InfoString( CVAR_SYSTEMINFO ), sizeof( systemInfo ) );
		cvar_modifiedFlags &= ~CVAR_SYSTEMINFO;
		SV_SetConfigstring( CS_SYSTEMINFO, systemInfo );

		SV_SetConfigstring( CS_SERVERINFO, Cvar_InfoString( CVAR_SERVERINFO ) );
		cvar_modifiedFlags &= ~CVAR_SERVERINFO;

		// any media configstring setting now should issue a warning
		// and any configstring changes should be reliably transmitted
		// to all clients
		sv.state = SS_GAME;

		// send a heartbeat now so the master will get up to date info
		SV_Heartbeat_f();

		Hunk_SetMark();
	} else {
		sv.restarting = qfalse;
		sv.state = SS_GAME;

		for (i=0 ; i<sv_maxclients->integer ; i++) {
			client_t	*client;

			client = &svs.clients[i];
			if (client->state >= CS_CONNECTED) {
				char	*denied;

				denied = ge->ClientConnect( i, qfalse );
				if ( ge->error_message ) {
					const char *msg;

					msg = ge->error_message;
					ge->error_message = NULL;
					Com_Error( ERR_DROP, "%s", msg );
				}
				if ( denied ) {
					SV_DropClient( client, denied );
				} else {
					client->state = CS_ACTIVE;
					SV_ClientEnterWorld( client, &client->lastUsercmd );
				}
			}
		}
	}

	strcpy( svs.gameName, "current" );

	Com_Printf ("-----------------------------------\n");
}

/*
===============
SV_Init

Only called at main exe startup, not for each game
===============
*/
void SV_Init (void) {
	SV_AddOperatorCommands ();

	// serverinfo vars
	Cvar_Get ("dmflags", "0", CVAR_SERVERINFO);
	Cvar_Get ("fraglimit", "20", CVAR_SERVERINFO);
	Cvar_Get ("timelimit", "0", CVAR_SERVERINFO);
	sv_gametype = Cvar_Get ("g_gametype", "0", CVAR_SERVERINFO | CVAR_LATCH );
	Cvar_Get ("sv_keywords", "", CVAR_SERVERINFO);
	Cvar_Get ("protocol", va("%i", PROTOCOL_VERSION), CVAR_SERVERINFO | CVAR_ROM);
	sv_mapname = Cvar_Get ("mapname", "nomap", CVAR_SERVERINFO | CVAR_ROM);
	sv_privateClients = Cvar_Get ("sv_privateClients", "0", CVAR_SERVERINFO);
	sv_hostname = Cvar_Get ("sv_hostname", "noname", CVAR_SERVERINFO | CVAR_ARCHIVE );
	sv_maxclients = Cvar_Get ("sv_maxclients", "1", CVAR_SERVERINFO | CVAR_LATCH);

	sv_maxRate = Cvar_Get ("sv_maxRate", "0", CVAR_ARCHIVE | CVAR_SERVERINFO );
	sv_floodProtect = Cvar_Get ("sv_floodProtect", "1", CVAR_ARCHIVE | CVAR_SERVERINFO );

	// systeminfo
	Cvar_Get ("cheats", "1", CVAR_SYSTEMINFO | CVAR_ROM );
	sv_serverid = Cvar_Get ("sv_serverid", "0", CVAR_SYSTEMINFO | CVAR_ROM );
	sv_pure = Cvar_Get ("sv_pure", "0", CVAR_SYSTEMINFO );
	Cvar_Get ("sv_paks", "", CVAR_SYSTEMINFO | CVAR_ROM );

	// server vars
	sv_rconPassword = Cvar_Get ("rconPassword", "", CVAR_TEMP );
	sv_privatePassword = Cvar_Get ("sv_privatePassword", "", CVAR_TEMP );
	sv_fps = Cvar_Get ("sv_fps", "20", CVAR_TEMP );
	sv_timeout = Cvar_Get ("sv_timeout", "120", CVAR_TEMP );
	sv_zombietime = Cvar_Get ("sv_zombietime", "2", CVAR_TEMP );
	Cvar_Get ("nextmap", "", CVAR_TEMP );

	sv_allowdownload = Cvar_Get ("sv_allowdownload", "1", 0);
	sv_master[0] = Cvar_Get ("sv_master1", MASTER_SERVER_NAME, 0 );
	sv_master[1] = Cvar_Get ("sv_master2", "", CVAR_ARCHIVE );
	sv_master[2] = Cvar_Get ("sv_master3", "", CVAR_ARCHIVE );
	sv_master[3] = Cvar_Get ("sv_master4", "", CVAR_ARCHIVE );
	sv_master[4] = Cvar_Get ("sv_master5", "", CVAR_ARCHIVE );
	sv_reconnectlimit = Cvar_Get ("sv_reconnectlimit", "3", 0);
	sv_padPackets = Cvar_Get ("sv_padPackets", "0", 0);
	sv_killserver = Cvar_Get ("sv_killserver", "0", 0);
	sv_mapChecksum = Cvar_Get ("sv_mapChecksum", "", CVAR_ROM);

	strcpy( svs.gameName, "current" );
}

/*
==================
SV_FinalMessage

Used by SV_Shutdown to send a final message to all
connected clients before the server goes down.  The messages are sent immediately,
not just stuck on the outgoing message list, because the server is going
to totally exit after returning from this function.
==================
*/
void SV_FinalMessage( char *message ) {
	int			i, j;
	client_t	*cl;

	SV_SendServerCommand( NULL, "print \"%s\"", message );
	SV_SendServerCommand( NULL, "disconnect" );

	// send it twice, ignoring rate
	for ( j = 0 ; j < 2 ; j++ ) {
		for (i=0, cl = svs.clients ; i < sv_maxclients->integer ; i++, cl++) {
			if (cl->state >= CS_CONNECTED) {
				// force a snapshot to be sent
				cl->nextSnapshotTime = -1;
				SV_SendClientSnapshot( cl );
			}
		}
	}
}


/*
================
SV_Shutdown

Called when each game quits,
before Sys_Quit or Sys_Error
================
*/
void SV_Shutdown( char *finalmsg ) {
	int		i;

	if ( !com_sv_running || !com_sv_running->integer ) {
		return;
	}

	Com_Printf( "----- Server Shutdown -----\n" );

	if ( svs.clients && !com_errorEntered ) {
		SV_FinalMessage( finalmsg );
	}

	SV_RemoveOperatorCommands();
	SV_MasterShutdown();
	SV_ShutdownGameProgs();

	// free current level
	for ( i = 0 ; i < MAX_CONFIGSTRINGS ; i++ ) {
		if ( sv.configstrings[i] ) {
			Z_Free( sv.configstrings[i] );
		}
	}
	memset( &sv, 0, sizeof( sv ) );

	// free server static data
	if ( svs.clients ) {
		Z_Free( svs.clients );
	}
	memset( &svs, 0, sizeof( svs ) );

	Cvar_Set( "sv_running", "0" );

	Com_Printf( "---------------------------\n" );
}
