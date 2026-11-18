//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Environment based triggers.
//

#include "g_local.h"
#include "entity.h"
#include "trigger.h"
#include "scriptmaster.h"
#include "worldspawn.h"
#include "misc.h"
#include "specialfx.h"
#include "sentient.h"
#include "item.h"
#include "player.h"
#include "camera.h"
#include "actor.h"
#include "g_utils.h"
#include "weaputils.h"
#include "g_spawn.h"

Event EV_Trigger_ActivateTargets
	(
	"activatetrigger",
	EV_DEFAULT,
	"e",
	"triggering_entity",
	"Activates all of the targets for this trigger."
	);

Event EV_Trigger_SetWait
	(
	"wait",
	EV_DEFAULT,
	"f",
	"wait_time",
	"Set the wait time (time bewteen triggerings) for this trigger"
	);

Event EV_Trigger_SetDelay
	(
	"delay",
	EV_DEFAULT,
	"f",
	"delay_time",
	"Set the delay time (time between triggering and firing) for this trigger"
	);

Event EV_Trigger_SetCount
	(
	"cnt",
	EV_DEFAULT,
	"i",
	"count",
	"Set the amount of times this trigger can be triggered"
	);

Event EV_Trigger_SetMessage
	(
	"message",
	EV_DEFAULT,
	"s",
	"message",
	"Set a message to be displayed when this trigger is activated"
	);

Event EV_Trigger_SetNoise
	(
	"noise",
	EV_DEFAULT,
	"s",
	"sound",
	"Set the sound to play when this trigger is activated"
	);

Event EV_Trigger_SetSound
	(
	"sound",
	EV_DEFAULT,
	"s",
	"sound",
	"Set the sound to play when this trigger is activated"
	);

Event EV_Trigger_SetThread
	(
	"thread",
	EV_DEFAULT,
	"s",
	"thread",
	"Set the thread to execute when this trigger is activated"
	);

Event EV_Trigger_Effect
	(
	"triggereffect",
	EV_DEFAULT,
	"e",
	"triggering_entity",
	"Send event to owner of trigger."
	);

Event EV_Trigger_Effect_Alt
	(
	"triggereffectalt",
	EV_DEFAULT,
	"e",
	"triggering_entity",
	"Send event to owner of trigger.  This event is only triggered when using a trigger\nas a multi-faceted edge trigger."
	);

Event EV_Trigger_StartThread
	(
	"triggerthread",
	EV_DEFAULT,
	NULL,
	NULL,
	"Start the trigger thread."
	);

Event EV_Trigger_SetKey
	(
	"key",
	EV_DEFAULT,
	"s",
	"key",
	"Set the object needed by the sentient to activate this trigger"
	);

Event EV_Trigger_SetTriggerable
	(
	"triggerable",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turn this trigger back on"
	);

Event EV_Trigger_SetNotTriggerable
	(
	"nottriggerable",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turn this trigger off"
	);

Event EV_Trigger_SetMultiFaceted
	(
	"multifaceted",
	EV_DEFAULT,
	"i",
	"facetDirection",
	"Make this trigger multifaceted.  If facet is 1, than trigger is North/South oriented.\nIf facet is 2 than trigger is East/West oriented. If facet is 3 than trigger is Up/Down oriented."
	);

Event EV_Trigger_SetEdgeTriggered
	(
	"edgetriggered",
	EV_DEFAULT,
	"b",
	"newEdgeTriggered",
	"If true, trigger will only trigger when object enters trigger, not when it is inside it."
	);

Event EV_Trigger_SetTriggerCone
	(
	"cone",
	EV_DEFAULT,
	"f",
	"newTriggerCone",
	"Sets the cone in which directed triggers will trigger."
	);


#define MULTI_ACTIVATE	1
#define INVISIBLE			2

#define VISIBLE			1

CLASS_DECLARATION( Animate, Trigger, "trigger_multiple" ) {
	{ &EV_Trigger_SetWait, &Trigger::EventSetWait },
	{ &EV_Trigger_SetDelay, &Trigger::EventSetDelay },
	{ &EV_Trigger_SetCount, &Trigger::EventSetCount },
	{ &EV_Trigger_SetMessage, &Trigger::EventSetMessage },
	{ &EV_Trigger_SetNoise, &Trigger::EventSetNoise },
	{ &EV_Trigger_SetSound, &Trigger::EventSetNoise },
	{ &EV_Trigger_SetThread, &Trigger::EventSetThread },
	{ &EV_SetHealth, &Trigger::EventSetHealth },
	{ &EV_Touch, &Trigger::TriggerStuff },
	{ &EV_Killed, &Trigger::TriggerStuff },
	{ &EV_Activate, &Trigger::TriggerStuff },
	{ &EV_Trigger_ActivateTargets, &Trigger::ActivateTargets },
	{ &EV_Trigger_SetKey, &Trigger::EventSetKey },
	{ &EV_Trigger_StartThread, &Trigger::StartThread },
	{ &EV_Model, &Trigger::SetModelEvent },
	{ &EV_SetAngle, &Trigger::SetTriggerDir },
	{ &EV_Trigger_SetTriggerable, &Trigger::SetTriggerable },
	{ &EV_Trigger_SetNotTriggerable, &Trigger::SetNotTriggerable },
	{ &EV_Trigger_SetMultiFaceted, &Trigger::SetMultiFaceted },
	{ &EV_Trigger_SetEdgeTriggered, &Trigger::SetEdgeTriggered },
	{ &EV_Trigger_SetTriggerCone, &Trigger::SetTriggerCone },
	{ NULL, NULL }
};
Trigger::Trigger() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	triggerActivated = qfalse;
	activator = NULL;
	trigger_time = (float)0;

	setMoveType( MOVETYPE_NONE );
	setSolidType( SOLID_TRIGGER );

	setContents( 0 );
	//edict->contents = CONTENTS_TRIGGER;		// replaces the -1 from gi.SetBrushModel
	edict->svflags |= SVF_NOCLIENT;

	delay = 0;
	wait = 0.2;
	health = 0;
	max_health = 0;
	triggerCone = cos( DEG2RAD( 60 ) );

	useTriggerDir = qfalse;
	triggerDir = G_GetMovedir( 0 );

	triggerable = qtrue;
	removable = qtrue;

	trigger_time = (float)0;
	// normal trigger to begin with
	multiFaceted = 0;
	// normally, not edge triggered
	edgeTriggered = qfalse;

	count = -1;

	//noise = "environment/switch/switch2.wav";
	noise = "";

	respondto = spawnflags ^ TRIGGER_PLAYERS;
}

Trigger::~Trigger() {
}

void Trigger::SetTriggerDir( float angle ) {
	triggerDirYaw = angle;
	triggerDir = G_GetMovedir( angle );
	useTriggerDir = qtrue;
}

Vector Trigger::GetTriggerDir( void ) {
	return triggerDir;
}

void Trigger::SetTriggerCone( Event *ev ) {
	triggerCone = cos( DEG2RAD( ev->GetFloat( 1 ) ) );
}

qboolean Trigger::UsingTriggerDir( void ) {
	return useTriggerDir;
}

void Trigger::SetTriggerDir( Event *ev ) {
	SetTriggerDir( ev->GetFloat( 1 ) );
}

void Trigger::SetModelEvent( Event *ev ) {
	Animate::SetModelEvent( ev );
	setContents( 0 );
	//edict->contents = CONTENTS_TRIGGER;		// replaces the -1 from gi.SetBrushModel
	edict->svflags |= SVF_NOCLIENT;
	link();
}

void Trigger::StartThread( Event *ev ) {
	if ( thread.length() ) {
		if ( !ExecuteThread( thread, qtrue ) ) {
			warning( "StartThread", "Null game script" );
		}
	}
}

