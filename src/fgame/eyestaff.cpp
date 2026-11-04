#include "g_local.h"
#include "eyestaff.h"
#include "player.h"
#include "weaputils.h"
#include "worldspawn.h"

Event EV_EyebeamAttack
	(
	"eyestaffbeamattack",
	EV_DEFAULT,
	NULL,
	NULL,
	"Player primary eyestaff attack"
	);

Event EV_EyebeamUpdate
	(
	"eyebeamupdate",
	EV_DEFAULT,
	NULL,
	NULL,
	"eyebeam direction update (code only, no script call)"
	);

Event EV_EyebeamStop
	(
	"eyestaffbeamstop",
	EV_DEFAULT,
	NULL,
	NULL,
	"Player primary eyestaff release"
	);

Event EV_EyebeamBFG
	(
	"eyestaffbfgfire",
	EV_DEFAULT,
	NULL,
	NULL,
	"player eyestaff BFG fire on button release"
	);

Event EV_EyebeamSkyAttack
	(
	"eyestaffskyattack",
	EV_DEFAULT,
	NULL,
	NULL,
	"Player secondary eyestaff attack"
	);

Event EV_EyebeamSkyStop
	(
	"eyestaffskystop",
	EV_DEFAULT,
	NULL,
	NULL,
	"Player secondary eyestaff stop"
	);

Event EV_Eyebeam_SecondaryFire
	(
	"eyestaff_fire_secondary",
	EV_DEFAULT,
	NULL,
	NULL,
	"fire an already charged eye (staff or jabberwocky) in secondary attack"
	);

Event EV_Eyebeam_StopSecondaryFire
	(
	"eyestaff_stop_fire_secondary",
	EV_DEFAULT,
	NULL,
	NULL,
	"stop firing an already charged eye (staff or jabberwocky) in secondary attack"
	);

Event EV_Eyebeam_Fire
	(
	"eyestaff_fire",
	EV_DEFAULT,
	NULL,
	NULL,
	"fire an already charging eye (staff or jabberwocky)"
	);

Event EV_Eyebeam_Stop
	(
	"eyestaff_off",
	EV_DEFAULT,
	NULL,
	NULL,
	"stop firing an eye (staff or jabberwocky)"
	);

Event EV_Eyebeam_Startup
	(
	"eyebeamstartup",
	EV_DEFAULT,
	NULL,
	NULL,
	"start thinking on eyebeam anim (not for scripts)"
	);

void EyestaffBeam::EyestaffSecondaryFireEvent( Event *ev ) {
	float  t;
	int    i;
	Event *e;

	if ( !( ( flags == 0 ) & 1 ) ) {
		t = level.time - charge_start_time;
		charge_start_time = t;
		if ( t > 0.5f ) {
			fire_time = level.time;

			if ( charge_effect ) {
				charge_effect->detach();
				charge_effect->ProcessEvent( EV_Remove );
				charge_effect = NULL;
			}

			beams[0] = new Animate;
			beams[0]->allow_deadtime = false;
			beams[0]->setModel( "fx_eyestaff_launcher.tik" );
			beams[0]->setOrigin( beam_owner->origin );
			beams[0]->setAngles( Vector( 0, 0, 1 ).toAngles() );

			e = new Event( EV_Resize );
			e->AddFloat( 0 );
			e->AddFloat( 0.5f );
			e->AddFloat( 0.01f );
			e->AddFloat( 1.0f );
			e->AddInteger( 1 );
			beams[0]->ProcessEvent( e );

			beams[0]->PostEvent( EV_Remove, charge_start_time );
			beams[0] = NULL;

			for ( i = 1; i < charge_start_time * 3.0; i++ ) {
				PostEvent( EV_Eyebeam_CometAttack, (float)i * 0.333 + 5.0 );
			}
		}

		EyestaffStopEvent( NULL );
	}
}

