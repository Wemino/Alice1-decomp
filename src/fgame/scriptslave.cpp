//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Standard scripted objects.  Controlled by ScriptThread.  These objects
// are bmodel objects created in the editor and controlled by an external
// text based script.  Commands are interpretted on by one and executed
// upon a signal from the script master.  The base script object can
// perform several different relative and specific rotations and translations
// and can cause other parts of the script to be executed when touched, damaged,
// touched, or used.
//

#include "g_local.h"
#include "misc.h"
#include "scriptslave.h"
#include "g_phys.h"
#include "gibs.h"
#include "navigate.h"
#include "globalcmd.h"
#include "sentient.h"
#include "item.h"
#include "worldspawn.h"

/*****************************************************************************/
/*QUAKED script_object (0 0.5 1) ? NOT_SOLID

******************************************************************************/

Event EV_ScriptSlave_DoMove
	(
	"processCommands",
	EV_DEFAULT,
	NULL,
	NULL,
	"Move the script slave."
	);

Event EV_ScriptSlave_NewOrders
	(
	"newOrders",
	EV_DEFAULT,
	NULL,
	NULL,
	"Inform script that it is about to get new orders."
	);

Event EV_ScriptSlave_Angles
	(
	"angles",
	EV_DEFAULT,
	"v",
	"angles",
	"Sets the angles."
	);

Event EV_ScriptSlave_Trigger
	(
	"trigger",
	EV_DEFAULT,
	"s",
	"entname",
	"Trigger entities target."
	);

Event EV_ScriptSlave_Next
	(
	"next",
	EV_DEFAULT,
	NULL,
	NULL,
	"Goto the next waypoint."
	);

Event EV_ScriptSlave_JumpTo
	(
	"jumptoent",
	EV_DEFAULT,
	"e",
	"entity",
	"Jump to specified entity."
	);

Event EV_ScriptSlave_WarpTo
	(
	"warpto",
	EV_DEFAULT,
	"s",
	"vector_or_entity",
	"Jump to specified vector, pathnode, or entity."
	);

Event EV_ScriptSlave_MoveTo
	(
	"movetoent",
	EV_DEFAULT,
	"e",
	"entity",
	"Move to the specified entity."
	);

Event EV_ScriptSlave_JumpToPosition
	(
	"jumptoposition",
	EV_DEFAULT,
	"v",
	"vector",
	"Jump to specified vector or entity."
	);

Event EV_ScriptSlave_MoveToPosition
	(
	"movetoposition",
	EV_DEFAULT,
	"v",
	"vector",
	"Move to the specified vector or entity."
	);

Event EV_ScriptSlave_Speed
	(
	"speed",
	EV_DEFAULT,
	"f",
	"speed",
	"Sets the speed."
	);

Event EV_ScriptSlave_Time
	(
	"time",
	EV_DEFAULT,
	"f",
	"travel_time",
	"Sets the travel time."
	);

Event EV_ScriptSlave_MoveUp
	(
	"moveUp",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position up."
	);

Event EV_ScriptSlave_MoveDown
	(
	"moveDown",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position down."
	);

Event EV_ScriptSlave_MoveNorth
	(
	"moveNorth",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position north."
	);

Event EV_ScriptSlave_MoveSouth
	(
	"moveSouth",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position south."
	);

Event EV_ScriptSlave_MoveEast
	(
	"moveEast",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position east."
	);

Event EV_ScriptSlave_MoveWest
	(
	"moveWest",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position west."
	);

Event EV_ScriptSlave_MoveForward
	(
	"moveForward",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position forward."
	);

Event EV_ScriptSlave_MoveBackward
	(
	"moveBackward",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position backward."
	);

Event EV_ScriptSlave_MoveLeft
	(
	"moveLeft",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position left."
	);

Event EV_ScriptSlave_MoveRight
	(
	"moveRight",
	EV_DEFAULT,
	"f",
	"dist",
	"Move the position right."
	);

Event EV_ScriptSlave_RotateXDownTo
	(
	"rotateXdownto",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the x down to angle."
	);

Event EV_ScriptSlave_RotateYDownTo
	(
	"rotateYdownto",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the y down to angle."
	);

Event EV_ScriptSlave_RotateZDownTo
	(
	"rotateZdownto",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the z down to angle."
	);

Event EV_ScriptSlave_RotateAxisDownTo
	(
	"rotateaxisdownto",
	EV_DEFAULT,
	"if",
	"axis angle",
	"Rotate the specified axis down to angle."
	);

Event EV_ScriptSlave_RotateXUpTo
	(
	"rotateXupto",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the x up to angle."
	);

Event EV_ScriptSlave_RotateYUpTo
	(
	"rotateYupto",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the y up to angle."
	);

Event EV_ScriptSlave_RotateZUpTo
	(
	"rotateZupto",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the z up to angle."
	);

Event EV_ScriptSlave_RotateAxisUpTo
	(
	"rotateaxisupto",
	EV_DEFAULT,
	"if",
	"axis angle",
	"Rotate the specified axis up to angle."
	);

Event EV_ScriptSlave_RotateXDown
	(
	"rotateXdown",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the x down by the specified amount."
	);

Event EV_ScriptSlave_RotateYDown
	(
	"rotateYdown",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the y down by the specified amount."
	);

Event EV_ScriptSlave_RotateZDown
	(
	"rotateZdown",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the z down by the specified amount."
	);

Event EV_ScriptSlave_RotateAxisDown
	(
	"rotateaxisdown",
	EV_DEFAULT,
	"if",
	"axis angle",
	"Rotate the specified axis down by the specified amount."
	);

Event EV_ScriptSlave_RotateXUp
	(
	"rotateXup",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the x up by the specified amount."
	);

Event EV_ScriptSlave_RotateYUp
	(
	"rotateYup",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the y up by the specified amount."
	);

Event EV_ScriptSlave_RotateZUp
	(
	"rotateZup",
	EV_DEFAULT,
	"f",
	"angle",
	"Rotate the z up by the specified amount."
	);

Event EV_ScriptSlave_RotateAxisUp
	(
	"rotateaxisup",
	EV_DEFAULT,
	"if",
	"axis angle",
	"Rotate the specified axis up by the specified amount."
	);

Event EV_ScriptSlave_RotateX
	(
	"rotateX",
	EV_DEFAULT,
	"f",
	"avelocity",
	"Rotate about the x axis at the specified angular velocity."
	);

Event EV_ScriptSlave_RotateY
	(
	"rotateY",
	EV_DEFAULT,
	"f",
	"avelocity",
	"Rotate about the y axis at the specified angular velocity."
	);

Event EV_ScriptSlave_RotateZ
	(
	"rotateZ",
	EV_DEFAULT,
	"f",
	"avelocity",
	"Rotate about the z axis at the specified angular velocity."
	);

Event EV_ScriptSlave_RotateAxis
	(
	"rotateaxis",
	EV_DEFAULT,
	"if",
	"axis avelocity",
	"Rotate about the specified axis at the specified angular velocity."
	);

Event EV_ScriptSlave_RotateDownTo
	(
	"rotatedownto",
	EV_DEFAULT,
	"v",
	"direction",
	"Rotate down to the specified direction."
	);

Event EV_ScriptSlave_RotateUpTo
	(
	"rotateupto",
	EV_DEFAULT,
	"v",
	"direction",
	"Rotate up to the specified direction."
	);

Event EV_ScriptSlave_RotateTo
	(
	"rotateto",
	EV_DEFAULT,
	"v",
	"direction",
	"Rotate to the specified direction."
	);

Event EV_ScriptSlave_OnTouch
	(
	"ontouch",
	EV_DEFAULT,
	"s",
	"label",
	"Sets what label to jump to and process script at when touched."
	);

Event EV_ScriptSlave_NoTouch
	(
	"notouch",
	EV_DEFAULT,
	NULL,
	NULL,
	"Removes the ontouch thread."
	);

