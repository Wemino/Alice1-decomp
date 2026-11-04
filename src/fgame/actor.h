//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Base class for character AI.
//

#ifndef __ACTOR_H__
#define __ACTOR_H__

#include "entity.h"
#include "weapon.h"
#include "g_phys.h"
#include "navigate.h"
#include "container.h"
#include "sentient.h"

extern Event EV_Actor_FinishedBehavior;
extern Event EV_Actor_NotifyBehavior;
extern Event EV_Actor_AttackPlayer;
extern Event EV_Actor_AIOff;
extern Event EV_ActorIncomingProjectile;
extern Event EV_Anim_Done;
extern Event EV_ActorOnlyShootable;
extern Event EV_Actor_BounceOff;
extern Event EV_Actor_Push;
extern Event EV_Actor_SetTargetable;
extern Event EV_Actor_EyebeamUpdate;
extern Event EV_Actor_Wakeup;
extern Event EV_Actor_Friend;
extern Event EV_Actor_Enemy;
extern Event EV_Actor_Idle;
extern Event EV_Actor_HeadWatch;
extern Event EV_Actor_FollowSpline;
extern Event EV_ActorRegisterParts;
extern Event EV_Actor_DialogDone;
extern Event EV_Actor_PlayDialog;
extern Event EV_Actor_Suicide;
extern Event EV_Actor_Freeze;
extern Event EV_Actor_HeadTwitch;
extern Event EV_Actor_HeadTwitchEveryFrame;

#define ACTOR_HEAD_TAG							0
#define ACTOR_TORSO_TAG							1
#define ACTOR_LEFT_ARM_TAG						2
#define ACTOR_RIGHT_ARM_TAG						3
#define ACTOR_MOUTH_TAG							4

// Dialog stuff

#define LIP_SYNC_HZ  20.0

#define MAX_ALIAS_NAME_LENGTH 32

#define MAX_DIALOG_PARAMETERS_LENGTH  100

#define MAX_DIALOG_PARM_LENGTH  64
#define MAX_DIALOG_PARMS  10

#define DIALOG_PARM_TYPE_NONE          0
#define DIALOG_PARM_TYPE_PLAYERHAS     1
#define DIALOG_PARM_TYPE_PLAYERHASNOT  2
#define DIALOG_PARM_TYPE_HAS           3
#define DIALOG_PARM_TYPE_HASNOT        4
#define DIALOG_PARM_TYPE_DEPENDS       5
#define DIALOG_PARM_TYPE_DEPENDSNOT    6

typedef struct
{
	byte type;
	char parm[MAX_DIALOG_PARM_LENGTH];
} DialogParm_t;

typedef struct DialogNode_s {
	char                 alias_name[MAX_ALIAS_NAME_LENGTH];
	int                  random_flag;
	int                  number_of_parms;
	float                random_percent;
	DialogParm_t         parms[MAX_DIALOG_PARMS];
	struct DialogNode_s *next;
	int                  valid;
	int                  played;
} DialogNode_t;

typedef enum {
	IS_INANIMATE,
	IS_MONSTER,
	IS_ENEMY,
	IS_CIVILIAN,
	IS_FRIEND,
	IS_ANIMAL,
	NUM_ACTORTYPES
} actortype_t;

// Stimuli types

#define STIMULI_ALL    -1
#define STIMULI_NONE    0
#define STIMULI_SIGHT   (1<<0)
#define STIMULI_SOUND   (1<<1)
#define STIMULI_PAIN    (1<<2)
#define STIMULI_SCRIPT  (1<<3)

#define MAX_INACTIVE_TIME 30.0

// State flags

#define STATE_FLAG_IN_PAIN			(1<<0)
#define STATE_FLAG_MELEE_HIT		(1<<1)
#define STATE_FLAG_TOUCHED			(1<<2)
#define STATE_FLAG_ACTIVATED		(1<<3)
#define STATE_FLAG_USED				(1<<4)
#define STATE_FLAG_TWITCH			(1<<5)
#define STATE_FLAG_BLOCKED_HIT	(1<<6)
#define STATE_FLAG_SMALL_PAIN		(1<<7)
#define STATE_FLAG_OTHER_DIED		(1<<8)
#define STATE_FLAG_STUCK			(1<<9)
#define STATE_FLAG_NO_PATH			(1<<10)
#define STATE_FLAG_PLAYER_TOUCHED	(1<<11)
#define STATE_FLAG_MOVE_BLOCKED		(1<<12)
#define STATE_FLAG_MOVE_BLOCKED_FALL	(1<<13)

// Actor modes