void EyestaffBeam::EyestaffFireEvent( Event *ev ) {
	int    i;
	Event *e;

	hit_start_time = level.time;
	fire_time = level.time;

	if ( !charge_effect ) {
		charge_effect = new Animate;
		charge_effect->setModel( "fx_eyestaff_charge.tik" );
		charge_effect->attach( parent_num, emitter_tagnum, qtrue, vec_zero );
	}

	e = new Event( EV_Anim );
	e->AddString( "splash" );
	charge_effect->ProcessEvent( e );

	for ( i = 0; i < 5; i++ ) {
		beams[i] = new Animate;
		beams[i]->attach( parent_num, beam_tagnum, qtrue, vec_zero );
		beams[i]->setModel( "fx_beam.tik" );
		beams[i]->SetControllerTag( 0, gi.Tag_NumForName( beams[i]->edict->s.modelindex, "Bone01" ) );
		beams[i]->SetControllerTag( 1, gi.Tag_NumForName( beams[i]->edict->s.modelindex, "Bone02" ) );
		beams[i]->SetControllerTag( 2, gi.Tag_NumForName( beams[i]->edict->s.modelindex, "Bone03" ) );
		beams[i]->SetControllerTag( 3, gi.Tag_NumForName( beams[i]->edict->s.modelindex, "Bone04" ) );
		beams[i]->SetControllerTag( 4, gi.Tag_NumForName( beams[i]->edict->s.modelindex, "Bone05" ) );
		beams[i]->SetControllerScale( 0, 0.0001f );
	}

	beams[2]->SurfaceCommand( "all", "+skin2" );
	beams[3]->SurfaceCommand( "all", "+nodraw" );
	beams[4]->SurfaceCommand( "all", "+nodraw" );
}

Eyestaff::Eyestaff() {
	owner_player = (Player *)g_entities[0].entity;
	attack_flags = 0;
	beam = NULL;
	SetControllerTag( 0, gi.Tag_NumForName( edict->s.modelindex, "Bone01" ) );
	SetControllerTag( 1, gi.Tag_NumForName( edict->s.modelindex, "Bone02" ) );
	SetControllerTag( 2, gi.Tag_NumForName( edict->s.modelindex, "Bone03" ) );
}

void Eyestaff::EyestaffBFG( Event *ev ) {
	if ( beam->flags & FL_POSTTHINK ) {
		ProjectileAttack( beam->muzzle_pos, beam->muzzle_dir, owner_player, "fx_eyestaff_spiral.tik", 1.0f, 1000.0f );
	}
}

void Eyestaff::EyestaffAttackUpdate( Event *ev ) {
	if ( beam ) {
		GetMuzzlePosition( &beam->muzzle_pos, &beam->muzzle_dir );
		PostEvent( EV_EyebeamUpdate, FRAMETIME * 3.0f );
	}
}

void Eyestaff::EyestaffAttackStop( Event *ev ) {
	if ( beam ) {
		if ( ( beam->flags & FL_POSTTHINK ) && ( attack_flags & EYESTAFF_BEAM ) ) {
			ProjectileAttack( beam->muzzle_pos, beam->muzzle_dir, owner_player, "fx_eyestaff_spiral.tik", 1.0f, 1000.0f );
		}
		attack_flags &= ~( EYESTAFF_ATTACKING | EYESTAFF_BEAM );
		beam->PostEvent( EV_Eyebeam_Stop, 0 );
		beam = NULL;
	}
}

void Eyestaff::EyestaffSkyAttackStop( Event *ev ) {
	if ( beam ) {
		beam->ProcessEvent( EV_Eyebeam_SecondaryFire );
		beam = NULL;
		attack_flags &= ~( EYESTAFF_ATTACKING | EYESTAFF_SKY );
	}
}

void Eyestaff::EyestaffAttackEvent( Event *ev ) {
	float mana;

	if ( !( attack_flags & EYESTAFF_ATTACKING ) ) {
		attack_flags |= EYESTAFF_ATTACKING;
		mana = owner_player->mana;
		if ( mana <= 20.0f ) {
			attack_flags &= ~( EYESTAFF_ATTACKING | EYESTAFF_BEAM );
		} else {
			attack_flags = ( attack_flags & ~( EYESTAFF_BEAM | EYESTAFF_SKY ) ) | EYESTAFF_BEAM;
			SetControllerTag( 2, gi.Tag_NumForName( edict->s.modelindex, "Bone03" ) );
			if ( !beam ) {
				beam = new EyestaffBeam;
				beam->attach( entnum, gi.Tag_NumForName( edict->s.modelindex, "tag_barrel" ), qtrue, vec_zero );
				EyestaffAttackUpdate( NULL );
				beam->postattach( owner_player, entnum, gi.Tag_NumForName( edict->s.modelindex, "tag_beam" ), gi.Tag_NumForName( edict->s.modelindex, "tag_barrel" ), attack_flags );
			} else {
				gi.DPrintf( "found currentbeam\n" );
			}
		}
	}
}