Event EV_ScriptSlave_OnUse
	(
	"onuse",
	EV_DEFAULT,
	"s",
	"label",
	"Sets what label to jump to and process script at when used."
	);

Event EV_ScriptSlave_NoUse
	(
	"nouse",
	EV_DEFAULT,
	NULL,
	NULL,
	"Removes the onuse thread."
	);

Event EV_ScriptSlave_OnBlock
	(
	"onblock",
	EV_DEFAULT,
	"s",
	"label",
	"Sets what label to jump to and process script at when blocked."
	);

Event EV_ScriptSlave_NoBlock
	(
	"noblock",
	EV_DEFAULT,
	NULL,
	NULL,
	"Removes the onblock thread."
	);

Event EV_ScriptSlave_OnTrigger
	(
	"ontrigger",
	EV_DEFAULT,
	"s",
	"label",
	"Sets what label to jump to and process script at when triggered."
	);

Event EV_ScriptSlave_NoTrigger
	(
	"notrigger",
	EV_DEFAULT,
	NULL,
	NULL,
	"Removes the ontrigger thread."
	);

Event EV_ScriptSlave_OnDamage
	(
	"ondamage",
	EV_DEFAULT,
	"s",
	"label",
	"Sets what label to jump to and process script at when damaged."
	);

Event EV_ScriptSlave_NoDamage
	(
	"nodamage",
	EV_DEFAULT,
	NULL,
	NULL,
	"Removes the ondamage thread."
	);

Event EV_ScriptSlave_SetDamage
	(
	"setdamage",
	EV_DEFAULT,
	"i",
	"damage",
	"Set the damage."
	);

Event EV_ScriptSlave_SetMeansOfDeath
	(
	"setmeansofdeath",
	EV_DEFAULT,
	"s",
	"means_of_death",
	"Set the damage means of death."
	);

Event EV_ScriptSlave_SetDamageSpawn
	(
	"dmg",
	EV_DEFAULT,
	"i",
	"damage",
	"Set the damage."
	);

Event EV_ScriptSlave_FollowPath
	(
	"followpath",
	EV_DEFAULT,
	"eSSSSSS",
	"path arg1 arg2 arg3 arg4 arg5 arg6",
	"Makes the script slave follow the specified path.  The allowable arguments are ignoreangles,\nnormalangles, loop, and a number specifying the start time."
	);

Event EV_ScriptSlave_EndPath
	(
	"endpath",
	EV_DEFAULT,
	NULL,
	NULL,
	"Stop following the path"
	);

Event EV_ScriptSlave_MoveDone
	(
	"scriptslave_movedone",
	EV_DEFAULT,
	NULL,
	NULL,
	"Called when the script slave is doen moving"
	);

Event EV_ScriptSlave_FollowingPath
	(
	"scriptslave_followingpath",
	EV_DEFAULT,
	NULL,
	NULL,
	"Called every frame to actually follow the path"
	);

Event EV_ScriptSlave_Explode
	(
	"explode",
	EV_DEFAULT,
	"f",
	"damage",
	"Creates an explosion at the script slave's position"
	);

Event EV_ScriptSlave_NotShootable
	(
	"notshootable",
	EV_DEFAULT,
	NULL,
	NULL,
	"Makes the script slave not shootable"
	);

Event EV_ScriptSlave_OpenAreaPortal
	(
	"openportal",
	EV_DEFAULT,
	NULL,
	NULL,
	"Open the area portal enclosed in this object"
	);

Event EV_ScriptSlave_CloseAreaPortal
	(
	"closeportal",
	EV_DEFAULT,
	NULL,
	NULL,
	"Close the area portal enclosed in this object"
	);

Event EV_ScriptSlave_PhysicsOn
	(
	"physics_on",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turn physics on this script object on"
	);

Event EV_ScriptSlave_PhysicsOff
	(
	"physics_off",
	EV_DEFAULT,
	NULL,
	NULL,
	"Turn physics off this script object on"
	);

Event EV_ScriptSlave_PhysicsVelocity
	(
	"physics_velocity",
	EV_DEFAULT,
	"v",
	"impulseVector",
	"Add a physical impulse to an object when it is being physically simulated"
	);

Event EV_ScriptSlave_PlayerDistFade
	(
	"playerDistFade",
	EV_DEFAULT,
	"ff",
	"minDist maxDist",
	"varies the entity's modulate field based on player distance"
	);

Event EV_ScriptSlave_AAccelX
	(
	"aaccelX",
	EV_DEFAULT,
	"fF",
	"accelX acceltime",
	"acceleration around the X axis"
	);

Event EV_ScriptSlave_AAccelY
	(
	"aaccelY",
	EV_DEFAULT,
	"fF",
	"accelY acceltime",
	"acceleration around the Y axis"
	);

Event EV_ScriptSlave_AAccelZ
	(
	"aaccelZ",
	EV_DEFAULT,
	"fF",
	"accelZ acceltime",
	"acceleration around the Z axis"
	);

Event EV_ScriptSlave_AccelX
	(
	"accelX",
	EV_DEFAULT,
	"fF",
	"accelX acceltime",
	"acceleration along the X axis"
	);

Event EV_ScriptSlave_AccelY
	(
	"accelY",
	EV_DEFAULT,
	"fF",
	"accelY acceltime",
	"acceleration along the Y axis"
	);

Event EV_ScriptSlave_AccelZ
	(
	"accelZ",
	EV_DEFAULT,
	"fF",
	"accelZ acceltime",
	"acceleration along the Z axis"
	);

Event EV_ScriptSlave_Pendulum
	(
	"pendulum",
	EV_DEFAULT,
	"vfif",
	"degrees phase damage duration",
	"degrees of swing (eg '30 0 0'), starting phase offset (0-1), damage when blocked (eg 2). duration of swing (secs?)"
	);

Event EV_ScriptSlave_Bob
	(
	"bob",
	EV_DEFAULT,
	"iffif",
	"axis distance phase damage duration",
	"move axis (x-1, y-2, z-3), degrees of swing (eg 30), starting phase offset (0-1), damage when blocked (eg 2). duration of swing (secs?)"
	);

Event EV_ScriptSlave_ResetSlave
	(
	"resetslave",
	EV_DEFAULT,
	NULL,
	NULL,
	"Sets entity type back to ET_GENERAL, resets tr variables"
	);

Event EV_ScriptSlave_StopMotion
	(
	"stop_motion",
	EV_DEFAULT,
	NULL,
	NULL,
	"stops all motion"
	);

