//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Class definition of the player.
//

#ifndef __PLAYER_H__
#define __PLAYER_H__

#include "sentient.h"
#include "characterstate.h"
#include "camera.h"

class Rope;

extern Event EV_Player_EndLevel;
extern Event EV_Player_Fov;
extern Event EV_Player_Respawn;
extern Event EV_Player_WatchActor;
extern Event EV_Player_StopWatchingActor;
extern Event EV_Player_UseItem;
extern Event EV_Player_PowerupTimer;
extern Event EV_Player_ClearThermal;
extern Event EV_Player_ClearCatMessage;
extern Event EV_Player_Stealth;
extern Event EV_Player_DeadTime;
extern Event EV_Player_RestoreWeapon;

#define HEAD_TAG        0
#define TORSO_TAG       1
#define L_ARM_TAG       2
#define R_ARM_TAG       3
#define MOUTH_TAG			4

enum painDirection_t {
	PAIN_NONE,
	PAIN_FRONT,
	PAIN_LEFT,
	PAIN_RIGHT,
	PAIN_REAR
};

class Player;

typedef void ( Player::*movecontrolfunc_t )( void );

class ActiveWeapon : public Class {
public:
	WeaponPtr    weapon;
	weaponhand_t hand;
	ActiveWeapon();
	void Archive( Archiver &arc );
};

class Player : public Sentient {
public:
	Player();
	~Player();
	StateMap *statemap_Legs;
	StateMap *statemap_Torso;

	State        *currentState_Legs;
	State        *currentState_Torso;
	str           last_torso_anim_name;
	str           last_leg_anim_name;
	movecontrol_t movecontrol;
	int           last_camera_type;
	int           camera_cut_frame;

	EntityPtr         crosshair;
	ActiveWeapon      newActiveWeapon;
	EntityPtr         head_target;
	float             look_at_time;
	SafePtr<Sentient> right_arm_target;
	qboolean          shield_active;
	qboolean          crouch_flag;
	qboolean          holster_complete;
	float             last_fired_time;
	float             dead_time;
	Weapon           *weapon_to_restore;
	bool              swims_in_water;
	bool              in_queen2;
	float             stealth_toggle_time;
	float             stealth_fade_time;
	Vector            bulletcam_origin;
	Vector            bulletcam_lookat;
	Vector            bulletcam_dest;
	Vector            bulletcam_target;
	Vector            bulletcam_axis;
	float             bulletcam_speed;
	vec3_t            bulletcam_angles;
	Animate          *bulletcam_ent;
	State            *camera_torso_state;
	Entity           *reticle1;
	Entity           *reticle2;
	float             cat_help_time;
	str               cat_message;
	int               allow_cat_help;
	bool              auto_target;
	qboolean          vangle_changed;
	WeaponPtr         holsteredWeapons[MAX_ACTIVE_WEAPONS];

	str partAnim[3];

	bool animdone_Legs;
	bool animdone_Torso;

	Vector oldvelocity;
	Vector old_v_angle;
	Vector oldorigin;
	float  animspeed;
	float  airspeed;

	// blend
	float blend[4]; // rgba full screen effect
	float fov;      // horizontal field of view

	// aiming direction
	Vector v_angle;

	int      buttons;
	Entity  *jump_reticule;
	qboolean jumped;
	float    jump_reticule_fade_time;
	int      new_buttons;
	float    respawn_time;
	float    legs_state_time;
	float    mana;
	float    max_mana;
	int      last_attack_button;

	// Rope
	Rope *rope_grabbed;
	Rope *rope_touch;

	// damage blend
	float  damage_blood;
	float  damage_alpha;
	Vector damage_blend;
	Vector damage_from;   // the direciton of incoming damage
	Vector damage_angles; // the damage angle adjustment that should be applied to the player
	float  damage_count;  // incoming damage which is decayed over time

	float bonus_alpha;

