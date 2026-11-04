#include "jacks.h"
#include "g_phys.h"
#include "player.h"
#include "misc.h"
#include "worldspawn.h"

Event EV_Jacks_MoveToTrace
	(
	"jack_movetotrace",
	EV_DEFAULT,
	NULL,
	NULL,
	"move jacks from origin to trace spot, not for scripts"
	);

Event EV_Jacks_DamageBounce
	(
	"jack_damagebounce",
	EV_DEFAULT,
	NULL,
	NULL,
	"damage target and spawn bouncy bouncy"
	);

Event EV_Child_Spawn
	(
	"spawn_child",
	EV_DEFAULT,
	"",
	"",
	"Spawn the child jacks - not for scripts."
	);

Event EV_Jack_Seek
	(
	"jack_seek",
	EV_DEFAULT,
	"",
	"",
	"Set velocity to track enemy - not for scripts."
	);

Event EV_Return_Player
	(
	"return_player",
	EV_DEFAULT,
	"",
	"",
	"Return to the player - not for scripts."
	);

void Jacks::JackSeekEvent( Event *ev ) {
	Vector  dir;
	float   dist;
	float   z;
	trace_t trace;

	if ( edict->solid == SOLID_NOT ) {
		if ( !enemy ) {
			return;
		}

		dir = enemy->centroid - origin;
		dist = dir.normalize();
		damage -= 0.1;
		if ( damage < 0.1 ) {
			damage = 0.1f;
		}

		velocity = dir * dist * ( 1.0f / damage );
		PostEvent( EV_Jack_Seek, 0.1f );
	} else {
		if ( enemy ) {
			bool     stuck;
			Vector   delta;
			Animate *fx;

			delta = seek_origin - origin;
			stuck = delta.length() < 1.0f;
			seek_origin = origin;

			dir = ( enemy->centroid + Vector( G_CRandom( 20 ), G_CRandom( 20 ), G_CRandom( 20 ) ) ) - origin;
			dist = dir.normalize();
			if ( dist < 250 ) {
				dist = 250;
			}

			z = velocity.z;
			dir.z = 0;
			velocity = dir * dist * 2.5;
			velocity.z = z;

			if ( touched ) {
				if ( dist > 200 ) {
					velocity.z += sv_gravity->integer * 0.2;
				} else {
					velocity.z += sv_gravity->integer * 0.5 * G_Random();
				}

				touched = qfalse;

				if ( !stuck ) {
					fx = new Animate;
					fx->setModel( "fx_sparkhit.tik" );
					fx->setOrigin( origin );
					fx->setAngles( dir );
					fx->PostEvent( EV_Remove, 0.1f );
				} else {
					trace = G_Trace( origin, Vector( -8, -8, -8 ), Vector( 8, 8, 8 ), origin + velocity * FRAMETIME, this, MASK_PROJECTILE, qfalse, "jacksattack" );
					if ( trace.fraction < 0.5 ) {
						velocity *= -1;
						velocity.z = z;
					}
				}
			}
		} else {
			Vector  ang;
			Vector  right;
			Player *player;

			player = (Player *)g_entities[0].entity;
			ang = player->v_angle;
			ang.AngleVectors( NULL, &right, NULL );
			dir = ( player->origin + right * -30 ) - origin;
			dist = dir.normalize() * 3;
			z = velocity.z;
			velocity = dir * dist;
			velocity.z = z;
			if ( touched ) {
				touched = qfalse;
				velocity.z = 300;
			}
		}

		PostEvent( EV_Jack_Seek, 0.4f );
	}
}

void Jacks::ReturnPlayerEvent( Event *ev ) {
	Vector dir;
	float  dist;
	Event *event;

	event = new Event( EV_Remove );
	PostEvent( event, 0.5f );

	movetype = MOVETYPE_FLY;
	setSolidType( SOLID_NOT );
	edict->clipmask = CONTENTS_SOLID;

	enemy = G_GetEntity( owner );
	if ( enemy ) {
		dir = enemy->centroid - origin;
		dist = dir.normalize();
		damage = 0.5f;
		velocity = dir * dist * 2;
		PostEvent( EV_Jack_Seek, 0.1f );
	}
}

void Jacks::Touch( Event *ev ) {
	Entity *other;
	Entity *attacker;

	if ( !landed ) {
		other = ev->GetEntity( 1 );
		if ( !other->isSubclassOf( Teleporter ) ) {
			if ( other->entnum != owner ) {
				if ( last_touch_time + 0.1f < level.time ) {
					last_touch_time = level.time;
					attacker = G_GetEntity( owner );
					if ( !attacker ) {
						attacker = world;
					}

					if ( other->isSubclassOf( Sentient ) ) {
						Sound( "impact_flesh", CHAN_AUTO );
					} else {
						Sound( "impact_world", CHAN_AUTO );
					}

					if ( other->takedamage ) {
						other->Damage( this, attacker, damage, origin, velocity, level.impact_trace.plane.normal, knockback, 0, meansofdeath );
					}

					BroadcastSound();
				}

				touched = qtrue;
				PostEvent( EV_Jack_Seek, 0.05f );
			}
		}
	} else {
		Sound( "impact_bounce", CHAN_AUTO );
	}
}

