// tr_light.c

#include "tr_local.h"

/*
===============
R_TransformDlights

Transforms the origins of an array of dlights.
Used by both the front end (for DlightBmodel) and
the back end (before doing the lighting calculation)
===============
*/
void R_TransformDlights( int count, dlight_t *dl, orientationr_t *or) {
	int		i;
	vec3_t	temp;

	for ( i = 0 ; i < count ; i++, dl++ ) {
		VectorSubtract( dl->origin, or->origin, temp );
		dl->transformed[0] = DotProduct( temp, or->axis[0] );
		dl->transformed[1] = DotProduct( temp, or->axis[1] );
		dl->transformed[2] = DotProduct( temp, or->axis[2] );
	}
}

/*
=============
R_DlightBmodel

Determine which dynamic lights may effect this bmodel
=============
*/
int R_DlightBmodel( bmodel_t *bmodel ) {
	int			i, j;
	dlight_t	*dl;
	int			mask;
	msurface_t	*surf;

	// transform all the lights
	R_TransformDlights( tr.refdef.num_dlights, tr.refdef.dlights, &tr.or );

	mask = 0;
	for ( i=0 ; i<tr.refdef.num_dlights ; i++ ) {
		dl = &tr.refdef.dlights[i];

		if ( dl->type & onlylightents ) {
			continue;
		}

		// see if the point is close enough to the bounds to matter
		for ( j = 0 ; j < 3 ; j++ ) {
			if ( dl->transformed[j] - bmodel->bounds[1][j] > dl->radius ) {
				break;
			}
			if ( bmodel->bounds[0][j] - dl->transformed[j] > dl->radius ) {
				break;
			}
		}
		if ( j < 3 ) {
			continue;
		}

		// we need to check this light
		mask |= 1 << i;
	}

	tr.currentEntity->needDlights = (mask != 0);

	// set the dlight bits in all the surfaces
	for ( i = 0 ; i < bmodel->numSurfaces ; i++ ) {
		surf = bmodel->firstSurface + i;

		if ( *surf->data == SF_FACE ) {
			((srfSurfaceFace_t *)surf->data)->dlightBits[ tr.smpFrame ] = mask;
		} else if ( *surf->data == SF_GRID ) {
			((srfGridMesh_t *)surf->data)->dlightBits[ tr.smpFrame ] = mask;
		} else if ( *surf->data == SF_TRIANGLES ) {
			((srfTriangles_t *)surf->data)->dlightBits[ tr.smpFrame ] = mask;
		}
	}

	return mask;
}


/*
=============================================================================

LIGHT SAMPLING

=============================================================================
*/