	float next_drown_time;     // how long until we drown again
	float next_painsound_time; // when we should make a pain sound again
	float air_finished;

	int old_waterlevel;
	int drown_damage;

	str                  waitForState; // if not null, than player will clear waitforplayer when this state is hit
	CameraPtr            camera;
	CameraPtr            actor_camera;
	CameraPtr            cool_camera;
	SafePtr<class Actor> actor_to_watch;
	qboolean             actor_camera_right;
	qboolean             starting_actor_camera_right;

	// music stuff

	float action_level;

	int music_current_mood;
	int music_fallback_mood;

	float music_current_volume;
	float music_saved_volume;
	float music_volume_fade_time;

	int   reverb_type;
	float reverb_level;

	qboolean        gibbed;
	float           pain;
	painDirection_t pain_dir;
	meansOfDeath_t  pain_type;
	bool            take_pain;
	float           accumulated_pain;
	int             nextpaintime;
	bool            knockdown;

	bool   canfall;
	bool   falling;
	int    feetfalling;
	Vector falldir;

	bool hardimpact;

	qboolean music_forced;

	usercmd_t last_ucmd;

	// movement variables
	Vector base_righthand_pos;
	Vector base_lefthand_pos;
	Vector righthand_pos;
	Vector lefthand_pos;

	Vector base_rightfoot_pos;
	Vector base_leftfoot_pos;
	Vector rightfoot_pos;
	Vector leftfoot_pos;

	int pm_lastruntime; // the last runtime before Pmove

	float animheight;

	Vector yaw_forward;
	Vector yaw_left;

	EntityPtr atobject;
	float     atobject_dist;
	Vector    atobject_dir;

	bool      pickup_enemy; // set to true when we want to pickup our enemy but are still waiting to put
							// away our weapons
	EntityPtr toucheduseanim;
	int       useanim_numloops; // number of times to loop the animation
	EntityPtr useitem_in_use;   // used so that we can trigger targets after the useitem is finished
	EntityPtr cool_item;        // we picked up a cool item and are waiting to show it off
	str       cool_dialog;      // dialog to play when we get it
	str       cool_anim;        // anim to play after the cinematic
	qboolean  new_powerup;
	qboolean  grabbed;
	float     ledgeheight_left;
	float     ledgeheight_right;
	float     monkeybar_left;
	float     monkeybar_right;
	float     monkeybar_dir;
	EntityPtr horizontalpipe;
	float     move_left_dist;
	float     move_right_dist;
	float     move_backward_dist;
	float     move_forward_dist;
	int       moveresult;
	qboolean  do_rise;                   // whether or not the player should go into the rise animation
	qboolean  weapons_holstered_by_code; // whether or not we initiated a holstering for a specific animation

	// leg angles
	qboolean yawing;
	qboolean yawing_left;
	qboolean yawing_right;
	qboolean adjust_torso;

	Vector torsoAngles;
	Vector headAngles;
	Vector headAimAngles;
	Vector torsoAimAngles;
	Vector rightArmAimAngles;

	int oldstats[MAX_STATS];

	float damage_multiplier;

	// dummyPlayer stuff
	qboolean             fakePlayer_active;
	SafePtr<class Actor> fakePlayer;

	Container<Conditional *> legs_conditionals;
	Container<Conditional *> torso_conditionals;

	void     WaitForState( Event *ev );
	void     StartUseAnim( void );
	void     StartLoopUseAnim( void );
	bool     HasAutoTarget( void );
	Vector   GetVAngles( void ) { return v_angle; };
	Vector   GetViewAngles( void ) { return v_angle; };
	qboolean checkfalling( Conditional &condition );
	qboolean checkpickupenemy( Conditional &condition );
	qboolean checkonfire( Conditional &condition );