CLASS_DECLARATION( Mover, ScriptSlave, "script_object" ) {
	{ &EV_Bind, &ScriptSlave::BindEvent },
	{ &EV_Unbind, &ScriptSlave::EventUnbind },
	{ &EV_ScriptSlave_DoMove, &ScriptSlave::DoMove },
	{ &EV_ScriptSlave_NewOrders, &ScriptSlave::NewOrders },
	{ &EV_ScriptSlave_Angles, &ScriptSlave::SetAnglesEvent },
	{ &EV_SetAngle, &ScriptSlave::SetAngleEvent },
	{ &EV_Model, &ScriptSlave::SetModelEvent },
	{ &EV_ScriptSlave_Trigger, &ScriptSlave::TriggerEvent },
	{ &EV_ScriptSlave_Next, &ScriptSlave::GotoNextWaypoint },
	{ &EV_ScriptSlave_JumpTo, &ScriptSlave::JumpTo },
	{ &EV_ScriptSlave_WarpTo, &ScriptSlave::WarpTo },
	{ &EV_ScriptSlave_MoveTo, &ScriptSlave::MoveToEvent },
	{ &EV_ScriptSlave_JumpToPosition, &ScriptSlave::JumpTo },
	{ &EV_ScriptSlave_MoveToPosition, &ScriptSlave::MoveToEvent },
	{ &EV_ScriptSlave_Speed, &ScriptSlave::SetSpeed },
	{ &EV_ScriptSlave_Time, &ScriptSlave::SetTime },
	{ &EV_ScriptSlave_MoveUp, &ScriptSlave::MoveUp },
	{ &EV_ScriptSlave_MoveDown, &ScriptSlave::MoveDown },
	{ &EV_ScriptSlave_MoveNorth, &ScriptSlave::MoveNorth },
	{ &EV_ScriptSlave_MoveSouth, &ScriptSlave::MoveSouth },
	{ &EV_ScriptSlave_MoveEast, &ScriptSlave::MoveEast },
	{ &EV_ScriptSlave_MoveWest, &ScriptSlave::MoveWest },
	{ &EV_ScriptSlave_MoveForward, &ScriptSlave::MoveForward },
	{ &EV_ScriptSlave_MoveBackward, &ScriptSlave::MoveBackward },
	{ &EV_ScriptSlave_MoveLeft, &ScriptSlave::MoveLeft },
	{ &EV_ScriptSlave_MoveRight, &ScriptSlave::MoveRight },
	{ &EV_ScriptSlave_RotateXDownTo, &ScriptSlave::RotateXdownto },
	{ &EV_ScriptSlave_RotateYDownTo, &ScriptSlave::RotateYdownto },
	{ &EV_ScriptSlave_RotateZDownTo, &ScriptSlave::RotateZdownto },
	{ &EV_ScriptSlave_RotateXUpTo, &ScriptSlave::RotateXupto },
	{ &EV_ScriptSlave_RotateYUpTo, &ScriptSlave::RotateYupto },
	{ &EV_ScriptSlave_RotateZUpTo, &ScriptSlave::RotateZupto },
	{ &EV_ScriptSlave_RotateXDown, &ScriptSlave::RotateXdown },
	{ &EV_ScriptSlave_RotateYDown, &ScriptSlave::RotateYdown },
	{ &EV_ScriptSlave_RotateZDown, &ScriptSlave::RotateZdown },
	{ &EV_ScriptSlave_RotateXUp, &ScriptSlave::RotateXup },
	{ &EV_ScriptSlave_RotateYUp, &ScriptSlave::RotateYup },
	{ &EV_ScriptSlave_RotateZUp, &ScriptSlave::RotateZup },
	{ &EV_ScriptSlave_RotateX, &ScriptSlave::RotateX },
	{ &EV_ScriptSlave_RotateY, &ScriptSlave::RotateY },
	{ &EV_ScriptSlave_RotateZ, &ScriptSlave::RotateZ },
	{ &EV_ScriptSlave_RotateAxisDownTo, &ScriptSlave::RotateAxisdownto },
	{ &EV_ScriptSlave_RotateAxisUpTo, &ScriptSlave::RotateAxisupto },
	{ &EV_ScriptSlave_RotateAxisDown, &ScriptSlave::RotateAxisdown },
	{ &EV_ScriptSlave_RotateAxisUp, &ScriptSlave::RotateAxisup },
	{ &EV_ScriptSlave_RotateAxis, &ScriptSlave::RotateZ },
	{ &EV_ScriptSlave_OnTouch, &ScriptSlave::OnTouch },
	{ &EV_ScriptSlave_NoTouch, &ScriptSlave::NoTouch },
	{ &EV_ScriptSlave_OnUse, &ScriptSlave::OnUse },
	{ &EV_ScriptSlave_NoUse, &ScriptSlave::NoUse },
	{ &EV_ScriptSlave_OnBlock, &ScriptSlave::OnBlock },
	{ &EV_ScriptSlave_NoBlock, &ScriptSlave::NoBlock },
	{ &EV_ScriptSlave_OnTrigger, &ScriptSlave::OnTrigger },
	{ &EV_ScriptSlave_NoTrigger, &ScriptSlave::NoTrigger },
	{ &EV_ScriptSlave_OnDamage, &ScriptSlave::OnDamage },
	{ &EV_ScriptSlave_NoDamage, &ScriptSlave::NoDamage },
	{ &EV_ScriptSlave_SetDamage, &ScriptSlave::SetDamage },
	{ &EV_ScriptSlave_SetMeansOfDeath, &ScriptSlave::SetMeansOfDeath },
	{ &EV_ScriptSlave_SetDamageSpawn, &ScriptSlave::SetDamage },
	{ &EV_ScriptSlave_FollowPath, &ScriptSlave::FollowPath },
	{ &EV_ScriptSlave_EndPath, &ScriptSlave::EndPath },
	{ &EV_ScriptSlave_FollowingPath, &ScriptSlave::FollowingPath },
	{ &EV_Touch, &ScriptSlave::TouchFunc },
	{ &EV_Blocked, &ScriptSlave::BlockFunc },
	{ &EV_Activate, &ScriptSlave::TriggerFunc },
	{ &EV_Use, &ScriptSlave::UseFunc },
	{ &EV_ScriptSlave_MoveDone, &ScriptSlave::MoveEnd },
	{ &EV_Damage, &ScriptSlave::DamageFunc },
	{ &EV_ScriptSlave_RotateDownTo, &ScriptSlave::Rotatedownto },
	{ &EV_ScriptSlave_RotateUpTo, &ScriptSlave::Rotateupto },
	{ &EV_ScriptSlave_RotateTo, &ScriptSlave::Rotateto },
	{ &EV_ScriptSlave_Explode, &ScriptSlave::Explode },
	{ &EV_ScriptSlave_NotShootable, &ScriptSlave::NotShootable },
	{ &EV_ScriptSlave_OpenAreaPortal, &ScriptSlave::OpenPortal },
	{ &EV_ScriptSlave_CloseAreaPortal, &ScriptSlave::ClosePortal },
	{ &EV_ScriptSlave_PhysicsOn, &ScriptSlave::PhysicsOn },
	{ &EV_ScriptSlave_PhysicsOff, &ScriptSlave::PhysicsOff },
	{ &EV_ScriptSlave_PhysicsVelocity, &ScriptSlave::PhysicsVelocity },
	{ &EV_ScriptSlave_PlayerDistFade, &ScriptSlave::PlayerDistFade },
	{ &EV_ScriptSlave_AAccelX, &ScriptSlave::AAccelX },
	{ &EV_ScriptSlave_AAccelY, &ScriptSlave::AAccelY },
	{ &EV_ScriptSlave_AAccelZ, &ScriptSlave::AAccelZ },
	{ &EV_ScriptSlave_AccelX, &ScriptSlave::AccelX },
	{ &EV_ScriptSlave_AccelY, &ScriptSlave::AccelY },
	{ &EV_ScriptSlave_AccelZ, &ScriptSlave::AccelZ },
	{ &EV_ScriptSlave_Pendulum, &ScriptSlave::Pendulum },
	{ &EV_ScriptSlave_Bob, &ScriptSlave::Bob },
	{ &EV_ScriptSlave_ResetSlave, &ScriptSlave::ResetSlave },
	{ &EV_ScriptSlave_StopMotion, &ScriptSlave::StopMotion },
	{ NULL, NULL }
};
ScriptSlave::ScriptSlave() {
	if ( LoadingSavegame ) {
		// Archive function will setup all necessary data
		return;
	}
	// this is a normal entity
	edict->s.eType = ET_GENERAL;

	speed = 100;
	takedamage = DAMAGE_YES;
	waypoint = NULL;
	NewAngles = localangles;
	NewPos = localorigin;
	traveltime = 0;
	commandswaiting = qfalse;
	moving = qfalse;
	movethread = NULL;
	touchthread = NULL;
	blockthread = NULL;
	damagethread = NULL;
	triggerthread = NULL;
	usethread = NULL;
	splinePath = NULL;
	splineangles = qfalse;
	attack_finished = 0;

	dmg = 2;
	dmg_means_of_death = MOD_CRUSH;

	setMoveType( MOVETYPE_PUSH );
	setSolidType( SOLID_NOT );

	if ( spawnflags & 1 ) {
		PostEvent( EV_BecomeNonSolid, EV_POSTSPAWN );
	}
}

