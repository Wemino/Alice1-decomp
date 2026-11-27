//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Behaviors used by the AI.
//

#include "g_local.h"
#include "behavior.h"
#include "actor.h"
#include "player.h"
#include "weaputils.h"
#include "beam.h"
#include "decals.h"
#include "doors.h"
#include "spawners.h"

Event EV_Behavior_Args
	(
	"args",
	EV_DEFAULT,
	"SSSSSS",
	"token1 token2 token3 token4 token5 token6",
	"Gives the current behavior arguments."
	);

Event EV_Behavior_AnimDone
	(
	"animdone",
	EV_DEFAULT,
	NULL,
	NULL,
	"Tells the behavior that the current animation is done, it is not meant to be called from script."
	);

void ( StandardMovement::*StandardMovement_setCanJump )( qboolean jump ) = &StandardMovement::setCanJump;
float ( StandardMovement::*StandardMovement_getMinHeight )( void ) = &StandardMovement::getMinHeight;

Vector ChooseRandomDirection( Actor &self, Vector previousdir, float *time, int disallowcontentsmask, qboolean usepitch );
/****************************************************************************

  Behavior Class Definition

****************************************************************************/

CLASS_DECLARATION( Listener, Behavior, NULL ) {
	{ NULL, NULL }
};
Behavior::Behavior() {
}

void Behavior::ShowInfo( Actor &self ) {
	if ( movegoal ) {
		gi.Printf( "movegoal: ( %f, %f, %f ) - '%s'\n",
			movegoal->origin.x, movegoal->origin.y, movegoal->origin.z, movegoal->targetname.c_str() );
	} else {
		gi.Printf( "movegoal: NULL\n" );
	}
}


void Behavior::Begin( Actor &self ) {
}

qboolean Behavior::Evaluate( Actor &self ) {
	return qfalse;
}

void Behavior::End( Actor &self ) {
}

/****************************************************************************

  Idle Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Idle, NULL ) {
	{ NULL, NULL }
};
void Idle::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nnexttwitch : %f\n", nexttwitch );
}

void Idle::Begin( Actor &self ) {
	current_target = NULL;
	seek.Begin( self );

	if ( self.target.length() && self.HasAnim( "walk" ) ) {
		current_target = G_FindTarget( NULL, self.target.c_str() );

		if ( current_target && current_target->isSubclassOf( Door ) )
			current_target = NULL;
		else if ( current_target )
			self.SetAnim( "walk" );
		else
			gi.DPrintf( "Target with name '%s' not found.\n", self.target.c_str() );
	}

	nexttwitch = level.time + 10 + G_Random( 30 );
}

qboolean Idle::Evaluate( Actor &self ) {
	if ( self.currentEnemy ) {
		return qtrue;
	}

	if ( current_target ) {
		if ( self.animname != "walk" )
			self.SetAnim( "walk" );

		seek.SetTargetPosition( current_target->origin );
		seek.SetTargetVelocity( vec_zero );
		seek.SetPosition( self.origin );
		seek.SetDir( self.orientation[0] );

		if ( !seek.Evaluate( self ) ) {
			current_target = G_FindTarget( current_target, current_target->target.c_str() );

			if ( !current_target ) {
				self.target = "";
				self.SetAnim( "idle" );
				nexttwitch = level.time + 10 + G_Random( 30 );
			} else {
				self.target = current_target->targetname;
			}
		}

		self.Accelerate( seek.steeringforce );
		return qtrue;
	}

	if ( nexttwitch < level.time ) {
		self.chattime += 10;
		nexttwitch = level.time + 10 + G_Random( 30 );
		self.AddStateFlag( STATE_FLAG_TWITCH );
		return qtrue;
	} else {
		self.Chatter( "snd_idle", 1 );
	}

	return qtrue;
}


void Idle::End( Actor &self ) {
	seek.End( self );
}

/****************************************************************************

  Pain Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Pain, NULL ) {
	{ &EV_Behavior_AnimDone, &Pain::AnimDone },
	{ NULL, NULL }
};
void Pain::SetPainAnim( Actor &self, int new_pain_type, int new_anim_number ) {
	str anim_name;

	// Determine which pain type to play

	if ( new_pain_type == PAIN_SMALL )
		anim_name = "pain_small";
	else
		anim_name = "pain";

	// Try to find the correct anim to play

	anim_name += new_anim_number;

	if ( !self.HasAnim( anim_name.c_str() ) ) {
		if ( new_pain_type == PAIN_SMALL )
			anim_name = "pain_small1";
		else
			anim_name = "pain1";

		pain_anim_number = 1;
	}

	anim_done = qfalse;

	// Play the animation if we can

	if ( !self.HasAnim( anim_name.c_str() ) )
		anim_done = qtrue;
	else
		self.SetAnim( anim_name.c_str(), EV_Actor_NotifyBehavior );
}

int Pain::GetNumberOfPainAnims( Actor &self, int new_pain_type ) {
	str anim_name;
	str real_anim_name;
	int i;


	// Determine base animation name

	if ( new_pain_type == PAIN_SMALL )
		anim_name = "pain_small";
	else
		anim_name = "pain";

	// Find how many pain animations we have

	for ( i = 1; i < 10; i++ ) {
		real_anim_name = anim_name + i;

		if ( !self.HasAnim( real_anim_name.c_str() ) )
			return ( i - 1 );
	}

	return 9;
}

void Pain::Begin( Actor &self ) {
	str anim_name;
	int num_pain_anims;

	num_pain_anims = GetNumberOfPainAnims( self, self.pain_type );

	pain_anim_number = (int)G_Random( num_pain_anims ) + 1;

	// Figure out which type of pain to do

	if ( self.pain_type == PAIN_SMALL )
		SetPainAnim( self, PAIN_SMALL, pain_anim_number );
	else
		SetPainAnim( self, PAIN_BIG, pain_anim_number );

	current_pain_type = self.pain_type;
	number_of_pains = 1;

	// Make sure we don't have pain any more

	self.state_flags &= ~STATE_FLAG_SMALL_PAIN;
	self.state_flags &= ~STATE_FLAG_IN_PAIN;

	max_pains = (int)G_Random( 4 ) + 4;
}


void Pain::AnimDone( Event *ev ) {
	anim_done = qtrue;
}

qboolean Pain::Evaluate( Actor &self ) {
	str anim_name;

	if ( self.state_flags & STATE_FLAG_SMALL_PAIN ) {
		// See if we should play another pain animation

		if ( self.means_of_death != MOD_FIRE && self.means_of_death != MOD_ON_FIRE && self.means_of_death != MOD_FIRE_BLOCKABLE ) {
			if ( self.pain_type == PAIN_SMALL && current_pain_type == PAIN_SMALL && number_of_pains < max_pains ) {
				pain_anim_number++;

				number_of_pains++;

				SetPainAnim( self, PAIN_SMALL, pain_anim_number );
			} else if ( self.pain_type == PAIN_BIG ) {
				pain_anim_number++;

				current_pain_type = PAIN_BIG;

				SetPainAnim( self, PAIN_BIG, pain_anim_number );
			}
		}

		// Reset pain stuff

		self.state_flags &= ~STATE_FLAG_SMALL_PAIN;
		self.state_flags &= ~STATE_FLAG_IN_PAIN;
	}

	// If the pain animation has finished, then we are done

	if ( anim_done )
		return qfalse;

	return qtrue;
}

void Pain::End( Actor &self ) {
	self.bullet_hits = 0;
}

/****************************************************************************

  Watch Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Watch, NULL ) {
	{ &EV_Behavior_Args, &Watch::SetArgs },
	{ NULL, NULL }
};
Watch::Watch() {
	turn_speed = 360;
}

void Watch::SetArgs( Event *ev ) {
	turn_speed = ev->GetFloat( 1 );
}

void Watch::Begin( Actor &self ) {
	ent_to_watch = self.currentEnemy;

	old_turn_speed = self.turnspeed;
	self.turnspeed = turn_speed;
	seek.Begin( self );
}

qboolean Watch::Evaluate( Actor &self ) {
	Vector dir;

	if ( !ent_to_watch )
		return qfalse;

	if ( self.IsEntityAlive( ent_to_watch ) ) {
		self.angles.AngleVectors( &dir );

		seek.SetTargetPosition( ent_to_watch->centroid );
		seek.SetTargetVelocity( vec_zero );
		seek.SetPosition( self.centroid );
		seek.SetDir( dir );
		seek.Evaluate( self );

		self.Accelerate( seek.steeringforce );
	}

	return qtrue;
}


void Watch::End( Actor &self ) {
	self.turnspeed = old_turn_speed;
	seek.End( self );
}

/****************************************************************************

  Turn Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Turn, NULL ) {
	{ &EV_Behavior_Args, &Turn::SetArgs },
	{ NULL, NULL }
};
Turn::Turn() {
	turn_speed = 5;
}

void Turn::SetArgs( Event *ev ) {
	turn_speed = ev->GetFloat( 1 );
}

Aim::Aim() {
}


void Turn::Begin( Actor &self ) {
}

qboolean Turn::Evaluate( Actor &self ) {
	self.angles[YAW] += turn_speed;

	self.setAngles( self.angles );

	return qtrue;
}

void Turn::End( Actor &self ) {
}

/****************************************************************************

  Aim Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Aim, NULL ) {
	{ NULL, NULL }
};
void Aim::SetTarget( Entity *ent ) {
	target = ent;
}

void Aim::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nseek:\n" );
	seek.ShowInfo( self );
	if ( target ) {
		gi.Printf( "\ntarget : #%d '%s'\n", target->entnum, target->targetname.c_str() );
	} else {
		gi.Printf( "\ntarget : NULL\n" );
	}
}


void Aim::Begin( Actor &self ) {
	seek.Begin( self );
}

qboolean Aim::Evaluate( Actor &self ) {
	Vector dir;
	Vector ang;
	Vector pos;

	if ( !target ) {
		return qfalse;
	}

	//
	// get my gun pos
	//

	// Fixme ?
	//pos = self.GunPosition();
	//ang = self.MyGunAngles( pos, false );
	pos = self.centroid;
	ang = self.angles;
	ang.AngleVectors( &dir, NULL, NULL );

	seek.SetTargetPosition( target->centroid );
	seek.SetTargetVelocity( target->velocity );
	seek.SetPosition( self.centroid );
	seek.SetDir( dir );
	seek.SetMaxSpeed( 1400 + skill->value * 600 );
	seek.Evaluate( self );

	// Fixme?
	/* if ( ( fabs( seek.steeringforce.y ) > 5 ) && ( self.enemyRange > RANGE_MELEE ) )
		{
		seek.steeringforce.y *= 2;
		} */

	self.Accelerate( seek.steeringforce );
	if ( seek.steeringforce.y < 0.25f ) {
		// dead on
		return qfalse;
	}

	return qtrue;
}

void Aim::End( Actor &self ) {
	seek.End( self );
}

/****************************************************************************

  TurnTo Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, TurnTo, NULL ) {
	{ &EV_Behavior_AnimDone, &TurnTo::AnimDone },
	{ NULL, NULL }
};
TurnTo::TurnTo() {
	dir = Vector( 1, 0, 0 );
	mode = 0;
	ent = NULL;
	yaw = 0;
	anim_done = qtrue;
}


void TurnTo::SetDirection( float yaw ) {
	Vector ang;

	ang = Vector( 0, yaw, 0 );
	this->yaw = anglemod( yaw );
	ang.AngleVectors( &dir, NULL, NULL );
	dir *= 100;
	mode = 1;
}

void TurnTo::SetTarget( Entity *ent ) {
	this->ent = ent;
	mode = 2;
}

void TurnTo::AnimDone( Event *ev ) {
	anim_done = qtrue;
}

void TurnTo::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nseek:\n" );
	seek.ShowInfo( self );

	if ( ent ) {
		gi.Printf( "\nent: #%d '%s'\n", ent->entnum, ent->targetname.c_str() );
	} else {
		gi.Printf( "\nent: NULL\n" );
	}

	gi.Printf( "dir: ( %f, %f, %f )\n", dir.x, dir.y, dir.z );
	gi.Printf( "yaw: %f\n", yaw );
	gi.Printf( "mode: %d\n", mode );
}

void TurnTo::Begin( Actor &self ) {
	self.SetAnim( "idle" );
	seek.Begin( self );
}

qboolean TurnTo::Evaluate( Actor &self ) {
	Vector delta;
	float  ang;
	str    anim_name;
	Vector forward;


	switch ( mode ) {
	case 1:
		ang = angledist( yaw - self.angles.yaw() );
		if ( fabs( ang ) < 1 ) {
			self.Accelerate( Vector( 0, ang, 0 ) );

			// If turned all the way wait for animation to finish

			if ( anim_done || self.animname == "idle" )
				return qfalse;
			else
				return qtrue;
		}

		seek.SetTargetPosition( self.origin + dir );
		seek.SetTargetVelocity( vec_zero );
		break;

	case 2:
		if ( !ent ) {
			return qfalse;
		}

		delta = ent->origin - self.origin;
		yaw = delta.toYaw();

		seek.SetTargetPosition( ent->origin );
		seek.SetTargetVelocity( vec_zero );
		break;

	default:
		return qfalse;
	}

	seek.SetPosition( self.origin );

	self.angles.AngleVectors( &forward );
	seek.SetDir( forward );
	//seek.SetDir( self.movedir );

	seek.SetMaxSpeed( self.movespeed );
	seek.Evaluate( self );

	if ( seek.steeringforce[YAW] > 1 ) {
		anim_name = "turn_left";
		anim_done = qfalse;
	} else if ( seek.steeringforce[YAW] < -1 ) {
		anim_name = "turn_right";
		anim_done = qfalse;
	} else if ( anim_done ) {
		anim_name = "idle";
	} else {
		anim_name = self.animname;
	}

	if ( gi.Anim_NumForName( self.edict->s.modelindex, anim_name.c_str() ) != -1 ) {
		if ( anim_name != self.animname )
			self.SetAnim( anim_name.c_str(), EV_Actor_NotifyBehavior );
	} else {
		anim_done = qtrue;
	}

	self.Accelerate( seek.steeringforce );

	return qtrue;
}

void TurnTo::End( Actor &self ) {
	seek.End( self );
	self.SetAnim( "idle" );
}

/****************************************************************************

  HeadWatch Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, HeadWatch, NULL ) {
	{ &EV_Behavior_Args, &HeadWatch::SetArgs },
	{ NULL, NULL }
};
HeadWatch::HeadWatch() {
	max_speed = 10;
	forever = qtrue;
}

void HeadWatch::SetArgs( Event *ev ) {
	ent_to_watch = ev->GetEntity( 1 );

	if ( ev->NumArgs() > 1 )
		max_speed = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 )
		forever = (qboolean)ev->GetBoolean( 3 );
}

void HeadWatch::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}


void HeadWatch::Begin( Actor &self ) {
	self.SetControllerTag( ACTOR_HEAD_TAG, gi.Tag_NumForName( self.edict->s.modelindex, "Bip01 Head" ) );

	current_head_angles = self.GetControllerAngles( ACTOR_HEAD_TAG );

	self.SetActorFlag( ACTOR_FLAG_TURNING_HEAD, qtrue );
}

qboolean HeadWatch::Evaluate( Actor &self ) {
	Vector dir;
	Vector angles;
	int    tag_num;
	Vector tag_pos;
	Vector angles_diff;
	Vector watch_position;
	Actor *act = NULL;
	Vector change;

	if ( ent_to_watch ) {
		tag_num = gi.Tag_NumForName( self.edict->s.modelindex, "Bip01 Head" );

		if ( tag_num < 0 )
			return qfalse;

		self.GetTag( "Bip01 Head", &tag_pos );

		if ( ent_to_watch->isSubclassOf( Actor ) )
			act = (Actor *)(Entity *)ent_to_watch;

		if ( act && act->watch_offset != vec_zero ) {
			MatrixTransformVector( act->watch_offset, ent_to_watch->orientation, watch_position );
			watch_position += ent_to_watch->origin;
		} else {
			watch_position = ent_to_watch->centroid;
		}

		dir = watch_position - tag_pos;
		angles = dir.toAngles();

		angles_diff = angles - self.angles;
	} else {
		angles_diff = vec_zero;
	}

	angles_diff[YAW] = AngleNormalize180( angles_diff[YAW] );
	angles_diff[PITCH] = AngleNormalize180( angles_diff[PITCH] );

	// Make sure we don't turn neck too far

	if ( angles_diff[YAW] < -80 )
		angles_diff[YAW] = -80;
	else if ( angles_diff[YAW] > 80 )
		angles_diff[YAW] = 80;

	if ( angles_diff[PITCH] < -45 )
		angles_diff[PITCH] = -45;
	else if ( angles_diff[PITCH] > 45 )
		angles_diff[PITCH] = 45;

	angles_diff[ROLL] = 0;

	// Make sure we don't change our head angles too much at once

	change = angles_diff - current_head_angles;

	if ( change[YAW] > max_speed )
		angles_diff[YAW] = current_head_angles[YAW] + max_speed;
	else if ( change[YAW] < -max_speed )
		angles_diff[YAW] = current_head_angles[YAW] - max_speed;

	if ( change[PITCH] > max_speed )
		angles_diff[PITCH] = current_head_angles[PITCH] + max_speed;
	else if ( change[PITCH] < -max_speed )
		angles_diff[PITCH] = current_head_angles[PITCH] - max_speed;

	self.SetControllerAngles( ACTOR_HEAD_TAG, angles_diff );
	self.real_head_pitch = angles_diff[PITCH];

	current_head_angles = angles_diff;

	if ( !ent_to_watch && current_head_angles == vec_zero )
		return qfalse;

	if ( !forever && change[YAW] < max_speed && change[YAW] > -max_speed && change[PITCH] < max_speed && change[PITCH] > -max_speed )
		return qfalse;

	return qtrue;
}

void HeadWatch::End( Actor &self ) {
	// Snap head back into position if we have lost our target or we are doing a resethead

	if ( !ent_to_watch ) {
		self.SetControllerAngles( ACTOR_HEAD_TAG, vec_zero );
		self.real_head_pitch = 0;
	}

	self.SetActorFlag( ACTOR_FLAG_TURNING_HEAD, qfalse );
}

TorsoTurn::TorsoTurn() {
}

/****************************************************************************

  TorsoTurn Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, TorsoTurn, NULL ) {
	{ &EV_Behavior_Args, &TorsoTurn::SetArgs },
	{ NULL, NULL }
};
void TorsoTurn::SetArgs( Event *ev ) {
	turn_towards_enemy = ev->GetInteger( 1 );
	speed = ev->GetFloat( 2 );
	forever = ev->GetInteger( 3 );

	if ( ev->NumArgs() > 3 )
		tag_name = ev->GetString( 4 );

	if ( ev->NumArgs() > 4 )
		tolerance = ev->GetFloat( 5 );
	else
		tolerance = 0;
}

void TorsoTurn::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}


void TorsoTurn::Begin( Actor &self ) {
	Vector controller_angles;

	self.SetControllerTag( ACTOR_TORSO_TAG, gi.Tag_NumForName( self.edict->s.modelindex, "Bip01 Spine1" ) );

	controller_angles = self.GetControllerAngles( ACTOR_TORSO_TAG );

	current_yaw = controller_angles[YAW];
	current_pitch = controller_angles[PITCH];
}

qboolean TorsoTurn::Evaluate( Actor &self ) {
	Vector dir;
	Vector angles;
	int    tag_num;
	float  yaw_diff;
	float  pitch_diff;
	Vector new_angles;
	float  yaw_change;
	float  pitch_change;
	Vector tag_pos;
	Vector tag_forward;
	Vector tag_angles;


	tag_num = gi.Tag_NumForName( self.edict->s.modelindex, "Bip01 Spine1" );

	if ( tag_num < 0 )
		return qfalse;

	// Determine the angle we want to go to

	if ( turn_towards_enemy ) {
		if ( !self.currentEnemy )
			return qfalse;

		if ( tag_name.length() ) {
			self.GetTag( tag_name.c_str(), &tag_pos, &tag_forward );
			tag_angles = tag_forward.toAngles();
			dir = self.currentEnemy->centroid - tag_pos;
		} else {
			dir = self.currentEnemy->centroid - self.centroid;
		}

		angles = dir.toAngles();

		yaw_diff = AngleNormalize180( angles[YAW] - self.angles[YAW] );
		pitch_diff = AngleNormalize180( angles[PITCH] - self.angles[PITCH] );
	} else {
		yaw_diff = 0;
		pitch_diff = 0;
	}

	// Determine the angle change

	yaw_change = AngleNormalize180( yaw_diff - current_yaw );
	pitch_change = AngleNormalize180( pitch_diff - current_pitch );

	if ( tolerance && yaw_change < tolerance && yaw_change > -tolerance && pitch_change < tolerance && pitch_change > -tolerance ) {
		if ( forever )
			return qtrue;
		else
			return qfalse;
	}

	// Make sure we don't change our torso angles too much at once

	if ( yaw_change > speed )
		yaw_diff = current_yaw + speed;
	else if ( yaw_change < -speed )
		yaw_diff = current_yaw - speed;

	if ( pitch_change > speed )
		pitch_diff = current_pitch + speed;
	else if ( yaw_change < -speed )
		pitch_diff = current_pitch - speed;

	// Determine our new angles

	new_angles[YAW] = yaw_diff;
	new_angles[PITCH] = pitch_diff;
	new_angles[ROLL] = 0;

	// Make sure we don't turn too far

	//if ( new_angles[YAW] > 120 || new_angles[YAW] < -120 )
	//	return false;

	if ( new_angles[PITCH] > 45 || new_angles[PITCH] < -45 )
		return qfalse;

	// Set our new angles

	self.SetControllerAngles( ACTOR_TORSO_TAG, new_angles );

	current_yaw = yaw_diff;
	current_pitch = pitch_diff;

	// See if we are turned the correct direction now

	if ( !forever && ( yaw_change < speed ) && ( yaw_change > -speed ) && ( pitch_change < speed ) && ( pitch_change > -speed ) )
		return qfalse;

	return qtrue;
}

void TorsoTurn::End( Actor &self ) {
}

/****************************************************************************

  GotoPathNode Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, GotoPathNode, NULL ) {
	{ &EV_Behavior_AnimDone, &GotoPathNode::AnimDone },
	{ &EV_Behavior_Args, &GotoPathNode::SetArgs },
	{ NULL, NULL }
};
GotoPathNode::GotoPathNode() {
	usevec = qfalse;
	movegoal = NULL;
	goal = vec_zero;
	goalent = NULL;
}

void GotoPathNode::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->IsVectorAt( 2 ) ) {
		goal = ev->GetVector( 2 );
		usevec = qtrue;
	} else {
		usevec = qfalse;
		movegoal = AI_FindNode( ev->GetString( 2 ) );
		if ( !movegoal ) {
			goalent = ev->GetEntity( 2 );
		}
	}

	if ( ev->NumArgs() > 2 )
		entity_to_watch = ev->GetEntity( 3 );
}


void GotoPathNode::AnimDone( Event *ev ) {
	turnto.ProcessEvent( EV_Behavior_AnimDone );
}

void GotoPathNode::SetGoal( PathNode *node ) {
	usevec = qfalse;
	movegoal = node;
}

void GotoPathNode::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nturnto:\n" );
	turnto.ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );

	gi.Printf( "\nstate: %d\n", state );
	gi.Printf( "usevec: %d\n", usevec );
	gi.Printf( "time: %f\n", time );
	gi.Printf( "anim: %s\n", anim.c_str() );

	if ( goalent ) {
		gi.Printf( "\ngoalent: #%d '%s'\n", goalent->entnum, goalent->targetname.c_str() );
	} else {
		gi.Printf( "\ngoalent: NULL\n" );
	}

	gi.Printf( "goal: ( %f, %f, %f )\n", goal.x, goal.y, goal.z );
}

void GotoPathNode::Begin( Actor &self ) {
	Event *ev;

	state = 0;
	chase.Begin( self );
	turnto.Begin( self );
	if ( goalent ) {
		chase.SetTarget( goalent );
	} else if ( movegoal ) {
		chase.SetGoal( movegoal );
	} else {
		chase.SetGoalPos( goal );
	}

	// don't check for new paths as often
	chase.SetPathRate( 4 );

	chase.AllowFail( qtrue );

	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	// Setup head watch stuff

	head_watch.Begin( self );

	ev = new Event( EV_Behavior_Args );
	ev->AddEntity( entity_to_watch );
	head_watch.ProcessEvent( ev );
}

qboolean GotoPathNode::Evaluate( Actor &self ) {
	float yaw;

	if ( !usevec && !goalent && !movegoal ) {
		gi.DPrintf( "GotoPathNode::No goal\n" );
		return qfalse;
	}

	if ( entity_to_watch )
		head_watch.Evaluate( self );

	switch ( state ) {
	case 0:
		if ( chase.Evaluate( self ) ) {
			break;
		}

		if ( chase.path_failed && !self.model.cmp( "models/alice.tik" ) && movegoal ) {
			self.setOrigin( movegoal->origin );
		}

		state = 1;
		self.SetAnim( "idle" );

		// cascade down to case 1
	case 1:
		if ( !movegoal ) {
			return qfalse;
		}

		if ( movegoal->setangles ) {
			yaw = movegoal->angles.yaw();
			turnto.SetDirection( yaw );
			if ( turnto.Evaluate( self ) ) {
				break;
			}
		}

		if ( movegoal->animname == "" ) {
			self.SetAnim( "idle" );
			return qfalse;
		}

		self.SetAnim( movegoal->animname, EV_Actor_FinishedBehavior );
		state = 2;
		break;

	case 2:
		break;
	}

	return qtrue;
}

void GotoPathNode::End( Actor &self ) {
	chase.End( self );
	head_watch.End( self );
}

/****************************************************************************

  Flee Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Flee, NULL ) {
	{ &EV_Behavior_Args, &Flee::SetArgs },
	{ NULL, NULL }
};
void Flee::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );
}

void Flee::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );
}

void Flee::Begin( Actor &self ) {
	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	chase.Begin( self );
	FindFleeNode( self );
}

void Flee::FindFleeNode( Actor &self ) {
	int        i;
	PathNode  *start_node;
	pathway_t *path;
	PathNode  *current_node;
	PathNode  *node;
	int        max_nodes_to_look_at;
	int        nodes_looked_at;
	qboolean   found;
	float      bestdist;
	float      dist;

	bestdist = 0;

	// Get closest node

	start_node = PathManager.NearestNode( self.origin, &self );

	found = qfalse;

	if ( start_node ) {
		if ( self.currentEnemy ) {
			for ( i = 0; i < start_node->numChildren; i++ ) {
				path = &start_node->Child[i];
				node = AI_GetNode( path->node );
				dist = ( self.currentEnemy->origin - node->origin ).length();
				if ( ( dist > bestdist ) && ( node != start_node ) ) {
					found = qtrue;
					flee_node = node;
					bestdist = dist;
				}
			}
		} else {
			// Find a random node that is connected to this node
			max_nodes_to_look_at = (int)G_Random( 5 ) + 10;
			nodes_looked_at = 0;
			current_node = start_node;

			while ( !found ) {
				nodes_looked_at++;

				if ( nodes_looked_at >= max_nodes_to_look_at && current_node != start_node ) {
					found = qtrue;
					flee_node = current_node;
				}

				if ( current_node->numChildren == 0 )
					break;

				path = &current_node->Child[(int)G_Random( current_node->numChildren )];
				current_node = AI_GetNode( path->node );
			}
		}
	}

	if ( !found ) {
		// If still not found, use old method

		for ( i = 0; i < 5; i++ ) {
			flee_node = AI_GetNode( (int)G_Random( ai_maxnode + 1 ) );
			if ( flee_node )
				break;
		}
	}
}

qboolean Flee::Evaluate( Actor &self ) {
	// Make sure we have somewhere to flee to

	if ( !flee_node )
		return qfalse;

	chase.SetGoal( flee_node );

	// Make a racket

	self.Chatter( "snd_panic", 3 );

	// Try to get to flee node

	if ( !chase.Evaluate( self ) ) {
		// See if we are done fleeing

		if ( !self.currentEnemy || !self.CanSee( self.currentEnemy ) ) {
			return qfalse;
		}

		// Find a new spot to flee to

		FindFleeNode( self );
	}

	return qtrue;
}


void Flee::End( Actor &self ) {
	chase.End( self );
}

/****************************************************************************

  PlayAnim Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, PlayAnim, NULL ) {
	{ &EV_Behavior_Args, &PlayAnim::SetArgs },
	{ NULL, NULL }
};
void PlayAnim::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );
}

void PlayAnim::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nanim: %s\n", anim.c_str() );
}

void PlayAnim::Begin( Actor &self ) {
	if ( anim.length() ) {
		if ( !self.SetAnim( anim, EV_Actor_FinishedBehavior ) ) {
			self.PostEvent( EV_Actor_FinishedBehavior, 0 );
		}
	}
}


qboolean PlayAnim::Evaluate( Actor &self ) {
	return qtrue;
}

void PlayAnim::End( Actor &self ) {
	self.RemoveAnimDoneEvent();
}

/****************************************************************************

  Talk Class Definition

****************************************************************************/

