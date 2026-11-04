#include "demondice.h"
#include "spawners.h"
#include "actor.h"
#include "game.h"

Event EV_Demon_Spawn
	(
	"spawn_demon",
	EV_DEFAULT,
	"s",
	"name",
	"Spawn the specified demon."
	);

Event EV_Roll_Die
	(
	"roll_die",
	EV_DEFAULT,
	"",
	"",
	"Throw the dice."
	);

Event EV_Demon_Refund_Mana
	(
	"refund_mana",
	EV_DEFAULT,
	NULL,
	NULL,
	"refunds mana from failed spawn"
	);

Event EV_Transform_Dice
	(
	"transform_dice",
	EV_DEFAULT,
	"",
	"",
	"Turn the dice into the spawn effect."
	);

void DemonDice::RefundManaEvent( Event *ev ) {
	Player *player;
	float   mana;

	player = (Player *)(Sentient *)owner;

	mana = ammorequired[FIRE_PRIMARY] + player->mana;
	player->mana = mana;

	if ( player->max_mana < mana ) {
		player->mana = player->max_mana;
	}
}

DemonDice::DemonDice() {
	lensflares[0] = lensflares[1] = NULL;
	rift = NULL;
	num_dice = 1;
	die_rolls[0] = die_rolls[1] = die_rolls[2] = 0;
	thrown_dice[0] = thrown_dice[1] = thrown_dice[2] = NULL;
}

void DemonDice::RollDieEvent( Event *ev ) {
	Vector    right;
	Vector    ang;
	Vector    start;
	Vector    mins;
	Vector    maxs;
	float     speed;
	float     dist;
	Sentient *sent;
	Player   *player;
	Item     *item;
	Entity   *target;
	trace_t   trace;
	int       i;

	player = (Player *)g_entities[0].entity;
	if ( player->GetMana() <= 0 ) {
		return;
	}

	Sound( "dice_throw", CHAN_AUTO );

	if ( owner ) {
		item = owner->FindItem( "w_demondice.tik" );
		if ( item ) {
			num_dice = item->getAmount();
		}
	} else {
		gi.DPrintf( "got zero dice\n" );
		num_dice = 1;
	}

	for ( i = 0; i < num_dice; i++ ) {
		die_rolls[i] = RollDie();
	}

	sent = owner;
	target = ( (Player *)sent )->GetJumpReticule();
	if ( target->edict->s.renderfx2 & RF2_PENTAGRAM ) {
		velocity = target->origin - origin;
		speed = velocity.length();
		velocity += Vector( 0, 0, sv_gravity->integer * 0.5 );
	} else {
		sent->angles.AngleVectors( &velocity, NULL, NULL );
		velocity = velocity * 300;
		speed = 300;
	}

	velocity = velocity * 0.005;
	ang = velocity.toAngles();
	ang.AngleVectors( NULL, &right, NULL );
	right *= 0.2;
	dist = velocity.length();

	PostEvent( new Event( EV_Transform_Dice ), dist + level.fixedframetime );

	mins = Vector( -16, -16, 0 );
	maxs = Vector( 16, 16, 64 );
	start = origin;
	trace = G_Trace( sent->centroid, mins, maxs, start, sent, MASK_PROJECTILE, qfalse, "dice launch point" );
	if ( trace.fraction < 1.0f ) {
		start = trace.endpos;
	}

	thrown_dice[0] = ProjectileAttack( start, velocity, owner, "w_throwndice.tik", 1.0f, speed );
	if ( thrown_dice[0] ) {
		thrown_dice[0]->edict->ownerNum = sent->entnum;
	}
	owner->client->ps.stats[STAT_DIE1] = 7;
	owner->client->ps.stats[STAT_DIE2] = -1;
	owner->client->ps.stats[STAT_DIE3] = -1;

	if ( num_dice > 1 ) {
		thrown_dice[1] = ProjectileAttack( start, velocity - right, owner, "w_throwndice.tik", 1.0f, speed );
		if ( thrown_dice[1] ) {
			thrown_dice[1]->edict->ownerNum = sent->entnum;
		}
		owner->client->ps.stats[STAT_DIE2] = 7;
	}

	if ( num_dice > 2 ) {
		thrown_dice[2] = ProjectileAttack( start, velocity + right, owner, "w_throwndice.tik", 1.0f, speed );
		if ( thrown_dice[2] ) {
			thrown_dice[2]->edict->ownerNum = sent->entnum;
		}
		owner->client->ps.stats[STAT_DIE3] = 7;
	}

	throwWeapon();
}