ScriptSlave::~ScriptSlave() {
	if ( splinePath ) {
		delete splinePath;
		splinePath = NULL;
	}
}

void ScriptSlave::NewOrders( Event *ev ) {
	// make sure position and angles are current
	NewAngles = localangles;
	NewPos = localorigin;
}

void ScriptSlave::BindEvent( Event *ev ) {
	Entity *ent;

	ent = ev->GetEntity( 1 );
	if ( ent ) {
		bind( ent );
	}

	// make sure position and angles are current
	NewAngles = localangles;
	NewPos = localorigin;
}

void ScriptSlave::EventUnbind( Event *ev ) {
	unbind();

	// make sure position and angles are current
	NewAngles = localangles;
	NewPos = localorigin;
}

void ScriptSlave::DoMove( Event *ev ) {
	float    dist;
	CThread *thread;
	Event   *event;

	thread = ev->GetThread();
	assert( thread );
	if ( thread && thread->WaitingFor( this ) ) {
		if ( movethread && ( movethread != thread ) ) {
			// warn the user
			ev->Error( "Overriding previous move commands for '%s'\n", TargetName() );

			// Yeah, we're not REALLY done, but we tell our old thread
			// that we are so that it doesn't wait forever
			event = new Event( EV_MoveDone );
			event->AddEntity( this );
			movethread->ProcessEvent( event );
		}

		movethread = thread;
	}

	if ( commandswaiting ) {
		if ( splinePath ) {
			if ( !moving ) {
				NoLerpThisFrame();
			}
			moving = qtrue;
			PostEvent( EV_ScriptSlave_FollowingPath, 0 );
		} else {
			float t = traveltime;
			if ( t == 0 ) {
				dist = Vector( NewPos - localorigin ).length();
				if ( dist != 0 ) {
					t = dist / speed;
				}
			}
			moving = qtrue;
			if ( ( accel_rate == vec_zero ) && ( aaccel_rate == vec_zero ) ) {
				LinearInterpolate( NewPos, NewAngles, t, EV_ScriptSlave_MoveDone );
			} else {
				Accelerate( accel_rate, aaccel_rate, t, EV_ScriptSlave_MoveDone );
			}
		}

		commandswaiting = qfalse;
	} else if ( movethread && ( movethread == thread ) && !moving ) {
		// No commands, so tell the master that we're done
		PostEvent( EV_ScriptSlave_MoveDone, 0 );
	}
}

void ScriptSlave::MoveEnd( Event *ev ) {
	Event *event;

	moving = qfalse;
	commandswaiting = qfalse;
	NewAngles = localangles;
	NewPos = localorigin;

	if ( movethread ) {
		event = new Event( EV_MoveDone );
		event->AddEntity( this );
		movethread->ProcessEvent( event );
		movethread = NULL;
	}
}

void ScriptSlave::SetAnglesEvent( Event *ev ) {
	commandswaiting = qtrue;
	setAngles( ev->GetVector( 1 ) );
	NewAngles = localangles;
}

void ScriptSlave::SetAngleEvent( Event *ev ) {
	float angle;

	angle = ev->GetFloat( 1 );
	if ( angle == -1 ) {
		ForwardDir = Vector( 0, 0, 90 );
	} else if ( angle == -2 ) {
		ForwardDir = Vector( 0, 0, -90 );
	} else {
		ForwardDir = Vector( 0, angle, 0 );
	}
}

void ScriptSlave::SetModelEvent( Event *ev ) {
	const char *m;

	m = ev->GetString( 1 );

	setModel( m );
	showModel();

	if ( !edict->s.modelindex ) {
		hideModel();
		setSolidType( SOLID_NOT );
	} else if ( !m || strstr( m, ".tik" ) ) {
		setSolidType( SOLID_BBOX );
	} else if ( strstr( m, ".spr" ) ) {
		setSolidType( SOLID_NOT );
	} else {
		setSolidType( SOLID_BSP );
	}
}

void ScriptSlave::TriggerEvent( Event *ev ) {
	Entity *ent;
	Event  *e;
	str     name;

	name = ev->GetString( 1 );
	ent = G_FindTarget( NULL, name.c_str() );
	if ( ent ) {
		SetTarget( ent->TargetName() );

		e = new Event( EV_Trigger_ActivateTargets );
		//fixme
		//get "other"
		e->AddEntity( world );
		ProcessEvent( e );
	} else {
		str badname;

		badname = ev->GetString( 1 );
		gi.DPrintf( "Invalid entity reference '%s'.\n", badname.c_str() );
	}
}

void ScriptSlave::GotoNextWaypoint( Event *ev ) {
	commandswaiting = qtrue;

	if ( !waypoint ) {
		ev->Error( "%s is currently not at a waypoint", TargetName() );
		return;
	}

	waypoint = (Waypoint *)G_FindTarget( NULL, waypoint->Target() );
	if ( !waypoint ) {
		ev->Error( "%s could not find waypoint %s", TargetName(), waypoint->Target() );
		return;
	} else {
		NewPos = waypoint->origin;
	}
}

void ScriptSlave::JumpTo( Event *ev ) {
	Entity *part;

	//
	// see if it is a vector
	//
	if ( ev->IsVectorAt( 1 ) ) {
		NewPos = ev->GetVector( 1 );
		if ( bindmaster ) {
			localorigin = bindmaster->getLocalVector( NewPos - bindmaster->origin );
		} else {
			localorigin = NewPos;
		}

		for ( part = this; part; part = part->teamchain ) {
			part->setOrigin();
			part->origin.copyTo( part->edict->s.origin2 );
			part->edict->s.renderfx |= RF_FRAMELERP;
			part->NoLerpThisFrame();
		}
	} else {
		waypoint = (Waypoint *)ev->GetEntity( 1 );
		if ( waypoint ) {
			NewPos = waypoint->localorigin;
			if ( bindmaster ) {
				localorigin = bindmaster->getLocalVector( NewPos - bindmaster->origin );
			} else {
				localorigin = NewPos;
			}

			for ( part = this; part; part = part->teamchain ) {
				part->setOrigin();
				part->origin.copyTo( part->edict->s.origin2 );
				part->edict->s.renderfx |= RF_FRAMELERP;
				part->NoLerpThisFrame();
			}
		}
	}
}

void ScriptSlave::WarpTo( Event *ev ) {
	Vector    pos;
	Entity   *ent;
	PathNode *node;

	if ( ev->IsVectorAt( 1 ) ) {
		pos = ev->GetVector( 1 );
	} else {
		ent = ev->GetEntity( 1 );
		if ( ent ) {
			pos = ent->localorigin;
		} else {
			node = AI_FindNode( ev->GetString( 1 ) );
			if ( node ) {
				pos = node->origin;
				setAngles( node->angles );
			} else {
				ev->Error( "Couldn't find any object or pathnode named '%s'.", ev->GetString( 1 ) );
				return;
			}
		}
	}

	if ( bindmaster ) {
		localorigin = bindmaster->getLocalVector( pos - bindmaster->origin );
	} else {
		localorigin = pos;
	}

	for ( ent = this; ent; ent = ent->teamchain ) {
		ent->setOrigin();
		ent->origin.copyTo( ent->edict->s.origin2 );
		ent->edict->s.renderfx |= RF_FRAMELERP;
		ent->NoLerpThisFrame();
	}
}

void ScriptSlave::MoveToEvent( Event *ev ) {
	commandswaiting = qtrue;

	//
	// see if it is a vector
	//
	if ( ev->IsVectorAt( 1 ) ) {
		NewPos = ev->GetVector( 1 );
	} else {
		waypoint = (Waypoint *)ev->GetEntity( 1 );
		if ( waypoint ) {
			NewPos = waypoint->origin;
		}
	}
}

void ScriptSlave::SetSpeed( Event *ev ) {
	speed = ev->GetFloat( 1 );
	traveltime = 0;
}

void ScriptSlave::SetTime( Event *ev ) {
	traveltime = ev->GetFloat( 1 );
}