#define TALK_MODE_TURN_TO		0
#define TALK_MODE_TALK			1
#define TALK_MODE_WAIT			2
#define TALK_MODE_TURN_BACK	3

CLASS_DECLARATION( Behavior, Talk, NULL ) {
	{ &EV_Behavior_AnimDone, &Talk::AnimDone },
	{ NULL, NULL }
};
void Talk::SetUser( Sentient *user ) {
	ent_listening = user;
}


void Talk::AnimDone( Event *ev ) {
	turnto.ProcessEvent( EV_Behavior_AnimDone );
}

void Talk::Begin( Actor &self ) {
	Vector      dir;
	Vector      angles;
	const char *anim_name;


	anim_name = self.animname;

	if ( strncmp( anim_name, "sit_leanover", 12 ) == 0 ) {
		move_allowed = qfalse;
	} else if ( strncmp( anim_name, "sit", 3 ) == 0 ) {
		move_allowed = qfalse;
		self.SetAnim( "sit_talk" );
	} else if ( strncmp( anim_name, "talk_sit_stunned", 15 ) == 0 ) {
		move_allowed = qfalse;
	} else if ( strncmp( anim_name, "talk_headset", 12 ) == 0 ) {
		move_allowed = qtrue;
	} else if ( strncmp( anim_name, "stand_hypnotized", 16 ) == 0 ) {
		move_allowed = qfalse;
	} else if ( strncmp( anim_name, "talk_hipnotic", 13 ) == 0 ) {
		move_allowed = qfalse;
	} else if ( strncmp( anim_name, "rope", 4 ) == 0 ) {
		move_allowed = qfalse;
	} else {
		move_allowed = qtrue;
		self.SetAnim( "talk" );
	}

	mode = TALK_MODE_TURN_TO;
	original_yaw = self.angles[YAW];

	dir = ent_listening->centroid - self.centroid;
	angles = dir.toAngles();
	yaw = angles[YAW];
}

qboolean Talk::Evaluate( Actor &self ) {
	Vector dir;
	Vector angles;
	Event *event;

	if ( !ent_listening )
		mode = TALK_MODE_TURN_BACK;

	switch ( mode ) {
	case TALK_MODE_TURN_TO:
		if ( move_allowed ) {
			turnto.SetDirection( yaw );

			if ( !turnto.Evaluate( self ) ) {
				mode = TALK_MODE_TALK;
				self.PlayDialog( ent_listening );

				event = new Event( EV_Player_WatchActor );
				event->AddEntity( &self );
				ent_listening->PostEvent( event, 0.05 );
			}
		} else {
			mode = TALK_MODE_TALK;
			self.PlayDialog( ent_listening );

			event = new Event( EV_Player_WatchActor );
			event->AddEntity( &self );
			ent_listening->PostEvent( event, 0.05 );
		}
		break;
	case TALK_MODE_TALK:

		if ( move_allowed ) {
			dir = ent_listening->centroid - self.centroid;
			angles = dir.toAngles();
			turnto.SetDirection( angles[YAW] );
			turnto.Evaluate( self );
		}

		if ( !self.GetActorFlag( ACTOR_FLAG_DIALOG_PLAYING ) ) {
			mode = TALK_MODE_WAIT;
			self.state_flags &= ~STATE_FLAG_USED;

			// Tell player to stop watching us

			event = new Event( EV_Player_StopWatchingActor );
			event->AddEntity( &self );
			ent_listening->PostEvent( event, 0 );

			ent_listening->CancelEventsOfType( EV_Player_WatchActor );
		}
		break;
	case TALK_MODE_WAIT:

		if ( move_allowed ) {
			dir = ent_listening->centroid - self.centroid;
			angles = dir.toAngles();
			turnto.SetDirection( angles[YAW] );
			turnto.Evaluate( self );
		}

		if ( !self.WithinDistance( ent_listening, 100 ) )
			mode = TALK_MODE_TURN_BACK;

		if ( self.state_flags & STATE_FLAG_USED ) {
			mode = TALK_MODE_TURN_TO;

			dir = ent_listening->centroid - self.centroid;
			angles = dir.toAngles();
			yaw = angles[YAW];

			self.state_flags &= ~STATE_FLAG_USED;

			event = new Event( EV_Player_WatchActor );
			event->AddEntity( &self );
			ent_listening->PostEvent( event, 0.05 );
		}
		break;
	case TALK_MODE_TURN_BACK:
		if ( move_allowed ) {
			turnto.SetDirection( original_yaw );

			if ( !turnto.Evaluate( self ) )
				return qfalse;
		} else {
			return qfalse;
		}

		break;
	}

	return qtrue;
}

void Talk::End( Actor &self ) {
	Event *event;

	event = new Event( EV_Player_StopWatchingActor );
	event->AddEntity( &self );
	ent_listening->PostEvent( event, 0 );

	ent_listening->CancelEventsOfType( EV_Player_WatchActor );
}

void JumpAttack::Begin( Actor &self ) {
	jump.SetSpeed( speed );
	jump.SetEntity( self.currentEnemy );
	jump.SetDelay( delay );
	jump.Begin( self );

	if ( use_headwatch ) {
		Event *ev;

		ev = new Event( EV_Behavior_Args );
		ev->AddEntity( self.currentEnemy );
		headwatch.ProcessEvent( ev );
		headwatch.Begin( self );
	}
}

void JumpAttack::End( Actor &self ) {
	if ( use_headwatch ) {
		Event *ev;

		ev = new Event( EV_Behavior_Args );
		ev->AddEntity( NULL );
		headwatch.ProcessEvent( ev );
		headwatch.End( self );
	}

	jump.End( self );
}

void FlyToSplinePath::End( Actor &self ) {
	Event *event;

	if ( self.GetActorFlag( ACTOR_FLAG_AI_ON ) ) {
		fly.End( self );

		if ( path_ent ) {
			if ( ( path_ent->origin - self.origin ).length() < 200 ) {
				str spline;

				event = new Event( EV_Actor_AIOff );
				self.PostEvent( event, 0.1 );
				spline = "$" + path_ent->targetname;
				event = new Event( EV_Actor_FollowSpline );
				event->AddString( spline );
				event->AddString( "loop" );
				event->AddString( "normalangles" );
				self.PostEvent( event, 0.2 );
			}
		}
	}
}