void DemonDice::CheckAllegience( Actor *act ) {
	float   bestdist;
	Entity *best;
	Actor  *other;
	Entity *ent;
	Vector  delta;
	float   dist;
	int     i;

	bestdist = 536870912.0f;
	best = NULL;

	for ( i = 1; i <= ActiveList.NumObjects(); i++ ) {
		other = ActiveList.ObjectAt( i );
		if ( other->movetype && ( act != other ) && ( other->health > 0 ) && ( other->min_health <= 0 ) &&
			!( other->flags & FL_NOTARGET ) && other->Hates( owner ) && other->CanTarget() ) {
			delta = act->origin - other->centroid;
			dist = delta * delta;
			if ( ( dist < bestdist ) && act->CanSee( other ) ) {
				bestdist = dist;
				best = other;
			}
		}
	}

	for ( i = 1; i <= SleepList.NumObjects(); i++ ) {
		other = SleepList.ObjectAt( i );
		if ( other->movetype && ( act != other ) && ( other->health > 0 ) && ( other->min_health <= 0 ) &&
			!( other->flags & FL_NOTARGET ) && other->Hates( owner ) && other->CanTarget() ) {
			delta = act->origin - other->centroid;
			dist = delta * delta;
			if ( ( dist < bestdist ) && act->CanSee( other ) ) {
				bestdist = dist;
				best = other;
			}
		}
	}

	for ( i = 0; i < game.maxclients; i++ ) {
		if ( !g_entities[i].inuse ) {
			continue;
		}

		ent = g_entities[i].entity;
		if ( ent && ( ent != owner ) && !ent->deadflag && ( ent->health > 0 ) && !( ent->flags & FL_NOTARGET ) ) {
			delta = act->origin - ent->centroid;
			dist = delta * delta;
			if ( ( dist < bestdist ) && act->CanSee( ent ) ) {
				bestdist = dist;
				best = ent;
			}
		}
	}

	if ( !best ) {
		act->MakeEnemy( owner, qtrue );
		act->PostEvent( EV_Actor_Enemy, level.fixedframetime );
	} else {
		act->MakeEnemy( best, qtrue );
		act->PostEvent( EV_Actor_Friend, level.fixedframetime );
	}
}

void DemonDice::ShowResult( void ) {
	if ( num_dice == 1 ) {
		owner->client->ps.stats[STAT_DIE1] = die_rolls[0];
		owner->client->ps.stats[STAT_DIE2] = -1;
		owner->client->ps.stats[STAT_DIE3] = -1;
	}

	if ( num_dice == 2 ) {
		owner->client->ps.stats[STAT_DIE1] = die_rolls[0];
		owner->client->ps.stats[STAT_DIE2] = die_rolls[1];
		owner->client->ps.stats[STAT_DIE3] = -1;
	}

	if ( num_dice == 3 ) {
		owner->client->ps.stats[STAT_DIE1] = die_rolls[0];
		owner->client->ps.stats[STAT_DIE2] = die_rolls[1];
		owner->client->ps.stats[STAT_DIE3] = die_rolls[2];
	}
}

