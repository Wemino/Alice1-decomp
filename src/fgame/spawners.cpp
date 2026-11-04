//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Various spawning entities

/*****************************************************************************/
/*QUAKED func_spawn(0 0.25 0.5) (-8 -8 -8) (8 8 8)
"modelname" The name of the TIKI file you wish to spawn. (Required)
"spawntargetname" This will be the targetname of the spawned model. (default is null)
"spawntarget" This will be the target of the spawned model. (default is null)
"pickup_thread" passed on to the spawned model
"key"       The item needed to activate this. (default nothing)
"attackmode" Attacking mode of the spawned actor (default 0)
******************************************************************************/

#include "spawners.h"
#include "g_phys.h"
#include "game.h"
#include "worldspawn.h"
#include "g_spawn.h"

Event EV_Spawn_ModelName
	(
	"modelname",
	EV_DEFAULT,
	"s",
	"model_name",
	"Sets the model name for this spawn entity."
	);

Event EV_Spawn_SpawnTargetName
	(
	"spawntargetname",
	EV_DEFAULT,
	"s",
	"spawntargetname",
	"Sets spawn target name for this spawn entity."
	);

Event EV_Spawn_SpawnTarget
	(
	"spawntarget",
	EV_DEFAULT,
	"s",
	"spawntarget",
	"Sets spawn target for this spawn entity."
	);

Event EV_Spawn_AttackMode
	(
	"attackmode",
	EV_DEFAULT,
	"i",
	"attackmode",
	"Sets the attackmode for this spawn entity."
	);

Event EV_Spawn_PickupThread
	(
	"pickup_thread",
	EV_DEFAULT,
	"s",
	"threadName",
	"Sets the pickup thread for the spawned entity."
	);

Event EV_Spawn_AddSpawnItem
	(
	"spawnitem",
	EV_DEFAULT,
	"s",
	"spawn_item_name",
	"Adds this named item to what will be spawned when this spawned entity is killed, if it is an actor."
	);

Event EV_Spawn_SetSpawnChance
	(
	"spawnchance",
	EV_DEFAULT,
	"f",
	"spawn_chance",
	"Sets the chance that this spawned entity will spawn something when killed, if it is an actor."
	);

/*****************************************************************************/
/*QUAKED func_randomspawn(0 0.25 0.5) (-8 -8 -8) (8 8 8) START_OFF
Randomly spawns an entity.  The time between spawns is determined by min_time and max_time
The entity can be turned off and on by triggering it
"modelname"   The name of the TIKI file you wish to spawn. (Required)
"key"         The item needed to activate this. (default nothing)
"min_time" The minimum time between spawns (default 0.2 seconds)
"max_time" The maximum time between spawns (default 1 seconds)
START_OFF - spawn is off by default
******************************************************************************/

Event EV_RandomSpawn_MinTime
	(
	"min_time",
	EV_DEFAULT,
	"f",
	"minTime",
	"Minimum time between random spawns."
	);

Event EV_RandomSpawn_MaxTime
	(
	"max_time",
	EV_DEFAULT,
	"f",
	"maxTime",
	"Maximum time between random spawns."
	);

CLASS_DECLARATION( ScriptSlave, Spawn, "func_spawn" ) {
	{ &EV_Activate, &Spawn::DoSpawn },
	{ &EV_Spawn_ModelName, &Spawn::ModelName },
	{ &EV_Spawn_SpawnTargetName, &Spawn::SpawnTargetName },
	{ &EV_Spawn_AttackMode, &Spawn::AttackMode },
	{ &EV_Spawn_SpawnTarget, &Spawn::SpawnTarget },
	{ &EV_Spawn_PickupThread, &Spawn::SetPickupThread },
	{ &EV_SetAngle, &Spawn::SetAngleEvent },
	{ &EV_Spawn_AddSpawnItem, &Spawn::SetSpawnItem },
	{ &EV_Spawn_SetSpawnChance, &Spawn::SetSpawnChance },
	{ NULL, NULL }
};
void Spawn::SetAngleEvent( Event *ev ) {
	Entity::SetAngleEvent( ev );
}


void Spawn::SetPickupThread( Event *ev ) {
	pickup_thread = ev->GetString( 1 );
}

void Spawn::ModelName( Event *ev ) {
	modelname = ev->GetString( 1 );
	CacheResource( modelname, this );
}