qboolean Trigger::respondTo( Entity *other ) {
	return (qboolean)( ( ( respondto & TRIGGER_PLAYERS ) && other->isClient() ) ||
		( ( respondto & TRIGGER_MONSTERS ) && other->isSubclassOf( Actor ) ) ||
		( ( respondto & TRIGGER_PROJECTILES ) && other->isSubclassOf( Projectile ) ) );
}

Entity *Trigger::getActivator( Entity *other ) {
	return other;
}

void Trigger::TriggerStuff( Event *ev ) {
	Entity *other;
	Entity *activator;
	Event  *event;
	int     whatToTrigger;

	// if trigger is shut off return immediately
	if ( !triggerable ) {
		return;
	}

	// Don't bother with testing anything if we can't trigger yet
	if ( ( level.time < trigger_time ) || ( trigger_time == -1 ) ) {
		// if we are edgeTriggered, we reset our time until we leave the trigger
		if ( edgeTriggered && trigger_time != -1 ) {
			trigger_time = level.time + wait;
		}
		return;
	}

	health = max_health;
	if ( health && ( (int)*ev != (int)EV_Killed ) && ( (int)*ev != (int)EV_Activate ) ) {
		// if health is set, we only respond to killed and activate messages
		return;
	}

	if ( ( spawnflags & 32 ) && health && ( (int)*ev == (int)EV_Killed ) && ( ev->GetInteger( 4 ) == MOD_BLUNDERBUSS ) ) {
		health = max_health;
		deadflag = DEAD_NO;
		return;
	}

	other = ev->GetEntity( 1 );
	if ( !other ) {
		gi.DPrintf( "ERROR:  TriggerStuff with no 'other'\n" );
		return;
	}

	assert( other != this );

	// Always respond to activate messages from the world since they're probably from
	// the "trigger" command
	if ( !respondTo( other ) && !( ( other == world ) && ( (int)*ev == (int)EV_Activate ) ) &&
		!other->isSubclassOf( Camera ) ) {
		return;
	}

	//
	// if we setup an angle for this trigger, only trigger if other is within ~60 degrees of the triggers origin
	// only test for this case if we were touched, activating or killed should never go through this code
	//
	if ( useTriggerDir && ( (int)*ev == (int)EV_Touch ) ) {
		Vector norm;
		float  dot;

		norm = origin - other->origin;
		norm.normalize();
		dot = norm * triggerDir;
		if ( dot < triggerCone ) {
			// don't retrigger for at least a second
			trigger_time = level.time + 1;
			return;
		}
	}

	activator = getActivator( other );

	if ( key.length() ) {
		if ( !activator->isSubclassOf( Sentient ) ) {
			return;
		}
		if ( !( ( (Sentient *)activator )->HasItem( key.c_str() ) ) ) {
			qboolean  setModel;
			Item     *item;
			ClassDef *cls;
			str       dialog;

			trigger_time = level.time + 1;

			cls = FindClass( key.c_str(), &setModel );
			if ( cls && checkInheritance( "Item", cls->classname ) ) {
				item = (Item *)cls->newInstance();
				if ( setModel ) {
					item->setModel( key.c_str() );
				}
				item->CancelEventsOfType( EV_Item_DropToFloor );
				item->CancelEventsOfType( EV_Remove );
				item->ProcessPendingEvents();
				dialog = item->GetDialogNeeded();
				if ( dialog.length() > 1 ) {
					activator->Sound( dialog );
				}
				delete item;
			} else {
				gi.DPrintf( "No item named '%s'\n", key.c_str() );
			}
			return;
		}
	}

	if ( multiFaceted ) {
		Vector delta;

		delta = other->origin - origin;
		switch ( multiFaceted ) {
		case 1:
			if ( delta[1] > 0 ) {
				whatToTrigger = 0;
			} else {
				whatToTrigger = 1;
			}
			break;
		case 2:
			if ( delta[0] > 0 ) {
				whatToTrigger = 0;
			} else {
				whatToTrigger = 1;
			}
			break;
		case 3:
		default:
			if ( delta[2] > 0 ) {
				whatToTrigger = 0;
			} else {
				whatToTrigger = 1;
			}
			break;
		}
	} else {
		whatToTrigger = 0;
	}

	trigger_time = level.time + wait;

	if ( !whatToTrigger ) {
		event = new Event( EV_Trigger_Effect );
		event->AddEntity( activator );
		PostEvent( event, delay );
	} else {
		event = new Event( EV_Trigger_Effect_Alt );
		event->AddEntity( activator );
		PostEvent( event, delay );
	}

	event = new Event( EV_Trigger_ActivateTargets );
	event->AddEntity( activator );
	PostEvent( event, delay );

	if ( thread.length() ) {
		// don't trigger the thread if we were triggered by the world touching us
		if ( ( activator != world ) || ( ev->GetSource() != EV_FROM_CODE ) ) {
			event = new Event( EV_Trigger_StartThread );
			if ( activator ) {
				event->AddEntity( activator );
			}
			PostEvent( event, delay );
		}
	}

	if ( count > -1 ) {
		count--;
		if ( count < 1 ) {
			//
			// Don't allow it to trigger anymore
			//
			trigger_time = -1;

			//
			// Make sure we wait until we're done triggering things before removing
			//
			if ( removable ) {
				PostEvent( EV_Remove, delay + FRAMETIME );
			}
		}
	}
}

//
//==============================
// ActivateTargets
//
// "other" should be set to the entity that initiated the firing.
//
// Centerprints any message to the activator.
//
// Removes all entities with a targetname that match killtarget,
// so some events can remove other triggers.
//
// Search in targetname of all entities that match target
// and send EVENT_ACTIVATE to there event handler
//==============================
//
void Trigger::ActivateTargets( Event *ev ) {
	Entity     *other;
	Entity     *ent;
	Event      *event;
	const char *name;

	other = ev->GetEntity( 1 );

	if ( !other )
		other = world;

	if ( triggerActivated ) {
		//
		// Entity triggered itself.  Prevent an infinite loop
		//
		ev->Error( "Entity targeting itself--Targetname '%s'", TargetName() );
		return;
	}

	triggerActivated = qtrue;
	activator = other;

	//
	// print the message
	//
	if ( message.length() && other && ( other->isClient() || other->isSubclassOf( Camera ) ) ) {
		// HACK HACK HACK
		// if it is a camera, pass in default player
		if ( !other->isClient() ) {
			gi.centerprintf( &g_entities[0], "%s", message.c_str() );
		} else {
			gi.centerprintf( other->edict, "%s", message.c_str() );
		}
		if ( Noise().length() ) {
			other->Sound( noise.c_str(), CHAN_VOICE );
		}
	}

	//
	// kill the killtargets
	//
	name = KillTarget();
	if ( name && strcmp( name, "" ) ) {
		ent = NULL;
		do {
			ent = G_FindTarget( ent, name );
			if ( !ent ) {
				break;
			}
			ent->PostEvent( EV_Remove, 0 );
		} while ( 1 );
	}

	//
	// fire targets
	//
	name = Target();
	if ( name && strcmp( name, "" ) ) {
		ent = NULL;
		do {
			ent = G_FindTarget( ent, name );
			if ( !ent ) {
				break;
			}

			event = new Event( EV_Activate );
			event->AddEntity( other );
			ent->ProcessEvent( event );
		} while ( 1 );
	}

	triggerActivated = qfalse;
}

void Trigger::EventSetWait( Event *ev ) {
	wait = ev->GetFloat( 1 );
}

void Trigger::EventSetDelay( Event *ev ) {
	delay = ev->GetFloat( 1 );
}

void Trigger::EventSetKey( Event *ev ) {
	key = ev->GetString( 1 );
}

void Trigger::EventSetThread( Event *ev ) {
	thread = ev->GetString( 1 );
}

void Trigger::EventSetHealth( Event *ev ) {
	health = ev->GetFloat( 1 );
	max_health = health;
	if ( health ) {
		takedamage = DAMAGE_YES;
		setSolidType( SOLID_BBOX );
	} else {
		setMoveType( MOVETYPE_NONE );
		setSolidType( SOLID_TRIGGER );
	}
}