void DemonDice::TransformDice( str model, str effect ) {
	rift = NULL;

	if ( thrown_dice[1] ) {
		thrown_dice[1]->RandomAnimate( "smoke", NULL, all );
	}
	if ( thrown_dice[2] ) {
		thrown_dice[2]->RandomAnimate( "smoke", NULL, all );
	}

	if ( thrown_dice[0] ) {
		if ( effect != "" ) {
			thrown_dice[0]->RandomAnimate( "hide", NULL, all );

			Vector    start;
			Vector    end;
			trace_t   trace;
			int       total;
			float     rnd;
			Event    *ev;
			Sentient *own;

			start = thrown_dice[0]->origin + Vector( 0, 0, 64 );
			end = thrown_dice[0]->origin - Vector( 0, 0, 64 );
			trace = G_Trace( start, vec_zero, vec_zero, end, this, MASK_PROJECTILE, qfalse, "rift_height" );

			rift_scale = 1.25f;
			total = die_rolls[2] + die_rolls[1] + die_rolls[0];
			demon_model = "c_demon_lesser.tik";
			if ( num_dice == 3 ) {
				if ( total > 12 ) {
					demon_model = "c_demon_king.tik";
					rift_scale = 2.0f;
				} else if ( total > 8 ) {
					rift_scale = 1.5f;
					demon_model = "c_demon_normal.tik";
				}
			} else if ( ( num_dice == 2 ) && ( total > 8 ) ) {
				demon_model = "c_demon_normal.tik";
				rift_scale = 1.5f;
			}

			own = owner;
			if ( ( num_dice == 3 ) && ( own->edict->s.renderfx2 & RF2_RAGE ) ) {
				demon_model = "c_demon_king.tik";
				rift_scale = 2.0f;
			}

			Vector dir = owner->centroid - trace.endpos;
			dir.z = 0;
			dir.normalize();
			rnd = random() * 1.5 - 0.75;
			dir.x += sin( rnd );
			dir.y += cos( rnd );
			rift_dir = dir;
			rift_dir.normalize();

			SafeSpawn spawn;

			spawn.ModelName( demon_model );
			spawn.SetSpawnAngles( dir.toAngles() );
			spawn.SetSpawnPoint( trace.endpos + Vector( 0, 0, 32 ) );
			spawn.SetAltitudeCheck( 256 );
			rift = NULL;

			if ( !spawn.CheckSpawnPoint() || level.boss_level ) {
				RefundManaEvent( NULL );
				thrown_dice[0]->RandomAnimate( "smoke", NULL, all );
			} else {
				rift = new Animate;
				rift->setModel( "fx_rift.tik" );
				rift->setOrigin( trace.endpos + Vector( 0, 0, 32 ) );
				rift->setAngles( rift_dir.toAngles() );
				rift->setScale( rift_scale );

				ev = new Event( EV_Anim );
				ev->AddString( "idle" );
				rift->ProcessEvent( ev );

				ev = new Event( EV_Anim );
				ev->AddString( "fullsize" );
				rift->PostEvent( ev, 1.0f );

				ev = new Event( EV_Resize );
				ev->AddFloat( 5.0f );
				ev->AddFloat( 0.5f );
				ev->AddFloat( 1.0f );
				ev->AddFloat( 0.01f );
				ev->AddInteger( 1 );
				rift->ProcessEvent( ev );
				rift->PostEvent( EV_Remove, 10.0f );

				ev = new Event( EV_Sound );
				ev->AddString( "dice_vortex_close" );
				rift->PostEvent( ev, 5.0f );

				lensflares[0] = new Animate;
				lensflares[0]->setModel( "fx_demondice_lensflare.tik" );
				lensflares[0]->PostEvent( EV_Remove, 5.0f );
				lensflares[0]->attach( rift->entnum, gi.Tag_NumForName( rift->edict->s.modelindex, "tag_left" ), qtrue, vec_zero );

				lensflares[1] = new Animate;
				lensflares[1]->setModel( "fx_demondice_lensflare.tik" );
				lensflares[1]->PostEvent( EV_Remove, 5.0f );
				lensflares[1]->attach( rift->entnum, gi.Tag_NumForName( rift->edict->s.modelindex, "tag_right" ), qtrue, vec_zero );

				lensflares[0]->PostEvent( EV_Detach, 4.9f );
				lensflares[1]->PostEvent( EV_Detach, 4.9f );
			}
		} else {
			thrown_dice[0]->RandomAnimate( "smoke", NULL, all );
		}
	} else {
		RefundManaEvent( NULL );
	}
}