// Relative move commands

void ScriptSlave::MoveUp( Event *ev ) {
	commandswaiting = qtrue;
	NewPos[2] += ev->GetFloat( 1 );
}

void ScriptSlave::MoveDown( Event *ev ) {
	commandswaiting = qtrue;
	NewPos[2] -= ev->GetFloat( 1 );
}

void ScriptSlave::MoveNorth( Event *ev ) {
	commandswaiting = qtrue;
	NewPos[1] += ev->GetFloat( 1 );
}

void ScriptSlave::MoveSouth( Event *ev ) {
	commandswaiting = qtrue;
	NewPos[1] -= ev->GetFloat( 1 );
}

void ScriptSlave::MoveEast( Event *ev ) {
	commandswaiting = qtrue;
	NewPos[0] += ev->GetFloat( 1 );
}

void ScriptSlave::MoveWest( Event *ev ) {
	commandswaiting = qtrue;
	NewPos[0] -= ev->GetFloat( 1 );
}

void ScriptSlave::MoveForward( Event *ev ) {
	Vector v;
	Vector t;

	commandswaiting = qtrue;

	t = NewAngles + ForwardDir;
	t.AngleVectors( &v, NULL, NULL );

	NewPos += v * ev->GetFloat( 1 );
}

void ScriptSlave::MoveBackward( Event *ev ) {
	Vector v;
	Vector t;

	commandswaiting = qtrue;

	t = NewAngles + ForwardDir;
	t.AngleVectors( &v, NULL, NULL );

	NewPos -= v * ev->GetFloat( 1 );
}

void ScriptSlave::MoveLeft( Event *ev ) {
	Vector v;
	Vector t;

	commandswaiting = qtrue;

	t = NewAngles + ForwardDir;
	t.AngleVectors( NULL, &v, NULL );

	NewPos += v * ev->GetFloat( 1 );
}

void ScriptSlave::MoveRight( Event *ev ) {
	Vector t;
	Vector v;

	commandswaiting = qtrue;

	t = NewAngles + ForwardDir;
	t.AngleVectors( NULL, &v, NULL );

	NewPos -= v * ev->GetFloat( 1 );
}

// exact rotate commands

void ScriptSlave::RotateXdownto( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[0] = ev->GetFloat( 1 );
	if ( localangles[0] < NewAngles[0] )
		NewAngles[0] -= 360;
}

void ScriptSlave::RotateYdownto( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[1] = ev->GetFloat( 1 );
	if ( localangles[1] < NewAngles[1] )
		NewAngles[1] -= 360;
}

void ScriptSlave::RotateZdownto( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[2] = ev->GetFloat( 1 );
	if ( localangles[2] < NewAngles[2] )
		NewAngles[2] -= 360;
}

void ScriptSlave::RotateAxisdownto( Event *ev ) {
	int axis;

	commandswaiting = qtrue;
	axis = ev->GetInteger( 1 );
	NewAngles[axis] = ev->GetFloat( 2 );
	if ( localangles[axis] < NewAngles[axis] )
		NewAngles[axis] -= 360;
}

void ScriptSlave::RotateXupto( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[0] = ev->GetFloat( 1 );
	if ( localangles[0] > NewAngles[0] )
		NewAngles[0] += 360;
}

void ScriptSlave::RotateYupto( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[1] = ev->GetFloat( 1 );
	if ( localangles[1] > NewAngles[1] )
		NewAngles[1] += 360;
}

void ScriptSlave::RotateZupto( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[2] = ev->GetFloat( 1 );
	if ( localangles[2] > NewAngles[2] )
		NewAngles[2] += 360;
}

void ScriptSlave::RotateAxisupto( Event *ev ) {
	int axis;

	commandswaiting = qtrue;
	axis = ev->GetInteger( 1 );
	NewAngles[axis] = ev->GetFloat( 2 );
	if ( localangles[axis] > NewAngles[axis] )
		NewAngles[axis] += 360;
}

// full vector rotation

void ScriptSlave::Rotatedownto( Event *ev ) {
	Vector ang;
	commandswaiting = qtrue;

	ang = ev->GetVector( 1 );

	NewAngles[0] = ang[0];
	if ( NewAngles[0] > localangles[0] ) {
		NewAngles[0] -= 360;
	}
	NewAngles[1] = ang[1];
	if ( NewAngles[1] > localangles[1] ) {
		NewAngles[1] -= 360;
	}
	NewAngles[2] = ang[2];
	if ( NewAngles[2] > localangles[2] ) {
		NewAngles[2] -= 360;
	}
}

void ScriptSlave::Rotateupto( Event *ev ) {
	Vector ang;
	commandswaiting = qtrue;

	ang = ev->GetVector( 1 );

	NewAngles[0] = ang[0];
	if ( NewAngles[0] < localangles[0] ) {
		NewAngles[0] += 360;
	}
	NewAngles[1] = ang[1];
	if ( NewAngles[1] < localangles[1] ) {
		NewAngles[1] += 360;
	}
	NewAngles[2] = ang[2];
	if ( NewAngles[2] < localangles[2] ) {
		NewAngles[2] += 360;
	}
}

void ScriptSlave::Rotateto( Event *ev ) {
	Vector ang;
	commandswaiting = qtrue;

	ang = ev->GetVector( 1 );

	NewAngles = ang;
}

// Relative rotate commands

void ScriptSlave::RotateXdown( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[0] = localangles[0] - ev->GetFloat( 1 );
}

void ScriptSlave::RotateYdown( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[1] = localangles[1] - ev->GetFloat( 1 );
}

void ScriptSlave::RotateZdown( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[2] = localangles[2] - ev->GetFloat( 1 );
}

void ScriptSlave::RotateAxisdown( Event *ev ) {
	int axis;
	commandswaiting = qtrue;

	axis = ev->GetInteger( 1 );
	NewAngles[axis] = localangles[axis] - ev->GetFloat( 2 );
}

void ScriptSlave::RotateXup( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[0] = localangles[0] + ev->GetFloat( 1 );
}

void ScriptSlave::RotateYup( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[1] = localangles[1] + ev->GetFloat( 1 );
}

void ScriptSlave::RotateZup( Event *ev ) {
	commandswaiting = qtrue;
	NewAngles[2] = localangles[2] + ev->GetFloat( 1 );
}

void ScriptSlave::RotateAxisup( Event *ev ) {
	int axis;
	commandswaiting = qtrue;

	axis = ev->GetInteger( 1 );
	NewAngles[axis] = localangles[axis] + ev->GetFloat( 2 );
}

void ScriptSlave::RotateX( Event *ev ) {
	avelocity[0] = ev->GetFloat( 1 );
}

void ScriptSlave::RotateY( Event *ev ) {
	avelocity[1] = ev->GetFloat( 1 );
}

void ScriptSlave::RotateZ( Event *ev ) {
	avelocity[2] = ev->GetFloat( 1 );
}

void ScriptSlave::RotateAxis( Event *ev ) {
	int axis;

	axis = ev->GetInteger( 1 );
	avelocity[axis] = ev->GetFloat( 2 );
}

void ScriptSlave::OnTouch( Event *ev ) {
	const char *jumpto;

	touchlabel = "";

	jumpto = ev->GetString( 1 );
	touchthread = ev->GetThread();

	assert( jumpto && touchthread );
	if ( touchthread && !touchthread->labelExists( jumpto ) ) {
		ev->Error( "Label '%s' not found", jumpto );
		return;
	}

	// if it isn't solid than we need to change it to a trigger
	if ( getSolidType() == SOLID_NOT ) {
		setSolidType( SOLID_TRIGGER );
	}

	touchlabel = jumpto;
}

void ScriptSlave::NoTouch( Event *ev ) {
	touchlabel = "";
	// if it is a trigger than it wasn't solid, so restore that condition
	if ( getSolidType() == SOLID_TRIGGER ) {
		setSolidType( SOLID_NOT );
	}
}

