//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Global header file for g_phys.cpp
//

#ifndef __G_PHYS_H__
#define __G_PHYS_H__

#include "g_local.h"
#include "entity.h"

typedef enum {
	STEPMOVE_OK,
	STEPMOVE_BLOCKED_BY_ENTITY,
	STEPMOVE_BLOCKED_BY_WORLD,
	STEPMOVE_BLOCKED_BY_WATER,
	STEPMOVE_BLOCKED_BY_FALL,
	STEPMOVE_BLOCKED_BY_DOOR,
	STEPMOVE_BLOCKED_BY_SLIME,
	STEPMOVE_BLOCKED_BY_LAVA,
	STEPMOVE_BLOCKED_BY_NOWATER,
	STEPMOVE_STUCK
} stepmoveresult_t;

// movetype values
typedef enum {
	MOVETYPE_NONE,       // never moves
	MOVETYPE_STATIONARY, // never moves but does collide agains push objects
	MOVETYPE_NOCLIP,     // origin and angles change with no interaction
	MOVETYPE_PUSH,       // no clip to world, push on box contact
	MOVETYPE_STOP,       // no clip to world, stops on box contact
	MOVETYPE_WALK,       // gravity
	MOVETYPE_STEP,       // gravity, special edge handling
	MOVETYPE_FLY,
	MOVETYPE_TOSS,       // gravity
	MOVETYPE_FLYMISSILE, // extra size to monsters
	MOVETYPE_BOUNCE,
	MOVETYPE_SLIDE,
	MOVETYPE_ROPE,
	MOVETYPE_GIB,
	MOVETYPE_VEHICLE,
	MOVETYPE_PENDULUM,
	MOVETYPE_BOB,
	MOVETYPE_BOUNCETOUCH,
	MOVETYPE_TUMBLE
} movetype_t;

void     G_RunEntity( Entity *ent );
void     G_Impact( Entity *e1, trace_t *trace );
qboolean G_PushMove( Entity *pusher, Vector move, Vector amove );
void     G_CheckWater( Entity *ent );

#endif /* g_phys.h */