void Spawn::SpawnTargetName( Event *ev ) {
	spawntargetname = ev->GetString( 1 );
}

void Spawn::SpawnTarget( Event *ev ) {
	spawntarget = ev->GetString( 1 );
}

void Spawn::AttackMode( Event *ev ) {
	attackmode = ev->GetInteger( 1 );
}

void Spawn::SetSpawnItem( Event *ev ) {
	spawnitem = ev->GetString( 1 );
}

void Spawn::SetSpawnChance( Event *ev ) {
	spawnchance = ev->GetFloat( 1 );
}

Spawn::Spawn() {
	setSolidType( SOLID_NOT );
	setMoveType( MOVETYPE_NONE );
	hideModel();

	spawnchance = 0;
	attackmode = 0;
}

void Spawn::SetArgs( SpawnArgs &args ) {
	args.setArg( "origin", va( "%f %f %f", origin[0], origin[1], origin[2] ) );
	args.setArg( "angle", va( "%f", angles[1] ) );
	args.setArg( "angles", va( "%f %f %f", angles[0], angles[1], angles[2] ) );
	args.setArg( "model", modelname.c_str() );
	args.setArg( "attackmode", va( "%i", attackmode ) );
	args.setArg( "scale", va( "%f", edict->s.scale ) );
	if ( spawntargetname.length() ) {
		args.setArg( "targetname", spawntargetname.c_str() );
	}
	if ( spawntarget.length() ) {
		args.setArg( "target", spawntarget.c_str() );
	}
	if ( pickup_thread.length() ) {
		args.setArg( "pickup_thread", pickup_thread.c_str() );
	}
	if ( spawnitem.length() ) {
		args.setArg( "spawnitem", spawnitem.c_str() );
		args.setArg( "spawnchance", va( "%f", spawnchance ) );
	}
}

void Spawn::DoSpawn( Event *ev ) {
	Entity   *spawn;
	SpawnArgs args;

	if ( !modelname.length() ) {
		warning( "Spawn", "modelname not set" );
	}

	SetArgs( args );

	spawn = args.Spawn();

	if ( spawn ) {
		// make sure spawned entity starts falling if necessary
		spawn->velocity = "0 0 -1";

		Event *e = new Event( EV_Anim );
		e->AddString( "idle" );
		spawn->PostEvent( e, EV_SPAWNARG );

		if ( g_debugtargets->integer ) {
			G_DebugTargets( spawn, "Spawn::DoSpawn" );
		}
	}
}

extern Event EV_RandomSpawn_Think;

RandomSpawn::RandomSpawn() {
	min_time = 0.2f;
	max_time = 1.0f;
	if ( !LoadingSavegame && !( spawnflags & 1 ) ) {
		PostEvent( EV_RandomSpawn_Think, min_time + ( G_Random( max_time - min_time ) ) );
	}
}

void RandomSpawn::MinTime( Event *ev ) {
	min_time = ev->GetFloat( 1 );
}

void RandomSpawn::MaxTime( Event *ev ) {
	max_time = ev->GetFloat( 1 );
}

void RandomSpawn::ToggleSpawn( Event *ev ) {
	if ( EventPending( EV_RandomSpawn_Think ) ) {
		// if currently on, turn it off
		CancelEventsOfType( EV_RandomSpawn_Think );
	} else {
		Think( NULL );
	}
}

SafeSpawn::SafeSpawn() {
	VectorSet( spawn_mins, -32, -32, 0 );
	VectorSet( spawn_maxs, 32, 32, 80 );
	altitude_check = 64;
}

void SafeSpawn::Archive( Archiver &arc ) {
	Spawn::Archive( arc );

	arc.ArchiveVec3( spawn_mins );
	arc.ArchiveVec3( spawn_maxs );
	arc.ArchiveInteger( &altitude_check );
}

void SafeSpawn::ModelName( str name ) {
	modelname = name;
}

Event EV_RandomSpawn_Think
	(
	"_randomspawn_think",
	EV_DEFAULT,
	NULL,
	NULL,
	"The function that actually spawns things in."
	);