	qboolean AnimMove( Vector &move, Vector *endpos = NULL );
	qboolean PipeMove( Vector &move, Vector *endpos = NULL );
	qboolean MonkeyBarMove( Vector &move, Vector *endpos = NULL );
	qboolean CheckMove( Vector &move, Vector *endpos = NULL );
	void     TouchStuff( pmove_t *pm );
	qboolean TestMove( Vector &pos, Vector *endpos = NULL );
	void     CheckMoveFlags( void );
	float    TestMoveDist( Vector &pos );
	float    CheckMoveDist( Vector &delta );
	qboolean RopeMove( Vector &move, Vector *endpos = NULL );

	void         GetPlayerView( Vector *pos, Vector *angle );
	void         SetFov( float newFov );
	void         AddBlend( float r, float g, float b, float a );
	void         SetReverb( str type, float level );
	void         SetReverb( int type, float level );
	void         SetReverb( Event *ev );
	void         UpdateReverb( void );
	pmtype_t     GetMovePlayerMoveType( void );
	void         ClientMove( usercmd_t *ucmd );
	void         ClientThink( Event *ev );
	void         SetGrabbed( int new_grabbed );
	void         IncreaseActionLevel( float action_level_increase );
	void         Pain( Event *ev );
	void         UpdateMusic( void );
	void         AddMana( float mana_increase );
	int          GetAllowCatHelp( void );
	void         SetAllowCatHelp( int value );
	void         UseMana( float mana_decrease );
	void         ChangeMusic( const char *current, const char *fallback, qboolean force );
	void         ChangeMusicVolume( float volume, float fade_time );
	void         InitSound( void );
	void         RestoreMusicVolume( float fade_time );
	void         GiveOxygen( float time );
	void         WeaponsNotHolstered( void );
	void         HolsterToggle( Event *ev );
	void         TouchedUseAnim( Entity *ent );
	void         WeaponsHolstered( void );
	qboolean     ShieldActive( void );
	void         GrabRope( Rope *rope );
	qboolean     OnRope( void );
	void         StartPipeCrawl( void );
	void         TouchRope( Entity *rope );
	void         Init( void );
	void         InitMana( void );
	Entity      *GetJumpReticule( void ) { return jump_reticule; };
	float        GetMana( void ) { return mana; };
	float        GetMaxMana( void ) { return max_mana; };
	void         SetCatMessage( str message ) { cat_message = message; };
	void         InitPowerups( void );
	void         InitWeapons( void );
	void         InitInventory( void );
	void         Obituary( Entity *attacker, Entity *inflictor, int meansofdeath );
	void         SetDeltaAngles( void );
	void         ResetDrownTime( void );
	void         UpdateJumpingReticle( void );
	void         InitWorldEffects( void );
	void         InitModel( void );
	void         Dead( Event *ev );
	void         UpdateWeapons( void );
	void         Loaded( void );
	float        CalcRoll( void );
	void         PlayerShowModel( Event *ev );
	void         GotKill( Event *ev );
	void         ResetHaveItem( Event *ev );
	virtual void showModel( void );
	virtual bool allowDeadTime( void );
	void         GibEvent( Event *ev );
	void         InitPhysics( void );
	void         InitHealth( void );
	void         InitState( void );
	void         InitEdict( void );
	void         InitView( void );
	void         InitClient( void );
	void         ChooseSpawnPoint( void );

