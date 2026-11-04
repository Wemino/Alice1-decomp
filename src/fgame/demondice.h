#ifndef __DEMONDICE_H__
#define __DEMONDICE_H__

#include "player.h"
#include "weapon.h"
#include "weaputils.h"

class Actor;

extern Event EV_Demon_Refund_Mana;

class DemonDice : public Weapon {
protected:
	SafePtr<Entity>     rift;
	SafePtr<Entity>     lensflares[2];
	str                 demon_model;
	int                 num_dice;
	int                 die_rolls[3];
	float               rift_scale;
	Vector              rift_dir;
	SafePtr<Projectile> thrown_dice[3];

public:
	DemonDice();
	CLASS_PROTOTYPE( DemonDice );

	void         RefundManaEvent( Event *ev );
	void         ShowResult( void );
	int          RollDie( void );
	void         RollDieEvent( Event *ev );
	qboolean     CheckSpawnPoint( Vector pos );
	void         CheckAllegience( Actor *act );
	qboolean     SpawnDemon( str name, Vector pos, Vector ang );
	void         TransformDice( str model, str effect );
	void         TransformDiceEvent( Event *ev );
	void         DemonSpawnEvent( Event *ev );
	virtual void Archive( Archiver &arc );
};

inline void DemonDice::Archive( Archiver &arc ) {
	Weapon::Archive( arc );

	arc.ArchiveSafePointer( &rift );
	arc.ArchiveSafePointer( &lensflares[0] );
	arc.ArchiveSafePointer( &lensflares[1] );
	arc.ArchiveString( &demon_model );
	arc.ArchiveInteger( &num_dice );
	arc.ArchiveInteger( &die_rolls[0] );
	arc.ArchiveInteger( &die_rolls[1] );
	arc.ArchiveInteger( &die_rolls[2] );
	arc.ArchiveFloat( &rift_scale );
	arc.ArchiveVector( &rift_dir );
	arc.ArchiveSafePointer( &thrown_dice[0] );
	arc.ArchiveSafePointer( &thrown_dice[1] );
	arc.ArchiveSafePointer( &thrown_dice[2] );
}

#endif