CLASS_DECLARATION( Spawn, RandomSpawn, "func_randomspawn" ) {
	{ &EV_Activate, &RandomSpawn::ToggleSpawn },
	{ &EV_RandomSpawn_MinTime, &RandomSpawn::MinTime },
	{ &EV_RandomSpawn_MaxTime, &RandomSpawn::MaxTime },
	{ &EV_RandomSpawn_Think, &RandomSpawn::Think },
	{ NULL, NULL }
};
void RandomSpawn::Think( Event *ev ) {
	CancelEventsOfType( EV_RandomSpawn_Think );

	//
	// spawn our entity
	//
	DoSpawn( NULL );

	//
	// post the next time
	//
	PostEvent( EV_RandomSpawn_Think, min_time + ( G_Random( max_time - min_time ) ) );
}

void ReSpawn::DoSpawn( Event *ev ) {
	Entity   *spawn;
	SpawnArgs args;

	SetArgs( args );

	// This will trigger the func_respawn when the thing dies
	args.setArg( "targetname", TargetName() );
	args.setArg( "target", TargetName() );

	spawn = args.Spawn();
	if ( spawn ) {
		// make sure spawned entity starts falling if necessary
		spawn->velocity = "0 0 -1";
	}
}

Entity *SafeSpawn::ReturnSpawn( Event *ev ) {
	Entity   *spawn;
	SpawnArgs args;

	if ( !modelname.length() ) {
		warning( "Spawn", "modelname not set" );
	}

	if ( !CheckSpawnPoint() ) {
		return NULL;
	}

	args.setArg( "origin", va( "%f %f %f", origin[0], origin[1], origin[2] ) );
	args.setArg( "angle", va( "%f", angles[1] ) );
	args.setArg( "model", modelname.c_str() );
	args.setArg( "targetname", spawntargetname.c_str() );
	args.setArg( "attackmode", va( "%i", attackmode ) );

	spawn = args.Spawn();
	if ( spawn ) {
		spawn->velocity = "0 0 -1";
		spawn->setSize( spawn_mins, spawn_maxs );
	}

	return spawn;
}

void SafeSpawn::DoSpawn( Event *ev ) {
	Entity   *spawn;
	SpawnArgs args;

	if ( !modelname.length() ) {
		warning( "Spawn", "modelname not set" );
	}

	if ( CheckSpawnPoint() ) {
		args.setArg( "origin", va( "%f %f %f", origin[0], origin[1], origin[2] ) );
		args.setArg( "angle", va( "%f", angles[1] ) );
		args.setArg( "model", modelname.c_str() );
		args.setArg( "targetname", spawntargetname.c_str() );
		args.setArg( "attackmode", va( "%i", attackmode ) );

		spawn = args.Spawn();
		if ( spawn ) {
			spawn->velocity = "0 0 -1";
			spawn->setSize( spawn_mins, spawn_maxs );
		}
	}
}

void SpawnOutOfSight::DoSpawn( Event *ev ) {
	int        i;
	Entity    *ent;
	gentity_t *ed;
	trace_t    trace;
	qboolean   seen = qfalse;

	// Check to see if I can see any players before spawning
	for ( i = 0; i < game.maxclients; i++ ) {
		ed = &g_entities[i];
		if ( !ed->inuse || !ed->entity ) {
			continue;
		}

		ent = ed->entity;
		if ( ( ent->health < 0 ) || ( ent->flags & FL_NOTARGET ) ) {
			continue;
		}

		trace = G_Trace( origin, vec_zero, vec_zero, ent->centroid, this, MASK_OPAQUE, qfalse, "SpawnOutOfSight::DoSpawn" );
		if ( trace.fraction == 1.0 ) {
			seen = qtrue;
			break;
		}
	}

	if ( seen ) {
		return;
	}

	Spawn::DoSpawn( ev );
}

void SpawnChain::DoSpawn( Event *ev ) {
	int         i;
	Entity     *ent;
	gentity_t  *ed;
	trace_t     trace;
	qboolean    seen = qfalse;
	const char *name;
	Event      *event;

	// Check to see if this can see any players before spawning
	for ( i = 0; i < game.maxclients; i++ ) {
		ed = &g_entities[i];
		if ( !ed->inuse || !ed->entity ) {
			continue;
		}

		ent = ed->entity;
		if ( ( ent->health < 0 ) || ( ent->flags & FL_NOTARGET ) ) {
			continue;
		}

		trace = G_Trace( origin, vec_zero, vec_zero, ent->centroid, this, MASK_OPAQUE, qfalse, "SpawnChain::DoSpawn" );
		if ( trace.fraction == 1.0 ) {
			seen = qtrue;
			break;
		}
	}

	// Couldn't spawn anything, so activate targets
	if ( seen ) {
		name = Target();
		if ( name && strcmp( name, "" ) ) {
			ent = NULL;
			do {
				ent = G_FindTarget( ent, name );
				if ( !ent ) {
					break;
				}

				event = new Event( EV_Activate );
				event->AddEntity( world );
				ent->PostEvent( event, 0 );
			} while ( 1 );
		}

		return;
	}

	Spawn::DoSpawn( ev );
}