#define ACTOR_MODE_NONE			0
#define ACTOR_MODE_IDLE			1
#define ACTOR_MODE_AI			2
#define ACTOR_MODE_SCRIPT		3
#define ACTOR_MODE_TALK			4

// Pain types

#define PAIN_SMALL 0
#define PAIN_BIG   1

typedef struct part_t {
	EntityPtr    ent;
	unsigned int state_flags;
} part_t;

// Actor flags

#define ACTOR_FLAG_NOISE_HEARD					0
#define ACTOR_FLAG_INVESTIGATING				1
#define ACTOR_FLAG_DEATHGIB						2
#define ACTOR_FLAG_DEATHFADE					3
#define ACTOR_FLAG_NOCHATTER					4
#define ACTOR_FLAG_INACTIVE						5
#define ACTOR_FLAG_ANIM_DONE					6
#define ACTOR_FLAG_STATE_DONE_TIME_VALID		7
#define ACTOR_FLAG_AI_ON						8
#define ACTOR_FLAG_LAST_CANSEEENEMY				9
#define ACTOR_FLAG_LAST_CANSEEENEMY_NOFOV		10
#define ACTOR_FLAG_DIALOG_PLAYING				11
#define ACTOR_FLAG_ALLOW_TALK					12
#define ACTOR_FLAG_DAMAGE_ONCE_ON				13
#define ACTOR_FLAG_DAMAGE_ONCE_DAMAGED			14
#define ACTOR_FLAG_BOUNCE_OFF					15
#define ACTOR_FLAG_NOTIFY_OTHERS_AT_DEATH		16
#define ACTOR_FLAG_HAS_THING1					17
#define ACTOR_FLAG_HAS_THING2					18
#define ACTOR_FLAG_HAS_THING3					19
#define ACTOR_FLAG_HAS_THING4					20
#define ACTOR_FLAG_LAST_ATTACK_HIT				21
#define ACTOR_FLAG_STARTED						22
#define ACTOR_FLAG_ALLOW_HANGBACK				23
#define ACTOR_FLAG_USE_GRAVITY					24
#define ACTOR_FLAG_SPAWN_FAILED					25
#define ACTOR_FLAG_FADING_OUT					26
#define ACTOR_FLAG_DEATHSHRINK					27
#define ACTOR_FLAG_DEATHSINK					28
#define ACTOR_FLAG_STAYSOLID					29
#define ACTOR_FLAG_STUNNED						30
#define ACTOR_FLAG_ALLOW_FALL					31
#define ACTOR_FLAG_FINISHED						32
#define ACTOR_FLAG_IN_LIMBO						33
#define ACTOR_FLAG_CAN_WALK_ON_OTHERS			34
#define ACTOR_FLAG_PUSHABLE						35
#define ACTOR_FLAG_LAST_TRY_TALK				36
#define ACTOR_FLAG_ATTACKABLE_BY_ACTORS			37
#define ACTOR_FLAG_TARGETABLE					38
#define ACTOR_FLAG_ATTACK_ACTORS				39
#define ACTOR_FLAG_IMMORTAL						40
#define ACTOR_FLAG_TURNING_HEAD					41
#define ACTOR_FLAG_DIE_COMPLETELY				42
#define ACTOR_FLAG_BLEED_AFTER_DEATH			43
#define ACTOR_FLAG_IGNORE_STUCK_WARNING			44
#define ACTOR_FLAG_IGNORE_OFF_GROUND_WARNING	45
#define ACTOR_FLAG_ALLOWED_TO_KILL				46
#define ACTOR_FLAG_TOUCH_TRIGGERS				47
#define ACTOR_FLAG_IGNORE_WATER					48
#define ACTOR_FLAG_NEVER_IGNORE_SOUNDS			49
#define ACTOR_FLAG_SIMPLE_PATHFINDING			50
#define ACTOR_FLAG_HAVE_MOVED					51
#define ACTOR_FLAG_NO_PAIN_SOUNDS				52
#define ACTOR_FLAG_UPDATE_BOSS_HEALTH			53
#define ACTOR_FLAG_IGNORE_PAIN_FROM_ACTORS		54
#define ACTOR_FLAG_DAMAGE_ALLOWED				55
#define ACTOR_FLAG_ALWAYS_GIVE_WATER			56
#define ACTOR_FLAG_WATCH_ENEMY					57

#define ACTOR_FLAG_MAX							57

#define ACTOR_START_HIDDEN			64

class BoundingBox;
class EyestaffBeam;
class Behavior;
class Conditional;
template <class Type> struct Condition;
class StateMap;
class State;

