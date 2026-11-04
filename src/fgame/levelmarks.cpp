#include "levelmarks.h"
#include "decals.h"
#include "level.h"
#include "bg_public.h"

Event EV_Get_Width
	(
	"width",
	EV_DEFAULT,
	"f",
	"width",
	"Set the width of the decal."
	);

Event EV_Get_Orientation
	(
	"orientation",
	EV_DEFAULT,
	"s",
	"orientation",
	"Set the orientation of the decal."
	);

Event EV_Mark_DecalName
	(
	"decalname",
	EV_DEFAULT,
	"s",
	"decalname",
	"Sets the decal name for this Levelmark."
	);

Event EV_Mark_Setup
	(
	"setup",
	EV_HIDE,
	NULL,
	NULL,
	"Initializes the mark."
	);

void Levelmarks::GetWidth( Event *ev ) {
	mark_width = ev->GetFloat( 1 );
}

void Levelmarks::GetOrientation( Event *ev ) {
	mark_orientation = ev->GetString( 1 );
}

void Levelmarks::GetDecalName( Event *ev ) {
	mark_shader = ev->GetString( 1 );
}

Levelmarks::Levelmarks() {
	mark_width = 0;
	if ( spawnflags & 1 ) {
		mark_orientation = "random";
	} else {
		mark_orientation = "90";
	}
	PostEvent( EV_Mark_Setup, FRAMETIME + 1.4 );
}

void Levelmarks::MarkSetup( Event *ev ) {
	Vector  end;
	Vector  forward;
	trace_t trace;
	Decal  *decal;

	AngleVectors( angles, forward, NULL, NULL );
	end = origin + forward * 64;

	trace = G_Trace( origin, vec_zero, vec_zero, end, this, MASK_SHOT, qfalse, "Levelmarks" );
	if ( trace.allsolid ) {
		gi.DPrintf( "Levelmarks: trace allsolid\n" );
	}

	decal = new Decal;
	decal->setShader( mark_shader );
	decal->setOrigin( trace.endpos );
	decal->setDirection( trace.plane.normal );
	decal->setOrientation( mark_orientation );
	if ( mark_width == 0 ) {
		decal->setRadius( 32 );
	} else {
		decal->setRadius( mark_width * 0.5 );
	}
	decal->edict->s.attach_use_angles = qtrue;
}

CLASS_DECLARATION( Entity, Levelmarks, "func_decal" ) {
	{ &EV_Get_Width, &Levelmarks::GetWidth },
	{ &EV_Get_Orientation, &Levelmarks::GetOrientation },
	{ &EV_Mark_Setup, &Levelmarks::MarkSetup },
	{ &EV_Mark_DecalName, &Levelmarks::GetDecalName },
	{ NULL, NULL }
};