void DemonDice::TransformDiceEvent( Event *ev ) {
	TransformDice( "smoke.tik", "fx_vortex2.tik" );

	if ( thrown_dice[0] ) {
		thrown_dice[0]->PostEvent( EV_Remove, 8 );
	}

	if ( rift ) {
		PostEvent( EV_Demon_Spawn, 3 );
	}
}

qboolean DemonDice::SpawnDemon( str name, Vector pos, Vector ang ) {
	SafeSpawn spawn;
	Entity   *ent;
	Event    *ev;

	spawn.ModelName( name );
	spawn.SetSpawnAngles( ang );
	spawn.SetSpawnPoint( pos );
	spawn.SetAltitudeCheck( 256 );
	if ( spawn.CheckSpawnPoint() && ( ( ent = spawn.ReturnSpawn( NULL ) ) != NULL ) && ent->isSubclassOf( Actor ) ) {
		ent->setOrigin( pos );
		ent->setSolidType( SOLID_BBOX );
		CheckAllegience( (Actor *)ent );
		ent->velocity = rift_dir * 100;
		ent->velocity.z = 50;
		ent->groundentity = NULL;

		ev = new Event( EV_Resize );
		ev->AddFloat( 0 );
		ev->AddFloat( 0.5f );
		ev->AddFloat( 0.1f );
		ev->AddFloat( 1.0f );
		ev->AddInteger( 1 );
		ent->PostEvent( ev, 0 );

		return qtrue;
	}

	return qfalse;
}

void DemonDice::DemonSpawnEvent( Event *ev ) {
	Vector pos( rift->origin + Vector( 0, 0, rift_scale * 60 ) );

	if ( !SpawnDemon( demon_model, pos, rift->angles ) ) {
		TransformDice( "smoke.tik", "" );
		RefundManaEvent( NULL );
		thrown_dice[0]->RandomAnimate( "smoke", NULL, all );
	} else {
		ShowResult();
	}

	thrown_dice[0] = thrown_dice[1] = thrown_dice[2] = NULL;
}

CLASS_DECLARATION( Weapon, DemonDice, NULL ) {
	{ &EV_Demon_Refund_Mana, &DemonDice::RefundManaEvent },
	{ &EV_Demon_Spawn, &DemonDice::DemonSpawnEvent },
	{ &EV_Roll_Die, &DemonDice::RollDieEvent },
	{ &EV_Transform_Dice, &DemonDice::TransformDiceEvent },
	{ NULL, NULL }
};
int DemonDice::RollDie( void ) {
	return (int)( G_Random( 6 ) + 1 );
}

qboolean DemonDice::CheckSpawnPoint( Vector pos ) {
	Vector  end;
	Vector  mins( -16, -16, 0 );
	Vector  maxs( 16, 16, 64 );
	trace_t trace;

	trace = G_Trace( pos, mins, maxs, pos, this, MASK_MONSTERSOLID, qfalse, "demon spawnpoint check" );
	if ( !trace.allsolid && !trace.startsolid && !( trace.fraction < 1.0f ) ) {
		VectorAdd( pos, Vector( 0, 0, -64 ), end );
		trace = G_Trace( pos, mins, maxs, end, this, MASK_WATER, qfalse, "demon spawnpoint check #2" );
		if ( !( trace.fraction < 1.0f ) ) {
			trace = G_Trace( pos, mins, maxs, end, this, MASK_MONSTERSOLID, qfalse, "demon spawnpoint check #3" );
			if ( trace.fraction != 1.0f ) {
				return qtrue;
			}
		}
	}

	return qfalse;
}