typedef SafePtr<Behavior> BehaviorPtr;
class Actor;
typedef SafePtr<Actor> ActorPtr;

class Actor : public Sentient {
public:
	BoundingBox *boundingboxes;
	str          newanim;
	Event       *newanimevent;
	int          newanimnum;

	stepmoveresult_t lastmove;
	float            forwardspeed;

	actortype_t actortype;

	//str state;
	str   animname;

	BehaviorPtr behavior;
	str         currentBehavior;

	PathPtr path;

	EntityPtr currentEnemy;

	unsigned int actor_flags1;
	unsigned int actor_flags2;

	Vector noise_position;
	float  noise_time;

	float fov;
	float fovdot;
	float vision_distance;

	Vector startpos;

	Vector move;
	Vector movedir;
	float  movespeed;
	Vector movevelocity;
	float  totallen;
	float  turnspeed;
	Vector animdir;

	float chattime;
	float nextsoundtime;

	ThreadPtr scriptthread;

	ThreadPtr       actorthread;
	//TouchFieldPtr trig;

	float pain_threshold;

	float next_drown_time;
	float air_finished;
	float deathfade_delay;

	str    kill_thread;
	Vector eyeoffset;
	float  last_jump_time;

	str       statemap_name;
	StateMap *statemap;
	State    *currentState;

	// New stuff for ai

	float state_time;
	int   times_done;
	float state_done_time;
	int   stimuli;
	int   permanent_stimuli;
	str   idle_thread;
	float last_enemy_sight_time;
	float next_enemy_try_sight_time;
	float next_try_sleep_time;
	float last_time_active;

	float max_inactive_time;

	str name;
	str part_name;

	Container<part_t> parts;

	EntityPtr trigger;
	EntityPtr leader;

	str enemytype;

	unsigned int state_flags;
	str          command;
	float        proj_accuracy;
	float        proj_leading_accuracy;

	EntityPtr incoming_proj;
	float     incoming_time;

	float     actorrange_time;
	float     last_height;
	EntityPtr last_ent;

	float canseeenemy_time;

	int stage;

	int num_of_spawns;

	ActorPtr spawnparent;

	DialogNode_t *dialog_list;
	float         dialog_done_time;
	str           dialog_state_name;
	str           dialog_old_state_name;
	float         max_mouth_angle;

	Vector watch_offset;

	int   mode;
	str   idle_state_name;
	float next_player_near;

	int         saved_mode;
	BehaviorPtr saved_behavior;
	ThreadPtr   saved_scriptthread;
	ThreadPtr   saved_actorthread;
	str         saved_anim_name;
	str         saved_state_name;
	str         saved_anim_event_name;

	str last_anim_event_name;

	EntityPtr pickup_ent;

	int    pain_type;
	Vector pain_angles;
	int    bullet_hits;
	int    gib_limit;

	float stunned_end_time;

	Container<str> spawn_items;
	float          spawn_chance;

	str bounce_off_effect;

	Vector        last_attack_pos;
	Vector        last_attack_enemy_pos;
	EntityPtr     last_attack_entity_hit;
	Vector        last_attack_entity_hit_pos;
	EyestaffBeam *eyebeam;
	qboolean      ready_to_die;

	Vector last_known_enemy_pos;
	float  last_seen_enemy_time;

	Container<int> can_be_finsihed_by_mods;

	float feet_width;

	Vector last_origin;

	float next_find_enemy_time;

	float minimum_melee_height;
	float damage_angles;

	float real_head_pitch;

	float next_pain_sound_time;

	float last_ground_z;

	float water_level;

	float max_boss_health;

	Container<Conditional *> conditionals;

	Actor();
	CLASS_PROTOTYPE( Actor );

	~Actor();
	virtual void     setAngles( Vector ang );
	virtual qboolean CanShootFrom( Vector pos, Entity *ent, qboolean usecurrentangles );
	virtual qboolean CanShoot( Entity *ent, qboolean usecurrentangles );
	virtual void     Chatter( const char *sound, float chance = 10, float volume = 1.0f, int channel = CHAN_VOICE );