void Eyestaff::EyestaffSkyAttackEvent( Event *ev ) {
	if ( !( attack_flags & EYESTAFF_ATTACKING ) ) {
		attack_flags = ( attack_flags & ~( EYESTAFF_ATTACKING | EYESTAFF_BEAM | EYESTAFF_SKY ) ) | EYESTAFF_ATTACKING | EYESTAFF_SKY;
		SetControllerTag( 2, gi.Tag_NumForName( edict->s.modelindex, "Bone03" ) );
		if ( !beam ) {
			beam = new EyestaffBeam;
			beam->attach( entnum, gi.Tag_NumForName( edict->s.modelindex, "tag_barrel" ), qtrue, vec_zero );
			EyestaffAttackUpdate( NULL );
			beam->postattach( owner_player, entnum, gi.Tag_NumForName( edict->s.modelindex, "tag_beam" ), gi.Tag_NumForName( edict->s.modelindex, "tag_barrel" ), attack_flags );
		} else {
			gi.DPrintf( "found currentbeam\n" );
		}
	}
}

void EyestaffBeam::Think( void ) {
	static bool forcefire;

	if ( beam_flags & EYESTAFF_SKY ) {
		forcefire = false;
		if ( beam_owner ) {
			if ( beam_owner->mana <= 0 ) {
				forcefire = true;
			} else if ( !( beam_owner->flags & FL_GODMODE ) ) {
				Weapon *weapon;

				weapon = beam_owner->GetActiveWeapon( WEAPON_RIGHT );
				weapon->UseAmmo( weapon->ammorequired[FIRE_ALTERNATE], FIRE_ALTERNATE );
			}
		}

		if ( level.time - charge_start_time > 5.0f ) {
			forcefire = true;
		}

		if ( forcefire ) {
			ProcessEvent( EV_Eyebeam_SecondaryFire );
		}
	}
}

void EyestaffBeam::EyestaffCometAttack( Event *ev ) {
	Vector  start;
	Vector  end;
	Vector  dir;
	trace_t trace;

	if ( beam_owner ) {
		if ( !comet_target ) {
			beam_owner->AcquireTarget();
		} else {
			beam_owner->NextTarget( NULL );
		}
		comet_target = beam_owner->GetRightArmTarget();
		if ( !comet_target ) {
			beam_owner->NextTarget( NULL );
			comet_target = beam_owner->GetRightArmTarget();
		}

		if ( !comet_target ) {
			end = beam_owner->GetViewAngles();
			end.AngleVectors( &dir, NULL, NULL );
			if ( dir.z < 0 ) {
				dir.z = 0;
			}
			dir.normalize();
			start = beam_owner->centroid + dir * 800;
			trace = G_Trace( beam_owner->origin, vec_zero, vec_zero, start, beam_owner, MASK_SHOT, qfalse, "comet dumb spawn" );
			start = beam_owner->centroid + dir * ( trace.fraction * 750 );
			start.x += crandom() * 200;
			start.y += crandom() * 200;
		} else {
			start = comet_target->origin;
		}

		dir.z = -1;
		dir.y = crandom() * 0.7;
		dir.x = crandom() * 0.7;
		dir.normalize();
		end = start - dir * 1000;
		trace = G_Trace( start, vec_zero, vec_zero, end, comet_target, MASK_SOLID, qfalse, "comet intercept" );
		ProjectileAttack( start - dir * ( trace.fraction * 950 ), dir, beam_owner, "prj_eyestaff_comet.tik", 1.0f, 1000.0f );
	} else {
		comet_target = beam_owner;
		gi.DPrintf( "targeting alice\n" );
	}
}

void EyestaffBeam::EyestaffStopEvent( Event *ev ) {
	int i;

	CancelEventsOfType( EV_Eyebeam_Fire );
	CancelEventsOfType( EV_Eyebeam_Startup );
	flags &= ~( FL_POSTTHINK | FL_THINK | FL_GODMODE | FL_INWATER );
	detach();
	PostEvent( EV_Remove, 0 );

	if ( charge_effect ) {
		charge_effect->detach();
		charge_effect->PostEvent( EV_Remove, 0 );
		charge_effect = NULL;
	}

	for ( i = 0; i < 5; i++ ) {
		if ( beams[i] ) {
			beams[i]->detach();
			beams[i]->PostEvent( EV_Remove, 0 );
			beams[i] = NULL;
		}
	}

	if ( muzzle_effect ) {
		muzzle_effect->detach();
		muzzle_effect->PostEvent( EV_Remove, 0 );
		muzzle_effect = NULL;
	}

	if ( trail_effect ) {
		trail_effect->detach();
		trail_effect->PostEvent( EV_Remove, 0 );
		trail_effect = NULL;
	}
}

