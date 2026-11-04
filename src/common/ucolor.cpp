#include "ucolor.h"

UColor UWhite( 1, 1, 1, 1 );
UColor UBlack( 0, 0, 0, 1 );
UColor ULightGrey( 0.875f, 0.875f, 0.875f, 1 );
UColor UGrey( 0.75f, 0.75f, 0.75f, 1 );
UColor UDarkGrey( 0.5f, 0.5f, 0.5f, 1 );
UColor URed( 1, 0, 0, 1 );
UColor UGreen( 0.3f, 0.8f, 0, 1 );
UColor UBlue( 0, 0, 1, 1 );
UColor UYellow( 1, 1, 0, 1 );
UColor UClear( 0, 0, 0, 0 );

UColor::UColor( UColorHSV hsv ) {
	float h, f, p, q, t;
	int   i;

	a = hsv.a;

	if ( fabs( hsv.s ) <= 0.035f ) {
		r = hsv.v;
		g = hsv.v;
		b = hsv.v;
		return;
	}

	h = hsv.h == 360.0f ? 0 : hsv.h;
	h /= 60.0f;

	i = (int)h;
	f = h - i;
	p = ( 1.0f - hsv.s ) * hsv.v;
	q = ( 1.0f - hsv.s * f ) * hsv.v;
	t = ( 1.0f - hsv.s * ( 1.0f - f ) ) * hsv.v;

	switch ( i ) {
	case 0:
		r = hsv.v;
		g = t;
		b = p;
		break;
	case 1:
		r = q;
		g = hsv.v;
		b = p;
		break;
	case 2:
		r = p;
		g = hsv.v;
		b = t;
		break;
	case 3:
		r = p;
		g = q;
		b = hsv.v;
		break;
	case 4:
		r = t;
		g = p;
		b = hsv.v;
		break;
	case 5:
		r = hsv.v;
		g = p;
		b = q;
		break;
	}
}

UColorHSV::UColorHSV( UColor color ) {
	float max, min, delta;

	a = color.a;

	max = color.r > color.g ? ( color.r > color.b ? color.r : color.b ) : ( color.g > color.b ? color.g : color.b );
	min = color.r < color.g ? ( color.r < color.b ? color.r : color.b ) : ( color.g < color.b ? color.g : color.b );

	v = max;

	if ( max != 0 ) {
		s = ( max - min ) / max;
	} else {
		s = 0;
	}

	if ( fabs( s ) <= 0.035f ) {
		h = -1.0f;
		return;
	}

	delta = max - min;

	if ( color.r == max ) {
		h = ( color.g - color.b ) / delta;
	} else if ( color.g == max ) {
		h = 2.0 + ( color.b - color.r ) / delta;
	} else if ( color.b == max ) {
		h = 4.0 + ( color.r - color.g ) / delta;
	}

	h *= 60.0;

	if ( h < 0 ) {
		h += 360.0;
	}
}
