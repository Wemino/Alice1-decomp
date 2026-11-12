//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Standard class for creating AI behaviors
//

#ifndef __BEHAVIOR_H__
#define __BEHAVIOR_H__

#include "entity.h"
#include "sentient.h"
#include "navigate.h"
#include "steering.h"

extern Event EV_Behavior_Args;
extern Event EV_Behavior_AnimDone;

class Actor;

class Behavior : public Listener {
protected:
	PathNodePtr movegoal;

public:
	Behavior();
	CLASS_PROTOTYPE( Behavior );

	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void Behavior::Archive( Archiver &arc ) {
	Listener::Archive( arc );

	arc.ArchiveSafePointer( &movegoal );
}

class Idle : public Behavior {
protected:
	Seek      seek;
	EntityPtr current_target;

private:
	float nexttwitch;

public:
	CLASS_PROTOTYPE( Idle );

	virtual qboolean Evaluate( Actor &self );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	void             End( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void Idle::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &current_target );
	arc.ArchiveObject( &seek );
	arc.ArchiveFloat( &nexttwitch );
}

class Pain : public Behavior {
private:
	int      current_pain_type;
	int      pain_anim_number;
	qboolean anim_done;
	int      number_of_pains;
	int      max_pains;

public:
	CLASS_PROTOTYPE( Pain );

	void AnimDone( Event *ev );

	void             SetPainAnim( Actor &self, int new_pain_type, int new_anim_number );
	int              GetNumberOfPainAnims( Actor &self, int new_pain_type );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             End( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void Pain::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &current_pain_type );
	arc.ArchiveInteger( &pain_anim_number );
	arc.ArchiveBoolean( &anim_done );
	arc.ArchiveInteger( &number_of_pains );
	arc.ArchiveInteger( &max_pains );
}

class Watch : public Behavior {
private:
	EntityPtr ent_to_watch;
	Seek      seek;
	float     turn_speed;
	float     old_turn_speed;

public:
	Watch();
	CLASS_PROTOTYPE( Watch );

	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void Watch::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &ent_to_watch );
	arc.ArchiveObject( &seek );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveFloat( &old_turn_speed );
}

class Turn : public Behavior {
private:
	float turn_speed;

public:
	Turn();
	CLASS_PROTOTYPE( Turn );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	void             SetArgs( Event *ev );

	virtual void Archive( Archiver &arc );
};

inline void Turn::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveFloat( &turn_speed );
}

class CircleEnemy : public Behavior {
private:
	EntityPtr ent_to_circle;
	str       center_part_name;
	float     last_angle_change;

public:

	void SetArgs( Event *ev );

	CLASS_PROTOTYPE( CircleEnemy );

	virtual void End( Actor &self );

	float            GetAngleDiff( Actor &self, Actor *center_actor, Vector origin );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void CircleEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &ent_to_circle );
	arc.ArchiveString( &center_part_name );
	arc.ArchiveFloat( &last_angle_change );
}

class BurrowAttack : public Behavior {
private:
	Vector     goal;
	Vector     attack_origin;
	int        burrow_mode;
	AnimatePtr leg1;
	float      start_time;
	int        stage;
	int        attacks_left;
	float      burrow_speed;
	qboolean   too_close;
	qboolean   use_last_known_position;

public:
	CLASS_PROTOTYPE( BurrowAttack );

	virtual void Begin( Actor &self );
	virtual void End( Actor &self );

	void             SetArgs( Event *ev );
	void             SpawnArm( Actor &self, AnimatePtr &leg, Vector arm_origin, const char *anim_name, float angle );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void BurrowAttack::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveVector( &goal );
	arc.ArchiveVector( &attack_origin );
	arc.ArchiveInteger( &burrow_mode );
	arc.ArchiveSafePointer( &leg1 );
	arc.ArchiveFloat( &start_time );
	arc.ArchiveInteger( &stage );
	arc.ArchiveInteger( &attacks_left );
	arc.ArchiveFloat( &burrow_speed );
	arc.ArchiveBoolean( &too_close );
	arc.ArchiveBoolean( &use_last_known_position );
}

class ShockWater : public Behavior {
private:
	EntityPtr left_beam;
	EntityPtr right_beam;
	EntityPtr center_beam;
	qboolean  already_started;

public:
	ShockWater();
	CLASS_PROTOTYPE( ShockWater );

	virtual void Begin( Actor &self );
	void         End( Actor &self );

	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void ShockWater::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &left_beam );
	arc.ArchiveSafePointer( &right_beam );
	arc.ArchiveSafePointer( &center_beam );
	arc.ArchiveBoolean( &already_started );
}

class Shock : public Behavior {
private:
	EntityPtr beam;
	str       tag_name;
	float     damage;
	qboolean  already_started;
	float     random_angle;

public:
	Shock();
	CLASS_PROTOTYPE( Shock );

	virtual void Begin( Actor &self );

