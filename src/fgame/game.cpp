//-----------------------------------------------------------------------------
//
// Copyright (C) 1999 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
//

#include "g_local.h"
#include "game.h"
#include "archive.h"

Game game;

CLASS_DECLARATION( Class, Game, NULL ) {
	{ NULL, NULL }
};
void Game::Init( void ) {
	clients = NULL;

	autosaved = qfalse;

	maxentities = 0;
	maxclients = 0;
}

void Game::Archive( Archiver &arc ) {
	int i;

	Class::Archive( arc );

	arc.ArchiveBoolean( &autosaved );

	arc.ArchiveInteger( &maxentities );
	arc.ArchiveInteger( &maxclients );
	if ( arc.Loading() && ( ( maxclients < ::maxclients->integer ) || ( maxclients > ::maxentities->integer ) ) ) {
		maxclients = ::maxclients->integer;
		arc.FileError( "Invalid client count." );
		return;
	}

	if ( arc.Loading() ) {
		G_AllocGameData();
	}

	for ( i = 0; i < maxclients; i++ ) {
		arc.ArchiveRaw( &clients[i], sizeof( gclient_t ) );
	}
}