	void      SetActorFlag( int flag, qboolean flag_value );
	void      RemoveAnimDoneEvent( void );
	qboolean  CanSeeFrom( Vector pos, Entity *ent );
	qboolean  CanSee( Entity *ent );
	qboolean  SetAnim( str anim, Event *ev = NULL );
	qboolean  SetAnim( str anim, Event &ev );
	void      AddStateFlag( unsigned int flag );
	qboolean  GetActorFlag( int flag );
	qboolean  ModeAllowed( int new_mode );
	qboolean  checkinactive( Conditional &condition );
	void      GetStateAnims( Container<const char *> *c );
	void      ShowInfo( void );
	qboolean  checkallowhangback( Conditional &condition );
	qboolean  checkenemyonground( Conditional &condition );
	qboolean  checkstunned( Conditional &condition );
	qboolean  checkfinished( Conditional &condition );
	qboolean  checkmeleehit( Conditional &condition );
	qboolean  checkonground( Conditional &condition );
	qboolean  checkinwater( Conditional &condition );
	qboolean  checkheld( Conditional &condition );
	void      SawEnemy( Event *ev );
	qboolean  checknoiseheard( Conditional &condition );
	qboolean  checkinpain( Conditional &condition );
	qboolean  checksmallpain( Conditional &condition );
	qboolean  checkblockedhit( Conditional &condition );
	qboolean  checkblocked( Conditional &condition );
	qboolean  checkotherdied( Conditional &condition );
	qboolean  checkstuck( Conditional &condition );
	qboolean  checknopath( Conditional &condition );
	qboolean  checktouched( Conditional &condition );
	qboolean  checkplayertouched( Conditional &condition );
	qboolean  checkmoveblocked( Conditional &condition );
	qboolean  checkmoveblockedfall( Conditional &condition );
	qboolean  checkactivated( Conditional &condition );
	qboolean  checkused( Conditional &condition );
	qboolean  checktwitch( Conditional &condition );
	bool      IsEntityAlive( Entity *ent );
	PathNode *NearestNodeInPVS( Vector pos );
	qboolean  CanSeeEnemyFrom( Vector pos );
	Actor    *FindPartActor( const char *name );
	void      PlayDialog( Sentient *user, float volume = -1.0, float min_dist = -1.0,
		const char *dialog_name = NULL, const char *state_name = NULL );
	qboolean  IsBlind( void );
	qboolean  Push( Vector dir );
	qboolean  CanTarget( void );
	int       CheckWaterAtPos( Vector pos, int mask );
	qboolean  checkbehaviordone( Conditional &condition );
	qboolean  checkanimdone( Conditional &condition );
	qboolean  checkdead( Conditional &condition );
	qboolean  checkreadytodie( Conditional &condition );
	qboolean  checkhaveenemy( Conditional &condition );
	qboolean  checkenemydead( Conditional &condition );
	qboolean  checkenemynoclip( Conditional &condition );
	void      NoMask( Event *ev );
	void      NotLandEvent( Event *ev );
	void      Dumb( Event *ev );
	void      LetGo( Event *ev );
	bool      RespondToStimuli( int new_stimuli );
	void      Accelerate( Vector steering );
	void      SolidMask( Event *ev );
	void      MinimumMeleeHeight( Event *ev );
	void      SetDamageAngles( Event *ev );
	void      SetPainThresholdEvent( Event *ev );
	void      SetFeetWidth( Event *ev );
	void      ForwardSpeedEvent( Event *ev );
	void      SetMaxBossHealth( Event *ev );
	void      SetWaterLevel( Event *ev );
	void      SetSpawnChance( Event *ev );
	void      SetTurnSpeed( Event *ev );
	void      SetMaxInactiveTime( Event *ev );
	void      SetVisionDistance( Event *ev );
	void      SetKillThreadEvent( Event *ev );
	void      SetIdleThread( Event *ev );
	void      Name( Event *ev );
	void      PartName( Event *ev );
	void      SetEnemyType( Event *ev );
	void      SetIdleStateName( Event *ev );
	void      SetBounceOffEffect( Event *ev );
	void      RealSpawnGib( qboolean use_tag, Event *ev );
	void      Sleep( void );
	void      Wakeup( void );
	void      EndBehavior( void );
	void      SpawnGib( Event *ev );
	void      SpawnGibAtTag( Event *ev );
	void      Sleep( Event *ev );
	void      Wakeup( Event *ev );
	void      FinishedBehavior( Event *ev );
	void      GotoStage( Event *ev );
	void      DamageOnceStart( Event *ev );
	void      NoChatterEvent( Event *ev );
	void      AnimDone( Event *ev );
	void      DamageOnceStop( Event *ev );
	void      SetBounceOff( Event *ev );
	void      NotifyOthersAtDeath( Event *ev );
	void      StaySolidEvent( Event *ev );
	void      SetCanWalkOnOthers( Event *ev );
	void      Pushable( Event *ev );
	void      SetAttackActors( Event *ev );
	void      SetNotAllowedToKill( Event *ev );
	void      NeverIgnoreSounds( Event *ev );
	void      SimplePathfinding( Event *ev );
	void      NoPainSounds( Event *ev );
	void      UpdateBossHealth( Event *ev );
	void      IgnorePainFromActors( Event *ev );
	void      NotSolidMask( Event *ev );
	void      IgnoreMonsterClip( Event *ev );
	void      SwimEvent( Event *ev );
	void      DecrementNumSpawns( Event *ev );