/****************************************************************************

  FindCover Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FindCover, NULL ) {
	{ &EV_Behavior_Args, &FindCover::SetArgs },
	{ NULL, NULL }
};
void FindCover::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		crouch_anim = ev->GetString( 2 );
}

PathNode *FindCover::FindCoverNode( Actor &self ) {
	int           i;
	PathNode     *bestnode;
	float         bestdist;
	PathNode     *desperatebestnode;
	float         desperatebestdist;
	PathNode     *node;
	FindCoverPath find;
	Path         *path;
	Vector        delta;
	float         dist;
	Vector        pos;

	pos = self.origin;

	bestdist = 512 * 512;
	bestnode = NULL;

	desperatebestdist = 512 * 512;
	desperatebestnode = NULL;

	for ( i = 0; i <= ai_maxnode; i++ ) {
		node = AI_GetNode( i );
		if ( node && ( node->nodeflags & ( AI_DUCK | AI_COVER ) ) &&
			( ( node->occupiedTime <= level.time ) || ( node->entnum == self.entnum ) ) ) {
			// get the distance squared (faster than getting real distance)
			delta = node->origin - pos;
			dist = delta * delta;
			if ( ( dist < bestdist ) && ( !self.EnemyCanSeeMeFrom( node->origin ) || //) )//||
				( ( node->nodeflags & AI_DUCK ) && !self.EnemyCanSeeMeFrom( node->origin - Vector( 0, 0, 32 ) ) ) ) ) {
				bestnode = node;
				bestdist = dist;
			} else if ( ( dist < desperatebestdist ) && ( desperatebestdist > ( 64 * 64 ) ) ) {
				desperatebestnode = node;
				desperatebestdist = dist;
			}
		}
	}

	if ( !bestnode ) {
		bestnode = desperatebestnode;
	}

	if ( bestnode ) {
		find.heuristic.self = &self;
		find.heuristic.setSize( self.size );
		find.heuristic.entnum = self.entnum;

		path = find.FindPath( self.origin, bestnode->origin );
		if ( path ) {
			node = path->End();

			// Mark node as occupied for a short time
			node->occupiedTime = level.time + 1.5;
			node->entnum = self.entnum;

			chase.SetGoal( node );
			chase.SetPath( path );

			return node;
		}
	}

	return NULL;
}

void FindCover::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );

	gi.Printf( "\nstate: %d\n", state );
	gi.Printf( "anim: %s\n", anim.c_str() );
	gi.Printf( "nextsearch: %f\n", nextsearch );
}

void FindCover::Begin( Actor &self ) {
	if ( !anim.length() ) {
		anim = "run";
	}

	if ( !crouch_anim.length() ) {
		crouch_anim = "crouch_down";
	}

	movegoal = NULL;
	state = 0;
}

qboolean FindCover::Evaluate( Actor &self ) {
	if ( !movegoal ) {
		state = 0;
	}

	switch ( state ) {
	case 0:
		// Checking for cover
		chase.Begin( self );
		movegoal = FindCoverNode( self );
		if ( !movegoal ) {
			// Couldn't find any!
			return qfalse;
		}

		// Found cover, going to it
		if ( anim.length() && ( anim != self.animname || self.newanim.length() ) ) {
			self.SetAnim( anim );
		}

		state = 1;
		nextsearch = level.time + 1;

	case 1:
		if ( chase.Evaluate( self ) ) {
			if ( nextsearch < level.time ) {
				state = 0;
			}
			return qtrue;
		}

		state = 2;
		break;

	case 2:
		// Reached cover
		if ( self.EnemyCanSeeMeFrom( self.origin ) ) {
			state = 0;
		}

		if ( movegoal->nodeflags & AI_DUCK ) {
			// ducking
			self.SetAnim( crouch_anim.c_str() );
		} else {
			// standing
			self.SetAnim( "idle" );
		}

		chase.End( self );
		return qfalse;
		break;
	}

	return qtrue;
}


void FindCover::End( Actor &self ) {
	chase.End( self );
}

/****************************************************************************

  FindFlee Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FindFlee, NULL ) {
	{ &EV_Behavior_Args, &FindFlee::SetArgs },
	{ NULL, NULL }
};
void FindFlee::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );
}

PathNode *FindFlee::FindFleeNode( Actor &self ) {
	int          i;
	PathNode    *bestnode;
	float        bestdist;
	PathNode    *desperatebestnode;
	float        desperatebestdist;
	PathNode    *node;
	FindFleePath find;
	Path        *path;
	Vector       delta;
	float        dist;
	Vector       pos;

	pos = self.origin;

	// greater than ( 8192 * sqr(2) ) ^ 2 -- maximum squared distance
	bestdist = 999999999;
	bestnode = NULL;

	// greater than ( 8192 * sqr(2) ) ^ 2 -- maximum squared distance
	desperatebestdist = 999999999;
	desperatebestnode = NULL;

	for ( i = 0; i <= ai_maxnode; i++ ) {
		node = AI_GetNode( i );
		if ( node && ( node->nodeflags & AI_FLEE ) &&
			( ( node->occupiedTime <= level.time ) || ( node->entnum == self.entnum ) ) ) {
			// get the distance squared (faster than getting real distance)
			delta = node->origin - pos;
			dist = delta * delta;
			if ( ( dist < bestdist ) && !self.CanSeeEnemyFrom( node->origin ) ) {
				bestnode = node;
				bestdist = dist;
			} else if ( ( dist < desperatebestdist ) && ( desperatebestdist > ( 64 * 64 ) ) ) {
				desperatebestnode = node;
				desperatebestdist = dist;
			}
		}
	}

	if ( !bestnode ) {
		bestnode = desperatebestnode;
	}

	if ( bestnode ) {
		find.heuristic.self = &self;
		find.heuristic.setSize( self.size );
		find.heuristic.entnum = self.entnum;

		path = find.FindPath( self.origin, bestnode->origin );
		if ( path ) {
			node = path->End();

			// Mark node as occupied for a short time
			node->occupiedTime = level.time + 1.5;
			node->entnum = self.entnum;

			chase.SetGoal( node );
			chase.SetPath( path );

			return node;
		}
	}

	return NULL;
}

void FindFlee::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );

	gi.Printf( "\nstate: %d\n", state );
	gi.Printf( "anim: %s\n", anim.c_str() );
	gi.Printf( "nextsearch: %f\n", nextsearch );
}

void FindFlee::Begin( Actor &self ) {
	if ( !anim.length() ) {
		anim = "run";
	}

	movegoal = NULL;
	state = 0;
}

qboolean FindFlee::Evaluate( Actor &self ) {
	if ( !movegoal ) {
		state = 0;
	}

	switch ( state ) {
	case 0:
		// Checking for flee node
		chase.Begin( self );
		movegoal = FindFleeNode( self );
		if ( !movegoal ) {
			// Couldn't find any!
			return qfalse;
		}

		// Found flee node, going to it
		if ( anim.length() && ( anim != self.animname || self.newanim.length() ) ) {
			self.SetAnim( anim );
		}

		state = 1;
		nextsearch = level.time + 1;

	case 1:
		if ( chase.Evaluate( self ) ) {
			if ( nextsearch < level.time ) {
				state = 0;
			}
			return qtrue;
		}

		// Reached cover
		if ( self.CanSeeEnemyFrom( self.origin ) ) {
			state = 0;
		} else {
			// standing
			self.SetAnim( "idle" );
			chase.End( self );
			return qfalse;
		}
		break;
	}

	return qtrue;
}


void FindFlee::End( Actor &self ) {
	chase.End( self );
}

/****************************************************************************

  FindEnemy Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FindEnemy, NULL ) {
	{ &EV_Behavior_Args, &FindEnemy::SetArgs },
	{ NULL, NULL }
};
void FindEnemy::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );
}

void FindEnemy::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );

	gi.Printf( "\nstate: %d\n", state );
	gi.Printf( "nextsearch: %f\n", nextsearch );
	gi.Printf( "anim: %s\n", anim.c_str() );
}

void FindEnemy::Begin( Actor &self ) {
	if ( !anim.length() ) {
		anim = "run";
	}

	movegoal = NULL;
	lastSearchNode = NULL;
	state = 0;
}

PathNode *FindEnemy::FindClosestSightNode( Actor &self ) {
	int       i;
	PathNode *bestnode;
	float     bestdist;
	PathNode *node;
	Vector    delta;
	float     dist;
	Vector    pos;

	if ( self.currentEnemy ) {
		pos = self.currentEnemy->origin;
	} else {
		pos = self.origin;
	}

	// greater than ( 8192 * sqr(2) ) ^ 2 -- maximum squared distance
	bestdist = 999999999;
	bestnode = NULL;

	for ( i = 0; i <= ai_maxnode; i++ ) {
		node = AI_GetNode( i );
		if ( node && ( ( node->occupiedTime <= level.time ) || ( node->entnum != self.entnum ) ) ) {
			// get the distance squared (faster than getting real distance)
			delta = node->origin - pos;
			dist = delta * delta;
			if ( ( dist < bestdist ) && self.CanSeeFrom( node->origin, self.currentEnemy ) ) {
				bestnode = node;
				bestdist = dist;
			}
		}
	}

	return bestnode;
}

qboolean FindEnemy::Evaluate( Actor &self ) {
	if ( !self.currentEnemy ) {
		return qfalse;
	}

	if ( nextsearch < level.time ) {
		// check if we should search for the first time
		if ( !lastSearchNode ) {
			state = 0;
		} else {
			// search less often if we're far away
			nextsearch = self.DistanceTo( self.currentEnemy ) * ( 1.0 / 512.0 );
			if ( nextsearch < 1 ) {
				nextsearch = 1;
			}
			nextsearch += level.time;

			// don't search again if our enemy hasn't moved very far
			if ( !self.currentEnemy->WithinDistance( lastSearchPos, 256 ) ) {
				state = 0;
			}
		}
	}

	switch ( state ) {
	case 0:
		// Searching for enemy
		chase.Begin( self );
		lastSearchPos = self.currentEnemy->origin;
		movegoal = PathManager.NearestNode( lastSearchPos, &self );
		if ( !movegoal ) {
			movegoal = PathManager.NearestNode( lastSearchPos, &self, qfalse );
		}

		lastSearchNode = movegoal;
		if ( movegoal ) {
			Path         *path;
			FindEnemyPath find;
			PathNode     *from;

			find.heuristic.self = &self;
			find.heuristic.setSize( self.size );
			find.heuristic.entnum = self.entnum;

			from = PathManager.NearestNode( self.origin, &self );
			if ( ( from == movegoal ) && ( self.DistanceTo( from->origin ) < 8 ) ) {
				movegoal = NULL;
				from = NULL;
			}

			if ( from ) {
				path = find.FindPath( from, movegoal );
				if ( path ) {
					chase.SetGoal( movegoal );
					chase.SetPath( path );
				} else {
					movegoal = NULL;
				}
			}
		}

		if ( !movegoal ) {
			if ( self.CanSee( self.currentEnemy ) || ( !self.currentEnemy->groundentity && !self.waterlevel ) ) {
				chase.SetGoalPos( self.currentEnemy->origin );
			} else {
				// Couldn't find enemy
				// since we can't reach em
				// clear out enemy state
				self.ClearEnemies();
				return qfalse;
			}
		}

		// Found enemy, going to it
		if ( anim.length() && ( anim != self.animname || self.newanim.length() ) ) {
			self.SetAnim( anim );
		}

		state = 1;

	case 1:
		if ( self.CanShoot( self.currentEnemy, qfalse ) ) {
			// Reached enemy
			chase.End( self );
			return qfalse;
		}

		if ( !chase.Evaluate( self ) ) {
			state = 0;
			nextsearch = 0;
		}
		break;
	}

	return qtrue;
}


void FindEnemy::End( Actor &self ) {
	chase.End( self );
}

/****************************************************************************

  AimAndShoot Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, AimAndShoot, NULL ) {
	{ &EV_Behavior_Args, &AimAndShoot::SetArgs },
	{ &EV_Behavior_AnimDone, &AimAndShoot::AnimDone },
	{ NULL, NULL }
};
AimAndShoot::AimAndShoot() {
	maxshots = 1;
	numshots = 0;
}

void AimAndShoot::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\naim:\n" );
	aim.ShowInfo( self );

	gi.Printf( "\nmode: %d\n", mode );
	gi.Printf( "maxshots: %d\n", maxshots );
	gi.Printf( "numshots: %d\n", numshots );
	gi.Printf( "animdone: %d\n", animdone );
}

void AimAndShoot::Begin( Actor &self ) {
	enemy_health = 0;
	animdone = qfalse;

	if ( aimanim.length() ) {
		self.SetAnim( aimanim.c_str() );
		mode = 0;
	} else {
		self.SetAnim( "idle" );
		mode = 1;
	}
}


void AimAndShoot::SetMaxShots( int num ) {
	maxshots = ( num >> 1 ) + (int)G_Random( num );
}

void AimAndShoot::SetArgs( Event *ev ) {
	fireanim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 ) {
		maxshots = ev->GetInteger( 2 );
	}

	if ( ev->NumArgs() > 2 ) {
		aimanim = ev->GetString( 3 );
	}
}

void AimAndShoot::AnimDone( Event *ev ) {
	animdone = qtrue;
}

qboolean AimAndShoot::Evaluate( Actor &self ) {
	Vector dir;
	Vector angles;

	switch ( mode ) {
	case 0:
		if ( !self.currentEnemy ) {
			return qfalse;
		}

		if ( !self.CanShoot( self.currentEnemy, qfalse ) ) {
			return qfalse;
		}

		// start Aiming
		animdone = qfalse;
		if ( aimanim.length() ) {
			self.SetAnim( aimanim.c_str() );
		}

		//
		// save off time, in case we aim for too long
		//
		aim_time = level.time + 1;
		mode = 1;

	case 1:
		// Aiming
		if ( aimanim.length() ) {
			if ( !self.currentEnemy ) {
				return qfalse;
			}

			// see if we aimed for too long
			if ( aim_time < level.time ) {
				return qfalse;
			}

			aim.SetTarget( self.currentEnemy );

			if ( aim.Evaluate( self ) ) {
				break;
			}
		} else {
			if ( self.IsEntityAlive( self.currentEnemy ) ) {
				dir = self.currentEnemy->centroid - self.origin;
				angles = dir.toAngles();

				self.angles[YAW] = angles[YAW];
				self.setAngles( self.angles );
			}
		}

		// don't go into our firing animation until our weapon is ready, and we are on target
		if ( self.currentEnemy && self.CanShoot( self.currentEnemy, qtrue ) ) {
			animdone = qfalse;
			self.Chatter( "snd_inmysights", 5 );
			self.SetAnim( fireanim.c_str(), EV_Actor_NotifyBehavior );
			enemy_health = self.currentEnemy->health;
			mode = 2;
		} else if ( !self.currentEnemy || self.currentEnemy->deadflag ||
			( self.currentEnemy->health <= 0 ) || !self.CanShoot( self.currentEnemy, qfalse ) ) {
			// either our enemy is dead, or we can't shoot the enemy from here
			return qfalse;
		}
		break;

	case 2:
		// Fire
		if ( animdone ) {
			aim.SetTarget( self.currentEnemy );
			aim.Evaluate( self );

			self.times_done++;

			if ( !self.currentEnemy || ( self.currentEnemy->health < enemy_health ) ) {
				self.Chatter( "snd_attacktaunt", 4 );
			} else {
				self.Chatter( "snd_missed", 7 );
			}

			animdone = qfalse;
			numshots++;

			if ( ( numshots >= maxshots ) || !self.currentEnemy || self.currentEnemy->deadflag ||
				( self.currentEnemy->health <= 0 ) || !self.CanShoot( self.currentEnemy, qfalse ) ) {
				// either we're out of shots, our enemy is dead, or we can't shoot the enemy from here

				return qfalse;
			} else if ( !self.CanShoot( self.currentEnemy, qfalse ) ) {
				// weapon not ready or not aimed at enemy, so just keep trying to get enemy in our sights
				if ( aimanim.length() ) {
					self.SetAnim( aimanim.c_str() );
				}
				//
				// save off time, in case we aim for too long
				//
				aim_time = level.time + 1;
				mode = 1;
			} else {
				// keep firing
				self.SetAnim( fireanim.c_str(), EV_Actor_NotifyBehavior );
				enemy_health = self.currentEnemy->health;
			}
		}
		break;
	}

	return qtrue;
}

void AimAndShoot::End( Actor &self ) {
	aim.End( self );
	//self.SetAnim( "idle" );
}

/****************************************************************************

  AimAndMelee Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, AimAndMelee, NULL ) {
	{ &EV_Behavior_Args, &AimAndMelee::SetArgs },
	{ &EV_Behavior_AnimDone, &AimAndMelee::AnimDone },
	{ NULL, NULL }
};
AimAndMelee::AimAndMelee() {
	maxshots = 1;
	anim_name = "melee";
}

void AimAndMelee::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\naim:\n" );
	aim.ShowInfo( self );

	gi.Printf( "\nmode: %d\n", mode );
	gi.Printf( "maxshots: %d\n", maxshots );
	gi.Printf( "numshots: %d\n", numshots );
	gi.Printf( "animdone: %d\n", animdone );
}

void AimAndMelee::Begin( Actor &self ) {
	mode = 0;
	numshots = 0;
	animdone = qfalse;

	self.SetAnim( "idle" );
}

void AimAndMelee::SetArgs( Event *ev ) {
	anim_name = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 ) {
		maxshots = ev->GetInteger( 2 );
	}
}


void AimAndMelee::AnimDone( Event *ev ) {
	animdone = qtrue;
}

qboolean AimAndMelee::Evaluate( Actor &self ) {
	Vector dir;

	switch ( mode ) {
	case 0:
		if ( !self.currentEnemy ) {
			return qfalse;
		}

		if ( self.IsEntityAlive( self.currentEnemy ) ) {
			dir = self.currentEnemy->centroid - self.origin;
			self.angles[YAW] = dir.toYaw();
			self.setAngles( self.angles );
		}

		numshots++;
		animdone = qfalse;

		// melee
		self.SetAnim( anim_name.c_str(), EV_Actor_NotifyBehavior );
		self.Chatter( "snd_attacktaunt", 4 );
		mode = 1;

	case 1:
		// finish up the attack
		if ( animdone ) {
			self.times_done++;
			if ( numshots >= maxshots ) {
				return qfalse;
			}

			mode = 0;
		}
		break;
	}

	return qtrue;
}

void AimAndMelee::End( Actor &self ) {
	aim.End( self );
}

/****************************************************************************

  JumpToPathNode Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, JumpToPathNode, NULL ) {
	{ &EV_Behavior_Args, &JumpToPathNode::SetArgs },
	{ NULL, NULL }
};
void JumpToPathNode::SetArgs( Event *ev ) {
	Entity *ent;

	movegoal = AI_FindNode( ev->GetString( 1 ) );

	if ( movegoal ) {
		jump.SetGoal( movegoal->targetname );
	} else {
		ent = ev->GetEntity( 1 );
		if ( ent ) {
			jump.SetEntity( ent );
		}
	}

	if ( ev->NumArgs() > 1 ) {
		jump.SetSpeed( ev->GetFloat( 2 ) );
	} else {
		jump.SetSpeed( 200 );
	}
}

JumpAttack::JumpAttack() {
	use_headwatch = qfalse;
	delay = 0;
	speed = 300;
}

void JumpAttack::SetArgs( Event *ev ) {
	if ( ev->NumArgs() > 0 ) {
		speed = ev->GetFloat( 1 );
	}
	if ( ev->NumArgs() > 1 ) {
		delay = ev->GetFloat( 2 );
	}
	if ( ev->NumArgs() > 2 ) {
		use_headwatch = (qboolean)ev->GetBoolean( 3 );
	}
}


void JumpToPathNode::Begin( Actor &self ) {
	jump.Begin( self );
}

qboolean JumpToPathNode::Evaluate( Actor &self ) {
	return jump.Evaluate( self );
}

void JumpToPathNode::End( Actor &self ) {
	jump.End( self );
}

CLASS_DECLARATION( Behavior, JumpAttack, NULL ) {
	{ &EV_Behavior_Args, &JumpAttack::SetArgs },
	{ NULL, NULL }
};
qboolean JumpAttack::Evaluate( Actor &self ) {
	if ( use_headwatch ) {
		headwatch.Evaluate( self );
	}

	return jump.Evaluate( self );
}


/****************************************************************************

  FlyToPoint Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FlyToPoint, NULL ) {
	{ NULL, NULL }
};
FlyToPoint::FlyToPoint() {
	turn_speed = 10.0;
	speed = 480.0;
	random_allowed = qtrue;
	force_goal = qfalse;
}


void FlyToPoint::SetTurnSpeed( float new_turn_speed ) {
	turn_speed = new_turn_speed;
}

void FlyToPoint::SetGoalPoint( Vector goal_point ) {
	if ( goal_point != goal )
		avoidtime = 0;

	goal = goal_point;
}

void FlyToPoint::SetRandomAllowed( qboolean allowed ) {
	random_allowed = allowed;
}

void FlyToPoint::SetSpeed( float speed_value ) {
	speed = speed_value;
}

void FlyToPoint::ForceGoal( void ) {
	force_goal = qtrue;
}

void FlyToPoint::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyToPoint::Begin( Actor &self ) {
	avoidtime = 0;
	old_forward_speed = self.forwardspeed;
	stuck = 0;
	use_temp_goal = qfalse;
}

qboolean FlyToPoint::Evaluate( Actor &self ) {
	trace_t trace;
	Vector  dir;
	Vector  ang;
	float   time;
	float   old_yaw;
	float   old_pitch;

	if ( self.lastmove != STEPMOVE_OK ) {
		stuck++;
	} else {
		stuck = 0;
	}

	if ( stuck > 2 || ( avoidtime <= level.time ) ) {
		time = G_Random( .3 ) + .3;

		use_temp_goal = qfalse;

		if ( !force_goal ) {
			trace = G_Trace( self.origin, self.mins, self.maxs, goal, &self, self.edict->clipmask, qfalse, "FlyToPoint" );

			if ( trace.fraction < 0.5f || stuck > 2 ) {
				temp_goal = ChooseRandomDirection( self, goal, &time, ( self.flags & FL_SWIM ) ? 0 : MASK_WATER, qtrue );
				use_temp_goal = qtrue;
				avoidtime = level.time + time;

				stuck = 0;
			} else {
				goal = trace.endpos;
				avoidtime = level.time + time;
			}
		} else {
			avoidtime = level.time + time;
		}

		if ( use_temp_goal ) {
			dir = temp_goal - self.origin;
		} else {
			dir = goal - self.origin;
		}

		time = dir.normalize();
		ang = dir.toAngles();

		if ( time > 150 && random_allowed && !use_temp_goal ) {
			ang[YAW] += G_Random( 20 ) - 10.0;
			ang[PITCH] += G_Random( 20 ) - 10.0;
		}

		target_angle = ang;

		target_angle[YAW] = AngleNormalize360( target_angle[YAW] );
		target_angle[PITCH] = AngleNormalize360( target_angle[PITCH] );
	}

	if ( ( self.angles[YAW] != target_angle[YAW] ) || ( self.angles[PITCH] != target_angle[PITCH] ) ) {
		self.forwardspeed = speed * 0.8f;
	} else {
		self.forwardspeed = speed;
	}

	old_yaw = self.angles[YAW];
	old_pitch = self.angles[PITCH];

	ang[YAW] = LerpAngle( self.angles[YAW], target_angle[YAW], turn_speed );
	ang[PITCH] = LerpAngle( self.angles[PITCH], target_angle[PITCH], turn_speed );
	ang[ROLL] = self.angles[ROLL];

	time = AngleDelta( ang[YAW], old_yaw );

	if ( ( time > 1.0 ) && ( ang[ROLL] > 315 || ang[ROLL] <= 45 ) ) {
		ang[ROLL] -= 1.0;
	} else if ( ( time < -1.0 ) && ( ang[ROLL] < 45 || ang[ROLL] >= 315 ) ) {
		ang[ROLL] += 1.0;
	} else if ( time == 0 ) {
		if ( ang[ROLL] != 0 ) {
			if ( ang[ROLL] < 180 ) {
				ang[ROLL] -= 1.0;
				if ( ang[ROLL] < 0 ) {
					ang[ROLL] = 0;
				}
			} else {
				ang[ROLL] += 1.0;
				if ( ang[ROLL] > 360 ) {
					ang[ROLL] = 0;
				}
			}
		}
	}

	ang[YAW] = AngleNormalize360( ang[YAW] );
	ang[PITCH] = AngleNormalize360( ang[PITCH] );
	ang[ROLL] = AngleNormalize360( ang[ROLL] );

	// Don't get stuck if still turning
	if ( ( AngleDelta( ang[YAW], old_yaw ) > .5 ) || ( AngleDelta( ang[YAW], old_yaw ) < -.5 ) ||
		( AngleDelta( ang[PITCH], old_pitch ) > .5 ) || ( AngleDelta( ang[PITCH], old_pitch ) < -.5 ) ) {
		stuck = 0;
	}

	self.setAngles( ang );

	return qtrue;
}

float FlyToPoint::LerpAngle( float old_angle, float new_angle, float lerp_amount ) {
	float diff;
	float abs_diff;
	float lerp_angle;

	new_angle = AngleNormalize360( new_angle );
	old_angle = AngleNormalize360( old_angle );

	diff = new_angle - old_angle;

	if ( diff > 180 ) {
		diff -= 360;
	}

	if ( diff < -180 ) {
		diff += 360;
	}

	lerp_angle = old_angle;

	abs_diff = diff;

	if ( abs_diff < 0 ) {
		abs_diff = -abs_diff;
	}

	if ( abs_diff < lerp_amount ) {
		lerp_amount = abs_diff;
	}

	if ( diff < 0 ) {
		lerp_angle -= lerp_amount;
	} else if ( diff > 0 ) {
		lerp_angle += lerp_amount;
	}

	lerp_angle = AngleNormalize360( lerp_angle );

	return lerp_angle;
}

void FlyToPoint::End( Actor &self ) {
	self.forwardspeed = old_forward_speed;
}

/****************************************************************************

  FlyCloseToEnemy Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FlyCloseToEnemy, NULL ) {
	{ &EV_Behavior_Args, &FlyCloseToEnemy::SetArgs },
	{ NULL, NULL }
};
FlyCloseToEnemy::FlyCloseToEnemy() {
	speed = 0;
	turn_speed = 10.0;
	height_offset = 0;
	anim = "fly";
}

void FlyCloseToEnemy::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		turn_speed = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 )
		speed = ev->GetFloat( 3 );

	if ( ev->NumArgs() > 3 )
		height_offset = ev->GetFloat( 4 );
}

void FlyCloseToEnemy::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyCloseToEnemy::Begin( Actor &self ) {
	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	fly.Begin( self );
	fly.SetTurnSpeed( turn_speed );
	fly.SetRandomAllowed( qfalse );

	if ( speed )
		fly.SetSpeed( speed );

	next_goal_time = 0;
}

qboolean FlyCloseToEnemy::Evaluate( Actor &self ) {
	Vector goal;


	if ( !self.IsEntityAlive( self.currentEnemy ) )
		return qfalse;

	if ( next_goal_time <= level.time ) {
		goal = self.currentEnemy->centroid;

		goal[2] += height_offset + 32.0f;

		fly.SetGoalPoint( goal );

		next_goal_time = level.time + .1f;
	}

	fly.Evaluate( self );

	return qtrue;
}


void FlyCloseToEnemy::End( Actor &self ) {
	fly.End( self );
}

/****************************************************************************

  FlyCloseToPlayer Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FlyCloseToPlayer, NULL ) {
	{ &EV_Behavior_Args, &FlyCloseToPlayer::SetArgs },
	{ NULL, NULL }
};
FlyCloseToPlayer::FlyCloseToPlayer() {
	speed = 0;
	turn_speed = 10.0;
	anim = "fly";
}

void FlyCloseToPlayer::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		turn_speed = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 )
		speed = ev->GetFloat( 3 );
}

void FlyCloseToPlayer::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyCloseToPlayer::Begin( Actor &self ) {
	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	fly.Begin( self );
	fly.SetTurnSpeed( turn_speed );

	if ( speed )
		fly.SetSpeed( speed );

	next_goal_time = 0;
}


qboolean FlyCloseToPlayer::Evaluate( Actor &self ) {
	Vector  goal;
	Entity *player;


	player = g_entities[0].entity;


	if ( !self.IsEntityAlive( player ) )
		return qfalse;

	if ( next_goal_time <= level.time ) {
		goal = player->centroid;

		goal[0] += G_Random( 30 ) - 15.0;
		goal[1] += G_Random( 30 ) - 15.0;
		goal[2] += G_Random( 60 ) - 30.0;

		fly.SetGoalPoint( goal );

		next_goal_time = level.time + .5;
	}

	fly.Evaluate( self );

	return qtrue;
}

void FlyCloseToPlayer::End( Actor &self ) {
	fly.End( self );
}

/****************************************************************************

  FlyWander Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FlyWander, NULL ) {
	{ &EV_Behavior_Args, &FlyWander::SetArgs },
	{ NULL, NULL }
};
FlyWander::FlyWander() {
	turn_speed = 10.0;
	anim = "fly";
	change_course_time = 5.0;
	speed = 200;
	try_to_go_up = qfalse;
}

void FlyWander::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 ) {
		speed = ev->GetFloat( 2 );
	}

	if ( ev->NumArgs() > 2 ) {
		turn_speed = ev->GetFloat( 3 );
	}

	if ( ev->NumArgs() > 3 ) {
		change_course_time = ev->GetFloat( 4 );
	}

	if ( ev->NumArgs() > 4 ) {
		try_to_go_up = (qboolean)(int)ev->GetFloat( 5 );
	}
}

void FlyWander::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyWander::Begin( Actor &self ) {
	next_change_course_time = 0;

	original_z = self.origin.z;

	if ( anim.length() )
		self.SetAnim( anim );

	fly.Begin( self );
	fly.SetTurnSpeed( turn_speed );
	fly.SetSpeed( speed );
}


qboolean FlyWander::Evaluate( Actor &self ) {
	trace_t trace;
	Vector  dir;
	float   length;
	int     goal_try;
	Vector  temp_goal;
	float   max_dist = 0;


	dir = goal - self.origin;
	length = dir.length();

	if ( next_change_course_time <= level.time || length < 100 ) { //self.lastmove != STEPMOVE_OK )
		for ( goal_try = 0; goal_try < 5; goal_try++ ) {
			temp_goal = self.origin;

			temp_goal[0] += G_Random( 10000 ) - 5000.0;
			temp_goal[1] += G_Random( 10000 ) - 5000.0;

			if ( try_to_go_up )
				temp_goal[2] += G_Random( 1000 ) - 250.0;
			else
				temp_goal[2] += G_Random( 100 ) - 50.0;

			trace = G_Trace( self.origin, self.mins, self.maxs, temp_goal, &self, self.edict->clipmask, qfalse, "FlyWander" );

			temp_goal = trace.endpos;

			dir = temp_goal - self.origin;
			length = dir.length();

			if ( length > max_dist ) {
				max_dist = length;
				goal = temp_goal;

				if ( length > 1000 )
					break;
			}
		}

		fly.SetGoalPoint( goal );

		next_change_course_time = level.time + change_course_time;
	}

	fly.Evaluate( self );

	return qtrue;
}

void FlyWander::End( Actor &self ) {
	fly.End( self );
}

/****************************************************************************

  FlyCircle Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FlyCircle, NULL ) {
	{ &EV_Behavior_Args, &FlyCircle::SetArgs },
	{ NULL, NULL }
};
FlyCircle::FlyCircle() {
	anim = "fly";
}

void FlyCircle::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	fly_clockwise = (qboolean)ev->GetBoolean( 2 );
}

void FlyCircle::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyCircle::Begin( Actor &self ) {
	original_z = self.origin.z;

	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	fly.Begin( self );
	fly.SetTurnSpeed( 5.0 );
}


qboolean FlyCircle::Evaluate( Actor &self ) {
	Vector   goal;
	trace_t  trace;
	Vector   dir;
	Vector   angle;
	Vector   left;
	qboolean too_far = qfalse;
	Vector   new_dir;
	Vector   fly_dir;

	if ( !self.IsEntityAlive( self.currentEnemy ) ) {
		return qfalse;
	}

	if ( self.lastmove == STEPMOVE_OK ) {
		fly.SetTurnSpeed( 5.0 );

		dir = self.currentEnemy->centroid - self.origin;
		dir.z = 0;

		if ( dir.length() > ( self.origin.z - self.currentEnemy->centroid.z ) / 2 ) {
			too_far = qtrue;
		}

		angle = dir.toAngles();

		angle.AngleVectors( NULL, &left, NULL );

		if ( fly_clockwise )
			fly_dir = left;
		else
			fly_dir = left * -1;

		dir.normalize();

		if ( too_far ) {
			new_dir = fly_dir * 0.5 + dir * 0.5;
			new_dir.normalize();
		} else {
			new_dir = fly_dir;
		}

		goal = self.origin + new_dir * 200;

		trace = G_Trace( self.origin, self.mins, self.maxs, goal, &self, self.edict->clipmask, qfalse, "FlyCircle" );

		if ( trace.fraction < 1 ) {
			if ( too_far )
				trace.fraction /= 2;

			new_dir = fly_dir * trace.fraction + dir * ( 1 - trace.fraction );
			new_dir.normalize();

			goal = self.origin + new_dir * 200;
		} else {
			goal = trace.endpos;
		}

		fly.SetGoalPoint( goal );
	} else {
		fly.SetTurnSpeed( 20.0 );
	}

	fly.Evaluate( self );

	return qtrue;
}

void FlyCircle::End( Actor &self ) {
	fly.End( self );
}


/****************************************************************************

  FlyDive Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FlyDive, NULL ) {
	{ &EV_Behavior_Args, &FlyDive::SetArgs },
	{ NULL, NULL }
};
FlyDive::FlyDive() {
	anim = "fly";
	speed = 2000;
	damage = 10;
}

void FlyDive::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 ) {
		speed = ev->GetFloat( 2 );
	}

	if ( ev->NumArgs() > 2 ) {
		damage = ev->GetFloat( 3 );
	}
}

void FlyDive::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyDive::Begin( Actor &self ) {
	if ( anim.length() )
		self.SetAnim( anim );

	fly.Begin( self );

	if ( !self.IsEntityAlive( self.currentEnemy ) ) {
		return;
	}

	goal = self.currentEnemy->centroid - self.origin;
	goal.normalize();
	goal *= 10000;
	goal += self.origin;

	fly.SetGoalPoint( goal );

	fly.SetTurnSpeed( 100 );
	fly.SetSpeed( speed );
	fly.SetRandomAllowed( qfalse );
	fly.ForceGoal();
}

qboolean FlyDive::Evaluate( Actor &self ) {
	trace_t  trace;
	Vector   dir;
	Entity  *hit_entity;
	qboolean stuck;


	if ( !self.IsEntityAlive( self.currentEnemy ) )
		return qfalse;

	if ( self.origin.z < self.currentEnemy->origin.z - 100 )
		return qfalse;

	if ( self.lastmove == STEPMOVE_STUCK || self.lastmove == STEPMOVE_BLOCKED_BY_WATER ) {
		stuck = qtrue;

		dir = self.movedir * 100;

		trace = G_Trace( self.origin, self.mins, self.maxs, self.origin + dir, &self, self.edict->clipmask, qfalse, "FlyDive" );

		if ( trace.entityNum != ENTITYNUM_NONE ) {
			hit_entity = G_GetEntity( trace.entityNum );

			// Damage entity hit
			//if ( hit_entity->isSubclassOf( Sentient ) )
			if ( hit_entity->takedamage ) {
				//hit_entity->Damage( &self, &self, damage, Vector (0, 0, 0), Vector (0, 0, 0), Vector (0, 0, 0), 0, 0, MOD_CRUSH );
				dir.normalize();
				hit_entity->Damage( &self, &self, damage, self.centroid, dir, vec_zero, 0, 0, MOD_CRUSH );
				self.AddStateFlag( STATE_FLAG_MELEE_HIT );
				stuck = qfalse;
			}
		}

		// Make sure we really are still stuck

		if ( trace.fraction > 0.05 )
			stuck = qfalse;

		self.angles[PITCH] = 0;
		self.setAngles( self.angles );

		if ( stuck )
			self.AddStateFlag( STATE_FLAG_STUCK );

		return qfalse;
	}

	fly.Evaluate( self );

	return qtrue;
}

void FlyDive::End( Actor &self ) {
	fly.End( self );
}


/****************************************************************************

  FlyClimb Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, FlyClimb, NULL ) {
	{ &EV_Behavior_Args, &FlyClimb::SetArgs },
	{ NULL, NULL }
};
FlyClimb::FlyClimb() {
	anim = "fly";
	height = 500;
	speed = 0;
}

void FlyClimb::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		height = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 )
		speed = ev->GetFloat( 3 );
}

void FlyClimb::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyClimb::Begin( Actor &self ) {
	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	fly.Begin( self );

	if ( self.currentEnemy )
		height = self.currentEnemy->origin.z + height;
	else
		height = self.origin.z + height;

	goal = self.origin;
	goal.z = height;

	fly.SetTurnSpeed( 10 );

	fly.SetGoalPoint( goal );

	next_height_check = level.time + 2.0;
	last_check_height = self.origin.z;

	if ( speed )
		fly.SetSpeed( speed );
}

FlyToSplinePath::FlyToSplinePath() {
	speed = 0;
	turn_speed = 10;
	anim = "fly";
}

void FlyToSplinePath::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		turn_speed = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 )
		speed = ev->GetFloat( 3 );
}

void FlyToSplinePath::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FlyToSplinePath::Begin( Actor &self ) {
	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	fly.Begin( self );
	fly.SetTurnSpeed( turn_speed );

	if ( speed )
		fly.SetSpeed( speed );

	path_ent = FindSplineEntity( self );

	if ( path_ent )
		fly.SetGoalPoint( path_ent->origin );
}

qboolean FlyToSplinePath::Evaluate( Actor &self ) {
	Vector delta;

	if ( !path_ent ) {
		return qfalse;
	}

	if ( level.time == (int)level.time ) {
		fly.SetGoalPoint( path_ent->origin );
	}

	fly.Evaluate( self );

	delta = path_ent->origin - self.origin;

	if ( delta.length() < 170.0 ) {
		return qfalse;
	}

	return qtrue;
}

qboolean FlyClimb::Evaluate( Actor &self ) {
	if ( self.origin.z >= height ) {
		return qfalse;
	}

	if ( next_height_check < level.time ) {
		if ( self.origin.z < last_check_height + 25 )
			return qfalse;

		next_height_check = level.time + 2.0;
		last_check_height = self.origin.z;
	}

	if ( self.lastmove == STEPMOVE_OK )
		fly.SetGoalPoint( goal );

	fly.Evaluate( self );

	return qtrue;
}

void FlyClimb::End( Actor &self ) {
	fly.End( self );
}

CLASS_DECLARATION( Behavior, FlyToSplinePath, NULL ) {
	{ &EV_Behavior_Args, &FlyToSplinePath::SetArgs },
	{ NULL, NULL }
};
Entity *FlyToSplinePath::FindSplineEntity( Actor &self ) {
	Entity *ent;
	Entity *best;
	trace_t trace;

	best = NULL;

	for ( ent = findradius( NULL, self.origin, 2048 ); ent; ent = findradius( ent, self.origin, 2048 ) ) {
		if ( ent->isSubclassOf( SplinePath ) && ( ent->spawnflags & 0x80 ) && ( self.DistanceTo( ent ) < 999999.0 ) ) {
			trace = G_Trace( self.origin, self.mins, self.maxs, ent->origin, NULL, CONTENTS_SOLID, qfalse, "FlyToSplinePath" );

			if ( trace.fraction == 1.0 ) {
				best = ent;
			}
		}
	}

	return best;
}



/****************************************************************************

  Land Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Land, NULL ) {
	{ &EV_Behavior_Args, &Land::SetArgs },
	{ NULL, NULL }
};
Land::Land() {
	anim = "fly";
}

void Land::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );
}

void Land::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void Land::Begin( Actor &self ) {
	if ( anim.length() ) {
		self.SetAnim( anim );
	}

	self.velocity = "0 0 -20";
}

qboolean Land::Evaluate( Actor &self ) {
	self.angles[PITCH] = 0;
	self.angles[ROLL] = 0;

	self.setAngles( self.angles );

	self.velocity.z -= 20;

	if ( self.velocity.z < -200 ) {
		self.velocity.z = -200;
	}

	return (qboolean)!self.groundentity;
}

void Land::End( Actor &self ) {
}


/****************************************************************************

  Wander Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Wander, NULL ) {
	{ &EV_Behavior_Args, &Wander::SetArgs },
	{ NULL, NULL }
};
void Wander::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );
}

void Wander::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nseek:\n" );
	seek.ShowInfo( self );

	//gi.Printf( "\navoid:\n" );
	//avoid.ShowInfo( self );
}

void Wander::Begin( Actor &self ) {
	avoidtime = 0;
	avoidvec = vec_zero;

	//avoid.Begin( self );
	seek.Begin( self );
	seek.SetTargetVelocity( vec_zero );
	if ( anim.length() ) {
		self.SetAnim( anim );
	}
}

qboolean Wander::Evaluate( Actor &self ) {
	if ( ( self.lastmove != STEPMOVE_OK ) || ( avoidtime <= level.time ) ) {
		Vector dir;
		Vector ang;
		float  time;

		time = 5;
		//self.Chatter( "snd_idle", 4 );
		avoidvec = ChooseRandomDirection( self, avoidvec, &time, 0, qfalse );
		avoidtime = level.time + time;
	}

	if ( self.movespeed != 1 )
		seek.SetMaxSpeed( self.movespeed );
	else
		seek.SetMaxSpeed( 100 );

	seek.SetPosition( self.origin );
	seek.SetDir( self.movedir );
	seek.SetTargetPosition( avoidvec );

	if ( !seek.Evaluate( self ) ) {
		// we have reached the goal, re-evaluate
		avoidtime = 0;
	}

	/* avoid.SetMaxSpeed( self.movespeed * 2 );
   avoid.SetPosition( self.origin );
	avoid.SetDir( self.movedir );
	avoid.Evaluate( self ); */

	//self.Accelerate( seek.steeringforce + avoid.steeringforce );

	self.Accelerate( seek.steeringforce );

	return qtrue;
}