	qboolean        checkanimdone_legs( Conditional &condition );
	qboolean        checkanimdone_torso( Conditional &condition );
	qboolean        checkcanfall( Conditional &condition );
	qboolean        checkfakeplayeractive( Conditional &condition );
	qboolean        checkhardimpact( Conditional &condition );
	qboolean        checkdead( Conditional &condition );
	qboolean        checkpain( Conditional &condition );
	qboolean        checkcangrabpipe( Conditional &condition );
	qboolean        checkatdoor( Conditional &condition );
	qboolean        checkturnedleft( Conditional &condition );
	void            LogStats( Event *ev );
	void            SkipCinematic( Event *ev );
	void            GiveCheat( Event *ev );
	void            EvaluateTorsoAnim( Event *ev );
	void            Respawn( Event *ev );
	void            Jump( Event *ev );
	void            WeaponCommand( Event *ev );
	void            KillClass( Event *ev );
	void            RemoveClass( Event *ev );
	void            PutawayWeapon( Event *ev );
	void            TestThread( Event *ev );
	void            ActorInfo( Event *ev );
	void            MalletAttackEvent( Event *ev );
	void            KnifeAttackEvent( Event *ev );
	void            JacksAttackEvent( Event *ev );
	void            JacksSecondaryAttackEvent( Event *ev );
	void            IceWandAttackEvent( Event *ev );
	void            SwipeOn( Event *ev );
	void            SwipeOff( Event *ev );
	void            AllowCatHelp( Event *ev );
	void            KillEnt( Event *ev );
	void            RemoveEnt( Event *ev );
	void            JumpXY( Event *ev );
	void            GiveAllCheat( Event *ev );
	void            BossLevel( Event *ev );
	void            GodCheat( Event *ev );
	void            Fov( Event *ev );
	void            SetMouthAngle( Event *ev );
	void            Turn( Event *ev );
	void            TurnUpdate( Event *ev );
	void            SetCamera( Camera *ent, float switchTime );
	Camera         *CurrentCamera( void );
	Sentient       *GetRightArmTarget( void );
	void            StartCoolItemAnim( void );
	virtual void    ReceivedItem( Item *item );
	virtual void    RemovedItem( Item *item );
	void            StopCoolItem( Event *ev );
	void            GiveWeaponCheat( Event *ev );
	void            StopWatchingActor( Event *ev );
	void            SetPowerupTimer( Event *ev );
	void            SetChessPuzzle( Event *ev );
	void            DeadTime( Event *ev );
	void            UpdatePowerupTimer( Event *ev );
	void            DeadTimeWatch( Event *ev );
	void            DeactivateWeapon( Event *ev );
	void            ActivateNewWeapon( Event *ev );
	void            GetStateAnims( Container<const char *> *c );
	void            StealthToggle( Event *ev );
	void            TurnLegs( Event *ev );
	void            StartPush( void );
	void            StartMonkeyBars( void );
	void            StartStepUp( void );
	void            StepUp( Event *ev );
	void            RopeRelease( void );
	void            RopeGrab( void );
	void            StartClimbWall( void );
	qboolean        GetTagPositionAndOrientation( str tagname, orientation_t *new_or );
	qboolean        GetTagPositionAndOrientation( int tagnum, orientation_t *new_or );
	void            NoclipCheat( Event *ev );
	void            EvaluateState( State *forceTorso = NULL, State *forceLegs = NULL );
	void            SetAnim( const char *anim, bodypart_t part = legs );
	void            SetupUseObject( void );
	void            ForceTorsoState( Event *ev );
	void            ForceState( str torsostate, str legsstate );
	void            AdjustTorso( Event *ev );
	void            WatchActor( Event *ev );
	Vector          GetAngleToTarget( Entity *ent, str tag, float yawclamp, float pitchclamp, Vector baseangles );
	void            SetHeadTarget( Event *ev );
	void            Kill( Event *ev );
	void            EndAnim_Legs( Event *ev );
	void            EndAnim_Torso( Event *ev );
	void            SwimsInWater( Event *ev );
	void            HasMockTurtleShell( Event *ev );
	void            InQueen2( Event *ev );
	void            Stealth( Event *ev );
	void            useWeapon( const char *weaponname, weaponhand_t hand );
	void            EventUseItem( Event *ev );
	void            useWeapon( Weapon *weapon, weaponhand_t hand );
	void            Holster( qboolean putaway );
	void            Holster( Event *ev );
	void            Killed( Event *ev );
	void            SetTakePain( Event *ev );
	void            SpawnDamageEffect( meansOfDeath_t mod );
	void            SetDamageMultiplier( Event *ev );
	void            NextPainTime( Event *ev );
	int             GetKnockback( int original_knockback, qboolean blocked );
	void            FinishMove( void );
	void            CheckReloadWeapons( void );
	void            RemoveFakePlayer( void );
	void            StartFakePlayer( void );
	void            StartHang( void );
	void            FakePlayer( qboolean holster );
	void            StartPickup( void );
	Entity         *FindEnemyInFOVFromTagWithOffset( float fov, float maxdist, str tagname, Vector offset );
	Entity         *FindEnemyInFOV( float fov, float maxdist );
	void            AdjustAnglesForAttack( void );
	Sentient       *BuildTargetList( Vector origin, Vector forward, float fov, float maxdist, qboolean ascending );
	void            UpdateStats( void );
	void            ProcessPmoveEvents( int event );
	void            UpdateMisc( void );
	void            SetPlayerView( Camera *camera, Vector position, float cameraoffset, Vector ang, Vector vel, float camerablend[4], float camerafov );
	void            SetupView( void );
	void            WorldEffects( void );
	void            GravityNodes( void );
	void            CalcBlend( void );
	void            SwingAngles( float destination, float swingTolerance, float clampTolerance, float speed, float *angle, qboolean *swinging );
	void            DamageFeedback( void );
	void            StatCount( int index, int count );
	void            PlayerAngles( void );
	void            LoadStateTable( void );
	virtual void    Archive( Archiver &arc );
	void            ArchivePersistantData( Archiver &arc );
	void            DumpState( Event *ev );
	void            EndFrame( Event *ev );
	void            FinishUseAnim( Event *ev );
	void            FinishUseObject( Event *ev );
	void            StartUseObject( Event *ev );
	void            GameVersion( Event *ev );
	void            EndLevel( Event *ev );
	void            NoTargetCheat( Event *ev );
	void            ResetState( Event *ev );
	void            ClearTarget( Event *ev );
	void            PrevTarget( Event *ev );
	void            NextTarget( Event *ev );
	void            AcquireTarget( void );
	void            AutoAim( void );
	void            DebugWeaponTags( int controller_tag, Weapon *weapon, str weapon_tagname );
	Vector          CalcArmTracking( int controller_tag, str weapon_tagname, Vector baseAngles, Entity *target, Weapon *weapon );
	void            WhatIs( Event *ev );
	void            SpawnEntity( Event *ev );
	void            SpawnActor( Event *ev );
	void            CheshireCatHelp( Event *ev );
	void            RemoveTarget( Entity *ent_to_remove );
	void            ListInventoryEvent( Event *ev );
	void            AttackEndEvent( Event *ev );
	void            ClearThermalEvent( Event *ev );
	void            ClearCatMessage( Event *ev );
	void            SetLastFiredTime( Event *ev );
	void            FullStats( Event *ev );
	void            KillAllDemons( Event *ev );
	void            EyestaffAttackStop( Event *ev );
	void            EyestaffSkyStop( Event *ev );
	void            EyestaffSkyAttack( Event *ev );
	void            PlayerDone( Event *ev );
	virtual void    VelocityModified( void );
	qboolean        returntrue( Conditional &condition );
	qboolean        checkturnedright( Conditional &condition );
	qboolean        checkcangrabledge( Conditional &condition );
	qboolean        checkcangrabmonkeybar( Conditional &condition );
	qboolean        checkledgeheight( Conditional &condition );
	qboolean        checkcanpullup( Conditional &condition );
	qboolean        checkpush( Conditional &condition );
	qboolean        checkpull( Conditional &condition );
	qboolean        checkaltitude( Conditional &condition );
	qboolean        checkcanwallhug( Conditional &condition );
	qboolean        checkhangatwall( Conditional &condition );
	qboolean        checkcanhang( Conditional &condition );
	qboolean        checkcanhangleft( Conditional &condition );
	qboolean        checkcanhangright( Conditional &condition );
	qboolean        checkladder( Conditional &condition );
	qboolean        checkcanclimbladder( Conditional &condition );
	qboolean        checkfeetatladder( Conditional &condition );
	void            SetViewAngles( Vector angles );
	void            GetNextWeapon( Event *ev );
	void            GetPrevWeapon( Event *ev );
	void            RestoreWeapon( Event *ev );
	void            GetMoveInfo( pmove_t *pm );
	void            SetMoveInfo( pmove_t *pm, usercmd_t *ucmd );
	void            CheckGround( void );
	virtual void    setAngles( Vector ang );
	qboolean        checkcanturn( Conditional &condition );
	qboolean        checksolidforward( Conditional &condition );
	qboolean        checkcanstand( Conditional &condition );
	qboolean        check22degreeslope( Conditional &condition );
	qboolean        check45degreeslope( Conditional &condition );
	qboolean        checkrightleghigh( Conditional &condition );
	qboolean        checkleftleghigh( Conditional &condition );
	qboolean        checkfacingupslope( Conditional &condition );
	qboolean        checkfacingdownslope( Conditional &condition );
	qboolean        checkswimsinwater( Conditional &condition );
	qboolean        checktouchuseanim( Conditional &condition );
	qboolean        checkweaponactive( Conditional &condition );
	qboolean        checkweaponreadytofire_nosound( Conditional &condition );
	qboolean        checkuseweapon( Conditional &condition );
	qboolean        checklegsstate( Conditional &condition );
	qboolean        checktorsostate( Conditional &condition );
	qboolean        checkstatename( Conditional &condition );
	qboolean        checkweaponhasammo( Conditional &condition );
	qboolean        checkweaponreadytofire( Conditional &condition );
	qboolean        checkcurrentweaponreadytofire( Conditional &condition );
	qboolean        checkblocked( Conditional &condition );
	qboolean        checkcurrentweaponmana( Conditional &condition );
	void            SafeHolster( qboolean putaway );
	qboolean        checkspecialmove( Conditional &condition );
	qboolean        checkmuzzleclear( Conditional &condition );
	qboolean        checkcrouch( Conditional &condition );
	painDirection_t Pain_string_to_int( str pain );
	qboolean        checkpaintype( Conditional &condition );
	qboolean        checkpaindirection( Conditional &condition );
	qboolean        checkcanclimbrope( Conditional &condition );
	qboolean        checkputaway( Conditional &condition );
	qboolean        checkatuseobject( Conditional &condition );
	qboolean        checkstatetimelegs( Conditional &condition );
	qboolean        checkinwater( Conditional &condition );
	Weapon         *GetNewActiveWeapon( void );
	void            ClearNewActiveWeapon( void );
	qboolean        checknewweapon( Conditional &condition );
	qboolean        checkweaponsholstered( Conditional &condition );
	qboolean        checkrise( Conditional &condition );
	qboolean        checkatuseanim( Conditional &condition );
	qboolean        checkloopuseobject( Conditional &condition );
	qboolean        checktargetacquired( Conditional &condition );
	qboolean        checkturnleft( Conditional &condition );
	qboolean        checkturnright( Conditional &condition );
	qboolean        checkcanmoveleft( Conditional &condition );
	qboolean        checkcanmoveright( Conditional &condition );
	qboolean        checkcanmovebackward( Conditional &condition );
	qboolean        checkcanmoveforward( Conditional &condition );
	qboolean        checkhealth( Conditional &condition );
	qboolean        checkaccumulatedpain( Conditional &condition );
	qboolean        checkpainthreshold( Conditional &condition );
	qboolean        checkchance( Conditional &condition );
	qboolean        checkblockdelay( Conditional &condition );
	qboolean        checkgroundentity( Conditional &condition );
	qboolean        checkInThermal( Conditional &condition );
	qboolean        checkSliding( Conditional &condition );
	qboolean        checkSlick( Conditional &condition );
	qboolean        checkattackblocked( Conditional &condition );
	qboolean        checkholstercomplete( Conditional &condition );
	qboolean        checkgotragebox( Conditional &condition );
	qboolean        checkisgrabbed( Conditional &condition );
	qboolean        checkchesspuzzle( Conditional &condition );
	qboolean        checkgotgrasshoppertea( Conditional &condition );
	qboolean        checkgotlookingglass( Conditional &condition );
	qboolean        checkfrozen( Conditional &condition );
	qboolean        checkattack( Conditional &condition );
	qboolean        checkattackbutton( Conditional &condition );
	qboolean        checkattackalternate( Conditional &condition );
	qboolean        checkattackalternatebutton( Conditional &condition );
	qboolean        checkanyweaponactive( Conditional &condition );
	qboolean        WeaponsOut( void );
	qboolean        checkhasweapon( Conditional &condition );
	qboolean        checkforward( Conditional &condition );
	qboolean        checkbackward( Conditional &condition );
	qboolean        checkstrafeleft( Conditional &condition );
	qboolean        checkstraferight( Conditional &condition );
	qboolean        checkjump( Conditional &condition );
	qboolean        checkjumpflip( Conditional &condition );
	qboolean        checksneak( Conditional &condition );
	qboolean        checkrun( Conditional &condition );
	qboolean        checkwasrunning( Conditional &condition );
	qboolean        checkholsterweapon( Conditional &condition );
	qboolean        checkuse( Conditional &condition );
	qboolean        checktouchrope( Conditional &condition );
	qboolean        checkonrope( Conditional &condition );
	qboolean        checkonground( Conditional &condition );
	qboolean        checkuseanimfinished( Conditional &condition );
	qboolean        checkknockdown( Conditional &condition );
	qboolean        checkcoolitem( Conditional &condition );
	qboolean        checkVangleChange( Conditional &condition );