void ScriptSlave::TouchFunc( Event *ev ) {
	Event  *e;
	Entity *other;

	if ( touchlabel.length() ) {
		// since we use a SafePtr, the thread pointer will be NULL if the thread has ended
		// so we should just clear our label and continue
		if ( !touchthread ) {
			touchlabel = "";
			return;
		}

		other = ev->GetEntity( 1 );

		e = new Event( EV_ScriptThread_Callback );
		e->AddEntity( this );
		e->AddString( touchlabel );
		e->AddEntity( other );
		touchthread->ProcessEvent( e );
	}
}

void ScriptSlave::OnBlock( Event *ev ) {
	const char *jumpto;

	blocklabel = "";

	jumpto = ev->GetString( 1 );
	blockthread = ev->GetThread();

	assert( jumpto && blockthread );
	if ( blockthread && !blockthread->labelExists( jumpto ) ) {
		ev->Error( "Label '%s' not found", jumpto );
		return;
	}

	blocklabel = jumpto;
}

void ScriptSlave::NoBlock( Event *ev ) {
	blocklabel = "";
}

void ScriptSlave::BlockFunc( Event *ev ) {
	Event  *e;
	Entity *other;

	other = ev->GetEntity( 1 );
	if ( level.time >= attack_finished ) {
		attack_finished = level.time + (float)0.5;
		if ( dmg != 0 ) {
			other->Damage( this, this, dmg, origin, vec_zero, vec_zero, 0, 0, dmg_means_of_death );
		}
	}

	if ( blocklabel.length() ) {
		// since we use a SafePtr, the thread pointer will be NULL if the thread has ended
		// so we should just clear our label and continue
		if ( !blockthread ) {
			blocklabel = "";
			return;
		}

		e = new Event( EV_ScriptThread_Callback );
		e->AddEntity( this );
		e->AddString( blocklabel );
		e->AddEntity( other );
		blockthread->ProcessEvent( e );
	}
}

void ScriptSlave::OnTrigger( Event *ev ) {
	const char *jumpto;

	triggerlabel = "";

	jumpto = ev->GetString( 1 );
	triggerthread = ev->GetThread();

	assert( jumpto && triggerthread );

	if ( triggerthread && !triggerthread->labelExists( jumpto ) ) {
		ev->Error( "Label '%s' not found", jumpto );
		return;
	}

	triggerlabel = jumpto;
}

void ScriptSlave::NoTrigger( Event *ev ) {
	triggerlabel = "";
}

void ScriptSlave::TriggerFunc( Event *ev ) {
	Event  *e;
	Entity *other;

	if ( triggerlabel.length() ) {
		// since we use a SafePtr, the thread pointer will be NULL if the thread has ended
		// so we should just clear our label and continue
		if ( !triggerthread ) {
			triggerlabel = "";
			return;
		}

		other = ev->GetEntity( 1 );

		e = new Event( EV_ScriptThread_Callback );
		e->AddEntity( this );
		e->AddString( triggerlabel );
		e->AddEntity( other );

		triggerthread->ProcessEvent( e );
	}
}

void ScriptSlave::OnUse( Event *ev ) {
	const char *jumpto;

	uselabel = "";

	jumpto = ev->GetString( 1 );
	usethread = ev->GetThread();

	assert( jumpto && usethread );

	if ( usethread && !usethread->labelExists( jumpto ) ) {
		ev->Error( "Label '%s' not found", jumpto );
		return;
	}

	uselabel = jumpto;
}

void ScriptSlave::NoUse( Event *ev ) {
	uselabel = "";
}

void ScriptSlave::UseFunc( Event *ev ) {
	Event  *e;
	Entity *other;

	other = ev->GetEntity( 1 );

	if ( key.length() ) {
		if ( !other->isSubclassOf( Sentient ) || !( ( (Sentient *)other )->HasItem( key.c_str() ) ) ) {
			Item     *item;
			ClassDef *cls;

			cls = getClass( key.c_str() );
			if ( !cls ) {
				gi.DPrintf( "No item named '%s'\n", key.c_str() );
				return;
			}
			item = (Item *)cls->newInstance();
			item->CancelEventsOfType( EV_Item_DropToFloor );
			item->CancelEventsOfType( EV_Remove );
			item->ProcessPendingEvents();
			gi.centerprintf( other->edict, "You need the %s", item->getName().c_str() );
			delete item;
			return;
		}
	}

	if ( uselabel.length() ) {
		// since we use a SafePtr, the thread pointer will be NULL if the thread has ended
		// so we should just clear our label and continue
		if ( !usethread ) {
			uselabel = "";
			return;
		}

		e = new Event( EV_ScriptThread_Callback );
		e->AddEntity( this );
		e->AddString( uselabel );
		e->AddEntity( other );

		usethread->ProcessEvent( e );
	}
}

void ScriptSlave::OnDamage( Event *ev ) {
	const char *jumpto;

	damagelabel = "";

	jumpto = ev->GetString( 1 );
	damagethread = ev->GetThread();

	assert( jumpto && damagethread );

	if ( damagethread && !damagethread->labelExists( jumpto ) ) {
		ev->Error( "Label '%s' not found", jumpto );
		return;
	}

	damagelabel = jumpto;
}

void ScriptSlave::NoDamage( Event *ev ) {
	damagelabel = "";
}

void ScriptSlave::DamageFunc( Event *ev ) {
	Event  *e;
	Entity *attacker;
	Vector  position;
	Vector  direction;

	if ( damagelabel.length() ) {
		// since we use a SafePtr, the thread pointer will be NULL if the thread has ended
		// so we should just clear our label and continue
		if ( !damagethread ) {
			damagelabel = "";
			return;
		}

		attacker = ev->GetEntity( 3 );

		e = new Event( EV_ScriptThread_Callback );
		e->AddEntity( this );
		e->AddString( damagelabel );
		e->AddEntity( attacker );

		position = ev->GetVector( 4 );
		direction = ev->GetVector( 5 );

		damagethread->ProcessEvent( e );
	}
}

void ScriptSlave::SetDamage( Event *ev ) {
	dmg = ev->GetInteger( 1 );
}

void ScriptSlave::SetMeansOfDeath( Event *ev ) {
	dmg_means_of_death = MOD_string_to_int( ev->GetString( 1 ) );
}

void ScriptSlave::CreatePath( SplinePath *path, splinetype_t type ) {
	SplinePath *node;

	if ( !splinePath ) {
		splinePath = new BSpline;
	}

	splinePath->Clear();
	splinePath->SetType( type );
	currentNode = path;
	loopNode = NULL;

	node = path;
	while ( node != NULL ) {
		splinePath->AppendControlPoint( node->origin, node->angles, node->speed );
		if ( node->GetLoop() && ( type == SPLINE_LOOP ) ) {
			loopNode = node->GetLoop();
		}
		node = node->GetNext();

		if ( node == path ) {
			break;
		}
	}
}