void EyestaffBeam::Postthink( void ) {
	Entity *owner;
	Entity *ent;
	trace_t trace;
	float   scale;
	float   growth;
	double  spin;
	int     i;

	if ( !( beam_flags & EYESTAFF_BEAM ) ) {
		return;
	}

	if ( beam_owner ) {
		if ( beam_owner->GetMana() <= 0 ) {
			parent_ent->PostEvent( EV_EyebeamStop, 0 );
		} else if ( !( beam_owner->flags & FL_GODMODE ) ) {
			Weapon *weapon;

			weapon = beam_owner->GetActiveWeapon( WEAPON_RIGHT );
			weapon->UseAmmo( weapon->ammorequired[FIRE_PRIMARY], FIRE_PRIMARY );
		}
	}

	parent_ent = NULL;
	parent_ent = G_GetEntity( edict->s.parent );
	if ( !parent_ent ) {
		return;
	}

	owner = G_GetEntity( parent_ent->edict->s.parent );
	Vector end;
	end = muzzle_pos + muzzle_dir * 2000;
	if ( beam_owner ) {
		trace = G_Trace( muzzle_pos, vec_zero, vec_zero, end, owner, MASK_SHOT, qfalse, "BeamAttack" );
		if ( ignore_projectile && trace.ent && ( trace.ent->entity == ignore_projectile ) ) {
			trace = G_Trace( muzzle_pos, vec_zero, vec_zero, end, ignore_projectile, MASK_SHOT, qfalse, "BeamAttack" );
		}
	} else {
		trace = G_Trace( muzzle_pos, vec_zero, vec_zero, end, g_entities[parent_num].entity, MASK_SHOT, qfalse, "BeamAttack" );
	}

	if ( trace.ent ) {
		ent = trace.ent->entity;
		if ( ent != last_hit_ent ) {
			hit_start_time = level.time;
		}
		last_hit_ent = ent;
		if ( ent && ent->takedamage ) {
			ent->Damage( this, beam_owner, 3 * ( beam_owner != NULL ) + 2.0f, trace.endpos, muzzle_dir, trace.plane.normal, 5, 0, MOD_EYEBEAM );
		}
	}

	scale = trace.fraction * 2000 / 200;
	if ( !beam_owner ) {
		scale *= 1.5f;
	}

	for ( i = 0; i < 5; i++ ) {
		if ( beams[i] != NULL ) {
			beams[i]->SetControllerScale( 0, scale );
			beams[i]->SetControllerScale( 2, 0.5f / scale );
			if ( i < 2 ) {
				spin = level.time * 6 + i * 3.1;
				Vector offset;

				offset.x = cos( spin ) * 5;
				offset.y = 0;
				offset.z = sin( spin ) * 5;
				offset.copyTo( beams[i]->edict->s.attach_offset );
			}
		}
	}

	beams[2]->SetControllerScale( 2, 2.0f / scale );
	growth = ( level.time - last_growth_time ) * ( ( level.time - last_growth_time ) * 16 );
	beams[3]->SetControllerScale( 0, growth );
	if ( !beam_owner ) {
		beams[4]->SetControllerScale( 0, scale * 0.666 );
	}
	if ( growth > 10 ) {
		last_growth_time = level.time;
	}

	if ( think_count <= 2 ) {
		think_count++;
		if ( think_count == 2 ) {
			ent = G_GetEntity( trace.entityNum );
			if ( ent && ( ( ent == world ) || !ent->takedamage || !ent->health ) ) {
				Animate *spark;

				spark = new Animate;
				spark->setModel( "fx_eyestaff_spark.tik" );
				spark->attach( beams[4]->entnum, gi.Tag_NumForName( beams[4]->edict->s.modelindex, "tag_end" ), qtrue, vec_zero );
				spark->PostEvent( EV_Remove, FRAMETIME * 2 );
			}
		}
	}
}