	void             SetArgs( Event *ev );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void Shock::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &beam );
	arc.ArchiveString( &tag_name );
	arc.ArchiveFloat( &damage );
	arc.ArchiveBoolean( &already_started );
	arc.ArchiveFloat( &random_angle );
}

class CircleAttack : public Behavior {
private:
	EntityPtr first_part;
	EntityPtr current_part;
	str       command;
	str       direction;
	float     next_time;
	int       current_direction;
	int       number_of_attacks;

public:

	void SetArgs( Event *ev );

	CLASS_PROTOTYPE( CircleAttack );

	virtual void End( Actor &self );

	CircleAttack();
	Actor           *FindClosestPart( Actor &self, float angle );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void CircleAttack::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &first_part );
	arc.ArchiveSafePointer( &current_part );
	arc.ArchiveString( &command );
	arc.ArchiveString( &direction );
	arc.ArchiveFloat( &next_time );
	arc.ArchiveInteger( &current_direction );
	arc.ArchiveInteger( &number_of_attacks );
}

class DragEnemy : public Behavior {
private:
	EntityPtr ent_to_drag;
	str       tag_name;
	str       enemy_tag_name;
	int       damage;
	float     target_yaw;
	float     last_turn_time;
	qboolean  attached;
	Vector    offset;

public:
	CLASS_PROTOTYPE( DragEnemy );

	virtual void End( Actor &self );

	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void DragEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &ent_to_drag );
	arc.ArchiveString( &tag_name );
	arc.ArchiveInteger( &damage );
	arc.ArchiveFloat( &target_yaw );
	arc.ArchiveFloat( &last_turn_time );
	arc.ArchiveBoolean( &attached );
	arc.ArchiveVector( &offset );
	arc.ArchiveString( &enemy_tag_name );
}

class Spin : public Behavior {
private:
	float speed;

public:
	Spin();
	CLASS_PROTOTYPE( Spin );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	void             SetArgs( Event *ev );

	virtual void Archive( Archiver &arc );
};

inline void Spin::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveFloat( &speed );
}

class Digest : public Behavior {
private:
	float                digest_time;
	float                spit_time;
	Container<EntityPtr> foodlist;
	qboolean             anim_done;
	qboolean             spitting;
	qboolean             spit;
	qboolean             yuck;

	void AnimDone( Event *ev );

public:

	CLASS_PROTOTYPE( Digest );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual void     End( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             Eat( Entity *food, Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void Digest::Archive( Archiver &arc ) {
	EntityPtr *temp;
	int        num;
	int        i;

	Behavior::Archive( arc );

	arc.ArchiveFloat( &digest_time );
	arc.ArchiveFloat( &spit_time );

	if ( arc.Loading() ) {
		foodlist.FreeObjectList();
	} else {
		num = foodlist.NumObjects();
	}
	arc.ArchiveInteger( &num );
	if ( arc.Loading() ) {
		foodlist.Resize( num );
	}
	for ( i = 1; i <= num; i++ ) {
		temp = foodlist.AddressOfObjectAt( i );
		arc.ArchiveSafePointer( temp );
	}

	arc.ArchiveBoolean( &anim_done );
	arc.ArchiveBoolean( &spitting );
	arc.ArchiveBoolean( &spit );
	arc.ArchiveBoolean( &yuck );
}

class Aim : public Behavior {
private:
	Seek      seek;
	EntityPtr target;

public:
	Aim();
	CLASS_PROTOTYPE( Aim );

	void             SetTarget( Entity *ent );
	virtual void     ShowInfo( Actor &self );
	void             Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             End( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void Aim::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &seek );
	arc.ArchiveSafePointer( &target );
}

class TurnTo : public Behavior {
private:
	Seek      seek;
	EntityPtr ent;
	Vector    dir;
	float     yaw;
	int       mode;
	qboolean  anim_done;

public:
	TurnTo();
	CLASS_PROTOTYPE( TurnTo );

	void             SetDirection( float yaw );
	void             SetTarget( Entity *ent );
	void             AnimDone( Event *ev );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void TurnTo::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &seek );
	arc.ArchiveSafePointer( &ent );
	arc.ArchiveVector( &dir );
	arc.ArchiveFloat( &yaw );
	arc.ArchiveInteger( &mode );
	arc.ArchiveBoolean( &anim_done );
}

class PickupEntity : public Behavior {
private:
	str       pickup_anim_name;
	qboolean  anim_done;
	EntityPtr ent_to_pickup;

public:
	CLASS_PROTOTYPE( PickupEntity );
	void             AnimDone( Event *ev );
	virtual qboolean Evaluate( Actor &self );

	void         SetArgs( Event *ev );
	virtual void Begin( Actor &self );
	virtual void End( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void PickupEntity::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &pickup_anim_name );
	arc.ArchiveBoolean( &anim_done );
	arc.ArchiveSafePointer( &ent_to_pickup );
}

class ThrowEntity : public Behavior {
private:
	str      throw_anim_name;
	qboolean anim_done;

public:
	CLASS_PROTOTYPE( ThrowEntity );
	void             SetArgs( Event *ev );
	void             AnimDone( Event *ev );
	virtual qboolean Evaluate( Actor &self );

	virtual void Begin( Actor &self );
	virtual void End( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void ThrowEntity::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &throw_anim_name );
	arc.ArchiveBoolean( &anim_done );
}

class HeadWatch : public Behavior {
private:
	EntityPtr ent_to_watch;
	Vector    current_head_angles;
	float     max_speed;
	qboolean  forever;

public:
	HeadWatch();
	CLASS_PROTOTYPE( HeadWatch );

	void             SetArgs( Event *ev );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void HeadWatch::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveSafePointer( &ent_to_watch );
	arc.ArchiveVector( &current_head_angles );
	arc.ArchiveFloat( &max_speed );
	arc.ArchiveBoolean( &forever );
}

class TorsoTurn : public Behavior {
private:
	int   turn_towards_enemy;
	float speed;
	int   forever;
	float current_yaw;
	float current_pitch;
	str   tag_name;
	float tolerance;

public:
	TorsoTurn();
	CLASS_PROTOTYPE( TorsoTurn );

	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	virtual void     ShowInfo( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void TorsoTurn::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &turn_towards_enemy );
	arc.ArchiveFloat( &speed );
	arc.ArchiveInteger( &forever );
	arc.ArchiveFloat( &current_yaw );
	arc.ArchiveFloat( &current_pitch );
	arc.ArchiveString( &tag_name );
	arc.ArchiveFloat( &tolerance );
}

class GotoPathNode : public Behavior {
private:
	TurnTo    turnto;
	Chase     chase;
	int       state;
	qboolean  usevec;
	float     time;
	str       anim;
	EntityPtr goalent;
	Vector    goal;
	EntityPtr entity_to_watch;
	HeadWatch head_watch;

public:
	GotoPathNode();
	CLASS_PROTOTYPE( GotoPathNode );

	virtual qboolean Evaluate( Actor &self );
	virtual void     ShowInfo( Actor &self );
	void             SetArgs( Event *ev );
	void             AnimDone( Event *ev );
	virtual void     End( Actor &self );

	virtual void Begin( Actor &self );
	virtual void Archive( Archiver &arc );
	void         SetGoal( PathNode *node );
};

inline void GotoPathNode::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &turnto );
	arc.ArchiveObject( &chase );
	arc.ArchiveInteger( &state );
	arc.ArchiveBoolean( &usevec );
	arc.ArchiveFloat( &time );
	arc.ArchiveString( &anim );
	arc.ArchiveSafePointer( &goalent );
	arc.ArchiveVector( &goal );
	arc.ArchiveSafePointer( &entity_to_watch );
	arc.ArchiveObject( &head_watch );
}

class Flee : public Behavior {
private:
	Chase       chase;
	str         anim;
	PathNodePtr flee_node;

public:
	CLASS_PROTOTYPE( Flee );
	virtual qboolean Evaluate( Actor &self );
	void             FindFleeNode( Actor &self );
	virtual void     ShowInfo( Actor &self );
	void             SetArgs( Event *ev );
	void             End( Actor &self );

	virtual void Archive( Archiver &arc );
	virtual void Begin( Actor &self );
};

inline void Flee::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &chase );
	arc.ArchiveString( &anim );
	arc.ArchiveSafePointer( &flee_node );
}

class PlayAnim : public Behavior {
private:
	str anim;

public:
	CLASS_PROTOTYPE( PlayAnim );
	virtual void     Begin( Actor &self );
	virtual void     ShowInfo( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	void             SetArgs( Event *ev );

	virtual void Archive( Archiver &arc );
};

inline void PlayAnim::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
}

class Talk : public Behavior {
private:
	TurnTo      turnto;
	SentientPtr ent_listening;
	float       original_yaw;
	float       yaw;
	int         mode;
	qboolean    move_allowed;

public:
	CLASS_PROTOTYPE( Talk );

	void SetUser( Sentient *user );
	void AnimDone( Event *ev );

	virtual void     Begin( Actor &self );
	virtual void     End( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void Talk::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &turnto );
	arc.ArchiveSafePointer( &ent_listening );
	arc.ArchiveFloat( &original_yaw );
	arc.ArchiveFloat( &yaw );
	arc.ArchiveInteger( &mode );
	arc.ArchiveBoolean( &move_allowed );
}

class FindCover : public Behavior {
private:
	str   anim;
	str   crouch_anim;
	Chase chase;
	int   state;
	float nextsearch;

public:
	CLASS_PROTOTYPE( FindCover );

	virtual void Begin( Actor &self );
	virtual void ShowInfo( Actor &self );
	void         SetArgs( Event *ev );
	void         End( Actor &self );