	// Actor type script commands
	void FriendEvent( Event *ev );
	void CivilianEvent( Event *ev );
	void EnemyEvent( Event *ev );
	void InanimateEvent( Event *ev );
	void MonsterEvent( Event *ev );
	void AnimalEvent( Event *ev );

	void Deaf( Event *ev );
	void PermanentDeaf( Event *ev );
	void PermanentBlind( Event *ev );
	void GotoNextStage( Event *ev );
	void GotoPrevStage( Event *ev );
	void IncrementNumSpawns( Event *ev );

	void                    DeathFadeEvent( Event *ev );
	void                    DeathShrinkEvent( Event *ev );
	void                    DeathSinkEvent( Event *ev );
	void                    SetDeathSize( Event *ev );
	void                    FadeEvent( Event *ev );
	qboolean                CloseToEnemy( Vector pos, float howclose );
	qboolean                EnemyCanSeeMeFrom( Vector pos );
	void                    ClearEnemies( void );
	void                    ChangeAnim( void );
	void                    ReserveNodeEvent( Event *ev );
	void                    ReleaseNodeEvent( Event *ev );
	void                    NotifyBehavior( Event *ev );
	void                    SetPath( Path *newpath );
	void                    EyeOffset( Event *ev );
	qboolean                EntityInRange( Entity *ent, float range, float min_height = 0, float max_height = 0 );
	void                    SetupThread( str filename, str label );
	qboolean                checkenemyrelativeyaw( Conditional &condition );
	qboolean                checkcanjumptoenemy( Conditional &condition );
	qboolean                checkcanflytoenemy( Conditional &condition );
	qboolean                checkenemywater( Conditional &condition );
	qboolean                checkpainyaw( Conditional &condition );
	qboolean                checkpainpitch( Conditional &condition );
	qboolean                checktimedone( Conditional &condition );
	qboolean                checkdone( Conditional &condition );
	qboolean                checkenemyrange( Conditional &condition );
	qboolean                checkplayerrange( Conditional &condition );
	qboolean                checkchance( Conditional &condition );
	qboolean                checkstatetime( Conditional &condition );
	qboolean                checktimesdone( Conditional &condition );
	qboolean                checkmeansofdeath( Conditional &condition );
	qboolean                checknumspawns( Conditional &condition );
	qboolean                checkcommand( Conditional &condition );
	qboolean                checkhealth( Conditional &condition );
	qboolean                checkenemystunned( Conditional &condition );
	qboolean                checkstage( Conditional &condition );
	qboolean                checkplayerweapon( Conditional &condition );
	qboolean                checkenemymelee( Conditional &condition );
	qboolean                checkenemyranged( Conditional &condition );
	qboolean                CanWalkTo( Vector pos, int entnum = ENTITYNUM_NONE );
	qboolean                EntityHasFireType( Entity *ent, firetype_t fire_type );
	qboolean                checkmovingactorrange( Conditional &condition );
	qboolean                checkincomingmeleeattack( Conditional &condition );
	qboolean                checkincomingmeleeattackstart( Conditional &condition );
	qboolean                checkincomingprojectile( Conditional &condition );
	qboolean                checkincomingprojectilestart( Conditional &condition );
	qboolean                checkenemyinpath( Conditional &condition );
	qboolean                checkenemyshield( Conditional &condition );
	qboolean                checkhasthing( Conditional &condition );
	qboolean                checkname( Conditional &condition );
	qboolean                checkaltitude( Conditional &condition );
	qboolean                checksideclear( Conditional &condition );
	qboolean                checkpartflag( Conditional &condition );
	qboolean                Likes( Entity *ent );
	qboolean                Hates( Entity *ent );
	void                    ProcessScript( CThread *thread, Event *ev = NULL );
	float                   GetDialogRemainingTime( void );
	void                    SetMaxMouthAngle( Event *ev );
	void                    SetMouthAngle( Event *ev );
	void                    TurnAIOn( Event *ev );
	qboolean                InFOV( Vector pos, float check_fov, float check_fovdot );
	qboolean                InFOV( Vector pos );
	qboolean                InFOV( Entity *ent );
	qboolean                CanSeeFOV( Entity *ent );
	void                    SetWatchOffset( Event *ev );
	void                    SetHealth( Event *ev );
	void                    AddHealth( Event *ev );
	void                    SetProjAccuracy( Event *ev );
	void                    SetProjLeadingAccuracy( Event *ev );
	void                    DamageAllowed( Event *ev );
	void                    SetAttackableByActors( Event *ev );
	void                    SetImmortal( Event *ev );
	qboolean                IsImmortal( void );
	qboolean                HasEnemies( void );
	qboolean                IsEnemy( Entity *ent );
	void                    StunEvent( Event *ev );
	void                    CheckStun( void );
	void                    SetDieCompletely( Event *ev );
	void                    SetBleedAfterDeath( Event *ev );
	void                    FlyEvent( Event *ev );
	void                    StartMode( int new_mode );
	void                    SaveMode( void );
	qboolean                CanBeFinished( void );
	qboolean                InLimbo( void );
	void                    AlwaysGiveWater( Event *ev );
	void                    TouchTriggers( Event *ev );
	void                    IgnoreWater( Event *ev );
	void                    IgnorePlacementWarning( Event *ev );
	void                    SetTargetable( Event *ev );
	void                    SetUseGravity( Event *ev );
	void                    SetAllowFall( Event *ev );
	void                    SetFov( Event *ev );
	void                    AllowTalk( Event *ev );
	void                    AllowHangBack( Event *ev );
	qboolean                IgnoreSounds( void );
	qboolean                checkanimname( Conditional &condition );
	qboolean                checkcanseeenemy( Conditional &condition );
	qboolean                checkcanshootenemy( Conditional &condition );
	qboolean                checkenemyinfov( Conditional &condition );
	qboolean                checkonfire( Conditional &condition );
	qboolean                checkpartstate( Conditional &condition );
	qboolean                checkpartdead( Conditional &condition );
	qboolean                returntrue( Conditional &condition );
	qboolean                WithinVisionDistance( Entity *ent );
	qboolean                TestAttack( str tag_name );
	qboolean                CanBeFinishedBy( int meansofdeath );
	void                    SetCanBeFinishedBy( Event *ev );
	void                    Finish( int meansofdeath );
	void                    StartLimbo( void );
	void                    InitState( void );
	void                    AddSpawnItem( Event *ev );
	void                    ClearSpawnItems( Event *ev );
	qboolean                CanJump( void );
	void                    SetHaveThing( Event *ev );
	void                    ClearStateFlags( void );
	void                    MakeEnemy( Entity *ent, qboolean force = qfalse );
	void                    HeardSound( Event *ev );
	void                    Stimuli( int stimuli, Entity *ent, qboolean force = qfalse );
	void                    Stimuli( int stimuli, Vector pos );
	void                    StimuliNoAttack( int stimuli );
	void                    ActivateAI( void );
	void                    NotifyOthersOfDeath( void );
	qboolean                CanReallySee( Entity *ent );
	qboolean                checkenemycanseeme( Conditional &condition );
	qboolean                checkcanblindfire( Conditional &condition );
	qboolean                checkenemylastseentime( Conditional &condition );
	void                    IncomingProjectile( Event *ev );
	void                    TurnTowardsEnemy( Event *ev );
	void                    AttackModeEvent( Event *ev );
	qboolean                ShouldAttackEntity( Entity *ent );
	void                    AttackEntity( Event *ev );
	void                    AttackPlayer( Event *ev );
	void                    RegisterParts( Event *ev );
	void                    RegisterSelf( Event *ev );
	void                    SendCommand( Event *ev );
	virtual void            setSize( Vector min, Vector max );
	qboolean                CheckBottom( void );
	void                    ChangeType( Event *ev );
	void                    Touch( Event *ev );
	void                    TriggerTouched( Event *ev );
	qboolean                CanMoveTo( Vector pos );
	qboolean                GetClosestTag( str tag_name, int number_of_tags, Vector target, Vector *orig );
	void                    Active( Event *ev );
	void                    SetMask( Event *ev );
	void                    OnlyShootable( Event *ev );
	void                    Pickup( Event *ev );
	void                    Throw( Event *ev );
	float                   JumpTo( Vector targ, float speed );
	float                   JumpTo( PathNode *goal, float speed );
	float                   JumpTo( Entity *goal, float speed );
	void                    CheckWater( void );
	void                    RestoreMode( void );
	void                    SendMoveDone( CThread *script_thread );
	void                    SetBehavior( Behavior *newbehavior, Event *argevent = NULL, CThread *thread = NULL );
	void                    CalcMove( void );
	stepmoveresult_t        WaterMove( void );
	stepmoveresult_t        AirMove( void );
	stepmoveresult_t        TryMove( void );
	void                    Push( Event *ev );
	void                    Anim( Event *ev );
	void                    IdleEvent( Event *ev );
	void                    LookAt( Event *ev );
	void                    TurnToEvent( Event *ev );
	void                    HeadWatchEvent( Event *ev );
	void                    ResetHeadEvent( Event *ev );
	void                    WalkTo( Event *ev );
	void                    WalkWatch( Event *ev );
	void                    RunTo( Event *ev );
	void                    WarpTo( Event *ev );
	void                    PickupEnt( Event *ev );
	void                    ThrowEnt( Event *ev );
	void                    JumpToEvent( Event *ev );
	void                    RepostEvent( Event *ev, Event &event_type );
	void                    SetState( const char *state_name );
	void                    LoadStateMap( Event *ev );
	void                    ProcessActorStateMachine( void );
	static Condition<Actor> Conditions[];
	void                    EndThread( Event *ev );
	void                    SyncEnemy( Event *ev );
	void                    FollowSplineEvent( Event *ev );
	void                    UseEvent( Event *ev );
	void                    TryTalkToPlayer( void );
	void                    SetLeader( Event *ev );
	void                    EndMode( void );
	void                    DialogDone( Event *ev );
	void                    SpawnItems( void );
	void                    SpawnItem( str spawn_item_name );
	void                    PlayDialog( Event *ev );
	void                    SpawnActorAtLocation( Event *ev );
	void                    SpawnActorAtTag( Event *ev );
	Actor                  *SpawnActor( str model_name, Vector orig, Vector ang, int how_many, qboolean attack, float width, float height );
	void                    FindEnemy( void );
	Entity                 *FindNearestEnemy( void );
	void                    Pain( Event *ev );
	void                    AddDialog( Event *ev );
	DialogNode_t           *NewDialogNode( void );
	void                    AddDialogParms( DialogNode_t *dialog_node, Event *ev );
	void                    DialogValidate( Event *ev );
	void                    DialogInvalidate( Event *ev );
	void                    StopDialog( Event *ev );
	void                    HeadTwitch( Event *ev );
	void                    HeadTwitchEveryFrame( Event *ev );
	void                    FreeDialogList( void );
	void                    Freeze( Event *ev );
	void                    SaveAttack( Vector orig, Vector dir );
	void                    ChargeWater( Event *ev );
	void                    DamageEnemy( Event *ev );
	void                    TurnAIOff( Event *ev );
	void                    GetNearestEnemy( Event *ev );
	void                    GetRandomEnemy( Event *ev );
	void                    IfEnemyVisibleEvent( Event *ev );
	void                    IfCanHideAtEvent( Event *ev );
	void                    IfEnemyWithinEvent( Event *ev );
	void                    MeleeEvent( Event *ev );
	void                    SetThread( Event *ev );
	void                    SetThread( str filename, str label );
	void                    SetWatchEnemy( Event *ev );
	void                    SetEnemy( Event *ev );
	void                    SetPostThink( Event *ev );
	void                    SetStealth( Event *ev );
	void                    RadiusAttackEvent( Event *ev );
	void                    TossPlayer( Event *ev );
	void                    KilledEffects( Entity *attacker );
	void                    SetMaxGibs( Event *ev );
	void                    SetupTriggerField( Event *ev );
	void                    ActivateEvent( Event *ev );
	void                    LadybugCheckReload( Event *ev );
	void                    IfNearEvent( Event *ev );
	void                    SpawnNamedGib( Event *ev );
	void                    Start( Event *ev );
	float                   SpawnGetTime( float vel, Vector orig, Vector gib_mins, Vector gib_maxs );
	void                    SpawnBlood( Event *ev );
	void                    RemoveUselessBody( Event *ev );
	void                    Suicide( Event *ev );
	void                    BounceOffEvent( Event *ev );
	void                    GivePlayerItem( Event *ev );
	void                    GotoEvent( Event *ev );
	void                    FireBullet( Event *ev );
	void                    FireBeam( Event *ev );
	void                    AddBoundingBox( Event *ev );
	void                    SetBBoxDamage( Event *ev );
	virtual void            Postthink( void );
	void                    EyebeamStop( Event *ev );
	void                    EyebeamUpdate( Event *ev );
	void                    EyebeamAttack( Event *ev );
	void                    Killed( Event *ev );
	virtual void            Archive( Archiver &arc );
	void                    Dead( Event *ev );
	void                    FireProjectile( Event *ev );
	void                    Q2FireProjectile( Event *ev );
	void                    Think( void );
};