/*
=================
R_SetupEntityLightingGrid

=================
*/
static void R_SetupEntityLightingGrid( trRefEntity_t *ent, vec3_t lightOrigin ) {
	int		pos[3];
	int		i, j;
	byte	*gridData;
	float	frac[3];
	int		gridStep[3];
	vec3_t	direction;
	float	totalFactor;

	VectorSubtract( lightOrigin, tr.world->lightGridOrigin, lightOrigin );
	for ( i = 0 ; i < 3 ; i++ ) {
		float	v;

		v = lightOrigin[i]*tr.world->lightGridInverseSize[i];
		pos[i] = floor( v );
		frac[i] = v - pos[i];
		if ( pos[i] < 0 ) {
			pos[i] = 0;
			frac[i] = 0;
		} else if ( pos[i] >= tr.world->lightGridBounds[i] - 1 ) {
			pos[i] = tr.world->lightGridBounds[i] - 1;
			frac[i] = 0;
		}
	}

	VectorClear( ent->ambientLight );
	VectorClear( ent->directedLight );
	VectorClear( direction );

	// trilerp the light value
	gridStep[0] = 8;
	gridStep[1] = 8 * tr.world->lightGridBounds[0];
	gridStep[2] = 8 * tr.world->lightGridBounds[0] * tr.world->lightGridBounds[1];
	gridData = tr.world->lightGridData + pos[0] * gridStep[0]
		+ pos[1] * gridStep[1] + pos[2] * gridStep[2];

	totalFactor = 0;
	for ( i = 0 ; i < 8 ; i++ ) {
		float	factor;
		byte	*data;
		int		lat, lng;
		vec3_t	normal;

		factor = 1.0;
		data = gridData;
		for ( j = 0 ; j < 3 ; j++ ) {
			if ( i & (1<<j) ) {
				factor *= frac[j];
				data += gridStep[j];
			} else {
				factor *= (1.0f - frac[j]);
			}
		}

		if ( !factor ) {
			continue;
		}

		if ( !(data[0]+data[1]+data[2]) ) {
			continue;	// ignore samples in walls
		}
		totalFactor += factor;
		ent->ambientLight[0] += factor * data[0];
		ent->ambientLight[1] += factor * data[1];
		ent->ambientLight[2] += factor * data[2];

		ent->directedLight[0] += factor * data[3];
		ent->directedLight[1] += factor * data[4];
		ent->directedLight[2] += factor * data[5];
		lat = data[7];
		lng = data[6];
		lat *= (FUNCTABLE_SIZE/256);
		lng *= (FUNCTABLE_SIZE/256);

		// decode X as cos( lat ) * sin( long )
		// decode Y as sin( lat ) * sin( long )
		// decode Z as cos( long )

		normal[0] = tr.sinTable[(lat+(FUNCTABLE_SIZE/4))&FUNCTABLE_MASK] * tr.sinTable[lng];
		normal[1] = tr.sinTable[lat] * tr.sinTable[lng];
		normal[2] = tr.sinTable[(lng+(FUNCTABLE_SIZE/4))&FUNCTABLE_MASK];

		VectorMA( direction, factor, normal, direction );
	}

	if ( totalFactor == 0 ) {
		int		x, y, z;
		byte	*data;
		float	d, nearestDist;
		vec3_t	point, dir, nearest;

		nearestDist = -1;
		for ( z = pos[2] - 2 ; z <= pos[2] + 3 ; z++ ) {
			for ( y = pos[1] - 2 ; y <= pos[1] + 3 ; y++ ) {
				for ( x = pos[0] - 2 ; x <= pos[0] + 3 ; x++ ) {
					if ( x < 0 || y < 0 || z < 0 || x >= tr.world->lightGridBounds[0]
						|| y >= tr.world->lightGridBounds[1] || z >= tr.world->lightGridBounds[2] ) {
						continue;
					}
					data = tr.world->lightGridData + x * gridStep[0] + y * gridStep[1] + z * gridStep[2];
					if ( !(data[0]+data[1]+data[2]) ) {
						continue;
					}
					point[0] = x * tr.world->lightGridSize[0];
					point[1] = y * tr.world->lightGridSize[1];
					point[2] = z * tr.world->lightGridSize[2];
					VectorSubtract( point, lightOrigin, dir );
					d = DotProduct( dir, dir );
					if ( nearestDist < 0 || d < nearestDist ) {
						nearestDist = d;
						VectorAdd( point, tr.world->lightGridOrigin, nearest );
					}
				}
			}
		}
		if ( nearestDist >= 0 ) {
			R_SetupEntityLightingGrid( ent, nearest );
			return;
		}
	}

	if ( totalFactor > 0 && totalFactor < 0.99 ) {
		totalFactor = 1.0f / totalFactor;
		VectorScale( ent->ambientLight, totalFactor, ent->ambientLight );
		VectorScale( ent->directedLight, totalFactor, ent->directedLight );
	}

	VectorScale( ent->ambientLight, r_ambientScale->value, ent->ambientLight );
	VectorScale( ent->directedLight, r_directedScale->value, ent->directedLight );

	VectorNormalize2( direction, ent->lightDir );
}


/*
===============
LogLight
===============
*/
static void LogLight( trRefEntity_t *ent ) {
	int	max1, max2;

	if ( !(ent->e.renderfx & RF_FIRST_PERSON ) ) {
		return;
	}

	max1 = ent->ambientLight[0];
	if ( ent->ambientLight[1] > max1 ) {
		max1 = ent->ambientLight[1];
	} else if ( ent->ambientLight[2] > max1 ) {
		max1 = ent->ambientLight[2];
	}

	max2 = ent->directedLight[0];
	if ( ent->directedLight[1] > max2 ) {
		max2 = ent->directedLight[1];
	} else if ( ent->directedLight[2] > max2 ) {
		max2 = ent->directedLight[2];
	}

	ri.Printf( PRINT_ALL, "amb:%i  dir:%i\n", max1, max2 );
}