	virtual void     Archive( Archiver &arc );
	PathNode        *FindCoverNode( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void FindCover::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveString( &crouch_anim );
	arc.ArchiveObject( &chase );
	arc.ArchiveInteger( &state );
	arc.ArchiveFloat( &nextsearch );
}

class FindFlee : public Behavior {
private:
	str   anim;
	Chase chase;
	int   state;
	float nextsearch;

public:
	CLASS_PROTOTYPE( FindFlee );
	virtual void Begin( Actor &self );
	virtual void ShowInfo( Actor &self );
	void         SetArgs( Event *ev );
	void         End( Actor &self );

	virtual void     Archive( Archiver &arc );
	PathNode        *FindFleeNode( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void FindFlee::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &chase );
	arc.ArchiveInteger( &state );
	arc.ArchiveFloat( &nextsearch );
}

class FindEnemy : public Behavior {
private:
	str         anim;
	Chase       chase;
	int         state;
	float       nextsearch;
	PathNodePtr lastSearchNode;
	Vector      lastSearchPos;

public:
	CLASS_PROTOTYPE( FindEnemy );
	PathNode    *FindClosestSightNode( Actor &self );
	virtual void Begin( Actor &self );
	virtual void ShowInfo( Actor &self );
	void         SetArgs( Event *ev );
	void         End( Actor &self );

	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void FindEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &chase );
	arc.ArchiveInteger( &state );
	arc.ArchiveFloat( &nextsearch );
	arc.ArchiveSafePointer( &lastSearchNode );
	arc.ArchiveVector( &lastSearchPos );
}

class AimAndShoot : public Behavior {
private:
	Aim      aim;
	int      mode;
	int      maxshots;
	int      numshots;
	qboolean animdone;
	float    enemy_health;
	float    aim_time;
	str      animprefix;
	str      aimanim;
	str      fireanim;

public:
	AimAndShoot();
	CLASS_PROTOTYPE( AimAndShoot );

	virtual qboolean Evaluate( Actor &self );
	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual void     ShowInfo( Actor &self );
	void             AnimDone( Event *ev );
	void             End( Actor &self );

	void         SetMaxShots( int num );
	virtual void Archive( Archiver &arc );
};

inline void AimAndShoot::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &aim );
	arc.ArchiveInteger( &mode );
	arc.ArchiveInteger( &maxshots );
	arc.ArchiveInteger( &numshots );
	arc.ArchiveBoolean( &animdone );
	arc.ArchiveFloat( &enemy_health );
	arc.ArchiveFloat( &aim_time );
	arc.ArchiveString( &animprefix );
	arc.ArchiveString( &aimanim );
	arc.ArchiveString( &fireanim );
}

class AimAndMelee : public Behavior {
private:
	Aim      aim;
	int      mode;
	int      maxshots;
	int      numshots;
	qboolean animdone;
	str      anim_name;

public:
	AimAndMelee();
	CLASS_PROTOTYPE( AimAndMelee );
	virtual void Begin( Actor &self );
	virtual void ShowInfo( Actor &self );
	void         AnimDone( Event *ev );
	void         SetArgs( Event *ev );
	void         End( Actor &self );

	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void AimAndMelee::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &aim );
	arc.ArchiveInteger( &mode );
	arc.ArchiveInteger( &maxshots );
	arc.ArchiveInteger( &numshots );
	arc.ArchiveBoolean( &animdone );
	arc.ArchiveString( &anim_name );
}

class JumpToPathNode : public Behavior {
private:
	Jump jump;

public:
	CLASS_PROTOTYPE( JumpToPathNode );

	void         Begin( Actor &self );
	qboolean     Evaluate( Actor &self );
	void         End( Actor &self );
	void         SetArgs( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void JumpToPathNode::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &jump );
}

class JumpAttack : public Behavior {
private:
	Jump      jump;
	float     speed;
	float     delay;
	qboolean  use_headwatch;
	HeadWatch headwatch;

public:
	JumpAttack();
	CLASS_PROTOTYPE( JumpAttack );

	virtual qboolean Evaluate( Actor &self );
	void             SetArgs( Event *ev );

	virtual void Archive( Archiver &arc );
	virtual void Begin( Actor &self );
	virtual void End( Actor &self );
};

inline void JumpAttack::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &jump );
	arc.ArchiveFloat( &speed );
	arc.ArchiveFloat( &delay );
	arc.ArchiveBoolean( &use_headwatch );
	arc.ArchiveObject( &headwatch );
}

class FlyToPoint : public Behavior {
private:
	float    avoidtime;
	Vector   target_angle;
	float    turn_speed;
	float    speed;
	float    old_forward_speed;
	Vector   goal;
	qboolean random_allowed;
	qboolean force_goal;
	int      stuck;
	Vector   temp_goal;
	qboolean use_temp_goal;

public:
	FlyToPoint();
	CLASS_PROTOTYPE( FlyToPoint );