void Wander::End( Actor &self ) {
	//avoid.End( self );
	seek.End( self );
}


/****************************************************************************

  GetCloseToEnemy Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, GetCloseToEnemy, NULL ) {
	{ &EV_Behavior_Args, &GetCloseToEnemy::SetArgs },
	{ NULL, NULL }
};
GetCloseToEnemy::GetCloseToEnemy() {
	forever = qtrue;
}

void GetCloseToEnemy::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		forever = (qboolean)ev->GetBoolean( 2 );
	else
		forever = qtrue;
}

void GetCloseToEnemy::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );
}

void GetCloseToEnemy::Begin( Actor &self ) {
	if ( !anim.length() ) {
		anim = "run";
	}

	if ( anim != self.animname || self.newanim.length() ) {
		self.SetAnim( anim, EV_Actor_NotifyBehavior );
	}

	chase.UseNearestNode( qfalse );
	chase.Begin( self );
	wander.Begin( self );

	next_think_time = 0;
}

qboolean GetCloseToEnemy::Evaluate( Actor &self ) {
	qboolean result;

	if ( !self.currentEnemy )
		return qfalse;

	if ( next_think_time <= level.time ) {
		if ( self.groundentity && self.groundentity->s.number == self.currentEnemy->entnum ) {
			wander.Evaluate( self );
			result = qtrue;
		} else {
			chase.SetTarget( self.currentEnemy );

			result = chase.Evaluate( self );
		}

		if ( self.GetActorFlag( ACTOR_FLAG_SIMPLE_PATHFINDING ) )
			next_think_time = level.time + 2 * FRAMETIME;
		else
			next_think_time = 0;
	} else
		result = qtrue;

	if ( !forever && !result )
		return qfalse;

	return qtrue;
}

void GetCloseToEnemy::End( Actor &self ) {
	chase.End( self );
	wander.End( self );
}


/****************************************************************************

  GotoDeadEnemy Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, GotoDeadEnemy, NULL ) {
	{ &EV_Behavior_Args, &GotoDeadEnemy::SetArgs },
	{ NULL, NULL }
};
void GotoDeadEnemy::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );
}

void GotoDeadEnemy::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );
}

void GotoDeadEnemy::Begin( Actor &self ) {
	if ( !anim.length() ) {
		anim = "run";
	}

	if ( anim != self.animname || self.newanim.length() ) {
		self.SetAnim( anim, EV_Actor_NotifyBehavior );
	}

	chase.Begin( self );
}

qboolean GotoDeadEnemy::Evaluate( Actor &self ) {
	qboolean result;

	if ( !self.currentEnemy )
		return qfalse;

	if ( !self.currentEnemy->deadflag )
		return qfalse;

	chase.SetGoalPos( self.currentEnemy->origin );

	result = chase.Evaluate( self );

	if ( !result )
		return qfalse;

	return qtrue;
}

void GotoDeadEnemy::End( Actor &self ) {
	chase.End( self );
}


/****************************************************************************

  Investigate Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Investigate, NULL ) {
	{ &EV_Behavior_Args, &Investigate::SetArgs },
	{ NULL, NULL }
};
Investigate::Investigate() {
	investigate_time = 10;
	anim = "run";
}

void Investigate::SetArgs( Event *ev ) {
	anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		investigate_time = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 )
		return_to_original_location = (qboolean)ev->GetBoolean( 3 );
	else
		return_to_original_location = qtrue;
}

void Investigate::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );
	gi.Printf( "\nanim: %s\n", anim.c_str() );
	gi.Printf( "curioustime: %f\n", curioustime );
	gi.Printf( "goal: ( %f, %f, %f )\n", goal.x, goal.y, goal.z );
}

#define INVESTIGATE_MODE_INVESTIGATE	0
#define INVESTIGATE_MODE_TURN1			1
#define INVESTIGATE_MODE_RETURN			2
#define INVESTIGATE_MODE_TURN2			3
void Investigate::Begin( Actor &self ) {
	trace_t   trace;
	Vector    trace_start_pos;
	Vector    trace_end_pos;
	PathNode *goal_node;
	Vector    delta;
	float     xydist;


	// Find the goal position

	trace_start_pos = self.noise_position;
	trace_end_pos = trace_start_pos - "0 0 1000";

	trace = G_Trace( trace_start_pos, vec_zero, vec_zero, trace_end_pos, NULL, MASK_SOLID, qfalse, "Investigate" );

	goal = trace.endpos;

	// Find the nearest node to our goal

	goal_node = self.NearestNodeInPVS( goal );
	real_goal_position = self.noise_position;

	if ( goal_node )
		goal = goal_node->origin;

	self.SetActorFlag( ACTOR_FLAG_INVESTIGATING, qtrue );

	// We are only interested for a short period, if we can't get there, lets go back to what we were doing

	curioustime = level.time + investigate_time;
	self.Chatter( "snd_investigate", 10 );

	chase.Begin( self );
	chase.SetGoal( goal_node );

	turnto.Begin( self );

	// Don't allow guys to change their anim if we're already close enough to the goal

	delta = goal - self.origin;
	delta.z = 0;

	xydist = delta.length();

	if ( xydist >= 100 && anim.length() ) {
		self.SetAnim( anim );
	}

	mode = INVESTIGATE_MODE_INVESTIGATE;

	start_pos = self.origin;
	start_yaw = self.angles[YAW];
}

qboolean Investigate::Evaluate( Actor &self ) {
	Vector dir;
	Vector angles;
	Vector delta;
	float  xydist;


	switch ( mode ) {
	case INVESTIGATE_MODE_INVESTIGATE:

		// Go to spot where the noise was heard

		if ( !chase.Evaluate( self ) ) {
			mode = INVESTIGATE_MODE_TURN1;
			self.SetAnim( "idle" );
		}

		// See if we have investigated long enough

		if ( curioustime < level.time ) {
			mode = INVESTIGATE_MODE_RETURN;
			curioustime = level.time + investigate_time * 2;
		} else {
			// See if have gotten close enough to the noise position

			delta = goal - self.origin;
			delta.z = 0;

			xydist = delta.length();

			if ( xydist < 100 ) {
				mode = INVESTIGATE_MODE_TURN1;
				self.SetAnim( "idle" );
			}
		}

		break;
	case INVESTIGATE_MODE_TURN1:

		// Turn towards the noise position

		dir = real_goal_position - self.origin;
		angles = dir.toAngles();
		turnto.SetDirection( angles[YAW] );

		if ( !turnto.Evaluate( self ) ) {
			mode = INVESTIGATE_MODE_RETURN;
			curioustime = level.time + investigate_time * 2;
			self.SetAnim( anim );
		}

		break;
	case INVESTIGATE_MODE_RETURN:

		if ( !return_to_original_location )
			return qfalse;

		// Return back to our original position

		chase.SetGoalPos( start_pos );

		if ( !chase.Evaluate( self ) )
			mode = INVESTIGATE_MODE_TURN2;

		if ( curioustime < level.time )
			return qfalse;

		break;
	case INVESTIGATE_MODE_TURN2:

		if ( self.animname != "idle" )
			self.SetAnim( "idle" );

		// Turn back to our original direction

		turnto.SetDirection( start_yaw );
		if ( !turnto.Evaluate( self ) )
			return qfalse;

		break;
	}

	return qtrue;
}

void Investigate::End( Actor &self ) {
	self.SetActorFlag( ACTOR_FLAG_INVESTIGATING, qfalse );
	self.SetActorFlag( ACTOR_FLAG_NOISE_HEARD, qfalse );
	chase.End( self );
	turnto.End( self );
}



/****************************************************************************

  TurnInvestigate Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, TurnInvestigate, NULL ) {
	{ &EV_Behavior_Args, &TurnInvestigate::SetArgs },
	{ NULL, NULL }
};
void TurnInvestigate::SetArgs( Event *ev ) {
	left_anim = ev->GetString( 1 );
	right_anim = ev->GetString( 2 );
	turn_speed = ev->GetFloat( 3 );
}

void TurnInvestigate::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "goal: ( %f, %f, %f )\n", goal.x, goal.y, goal.z );
}

void TurnInvestigate::Begin( Actor &self ) {
	goal = self.noise_position;
	self.SetActorFlag( ACTOR_FLAG_INVESTIGATING, qtrue );

	seek.Begin( self );
	seek.SetTargetPosition( goal );

	self.SetAnim( "idle" );
}

qboolean TurnInvestigate::Evaluate( Actor &self ) {
	str    turn_anim_name;
	Vector dir;

	self.angles.AngleVectors( &dir );

	seek.SetTargetVelocity( vec_zero );
	seek.SetPosition( self.centroid );
	seek.SetDir( dir );
	seek.Evaluate( self );

	// See if we have turned all of the way to the noise position

	if ( seek.steeringforce[YAW] < .5 && seek.steeringforce[YAW] > -.5 )
		return qfalse;

	// Make sure we are not turning faster than out turn speed

	if ( seek.steeringforce[YAW] > turn_speed ) {
		seek.steeringforce[YAW] = turn_speed;
	}

	if ( seek.steeringforce[YAW] < -turn_speed ) {
		seek.steeringforce[YAW] = -turn_speed;
	}

	seek.steeringforce[PITCH] = 0;
	seek.steeringforce[ROLL] = 0;

	// Set the correct animation (left or right)

	if ( seek.steeringforce[YAW] > 0 )
		turn_anim_name = left_anim;
	else
		turn_anim_name = right_anim;

	if ( turn_anim_name != self.animname )
		self.SetAnim( turn_anim_name );

	// Actually turn here

	self.Accelerate( seek.steeringforce );

	return qtrue;
}

void TurnInvestigate::End( Actor &self ) {
	self.SetActorFlag( ACTOR_FLAG_INVESTIGATING, qfalse );
	self.SetActorFlag( ACTOR_FLAG_NOISE_HEARD, qfalse );
	seek.End( self );
}


/****************************************************************************

  TurnToEnemy Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, TurnToEnemy, NULL ) {
	{ &EV_Behavior_Args, &TurnToEnemy::SetArgs },
	{ &EV_Behavior_AnimDone, &TurnToEnemy::AnimDone },
	{ NULL, NULL }
};
void TurnToEnemy::SetArgs( Event *ev ) {
	left_anim = ev->GetString( 1 );
	right_anim = ev->GetString( 2 );
	turn_speed = ev->GetFloat( 3 );
	forever = (qboolean)ev->GetBoolean( 4 );

	if ( ev->NumArgs() > 4 )
		use_last_known_position = (qboolean)ev->GetBoolean( 5 );
	else
		use_last_known_position = qfalse;
}

void TurnToEnemy::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void TurnToEnemy::Begin( Actor &self ) {
	seek.Begin( self );

	self.SetAnim( "idle" );
}

void TurnToEnemy::AnimDone( Event *ev ) {
	anim_done = qtrue;
}

qboolean TurnToEnemy::Evaluate( Actor &self ) {
	str    turn_anim_name;
	Vector dir;

	if ( !self.currentEnemy )
		return qfalse;

	self.angles.AngleVectors( &dir );

	if ( use_last_known_position )
		seek.SetTargetPosition( self.last_known_enemy_pos );
	else
		seek.SetTargetPosition( self.currentEnemy->origin );

	seek.SetTargetVelocity( vec_zero );
	seek.SetPosition( self.centroid );
	seek.SetDir( dir );
	seek.Evaluate( self );

	// See if we have turned all of the way to the enemy position

	if ( seek.steeringforce[YAW] < .5 && seek.steeringforce[YAW] > -.5 )
		seek.steeringforce[YAW] = 0;

	// Make sure we are not turning faster than out turn speed

	if ( seek.steeringforce[YAW] > turn_speed ) {
		seek.steeringforce[YAW] = turn_speed;
	}

	if ( seek.steeringforce[YAW] < -turn_speed ) {
		seek.steeringforce[YAW] = -turn_speed;
	}

	seek.steeringforce[PITCH] = 0;
	seek.steeringforce[ROLL] = 0;

	// Set the correct animation (left or right)

	if ( seek.steeringforce[YAW] > 0 )
		turn_anim_name = left_anim;
	else if ( seek.steeringforce[YAW] < 0 )
		turn_anim_name = right_anim;
	else if ( anim_done )
		turn_anim_name = "idle";
	else
		turn_anim_name = self.animname.c_str();

	if ( turn_anim_name != self.animname )
		self.SetAnim( turn_anim_name, EV_Actor_NotifyBehavior );

	// Actually turn here

	self.Accelerate( seek.steeringforce );

	// See if we have turned all of the way to the enemy position

	if ( seek.steeringforce[YAW] < turn_speed && seek.steeringforce[YAW] > -turn_speed && !forever )
		return qfalse;

	anim_done = qfalse;

	return qtrue;
}

void TurnToEnemy::End( Actor &self ) {
	seek.End( self );
}


/****************************************************************************

  PickupEntity Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, PickupEntity, NULL ) {
	{ &EV_Behavior_Args, &PickupEntity::SetArgs },
	{ &EV_Behavior_AnimDone, &PickupEntity::AnimDone },
	{ NULL, NULL }
};
void PickupEntity::SetArgs( Event *ev ) {
	ent_to_pickup = ev->GetEntity( 1 );
	pickup_anim_name = ev->GetString( 2 );
}

void PickupEntity::Begin( Actor &self ) {
	anim_done = qfalse;
	self.pickup_ent = ent_to_pickup;

	self.SetAnim( pickup_anim_name.c_str(), EV_Actor_NotifyBehavior );
}

void PickupEntity::AnimDone( Event *ev ) {
	anim_done = qtrue;
}

qboolean PickupEntity::Evaluate( Actor &self ) {
	if ( !ent_to_pickup )
		return qfalse;

	if ( anim_done )
		return qfalse;

	return qtrue;
}

void PickupEntity::End( Actor &self ) {
	self.SetAnim( "idle" );
	self.pickup_ent = NULL;
}


/****************************************************************************

  ThrowEntity Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, ThrowEntity, NULL ) {
	{ &EV_Behavior_Args, &ThrowEntity::SetArgs },
	{ &EV_Behavior_AnimDone, &ThrowEntity::AnimDone },
	{ NULL, NULL }
};
void ThrowEntity::SetArgs( Event *ev ) {
	throw_anim_name = ev->GetString( 1 );
}

void ThrowEntity::Begin( Actor &self ) {
	anim_done = qfalse;
	self.SetAnim( throw_anim_name, EV_Actor_NotifyBehavior );
}

void ThrowEntity::AnimDone( Event *ev ) {
	anim_done = qtrue;
}

qboolean ThrowEntity::Evaluate( Actor &self ) {
	if ( anim_done )
		return qfalse;

	return qtrue;
}

void ThrowEntity::End( Actor &self ) {
	self.SetAnim( "idle" );
}


CLASS_DECLARATION( Behavior, BurrowAttack, NULL ) {
	{ &EV_Behavior_Args, &BurrowAttack::SetArgs },
	{ NULL, NULL }
};
void BurrowAttack::SetArgs( Event *ev ) {
	use_last_known_position = (qboolean)ev->GetBoolean( 1 );
}

void BurrowAttack::Begin( Actor &self ) {
	burrow_mode = 0;
	start_time = level.time;
	stage = 0;
	too_close = qfalse;
}

qboolean BurrowAttack::Evaluate( Actor &self ) {
	Vector  attack_dir;
	Vector  new_origin;
	float   total_dist;
	Vector  start_pos;
	Vector  end_pos;
	trace_t trace;
	int     cont;
	Vector  temp_endpos;

	if ( !self.currentEnemy )
		return qfalse;

	if ( too_close )
		return qfalse;

	switch ( burrow_mode ) {
	case 0:
		if ( start_time + 1.0f < level.time ) {
			if ( self.currentEnemy ) {
				if ( use_last_known_position ) {
					goal = self.last_known_enemy_pos;
				} else {
					goal = self.currentEnemy->origin;
				}

				start_pos = goal + "0 0 10";
				end_pos = start_pos + "0 0 -250";

				trace = G_Trace( start_pos, vec_zero, vec_zero, end_pos, NULL, MASK_DEADSOLID, qfalse, "BurrowAttack::Begin" );

				goal = trace.endpos;
			}

			attack_dir = goal - self.origin;
			total_dist = attack_dir.normalize();

			if ( total_dist < 300 ) {
				too_close = qtrue;
			}

			attack_origin = self.origin + attack_dir * 100;

			stage = 0;
			burrow_speed = total_dist / 1.25;
			burrow_mode = 1;
		}

		break;

	case 1:
		attack_dir = goal - attack_origin;
		total_dist = attack_dir.normalize();

		if ( total_dist < burrow_speed ) {
			new_origin = goal;
		} else {
			new_origin = attack_origin + attack_dir * burrow_speed;
		}

		start_pos = attack_origin + attack_dir + "0 0 10";
		end_pos = start_pos + "0 0 -500";

		trace = G_Trace( start_pos, vec_zero, vec_zero, end_pos, NULL, MASK_DEADSOLID | MASK_WATER, qfalse, "BurrowAttack" );

		temp_endpos = trace.endpos;
		temp_endpos -= "0 0 5";
		cont = gi.pointcontents( temp_endpos, 0 );

		attack_origin = new_origin;

		if ( attack_origin == goal ) {
			SpawnArm( self, leg1, attack_origin, "popup", 0 );
			burrow_mode = 2;
		}

		break;

	case 2:
		return qfalse;
	}

	return qtrue;
}

void BurrowAttack::SpawnArm( Actor &self, AnimatePtr &leg, Vector arm_origin, const char *anim_name, float angle ) {
	Vector  angles;
	trace_t trace;
	Vector  start_pos;
	Vector  end_pos;
	str     anim_to_play;
	Vector  dir;

	start_pos = arm_origin + "0 0 64";
	end_pos = arm_origin - "0 0 100";

	trace = G_Trace( start_pos, Vector( -10, -10, 0 ), Vector( 10, 10, 0 ), end_pos, (Entity *)NULL, MASK_DEADSOLID, qfalse, "BurrowAttack" );

	arm_origin = trace.endpos;

	// Make sure can spawn here

	end_pos = arm_origin + "0 0 50";

	trace = G_Trace( arm_origin, Vector( -10, -10, 0 ), Vector( 10, 10, 0 ), end_pos, (Entity *)NULL, MASK_DEADSOLID, qfalse, "BurrowAttack" );

	if ( trace.fraction < 1 || trace.startsolid || trace.allsolid ) {
		if ( trace.entityNum == ENTITYNUM_WORLD || !( trace.ent && trace.ent->entity && trace.ent->entity->takedamage ) )
			return;
	}

	// Spawn leg

	leg = new Animate;

	leg->setModel( "c_queen1_popup.tik" );
	leg->setOrigin( arm_origin );

	leg->ProcessPendingEvents();

	//leg->edict->clipmask	= MASK_MONSTERSOLID;
	leg->setContents( 0 );
	leg->setSolidType( SOLID_NOT );

	angles = vec_zero;
	angles[YAW] = angle;

	leg->setAngles( angles );

	anim_to_play = anim_name;

	start_pos = arm_origin + "0 0 10";

	angles.AngleVectors( &dir );

	end_pos = start_pos + dir * 250;

	MeleeAttack( start_pos, end_pos, 30, &self, MOD_IMPALE, 10, 0, 0, 400, qtrue, NULL );

	leg->RandomAnimate( anim_to_play.c_str(), EV_Remove );
}

void BurrowAttack::End( Actor &self ) {
}


/****************************************************************************

  CircleEnemy Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, CircleEnemy, NULL ) {
	{ &EV_Behavior_Args, &CircleEnemy::SetArgs },
	{ NULL, NULL }
};
void CircleEnemy::SetArgs( Event *ev ) {
	center_part_name = ev->GetString( 1 );
}

void CircleEnemy::Begin( Actor &self ) {
	ent_to_circle = self.currentEnemy;
	last_angle_change = 0;
}

float CircleEnemy::GetAngleDiff( Actor &self, Actor *center_actor, Vector origin ) {
	Vector dir;
	Vector enemy_angles;
	Vector actor_angles;
	float  angle_diff;

	dir = ent_to_circle->origin - center_actor->origin;
	enemy_angles = dir.toAngles();

	dir = origin - center_actor->origin;
	actor_angles = dir.toAngles();

	angle_diff = AngleDelta( actor_angles[YAW], enemy_angles[YAW] );

	return angle_diff;
}

#define MAX_CIRCLE_ACCELERATION  .125
#define MAX_CIRCLE_VELOCITY  10
qboolean CircleEnemy::Evaluate( Actor &self ) {
	Vector dir;
	Actor *center_actor;
	Vector actor_angles;
	float  angle_diff;
	float  other_angle_diff;
	float  abs_angle_diff;
	float  other_abs_angle_diff = 180;
	float  angle_change = MAX_CIRCLE_VELOCITY;
	float  length;
	float  real_angle_change;
	Actor *other;


	if ( !ent_to_circle )
		return qfalse;

	center_actor = self.FindPartActor( center_part_name.c_str() );

	if ( !center_actor )
		return qfalse;

	angle_diff = GetAngleDiff( self, center_actor, self.origin );

	if ( angle_diff < 0 )
		abs_angle_diff = -angle_diff;
	else
		abs_angle_diff = angle_diff;

	other = self.FindPartActor( self.part_name );

	if ( other ) {
		other_angle_diff = GetAngleDiff( self, center_actor, other->origin );

		if ( other_angle_diff < 0 )
			other_abs_angle_diff = -other_angle_diff;
		else
			other_abs_angle_diff = other_angle_diff;
	}

	if ( abs_angle_diff < other_abs_angle_diff ) {
		// Turn towards enemy

		if ( abs_angle_diff < angle_change )
			angle_change = abs_angle_diff;

		if ( angle_diff < 0 )
			real_angle_change = angle_change;
		else
			real_angle_change = -angle_change;
	} else {
		// Turn away from enemy

		if ( 180 - abs_angle_diff < angle_change )
			angle_change = 180 - abs_angle_diff;

		if ( angle_diff < 0 )
			real_angle_change = -angle_change;
		else
			real_angle_change = angle_change;
	}

	if ( real_angle_change < 1.0 && real_angle_change > -1.0 )
		real_angle_change = 0;

	if ( real_angle_change > 0 ) {
		if ( real_angle_change > last_angle_change + MAX_CIRCLE_ACCELERATION )
			real_angle_change = last_angle_change + MAX_CIRCLE_ACCELERATION;
	} else if ( real_angle_change < 0 ) {
		if ( real_angle_change < last_angle_change - MAX_CIRCLE_ACCELERATION )
			real_angle_change = last_angle_change - MAX_CIRCLE_ACCELERATION;
	}

	last_angle_change = real_angle_change;

	dir = self.origin - center_actor->origin;
	length = dir.length();

	actor_angles = dir.toAngles();
	actor_angles[YAW] += real_angle_change;

	// Find new position

	actor_angles.AngleVectors( &dir, NULL, NULL );

	dir *= length;
	dir.z = 0;

	self.setOrigin( center_actor->origin + dir );

	// Set the actors angle to look at the center

	dir[0] = -dir[0];
	dir[1] = -dir[1];
	dir[2] = -dir[2];

	self.angles[YAW] = dir.toYaw();
	self.setAngles( self.angles );

	return qtrue;
}

void CircleEnemy::End( Actor &self ) {
}



/****************************************************************************

  ShockWater Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, ShockWater, NULL ) {
	{ NULL, NULL }
};
ShockWater::ShockWater() {
	left_beam = NULL;
	right_beam = NULL;
	center_beam = NULL;
	already_started = qfalse;
}

void ShockWater::Begin( Actor &self ) {
}

qboolean ShockWater::Evaluate( Actor &self ) {
	Vector  left_tag_orig;
	Vector  right_tag_orig;
	Vector  end_pos;
	Vector  center_point;
	Actor  *center_actor;
	trace_t trace;
	Entity *hit_entity;
	Vector  diff_vect;
	float   diff;
	Vector  dir;

	if ( !self.currentEnemy )
		return qfalse;

	if ( self.newanimnum == -1 && !already_started ) {
		// Get tag positions
		self.GetTag( "tag_left", &left_tag_orig );
		self.GetTag( "tag_right", &right_tag_orig );

		// Get end position
		end_pos = left_tag_orig + right_tag_orig;
		end_pos *= .5;
		end_pos[2] -= 120;

		dir = end_pos - self.origin;
		dir.z = 0;
		dir *= 0.5;

		end_pos += dir;

		// Add the left and right beams
		left_beam = CreateBeam( NULL, "emap1", left_tag_orig, end_pos, 10, 1.5f, 0.2f );
		right_beam = CreateBeam( NULL, "emap1", right_tag_orig, end_pos, 10, 1.5f, 0.2f );

		center_actor = self.FindPartActor( "body" );
		if ( center_actor ) {
			center_point = center_actor->origin;
		}

		trace = G_Trace( center_point, vec_zero, vec_zero, end_pos, &self, MASK_SHOT, qfalse, "ShockAttack" );
		if ( trace.fraction < 1.0 && trace.entityNum != center_actor->entnum ) {
			hit_entity = G_GetEntity( trace.entityNum );
			if ( hit_entity ) {
				center_point = hit_entity->origin;
			}
		} else {
			// Shock head
			center_actor->AddStateFlag( STATE_FLAG_IN_PAIN );
			center_actor->SpawnEffect( "fx_elecstrike.tik", center_actor->centroid );
			center_actor->Sound( "sound/weapons/sword/electric/hitmix2.wav", 0, 1, 500 );
		}

		// create the center beam
		center_beam = CreateBeam( NULL, "emap1", end_pos, center_point, 20, 3.0f, 0.2f );

		// Damage player if in water
		if ( center_actor ) {
			diff_vect = self.currentEnemy->origin - center_actor->origin;
			diff_vect[2] = 0;

			diff = diff_vect.length();
			//if ( diff < 240 && self.currentEnemy->groundentity )
			if ( diff < 350 && self.currentEnemy->groundentity ) {
				self.currentEnemy->Damage( &self, &self, 10, Vector( 0, 0, 0 ), Vector( 0, 0, 0 ), Vector( 0, 0, 0 ), 0, 0, MOD_ELECTRICWATER );
			}
		}

		already_started = qtrue;
	}

	return qtrue;
}

void ShockWater::End( Actor &self ) {
	delete left_beam;
	delete right_beam;
	delete center_beam;
}


/****************************************************************************

  Shock Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Shock, NULL ) {
	{ &EV_Behavior_Args, &Shock::SetArgs },
	{ NULL, NULL }
};
Shock::Shock() {
	beam = NULL;
	damage = 10;
	already_started = qfalse;
	random_angle = 0;
}

void Shock::SetArgs( Event *ev ) {
	tag_name = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 ) {
		damage = ev->GetInteger( 2 );
	}

	if ( ev->NumArgs() > 2 ) {
		random_angle = ev->GetFloat( 3 );
	}
}

void Shock::Begin( Actor &self ) {
}

qboolean Shock::Evaluate( Actor &self ) {
	Vector  tag_orig;
	Vector  angles;
	Vector  end_pos;
	trace_t trace;
	Vector  dir;
	float   yaw_diff;


	if ( !self.currentEnemy )
		return qfalse;

	if ( self.newanimnum == -1 && !already_started ) {
		// Get tag position
		if ( tag_name.length() == 0 ) {
			return qfalse;
		}

		self.GetTag( tag_name.c_str(), &tag_orig );

		// See if the enemy is in front of us

		dir = self.currentEnemy->origin - self.origin;
		angles = dir.toAngles();

		yaw_diff = AngleNormalize180( angles[YAW] - self.angles[YAW] );

		if ( yaw_diff < 60 && yaw_diff > -60 ) {
			// The enemy is in front of us

			angles[YAW] += G_CRandom( random_angle );

			angles.AngleVectors( &end_pos, NULL, NULL );
			end_pos *= 500;
			end_pos += tag_orig;
			end_pos.z -= 100;
		} else {
			// Get end position
			angles = self.angles;

			angles[YAW] += G_Random( random_angle ) - random_angle / 2;
			angles[PITCH] = 0;
			angles[ROLL] = 0;

			angles.AngleVectors( &end_pos, NULL, NULL );
			end_pos *= 500;
			end_pos += tag_orig;
			end_pos.z -= 100;
		}

		trace = G_Trace( tag_orig, Vector( -15, -15, -15 ), Vector( 15, 15, 15 ), end_pos, &self, MASK_SHOT, qfalse, "ShockAttack" );

		if ( trace.fraction < 1.0 && trace.entityNum == self.currentEnemy->entnum ) {
			end_pos = self.currentEnemy->centroid;
			dir = end_pos - tag_orig;
			dir.normalize();
			self.currentEnemy->Damage( &self, &self, damage, vec_zero, dir, vec_zero, 0, 0, MOD_ELECTRIC );
		}

		// Add the beam
		beam = CreateBeam( NULL, "emap1", tag_orig, end_pos, 20, 1.5f, 0.2f );

		already_started = qtrue;
	} else if ( already_started ) {
		self.GetTag( tag_name.c_str(), &tag_orig );

		if ( beam )
			beam->setOrigin( tag_orig );
	}

	return qtrue;
}

void Shock::End( Actor &self ) {
	if ( beam ) {
		beam->ProcessEvent( EV_Remove );
		beam = NULL;
	}
}


/****************************************************************************

  CircleAttack Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, CircleAttack, NULL ) {
	{ &EV_Behavior_Args, &CircleAttack::SetArgs },
	{ NULL, NULL }
};
CircleAttack::CircleAttack() {
}

void CircleAttack::SetArgs( Event *ev ) {
	command = ev->GetString( 1 );
	direction = ev->GetString( 2 );
}

Actor *CircleAttack::FindClosestPart( Actor &self, float angle ) {
	float   closest_diff = 360;
	int     i;
	part_t *part;
	Entity *partent;
	Actor  *partact;
	Vector  dir;
	Vector  angles;
	float   angle_diff;
	Actor  *closest_part = NULL;

	for ( i = 1; i <= self.parts.NumObjects(); i++ ) {
		part = &self.parts.ObjectAt( i );

		partent = part->ent;
		partact = (Actor *)partent;

		if ( partact && partact->part_name == "smallarm" ) {
			dir = partact->origin - self.origin;
			angles = dir.toAngles();

			angle_diff = AngleDelta( angles[YAW], angle );

			if ( angle_diff < 0 ) {
				angle_diff = -angle_diff;
			}

			if ( angle_diff < closest_diff ) {
				closest_part = partact;
				closest_diff = angle_diff;
			}
		}
	}

	return closest_part;
}

void CircleAttack::Begin( Actor &self ) {
	float  random_direction;
	Actor *closest_part;

	// Pick which arm to start with
	random_direction = G_Random( 360 );

	closest_part = FindClosestPart( self, random_direction );
	if ( closest_part != NULL ) {
		first_part = closest_part;
		current_part = closest_part;

		closest_part->command = command;
		next_time = level.time + 0.2f;
	}

	current_direction = 1;

	if ( direction == "counterclockwise" ) {
		current_direction = 0;
	}

	number_of_attacks = 1;
}

qboolean CircleAttack::Evaluate( Actor &self ) {
	Entity *current_part_entity;
	Actor  *current_part_actor;
	Vector  dir;
	Vector  angles;
	Actor  *closest_part;

	if ( level.time >= next_time ) {
		current_part_entity = current_part;
		current_part_actor = (Actor *)current_part_entity;

		// Find the next part

		dir = current_part_actor->origin - self.origin;
		angles = dir.toAngles();

		if ( direction == "changing" ) {
			if ( number_of_attacks >= 20 ) {
				return qfalse;
			}

			if ( G_Random( 1 ) < .3 ) {
				current_direction = !current_direction;
			}
		}

		if ( current_direction == 1 ) {
			angles[YAW] -= 360 / 8;
		} else {
			angles[YAW] += 360 / 8;
		}

		closest_part = FindClosestPart( self, angles[YAW] );

		if ( ( closest_part == first_part ) && ( direction != "changing" ) ) {
			return qfalse;
		}

		current_part = closest_part;

		closest_part->command = command;
		next_time = level.time + 0.2f;

		number_of_attacks++;
	}

	return qtrue;
}

void CircleAttack::End( Actor &self ) {
}


/****************************************************************************

  DragEnemy Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, DragEnemy, NULL ) {
	{ &EV_Behavior_Args, &DragEnemy::SetArgs },
	{ NULL, NULL }
};
void DragEnemy::SetArgs( Event *ev ) {
	tag_name = ev->GetString( 1 );
	enemy_tag_name = ev->GetString( 2 );
	damage = ev->GetInteger( 3 );
}

void DragEnemy::Begin( Actor &self ) {
	ent_to_drag = self.currentEnemy;

	if ( ent_to_drag->client )
		( (Player *)(Entity *)ent_to_drag )->SetGrabbed( qtrue );

	attached = qfalse;

	if ( damage > 0 ) {
		ent_to_drag->Damage( &self, &self, damage, vec_zero, vec_zero, vec_zero, 0, 0, MOD_CRUSH );
	}

	target_yaw = self.angles[YAW];
}

qboolean DragEnemy::Evaluate( Actor &self ) {
	Vector orig;
	str    anim_name;

	if ( ent_to_drag && !attached ) {
		if ( damage > 0 ) {
			Event *ev;

			if ( ent_to_drag->client ) {
				ent_to_drag->GetTag( enemy_tag_name.c_str(), &offset );
				offset -= ent_to_drag->origin;
				offset *= -1;
			} else {
				offset[2] = ( ent_to_drag->absmin[2] - ent_to_drag->absmax[2] ) * 0.5f;

				if ( offset[2] < -40 ) {
					offset[2] -= 25;
				}
			}

			ev = new Event( EV_Attach );
			ev->AddEntity( &self );
			ev->AddString( tag_name.c_str() );
			ev->AddInteger( qfalse );
			ev->AddVector( offset );
			ent_to_drag->ProcessEvent( ev );

			ent_to_drag->flags |= FL_PARTIAL_IMMOBILE;
		}

		attached = qtrue;
	}

	return qtrue;
}

void DragEnemy::End( Actor &self ) {
}


/****************************************************************************

  Spin Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Spin, NULL ) {
	{ &EV_Behavior_Args, &Spin::SetArgs },
	{ NULL, NULL }
};
Spin::Spin() {
	speed = 500.0;
}

void Spin::SetArgs( Event *ev ) {
	speed = ev->GetFloat( 1 );
}

void Spin::Begin( Actor &self ) {
	SpinningPlant *spinningPlant = (SpinningPlant *)&self;

	if ( spinningPlant->spinner_clip ) {
		spinningPlant->spinner_clip->avelocity.y = speed;
	}
}

qboolean Spin::Evaluate( Actor &self ) {
	return qtrue;
}

void Spin::End( Actor &self ) {
	SpinningPlant *spinningPlant = (SpinningPlant *)&self;

	if ( spinningPlant->spinner_clip ) {
		spinningPlant->spinner_clip->avelocity.y = 0;
	}
}


/****************************************************************************

  Digest Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Digest, NULL ) {
	{ &EV_Behavior_AnimDone, &Digest::AnimDone },
	{ NULL, NULL }
};
void Digest::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void Digest::Begin( Actor &self ) {
	Entity *ent;

	spitting = qfalse;
	spit = qfalse;
	yuck = qfalse;

	self.SetAnim( "digest" );

	// Default digest time to current level time
	digest_time = level.time;

	for ( ent = findradius( NULL, self.origin, 150 ); ent; ent = findradius( ent, self.origin, 150 ) ) {
		if ( ent->client ) {
			if ( ( self.origin - ent->origin ).length() < 150 ) {
				Eat( ent, self );
			}
		}
	}

	// Make sure to spit out immediately if its yucky
	if ( yuck ) {
		digest_time = 0;
	}

	self.setContents( CONTENTS_SOLID );
	self.setSize( "-48 -48 0", "48 48 200" );
}

void Digest::Eat( Entity *food, Actor &self ) {
	EntityPtr food_ptr( food );
	float     mass;

	if ( food && food->client ) {
		( (Player *)food )->SetGrabbed( qtrue );
	}

	food->hideModel();

	food->flags |= FL_IMMOBILE;
	VectorCopy( self.centroid, food->origin );
	food->setOrigin( food->origin );

	if ( food->edict->s.eFlags & EF_ANTISBJUICE ) {
		yuck = qtrue;
	}

	mass = food->mass;
	if ( mass < 50 ) {
		mass = 50;
	} else if ( mass > 300 ) {
		mass = 300;
	}

	digest_time += mass / 200 + 1;
	foodlist.AddObject( food_ptr );

	food->ProcessEvent( EV_Sentient_StopOnFire );

	if ( !yuck && food->isSubclassOf( Player ) ) {
		food->Sound( "snd_longdeath", CHAN_BODY );
	}
}

qboolean Digest::Evaluate( Actor &self ) {
	Vector  vel( 0, 0, 0 );
	Entity *ent;
	Entity *target;
	float   weight;
	Vector *pv;
	int     i;

	if ( !spitting ) {
		if ( digest_time < level.time ) {
			if ( foodlist.NumObjects() > 0 ) {
				spitting = qtrue;
				anim_done = qfalse;
				self.SetAnim( "spit", EV_Actor_NotifyBehavior );
				spit_time = level.time + 0.25;
			} else {
				self.ProcessEvent( EV_ActorOnlyShootable );
				return qfalse;
			}
		}

		if ( !spitting ) {
			return qtrue;
		}
	}

	if ( !spit && spit_time < level.time ) {
		spit = qtrue;
		self.ProcessEvent( EV_ActorOnlyShootable );

		// Spit all of the digested entities out
		for ( i = 1; i <= foodlist.NumObjects(); i++ ) {
			ent = foodlist.ObjectAt( i );
			if ( ent ) {
				if ( ent->client ) {
					( (Player *)ent )->SetGrabbed( qfalse );
				}

				// Only damage the entity if we digested it
				if ( !yuck ) {
					ent->Damage( &self, &self, 24, Vector( 0, 0, 0 ), Vector( 0, 0, 0 ), Vector( 0, 0, 0 ), 0, 0, MOD_EAT );
				}

				VectorCopy( self.centroid, ent->origin );
				if ( ent->mass < 50 ) {
					weight = 50;
				} else {
					weight = ent->mass;
				}

				ent->setOrigin( ent->origin );
				ent->showModel();
				ent->flags ^= FL_IMMOBILE;

				if ( self.target.length() > 0 && ( target = G_FindTarget( &self, self.target.c_str() ) ) != NULL ) {
					ent->velocity = G_CalculateImpulse( ent->origin, target->origin, 350, 1 );
				} else {
					vel.x = G_CRandom( 100 );
					vel[1] = G_CRandom( 100 );
					vel.z = 200;
					vel.normalize();
					pv = &vel;
					ent->velocity += *pv * ( 150000 / weight );
				}

				ent->VelocityModified();
			}
		}
	}

	if ( spitting && anim_done ) {
		return qfalse;
	}

	return qtrue;
}

void Digest::AnimDone( Event *ev ) {
	anim_done = qtrue;
}

void Digest::End( Actor &self ) {
	Vector  vel( 0, 0, 0 );
	Entity *ent;
	Entity *target;
	float   weight;
	Vector *pv;
	int     i;

	if ( !spit ) {
		spit = qtrue;
		for ( i = 1; i <= foodlist.NumObjects(); i++ ) {
			ent = foodlist.ObjectAt( i );
			if ( ent ) {
				if ( ent->client ) {
					( (Player *)ent )->SetGrabbed( qfalse );
				}

				VectorCopy( self.centroid, ent->origin );
				if ( ent->mass < 50 ) {
					weight = 50;
				} else {
					weight = ent->mass;
				}

				ent->setOrigin( ent->origin );
				ent->showModel();
				ent->flags ^= FL_IMMOBILE;

				if ( self.target.length() > 0 && ( target = G_FindTarget( &self, self.target.c_str() ) ) != NULL ) {
					ent->velocity = G_CalculateImpulse( ent->origin, target->origin, 350, 1 );
				} else {
					vel[0] = G_CRandom( 200 );
					vel[1] = G_CRandom( 200 );
					vel[2] = 200;
					vel.normalize();
					pv = &vel;
					ent->velocity += *pv * ( 150000 / weight );
				}

				ent->VelocityModified();
			}
		}
	}
}


/****************************************************************************

  Teleport Class Definition

****************************************************************************/

