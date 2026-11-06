//-----------------------------------------------------------------------------
//
// Copyright (C) 1998 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// Some tools used to drawing 2d stuff

#include "cg_local.h"

/*
================
CG_AdjustFrom640

Adjusted for resolution and screen aspect ratio
================
*/
void CG_AdjustFrom640( float *x, float *y, float *w, float *h ) {
#if 0
	// adjust for wide screens
	if ( cgs.glconfig.vidWidth * 480 > cgs.glconfig.vidHeight * 640 ) {
		*x += 0.5 * ( cgs.glconfig.vidWidth - ( cgs.glconfig.vidHeight * 640 / 480 ) );
	}
#endif
	// scale for screen sizes
	*x *= cgs.screenXScale;
	*y *= cgs.screenYScale;
	*w *= cgs.screenXScale;
	*h *= cgs.screenYScale;
}

/*
=============
CG_TileClearBox

This repeats a 64*64 tile graphic to fill the screen around a sized down
refresh window.
=============
*/
void CG_TileClearBox( int x, int y, int w, int h, qhandle_t hShader ) {
	float s1, t1, s2, t2;

	s1 = x / 64.0;
	t1 = y / 64.0;
	s2 = ( x + w ) / 64.0;
	t2 = ( y + h ) / 64.0;
	cgi.R_DrawStretchPic( x, y, w, h, s1, t1, s2, t2, hShader );
}


/*
==============
CG_TileClear

Clear around a sized down screen
==============
*/
void CG_TileClear( void ) {
	int top, bottom, left, right;
	int w, h;

	w = cgs.glconfig.vidWidth;
	h = cgs.glconfig.vidHeight;

	if ( cg.refdef.x == 0 && cg.refdef.y == 0 &&
		cg.refdef.width == w && cg.refdef.height == h ) {
		return; // full screen rendering
	}

	top = cg.refdef.y;
	bottom = top + cg.refdef.height - 1;
	left = cg.refdef.x;
	right = left + cg.refdef.width - 1;

	// clear above view screen
	CG_TileClearBox( 0, 0, w, top, cgs.media.backTileShader );

	// clear below view screen
	CG_TileClearBox( 0, bottom, w, h - bottom, cgs.media.backTileShader );

	// clear left of view screen
	CG_TileClearBox( 0, top, left, bottom - top + 1, cgs.media.backTileShader );

	// clear right of view screen
	CG_TileClearBox( right, top, w - right, bottom - top + 1, cgs.media.backTileShader );
}

/*
==============
CG_DrawIcons
==============
*/
void CG_DrawIcons( void ) {
	qhandle_t handle;
	float     x, y, w, h;
	float     xscale, yscale;

	if ( paused->integer ) {
		handle = cgs.media.pausedShader;
	} else {
		return;
	}

	xscale = cgs.glconfig.vidWidth / 640.0;
	yscale = cgs.glconfig.vidHeight / 480.0;
	if ( cgs.glconfig.wideScreen ) {
		xscale = yscale;
	}
	w = ( cgi.R_GetShaderWidth( handle ) / 2 ) * xscale;
	h = ( cgi.R_GetShaderHeight( handle ) / 2 ) * yscale;
	x = ( cgs.glconfig.vidWidth / 2 ) - ( w * 0.5 );
	y = yscale * 15;

	cgi.R_SetColor( colorWhite );
	cgi.R_DrawStretchPic( x, y, w, h, 0, 0, 1, 1, handle );
}

/*
==============
CG_Draw2D
==============
*/
void CG_Draw2D( void ) {
	CG_DrawIcons();
}