	void             SetTurnSpeed( float new_turn_speed );
	void             End( Actor &self );
	float            LerpAngle( float old_angle, float new_angle, float lerp_amount );
	void             ForceGoal( void );
	void             SetGoalPoint( Vector goal_point );
	void             SetRandomAllowed( qboolean allowed );
	void             SetSpeed( float speed_value );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void FlyToPoint::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveFloat( &avoidtime );
	arc.ArchiveVector( &target_angle );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveFloat( &speed );
	arc.ArchiveFloat( &old_forward_speed );
	arc.ArchiveVector( &goal );
	arc.ArchiveBoolean( &random_allowed );
	arc.ArchiveBoolean( &force_goal );
	arc.ArchiveInteger( &stuck );
	arc.ArchiveVector( &temp_goal );
	arc.ArchiveBoolean( &use_temp_goal );
}

class FlyCloseToEnemy : public Behavior {
private:
	str        anim;
	float      turn_speed;
	float      speed;
	float      height_offset;
	FlyToPoint fly;
	float      next_goal_time;

public:
	FlyCloseToEnemy();
	CLASS_PROTOTYPE( FlyCloseToEnemy );

	virtual void ShowInfo( Actor &self );
	void         End( Actor &self );

	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void FlyCloseToEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveFloat( &speed );
	arc.ArchiveFloat( &height_offset );
	arc.ArchiveObject( &fly );
	arc.ArchiveFloat( &next_goal_time );
}

class FlyCloseToPlayer : public Behavior {
private:
	str        anim;
	float      turn_speed;
	float      speed;
	FlyToPoint fly;
	float      next_goal_time;

public:
	FlyCloseToPlayer();
	CLASS_PROTOTYPE( FlyCloseToPlayer );

	virtual qboolean Evaluate( Actor &self );
	void             End( Actor &self );
	virtual void     ShowInfo( Actor &self );

	void         SetArgs( Event *ev );
	virtual void Begin( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void FlyCloseToPlayer::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveFloat( &speed );
	arc.ArchiveObject( &fly );
	arc.ArchiveFloat( &next_goal_time );
}

class FlyWander : public Behavior {
private:
	str        anim;
	float      turn_speed;
	float      speed;
	FlyToPoint fly;
	float      change_course_time;
	float      next_change_course_time;
	float      original_z;
	Vector     goal;
	qboolean   try_to_go_up;

public:
	FlyWander();
	CLASS_PROTOTYPE( FlyWander );

	virtual void     ShowInfo( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             End( Actor &self );

	void         SetArgs( Event *ev );
	virtual void Begin( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void FlyWander::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveFloat( &speed );
	arc.ArchiveObject( &fly );
	arc.ArchiveFloat( &change_course_time );
	arc.ArchiveFloat( &next_change_course_time );
	arc.ArchiveFloat( &original_z );
	arc.ArchiveVector( &goal );
	arc.ArchiveBoolean( &try_to_go_up );
}

class FlyCircle : public Behavior {
private:
	str        anim;
	FlyToPoint fly;
	float      original_z;
	qboolean   fly_clockwise;

public:
	FlyCircle();
	CLASS_PROTOTYPE( FlyCircle );

	virtual void ShowInfo( Actor &self );
	void         End( Actor &self );

	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void FlyCircle::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &fly );
	arc.ArchiveFloat( &original_z );
	arc.ArchiveBoolean( &fly_clockwise );
}

class FlyDive : public Behavior {
private:
	str        anim;
	FlyToPoint fly;
	Vector     goal;
	float      speed;
	float      old_speed;
	float      damage;

public:
	FlyDive();
	CLASS_PROTOTYPE( FlyDive );

	virtual void ShowInfo( Actor &self );
	void         End( Actor &self );

	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void FlyDive::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &fly );
	arc.ArchiveVector( &goal );
	arc.ArchiveFloat( &speed );
	arc.ArchiveFloat( &old_speed );
	arc.ArchiveFloat( &damage );
}

class FlyClimb : public Behavior {
private:
	str        anim;
	FlyToPoint fly;
	Vector     goal;
	float      height;
	float      speed;
	float      next_height_check;
	float      last_check_height;

public:
	FlyClimb();
	CLASS_PROTOTYPE( FlyClimb );

	virtual void     ShowInfo( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             End( Actor &self );

	void         SetArgs( Event *ev );
	virtual void Begin( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void FlyClimb::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &fly );
	arc.ArchiveVector( &goal );
	arc.ArchiveFloat( &height );
	arc.ArchiveFloat( &speed );
	arc.ArchiveFloat( &next_height_check );
	arc.ArchiveFloat( &last_check_height );
}

class FlyToSplinePath : public Behavior {
private:
	str        anim;
	float      turn_speed;
	float      speed;
	FlyToPoint fly;
	EntityPtr  path_ent;

public:
	FlyToSplinePath();
	CLASS_PROTOTYPE( FlyToSplinePath );

	virtual void ShowInfo( Actor &self );