#define TELEPORT_BEHIND   0
#define TELEPORT_TOLEFT   1
#define TELEPORT_TORIGHT  2
#define TELEPORT_INFRONT  3

#define TELEPORT_NUMBER_OF_POSITIONS  4

CLASS_DECLARATION( Behavior, Teleport, NULL ) {
	{ NULL, NULL }
};
void Teleport::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void Teleport::Begin( Actor &self ) {
}

qboolean Teleport::TestPosition( Actor &self, int test_pos, Vector &good_position, qboolean use_enemy_dir ) {
	Vector  test_position;
	Vector  enemy_angles;
	Vector  enemy_forward;
	Vector  enemy_left;
	trace_t trace;


	// Get the position to test

	if ( use_enemy_dir ) {
		// Get the enemy direction info

		enemy_angles = self.currentEnemy->angles;
		enemy_angles.AngleVectors( &enemy_forward, &enemy_left );

		test_position = self.currentEnemy->origin;

		if ( test_pos == TELEPORT_BEHIND )
			test_position -= enemy_forward * 75;
		else if ( test_pos == TELEPORT_INFRONT )
			test_position += enemy_forward * 75;
		else if ( test_pos == TELEPORT_TOLEFT )
			test_position += enemy_left * 75;
		else
			test_position -= enemy_left * 75;
	} else {
		test_position = self.currentEnemy->origin;

		if ( test_pos == TELEPORT_BEHIND )
			test_position += "-60 0 0";
		else if ( test_pos == TELEPORT_INFRONT )
			test_position += "60 0 0";
		else if ( test_pos == TELEPORT_TOLEFT )
			test_position += "0 -60 0";
		else
			test_position += "0 60 0";
	}

	//test_position += "0 0 16";
	test_position += "0 0 64";

	// Test to see if we can fit at the new position

	trace = G_Trace( test_position, self.mins, self.maxs, test_position - "0 0 1000", &self, self.edict->clipmask, qfalse, "Teleport::TestPosition" );

	if ( trace.allsolid || trace.startsolid )
		//if ( trace.allsolid )
		return qfalse;

	// Make sure we can see the enemy from this position

	//if ( !self.CanSeeEnemyFrom( trace.endpos ) )
	if ( !self.IsEntityAlive( self.currentEnemy ) || !self.CanSeeFrom( trace.endpos, self.currentEnemy ) )
		return qfalse;

	// This is a good position

	good_position = trace.endpos;
	return qtrue;
}