void Trigger::EventSetCount( Event *ev ) {
	count = ev->GetInteger( 1 );
}

void Trigger::EventSetMessage( Event *ev ) {
	SetMessage( ev->GetString( 1 ) );
}

void Trigger::SetMessage( const char *text ) {
	if ( text ) {
		message = str( text );
	} else {
		message = "";
	}
}

str &Trigger::Message( void ) {
	return message;
}

void Trigger::EventSetNoise( Event *ev ) {
	SetNoise( ev->GetString( 1 ) );
}

void Trigger::SetNoise( const char *text ) {
	if ( text ) {
		noise = str( text );
		//
		// cache in the sound
		//
		CacheResource( noise.c_str(), this );
	}
}

str &Trigger::Noise( void ) {
	return noise;
}

void Trigger::SetMultiFaceted( int newFacet ) {
	multiFaceted = newFacet;
}

void Trigger::SetEdgeTriggered( qboolean newEdge ) {
	edgeTriggered = newEdge;
}

int Trigger::GetMultiFaceted( void ) {
	return multiFaceted;
}

qboolean Trigger::GetEdgeTriggered( void ) {
	return edgeTriggered;
}

void Trigger::SetMultiFaceted( Event *ev ) {
	SetMultiFaceted( ev->GetInteger( 1 ) );
}

void Trigger::SetEdgeTriggered( Event *ev ) {
	SetEdgeTriggered( (qboolean)ev->GetBoolean( 1 ) );
}

void Trigger::SetTriggerable( Event *ev ) {
	triggerable = qtrue;
}

void Trigger::SetNotTriggerable( Event *ev ) {
	triggerable = qfalse;
}


CLASS_DECLARATION( Trigger, TouchField, NULL ) {
	{ &EV_Trigger_Effect, &TouchField::SendEvent },
	{ NULL, NULL }
};
TouchField::TouchField() {
	ontouch = NULL;
}

void TouchField::Setup( Entity *ownerentity, Event &touchevent, Vector min, Vector max, int respondto ) {
	assert( ownerentity );
	if ( !ownerentity ) {
		error( "Setup", "Null owner" );
	}

	owner = ownerentity;
	if ( ontouch ) {
		delete ontouch;
	}
	ontouch = new Event( touchevent );
	setSize( min, max );

	setContents( 0 );
	setSolidType( SOLID_TRIGGER );
	link();

	this->respondto = respondto;
}

void TouchField::SendEvent( Event *ev ) {
	Event *event;

	// Check if our owner is still around
	if ( owner ) {
		event = new Event( ontouch );
		event->AddEntity( ev->GetEntity( 1 ) );
		owner->PostEvent( event, delay );
	} else {
		// Our owner is gone!  The bastard didn't delete us!
		// Guess we're no longer needed, so remove ourself.
		PostEvent( EV_Remove, 0 );
	}
}


/*****************************************************************************/
/*QUAKED trigger_once (1 0 0) ? NOTOUCH x NOT_PLAYERS MONSTERS PROJECTILES

Variable sized trigger. Triggers once, then removes itself.
You must set the key "target" to the name of another object in the
level that has a matching

If "health" is set, the trigger must be killed to activate it.
If "delay" is set, the trigger waits some time after activating before firing.

"targetname".  If "health" is set, the trigger must be killed to activate.

"thread" name of thread to trigger.  This can be in a different script file as well\
by using the '::' notation.

if "killtarget" is set, any objects that have a matching "target" will be
removed when the trigger is fired.

if "angle" is set, the trigger will only fire when someone is facing the
direction of the angle.
"cone" the cone in which a directed trigger can be triggered (default 60 degrees)

"key" The item needed to activate this. (default nothing)

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOTOUCH is set, trigger will not respond to touch
If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters
If PROJECTILES is set, the trigger will respond to projectiles (rockets, grenades, etc.)

set "message" to text string

******************************************************************************/

CLASS_DECLARATION( Trigger, TriggerOnce, "trigger_once" ) {
	{ NULL, NULL }
};
TriggerOnce::TriggerOnce() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	//
	// no matter what, we only trigger once
	//
	count = 1;
	respondto = spawnflags ^ TRIGGER_PLAYERS;

	//
	// if it's not supposed to be touchable, clear the trigger
	//
	if ( spawnflags & 1 ) {
		setSolidType( SOLID_NOT );
	}
}


/*****************************************************************************/
/*QUAKED trigger_relay (1 0 0) (-8 -8 -8) (8 8 8) x x NOT_PLAYERS MONSTERS PROJECTILES

This fixed size trigger cannot be touched, it can only be fired by other events.
It can contain killtargets, targets, delays, and messages.

If NOT_PLAYERS is set, the trigger does not respond to events triggered by players
If MONSTERS is set, the trigger will respond to events triggered by monsters
If PROJECTILES is set, the trigger will respond to events triggered by projectiles (rockets, grenades, etc.)

******************************************************************************/

CLASS_DECLARATION( Trigger, TriggerRelay, "trigger_relay" ) {
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
TriggerRelay::TriggerRelay() {
	setSolidType( SOLID_NOT );
}


/*****************************************************************************/
/*QUAKED trigger_secret (1 0 0) ? NOTOUCH x NOT_PLAYERS MONSTERS PROJECTILES
Secret counter trigger.  Automatically sets and increments script variables \
level.total_secrets and level.found_secrets.

set "message" to text string

"key" The item needed to activate this. (default nothing)

if "angle" is set, the trigger will only fire when someone is facing the
direction of the angle.
"cone" the cone in which a directed trigger can be triggered (default 60 degrees)

"thread" name of thread to trigger.  This can be in a different script file as well \
by using the '::' notation.  (defaults to "global/universal_script.scr::secret")

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOTOUCH is set, trigger will not respond to touch
If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters
If PROJECTILES is set, the trigger will respond to projectiles (rockets, grenades, etc.)

******************************************************************************/

CLASS_DECLARATION( TriggerOnce, TriggerSecret, "trigger_secret" ) {
	{ &EV_Trigger_Effect, &TriggerSecret::FoundSecret },
	{ NULL, NULL }
};
TriggerSecret::TriggerSecret() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	level.total_secrets++;
	respondto = spawnflags ^ TRIGGER_PLAYERS;

	// set the thread to trigger when secrets are found
	thread = "global/universal_script.scr::secret";
}

void TriggerSecret::FoundSecret( Event *ev ) {
	//
	// anything that causes the trigger to fire increments the number
	// of secrets found.  This way, if the level designer triggers the
	// secret from the script, the player still gets credit for finding
	// it.  This is to prevent a secret from becoming undiscoverable.
	//
	level.found_secrets++;
}


/*****************************************************************************/
/*QUAKED trigger_push (1 0 0) ? x x NOT_PLAYERS NOT_MONSTERS NOT_PROJECTILES

Pushes entities as if they were caught in a heavy wind.

"speed" indicates the rate that entities are pushed (default 1000).

"angle" indicates the direction the wind is blowing (-1 is up, -2 is down)

"key" The item needed to activate this. (default nothing)

"target" if target is set, then a velocity will be calculated based on speed

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not push players
If NOT_MONSTERS is set, the trigger will not push monsters
If NOT_PROJECTILES is set, the trigger will not push projectiles (rockets, grenades, etc.)

******************************************************************************/

Event EV_TriggerPush_SetPushSpeed
	(
	"speed",
	EV_DEFAULT,
	"f",
	"speed",
	"Set the push speed of the TriggerPush"
	);

Event EV_TriggerPush_Setup
	(
	"_pushsetup",
	EV_DEFAULT,
	NULL,
	NULL,
	"Setup the imparted velocity for later usage."
	);