	void             SetArgs( Event *ev );
	Entity          *FindSplineEntity( Actor &self );
	virtual void     Begin( Actor &self );
	virtual void     End( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void FlyToSplinePath::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveFloat( &speed );
	arc.ArchiveObject( &fly );
	arc.ArchiveSafePointer( &path_ent );
}

class Land : public Behavior {
private:
	str anim;

public:
	void SetArgs( Event *ev );

	Land();
	CLASS_PROTOTYPE( Land );

	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	virtual void     ShowInfo( Actor &self );

	virtual void Begin( Actor &self );
	virtual void Archive( Archiver &arc );
};

inline void Land::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
}

class Wander : public Behavior {
private:
	Seek   seek;
	str    anim;
	float  avoidtime;
	Vector avoidvec;

public:
	CLASS_PROTOTYPE( Wander );

	void End( Actor &self );
	void SetArgs( Event *ev );

	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void Wander::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &seek );
	//arc.ArchiveObject( &avoid );
	arc.ArchiveString( &anim );
	arc.ArchiveFloat( &avoidtime );
	arc.ArchiveVector( &avoidvec );
}

class GetCloseToEnemy : public Behavior {
private:
	str      anim;
	Chase    chase;
	Wander   wander;
	qboolean forever;
	float    next_think_time;

public:
	GetCloseToEnemy();
	CLASS_PROTOTYPE( GetCloseToEnemy );

	virtual void End( Actor &self );

	virtual void     Archive( Archiver &arc );
	void             SetArgs( Event *ev );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void GetCloseToEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &chase );
	arc.ArchiveObject( &wander );
	arc.ArchiveBoolean( &forever );
	arc.ArchiveFloat( &next_think_time );
}

class GotoDeadEnemy : public Behavior {
private:
	str   anim;
	Chase chase;

public:
	CLASS_PROTOTYPE( GotoDeadEnemy );
	void End( Actor &self );
	void SetArgs( Event *ev );

	virtual void     Archive( Archiver &arc );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void GotoDeadEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &chase );
}

class Investigate : public Behavior {
private:
	Chase    chase;
	str      anim;
	Vector   goal;
	Vector   real_goal_position;
	float    curioustime;
	TurnTo   turnto;
	float    investigate_time;
	int      mode;
	Vector   start_pos;
	float    start_yaw;
	qboolean return_to_original_location;

public:
	Investigate();
	CLASS_PROTOTYPE( Investigate );

	virtual void End( Actor &self );

	virtual void     Archive( Archiver &arc );
	void             SetArgs( Event *ev );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void Investigate::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &chase );
	arc.ArchiveString( &anim );
	arc.ArchiveVector( &goal );
	arc.ArchiveVector( &real_goal_position );
	arc.ArchiveFloat( &curioustime );
	arc.ArchiveObject( &turnto );
	arc.ArchiveFloat( &investigate_time );
	arc.ArchiveInteger( &mode );
	arc.ArchiveVector( &start_pos );
	arc.ArchiveFloat( &start_yaw );
	arc.ArchiveBoolean( &return_to_original_location );
}

class TurnInvestigate : public Behavior {
private:
	Seek   seek;
	str    left_anim;
	str    right_anim;
	float  turn_speed;
	Vector goal;

public:
	CLASS_PROTOTYPE( TurnInvestigate );

	virtual void End( Actor &self );

	virtual void     Archive( Archiver &arc );
	void             SetArgs( Event *ev );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void TurnInvestigate::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &seek );
	arc.ArchiveString( &left_anim );
	arc.ArchiveString( &right_anim );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveVector( &goal );
}

class TurnToEnemy : public Behavior {
private:
	Seek     seek;
	str      left_anim;
	str      right_anim;
	float    turn_speed;
	qboolean forever;
	qboolean anim_done;
	qboolean use_last_known_position;

public:

	CLASS_PROTOTYPE( TurnToEnemy );
	void         End( Actor &self );
	virtual void ShowInfo( Actor &self );
	void         AnimDone( Event *ev );

	virtual void     Archive( Archiver &arc );
	void             SetArgs( Event *ev );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void TurnToEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveObject( &seek );
	arc.ArchiveString( &left_anim );
	arc.ArchiveString( &right_anim );
	arc.ArchiveFloat( &turn_speed );
	arc.ArchiveBoolean( &forever );
	arc.ArchiveBoolean( &anim_done );
	arc.ArchiveBoolean( &use_last_known_position );
}

class Teleport : public Behavior {
public:
	CLASS_PROTOTYPE( Teleport );

	virtual void     Begin( Actor &self );
	qboolean         TestPosition( Actor &self, int test_pos, Vector &good_position, qboolean use_enemy_dir );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	virtual void     ShowInfo( Actor &self );
};

class TeleportToPosition : public Behavior {
private:
	str teleport_position_name;
	int number_of_teleport_positions;

public:
	CLASS_PROTOTYPE( TeleportToPosition );

	virtual void Begin( Actor &self );
	virtual void End( Actor &self );
	virtual void ShowInfo( Actor &self );