CLASS_DECLARATION( Projectile, Jacks, NULL ) {
	{ &EV_Child_Spawn, &Jacks::ChildSpawnEvent },
	{ &EV_Jack_Seek, &Jacks::JackSeekEvent },
	{ &EV_Return_Player, &Jacks::ReturnPlayerEvent },
	{ &EV_Jacks_DamageBounce, &Jacks::DamageBounce },
	{ &EV_Jacks_MoveToTrace, &Jacks::MoveToTrace },
	{ NULL, NULL }
};
void Jacks::DamageBounce( Event *ev ) {
	velocity = velocity * 0.95f;
	velocity[2] -= 40;
	PostEvent( EV_Jacks_DamageBounce, FRAMETIME );
}


void Jacks::MoveToTrace( Event *ev ) {
	Vector  dir;
	Vector  end;
	trace_t trace;
	Entity *victim;
	Entity *attacker;
	Event  *event;

	if ( enemy && !landed ) {
		velocity = enemy->centroid - origin;
		velocity.normalize();
	}

	end = origin + velocity * 400;

	if ( !landed ) {
		end.x += G_CRandom( 40 );
		end.y += G_CRandom( 40 );
		end.z += G_CRandom( 40 );
		landed = qtrue;
	}

	dir = end - origin;
	dir.normalize();
	end = origin + dir * 400;

	trace = G_Trace( origin, Vector( -4, -4, -4 ), Vector( 4, 4, 4 ), end, this, MASK_SHOT, qfalse, "jacksattack" );
	origin = trace.endpos;

	if ( trace.ent ) {
		victim = trace.ent->entity;

		if ( victim->isSubclassOf( Sentient ) )
			Sound( "impact_flesh", CHAN_AUTO );
		else
			Sound( "impact_world", CHAN_AUTO );

		if ( victim != world && victim->takedamage ) {
			attacker = G_GetEntity( owner );
			victim->Damage( this, attacker, damage, origin, dir, trace.plane.normal, knockback, 0, meansofdeath );
		}
	}

	if ( trace.fraction == 1.0 ) {
		PostEvent( EV_Jacks_MoveToTrace, FRAMETIME );
	} else {
		event = new Event( EV_Anim );
		event->AddString( "nolight" );
		ProcessEvent( event );

		event = new Event( EV_Resize );
		event->AddFloat( 0 );
		event->AddFloat( 0.5f );
		event->AddFloat( 1.0f );
		event->AddFloat( 0.001f );
		event->AddInteger( 1 );
		PostEvent( event, 2.0f );

		RotatePointAroundVector( bounce_point, trace.plane.normal, dir, 180 );
		dir = bounce_point * ( velocity.normalize() * -800 );
		velocity = dir;
		ProcessEvent( EV_Jacks_DamageBounce );
		PostEvent( EV_Remove, 3.0f );
	}

	bounce_point = origin;
}

Jacks::Jacks() {
	touched = qfalse;
	landed = qfalse;
	spin_angle = M_PI;
	last_touch_time = 0;
}

Jacks *Jacks::SpawnChild( void ) {
	Jacks *child;

	child = new Jacks;
	child->setModel( model );
	child->gravity = 1.0f;
	child->flags |= FL_FLY;
	child->movetype = MOVETYPE_BOUNCETOUCH;
	child->CancelEventsOfType( EV_ProcessInitCommands );
	child->ProcessInitCommands( child->edict->s.modelindex, qfalse );
	child->owner = owner;
	child->edict->ownerNum = owner;
	child->enemy = this;
	child->setSolidType( SOLID_BBOX );
	child->edict->clipmask = MASK_PROJECTILE;
	child->setSize( child->mins, child->maxs );
	child->setOrigin( origin );
	child->origin.copyTo( child->edict->s.origin2 );
	child->seek_origin[0] = M_PI;
	child->avelocity = Vector( 0, 300, 0 );
	child->RandomAnimate( "idle", EV_StopAnimating );
	child->minlife = 0;
	return child;
}

void Jacks::ChildSpawnEvent( Event *ev ) {
	Jacks *child;

	child = SpawnChild();
	child->velocity = vec_zero;
	child->setModel( "prj_jackball.tik" );
	child->enemy = NULL;
	child->velocity = Vector( 0, 0, G_Random( 100 ) );
	child->PostEvent( new Event( EV_Return_Player ), 5 );

	child = SpawnChild();
	child->velocity = velocity + Vector( 40, 40, G_Random( 100 ) );
	child->PostEvent( new Event( EV_Return_Player ), 5 );

	child = SpawnChild();
	child->velocity = velocity + Vector( -40, 40, G_Random( 100 ) );
	child->PostEvent( new Event( EV_Return_Player ), 5 );

	child = SpawnChild();
	child->velocity = velocity + Vector( 40, -40, G_Random( 100 ) );
	child->PostEvent( new Event( EV_Return_Player ), 5 );

	child = SpawnChild();
	child->velocity = velocity + Vector( -40, -40, G_Random( 100 ) );
	child->PostEvent( new Event( EV_Return_Player ), 5 );

	PostEvent( new Event( EV_Return_Player ), 5 );
}