extern Container<Actor *> ActiveList;
extern Container<Actor *> SleepList;

extern Event EV_MonsterStart_Setup;

class MonsterStart : public Entity {
protected:
	MonsterStart *groupnext;
	MonsterStart *groupleader;

public:
	MonsterStart();
	static MonsterStart *GetGroupLeader( str &name );
	static MonsterStart *GetRandomSpot( str &name );
	void                 Startup( Event *ev );
	CLASS_PROTOTYPE( MonsterStart );

	virtual void Archive( Archiver &arc );
};

inline void MonsterStart::Archive( Archiver &arc ) {
	Entity::Archive( arc );
	arc.ArchiveObjectPointer( (Class **)&groupnext );
	arc.ArchiveObjectPointer( (Class **)&groupleader );
}

class BoundingBox : public Entity {
public:
	BoundingBox();
	~BoundingBox();
	CLASS_PROTOTYPE( BoundingBox );

	ActorPtr     owner;
	BoundingBox *next;
	int          tagnum;
	str          bbox_name;

	void         RemoveFromActor( void );
	void         ForwardToOwner( Event *ev );
	qboolean     AddToActor( Actor *actor, const char *tagname, Vector mins, Vector maxs, str name );
	void         UpdatePosition( void );
	virtual void Archive( Archiver &arc );
};