void ScriptSlave::FollowPath( Event *ev ) {
	int         i, argnum;
	Entity     *ent;
	const char *token;
	SplinePath *path;
	qboolean    clamp;
	float       starttime;

	ent = ev->GetEntity( 1 );
	lastsplinenode = 0;
	splinenode = 0;
	argnum = 2;
	starttime = -2;
	clamp = qtrue;
	ignoreangles = qfalse;
	splineangles = qtrue;
	for ( i = argnum; i <= ev->NumArgs(); i++ ) {
		token = ev->GetString( i );
		if ( !Q_stricmp( token, "ignoreangles" ) ) {
			ignoreangles = qtrue;
		} else if ( !Q_stricmp( token, "normalangles" ) ) {
			splineangles = qfalse;
		} else if ( !Q_stricmp( token, "loop" ) ) {
			clamp = qfalse;
		} else if ( IsNumeric( token ) ) {
			starttime = atof( token );
		} else {
			ev->Error( "Unknown followpath command %s.", token );
		}
	}
	if ( ent && ent->isSubclassOf( SplinePath ) ) {
		commandswaiting = qtrue;
		path = (SplinePath *)ent;
		if ( clamp )
			CreatePath( path, SPLINE_CLAMP );
		else
			CreatePath( path, SPLINE_LOOP );

		currentNode = path;
		if ( currentNode->thread != "" ) {
			if ( !ExecuteThread( currentNode->thread, qtrue ) ) {
				gi.Error( ERR_DROP, "Scriptslave could not start thread '%s' from info_splinepath '%s'\n",
					currentNode->thread.c_str(), currentNode->targetname.c_str() );
			}
		}

		if ( currentNode->triggertarget != "" ) {
			Entity *ent;
			Event  *event;

			ent = G_FindTarget( NULL, currentNode->triggertarget.c_str() );
			while ( ent ) {
				event = new Event( EV_Activate );
				event->AddEntity( this );
				ent->PostEvent( event, 0 );
				ent = G_FindTarget( ent, currentNode->triggertarget.c_str() );
			}
		}

		splineTime = starttime;
		CancelEventsOfType( EV_ScriptSlave_FollowingPath );
		if ( !ignoreangles ) {
			avelocity = vec_zero;
		}
		velocity = vec_zero;
	}
}

void ScriptSlave::EndPath( Event *ev ) {
	if ( !splinePath )
		return;

	delete splinePath;
	splinePath = NULL;
	velocity = vec_zero;
	if ( !ignoreangles ) {
		avelocity = vec_zero;
	}
}

void ScriptSlave::FollowingPath( Event *ev ) {
	Vector pos;
	Vector orient;
	float  speed_multiplier;

	if ( !splinePath )
		return;

	if ( ( splinePath->GetType() == SPLINE_CLAMP ) && ( splineTime > ( splinePath->EndPoint() - 2 ) ) ) {
		delete splinePath;
		splinePath = NULL;
		velocity = vec_zero;
		if ( !ignoreangles ) {
			avelocity = vec_zero;
		}
		moving = qfalse;
		ProcessEvent( EV_ScriptSlave_MoveDone );
		return;
	}

	if ( lastsplinenode != splinenode ) {
		if ( currentNode ) {
			if ( splinenode > 1 ) {
				if ( currentNode->thread != "" ) {
					if ( !ExecuteThread( currentNode->thread, qtrue ) ) {
						gi.Error( ERR_DROP, "Scriptslave could not start thread '%s' from info_splinepath '%s'\n",
							currentNode->thread.c_str(), currentNode->targetname.c_str() );
					}
				}

				if ( currentNode->triggertarget != "" ) {
					Entity *ent;
					Event  *event;

					ent = G_FindTarget( NULL, currentNode->triggertarget.c_str() );
					while ( ent ) {
						event = new Event( EV_Activate );
						event->AddEntity( this );
						ent->PostEvent( event, 0 );
						ent = G_FindTarget( ent, currentNode->triggertarget.c_str() );
					}
				}
			}

			currentNode = currentNode->GetNext();
			if ( !currentNode )
				currentNode = loopNode;
		}
	}

	lastsplinenode = splinenode;

	speed_multiplier = splinePath->Eval( splineTime, pos, orient );

	splineTime += level.frametime * speed_multiplier;

	velocity = ( pos - origin ) * ( 1 / level.frametime );
	if ( !ignoreangles ) {
		if ( splineangles ) {
			avelocity = ( orient - angles ) * ( 1 / level.frametime );
		} else {
			float len;

			len = velocity.length();
			if ( len > 0.05 ) {
				Vector ang;
				Vector dir;
				float  aroll;

				aroll = avelocity[ROLL];
				dir = velocity * ( 1 / len );
				ang = dir.toAngles();
				avelocity = ( ang - angles ) * ( 1 / level.frametime );
				avelocity[ROLL] = aroll;
			} else
				avelocity = vec_zero;
		}
	}

	splinenode = (int)( splineTime + 2 );
	if ( splinenode < 0 )
		splinenode = 0;

	PostEvent( EV_ScriptSlave_FollowingPath, level.frametime );
}

void ScriptSlave::Explode( Event *ev ) {
	float damage;

	if ( ev->NumArgs() ) {
		damage = ev->GetFloat( 1 );
	} else {
		damage = 120.0f;
	}

	CreateExplosion( origin, damage, this, this, this );
}

void ScriptSlave::NotShootable( Event *ev ) {
	setContents( 0 );
}

void ScriptSlave::OpenPortal( Event *ev ) {
	gi.AdjustAreaPortalState( this->edict, qtrue );
}

void ScriptSlave::ClosePortal( Event *ev ) {
	gi.AdjustAreaPortalState( this->edict, qfalse );
}

void ScriptSlave::PhysicsOn( Event *ev ) {
	commandswaiting = qfalse;
	setMoveType( MOVETYPE_BOUNCE );
	setSolidType( SOLID_BBOX );
	velocity = "0 0 1";
	edict->clipmask = MASK_SOLID | CONTENTS_BODY;
}

void ScriptSlave::ResetSlave( Event *ev ) {
	edict->s.eType = ET_GENERAL;
	edict->s.pos.trType = TR_LERP;
	edict->s.apos.trType = TR_STATIONARY;
	VectorCopy( edict->s.pos.trBase, edict->s.origin );
	VectorCopy( edict->s.apos.trBase, edict->s.angles );
	VectorCopy( vec_zero, edict->s.apos.trBase );
	movetype = MOVETYPE_PUSH;
}

void ScriptSlave::StopMotion( Event *ev ) {
	velocity = vec_zero;
	avelocity = vec_zero;
	max_avelocity = vec_zero;
	max_velocity = vec_zero;
	aaccel_rate = vec_zero;
	accel_rate = vec_zero;
	StopAcceleration( qtrue, qtrue );
}

void ScriptSlave::PhysicsOff( Event *ev ) {
	Event *event;

	commandswaiting = qfalse;
	setMoveType( MOVETYPE_PUSH );
	edict->clipmask = 0;
	// become solid again
	event = new Event( EV_Model );
	event->AddString( model );
	PostEvent( event, 0 );
}

void ScriptSlave::PhysicsVelocity( Event *ev ) {
	velocity += ev->GetVector( 1 );
}

void ScriptSlave::PlayerDistFade( Event *ev ) {
	float      mindist;
	float      maxdist;
	float      dist;
	float      frac;
	int        alpha;
	int        i;
	gentity_t *ent;
	vec3_t     center;
	vec3_t     delta;

	edict->s.renderfx2 |= RF2_SKINCOLOR;
	mindist = ev->GetFloat( 1 );
	maxdist = ev->GetFloat( 2 );
	for ( i = 0; i < maxclients->integer; i++ ) {
		ent = &g_entities[i];
		if ( !ent || !ent->inuse || !ent->client || !ent->entity ) {
			continue;
		}

		VectorAdd( maxs, mins, center );
		VectorScale( center, 0.5, center );
		VectorSubtract( ent->entity->origin, center, delta );
		dist = VectorLength( delta );
		if ( dist <= mindist ) {
			alpha = 0;
		} else {
			if ( dist >= maxdist ) {
				alpha = 255;
			} else {
				frac = ( dist - mindist ) / ( maxdist - mindist );
				alpha = frac * 255;
			}

			if ( alpha ) {
				alpha += (float)( sin( level.time * 2 ) * 20 );
				if ( alpha > 255 ) {
					alpha = 255;
				} else if ( alpha < 0 ) {
					alpha = 0;
				}
			}
		}

		edict->s.skinNum = alpha;
		return;
	}
}

void ScriptSlave::AAccelX( Event *ev ) {
	commandswaiting = qtrue;
	aaccel_rate.x = ev->GetFloat( 1 );
	if ( ev->NumArgs() > 1 ) {
		max_avelocity.x = aaccel_rate.x * ev->GetFloat( 2 );
	} else {
		max_avelocity.x = 0;
	}
}