CLASS_DECLARATION( Trigger, TriggerPush, "trigger_push" ) {
	{ &EV_Trigger_Effect, &TriggerPush::Push },
	{ &EV_SetAngle, &TriggerPush::SetPushDir },
	{ &EV_TriggerPush_Setup, &TriggerPush::SetupPush },
	{ &EV_TriggerPush_SetPushSpeed, &TriggerPush::SetPushSpeed },
	{ NULL, NULL }
};
void TriggerPush::SetupPush( Event *ev ) {
	Entity *ent;
	float   height;
	float   gravity;
	float   time;
	float   forward;
	float   dist;

	if ( Target()[0] ) {
		ent = G_FindTarget( NULL, Target() );
		if ( ent ) {
			height = ent->origin.z - origin.z;
			gravity = sv_gravity->value;
			time = sqrt( height / ( .5 * gravity ) );
			if ( !time ) {
				gi.DPrintf( "ERROR: Bad Trigger_Push target '%d'", ent->entnum );
				return;
			}

			VectorSubtract( ent->origin, origin, triggerDir );
			triggerDir.z = 0;
			dist = VectorNormalize( triggerDir );

			forward = dist / time;
			VectorScale( triggerDir, forward, triggerDir );

			triggerDir.z = time * gravity;
		}
	}
}

void TriggerPush::Push( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );
	if ( other ) {
		if ( target.length() ) {
			other->velocity = triggerDir;
		} else {
			float dot;

			// find out how much velocity we have in this direction
			dot = triggerDir * other->velocity;
			// subtract it out and add in our velocity
			dot = speed - dot;
			other->velocity += triggerDir * dot;
		}

		other->VelocityModified();
	}
}

void TriggerPush::SetPushDir( Event *ev ) {
	float angle;

	angle = ev->GetFloat( 1 );
	// this is used, since we won't need elsewhere
	triggerDir = G_GetMovedir( angle );
}

void TriggerPush::SetPushSpeed( Event *ev ) {
	speed = ev->GetFloat( 1 );
}

TriggerPush::TriggerPush() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	speed = 1000;
	respondto = spawnflags ^ ( TRIGGER_PLAYERS | TRIGGER_MONSTERS | TRIGGER_PROJECTILES );
	PostEvent( EV_TriggerPush_Setup, EV_POSTSPAWN );
}


/*****************************************************************************/
/*QUAKED trigger_pushany (1 0 0) ? x x NOT_PLAYERS NOT_MONSTERS NOT_PROJECTILES

Pushes entities as if they were caught in a heavy wind.

"speed" indicates the rate that entities are pushed (default 1000).
"angles" indicates the direction of the push
"key" The item needed to activate this. (default nothing)
"target" if target is set, then a velocity will be calculated based on speed

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not push players
If NOT_MONSTERS is set, the trigger will not push monsters
If NOT_PROJECTILES is set, the trigger will not push projectiles (rockets, grenades, etc.)

******************************************************************************/

Event EV_TriggerPushAny_SetSpeed
	(
	"speed",
	EV_DEFAULT,
	"f",
	"speed",
	"Set the speed."
	);

CLASS_DECLARATION( Trigger, TriggerPushAny, "trigger_pushany" ) {
	{ &EV_TriggerPushAny_SetSpeed, &TriggerPushAny::SetSpeed },
	{ &EV_Trigger_Effect, &TriggerPushAny::Push },
	{ NULL, NULL }
};
TriggerPushAny::TriggerPushAny() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	speed = 1000;
	respondto = spawnflags ^ ( TRIGGER_PLAYERS | TRIGGER_MONSTERS | TRIGGER_PROJECTILES );
}

void TriggerPushAny::Push( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );
	if ( other ) {
		Entity *ent;

		if ( target.length() ) {
			ent = G_FindTarget( NULL, target.c_str() );
			if ( ent ) {
				other->velocity = G_CalculateImpulse(
					other->origin,
					ent->origin,
					speed,
					other->gravity );
			}
		} else {
			other->velocity = Vector( orientation[0] ) * speed;
		}
		other->VelocityModified();
	}
}

void TriggerPushAny::SetSpeed( Event *ev ) {
	speed = ev->GetFloat( 1 );
}


//================================================================================================
//
// TriggerSound stuff
//
//================================================================================================

Event EV_TriggerPlaySound_SetVolume
	(
	"volume",
	EV_DEFAULT,
	"f",
	"volume",
	"Sets the volume."
	);

Event EV_TriggerPlaySound_SetMinDist
	(
	"min_dist",
	EV_DEFAULT,
	"f",
	"min_dist",
	"Sets the minimum distance."
	);

Event EV_TriggerPlaySound_SetChannel
	(
	"channel",
	EV_DEFAULT,
	"i",
	"channel",
	"Sets the sound channel to play on."
	);

CLASS_DECLARATION( Trigger, TriggerPlaySound, "play_sound_triggered" ) {
	{ &EV_Trigger_Effect, &TriggerPlaySound::ToggleSound },
	{ &EV_TriggerPlaySound_SetVolume, &TriggerPlaySound::SetVolume },
	{ &EV_TriggerPlaySound_SetMinDist, &TriggerPlaySound::SetMinDist },
	{ &EV_TriggerPlaySound_SetChannel, &TriggerPlaySound::SetChannel },
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
void TriggerPlaySound::ToggleSound( Event *ev ) {
	if ( !state ) {
		// noise should already be initialized
		if ( Noise().length() ) {
			if ( ambient || spawnflags & TOGGLESOUND ) {
				state = 1;
			}

			if ( ambient ) {
				LoopSound( Noise().c_str(), volume, min_dist );
			} else {
				Sound( Noise(), channel, volume, min_dist );
			}
		}
	} else {
		state = 0;
		if ( ambient ) {
			StopLoopSound();
		} else {
			StopSound( channel );
		}
	}
}

void TriggerPlaySound::StartSound( void ) {
	// turn the current one off
	state = 1;
	ToggleSound( NULL );

	// start it up again
	state = 0;
	ToggleSound( NULL );
}

void TriggerPlaySound::SetVolume( float vol ) {
	volume = vol;
}

void TriggerPlaySound::SetVolume( Event *ev ) {
	volume = ev->GetFloat( 1 );
}

void TriggerPlaySound::SetMinDist( float dist ) {
	min_dist = dist;
}

void TriggerPlaySound::SetMinDist( Event *ev ) {
	min_dist = ev->GetFloat( 1 );
}

void TriggerPlaySound::SetChannel( Event *ev ) {
	channel = ev->GetInteger( 1 );
}

TriggerPlaySound::TriggerPlaySound() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	//
	// this is here so that it gets sent over at least once
	//
	PostEvent( EV_Show, EV_POSTSPAWN );

	ambient = qfalse;
	volume = DEFAULT_VOL;
	channel = CHAN_VOICE;
	state = 0;
	respondto = spawnflags ^ TRIGGER_PLAYERS;
	min_dist = DEFAULT_MIN_DIST;

	if ( spawnflags & ( AMBIENT_ON | AMBIENT_OFF ) ) {
		ambient = qtrue;
		if ( spawnflags & AMBIENT_ON ) {
			PostEvent( EV_Trigger_Effect, EV_POSTSPAWN );
		}
	}
}


/*****************************************************************************/
/*QUAKED sound_speaker (0 0.75 0.75) (-8 -8 -8) (8 8 8) AMBIENT-ON AMBIENT-OFF NOT_PLAYERS MONSTERS PROJECTILES TOGGLE

play a sound when it is used

AMBIENT-ON specifies an ambient sound that starts on
AMBIENT-OFF specifies an ambient sound that starts off
TOGGLE specifies that the speaker toggles on triggering

if (AMBIENT-?) is not set, then the sound is sent over explicitly this creates more net traffic

"volume" how loud 0-4 (1 default full volume, ambients do not respond to volume)
"noise" sound to play
"channel" channel on which to play sound\
(0 auto, 1 weapon, 2 voice, 3 item, 4 body, 8 don't use PHS) (voice is default)
"key" The item needed to activate this. (default nothing)
"thread" name of thread to trigger.  This can be in a different script file as well\
by using the '::' notation.

Normal sounds play each time the target is used.

Ambient Looped sounds have a volume 1, and the use function toggles it on/off.

If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters
If PROJECTILES is set, the trigger will respond to projectiles (rockets, grenades, etc.)

******************************************************************************/

