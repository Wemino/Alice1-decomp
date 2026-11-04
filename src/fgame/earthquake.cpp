//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Earthquake trigger causes a localized earthquake when triggered.
// The earthquake effect is visible to the user as the shaking of his screen.
//

#include "earthquake.h"

#define EARTHQUAKE_NO_RAMPUP   ( 1 << 0 )
#define EARTHQUAKE_NO_RAMPDOWN ( 1 << 1 )

/*****************************************************************************/
/*QUAKED func_earthquake (0 0.25 0.5) (-8 -8 -8) (8 8 8) NO_RAMPUP NO_RAMPDOWN
 Causes an earthquake
"duration" is the duration of the earthquake.  Default is 0.8 seconds.
"magnitude" severity of the quake.  Default 1.0
******************************************************************************/

Event EV_Earthquake_Deactivate
	(
	"earthquake_deactivate",
	EV_DEFAULT,
	NULL,
	NULL,
	"Stops the earthquake."
	);

Event EV_Earthquake_SetDuration
	(
	"duration",
	EV_DEFAULT,
	"f",
	"duration",
	"Sets the duration of the earthquake."
	);

Event EV_Earthquake_SetMagnitude
	(
	"magnitude",
	EV_DEFAULT,
	"f",
	"theMagnitude",
	"Sets the magnitude of the earthquake."
	);

Event EV_Earthquake_Think
	(
	"_earthquake_think",
	EV_DEFAULT,
	NULL,
	NULL,
	"think function for the earthquake."
	);

CLASS_DECLARATION( Trigger, Earthquake, "func_earthquake" ) {
	{ &EV_Touch, NULL },
	{ &EV_Trigger_Effect, &Earthquake::Activate },
	{ &EV_Earthquake_Deactivate, &Earthquake::Deactivate },
	{ &EV_Earthquake_SetDuration, &Earthquake::SetDuration },
	{ &EV_Earthquake_SetMagnitude, &Earthquake::SetMagnitude },
	{ &EV_Earthquake_Think, &Earthquake::ThinkEvent },
	{ NULL, NULL }
};
Earthquake::Earthquake( void ) {
	// cache in the quake sound
	CacheResource( "snd_earthquake", this );

	if ( LoadingSavegame ) {
		return;
	}

	duration = 0.8f;
	magnitude = 1.0f;
	quakeactive = qfalse;

	// make sure it gets sent to the client
	edict->svflags &= ~SVF_NOCLIENT;
}

void Earthquake::SetDuration( Event *ev ) {
	duration = ev->GetFloat( 1 );
}

void Earthquake::SetMagnitude( Event *ev ) {
	magnitude = ev->GetFloat( 1 );
}

void Earthquake::Activate( Event *ev ) {
	float newtime;

	starttime = level.time;
	newtime = duration + level.time;
	if ( newtime > level.earthquake ) {
		level.earthquake = newtime;
		level.earthquake_magnitude = magnitude;
	}
	quakeactive = qtrue;
	LoopSound( "snd_earthquake", DEFAULT_VOL, LEVEL_WIDE_MIN_DIST );

	PostEvent( EV_Earthquake_Deactivate, duration );
	PostEvent( EV_Earthquake_Think, 0 );
}

void Earthquake::ThinkEvent( Event *ev ) {
	float timedelta;

	if ( !quakeactive ) {
		return;
	}

	timedelta = level.time - starttime;

	// we are in the first half of the earthquake
	if ( timedelta < ( duration * 0.5f ) ) {
		if ( !( spawnflags & EARTHQUAKE_NO_RAMPUP ) ) {
			float rampuptime;

			rampuptime = starttime + ( duration * 0.33f );
			if ( level.time < rampuptime ) {
				float scale;

				scale = ( timedelta ) / ( duration * 0.33f );
				level.earthquake_magnitude = magnitude * scale;
				edict->s.loopSoundVolume = scale;
			} else {
				level.earthquake_magnitude = magnitude;
				edict->s.loopSoundVolume = 1.0f;
			}
		}
	}
	// we are in the second half of the earthquake
	else {
		if ( !( spawnflags & EARTHQUAKE_NO_RAMPDOWN ) ) {
			float rampdowntime;

			rampdowntime = starttime + ( duration * 0.66f );
			if ( level.time > rampdowntime ) {
				float scale;

				scale = 1.0f - ( ( level.time - rampdowntime ) / ( duration * 0.33f ) );
				level.earthquake_magnitude = magnitude * scale;
				edict->s.loopSoundVolume = scale;
			} else {
				level.earthquake_magnitude = magnitude;
				edict->s.loopSoundVolume = 1.0f;
			}
		}
	}

	CancelEventsOfType( EV_Earthquake_Think );
	PostEvent( EV_Earthquake_Think, FRAMETIME );
}

void Earthquake::Deactivate( Event *ev ) {
	quakeactive = qfalse;
	level.earthquake = 0;
	level.earthquake_magnitude = 0;
	StopLoopSound();
	// make sure to stop thinking
	CancelEventsOfType( EV_Earthquake_Think );
}