void ScriptSlave::AAccelY( Event *ev ) {
	commandswaiting = qtrue;
	aaccel_rate.y = ev->GetFloat( 1 );
	if ( ev->NumArgs() > 1 ) {
		max_avelocity.y = aaccel_rate.y * ev->GetFloat( 2 );
	} else {
		max_avelocity.x = 0;
	}
}

void ScriptSlave::AAccelZ( Event *ev ) {
	commandswaiting = qtrue;
	aaccel_rate.z = ev->GetFloat( 1 );
	if ( ev->NumArgs() > 1 ) {
		max_avelocity.z = aaccel_rate.z * ev->GetFloat( 2 );
	} else {
		max_avelocity.x = 0;
	}
}

void ScriptSlave::AccelX( Event *ev ) {
	commandswaiting = qtrue;
	accel_rate.x = ev->GetFloat( 1 );
	if ( ev->NumArgs() > 1 ) {
		max_velocity.x = accel_rate.x * ev->GetFloat( 2 );
	} else {
		max_velocity.x = 0;
	}
}

void ScriptSlave::AccelY( Event *ev ) {
	commandswaiting = qtrue;
	accel_rate.y = ev->GetFloat( 1 );
	if ( ev->NumArgs() > 1 ) {
		max_velocity.y = accel_rate.y * ev->GetFloat( 2 );
	} else {
		max_velocity.y = 0;
	}
}

void ScriptSlave::AccelZ( Event *ev ) {
	commandswaiting = qtrue;
	accel_rate.z = ev->GetFloat( 1 );
	if ( ev->NumArgs() > 1 ) {
		max_velocity.z = accel_rate.z * ev->GetFloat( 2 );
	} else {
		max_velocity.z = 0;
	}
}

void ScriptSlave::Pendulum( Event *ev ) {
	Vector amplitude = ev->GetVector( 1 );
	float  phase = ev->GetFloat( 2 );
	float  duration = ev->GetFloat( 4 );

	VectorCopy( edict->s.origin, edict->s.pos.trBase );
	VectorCopy( edict->s.origin, edict->currentOrigin );
	VectorCopy( edict->s.angles, edict->s.apos.trBase );
	edict->s.apos.trDuration = duration;
	edict->s.apos.trTime = level.inttime + edict->s.apos.trDuration * phase * 1000;
	edict->s.apos.trType = TR_SINE;
	VectorCopy( amplitude, edict->s.apos.trDelta );
	edict->s.eType = ET_MOVER;
	setMoveType( MOVETYPE_PENDULUM );
}

void ScriptSlave::Bob( Event *ev ) {
	int   axis;
	float amplitude;
	float phase;
	float duration;

	axis = ev->GetInteger( 1 );
	amplitude = ev->GetInteger( 2 );
	phase = ev->GetFloat( 3 );
	duration = ev->GetFloat( 5 );

	VectorCopy( edict->s.origin, edict->s.pos.trBase );
	VectorCopy( edict->s.origin, edict->currentOrigin );
	VectorCopy( edict->s.angles, edict->s.apos.trBase );
	edict->s.pos.trDuration = duration;
	edict->s.pos.trTime = edict->s.pos.trDuration * phase;
	edict->s.pos.trType = TR_SINE;
	if ( ( axis < 0 ) || ( axis > 2 ) ) {
		gi.DPrintf( "Invalid Bob Axis '%d'.\n", axis );
	} else {
		edict->s.pos.trDelta[axis] = amplitude;
	}
	edict->s.eType = ET_MOVER;
	setMoveType( MOVETYPE_BOB );
}


/*****************************************************************************/
/*QUAKED script_model (0 0.5 1) (0 0 0) (0 0 0) NOT_SOLID

******************************************************************************/

Event EV_ScriptModel_SetAnim
	(
	"anim",
	EV_DEFAULT,
	"s",
	"anim_name",
	"Sets the script model's animation"
	);

Event EV_ScriptModel_AnimOnce
	(
	"animonce",
	EV_DEFAULT,
	"s",
	"anim_name",
	"Sets the script model's animation but only plays it once"
	);

CLASS_DECLARATION( ScriptSlave, ScriptModel, "script_model" ) {
	{ &EV_Gib, &ScriptModel::GibEvent },
	{ &EV_SetAngle, &ScriptModel::SetAngleEvent },
	{ &EV_ScriptModel_SetAnim, &ScriptModel::SetAnimEvent },
	{ &EV_ScriptModel_AnimOnce, &ScriptModel::AnimOnceEvent },
	{ &EV_Model, &ScriptModel::SetModelEvent },
	{ NULL, NULL }
};
ScriptModel::ScriptModel() {
	// this is a tiki model
	edict->s.eType = ET_MODELANIM;
}

void ScriptModel::SetModelEvent( Event *ev ) {
	ScriptSlave::SetModelEvent( ev );

	if ( ( gi.IsModel( edict->s.modelindex ) ) && !mins.length() && !maxs.length() ) {
		gi.CalculateBounds( edict->s.modelindex, edict->s.scale, mins, maxs );
	}
}

void ScriptModel::SetAnimEvent( Event *ev ) {
	const char *animname;

	animname = ev->GetString( 1 );
	if ( animname && strlen( animname ) && gi.IsModel( edict->s.modelindex ) ) {
		int animnum;

		animnum = gi.Anim_NumForName( edict->s.modelindex, animname );
		if ( animnum >= 0 ) {
			NewAnim( animnum );
		}
	}
}

void ScriptModel::AnimOnceEvent( Event *ev ) {
	const char *animname;

	animname = ev->GetString( 1 );
	if ( animname && strlen( animname ) && gi.IsModel( edict->s.modelindex ) ) {
		RandomAnimate( animname, EV_StopAnimating );
	}
}

void ScriptModel::SetAngleEvent( Event *ev ) {
	float angle;

	angle = ev->GetFloat( 1 );
	if ( angle == -1 ) {
		ForwardDir = Vector( 0, 0, 90 );
		localangles = Vector( -90, 0, 0 );
	} else if ( angle == -2 ) {
		ForwardDir = Vector( 0, 0, -90 );
		localangles = Vector( 90, 0, 0 );
	} else {
		ForwardDir = Vector( 0, angle, 0 );
		localangles = Vector( 0, angle, 0 );
	}

	setAngles( localangles );
}

void ScriptModel::GibEvent( Event *ev ) {
	int   num, power;
	float scale;

	setSolidType( SOLID_NOT );
	hideModel();

	if ( !com_blood->integer ) {
		PostEvent( EV_Remove, 0 );
		return;
	}

	num = ev->GetInteger( 1 );
	power = ev->GetInteger( 2 );
	scale = ev->GetFloat( 3 );

	power = -power;

	if ( ev->NumArgs() > 3 ) {
		CreateGibs( this, power, scale, num, ev->GetString( 4 ) );
	} else {
		CreateGibs( this, power, scale, num );
	}

	PostEvent( EV_Remove, 0 );
}


/*****************************************************************************/
/*QUAKED script_origin (1.0 0 0) (-8 -8 -8) (8 8 8)

Used as an alternate origin for objects.  Bind the object to the script_origin
in order to simulate changing that object's origin.
******************************************************************************/

CLASS_DECLARATION( ScriptSlave, ScriptOrigin, "script_origin" ) {
	{ &EV_Model, &ScriptOrigin::SetModelEvent },
	{ NULL, NULL }
};
ScriptOrigin::ScriptOrigin() {
	setContents( 0 );
	setSolidType( SOLID_NOT );
}


/*****************************************************************************/
/*QUAKED script_skyorigin (1.0 0 0) ?

Used to specify the origin of a portal sky
******************************************************************************/

CLASS_DECLARATION( ScriptSlave, ScriptSkyOrigin, "script_skyorigin" ) {
	{ NULL, NULL }
};
ScriptSkyOrigin::ScriptSkyOrigin() {
	edict->s.renderfx |= RF_SKYORIGIN;
	setContents( 0 );
	setSolidType( SOLID_NOT );
}