CLASS_DECLARATION( TriggerPlaySound, TriggerSpeaker, "sound_speaker" ) {
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
TriggerSpeaker::TriggerSpeaker() {
}


/*****************************************************************************/
/*QUAKED sound_randomspeaker (0 0.75 0.75) (-8 -8 -8) (8 8 8) x x NOT_PLAYERS MONSTERS PROJECTILES x x

play a sound at random times

"mindelay" minimum delay between sound triggers (default 3)
"maxdelay" maximum delay between sound triggers (default 10)
"chance" chance that sound will play when fired (default 1)
"volume" how loud 0-4 (1 default full volume)
"noise" sound to play
"channel" channel on which to play sound\
(0 auto, 1 weapon, 2 voice, 3 item, 4 body, 8 don't use PHS) (voice is default)
"key"          The item needed to activate this. (default nothing)

Normal sounds play each time the target is used.

If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters
If PROJECTILES is set, the trigger will respond to projectiles (rockets, grenades, etc.)

******************************************************************************/

Event EV_TriggerRandomSpeaker_TriggerSound
	(
	"triggersound",
	EV_DEFAULT,
	NULL,
	NULL,
	"Triggers the sound to play and schedules the next time to play."
	);

Event EV_Trigger_SetMinDelay
	(
	"mindelay",
	EV_DEFAULT,
	"f",
	"min_delay",
	"Sets the minimum time between playings."
	);

Event EV_Trigger_SetMaxDelay
	(
	"maxdelay",
	EV_DEFAULT,
	"f",
	"max_delay",
	"Sets the maximum time between playings."
	);

Event EV_Trigger_SetChance
	(
	"chance",
	EV_DEFAULT,
	"f[0,1]",
	"newChance",
	"Sets the chance that the sound will play when triggered."
	);

CLASS_DECLARATION( TriggerSpeaker, RandomSpeaker, "sound_randomspeaker" ) {
	{ &EV_Trigger_Effect, &RandomSpeaker::TriggerSound },
	{ &EV_Trigger_SetMinDelay, &RandomSpeaker::SetMinDelay },
	{ &EV_Trigger_SetMaxDelay, &RandomSpeaker::SetMaxDelay },
	{ &EV_Trigger_SetChance, &RandomSpeaker::SetChance },
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
void RandomSpeaker::TriggerSound( Event *ev ) {
	ScheduleSound();
	if ( G_Random( 1 ) <= chance )
		TriggerPlaySound::ToggleSound( ev );
}

void RandomSpeaker::ScheduleSound( void ) {
	CancelEventsOfType( EV_Trigger_Effect );
	PostEvent( EV_Trigger_Effect, mindelay + G_Random( maxdelay - mindelay ) );
}

void RandomSpeaker::SetMinDelay( Event *ev ) {
	mindelay = ev->GetFloat( 1 );
}

void RandomSpeaker::SetMaxDelay( Event *ev ) {
	maxdelay = ev->GetFloat( 1 );
}

void RandomSpeaker::SetChance( Event *ev ) {
	chance = ev->GetFloat( 1 );
}

void RandomSpeaker::SetMinDelay( float newMinDelay ) {
	mindelay = newMinDelay;
}

void RandomSpeaker::SetMaxDelay( float newMaxDelay ) {
	maxdelay = newMaxDelay;
}

void RandomSpeaker::SetChance( float newChance ) {
	chance = newChance;
}

RandomSpeaker::RandomSpeaker() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	ambient = qfalse;
	chance = 1.0f;
	mindelay = 3;
	maxdelay = 10;

	ScheduleSound();
}


/*****************************************************************************/
/*QUAKED trigger_changelevel (1 0 0) ? NO_INTERMISSION x NOT_PLAYERS MONSTERS PROJECTILES

When the player touches this, he gets sent to the map listed in the "map" variable.
Unless the NO_INTERMISSION flag is set, the view will go to the info_intermission
spot and display stats.

"spawnspot"  name of the spawn location to start at in next map.
"key"          The item needed to activate this. (default nothing)
"thread" This defaults to "LevelComplete" and should point to a thread that is called just
before the level ends.

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters
If PROJECTILES is set, the trigger will respond to projectiles (rockets, grenades, etc.)

******************************************************************************/

Event EV_TriggerChangeLevel_Map
	(
	"map",
	EV_DEFAULT,
	"s",
	"map_name",
	"Sets the map to change to when triggered."
	);

Event EV_TriggerChangeLevel_SpawnSpot
	(
	"spawnspot",
	EV_DEFAULT,
	"s",
	"spawn_spot",
	"Sets the spawn spot to use."
	);

CLASS_DECLARATION( Trigger, TriggerChangeLevel, "trigger_changelevel" ) {
	{ &EV_Trigger_Effect, &TriggerChangeLevel::ChangeLevel },
	{ &EV_TriggerChangeLevel_Map, &TriggerChangeLevel::SetMap },
	{ &EV_TriggerChangeLevel_SpawnSpot, &TriggerChangeLevel::SetSpawnSpot },
	{ &EV_Trigger_SetThread, &TriggerChangeLevel::SetThread },
	{ NULL, NULL }
};
TriggerChangeLevel::TriggerChangeLevel() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	// default level change thread
	changethread = "LevelComplete";
	respondto = spawnflags ^ TRIGGER_PLAYERS;
}

void TriggerChangeLevel::SetMap( Event *ev ) {
	map = ev->GetString( 1 );
}

void TriggerChangeLevel::SetSpawnSpot( Event *ev ) {
	spawnspot = ev->GetString( 1 );
}

void TriggerChangeLevel::SetThread( Event *ev ) {
	// We have to handle calling the thread ourselves, so clear out Trigger's thread variable
	thread = "";
	changethread = ev->GetString( 1 );
}

void TriggerChangeLevel::ChangeLevel( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );

	if ( level.intermissiontime ) {
		// already activated
		return;
	}

	// if noexit, do a ton of damage to other
	if ( deathmatch->integer && DM_FLAG( DF_SAME_LEVEL ) && other != world ) {
		other->Damage( this, other, 10 * other->max_health, other->origin, vec_zero, vec_zero, 1000, 0, MOD_CRUSH );
		return;
	}

	// tell the script that the player's not ready so that if we return to this map,
	// we can do something about it.
	Director.PlayerNotReady();

	//
	// make sure we execute the thread before changing
	//
	if ( changethread.length() ) {
		ExecuteThread( changethread );
	}

	if ( spawnspot.length() ) {
		G_BeginIntermission( ( map + "$" + spawnspot ).c_str() );
	} else {
		G_BeginIntermission( map.c_str() );
	}
}

const char *TriggerChangeLevel::Map( void ) {
	return map.c_str();
}

const char *TriggerChangeLevel::SpawnSpot( void ) {
	return spawnspot.c_str();
}


/*****************************************************************************/
/*QUAKED trigger_use (1 0 0) ? VISIBLE x NOT_PLAYERS MONSTERS

Activates targets when 'used' by an entity
"key"          The item needed to activate this. (default nothing)
"thread" name of thread to trigger.  This can be in a different script file as well\
by using the '::' notation.

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters

******************************************************************************/

CLASS_DECLARATION( Trigger, TriggerUse, "trigger_use" ) {
	{ &EV_Use, &TriggerUse::TriggerStuff },
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
TriggerUse::TriggerUse() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	if ( spawnflags & VISIBLE ) {
		showModel();
		setMoveType( MOVETYPE_PUSH );
		setSolidType( SOLID_BSP );
	}

	respondto = ( spawnflags ^ TRIGGER_PLAYERS ) & ~TRIGGER_PROJECTILES;
}