qboolean Teleport::Evaluate( Actor &self ) {
	int      current_position;
	float    random_number;
	Vector   teleport_position;
	qboolean teleport_position_found;
	Vector   new_position;
	int      i;
	Vector   dir;
	Vector   angles;


	// Make sure we stll have an enemy to teleport near

	if ( !self.currentEnemy )
		return qfalse;

	// Default the teleport position to where we are now

	teleport_position = self.origin;
	teleport_position_found = qfalse;

	// Determine which position to try first

	random_number = G_Random();

	if ( random_number < .5 )
		current_position = TELEPORT_BEHIND;
	else if ( random_number < .7 )
		current_position = TELEPORT_TOLEFT;
	else if ( random_number < .9 )
		current_position = TELEPORT_TORIGHT;
	else
		current_position = TELEPORT_INFRONT;

	// Try positions

	for ( i = 0; i < TELEPORT_NUMBER_OF_POSITIONS; i++ ) {
		// Test this position

		if ( TestPosition( self, current_position, new_position, qtrue ) ) {
			teleport_position = new_position;
			teleport_position_found = qtrue;
			break;
		}

		// Try the next position

		current_position++;

		if ( current_position >= TELEPORT_NUMBER_OF_POSITIONS )
			current_position = 0;
	}

	if ( !teleport_position_found ) {
		// Try again with not using the enemies angles

		if ( current_position >= TELEPORT_NUMBER_OF_POSITIONS )
			current_position = 0;

		for ( i = 0; i < TELEPORT_NUMBER_OF_POSITIONS; i++ ) {
			// Test this position

			if ( TestPosition( self, current_position, new_position, qfalse ) ) {
				teleport_position = new_position;
				teleport_position_found = qtrue;
				break;
			}

			// Try the next position

			current_position++;

			if ( current_position >= TELEPORT_NUMBER_OF_POSITIONS )
				current_position = 0;
		}
	}

	// Do teleport stuff

	if ( teleport_position_found ) {
		self.setOrigin( teleport_position );
		self.NoLerpThisFrame();

		dir = self.currentEnemy->origin - teleport_position;
		angles = dir.toAngles();

		angles[ROLL] = 0;
		angles[PITCH] = 0;

		self.setAngles( angles );

		if ( self.currentEnemy->isSubclassOf( Player ) ) {
			Player *player = (Player *)(Entity *)self.currentEnemy;

			player->RemoveTarget( &self );
		}
	}

	return qfalse;
}

void Teleport::End( Actor &self ) {
}


/****************************************************************************

  TeleportToPosition Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, TeleportToPosition, NULL ) {
	{ &EV_Behavior_Args, &TeleportToPosition::SetArgs },
	{ NULL, NULL }
};
void TeleportToPosition::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void TeleportToPosition::SetArgs( Event *ev ) {
	teleport_position_name = ev->GetString( 1 );
	number_of_teleport_positions = ev->GetInteger( 2 );
}

void TeleportToPosition::Begin( Actor &self ) {
}

qboolean TeleportToPosition::Evaluate( Actor &self ) {
	Vector    dir;
	Vector    angles;
	trace_t   trace;
	str       pathnode_name;
	PathNode *goal;
	Vector    teleport_position;
	Vector    attack_position;
	float     half_height;
	Animate  *effect;


	// Get the pathnode name to teleport to

	pathnode_name = teleport_position_name;
	pathnode_name += (int)( G_Random( number_of_teleport_positions ) + 1 );

	// Find the path node

	goal = AI_FindNode( pathnode_name );

	if ( !goal ) {
		gi.DPrintf( "Can't find position %s\n", pathnode_name.c_str() );
		return qfalse;
	}

	// Set the teleport position

	teleport_position = goal->origin;

	// Kill anything at this position

	half_height = self.maxs.z / 2;
	attack_position = teleport_position;
	attack_position.z += half_height;

	MeleeAttack( attack_position, attack_position, 10000, &self, MOD_TELEFRAG, self.maxs.x, -half_height, half_height, 0 );

	// Test to see if we can fit at the new position

	trace = G_Trace( teleport_position + "0 0 64", self.mins, self.maxs, teleport_position - "0 0 128", &self, MASK_PATHSOLID, qfalse, "TeleportToPosition" );
	//trace = G_Trace( teleport_position, self.mins, self.maxs, teleport_position, &self, MASK_PATHSOLID, false, "TeleportToPosition" );

	if ( trace.allsolid ) {
		gi.DPrintf( "Failed to teleport to %s\n", goal->targetname.c_str() );
		return qfalse;
	}

	teleport_position = trace.endpos;

	// Do teleport stuff

	// Spawn in teleport effect at old position

	effect = new Animate;
	effect->setModel( "fx_teleport3.tik" );
	effect->setOrigin( self.origin );
	effect->setScale( 2 );
	effect->setSolidType( SOLID_NOT );
	effect->RandomAnimate( "idle", EV_Remove );
	//effect->Sound( "snd_teleport" );

	// Set new position

	self.setOrigin( teleport_position );

	// Spawn in teleport effect at new position

	effect = new Animate;
	effect->setModel( "fx_teleport3.tik" );
	effect->setOrigin( self.origin );
	effect->setScale( 2 );
	effect->setSolidType( SOLID_NOT );
	effect->RandomAnimate( "idle", EV_Remove );
	//effect->Sound( "snd_teleport" );

	self.NoLerpThisFrame();

	if ( self.currentEnemy ) {
		dir = self.currentEnemy->origin - teleport_position;
		angles = dir.toAngles();

		angles[ROLL] = 0;
		angles[PITCH] = 0;

		self.setAngles( angles );

		if ( self.currentEnemy->isSubclassOf( Player ) ) {
			Player *player = (Player *)(Entity *)self.currentEnemy;

			player->RemoveTarget( &self );
		}
	}

	return qfalse;
}

void TeleportToPosition::End( Actor &self ) {
}


/****************************************************************************

  GhostAttack Class Definition

****************************************************************************/

#define GHOST_ATTACK_START  0
#define GHOST_ATTACK_END    1

#define GHOST_ATTACK_SPEED  350

CLASS_DECLARATION( Behavior, GhostAttack, NULL ) {
	{ &EV_Behavior_Args, &GhostAttack::SetArgs },
	{ NULL, NULL }
};
void GhostAttack::SetArgs( Event *ev ) {
	real_attack = (qboolean)ev->GetBoolean( 1 );
}

void GhostAttack::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void GhostAttack::Begin( Actor &self ) {
	mode = GHOST_ATTACK_START;

	fly.Begin( self );
	fly.SetTurnSpeed( 25 );
	fly.SetRandomAllowed( qfalse );
	fly.SetSpeed( GHOST_ATTACK_SPEED );

	if ( self.currentEnemy ) {
		attack_position = self.currentEnemy->centroid;
	} else {
		attack_position = self.origin;
	}

	if ( !real_attack ) {
		attack_position.x += G_CRandom( 300 );
		attack_position.y = attack_position.y;
		attack_position.y += G_CRandom( 300 );
		attack_position.z += G_Random( 100 );
	}

	fly.SetGoalPoint( attack_position );

	attack_dir = attack_position - self.origin;
	if ( attack_dir == vec_zero ) {
		attack_dir = "1 1 0";
	}

	attack_dir.normalize();

	self.Sound( "snd_fadein", CHAN_VOICE );
}

qboolean GhostAttack::Evaluate( Actor &self ) {
	Vector   dir;
	float    dist;
	float    zdist;
	Vector   new_pos;
	float    new_alpha;
	float    light_radius;
	float    r, g, b;
	qboolean success;
	Vector   start;
	Vector   end;
	Event   *event;


	if ( !self.currentEnemy )
		return qfalse;

	if ( mode == GHOST_ATTACK_START ) {
		// Move closer to the enemy

		fly.Evaluate( self );

		// Get the new distance info

		dir = attack_position - self.origin;

		dist = dir.length();

		zdist = dir.z;

		if ( zdist < 0 )
			zdist = -zdist;

		dir.z = 0;

		// If we are close enough change to shootable_only

		if ( real_attack && dist < 200 ) {
			// Attackable now

			self.setSolidType( SOLID_BBOX );
			self.setContents( CONTENTS_SHOOTABLE_ONLY );

			event = new Event( EV_Actor_SetTargetable );
			event->AddInteger( 1 );
			self.ProcessEvent( event );
		}

		// If we are close enough damage enemy and goto end mode

		start = self.origin;
		end = self.origin + attack_dir * 1;

		if ( real_attack ) {
			success = MeleeAttack( start, end, 7.5, &self, MOD_LIFEDRAIN, 32, 0, 64, 0 );
			self.AddStateFlag( STATE_FLAG_MELEE_HIT );
		} else
			success = qfalse;

		if ( success || dist <= GHOST_ATTACK_SPEED / 40 ) {
			// Attack mode is done go to retreat mode

			if ( self.attack_blocked && self.attack_blocked_time == level.time ) {
				Vector retreat_angles;

				dir = attack_dir * -1;

				retreat_angles = dir.toAngles();
				retreat_angles[YAW] += G_CRandom( 45 );
				retreat_angles[PITCH] += G_CRandom( 30 );
				retreat_angles.AngleVectors( &dir );

				dir *= 500;

				self.setAngles( retreat_angles );
			} else {
				dir = attack_dir;

				dir.z = 0;
				dir.normalize();
				dir *= 1000;
				dir.z = 300;
			}

			retreat_position = self.origin + dir;

			fly.SetGoalPoint( retreat_position );

			mode = GHOST_ATTACK_END;
		}

		// Fade in depending on how close we are to attack position

		if ( dist > 400 )
			new_alpha = 0;
		else
			new_alpha = ( 400 - dist ) / 400;

		if ( new_alpha > 0.4 )
			new_alpha = 0.4;

		r = new_alpha / 0.4;
		g = new_alpha / 0.4;
		b = new_alpha / 0.4;

		light_radius = 0;

		G_SetConstantLight( &self.edict->s.constantLight, &r, &g, &b, &light_radius );

		self.setAlpha( new_alpha );
	} else {
		// Move away from enemy

		fly.Evaluate( self );

		// Get the new distance info

		dir = attack_position - self.origin;
		dist = dir.length();

		if ( real_attack && dist > 200 ) {
			// Not attackable again

			self.setSolidType( SOLID_NOT );
			self.setContents( 0 );

			event = new Event( EV_Actor_SetTargetable );
			event->AddInteger( 0 );
			self.ProcessEvent( event );
		}

		// Fade out depending on how far we are from the attack position

		if ( dist > 400 )
			new_alpha = 0;
		else
			new_alpha = ( 400 - dist ) / 400;

		if ( new_alpha > 0.4 )
			new_alpha = 0.4;

		r = new_alpha / 0.4;
		g = new_alpha / 0.4;
		b = new_alpha / 0.4;

		light_radius = 0;

		G_SetConstantLight( &self.edict->s.constantLight, &r, &g, &b, &light_radius );

		self.setAlpha( new_alpha );

		// See if we are far enough to be done

		if ( new_alpha == 0 )
			return qfalse;
	}
	return qtrue;
}

