#include "q_shared.h"

typedef struct {
	char	*name;
	int		clearSolid, surfaceFlags, contents;
} infoParm_t;

infoParm_t	infoParms[] = {
	{"water",		1,	0,	CONTENTS_WATER },
	{"slime",		1,	0,	CONTENTS_SLIME },		// mildly damaging
	{"lava",		1,	0,	CONTENTS_LAVA },		// very damaging
	{"playerclip",	1,	0,	CONTENTS_PLAYERCLIP },
	{"monsterclip",	1,	0,	CONTENTS_MONSTERCLIP },
	{"cameraclip",	1,	0,	CONTENTS_CAMERACLIP },
	{"weaponclip",	1,	0,	CONTENTS_WEAPONCLIP },
	{"nodrop",		1,	0,	CONTENTS_NODROP },		// don't drop items or leave bodies (death fog, lava, etc)
	{"nonsolid",	1,	SURF_NONSOLID,	0 },						// clears the solid flag
	{"origin",		1,	0,	CONTENTS_ORIGIN },		// center of rotating brushes
	{"trans",		0,	0,	CONTENTS_TRANSLUCENT },	// don't eat contained surfaces
	{"detail",		0,	0,	CONTENTS_DETAIL },		// don't include in structural bsp
	{"structural",	0,	0,	CONTENTS_STRUCTURAL },	// force into structural bsp even if trnas
	{"areaportal",	1,	0,	CONTENTS_AREAPORTAL },	// divides areas
	{"fog",		1,	0,	CONTENTS_FOG },			// carves surfaces entering
	{"sky",		0,	SURF_SKY,	0 },		// emit light from an environment map
	{"alphashadow",	0,	SURF_ALPHASHADOW,	0 },		// test light on a per-pixel basis
	{"slick",		0,	SURF_SLICK,	0 },
	{"noimpact",	0,	SURF_NOIMPACT,	0 },		// don't make impact explosions or marks
	{"nomarks",	0,	SURF_NOMARKS,	0 },		// don't make impact marks, but still explode
	{"ladder",		0,	SURF_LADDER,	0 },
	{"nodamage",	0,	SURF_NODAMAGE,	0 },
	{"nosteps",	0,	SURF_NOSTEPS,	0 },
	{"wood",		0,	SURF_TYPE_WOOD,	0 },
	{"metal",		0,	SURF_TYPE_METAL,	0 },
	{"rock",		0,	SURF_TYPE_ROCK,	0 },
	{"dirt",		0,	SURF_TYPE_DIRT,	0 },
	{"grill",		0,	SURF_TYPE_GRILL,	0 },
	{"organic",	0,	SURF_TYPE_ORGANIC,	0 },
	{"squishy",	0,	SURF_TYPE_SQUISHY,	0 },
	{"slide",		0,	SURF_SLIDE,	0 },
	{"nodraw",		0,	SURF_NODRAW,	0 },	// don't generate a drawsurface (or a lightmap)
	{"castshadow",	0,	SURF_CASTSHADOW,	0 },
	{"nolightmap",	0,	SURF_NOLIGHTMAP,	0 },	// don't generate a lightmap
	{"nodlight",	0,	SURF_NODLIGHT,	0 },		// don't ever add dynamic lights
	{"hint",		0,	SURF_HINT,	0 },		// use as a primary splitter
};

/*
===============
ParseSurfaceParm

surfaceparm <name>
===============
*/
void ParseSurfaceParm( char *token, int *flags, int *contents ) {
	int	numInfoParms = sizeof(infoParms) / sizeof(infoParms[0]);
	int	i;

	for ( i = 0 ; i < numInfoParms ; i++ ) {
		if ( !Q_stricmp( token, infoParms[i].name ) ) {
			*flags |= infoParms[i].surfaceFlags;
			*contents |= infoParms[i].contents;
			if ( infoParms[i].clearSolid ) {
				*contents &= ~CONTENTS_SOLID;
			}
			return;
		}
	}
}
