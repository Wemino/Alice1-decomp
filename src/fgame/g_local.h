//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// local definitions for game module
//

#ifndef __G_LOCAL_H__
#define __G_LOCAL_H__

#include "q_shared.h"
#include "vector.h"
#include "g_main.h"

// the "gameversion" client command will print this plus compile date
#define	GAMEVERSION	"fakk2"

// times for posting events
// Even though negative times technically don't make sense, the effect is to
// sort events that take place at the start of a map so that they are executed
// in the proper order.  For example, spawnargs must occur before any script
// commands take place, while unused entities must be removed before the spawnargs
// are parsed.

#define  EV_REMOVE            -11    // remove any unused entities before spawnargs are parsed
#define  EV_SPAWNARG          -10    // for spawn args passed in by the bsp file
#define  EV_LINKDOORS         -9     // for finding out which doors are linked together
#define  EV_LINKBEAMS         -9     // for finding out the endpoints of beams
#define  EV_SETUP_ROPEPIECE   -8
#define  EV_SETUP_ROPEBASE    -7
#define  EV_PROCESS_INIT      -6

#define  EV_POSTSPAWN         -1     // for any processing that must occur after all objects are spawned

#define SOUND_RADIUS          1500    // Sound travel distance for AI

#endif // __G_LOCAL_H__
