#ifndef __UCOLOR_H__
#define __UCOLOR_H__

#include "q_shared.h"

class UColorHSV;

struct UColor {
	float r;
	float g;
	float b;
	float a;

	UColor() {}
	UColor( const UColor &color ) {
		r = color.r;
		g = color.g;
		b = color.b;
		a = color.a;
	}
	UColor( float r, float g, float b, float a ) {
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}
	UColor( UColorHSV hsv );
	void ScaleColor( float scale );
	void set( float r, float g, float b, float a ) {
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}

	UColor &operator+=( const UColor &c );
	operator float *( void ) { return &r; }
	operator const float *( void ) const { return &r; }
};

inline UColor &UColor::operator+=( const UColor &c ) {
	r = c.r + r;
	g = c.g + g;
	b = c.b + b;
	a = c.a + a;
	return *this;
}

inline void UColor::ScaleColor( float scale ) {
	r *= scale;
	g *= scale;
	b *= scale;
}

extern UColor UWhite;
extern UColor UBlack;
extern UColor ULightGrey;
extern UColor UGrey;
extern UColor UDarkGrey;
extern UColor URed;
extern UColor UGreen;
extern UColor UBlue;
extern UColor UYellow;
extern UColor UClear;

struct UBorderColor {
	UColor m_dark;
	UColor m_reallyDark;
	UColor m_light;
	UColor m_original;

	UBorderColor() : m_dark( 0, 0, 0, 1 ), m_reallyDark( 0, 0, 0, 1 ), m_light( 0, 0, 0, 1 ), m_original( 0, 0, 0, 1 ) {}
	UBorderColor( const UColor &color );

	void CreateSolidBorder( const UColor &color, int type );
};

inline UColor operator*( const UColor &c, float f ) {
	return UColor( c.r * f, c.g * f, c.b * f, f * c.a );
}

class UColorHSV {
public:
	float h;
	float s;
	float v;
	float a;

	UColorHSV( UColor color );
	UColorHSV( const UColorHSV &hsv ) {
		h = hsv.h;
		s = hsv.s;
		v = hsv.v;
		a = hsv.a;
	}
};

#endif