EyestaffBeam::EyestaffBeam() {
	int i;

	allow_deadtime = false;
	think_count = 0;
	charge_effect = NULL;
	for ( i = 0; i < 5; i++ ) {
		beams[i] = NULL;
	}
	beam_flags = 0;
	impact_effect = NULL;
	muzzle_effect = NULL;
	trail_effect = NULL;
	ignore_projectile = NULL;
	last_hit_ent = NULL;
	beam_owner = NULL;
	parent_ent = NULL;
	comet_target = NULL;
	beam_target = NULL;
}

Event EV_Eyebeam_CometAttack
	(
	"cometattack",
	EV_DEFAULT,
	NULL,
	NULL,
	"trace comet to random ceiling point, drop it on target"
	);

CLASS_DECLARATION( Weapon, Eyestaff, "eyestaff" ) {
	{ &EV_EyebeamAttack, &Eyestaff::EyestaffAttackEvent },
	{ &EV_EyebeamSkyAttack, &Eyestaff::EyestaffSkyAttackEvent },
	{ &EV_EyebeamStop, &Eyestaff::EyestaffAttackStop },
	{ &EV_EyebeamUpdate, &Eyestaff::EyestaffAttackUpdate },
	{ &EV_EyebeamBFG, &Eyestaff::EyestaffBFG },
	{ &EV_EyebeamSkyStop, &Eyestaff::EyestaffSkyAttackStop },
	{ NULL, NULL }
};

CLASS_DECLARATION( Event, EyestaffBeam, "eyestaffbeam" ) {
	{ &EV_Eyebeam_StopSecondaryFire, &EyestaffBeam::EyestaffSecondaryFireStopEvent },
	{ &EV_Eyebeam_SecondaryFire, &EyestaffBeam::EyestaffSecondaryFireEvent },
	{ &EV_Eyebeam_Fire, &EyestaffBeam::EyestaffFireEvent },
	{ &EV_Eyebeam_Stop, &EyestaffBeam::EyestaffStopEvent },
	{ &EV_Eyebeam_Startup, &EyestaffBeam::EyestaffStartThinking },
	{ &EV_Eyebeam_CometAttack, &EyestaffBeam::EyestaffCometAttack },
	{ NULL, NULL }
};
void EyestaffBeam::EyestaffStartThinking( Event *ev ) {
	flags |= FL_POSTTHINK;
	flags &= ~FL_THINK;
}

void EyestaffBeam::EyestaffSecondaryFireStopEvent( Event *ev ) {
}

void EyestaffBeam::Touch( Event *ev ) {
}


void EyestaffBeam::postattach( Player *player, int parent_entnum, int beam_tag, int emitter_tag, byte beam_type ) {
	Event *event;

	beam_flags = beam_type;
	parent_num = parent_entnum;
	beam_tagnum = beam_tag;
	emitter_tagnum = emitter_tag;
	fire_time = level.time;
	attach_time = level.time;
	last_growth_time = level.time;
	charge_start_time = level.time;
	flags |= FL_THINK;

	parent_ent = G_GetEntity( edict->s.parent );
	if ( parent_ent ) {
		origin_tagnum = emitter_tag;
		beam_owner = player;
		if ( beam_owner ) {
			charge_effect = new Animate;
			charge_effect->setModel( "fx_eyestaff_charge.tik" );
			charge_effect->attach( parent_num, emitter_tagnum, qtrue, vec_zero );
			if ( beam_flags & EYESTAFF_BEAM ) {
				PostEvent( EV_Eyebeam_Fire, 2.15f );
				PostEvent( EV_Eyebeam_Startup, 2.3f );
				event = new Event( EV_Anim );
				event->AddString( "idle" );
				charge_effect->PostEvent( event, 1.5f );
			}
		} else {
			charge_effect = new Animate;
			charge_effect->attach( parent_num, emitter_tagnum, qtrue, vec_zero );
			charge_effect->setModel( "fx_eyestaff_charge.tik" );
			if ( beam_flags & EYESTAFF_BEAM ) {
				EyestaffFireEvent( NULL );
				EyestaffStartThinking( NULL );
				event = new Event( EV_Anim );
				event->AddString( "splash" );
				charge_effect->PostEvent( event, level.fixedframetime );
			}
		}
	}
}