	void DoUse( Event *ev );
	void ActivateShield( Event *ev );
	void ShowCoolItem( Event *ev );
	void HideCoolItem( Event *ev );
	void DeactivateShield( Event *ev );
	void CameraCut( void );
	void CameraCut( Camera *ent );
	void StartCoolItem( Event *ev );

	CLASS_PROTOTYPE( Player );

	static Condition<Player> Conditions[];
	static movecontrolfunc_t MoveStartFuncs[];
};

inline void Player::UseMana( float mana_decrease ) {
	mana -= mana_decrease;
	if ( mana < 0 ) {
		mana = 0;
	}
}

inline Weapon *Player::GetNewActiveWeapon( void ) {
	return newActiveWeapon.weapon;
}

inline void Player::ClearNewActiveWeapon( void ) {
	newActiveWeapon.weapon.InitSafePtr( NULL );
	newActiveWeapon.hand = WEAPON_ERROR;
}

inline Camera *Player::CurrentCamera( void ) {
	return camera;
}

inline void Player::CameraCut( void ) {
	if ( camera_cut_frame == level.framenum ) {
		return;
	}
	camera_cut_frame = level.framenum;

	//
	// toggle the camera cut bit
	//
	client->ps.camera_flags =
		( ( client->ps.camera_flags & CF_CAMERA_CUT_BIT ) ^ CF_CAMERA_CUT_BIT ) |
		( client->ps.camera_flags & ~CF_CAMERA_CUT_BIT );
}

inline void Player::CameraCut( Camera *ent ) {
	if ( ent == camera ) {
		// if the camera we are currently looking through cut, than toggle the cut bits
		CameraCut();
	}
}

inline void Player::SetCamera( Camera *ent, float switchTime ) {
	camera = ent;
	client->ps.camera_time = switchTime;
	if ( switchTime <= 0.0f ) {
		CameraCut();
	}
}

inline Sentient *Player::GetRightArmTarget( void ) {
	return right_arm_target;
}

#endif /* player.h */
