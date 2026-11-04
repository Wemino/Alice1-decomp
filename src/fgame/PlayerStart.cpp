//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Player start location entity declarations
//

#include "g_local.h"
#include "PlayerStart.h"

/*****************************************************************************/
/*QUAKED info_player_start (0.75 0.75 0) (-16 -16 0) (16 16 96)

The normal starting point for a level.

"angle" - the direction the player should face
"thread" - the thread that should be called when spawned at this position

******************************************************************************/

Event EV_PlayerStart_SetThread
	(
	"thread",
	EV_DEFAULT,
	"s",
	"thread",
	"Set the thread to execute when this player start is used"
	);

PlayerStart::PlayerStart() {
}

void PlayerStart::SetAngle( Event *ev ) {
	angles = Vector( 0, ev->GetFloat( 1 ), 0 );
}

void PlayerStart::SetThread( Event *ev ) {
	thread = ev->GetString( 1 );
}

str PlayerStart::getThread( void ) {
	return thread;
}

PlayerIntermission::PlayerIntermission() {
	currentstate.watch.watchPath = qfalse;
}

CLASS_DECLARATION( Entity, PlayerStart, "info_player_start" ) {
	{ &EV_SetAngle, &PlayerStart::SetAngle },
	{ &EV_PlayerStart_SetThread, &PlayerStart::SetThread },
	{ NULL, NULL }
};

/*****************************************************************************/
/*  saved out by quaked in region mode

******************************************************************************/

CLASS_DECLARATION( PlayerStart, TestPlayerStart, "testplayerstart" ) {
	{ NULL, NULL }
};

/*****************************************************************************/
/*QUAKED info_player_deathmatch (0.75 0.75 1) (-16 -16 0) (16 16 96)

potential spawning position for deathmatch games

"angle" - the direction the player should face
"thread" - the thread that should be called when spawned at this position

******************************************************************************/

CLASS_DECLARATION( PlayerStart, PlayerDeathmatchStart, "info_player_deathmatch" ) {
	{ NULL, NULL }
};

/*****************************************************************************/
/*QUAKED info_player_intermission (0.75 0.75 0) (-16 -16 0) (16 16 96)

viewing point in between deathmatch levels

******************************************************************************/

CLASS_DECLARATION( Camera, PlayerIntermission, "info_player_intermission" ) {
	{ NULL, NULL }
};