/*****************************************************************************/
/*QUAKED func_respawn(0 0.25 0.5) (-8 -8 -8) (8 8 8)
When the thing that is spawned is killed, this func_respawn will get
triggered.
"modelname"   The name of the TIKI file you wish to spawn. (Required)
"key"         The item needed to activate this. (default nothing)
******************************************************************************/

CLASS_DECLARATION( Spawn, ReSpawn, "func_respawn" ) {
	{ NULL, NULL }
};

/*****************************************************************************/
/*QUAKED func_spawnoutofsight(0 0.25 0.5) (-8 -8 -8) (8 8 8)
Will only spawn something out of sight of its targets.
"modelname"   The name of the TIKI file you wish to spawn. (Required)
"spawntargetname" This will be the targetname of the spawned model. (default is null)
"spawntarget" This will be the target of the spawned model. (default is null)
"key"         The item needed to activate this. (default nothing)
******************************************************************************/

CLASS_DECLARATION( Spawn, SpawnOutOfSight, "func_spawnoutofsight" ) {
	{ NULL, NULL }
};

/*****************************************************************************/
/*QUAKED func_spawnchain(0 0.25 0.5) (-8 -8 -8) (8 8 8)
Tries to spawn something out of the sight of players.  If it fails, it will
trigger its targets.
"modelname"   The name of the TIKI file you wish to spawn. (Required)
"spawntargetname" This will be the targetname of the spawned model. (default is null)
"spawntarget" This will be the target of the spawned model. (default is null)
"key"         The item needed to activate this. (default nothing)
******************************************************************************/

CLASS_DECLARATION( Spawn, SpawnChain, "func_spawnchain" ) {
	{ NULL, NULL }
};

CLASS_DECLARATION( Spawn, SafeSpawn, "func_safespawn" ) {
	{ NULL, NULL }
};
void SafeSpawn::ModelName( const char *name ) {
	modelname = name;
}

void SafeSpawn::SpawnTargetName( const char *name ) {
	spawntargetname = name;
}

void SafeSpawn::SetSpawnAngles( Vector ang ) {
	angles = ang;
}

void SafeSpawn::SetSpawnPoint( Vector pos ) {
	origin = pos;
}

void SafeSpawn::SetAltitudeCheck( int value ) {
	altitude_check = value;
}

qboolean SafeSpawn::CheckSpawnPoint( void ) {
	trace_t trace;
	vec3_t  start;
	vec3_t  end;
	float   fraction;

	VectorCopy( origin, start );

	if ( !Q_stricmp( modelname.c_str(), "fx_icewall.tik" ) ) {
		spawn_mins[1] = spawn_mins[0] = -16;
		spawn_maxs[1] = spawn_maxs[0] = 16;
	}

	trace = G_Trace( start, spawn_mins, spawn_maxs, start, edict, MASK_MONSTERSOLID, qfalse, "SafeSpawn spawnpoint check" );
	if ( trace.allsolid || trace.startsolid || ( trace.fraction < 1.0f ) ) {
		return qfalse;
	}

	if ( altitude_check ) {
		end[0] = start[0];
		end[1] = start[1];
		end[2] = start[2] - altitude_check;

		trace = G_Trace( start, spawn_mins, spawn_maxs, end, edict, MASK_WATER, qfalse, "SafeSpawn spawnpoint check #2" );
		fraction = trace.fraction;

		trace = G_Trace( start, spawn_mins, spawn_maxs, end, edict, MASK_MONSTERSOLID, qfalse, "SafeSpawn spawnpoint check #3" );
		if ( fraction < trace.fraction || trace.fraction == 1.0f ) {
			return qfalse;
		}
	}

	return qtrue;
}

