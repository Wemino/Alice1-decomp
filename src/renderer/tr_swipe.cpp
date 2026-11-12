#include "tr_local.h"

#define MAX_SWIPES			64

static rendswipe_t swipes[MAX_SWIPES];
static rendswipe_t *currentswipe;
static int         lastswipeframe;
static int         numswipes;

void RE_SwipeBegin( float thistime, float life, qhandle_t shader ) {
	rendswipe_t *swipe;

	if ( tr.frameCount != lastswipeframe ) {
		numswipes = 0;
	}

	if ( numswipes >= MAX_SWIPES ) {
		currentswipe = NULL;
		return;
	}

	swipe = &swipes[numswipes++];
	currentswipe = swipe;
	swipe->surfaceType = SF_SWIPE;
	swipe->life = life;
	swipe->thistime = thistime;
	swipe->numpoints = 0;
	swipe->lastTime = 0;
	swipe->shader = shader;

	if ( ( shader < 0 ) && ( life != 0 ) ) {
		ri.Printf( PRINT_DEVELOPER, "RE_SwipeBegin: Invalid shader handle\n" );
	}

	lastswipeframe = tr.frameCount;
}

void RE_SwipePoint( vec3_t point1, vec3_t point2, float time ) {
	rendswipe_t   *swipe;
	rswipepoint_t *point;

	swipe = currentswipe;
	if ( !swipe || swipe->numpoints >= MAX_SWIPE_POINTS ) {
		return;
	}

	point = &swipe->points[swipe->numpoints];
	VectorCopy( point1, point->points[0] );
	VectorCopy( point2, point->points[1] );
	point->time = time;
	swipe->numpoints++;
}

void RE_SwipeEnd( void ) {
}

void R_AddSwipeSurfaces( void ) {
	int          i;
	rendswipe_t *swipe;
	int          timedelta;
	shader_t    *shader;

	if ( tr.frameCount != lastswipeframe ) {
		numswipes = 0;
		return;
	}

	if ( !numswipes ) {
		return;
	}

	tr.currentEntityNum = ENTITYNUM_WORLD;
	tr.shiftedEntityNum = tr.currentEntityNum << QSORT_ENTITYNUM_SHIFT;

	for ( i = 0, swipe = swipes; i < numswipes; i++, swipe++ ) {
		timedelta = 0;
		if ( !swipe->numpoints ) {
			continue;
		}

		if ( swipe->lastTime ) {
			timedelta = tr.refdef.time - swipe->lastTime;
		}
		swipe->lastTime = tr.refdef.time;

		if ( timedelta ) {
			swipe->thistime += timedelta;
		}

		shader = R_GetShaderByHandle( swipe->shader );
		R_AddDrawSurf( (surfaceType_t *)swipe, shader, 0, 0 );
	}
}

void RB_DrawSwipeSurface( rendswipe_t *pswipe ) {
	int   i;
	float oolife;
	float alpha;
	float f;

	if ( !pswipe ) {
		return;
	}

	USES_CLAMP_ZERO;

	oolife = 1.0f / pswipe->life;

	RB_CheckOverflow( pswipe->numpoints * 2, pswipe->numpoints * 6 );
	RB_StreamBeginDrawSurf();

	for ( i = 0; i < pswipe->numpoints; i++ ) {
		alpha = 1.0f - ( pswipe->thistime - pswipe->points[i].time ) * oolife;
		if ( !( alpha <= 0 ) && !( pswipe->thistime < pswipe->points[i].time ) ) {
			SetHighest( float, alpha, 1.0f );
			RB_Color4f( alpha, alpha, alpha, alpha );
			f = (float)i / pswipe->numpoints;
			RB_Texcoord2f( f, 1.0f );
			RB_Vertex3fv( pswipe->points[i].points[0] );
			RB_Texcoord2f( f, 0.0f );
			RB_Vertex3fv( pswipe->points[i].points[1] );
		} else if ( i == pswipe->numpoints - 1 ) {
			pswipe->numpoints = 0;
		}
	}

	RB_StreamEndDrawSurf();
}