/*****************************************************************************/
/*QUAKED trigger_useonce (1 0 0) ? VISIBLE x NOT_PLAYERS MONSTERS

Activates targets when 'used' by an entity, but only once
"key"          The item needed to activate this. (default nothing)
"thread" name of thread to trigger.  This can be in a different script file as well\
by using the '::' notation.

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters

******************************************************************************/

CLASS_DECLARATION( TriggerUse, TriggerUseOnce, "trigger_useonce" ) {
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
TriggerUseOnce::TriggerUseOnce() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}

	// Only allow 1 use.
	count = 1;

	respondto = ( spawnflags ^ TRIGGER_PLAYERS ) & ~TRIGGER_PROJECTILES;
}


/*****************************************************************************/
/*QUAKED trigger_hurt (1 0 0) ? x x NOT_PLAYERS NOT_MONSTERS PROJECTILES

"damage" amount of damage to cause. (default 10)
"key"          The item needed to activate this. (default nothing)
"damagetype" what kind of damage should be given to the player. (default CRUSH)

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not hurt players
If NOT_MONSTERS is set, the trigger does not hurt monsters
If PROJECTILES is set, the trigger will hurt projectiles (rockets, grenades, etc.)

******************************************************************************/

Event EV_TriggerHurt_SetDamage
	(
	"setdamage",
	EV_DEFAULT,
	"i",
	"damage",
	"Sets the amount of damage to do."
	);

Event EV_TriggerHurt_SetDamageType
	(
	"damagetype",
	EV_DEFAULT,
	"s",
	"damageType",
	"Sets the type of damage a TriggerHurt delivers."
	);

CLASS_DECLARATION( TriggerUse, TriggerHurt, "trigger_hurt" ) {
	{ &EV_Trigger_Effect, &TriggerHurt::Hurt },
	{ &EV_TriggerHurt_SetDamage, &TriggerHurt::SetDamage },
	{ &EV_Damage, &TriggerHurt::SetDamage },
	{ &EV_TriggerHurt_SetDamageType, &TriggerHurt::SetDamageType },
	{ &EV_Touch, &TriggerHurt::TriggerStuff },
	{ NULL, NULL }
};
TriggerHurt::TriggerHurt() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}

	damage = 10;
	damage_type = MOD_CRUSH;
	respondto = spawnflags ^ ( TRIGGER_PLAYERS | TRIGGER_MONSTERS );
}

void TriggerHurt::SetDamage( Event *ev ) {
	damage = ev->GetInteger( 1 );
}

void TriggerHurt::SetDamageType( Event *ev ) {
	damage_type = MOD_string_to_int( ev->GetString( 1 ) );
}

void TriggerHurt::Hurt( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );

	if ( ( damage != 0 ) && !other->deadflag && !( other->flags & FL_GODMODE ) ) {
		other->Damage( this, other, damage, other->origin, vec_zero, vec_zero, 0, DAMAGE_NO_ARMOR | DAMAGE_NO_SKILL, damage_type );
	}
}


/*****************************************************************************/
/*QUAKED trigger_damagetargets (1 0 0) ? SOLID x NOT_PLAYERS NOT_MONSTERS PROJECTILES

"damage" amount of damage to cause. If no damage is specified, objects\
are damaged by the current health+1

"key"          The item needed to activate this. (default nothing)

if a trigger_damagetargets is shot at and the SOLID flag is set,\
the damage is passed on to the targets

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not hurt players
If NOT_MONSTERS is set, the trigger does not hurt monsters
If PROJECTILES is set, the trigger will hurt projectiles (rockets, grenades, etc.)

******************************************************************************/

Event EV_TriggerDamageTargets_SetDamage
	(
	"damage",
	EV_DEFAULT,
	"i",
	"damage",
	"Sets the amount of damage to do."
	);

CLASS_DECLARATION( Trigger, TriggerDamageTargets, "trigger_damagetargets" ) {
	{ &EV_Trigger_ActivateTargets, &TriggerDamageTargets::DamageTargets },
	{ &EV_TriggerDamageTargets_SetDamage, &TriggerDamageTargets::SetDamage },
	{ &EV_Damage, &TriggerDamageTargets::PassDamage },
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
TriggerDamageTargets::TriggerDamageTargets() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}

	damage = 0;
	respondto = spawnflags ^ ( TRIGGER_PLAYERS | TRIGGER_MONSTERS );

	if ( spawnflags & 1 ) {
		health = 60;
		max_health = health;
		takedamage = DAMAGE_YES;
		setSolidType( SOLID_BBOX );
	} else {
		takedamage = DAMAGE_NO;
		setSolidType( SOLID_NOT );
	}
}

void TriggerDamageTargets::SetDamage( Event *ev ) {
	damage = ev->GetInteger( 1 );
}

void TriggerDamageTargets::PassDamage( Event *ev ) {
	Entity     *attacker;
	int         dmg;
	Entity     *ent;
	const char *name;

	dmg = ev->GetInteger( 1 );
	attacker = ev->GetEntity( 3 );

	//
	// damage the targets
	//
	name = Target();
	if ( name && strcmp( name, "" ) ) {
		ent = NULL;
		do {
			ent = G_FindTarget( ent, name );
			if ( !ent ) {
				break;
			}

			if ( !ent->deadflag && !( ent->flags & FL_GODMODE ) ) {
				ent->Damage( this, attacker, dmg, ent->origin, vec_zero, vec_zero, 0, 0, MOD_CRUSH );
			}
		} while ( 1 );
	}
}

//
//==============================
// DamageTargets
//==============================
//

void TriggerDamageTargets::DamageTargets( Event *ev ) {
	Entity     *other;
	Entity     *ent;
	const char *name;

	other = ev->GetEntity( 1 );

	if ( triggerActivated ) {
		//
		// Entity triggered itself.  Prevent an infinite loop
		//
		ev->Error( "Entity targeting itself--Targetname '%s'", TargetName() );
		return;
	}

	triggerActivated = qtrue;
	activator = other;

	//
	// print the message
	//
	if ( message.length() && other && other->isClient() ) {
		gi.centerprintf( other->edict, "%s", message.c_str() );
		if ( Noise().length() ) {
			other->Sound( Noise().c_str(), CHAN_VOICE );
		}
	}

	//
	// damage the targets
	//
	name = Target();
	if ( name && strcmp( name, "" ) ) {
		ent = NULL;
		do {
			ent = G_FindTarget( ent, name );
			if ( !ent ) {
				break;
			}

			if ( !ent->deadflag && !( ent->flags & FL_GODMODE ) ) {
				if ( damage )
					ent->Damage( this, other, damage, ent->origin, vec_zero, vec_zero, 0, 0, MOD_CRUSH );
				else
					ent->Damage( this, other, ent->health + 1, ent->origin, vec_zero, vec_zero, 0, 0, MOD_CRUSH );
			}
		} while ( 1 );
	}

	triggerActivated = qfalse;
}


/*****************************************************************************/
/*QUAKED trigger_camerause (1 0 0) ? VISIBLE x NOT_PLAYERS MONSTERS

Activates 'targeted' camera when 'used'
If activated, toggles through cameras
"key"          The item needed to activate this. (default nothing)
"thread" name of thread to trigger.  This can be in a different script file as well\
by using the '::' notation.

"triggerable" turn trigger on
"nottriggerable" turn trigger off

If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters

******************************************************************************/