// Set destination to node with duck or cover set.  Class will find a path to that node, or a closer one.
class FindCoverMovement : public StandardMovement {
public:
	Actor *self;

	inline qboolean validpath( PathNode *node, int i ) {
		pathway_t *path;
		PathNode  *n;

		path = &node->Child[i];

		if ( !StandardMovement::validpath( node, i ) ) {
			return qfalse;
		}

		n = AI_GetNode( path->node );
		if ( !n || self->CloseToEnemy( n->origin, 128 ) ) {
			return qfalse;
		}

		return qtrue;
	}

	inline qboolean done( PathNode *node, PathNode *end ) {
		if ( node == end ) {
			return qtrue;
		}

		//if ( node->reject )
		if ( node->reject || !( node->nodeflags & ( AI_DUCK | AI_COVER ) ) ) {
			return qfalse;
		}

		if ( self ) {
			node->reject = self->CanSeeEnemyFrom( node->origin );
			return (qboolean)!node->reject;
		}

		return qfalse;
	}
};

// Set destination to node with flee set.  Class will find a path to that node, or a closer one.
class FindFleeMovement : public StandardMovement {
public:
	Actor *self;

	inline qboolean validpath( PathNode *node, int i ) {
		pathway_t *path;
		PathNode  *n;

		path = &node->Child[i];

		if ( !StandardMovement::validpath( node, i ) ) {
			return qfalse;
		}

		n = AI_GetNode( path->node );
		if ( !n || self->CloseToEnemy( n->origin, 128 ) ) {
			return qfalse;
		}

		return qtrue;
	}

