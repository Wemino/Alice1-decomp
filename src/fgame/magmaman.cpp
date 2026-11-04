#include "g_local.h"
#include "magmaman.h"

void MagmaMan::ArmorDamage( Event *ev ) {
	Entity *inflictor;
	Entity *attacker;
	float   damage;
	Vector  position;
	Vector  direction;
	Vector  normal;
	Event  *event;
	int     knockback;
	int     dflags;
	int     meansofdeath;
	int     absorbed;

	damage = ev->GetFloat( 1 );
	inflictor = ev->GetEntity( 2 );
	attacker = ev->GetEntity( 3 );
	position = ev->GetVector( 4 );
	direction = ev->GetVector( 5 );
	normal = ev->GetVector( 6 );
	knockback = ev->GetInteger( 7 );
	dflags = ev->GetInteger( 8 );
	meansofdeath = ev->GetInteger( 9 );
	if ( !Immune( meansofdeath ) ) {
		if ( damage >= lava_armor ) {
			absorbed = lava_armor;
		} else {
			absorbed = (int)damage;
		}

		lava_armor -= absorbed;
		damage -= absorbed;
		event = new Event( EV_Damage );
		event->AddFloat( damage );
		event->AddEntity( inflictor );
		event->AddEntity( attacker );
		event->AddVector( position );
		event->AddVector( direction );
		event->AddVector( normal );
		event->AddInteger( knockback );
		event->AddInteger( dflags );
		event->AddInteger( meansofdeath );
		ev = event;
	}

	Sentient::ArmorDamage( ev );
}

CLASS_DECLARATION( Actor, MagmaMan, "enemies_magmaman" ) {
	{ NULL, NULL }
};
MagmaMan::MagmaMan() {
	max_lava_armor = 100;
	lava_armor = 0;
	in_lava = qfalse;
	lava_time = level.time;
	edict->s.alpha = 0;
	flags |= FL_POSTTHINK;
}

MagmaMan::~MagmaMan() {
}

void MagmaMan::Postthink( void ) {
	int   wasinlava;
	int   inlava;
	float timediff;

	if ( deadflag ) {
		flags &= ~FL_POSTTHINK;
		return;
	}

	wasinlava = in_lava;
	inlava = ( waterlevel && ( watertype & CONTENTS_LAVA ) );
	in_lava = (qboolean)inlava;
	if ( wasinlava != inlava ) {
		lava_time = level.time;
		if ( inlava && ( stage == 3 ) ) {
			SurfaceCommand( "top_torso", "+skin1" );
			SurfaceCommand( "bot_body", "+skin1" );
			SurfaceCommand( "cap_body", "+skin1" );
			SurfaceCommand( "bot_outer", "+skin1" );
			SurfaceCommand( "top_torso", "-skin2" );
			SurfaceCommand( "bot_body", "-skin2" );
			SurfaceCommand( "cap_body", "-skin2" );
			SurfaceCommand( "bot_outer", "-skin2" );
			edict->s.alpha = 1.0f;
		}
	}

	if ( in_lava && ( stage > 1 ) ) {
		edict->s.alpha = 1.0 - ( level.time - lava_time ) / 10.0;
	} else if ( !in_lava && ( stage < 3 ) ) {
		edict->s.alpha = ( level.time - lava_time ) / 10.0;
	}

	timediff = level.time - lava_time;
	if ( in_lava ) {
		if ( timediff > 10.0 ) {
			stage--;
			lava_time = level.time;
			if ( stage < 1 ) {
				stage = 1;
			}

			switch ( stage ) {
			case 2:
				SurfaceCommand( "top_torso", "-skin1" );
				SurfaceCommand( "bot_body", "-skin1" );
				SurfaceCommand( "cap_body", "-skin1" );
				SurfaceCommand( "bot_outer", "-skin1" );
				edict->s.alpha = 1.0f;
				break;

			case 3:
				SurfaceCommand( "top_torso", "+skin1" );
				SurfaceCommand( "bot_body", "+skin1" );
				SurfaceCommand( "cap_body", "+skin1" );
				SurfaceCommand( "bot_outer", "+skin1" );
				SurfaceCommand( "top_torso", "-skin2" );
				SurfaceCommand( "bot_body", "-skin2" );
				SurfaceCommand( "cap_body", "-skin2" );
				SurfaceCommand( "bot_outer", "-skin2" );
				edict->s.alpha = 1.0f;
				break;

			default:
				SurfaceCommand( "top_torso", "-skin1" );
				SurfaceCommand( "bot_body", "-skin1" );
				SurfaceCommand( "cap_body", "-skin1" );
				SurfaceCommand( "bot_outer", "-skin1" );
				edict->s.alpha = 0.0f;
				break;
			}
		}
	} else {
		if ( timediff > 10.0 ) {
			stage++;
			lava_time = level.time;
			if ( stage > 3 ) {
				stage = 3;
			}

			switch ( stage ) {
			case 2:
				SurfaceCommand( "top_torso", "-skin2" );
				SurfaceCommand( "bot_body", "-skin2" );
				SurfaceCommand( "cap_body", "-skin2" );
				SurfaceCommand( "bot_outer", "-skin2" );
				SurfaceCommand( "top_torso", "+skin1" );
				SurfaceCommand( "bot_body", "+skin1" );
				SurfaceCommand( "cap_body", "+skin1" );
				SurfaceCommand( "bot_outer", "+skin1" );
				edict->s.alpha = 0.0f;
				break;

			case 3:
				SurfaceCommand( "top_torso", "-skin1" );
				SurfaceCommand( "bot_body", "-skin1" );
				SurfaceCommand( "cap_body", "-skin1" );
				SurfaceCommand( "bot_outer", "-skin1" );
				SurfaceCommand( "top_torso", "+skin2" );
				SurfaceCommand( "bot_body", "+skin2" );
				SurfaceCommand( "cap_body", "+skin2" );
				SurfaceCommand( "bot_outer", "+skin2" );
				edict->s.alpha = 0.0f;
				break;

			default:
				SurfaceCommand( "top_torso", "-skin1" );
				SurfaceCommand( "bot_body", "-skin1" );
				SurfaceCommand( "cap_body", "-skin1" );
				SurfaceCommand( "bot_outer", "-skin1" );
				edict->s.alpha = 0.0f;
				break;
			}
		}
	}

	if ( level.time == (int)level.time ) {
		if ( in_lava ) {
			health += 5;
			if ( max_health < health ) {
				health = max_health;
			}

			lava_armor -= 5;
			if ( lava_armor < 0 ) {
				lava_armor = 0;
			}
		} else {
			lava_armor += 5;
			if ( lava_armor > max_lava_armor ) {
				lava_armor = max_lava_armor;
			}
		}
	}
}

void MagmaMan::Archive( Archiver &arc ) {
	Actor::Archive( arc );

	arc.ArchiveInteger( &max_lava_armor );
	arc.ArchiveInteger( &lava_armor );
	arc.ArchiveBoolean( &in_lava );
	arc.ArchiveFloat( &lava_time );
}