CLASS_DECLARATION( TriggerUse, TriggerCameraUse, "trigger_camerause" ) {
	{ &EV_Use, &TriggerCameraUse::TriggerCamera },
	{ &EV_Touch, NULL },
	{ NULL, NULL }
};
void TriggerCameraUse::TriggerCamera( Event *ev ) {
	str     camthread;
	Entity *other;

	other = ev->GetEntity( 1 );
	if ( other->isClient() ) {
		Player *client;
		Entity *ent;
		Camera *cam;

		client = (Player *)other;
		cam = client->CurrentCamera();
		if ( cam != NULL ) {
			str nextcam;

			nextcam = cam->NextCamera();
			if ( nextcam.length() ) {
				ent = G_FindTarget( NULL, nextcam.c_str() );

				if ( ent ) {
					if ( ent->isSubclassOf( Camera ) ) {
						cam = (Camera *)ent;
						camthread = cam->Thread();
						client->SetCamera( cam, CAMERA_SWITCHTIME );
					}
				}
			}
		} else {
			ent = G_FindTarget( NULL, Target() );
			if ( ent ) {
				if ( ent->isSubclassOf( Camera ) ) {
					cam = (Camera *)ent;
					camthread = cam->Thread();
					client->SetCamera( cam, CAMERA_SWITCHTIME );
				} else {
					warning( "TriggerCamera", "%s is not a camera", Target() );
				}
			}
		}
		if ( camthread.length() > 1 ) {
			if ( !ExecuteThread( camthread ) ) {
				warning( "TriggerCamera", "Null game script" );
			}
		}
	}
}


/*****************************************************************************/
/*QUAKED trigger_exit (1 0 0) ?

When the player touches this, an exit icon will be displayed in his hud.
This is to inform him that he is near an exit.

"triggerable" turn trigger on
"nottriggerable" turn trigger off

******************************************************************************/

Event EV_TriggerExit_TurnExitOff
	(
	"_turnexitoff",
	EV_DEFAULT,
	NULL,
	NULL,
	"Internal event that turns the exit sign off."
	);

CLASS_DECLARATION( Trigger, TriggerExit, "trigger_exit" ) {
	{ &EV_Trigger_Effect, &TriggerExit::DisplayExitSign },
	{ &EV_TriggerExit_TurnExitOff, &TriggerExit::TurnExitSignOff },
	{ NULL, NULL }
};
TriggerExit::TriggerExit() {
	wait = 1;
	respondto = TRIGGER_PLAYERS;
}

void TriggerExit::TurnExitSignOff( Event *ev ) {
	level.near_exit = qfalse;
}

void TriggerExit::DisplayExitSign( Event *ev ) {
	level.near_exit = qtrue;

	CancelEventsOfType( EV_TriggerExit_TurnExitOff );
	PostEvent( EV_TriggerExit_TurnExitOff, 1.1f );
}


Event EV_TriggerBox_SetMins
	(
	"mins",
	EV_DEFAULT,
	"v",
	"mins",
	"Sets the minimum bounds of the trigger box."
	);

Event EV_TriggerBox_SetMaxs
	(
	"maxs",
	EV_DEFAULT,
	"v",
	"maxs",
	"Sets the maximum bounds of the trigger box."
	);

CLASS_DECLARATION( Trigger, TriggerBox, "trigger_box" ) {
	{ &EV_TriggerBox_SetMins, &TriggerBox::SetMins },
	{ &EV_TriggerBox_SetMaxs, &TriggerBox::SetMaxs },
	{ NULL, NULL }
};
void TriggerBox::SetMins( Event *ev ) {
	Vector org;

	mins = ev->GetVector( 1 );
	org = ( mins + maxs ) * 0.5;

	setSize( mins - org, maxs - org );
	setOrigin( org );
}

void TriggerBox::SetMaxs( Event *ev ) {
	Vector org;

	maxs = ev->GetVector( 1 );
	org = ( mins + maxs ) * 0.5;

	setSize( mins - org, maxs - org );
	setOrigin( org );
}


Event EV_TriggerMusic_CurrentMood
	(
	"current",
	EV_DEFAULT,
	"s",
	"current_mood",
	"Sets the current mood to use when triggered."
	);

Event EV_TriggerMusic_FallbackMood
	(
	"fallback",
	EV_DEFAULT,
	"s",
	"fallback_mood",
	"Sets the fallback mood to use when triggered."
	);

Event EV_TriggerMusic_AltCurrentMood
	(
	"altcurrent",
	EV_DEFAULT,
	"s",
	"alternate_current_mood",
	"Sets the alternate current mood to use when triggered."
	);

Event EV_TriggerMusic_AltFallbackMood
	(
	"altfallback",
	EV_DEFAULT,
	"s",
	"alterante_fallback_mood",
	"Sets the alternate fallback mood to use when triggered."
	);

Event EV_TriggerMusic_OneShot
	(
	"oneshot",
	EV_DEFAULT,
	NULL,
	NULL,
	"Make this a one time trigger."
	);

CLASS_DECLARATION( Trigger, TriggerMusic, "trigger_music" ) {
	{ &EV_TriggerMusic_CurrentMood, &TriggerMusic::SetCurrentMood },
	{ &EV_TriggerMusic_FallbackMood, &TriggerMusic::SetFallbackMood },
	{ &EV_TriggerMusic_AltCurrentMood, &TriggerMusic::SetAltCurrentMood },
	{ &EV_TriggerMusic_AltFallbackMood, &TriggerMusic::SetAltFallbackMood },
	{ &EV_TriggerMusic_OneShot, &TriggerMusic::SetOneShot },
	{ &EV_Trigger_Effect, &TriggerMusic::ChangeMood },
	{ &EV_Trigger_Effect_Alt, &TriggerMusic::AltChangeMood },
	{ NULL, NULL }
};
TriggerMusic::TriggerMusic() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	removable = qfalse;
	triggerActivated = qfalse;
	activator = NULL;
	trigger_time = (float)0;
	edgeTriggered = qtrue;

	setMoveType( MOVETYPE_NONE );
	setSolidType( SOLID_TRIGGER );

	setContents( 0 );
	edict->svflags |= SVF_NOCLIENT;

	delay = 0;
	wait = 1.0f;
	health = 0;
	max_health = 0;

	trigger_time = (float)0;

	SetOneShot( qfalse );

	noise = "";
	respondto = spawnflags ^ TRIGGER_PLAYERS;

	current = "normal";
	fallback = "normal";

	altcurrent = "normal";
	altfallback = "normal";

	// setup sound based on spawn flags
	if ( spawnflags & 1 )
		current = "normal";
	else if ( spawnflags & 2 )
		current = "action";
	else if ( spawnflags & 32 )
		current = "suspense";
	else if ( spawnflags & 64 )
		current = "mystery";
	else if ( spawnflags & 128 )
		current = "surprise";
}

void TriggerMusic::SetMood( str crnt, str fback ) {
	current = crnt;
	fallback = fback;
}

void TriggerMusic::SetAltMood( str crnt, str fback ) {
	altcurrent = crnt;
	altfallback = fback;
}

void TriggerMusic::SetCurrentMood( Event *ev ) {
	current = ev->GetString( 1 );
}

void TriggerMusic::SetFallbackMood( Event *ev ) {
	fallback = ev->GetString( 1 );
}

void TriggerMusic::SetAltCurrentMood( Event *ev ) {
	altcurrent = ev->GetString( 1 );
}

void TriggerMusic::SetAltFallbackMood( Event *ev ) {
	altfallback = ev->GetString( 1 );
}

void TriggerMusic::ChangeMood( Event *ev ) {
	ChangeMusic( current.c_str(), fallback.c_str(), qfalse );
}

void TriggerMusic::AltChangeMood( Event *ev ) {
	ChangeMusic( altcurrent.c_str(), altfallback.c_str(), qfalse );
}

void TriggerMusic::SetOneShot( qboolean once ) {
	trigger_time = 0.0f;
	oneshot = once;
	if ( oneshot )
		count = 1;
	else
		count = -1;
}

void TriggerMusic::SetOneShot( Event *ev ) {
	SetOneShot( qtrue );
}


Event EV_TriggerReverb_ReverbType
	(
	"reverbtype",
	EV_DEFAULT,
	"i",
	"reverbType",
	"Sets the reverb type."
	);

Event EV_TriggerReverb_ReverbLevel
	(
	"reverblevel",
	EV_DEFAULT,
	"f",
	"reverbLevel",
	"Sets the reverb level to be used when triggered."
	);