	inline qboolean done( PathNode *node, PathNode *end ) {
		if ( node == end ) {
			return qtrue;
		}

		//if ( node->reject )
		if ( node->reject || !( node->nodeflags & AI_FLEE ) ) {
			return qfalse;
		}

		if ( self ) {
			node->reject = self->CanSeeEnemyFrom( node->origin );
			return (qboolean)!node->reject;
		}

		return qfalse;
	}
};

class FindEnemyMovement : public StandardMovement {
public:
	Actor *self;

	inline qboolean done( PathNode *node, PathNode *end ) {
		if ( node == end ) {
			return qtrue;
		}

		if ( node->reject ) {
			return qfalse;
		}

		if ( self ) {
			if ( self->currentEnemy ) {
				node->reject = (qboolean)!self->CanShootFrom( node->origin, self->currentEnemy, qfalse );
			} else {
				node->reject = qfalse;
			}

			return (qboolean)!node->reject;
		}

		return qfalse;
	}
};

typedef PathFinder<FindCoverMovement> FindCoverPath;
typedef PathFinder<FindFleeMovement>  FindFleePath;
typedef PathFinder<FindEnemyMovement> FindEnemyPath;

void AI_TargetPlayer( void );

class SpinningPlant : public Actor {
public:
	Mover *spinner_model;
	Mover *spinner_clip;

	CLASS_PROTOTYPE( SpinningPlant );

	SpinningPlant();
	~SpinningPlant();

	void GetClip( Event *ev );
};

#endif /* actor.h */