	void             SetArgs( Event *ev );
	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void TeleportToPosition::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &teleport_position_name );
	arc.ArchiveInteger( &number_of_teleport_positions );
}

class GhostAttack : public Behavior {
private:
	int        mode;
	Vector     attack_dir;
	Vector     attack_position;
	Vector     retreat_position;
	FlyToPoint fly;
	qboolean   real_attack;

public:
	CLASS_PROTOTYPE( GhostAttack );

	virtual void ShowInfo( Actor &self );
	virtual void Begin( Actor &self );
	virtual void End( Actor &self );

	void             SetArgs( Event *ev );
	virtual void     Archive( Archiver &arc );
	virtual qboolean Evaluate( Actor &self );
};

inline void GhostAttack::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &mode );
	arc.ArchiveVector( &attack_dir );
	arc.ArchiveVector( &attack_position );
	arc.ArchiveVector( &retreat_position );
	arc.ArchiveObject( &fly );
	arc.ArchiveBoolean( &real_attack );
}

class Levitate : public Behavior {
private:
	float distance;
	float speed;
	float final_z;

public:
	CLASS_PROTOTYPE( Levitate );

	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	virtual void     ShowInfo( Actor &self );

	void         SetArgs( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void Levitate::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveFloat( &distance );
	arc.ArchiveFloat( &speed );
	arc.ArchiveFloat( &final_z );
}

class FollowSpline : public Behavior {
protected:
	float         splineTime;
	BSpline      *splinePath;
	Vector        oldorigin;
	qboolean      splineangles;
	qboolean      ignoreangles;
	SplinePathPtr currentNode;
	SplinePathPtr loopNode;
	int           lastTime;
	int           newTime;

public:
	FollowSpline();
	~FollowSpline();
	CLASS_PROTOTYPE( FollowSpline );

	virtual void ShowInfo( Actor &self );
	void         Begin( Actor &self );
	void         SetArgs( Event *ev );
	void         CreatePath( SplinePath *path, splinetype_t type );

	virtual void     Archive( Archiver &arc );
	virtual void     End( Actor &self );
	virtual qboolean Evaluate( Actor &self );
};

inline void FollowSpline::Archive( Archiver &arc ) {
	int havespline = 0;

	Behavior::Archive( arc );

	arc.ArchiveFloat( &splineTime );
	arc.ArchiveBoolean( &splineangles );
	arc.ArchiveBoolean( &ignoreangles );
	arc.ArchiveVector( &oldorigin );
	arc.ArchiveSafePointer( &currentNode );
	arc.ArchiveSafePointer( &loopNode );
	arc.ArchiveInteger( &lastTime );
	arc.ArchiveInteger( &newTime );
	if ( arc.Saving() ) {
		havespline = ( splinePath != NULL );
	}
	arc.ArchiveInteger( &havespline );
	if ( havespline ) {
		if ( arc.Loading() ) {
			if ( !splinePath ) {
				splinePath = new BSpline;
			} else {
				splinePath->Clear();
			}
		}
		arc.ArchiveObject( splinePath );
	}
}

class TongueGrab : public Behavior {
protected:
	int       state;
	float     start_time;
	float     extend_time;
	Vector    tongue_end;
	EntityPtr tongue;
	qboolean  spit;

public:
	TongueGrab();
	~TongueGrab();
	CLASS_PROTOTYPE( TongueGrab );

	virtual void     ShowInfo( Actor &self );
	virtual void     End( Actor &self );
	virtual qboolean Evaluate( Actor &self );

	virtual void Archive( Archiver &arc );
	void         SetArgs( Event *ev );
	virtual void Begin( Actor &self );
};

inline void TongueGrab::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &state );
	arc.ArchiveFloat( &start_time );
	arc.ArchiveFloat( &extend_time );
	arc.ArchiveVector( &tongue_end );
	arc.ArchiveSafePointer( &tongue );
	arc.ArchiveBoolean( &spit );
}

class FollowLeader : public Behavior {
protected:
	str      anim;
	Chase    chase;
	qboolean ignoreChaseFailure;
	int      mode;
	float    min_dist;
	float    max_dist;

public:
	CLASS_PROTOTYPE( FollowLeader );

	virtual void End( Actor &self );

	void             SetArgs( Event *ev );
	virtual void     ShowInfo( Actor &self );
	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void FollowLeader::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveObject( &chase );
	arc.ArchiveInteger( &mode );
	arc.ArchiveFloat( &min_dist );
	arc.ArchiveFloat( &max_dist );
	arc.ArchiveBoolean( &ignoreChaseFailure );
}

class Phase : public Behavior {
private:
	int    phase_count;
	str    anim;
	str    phase_anim;
	float  next_phase_time;
	float  phase_delay;
	Vector goal;
	Seek   seek;

public:
	Phase();
	CLASS_PROTOTYPE( Phase );

