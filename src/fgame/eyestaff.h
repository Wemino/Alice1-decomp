#ifndef __EYESTAFF_H__
#define __EYESTAFF_H__

#include "entity.h"
#include "weapon.h"

class Projectile;

extern Event EV_EyebeamStop;
extern Event EV_EyebeamSkyAttack;
extern Event EV_EyebeamSkyStop;
extern Event EV_Eyebeam_Stop;
extern Event EV_Eyebeam_CometAttack;

#define EYESTAFF_ATTACKING	1
#define EYESTAFF_BEAM		4
#define EYESTAFF_SKY		8

class EyestaffBeam : public Entity {
public:
	Vector              muzzle_pos;
	Vector              muzzle_dir;
	int                 parent_num;
	int                 emitter_tagnum;
	int                 beam_tagnum;
	byte                beam_flags;
	int                 think_count;
	float               fire_time;
	float               last_growth_time;
	float               hit_start_time;
	float               charge_start_time;
	float               attach_time;
	EntityPtr           parent_ent;
	EntityPtr           last_hit_ent;
	SafePtr<Animate>    charge_effect;
	SafePtr<Animate>    impact_effect;
	SafePtr<Animate>    muzzle_effect;
	SafePtr<Animate>    trail_effect;
	SafePtr<Projectile> ignore_projectile;
	SafePtr<Sentient>   comet_target;
	SafePtr<Sentient>   beam_target;
	EntityPtr           beams[5];
	int                 origin_tagnum;
	SafePtr<Player>     beam_owner;

	EyestaffBeam();
	void         EyestaffStartThinking( Event *ev );
	void         EyestaffSecondaryFireStopEvent( Event *ev );
	virtual void Touch( Event *ev );
	void         EyestaffStopEvent( Event *ev );
	void         EyestaffCometAttack( Event *ev );
	void         EyestaffFireEvent( Event *ev );
	virtual void Think( void );
	virtual void Postthink( void );
	virtual void Archive( Archiver &arc );
	void         postattach( Player *player, int parent_entnum, int beam_tag, int emitter_tag, byte beam_type );

	CLASS_PROTOTYPE( EyestaffBeam );
	void EyestaffSecondaryFireEvent( Event *ev );
};

inline void EyestaffBeam::Archive( Archiver &arc ) {
	int i;

	Entity::Archive( arc );
	arc.ArchiveVector( &muzzle_pos );
	arc.ArchiveVector( &muzzle_dir );
	arc.ArchiveInteger( &parent_num );
	arc.ArchiveInteger( &emitter_tagnum );
	arc.ArchiveInteger( &beam_tagnum );
	arc.ArchiveByte( &beam_flags );
	arc.ArchiveInteger( &think_count );
	arc.ArchiveFloat( &fire_time );
	arc.ArchiveFloat( &last_growth_time );
	arc.ArchiveFloat( &charge_start_time );
	arc.ArchiveFloat( &attach_time );
	arc.ArchiveSafePointer( &parent_ent );
	arc.ArchiveSafePointer( &last_hit_ent );
	arc.ArchiveSafePointer( &ignore_projectile );
	arc.ArchiveSafePointer( &comet_target );
	arc.ArchiveSafePointer( &beam_target );
	arc.ArchiveInteger( &origin_tagnum );
	arc.ArchiveSafePointer( &beam_owner );
	arc.ArchiveSafePointer( &charge_effect );
	arc.ArchiveSafePointer( &impact_effect );
	arc.ArchiveSafePointer( &muzzle_effect );
	arc.ArchiveSafePointer( &trail_effect );
	for ( i = 0; i < 5; i++ ) {
		arc.ArchiveSafePointer( &beams[i] );
	}
}

class Eyestaff : public Weapon {
public:
	SafePtr<Player>       owner_player;
	SafePtr<EyestaffBeam> beam;
	byte                  attack_flags;

	Eyestaff();
	CLASS_PROTOTYPE( Eyestaff );

	void         EyestaffBFG( Event *ev );
	void         EyestaffAttackUpdate( Event *ev );
	void         EyestaffAttackStop( Event *ev );
	void         EyestaffSkyAttackStop( Event *ev );
	void         EyestaffAttackEvent( Event *ev );
	void         EyestaffSkyAttackEvent( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void Eyestaff::Archive( Archiver &arc ) {
	Weapon::Archive( arc );
	arc.ArchiveByte( &attack_flags );
	arc.ArchiveSafePointer( &owner_player );
	arc.ArchiveSafePointer( &beam );
}

#endif
