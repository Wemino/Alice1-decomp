//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Player functions for the cgame

#include "cg_local.h"

/*

player entities generate a great deal of information from implicit ques
taken from the entityState_t

*/

//=====================================================================

/*
===============
CG_ResetPlayerEntity

A player just came into view or teleported, so reset all animation info
===============
*/
void CG_ResetPlayerEntity( centity_t *cent ) {
	cent->errorTime = -99999; // guarantee no error decay added
	cent->extrapolated = qfalse;

	VectorCopy( cent->currentState.origin, cent->lerpOrigin );
	VectorCopy( cent->lerpOrigin, cent->rawOrigin );

	VectorCopy( cent->currentState.angles, cent->lerpAngles );
	VectorCopy( cent->lerpAngles, cent->rawAngles );

	if ( cent->currentState.number == cg.snap->ps.clientNum ) {
		// initialize the camera position
		VectorCopy( cent->lerpOrigin, cg.currentViewPos );
		// initialize the camera angles
		VectorCopy( cent->lerpAngles, cg.currentViewAngles );
		// setup the lastCameraTime
		cg.lastCameraTime = -1;
		// setup the lerpCameraTime
		cg.lerpCameraTime = 0;
		// clear the cameraView flag
		cg.inCameraView = qfalse;
	}

	// Reset splash info
	cent->splash_still_count = 0;
}

/*
===============
CG_Player
===============
*/
void CG_Player( centity_t *cent ) {
	//CG_PlayerSplash( cent );
}
