//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Classes for creating and controlling lights.
//

#include "g_local.h"
#include "light.h"

Event EV_Light_SetColor
	(
	"color",
	EV_DEFAULT,
	NULL,
	NULL,
	""
	);

Event EV_Light_SetFalloff
	(
	"falloff",
	EV_HIDE,
	NULL,
	NULL,
	""
	);

Event EV_Light_SetRadius
	(
	"falloff",
	EV_HIDE,
	NULL,
	NULL,
	""
	);

Event EV_Light_SpotDir
	(
	"spot_dir",
	EV_HIDE,
	NULL,
	NULL,
	""
	);

Event EV_Light_SpotRadiusByDistance
	(
	"spot_radiusbydistance",
	EV_HIDE,
	NULL,
	NULL,
	""
	);

Event EV_Light_NoEntityLight
	(
	"no_entity_light",
	EV_HIDE,
	NULL,
	NULL,
	""
	);

Event EV_Light_EntityTrace
	(
	"entity_trace",
	EV_HIDE,
	NULL,
	NULL,
	""
	);

Event EV_Light_SpotAngle
	(
	"spot_angle",
	EV_HIDE,
	NULL,
	NULL,
	""
	);

CLASS_DECLARATION( Entity, Light, "light" ) {
	{ NULL, NULL }
};
Light::Light() {
	PostEvent( EV_Remove, 0 );
}