/*
=================
R_SetupEntityLighting

Calculates all the lighting values that will be used
by the Calc_* functions
=================
*/
void R_SetupEntityLighting( const trRefdef_t *refdef, trRefEntity_t *ent, vec3_t lightOrigin ) {
	int				i;
	dlight_t		*dl;
	vec3_t			dir;
	float			d;
	vec3_t			lightDir;
	float			scale;
	float			power;

	// lighting calculations
	if ( ent->lightingCalculated ) {
		return;
	}
	ent->lightingCalculated = qtrue;

	// if NOWORLDMODEL, only use dynamic lights (menu system, etc)
	if ( !(refdef->rdflags & RDF_NOWORLDMODEL )
		&& tr.world->lightGridData && !( ent->e.renderfx & RF_FULLBRIGHT ) ) {
		R_SetupEntityLightingGrid( ent, lightOrigin );
	} else if ( refdef->rdflags & RDF_NOWORLDMODEL ) {
		ent->ambientLight[0] = ent->ambientLight[1] =
			ent->ambientLight[2] = 0;
		ent->directedLight[0] = ent->directedLight[1] =
			ent->directedLight[2] = 0;
	} else {
		ent->ambientLight[0] = ent->ambientLight[1] =
			ent->ambientLight[2] = tr.identityLight * 150.0;
		ent->directedLight[0] = ent->directedLight[1] =
			ent->directedLight[2] = tr.identityLight * 150.0;
	}

	// bonus items and view weapons have a fixed minimum add
	if ( ent->e.renderfx & RF_MINLIGHT ) {
		// give everything a minimum light add
		ent->ambientLight[0] += tr.identityLight * 32.0;
		ent->ambientLight[1] += tr.identityLight * 32.0;
		ent->ambientLight[2] += tr.identityLight * 32.0;
	}

	//
	// modify the light by dynamic lights
	//
	d = VectorLength( ent->directedLight );
	VectorScale( ent->lightDir, d, lightDir );

	ent->numLights = 0;
	for ( i = 0 ; i < refdef->num_dlights ; i++ ) {
		dl = &refdef->dlights[i];
		VectorSubtract( dl->origin, lightOrigin, dir );
		d = VectorLength( dir );
		if ( d > dl->radius ) {
			continue;
		}

		power = dl->radius * 30000.0 / ( d * d );

		VectorMA( ent->directedLight, power, dl->color, ent->directedLight );

		if ( refdef->rdflags & RDF_NOWORLDMODEL ) {
			if ( !i ) {
				VectorCopy( dir, ent->lightDir );
				VectorCopy( dir, lightDir );
			}
			if ( ent->numLights < 8 ) {
				VectorNormalize( dir );
				VectorCopy( dir, ent->lightDirs[ i ] );
				VectorScale( dl->color, power, ent->lightColors[ i ] );
				ent->numLights++;
			}
		}
	}

	if ( ent->directedLight[0] > 255.0 || ent->directedLight[1] > 255.0 || ent->directedLight[2] > 255.0 ) {
		scale = ent->directedLight[0];
		if ( ent->directedLight[1] > scale ) {
			scale = ent->directedLight[1];
		}
		if ( ent->directedLight[2] > scale ) {
			scale = ent->directedLight[2];
		}
		scale = 255.0 / scale;
		VectorScale( ent->directedLight, scale, ent->directedLight );
		VectorScale( ent->ambientLight, scale, ent->ambientLight );
	}

	if ( ent->e.renderfx & RF_LIGHTOFFSET ) {
		ent->ambientLight[0] += ent->e.shaderRGBA[0];
		ent->ambientLight[1] += ent->e.shaderRGBA[1];
		ent->ambientLight[2] += ent->e.shaderRGBA[2];
	}

	// clamp ambient
	for ( i = 0 ; i < 3 ; i++ ) {
		if ( ent->ambientLight[i] > tr.identityLightByte ) {
			ent->ambientLight[i] = tr.identityLightByte;
		}
	}

	if ( r_debugLight->integer ) {
		LogLight( ent );
	}

	// save out the byte packet version
	((byte *)&ent->ambientLightInt)[0] = myftol( ent->ambientLight[0] );
	((byte *)&ent->ambientLightInt)[1] = myftol( ent->ambientLight[1] );
	((byte *)&ent->ambientLightInt)[2] = myftol( ent->ambientLight[2] );
	((byte *)&ent->ambientLightInt)[3] = 0xff;

	// transform the direction to local space
	VectorNormalize( lightDir );
	ent->lightDir[0] = DotProduct( lightDir, ent->e.axis[0] );
	ent->lightDir[1] = DotProduct( lightDir, ent->e.axis[1] );
	ent->lightDir[2] = DotProduct( lightDir, ent->e.axis[2] );
}