	virtual void     Begin( Actor &self );
	virtual void     ShowInfo( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             End( Actor &self );
	PathNode        *FindPhaseNode( Actor &self );

	~Phase();
	void         SetArgs( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void Phase::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &phase_count );
	arc.ArchiveString( &anim );
	arc.ArchiveString( &phase_anim );
	arc.ArchiveFloat( &next_phase_time );
	arc.ArchiveFloat( &phase_delay );
	arc.ArchiveVector( &goal );
	arc.ArchiveObject( &seek );
}

class PhantasmAttack : public Behavior {
private:
	int              mode;
	str              effect_model;
	SafePtr<Animate> effect_ent;
	Vector           target_pos;
	Vector           beam1_end;
	Vector           beam2_end;
	qboolean         beam1_hit;
	qboolean         beam2_hit;
	EntityPtr        beam1;
	EntityPtr        beam2;

public:
	PhantasmAttack();
	CLASS_PROTOTYPE( PhantasmAttack );

	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     ShowInfo( Actor &self );
	virtual void     End( Actor &self );

	~PhantasmAttack();
	void         SetArgs( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void PhantasmAttack::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &mode );
	arc.ArchiveString( &effect_model );
	arc.ArchiveSafePointer( &effect_ent );
	arc.ArchiveVector( &target_pos );
	arc.ArchiveVector( &beam1_end );
	arc.ArchiveVector( &beam2_end );
	arc.ArchiveBoolean( &beam1_hit );
	arc.ArchiveBoolean( &beam2_hit );
	arc.ArchiveSafePointer( &beam1 );
	arc.ArchiveSafePointer( &beam2 );
}

class SlingWeb : public Behavior {
private:
	int       state;
	qboolean  animdone;
	float     end_time;
	float     web_time;
	Vector    web_dir;
	Vector    web_end;
	EntityPtr web;
	Vector    anchor;

public:
	SlingWeb();
	~SlingWeb();
	CLASS_PROTOTYPE( SlingWeb );

	virtual void     Begin( Actor &self );
	virtual void     ShowInfo( Actor &self );
	virtual void     End( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             AnimDone( Event *ev );
	PathNode        *FindWebNode( Actor &self );

	virtual void Archive( Archiver &arc );
};

inline void SlingWeb::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &state );
	arc.ArchiveBoolean( &animdone );
	arc.ArchiveFloat( &end_time );
	arc.ArchiveFloat( &web_time );
	arc.ArchiveVector( &web_dir );
	arc.ArchiveVector( &web_end );
	arc.ArchiveSafePointer( &web );
	arc.ArchiveVector( &anchor );
}

class Summon : public Behavior {
private:
	str      anim;
	str      model;
	int      pattern;
	qboolean anim_done;

public:
	Summon();
	CLASS_PROTOTYPE( Summon );

	virtual void ShowInfo( Actor &self );
	virtual void End( Actor &self );
	void         AnimDone( Event *ev );

	~Summon();
	void             SetArgs( Event *ev );
	Vector           FindSummonPoint( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     Begin( Actor &self );
	virtual void     Archive( Archiver &arc );
};

inline void Summon::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveString( &anim );
	arc.ArchiveString( &model );
	arc.ArchiveInteger( &pattern );
	arc.ArchiveBoolean( &anim_done );
}

class SuckEnemy : public Behavior {
protected:
	float strength;
	Watch watch;

public:
	SuckEnemy();
	~SuckEnemy();
	CLASS_PROTOTYPE( SuckEnemy );

	virtual void     ShowInfo( Actor &self );
	void             Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	void             End( Actor &self );

	void         SetArgs( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void SuckEnemy::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveFloat( &strength );
	arc.ArchiveObject( &watch );
}

class Queen1Attack : public Behavior {
private:
	int              state;
	float            state_time;
	int              attackType;
	float            attackDelay;
	float            holdTime;
	SafePtr<Animate> sphere;
	Vector           sphereOrigin;
	Vector           forward;
	Vector           right;
	qboolean         animdone;
	Watch            watch;

public:
	Queen1Attack();
	~Queen1Attack();
	CLASS_PROTOTYPE( Queen1Attack );

	virtual void     Begin( Actor &self );
	virtual qboolean Evaluate( Actor &self );
	virtual void     End( Actor &self );
	virtual void     ShowInfo( Actor &self );
	void             AnimDone( Event *ev );
	void             SetArgs( Event *ev );

	virtual void Archive( Archiver &arc );
};

inline void Queen1Attack::Archive( Archiver &arc ) {
	Behavior::Archive( arc );

	arc.ArchiveInteger( &state );
	arc.ArchiveFloat( &state_time );
	arc.ArchiveInteger( &attackType );
	arc.ArchiveFloat( &attackDelay );
	arc.ArchiveFloat( &holdTime );
	arc.ArchiveSafePointer( &sphere );
	arc.ArchiveVector( &sphereOrigin );
	arc.ArchiveVector( &forward );
	arc.ArchiveVector( &right );
	arc.ArchiveBoolean( &animdone );
	arc.ArchiveObject( &watch );
}

#endif /* behavior.h */
