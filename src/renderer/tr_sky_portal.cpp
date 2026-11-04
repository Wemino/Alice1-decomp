#include <math.h>

#include "tr_local.h"

void R_Sky_Init( void ) {
	tr.skyRendering = 0;
	tr.numSkySurfs = 0;
}

void R_Sky_Reset( void ) {
	if ( tr.skyRendering ) {
		return;
	}

	tr.currentLeaf = NULL;
	tr.numSkySurfs = 0;
	tr.skyMins[0] = MAX_MAP_BOUNDS;
	tr.skyMins[1] = MAX_MAP_BOUNDS;
	tr.skyMins[2] = MAX_MAP_BOUNDS;
	tr.skyMaxs[0] = -MAX_MAP_BOUNDS;
	tr.skyMaxs[1] = -MAX_MAP_BOUNDS;
	tr.skyMaxs[2] = -MAX_MAP_BOUNDS;
}

void R_Sky_AddSurf( msurface_t *surf ) {
	static int last_sky_warning;
	float      v;

	if ( tr.skyRendering ) {
		if ( tr.refdef.time - 1000 > last_sky_warning ) {
			ri.Printf( PRINT_WARNING, "WARNING: sky being drawn in a sky portal!  Bad!  Bad!\n" );
			last_sky_warning = tr.refdef.time;
		}
		return;
	}

	if ( tr.numSkySurfs < 32 ) {
		tr.skySurfs[tr.numSkySurfs++] = surf;
	}

	if ( tr.currentLeaf ) {
		v = ( tr.skyMins[0] < tr.currentLeaf->mins[0] ) ? tr.skyMins[0] : tr.currentLeaf->mins[0];
		tr.skyMins[0] = v;
		v = ( tr.skyMaxs[0] > tr.currentLeaf->maxs[0] ) ? tr.skyMaxs[0] : tr.currentLeaf->maxs[0];
		tr.skyMaxs[0] = v;
		v = ( tr.skyMins[1] < tr.currentLeaf->mins[1] ) ? tr.skyMins[1] : tr.currentLeaf->mins[1];
		tr.skyMins[1] = v;
		v = ( tr.skyMaxs[1] > tr.currentLeaf->maxs[1] ) ? tr.skyMaxs[1] : tr.currentLeaf->maxs[1];
		tr.skyMaxs[1] = v;
		v = ( tr.skyMins[2] < tr.currentLeaf->mins[2] ) ? tr.skyMins[2] : tr.currentLeaf->mins[2];
		tr.skyMins[2] = v;
		v = ( tr.skyMaxs[2] > tr.currentLeaf->maxs[2] ) ? tr.skyMaxs[2] : tr.currentLeaf->maxs[2];
		tr.skyMaxs[2] = v;
	}
}

void R_Sky_ChangeFrustum( void ) {
	int       i, j, k, l;
	vec3_t    bounds[2];
	vec3_t    origin;
	cplane_t  abouts[4];
	cplane_t  out;
	vec3_t    point;
	float     distFromFrustum, e;
	float     angle;
	float     leastfov;
	cplane_t *frustum;

	VectorCopy( tr.skyMins, bounds[0] );
	VectorCopy( tr.skyMaxs, bounds[1] );
	VectorCopy( tr.viewParms.or.origin, origin );

	VectorCopy( tr.viewParms.or.axis[2], abouts[0].normal );
	VectorScale( tr.viewParms.or.axis[2], -1, abouts[1].normal );
	VectorCopy( tr.viewParms.or.axis[1], abouts[2].normal );
	VectorScale( tr.viewParms.or.axis[1], -1, abouts[3].normal );

	frustum = tr.viewParms.frustum;
	for ( i = 0; i < 4; i++, frustum++ ) {
		leastfov = 99999;
		abouts[i].dist = DotProduct( abouts[i].normal, tr.viewParms.or.origin );
		CrossProduct( frustum->normal, abouts[i].normal, out.normal );
		out.dist = DotProduct( tr.viewParms.or.origin, out.normal );
		for ( j = 0; j < 8; j++ ) {
			for ( k = 0; k < 3; k++ ) {
				point[k] = bounds[( j & ( 1 << k ) ) >> k][k];
			}

			for ( l = 0; l < 3; l++ ) {
				point[l] -= origin[l];
			}

			distFromFrustum = DotProduct( frustum->normal, point );
			if ( distFromFrustum <= 0 ) {
				break;
			}

			e = DotProduct( point, out.normal );
			angle = atan2( e, distFromFrustum );
			if ( angle < 0 ) {
				continue;
			}

			angle = angle * 180 / M_PI;
			if ( angle < leastfov ) {
				leastfov = angle;
			}
		}

		if ( ( leastfov > 0 ) && ( leastfov < 180 ) ) {
			RotatePointAroundVector( frustum->normal, abouts[i].normal, frustum->normal, leastfov );
			VectorNormalize( frustum->normal );
			frustum->type = PLANE_NON_AXIAL;
			frustum->dist = DotProduct( frustum->normal, origin );
			SetPlaneSignbits( frustum );
		}
	}
}

void R_Sky_Render( void ) {
	viewParms_t oldParms;
	viewParms_t newParms;
	float       tempAxis[3][3];
	int         i;
	char       *s;

	if ( !tr.numSkySurfs || !tr.refdef.sky_portal || tr.skyPortalRendered ) {
		return;
	}

	if ( tr.skyRendering ) {
		ri.Printf( PRINT_WARNING, "WARNING: Recursive skies found!  Make that not happen!\n" );
		return;
	}

	for ( i = 0; i < tr.numSkySurfs; i++ ) {
		if ( !SurfIsOffscreen( tr.skySurfs[i]->data, tr.skySurfs[i]->shader, ENTITYNUM_WORLD ) ) {
			break;
		}
	}

	if ( i == tr.numSkySurfs ) {
		return;
	}

	tr.skyPortalRendered = qtrue;

	oldParms = tr.viewParms;
	newParms = tr.viewParms;

	if ( r_skyportal->integer ) {
		s = r_skyportal_origin->string;
		if ( sscanf( s, "%f %f %f", &newParms.or.origin[0], &newParms.or.origin[1], &newParms.or.origin[2] ) != 3 ) {
			ri.Printf( PRINT_WARNING, "WARNING: Invalid sky portal origin: %s\n", r_skyportal_origin->string );
			return;
		}
	} else {
		VectorCopy( tr.refdef.sky_origin, newParms.or.origin );
		MatrixMultiply( newParms.or.axis, tr.refdef.sky_axis, tempAxis );
		memcpy( newParms.or.axis, tempAxis, sizeof( tempAxis ) );
	}

	tr.skyRendering = qtrue;
	VectorCopy( newParms.or.origin, newParms.pvsOrigin );
	if ( R_PointInLeaf( newParms.pvsOrigin ) ) {
		R_RenderView( &newParms );
	}

	tr.viewParms = oldParms;
	tr.skyRendering = qfalse;
	tr.numSkySurfs = 0;

	R_RotateForViewer();
	R_SetupFrustum();
}