void FollowSpline::SetArgs( Event *ev ) {
	int         i, argnum;
	Entity     *ent;
	const char *token;
	SplinePath *path;
	qboolean    clamp;
	float       starttime;

	ent = ev->GetEntity( 1 );
	lastTime = 0;
	newTime = 0;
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
			ev->Error( "Unknown FollowSpline command %s.", token );
		}
	}

	if ( ent && ent->isSubclassOf( SplinePath ) ) {
		path = (SplinePath *)ent;
		if ( clamp ) {
			CreatePath( path, SPLINE_CLAMP );
		} else {
			CreatePath( path, SPLINE_LOOP );
		}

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
				event->AddEntity( NULL );
				ent->PostEvent( event, 0 );
				ent = G_FindTarget( ent, currentNode->triggertarget.c_str() );
			}
		}

		splineTime = starttime;
	}
}

qboolean FollowSpline::Evaluate( Actor &self ) {
	Vector pos;
	Vector orient;
	float  speed_multiplier;

	if ( !splinePath )
		return qfalse;

	if ( ( splinePath->GetType() == SPLINE_CLAMP ) && ( splineTime > ( splinePath->EndPoint() - 2 ) ) )
		return qfalse;

	if ( lastTime != newTime ) {
		if ( currentNode ) {
			if ( newTime > 1 ) {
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
						event->AddEntity( &self );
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

	lastTime = newTime;

	speed_multiplier = splinePath->Eval( splineTime, pos, orient );

	splineTime += level.frametime * speed_multiplier;

	self.velocity = ( pos - self.origin ) * ( 1 / level.frametime );

	if ( !ignoreangles ) {
		if ( splineangles ) {
			self.setAngles( orient );
		} else {
			Vector dir = pos - oldorigin;
			float  len;

			len = dir.normalize();
			if ( len > 0.05 ) {
				Vector ang;

				ang = dir.toAngles();
				ang.y = AngleMod( ang.y );
				ang.x = AngleMod( ang.x );
				ang.z = AngleMod( self.angles.z );
				self.setAngles( ang );
			}
		}
	}

	newTime = (int)( splineTime + 2 );
	if ( newTime < 0 )
		newTime = 0;

	oldorigin = pos;

	return qtrue;
}

qboolean Phase::Evaluate( Actor &self ) {
	Vector   dir;
	Animate *effect;
	Event   *ev;

	if ( ( goal == vec_zero ) || ( ( goal - self.origin ).length() < 96 ) ) {
		return qfalse;
	}

	self.angles.AngleVectors( &dir, NULL, NULL );
	seek.SetTargetPosition( goal );
	seek.SetTargetVelocity( vec_zero );
	seek.SetPosition( self.centroid );
	seek.SetDir( dir );
	seek.Evaluate( self );
	self.Accelerate( seek.steeringforce );

	if ( next_phase_time < level.time ) {
		effect = new Animate;
		effect->setOrigin( self.origin );
		effect->setModel( "fx_duchess_trail.tik" );
		effect->setAngles( self.angles );
		effect->RandomAnimate( self.AnimName(), NULL, legs );
		effect->SetFrame( self.CurrentFrame( legs ), legs, -1 );
		ev = new Event( EV_Fade );
		ev->AddFloat( phase_count * phase_delay );
		effect->ProcessEvent( ev );
		next_phase_time = phase_delay + level.time;
	}

	return qtrue;
}

qboolean PhantasmAttack::Evaluate( Actor &self ) {
	Vector   tag_pos;
	Vector   dir;
	trace_t  trace;
	Entity  *ent = NULL;
	Decal   *decal;
	Animate *ball;
	Event   *event;

	if ( !self.currentEnemy ) {
		return qfalse;
	}

	switch ( mode ) {
	case 1:
		effect_ent->setOrigin( self.currentEnemy->centroid );
		self.GetTag( "tag_head4", &tag_pos );
		dir = effect_ent->origin - tag_pos;
		effect_ent->setAngles( dir.toAngles() );

		if ( self.currentEnemy->isSubclassOf( Player ) ) {
			( (Player *)(Entity *)self.currentEnemy )->UseMana( 0.5f );
		}

		return qtrue;

	case 3:
		if ( beam1 && !beam1_hit ) {
			self.GetTag( "tag_head1", &tag_pos );
			beam1->setOrigin( tag_pos );

			dir.x = G_CRandom( 32 ) + target_pos.x;
			dir.y = target_pos.y + G_CRandom( 32 );
			dir.z = target_pos.z;
			dir = dir - tag_pos;
			dir.normalize();
			beam1_end.x += ( level.frametime * 1200 ) * dir.x;
			beam1_end.y += ( level.frametime * 1200 ) * dir.y;
			beam1_end.z += ( 1200 * level.frametime ) * dir.z;

			trace = G_Trace( tag_pos, vec_zero, vec_zero, beam1_end, &self, MASK_SHOT, qfalse, "PhantasmAttack" );

			if ( trace.entityNum == ENTITYNUM_WORLD ) {
				decal = new Decal;
				decal->setShader( "boojum_impact_decal" );
				decal->setOrigin( trace.endpos );
				decal->setDirection( trace.plane.normal );
				decal->setRadius( 24 );

				beam1_hit = qtrue;
				VectorCopy( trace.endpos, beam1->edict->s.origin2 );
			} else {
				if ( trace.entityNum != ENTITYNUM_NONE ) {
					if ( beam2_hit ) {
						beam1_hit = qtrue;
						VectorCopy( trace.endpos, beam1->edict->s.origin2 );
					}

					ent = G_GetEntity( trace.entityNum );

					if ( ent->min_health == 0 ) {
						ball = new Animate;
						ball->attach( ent->entnum, gi.Tag_NumForName( ent->edict->s.modelindex, "origin" ), qfalse, vec_zero );
						ball->setModel( "fx_iceball.tik" );
						ball->setOrigin( ent->origin );

						event = new Event( EV_Anim );
						event->AddString( "up" );
						ball->PostEvent( event, level.fixedframetime );
						event = new Event( EV_Anim );
						event->AddString( "idle" );
						ball->PostEvent( event, 1.0f );
						event = new Event( EV_Anim );
						event->AddString( "down" );
						ball->PostEvent( event, 3.0f );
						ball->PostEvent( EV_Remove, 4.0f );

						event = new Event( EV_Actor_Freeze );
						event->AddInteger( 1 );
						ent->PostEvent( event, 0.2f );
						event = new Event( EV_Actor_Freeze );
						event->AddInteger( 0 );
						ent->PostEvent( event, 3.4f );

						beam1_hit = qtrue;
						VectorCopy( trace.endpos, beam1->edict->s.origin2 );
					}

				} else {
					VectorCopy( beam1_end, beam1->edict->s.origin2 );
				}
			}
		}

		if ( beam2 && !beam2_hit ) {
			self.GetTag( "tag_head3", &tag_pos );
			beam2->setOrigin( tag_pos );

			dir.x = G_CRandom( 32 ) + target_pos.x;
			dir.y = target_pos.y + G_CRandom( 32 );
			dir.z = target_pos.z;
			dir = dir - tag_pos;
			dir.normalize();
			beam2_end.x += ( level.frametime * 1200 ) * dir.x;
			beam2_end.y += ( level.frametime * 1200 ) * dir.y;
			beam2_end.z += ( 1200 * level.frametime ) * dir.z;

			trace = G_Trace( tag_pos, vec_zero, vec_zero, beam2_end, &self, MASK_SHOT, qfalse, "PhantasmAttack" );

			if ( trace.entityNum == ENTITYNUM_WORLD ) {
				decal = new Decal;
				decal->setShader( "boojum_impact_decal" );
				decal->setOrigin( trace.endpos );
				decal->setDirection( trace.plane.normal );
				decal->setRadius( 24 );

				beam2_hit = qtrue;
				VectorCopy( trace.endpos, beam2->edict->s.origin2 );
			} else {
				if ( trace.entityNum != ENTITYNUM_NONE ) {
					if ( beam1_hit ) {
						beam2_hit = qtrue;
						VectorCopy( trace.endpos, beam2->edict->s.origin2 );
					}

					ent = G_GetEntity( trace.entityNum );

					if ( ent->min_health == 0 ) {
						ball = new Animate;
						ball->attach( ent->entnum, gi.Tag_NumForName( ent->edict->s.modelindex, "origin" ), qfalse, vec_zero );
						ball->setModel( "fx_iceball.tik" );
						ball->setOrigin( ent->origin );

						event = new Event( EV_Anim );
						event->AddString( "up" );
						ball->PostEvent( event, level.fixedframetime );
						event = new Event( EV_Anim );
						event->AddString( "idle" );
						ball->PostEvent( event, 1.0f );
						event = new Event( EV_Anim );
						event->AddString( "down" );
						ball->PostEvent( event, 3.0f );
						ball->PostEvent( EV_Remove, 4.0f );

						event = new Event( EV_Actor_Freeze );
						event->AddInteger( 1 );
						ent->PostEvent( event, 0.2f );
						event = new Event( EV_Actor_Freeze );
						event->AddInteger( 0 );
						ent->PostEvent( event, 3.4f );

						beam2_hit = qtrue;
						VectorCopy( trace.endpos, beam2->edict->s.origin2 );
					}

				} else {
					VectorCopy( beam2_end, beam2->edict->s.origin2 );
				}
			}
		}

		if ( ( beam1_hit || beam2_hit ) && ent && ent->isSubclassOf( Sentient ) ) {
			event = new Event( EV_Sentient_WeaponAnimation );
			event->AddString( "idle" );
			ent->ProcessEvent( event );
		}

		return qtrue;
	}

	return qtrue;
}

qboolean Summon::Evaluate( Actor &self ) {
	SafeSpawn spawn;
	Vector    point;
	Vector    dir;
	Entity   *ent;
	Event    *ev;

	if ( anim_done ) {
		point = FindSummonPoint( self );

		if ( point == vec_zero ) {
			return qfalse;
		}

		dir = self.currentEnemy->origin - point;
		dir.toAngles();

		spawn.ModelName( model );
		spawn.SetSpawnAngles( dir );
		spawn.SetSpawnPoint( point );

		if ( spawn.CheckSpawnPoint() ) {
			ent = spawn.ReturnSpawn( NULL );

			if ( ent && ent->isSubclassOf( Actor ) ) {
				ent->setAngles( dir );

				ev = new Event( EV_Resize );
				ev->AddFloat( 0.0f );
				ev->AddFloat( 0.5f );
				ev->AddFloat( 0.01f );
				ev->AddFloat( 1.0f );
				ev->AddInteger( 1 );
				ent->PostEvent( ev, 0.0f );
			}
		}

		return qfalse;
	}

	return qtrue;
}

qboolean Queen1Attack::Evaluate( Actor &self ) {
	Vector dir;
	Vector start;
	Vector offset;
	float  dist;
	float  speed;
	int    done = 0;
	Event *event;

	if ( !self.currentEnemy ) {
		return qfalse;
	}

	switch ( state ) {
	case 0:
		if ( state_time + attackDelay < level.time ) {
			state = 1;
			state_time = level.time;
		}

		break;

	case 1:
		sphereOrigin = self.currentEnemy->origin;
		sphereOrigin.z += 64;

		sphere = new Animate;
		sphere->setModel( "fx_queen1_sphere.tik" );
		sphere->setOrigin( sphereOrigin );
		sphere->ProcessPendingEvents();
		sphere->setContents( 0 );
		sphere->setSolidType( SOLID_NOT );

		state = 2;
		state_time = level.time;
		break;

	case 2:
		start = sphereOrigin;
		start.z -= 64;
		dir = start - self.currentEnemy->origin;
		dist = dir.normalize();

		speed = ( ( 150 - dist ) / 128.0 ) * 75;
		dir *= speed;
		self.currentEnemy->velocity += dir;

		if ( state_time + holdTime < level.time ) {
			if ( dist > 96 ) {
				state = 6;
				attackType = -1;
				animdone = qtrue;
			} else {
				state = 3;
				state_time = level.time;
			}
		}

		break;

	case 3:
		switch ( attackType ) {
		case 2:
			self.currentEnemy->gravity = 0;

			if ( sphere ) {
				sphere->RandomAnimate( "center" );
				sphere->attach( self.currentEnemy->entnum, gi.Tag_NumForName( self.currentEnemy->edict->s.modelindex, "tag_gut" ), qfalse, vec_zero );
			}

			self.GetTag( "tag_squeeze", &start );
			dir = start - self.currentEnemy->centroid;
			dist = dir.normalize();
			self.currentEnemy->velocity = dir * 300;

			if ( dist < 64 ) {
				state_time = level.time;
				state = 4;

				if ( self.stage == 2 ) {
					self.SetAnim( "attack_wounded_tel_squeeze", EV_Actor_NotifyBehavior );
				} else {
					self.SetAnim( "attack_tel_squeeze", EV_Actor_NotifyBehavior );
				}

				ExecuteThread( "GotoQueenCam", qtrue );
			}

			break;

		case 1:
			if ( self.stage == 2 ) {
				self.SetAnim( "attack_wounded_tel_slam_right", EV_Actor_NotifyBehavior );
			} else {
				self.SetAnim( "attack_tel_slam_right", EV_Actor_NotifyBehavior );
			}

			if ( state_time + 0.4 < level.time && sphere ) {
				sphere->RandomAnimate( "right" );
				sphere->attach( self.currentEnemy->entnum, gi.Tag_NumForName( self.currentEnemy->edict->s.modelindex, "origin" ), qfalse, vec_zero );
			}

			if ( state_time + 0.5 < level.time ) {
				dir = right;
				dir *= 1200;
				dir.z = 500;
				self.currentEnemy->velocity += dir;
				state = 6;
			}

			break;

		case 0:
			if ( self.stage == 2 ) {
				self.SetAnim( "attack_wounded_tel_slam_left", EV_Actor_NotifyBehavior );
			} else {
				self.SetAnim( "attack_tel_slam_left", EV_Actor_NotifyBehavior );
			}

			if ( state_time + 0.4 < level.time && sphere ) {
				sphere->RandomAnimate( "left" );
				sphere->attach( self.currentEnemy->entnum, gi.Tag_NumForName( self.currentEnemy->edict->s.modelindex, "origin" ), qfalse, vec_zero );
			}

			if ( state_time + 0.5 < level.time ) {
				dir = right;
				dir *= -1200;
				dir.z = 500;
				self.currentEnemy->velocity += dir;
				state = 6;
			}

			break;

		default:
			state = 6;
			break;
		}

		break;

	case 4:
		self.currentEnemy->gravity = 1;

		if ( self.currentEnemy->client ) {
			( (Player *)(Entity *)self.currentEnemy )->SetGrabbed( qtrue );
		}

		self.currentEnemy->GetTag( "tag_gut", &offset );
		offset -= self.currentEnemy->origin;
		offset *= -1;

		event = new Event( EV_Attach );
		event->AddEntity( &self );
		event->AddString( "tag_squeeze" );
		event->AddInteger( 0 );
		event->AddVector( offset );
		self.currentEnemy->ProcessEvent( event );

		state_time = level.time;
		state = 5;
		break;

	case 5:
		if ( level.time == (int)level.time ) {
			self.currentEnemy->Damage( &self, &self, 10, self.centroid, vec_zero, vec_zero, 0, 0, MOD_IMPALE );
		}

		if ( state_time + 3.0 < level.time ) {
			if ( self.currentEnemy->client ) {
				( (Player *)(Entity *)self.currentEnemy )->SetGrabbed( qfalse );
			}

			self.currentEnemy->ProcessEvent( EV_Detach );
			self.currentEnemy->velocity = forward * 800;
			ExecuteThread( "GotoPlayerCam", qtrue );

			if ( sphere ) {
				sphere->ProcessEvent( EV_Detach );
			}

			state = 6;
		}

		break;

	case 6:
		if ( attackType == 0 || attackType == 1 ) {
			if ( self.currentEnemy->velocity.length() < 800 ) {
				if ( sphere ) {
					sphere->ProcessEvent( EV_Detach );
				}

				event = new Event( EV_Sound );
				event->AddString( "queen_wall_smash" );
				self.currentEnemy->ProcessEvent( event );
				self.currentEnemy->Damage( &self, &self, 20, self.centroid, vec_zero, vec_zero, 0, 0, MOD_IMPALE );
				attackType = -1;

				if ( animdone ) {
					done = 1;
				}
			}
		} else {
			if ( animdone ) {
				done = 1;
			}
		}

		break;

	default:
		break;
	}

	watch.Evaluate( self );

	return (qboolean)( done == 0 );
}

void GhostAttack::End( Actor &self ) {
	// Make sure we can't be shot any more

	self.setSolidType( SOLID_NOT );
	self.setContents( 0 );

	fly.End( self );
}


/****************************************************************************

  Levitate Class Definition

****************************************************************************/

CLASS_DECLARATION( Behavior, Levitate, NULL ) {
	{ &EV_Behavior_Args, &Levitate::SetArgs },
	{ NULL, NULL }
};
void Levitate::SetArgs( Event *ev ) {
	distance = ev->GetFloat( 1 );
	speed = ev->GetFloat( 2 );
}

void Levitate::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

FollowSpline::FollowSpline() {
	splineTime = 0;
	splinePath = NULL;
	currentNode = NULL;
	loopNode = NULL;
	splineangles = qfalse;
	ignoreangles = qfalse;
	oldorigin = vec_zero;
}

void FollowSpline::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void FollowSpline::CreatePath( SplinePath *path, splinetype_t type ) {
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

void FollowSpline::End( Actor &self ) {
	if ( splinePath )
		delete splinePath;

	splinePath = NULL;
	currentNode = NULL;
	loopNode = NULL;
	self.velocity = vec_zero;
}

TongueGrab::TongueGrab() {
	state = 0;
	extend_time = 0;
	start_time = 0;
	tongue_end = vec_zero;
	tongue = NULL;
	spit = qfalse;
}

void TongueGrab::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void TongueGrab::SetArgs( Event *ev ) {
	if ( ev->NumArgs() > 0 )
		spit = qtrue;
}

void TongueGrab::Begin( Actor &self ) {
	self.velocity = vec_zero;
	self.velocity.z = 380;

	self.SetAnim( "jump_up" );
	self.setAngles( ( self.currentEnemy->centroid - self.centroid ).toAngles() );

	start_time = level.time;
	state = 1;
}

qboolean TongueGrab::Evaluate( Actor &self ) {
	Vector dir;
	float  len;
	float  scale;
	Vector delta;

	if ( self.health <= 0 ) {
		self.gravity = 1.0f;
		return qfalse;
	}

	switch ( state ) {
	case 1:
		if ( start_time + 0.45 < level.time ) {
			state = 2;
			extend_time = level.time;
			self.gravity = 0;
			self.setOrigin( self.origin );
			self.velocity = vec_zero;
			start_time = 9999999.0f;
			if ( spit ) {
				self.SetAnim( "spit" );
			} else {
				self.SetAnim( "tongue" );
				self.GetTag( "tag_mouth", &tongue_end, NULL, NULL, NULL );
				tongue = CreateBeam( NULL, "textures/skin/snarktongue", tongue_end, tongue_end, 16, 1.5f, 1.0f, 0.0f, NULL );
				BEAM_PARM_TO_PKT( 0.25f, tongue->edict->s.surfaces[5] );
				tongue->edict->s.skinNum |= BEAM_WAVE_EFFECT;
			}
		}
		break;

	case 2:
		if ( !spit ) {
			self.GetTag( "tag_mouth", &tongue_end, NULL, NULL, NULL );
			tongue->edict->s.origin[0] = tongue_end.x;
			tongue->edict->s.origin[1] = tongue_end.y;
			tongue->edict->s.origin[2] = tongue_end.z;
			dir = self.currentEnemy->centroid - tongue_end;
			tongue_end = tongue_end + dir * ( ( level.time - extend_time ) * 2 );
			tongue->edict->s.origin2[0] = tongue_end.x;
			tongue->edict->s.origin2[1] = tongue_end.y;
			tongue->edict->s.origin2[2] = tongue_end.z;
		}

		if ( extend_time + 0.5 < level.time ) {
			state = 3;
			self.velocity.x = self.velocity.y = 0;
			return qtrue;
		}
		break;

	case 3:
		if ( spit ) {
			self.SetAnim( "jump_down" );
			self.gravity = 1.0f;
			extend_time = level.time;
			state = 5;
		} else {
			dir = self.centroid - self.currentEnemy->centroid;
			len = dir.normalize();
			self.currentEnemy->velocity = dir * len;
			self.currentEnemy->velocity.z = 250;
			start_time = level.time;
			state = 4;
		}
		break;

	case 4:
		self.GetTag( "tag_mouth", &tongue_end, NULL, NULL, NULL );
		tongue->edict->s.origin[0] = tongue_end.x;
		tongue->edict->s.origin[1] = tongue_end.y;
		tongue->edict->s.origin[2] = tongue_end.z;
		delta = self.currentEnemy->centroid - tongue_end;
		scale = 1.0 - ( level.time - start_time ) * 4.0;
		if ( scale < 0 ) {
			scale = 0;
		}
		tongue_end = tongue_end + delta * scale;
		tongue->edict->s.origin2[0] = tongue_end.x;
		tongue->edict->s.origin2[1] = tongue_end.y;
		tongue->edict->s.origin2[2] = tongue_end.z;
		if ( start_time + 0.32 < level.time ) {
			self.SetAnim( "jump_down" );
			self.gravity = 1.0f;
			extend_time = level.time;
			state = 5;
			tongue->edict->s.surfaces[0] = 0;
		}
		break;

	case 5:
		if ( extend_time + 0.5 < level.time ) {
			return qfalse;
		}
		break;
	}

	self.velocity.x = self.velocity.y = 0;
	return qtrue;
}

void TongueGrab::End( Actor &self ) {
	self.gravity = 1;
	if ( tongue ) {
		delete tongue;
	}
}

void FollowLeader::SetArgs( Event *ev ) {
	min_dist = ev->GetFloat( 1 );
	max_dist = ev->GetFloat( 2 );
	anim = ev->GetString( 3 );

	if ( ev->NumArgs() > 3 )
		ignoreChaseFailure = (qboolean)ev->GetBoolean( 4 );
	else
		ignoreChaseFailure = qtrue;
}

void FollowLeader::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );

	gi.Printf( "\nchase:\n" );
	chase.ShowInfo( self );
}

void FollowLeader::Begin( Actor &self ) {
	if ( !anim.length() ) {
		anim = "run";
	}

	if ( anim != self.animname || self.newanim.length() ) {
		self.SetAnim( anim );
	}

	mode = 0;
	chase.Begin( self );
}

qboolean FollowLeader::Evaluate( Actor &self ) {
	qboolean result;
	float    dist;

	if ( !self.leader )
		return qfalse;

	chase.SetTarget( self.leader );
	result = chase.Evaluate( self );

	if ( !ignoreChaseFailure && !result )
		return qfalse;

	dist = self.DistanceTo( self.leader );

	switch ( mode ) {
	case 1:
		if ( dist < max_dist )
			return qtrue;

		mode = 0;
		self.SetAnim( anim );
		return qtrue;
	case 2:
		if ( dist > max_dist )
			return qtrue;

		mode = 0;
		self.SetAnim( anim );
		return qtrue;
	case 0:
		if ( dist > max_dist + 32 ) {
			mode = 2;
			self.SetAnim( "run" );
			return qtrue;
		}

		if ( dist > min_dist )
			break;

		mode = 1;
		self.SetAnim( "idle" );
		return qtrue;
	}

	return qtrue;
}

Phase::Phase() {
	phase_count = 5;
	anim = "run";
	phase_anim = "";
	next_phase_time = 0;
	phase_delay = 0.2f;
	goal = vec_zero;
}

Phase::~Phase() {
}

void Phase::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void Phase::SetArgs( Event *ev ) {
	if ( ev->NumArgs() > 0 )
		anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		phase_anim = ev->GetString( 2 );

	if ( ev->NumArgs() > 2 )
		phase_delay = ev->GetFloat( 3 );

	if ( ev->NumArgs() > 3 )
		phase_count = ev->GetInteger( 4 );
}

void Phase::Begin( Actor &self ) {
	PathNode *node;
	Vector    dir( 0, 0, 0 );

	node = FindPhaseNode( self );
	if ( node ) {
		goal = node->origin;
		self.angles.AngleVectors( &dir, NULL, NULL );
		seek.SetTargetPosition( goal );
		seek.SetTargetVelocity( vec_zero );
		seek.SetPosition( self.centroid );
		seek.SetDir( dir );
	}

	self.SetAnim( anim );
	self.flags |= FL_FLY;
	self.NoMask( NULL );
}

PhantasmAttack::PhantasmAttack() {
	mode = 0;
	effect_model = "fx_metagas.tik";
	effect_ent = NULL;
	target_pos = vec_zero;
	beam1_end = vec_zero;
	beam2_end = vec_zero;
	beam1_hit = qfalse;
	beam2_hit = qfalse;
	beam1 = NULL;
	beam2 = NULL;
}

PhantasmAttack::~PhantasmAttack() {
}

void PhantasmAttack::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void PhantasmAttack::SetArgs( Event *ev ) {
	if ( ev->NumArgs() > 0 )
		mode = ev->GetInteger( 1 );

	if ( ev->NumArgs() > 1 )
		effect_model = ev->GetString( 2 );
}

void PhantasmAttack::Begin( Actor &self ) {
	Vector   tag;
	Vector   dir;

	if ( !self.currentEnemy ) {
		mode = -1;
		return;
	}

	switch ( mode ) {
	case 1:
		effect_ent = new Animate;
		effect_ent->setModel( effect_model.c_str() );
		effect_ent->Ghost( NULL );
		effect_ent->movetype = MOVETYPE_NONE;
		effect_ent->RandomAnimate( "idle", NULL, legs );
		effect_ent->setOrigin( self.currentEnemy->centroid );
		self.GetTag( "tag_head4", &tag, NULL, NULL, NULL );
		dir = effect_ent->origin - tag;
		effect_ent->setAngles( dir.toAngles() );
		break;

	case 3:
		target_pos = self.currentEnemy->centroid;
		self.GetTag( "tag_head1", &beam1_end, NULL, NULL, NULL );
		beam1 = CreateBeam( NULL, "textures/special/icechain", beam1_end, beam1_end, 1, 1.2f, 0.8f, 0.0f, NULL );
		self.GetTag( "tag_head3", &beam2_end, NULL, NULL, NULL );
		beam2 = CreateBeam( NULL, "textures/special/icechain", beam2_end, beam2_end, 1, 1.2f, 0.8f, 0.0f, NULL );
		break;
	}
}

void PhantasmAttack::End( Actor &self ) {
	if ( mode == 3 ) {
		if ( beam1 ) {
			delete beam1;
		}
		if ( beam2 ) {
			delete beam2;
		}
	}

	if ( effect_ent ) {
		effect_ent->ProcessEvent( EV_Remove );
	}
}

SlingWeb::SlingWeb() {
	state = 0;
	animdone = qfalse;
	end_time = 0;
	web_time = 0;
	web_dir = vec_zero;
	web_end = vec_zero;
	web = NULL;
}

void SlingWeb::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

PathNode *SlingWeb::FindWebNode( Actor &self ) {
	PathNode *node;
	PathNode *bestnode;
	float     bestdist;
	float     dist;
	Vector    delta;
	Vector    pos;
	trace_t   trace;
	int       i;

	if ( !self.currentEnemy ) {
		return NULL;
	}

	pos = self.currentEnemy->origin;
	bestdist = 1048576;
	bestnode = NULL;

	for ( i = 0; i <= ai_maxnode; i++ ) {
		node = AI_GetNode( i );
		if ( node && ( node->nodeflags & AI_LADDER ) ) {
			trace = G_Trace( self.origin, self.mins, self.maxs, node->origin, &self, CONTENTS_SOLID, qfalse, "SlingWeb" );
			if ( trace.fraction >= 0.9 ) {
				delta = node->origin - pos;
				dist = delta * delta;
				if ( dist < bestdist ) {
					bestnode = node;
					bestdist = dist;
				}
			}
		}
	}

	return bestnode;
}

void SlingWeb::Begin( Actor &self ) {
	Vector    dir;
	Vector    tag;
	Vector    pos;
	PathNode *node;
	float     length;

	state = 4;
	node = FindWebNode( self );
	if ( node ) {
		if ( !self.CanSeeEnemyFrom( node->origin ) ) {
			state = 4;
		} else {
			self.SetAnim( "web_spinning_start", EV_Actor_NotifyBehavior );
			pos = node->origin;
			pos.z += 32.0;
			anchor = pos;
			dir = pos - self.origin;
			length = dir.normalize();
			web_dir = dir;
			state = 1;
			web_time = length / 1280.0;
			end_time = web_time + level.time;
			self.GetTag( "tag_mouth", &tag, NULL, NULL, NULL );
			web_end = tag;
			web = CreateBeam( NULL, "textures/special/spiderwebbeam", tag, tag, 1, 1.2f, web_time + 1.2f, 0.0f, &self );
		}
	}
}

qboolean SlingWeb::Evaluate( Actor &self ) {
	Vector tag;
	float  t;
	float  scale;
	float  dist;

	switch ( state ) {
	case 1:
		if ( end_time <= level.time ) {
			state = 2;
			return qtrue;
		}

		if ( !web ) {
			return qtrue;
		}

		if ( animdone ) {
			self.SetAnim( "web_spinning_middle", EV_Actor_NotifyBehavior );
			animdone = qfalse;
		}

		self.GetTag( "tag_mouth", &tag, NULL, NULL, NULL );
		web->setOrigin( tag );
		t = 1.0 - ( end_time - level.time ) / web_time;
		scale = web_time * 1280.0;
		dist = t * scale;
		web_end = tag + dist * web_dir;
		web->edict->s.origin2[0] = web_end.x;
		web->edict->s.origin2[1] = web_end.y;
		web->edict->s.origin2[2] = web_end.z;
		return qtrue;

	case 2:
		if ( web ) {
			end_time = level.time + 1.0;
			state = 3;
			self.gravity = 0.5f;
			self.velocity = web_dir * 512.0f;
			self.GetTag( "tag_mouth", &tag, NULL, NULL, NULL );
			web->setOrigin( tag );
			web->edict->s.origin2[0] = anchor.x;
			web->edict->s.origin2[1] = anchor.y;
			web->edict->s.origin2[2] = anchor.z;
			self.SetAnim( "web_spinning_swing_leap", EV_Actor_NotifyBehavior );
			animdone = qfalse;
		} else {
			state = 3;
		}

		return qtrue;

	case 3:
		if ( end_time <= level.time ) {
			if ( web ) {
				web->edict->s.surfaces[0] = 0;
			}

			state = 4;
			return qtrue;
		}

		if ( animdone ) {
			self.SetAnim( "web_spinning_swing_air", EV_Actor_NotifyBehavior );
			animdone = qfalse;
		}

		if ( !web ) {
			return qtrue;
		}

		self.GetTag( "tag_mouth", &tag, NULL, NULL, NULL );
		web->setOrigin( tag );
		web->edict->s.origin2[0] = anchor.x;
		web->edict->s.origin2[1] = anchor.y;
		web->edict->s.origin2[2] = anchor.z;
		return qtrue;

	case 4:
		return qfalse;

	default:
		return qtrue;
	}
}

void SlingWeb::End( Actor &self ) {
	self.gravity = 1;
	if ( web ) {
		delete web;
	}
}

Summon::Summon() {
	anim = "summon_guard";
	model = "cardguard_club.tik";
	anim_done = qfalse;
	pattern = 1;
}

Summon::~Summon() {
}

void Summon::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void Summon::SetArgs( Event *ev ) {
	if ( ev->NumArgs() > 0 )
		anim = ev->GetString( 1 );

	if ( ev->NumArgs() > 1 )
		model = ev->GetString( 2 );

	if ( ev->NumArgs() > 2 )
		pattern = ev->GetInteger( 3 );
}

void Summon::Begin( Actor &self ) {
	self.SetAnim( anim, EV_Actor_NotifyBehavior );
}

SuckEnemy::SuckEnemy() {
	strength = 1200;
}

SuckEnemy::~SuckEnemy() {
}

void SuckEnemy::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void SuckEnemy::SetArgs( Event *ev ) {
	if ( ev->NumArgs() > 0 )
		strength = ev->GetFloat( 1 );
}

qboolean SuckEnemy::Evaluate( Actor &self ) {
	Entity *enemy;
	Vector  dir;
	float   scale;

	enemy = self.currentEnemy;
	if ( !enemy ) {
		return qfalse;
	}

	dir = self.centroid - enemy->origin;
	scale = ( 448.0f - dir.normalize() ) / 384.0f * strength;
	dir *= scale * level.frametime;
	enemy->velocity.x = enemy->velocity.x;
	enemy->velocity += dir;

	watch.Evaluate( self );
	return qtrue;
}

Queen1Attack::Queen1Attack() {
	state = 0;
	state_time = 0;
	attackDelay = 1;
	holdTime = 1;
	animdone = qfalse;
}

Queen1Attack::~Queen1Attack() {
}

void Queen1Attack::ShowInfo( Actor &self ) {
	Behavior::ShowInfo( self );
}

void Queen1Attack::SetArgs( Event *ev ) {
	if ( ev->NumArgs() > 0 )
		attackType = ev->GetInteger( 1 );

	if ( ev->NumArgs() > 1 )
		attackDelay = ev->GetFloat( 2 );

	if ( ev->NumArgs() > 2 )
		holdTime = ev->GetFloat( 3 );
}

void Queen1Attack::End( Actor &self ) {
	if ( sphere ) {
		sphere->ProcessEvent( EV_Detach );
		if ( sphere ) {
			delete sphere;
		}
	}

	if ( self.currentEnemy ) {
		self.currentEnemy->gravity = 1;
	}

	if ( self.currentEnemy ) {
		if ( self.currentEnemy->edict->s.parent != ENTITYNUM_NONE ) {
			if ( self.currentEnemy->client ) {
				( (Player *)(Entity *)self.currentEnemy )->SetGrabbed( qfalse );
			}

			self.currentEnemy->ProcessEvent( EV_Detach );
			self.currentEnemy->velocity = forward * 800;
			SetCamera( NULL, 0 );
		}
	}

	watch.End( self );
}

void Levitate::Begin( Actor &self ) {
	final_z = self.origin.z + distance;
}

qboolean Levitate::Evaluate( Actor &self ) {
	trace_t trace;
	Vector  start;
	Vector  end;


	start = self.origin;
	end = self.origin;

	if ( final_z < self.origin.z ) {
		end.z -= speed;

		if ( end.z < final_z )
			end.z = final_z;
	} else {
		end.z += speed;

		if ( end.z > final_z )
			end.z = final_z;
	}

	trace = G_Trace( start, self.mins, self.maxs, end, &self, self.edict->clipmask, qfalse, "Levitate" );

	if ( trace.fraction != 1 )
		return qfalse;

	if ( end.z == final_z )
		return qfalse;

	self.setOrigin( trace.endpos );

	return qtrue;
}

void Levitate::End( Actor &self ) {
}

Vector ChooseRandomDirection( Actor &self, Vector previousdir, float *time, int disallowcontentsmask, qboolean usepitch ) {
	//static float x[ 9 ] = { 0, 22, -22, 45, -45, 0, 22, -22, 45 };
	static float x[9] = { 0, 22, -22, 0, 22 };
	Vector       dir;
	Vector       ang;
	Vector       bestdir;
	Vector       newdir;
	Vector       step;
	Vector       endpos;
	Vector       groundend;
	float        bestfraction;
	trace_t      trace;
	trace_t      groundtrace;
	int          i;
	int          k;
	int          t;
	int          u;
	int          contents;
	Vector       centroid;
	float        random_yaw;
	float        movespeed;

	if ( self.movespeed != 1 )
		movespeed = self.movespeed;
	else
		movespeed = 100;

	centroid = self.centroid - self.origin;

	step = Vector( 0, 0, STEPSIZE );
	bestfraction = -1;
	bestdir = self.origin;

	random_yaw = G_Random( 360 );

	for ( i = 0; i <= 8; i++ ) {
		t = random_yaw + i * 45;

		ang.y = self.angles.y + t;

		if ( usepitch ) {
			u = (int)G_Random( 5 );

			//for( k = 0; k < 5; k++ )
			for ( k = 0; k < 3; k++ ) {
				ang.x = x[k + u];
				ang.AngleVectors( &dir, NULL, NULL );

				dir *= movespeed * ( *time );
				dir += self.origin;
				trace = G_Trace( self.origin, self.mins, self.maxs, dir, &self, self.edict->clipmask, qfalse, "ChooseRandomDirection 1" );

				if ( !trace.startsolid && !trace.allsolid ) {
					newdir = Vector( trace.endpos );

					if ( disallowcontentsmask ) {
						contents = gi.pointcontents( ( newdir + centroid ), 0 );

						if ( contents & disallowcontentsmask )
							continue;
					}

					if (
						( trace.fraction > bestfraction ) &&
						( newdir != bestdir ) &&
						( newdir != previousdir ) ) {
						bestdir = newdir;
						bestfraction = trace.fraction;

						if ( bestfraction > .9 ) {
							*time *= bestfraction;

							return bestdir;
						}
					}
				}
			}
		} else {
			ang.x = 0;
			ang.AngleVectors( &dir, NULL, NULL );

			endpos = self.origin + dir * movespeed * ( *time ) + step;

			trace = G_Trace( self.origin + step, self.mins, self.maxs, endpos, &self, self.edict->clipmask, qfalse, "ChooseRandomDirection 2" );

			if ( !trace.startsolid && !trace.allsolid ) {
				newdir = Vector( trace.endpos );

				if ( disallowcontentsmask ) {
					contents = gi.pointcontents( ( newdir + centroid ), 0 );

					if ( contents & disallowcontentsmask )
						continue;
				}

				if (
					( trace.fraction > bestfraction ) &&
					( newdir != bestdir ) &&
					( newdir != previousdir ) ) {
					groundend = endpos - step * 2;

					groundtrace = G_Trace( endpos, self.mins, self.maxs, groundend, &self, self.edict->clipmask, qfalse, "Chase::ChooseRandomDirection 3" );

					if ( groundtrace.fraction == 1 )
						trace.fraction /= 2;

					if ( trace.fraction > bestfraction ) {
						bestdir = newdir;
						bestfraction = trace.fraction;

						if ( bestfraction > .9 ) {
							*time *= bestfraction;

							return bestdir;
						}
					}
				}
			}
		}
	}

	if ( bestfraction > 0 ) {
		*time *= bestfraction;
	} else {
		*time = 0;
	}

	return bestdir;
}

CLASS_DECLARATION( Behavior, FollowSpline, NULL ) {
	{ &EV_Behavior_Args, &FollowSpline::SetArgs },
	{ NULL, NULL }
};
FollowSpline::~FollowSpline() {
	if ( splinePath ) {
		delete splinePath;
	}
}

void FollowSpline::Begin( Actor &self ) {
	self.velocity = vec_zero;
	oldorigin = self.origin;
}


CLASS_DECLARATION( Behavior, TongueGrab, NULL ) {
	{ &EV_Behavior_Args, &TongueGrab::SetArgs },
	{ NULL, NULL }
};
TongueGrab::~TongueGrab() {
}


CLASS_DECLARATION( Behavior, FollowLeader, NULL ) {
	{ &EV_Behavior_Args, &FollowLeader::SetArgs },
	{ NULL, NULL }
};
void FollowLeader::End( Actor &self ) {
	chase.End( self );
}


CLASS_DECLARATION( Behavior, Phase, NULL ) {
	{ &EV_Behavior_Args, &Phase::SetArgs },
	{ NULL, NULL }
};
PathNode *Phase::FindPhaseNode( Actor &self ) {
	PathNode *node;
	PathNode *bestnode;
	PathNode *backup;
	float     bestdist;
	float     backdist;
	float     dist;
	Vector    org;
	Vector    delta;
	int       i;

	org = self.origin;
	bestdist = 0;
	backdist = 0;
	backup = NULL;
	bestnode = NULL;

	for ( i = 0; i <= ai_maxnode; i++ ) {
		node = AI_GetNode( i );
		if ( node && ( node->nodeflags & AI_COVER ) && ( ( node->occupiedTime <= level.time ) || ( node->entnum == self.entnum ) ) ) {
			delta = node->origin - org;
			dist = delta * delta;
			if ( dist > bestdist ) {
				bestdist = dist;
				bestnode = node;
			} else if ( dist > backdist && backdist > 4096 ) {
				backdist = dist;
				backup = node;
			}
		}
	}

	if ( !bestnode ) {
		bestnode = backup;
	}

	if ( bestnode ) {
		return bestnode;
	}

	return NULL;
}

void Phase::End( Actor &self ) {
	self.flags &= ~FL_FLY;
	self.SolidMask( NULL );
}


CLASS_DECLARATION( Behavior, PhantasmAttack, NULL ) {
	{ &EV_Behavior_Args, &PhantasmAttack::SetArgs },
	{ NULL, NULL }
};

CLASS_DECLARATION( Behavior, SlingWeb, NULL ) {
	{ &EV_Behavior_AnimDone, &SlingWeb::AnimDone },
	{ NULL, NULL }
};
SlingWeb::~SlingWeb() {
}

void SlingWeb::AnimDone( Event *ev ) {
	animdone = qtrue;
}


CLASS_DECLARATION( Behavior, Summon, NULL ) {
	{ &EV_Behavior_Args, &Summon::SetArgs },
	{ &EV_Behavior_AnimDone, &Summon::AnimDone },
	{ NULL, NULL }
};
void Summon::AnimDone( Event *ev ) {
	anim_done = qtrue;
}

Vector Summon::FindSummonPoint( Actor &self ) {
	Vector     dir;
	Vector     end;
	Vector     maxs;
	trace_t    trace;
	PathNode  *node;
	pathway_t *path;

	switch ( pattern ) {
	case 1:
		self.angles.AngleVectors( &dir, NULL, NULL );
		break;

	case 2:
		self.angles.AngleVectors( &dir, NULL, NULL );
		dir *= -1.0f;
		break;

	case 3:
		self.angles.AngleVectors( NULL, &dir, NULL );
		break;

	case 4:
		self.angles.AngleVectors( NULL, &dir, NULL );
		dir *= -1.0f;
		break;
	}

	end = self.origin + dir * 384;
	trace = G_Trace( self.origin, self.mins, self.maxs, end, &self, self.edict->clipmask, qfalse, "Summon" );
	if ( !trace.startsolid ) {
		node = PathManager.NearestNode( trace.endpos, &self );
		end[1] = -34;
		end[0] = -34;
		end[2] = 0;
		maxs[1] = 34;
		maxs[0] = 34;
		maxs[2] = 80;
		while ( node ) {
			trace = G_Trace( node->origin, end, maxs, node->origin, NULL, self.edict->clipmask, qfalse, "Summon" );
			if ( trace.fraction == 1.0 ) {
				return node->origin;
			}

			if ( node->numChildren ) {
				path = &node->Child[(int)G_Random( node->numChildren )];
				node = AI_GetNode( path->node );
			} else {
				break;
			}
		}
	}

	return vec_zero;
}

void Summon::End( Actor &self ) {
}


CLASS_DECLARATION( Behavior, SuckEnemy, NULL ) {
	{ &EV_Behavior_Args, &SuckEnemy::SetArgs },
	{ NULL, NULL }
};
void SuckEnemy::Begin( Actor &self ) {
	watch.Begin( self );
}

void SuckEnemy::End( Actor &self ) {
	watch.End( self );
}


CLASS_DECLARATION( Behavior, Queen1Attack, NULL ) {
	{ &EV_Behavior_AnimDone, &Queen1Attack::AnimDone },
	{ &EV_Behavior_Args, &Queen1Attack::SetArgs },
	{ NULL, NULL }
};
void Queen1Attack::AnimDone( Event *ev ) {
	animdone = qtrue;
}

void Queen1Attack::Begin( Actor &self ) {
	Entity *ent;

	ent = G_GetEntity( self.edict->s.parent );
	if ( ent ) {
		ent->angles.AngleVectors( &forward, &right, NULL );
	}

	watch.Begin( self );
	state_time = level.time;
}