Event EV_TriggerReverb_AltReverbType
	(
	"altreverbtype",
	EV_DEFAULT,
	"i",
	"reverbType",
	"Sets the reverb type."
	);

Event EV_TriggerReverb_AltReverbLevel
	(
	"altreverblevel",
	EV_DEFAULT,
	"f",
	"reverbLevel",
	"Sets the reverb level to be used when triggered."
	);

Event EV_TriggerReverb_OneShot
	(
	"oneshot",
	EV_DEFAULT,
	NULL,
	NULL,
	"Make this a one time trigger."
	);

CLASS_DECLARATION( Trigger, TriggerReverb, "trigger_music" ) {
	{ &EV_TriggerReverb_ReverbType, &TriggerReverb::SetReverbType },
	{ &EV_TriggerReverb_ReverbLevel, &TriggerReverb::SetReverbLevel },
	{ &EV_TriggerReverb_AltReverbType, &TriggerReverb::SetAltReverbType },
	{ &EV_TriggerReverb_AltReverbLevel, &TriggerReverb::SetAltReverbLevel },
	{ &EV_TriggerReverb_OneShot, &TriggerReverb::SetOneShot },
	{ &EV_Trigger_Effect, &TriggerReverb::ChangeReverb },
	{ &EV_Trigger_Effect_Alt, &TriggerReverb::AltChangeReverb },
	{ NULL, NULL }
};
TriggerReverb::TriggerReverb() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	removable = qfalse;
	triggerActivated = qfalse;
	activator = NULL;
	trigger_time = (float)0;
	edgeTriggered = qtrue;

	setMoveType( MOVETYPE_NONE );
	setSolidType( SOLID_TRIGGER );

	setContents( 0 );
	edict->svflags |= SVF_NOCLIENT;

	delay = 0;
	wait = 1.0f;
	health = 0;
	max_health = 0;

	trigger_time = (float)0;

	SetOneShot( qfalse );

	noise = "";
	respondto = spawnflags ^ TRIGGER_PLAYERS;

	reverbtype = 0;
	altreverbtype = 0;
	reverblevel = 0.5f;
	altreverblevel = 0.5f;
}

void TriggerReverb::SetReverb( int type, float level ) {
	reverbtype = type;
	reverblevel = level;
}

void TriggerReverb::SetAltReverb( int type, float level ) {
	altreverbtype = type;
	altreverblevel = level;
}

void TriggerReverb::SetReverbType( Event *ev ) {
	reverbtype = ev->GetInteger( 1 );
}

void TriggerReverb::SetReverbLevel( Event *ev ) {
	reverblevel = ev->GetFloat( 1 );
}

void TriggerReverb::SetAltReverbType( Event *ev ) {
	altreverbtype = ev->GetInteger( 1 );
}

void TriggerReverb::SetAltReverbLevel( Event *ev ) {
	altreverblevel = ev->GetFloat( 1 );
}

void TriggerReverb::ChangeReverb( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );
	if ( other->isClient() ) {
		Player *client;

		client = (Player *)other;
		client->SetReverb( reverbtype, reverblevel );
		gi.DPrintf( "reverb set to %s at level %.2f\n", EAXMode_NumToName( reverbtype ), reverblevel );
	}
}

void TriggerReverb::AltChangeReverb( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );
	if ( other->isClient() ) {
		Player *client;

		client = (Player *)other;
		client->SetReverb( altreverbtype, altreverblevel );
		gi.DPrintf( "reverb set to %s at level %.2f\n", EAXMode_NumToName( altreverbtype ), altreverblevel );
	}
}

void TriggerReverb::SetOneShot( qboolean once ) {
	trigger_time = 0.0f;
	oneshot = once;
	if ( oneshot )
		count = 1;
	else
		count = -1;
}

void TriggerReverb::SetOneShot( Event *ev ) {
	SetOneShot( qtrue );
}


/*****************************************************************************/
/*QUAKED trigger_pushobject (1 0 0) ? 
Special trigger that can only be triggered by a push object.

"triggername" if set, trigger only responds to objects with a targetname the same as triggername.
"cnt" how many times it can be triggered (default 1, use -1 for infinite)
******************************************************************************/

Event EV_TriggerByPushObject_TriggerName
	(
	"triggername",
	EV_DEFAULT,
	"s",
	"targetname_of_object",
	"If set, trigger will only respond to objects with specified name."
	);

CLASS_DECLARATION( TriggerOnce, TriggerByPushObject, "trigger_pushobject" ) {
	{ &EV_TriggerByPushObject_TriggerName, &TriggerByPushObject::setTriggerName },
	{ NULL, NULL }
};
void TriggerByPushObject::setTriggerName( Event *event ) {
	triggername = event->GetString( 1 );
}

qboolean TriggerByPushObject::respondTo( Entity *other ) {
	if ( other->isSubclassOf( PushObject ) ) {
		if ( triggername.length() ) {
			return (qboolean)( triggername == other->TargetName() );
		}

		return qtrue;
	}

	return qfalse;
}

Entity *TriggerByPushObject::getActivator( Entity *other ) {
	Entity *owner;

	if ( other->isSubclassOf( PushObject ) ) {
		owner = ( (PushObject *)other )->getOwner();

		if ( owner ) {
			return owner;
		}
	}

	return other;
}


/*****************************************************************************/
/*QUAKED trigger_givepowerup (1 0 0) ? x x NOT_PLAYERS MONSTERS x

Variable sized repeatable trigger to give a powerup to the player

"oneshot" makes this triggerable only once
"powerupname" sets the name of the powerup to give to the player

If NOT_PLAYERS is set, the trigger does not respond to players
If MONSTERS is set, the trigger will respond to monsters

******************************************************************************/

Event EV_TriggerGivePowerup_OneShot
	(
	"oneshot",
	EV_DEFAULT,
	NULL,
	NULL,
	"Make this a one time trigger."
	);

Event EV_TriggerGivePowerup_PowerupName
	(
	"powerupname",
	EV_DEFAULT,
	"s",
	"powerup_name",
	"Specifies the powerup to give to the sentient."
	);
TriggerGivePowerup::TriggerGivePowerup() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}

	removable = qfalse;
	triggerActivated = qfalse;
	activator = NULL;
	trigger_time = (float)0;
	edgeTriggered = qfalse;

	setMoveType( MOVETYPE_NONE );
	setSolidType( SOLID_TRIGGER );

	setContents( 0 );
	edict->svflags |= SVF_NOCLIENT;

	delay = 0;
	wait = 1.0f;
	health = 0;
	max_health = 0;

	trigger_time = 0.0;
	oneshot = qfalse;
	count = -1;

	noise = "";
	respondto = spawnflags ^ ( TRIGGER_PLAYERS | TRIGGER_MONSTERS );
}


CLASS_DECLARATION( Trigger, TriggerGivePowerup, "trigger_givepowerup" ) {
	{ &EV_TriggerGivePowerup_OneShot, &TriggerGivePowerup::SetOneShot },
	{ &EV_TriggerGivePowerup_PowerupName, &TriggerGivePowerup::SetPowerupName },
	{ &EV_Trigger_Effect, &TriggerGivePowerup::GivePowerup },
	{ NULL, NULL }
};
void TriggerGivePowerup::SetOneShot( Event *ev ) {
	trigger_time = 0.0f;
	oneshot = qtrue;
	count = 1;
}

void TriggerGivePowerup::SetPowerupName( Event *ev ) {
	powerup_name = ev->GetString( 1 );
}

void TriggerGivePowerup::GivePowerup( Event *ev ) {
	Entity *other;

	other = ev->GetEntity( 1 );

	if ( other->isSubclassOf( Sentient ) ) {
		Sentient *sent;

		sent = (Sentient *)other;

		if ( powerup_name.length() && !sent->FindItem( powerup_name.c_str() ) )
			sent->giveItem( powerup_name );
	}
}

