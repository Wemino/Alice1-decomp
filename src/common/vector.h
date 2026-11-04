//-----------------------------------------------------------------------------
//
// Copyright (C) 1997 by Ritual Entertainment, Inc.
// All rights reserved.
//
// DESCRIPTION:
// C++ implemention of a Vector object.  Handles standard vector operations
// such as addition, subtraction, normalization, scaling, dot product,
// cross product, length, and decomposition into Euler angles.
//

#ifndef __VECTOR_H__
#define __VECTOR_H__

#include "q_shared.h"

#include <math.h>
#include <stdio.h>

#ifdef __Q_FABS__
#define VECTOR_FABS  Q_fabs
#else
#define VECTOR_FABS  fabs
#endif

class Vector {
public:
	float x;
	float y;
	float z;

	Vector();
	Vector( float x, float y, float z );
	Vector( vec3_t src );
	Vector( const char *text );

	void    copyTo( vec3_t vec );
	void    AngleVectors( Vector *forward, Vector *left = NULL, Vector *up = NULL );
	float   length( void );
	float   pitch( void );
	float   yaw( void );
	float   roll( void );
	void    setPitch( float x );
	void    setYaw( float y );
	void    setRoll( float z );
	void    setXYZ( float x, float y, float z );
	float   normalize( void );
	float   toYaw( void );
	Vector  toAngles( void );
	Vector &CrossProduct( Vector a, Vector b );

	operator float *();
	operator const float *() const;

	float   operator[]( int index ) const;
	float  &operator[]( int index );
	void    operator=( Vector a );
	void    operator=( vec3_t a );
	Vector &operator+=( Vector a );
	Vector &operator-=( Vector a );
	Vector &operator*=( float a );

	friend Vector operator+( Vector a, Vector b );
	friend Vector operator+( vec3_t a, Vector b );
	friend Vector operator+( Vector a, vec3_t b );
	friend Vector operator-( Vector a, Vector b );
	friend Vector operator-( vec3_t a, Vector b );
	friend Vector operator-( Vector a, vec3_t b );
	friend float  operator*( Vector a, Vector b );
	friend float  operator*( vec3_t a, Vector b );
	friend float  operator*( Vector a, vec3_t b );
	friend Vector operator*( Vector a, float b );
	friend Vector operator*( float a, Vector b );

	friend int   operator==( Vector a, Vector b );
	friend int   operator==( Vector a, vec3_t b );
	friend int   operator==( vec3_t a, Vector b );
	friend int   operator!=( vec3_t a, Vector b );
	friend int   operator!=( Vector a, Vector b );
	friend float MaxValue( Vector a );
};

inline float Vector::pitch( void ) { return x; }
inline float Vector::yaw( void ) { return y; }
inline float Vector::roll( void ) { return z; }
inline void Vector::setPitch( float pitch ) { x = pitch; }
inline void Vector::setYaw( float yaw ) { y = yaw; }
inline void Vector::setRoll( float roll ) { z = roll; }

inline void Vector::copyTo( vec3_t vec ) {
	vec[0] = x;
	vec[1] = y;
	vec[2] = z;
}

inline float Vector::operator[]( int index ) const {
	assert( ( index >= 0 ) && ( index < 3 ) );
	return ( &x )[index];
}

inline float &Vector::operator[]( int index ) {
	assert( ( index >= 0 ) && ( index < 3 ) );
	return ( &x )[index];
}

inline void Vector::setXYZ( float x, float y, float z ) {
	this->x = x;
	this->y = y;
	this->z = z;
}

inline Vector::Vector() {
	x = 0;
	y = 0;
	z = 0;
}

inline Vector::Vector( vec3_t src ) {
	x = src[0];
	y = src[1];
	z = src[2];
}

inline Vector::Vector( float x, float y, float z ) {
	this->x = x;
	this->y = y;
	this->z = z;
}

inline Vector::Vector( const char *text ) {
	if ( text ) {
		sscanf( text, "%f %f %f", &x, &y, &z );
	} else {
		x = 0;
		y = 0;
		z = 0;
	}
}

inline Vector::operator float *( void ) {
	return &x;
}

inline Vector::operator const float *( void ) const {
	return &x;
}

inline void Vector::operator=( Vector a ) {
	x = a.x;
	y = a.y;
	z = a.z;
}

inline void Vector::operator=( vec3_t a ) {
	x = a[0];
	y = a[1];
	z = a[2];
}

inline Vector operator+( Vector a, Vector b ) {
	return Vector( a.x + b.x, a.y + b.y, a.z + b.z );
}

inline Vector operator+( vec3_t a, Vector b ) {
	return Vector( a[0] + b.x, a[1] + b.y, a[2] + b.z );
}

inline Vector operator+( Vector a, vec3_t b ) {
	return Vector( a.x + b[0], a.y + b[1], a.z + b[2] );
}

inline Vector &Vector::operator+=( Vector a ) {
	x += a.x;
	y += a.y;
	z += a.z;

	return *this;
}

inline Vector operator-( Vector a, Vector b ) {
	return Vector( a.x - b.x, a.y - b.y, a.z - b.z );
}

inline Vector operator-( vec3_t a, Vector b ) {
	return Vector( a[0] - b.x, a[1] - b.y, a[2] - b.z );
}

inline Vector operator-( Vector a, vec3_t b ) {
	return Vector( a.x - b[0], a.y - b[1], a.z - b[2] );
}

inline Vector &Vector::operator-=( Vector a ) {
	x -= a.x;
	y -= a.y;
	z -= a.z;

	return *this;
}

inline Vector operator*( Vector a, float b ) {
	return Vector( a.x * b, a.y * b, a.z * b );
}

inline Vector operator*( float a, Vector b ) {
	return Vector( b.x * a, b.y * a, a * b.z );
}

inline float operator*( Vector a, Vector b ) {
	return ( a.x * b.x + a.y * b.y + a.z * b.z );
}

inline float operator*( vec3_t a, Vector b ) {
	return a[0] * b.x + a[1] * b.y + a[2] * b.z;
}

inline float operator*( Vector a, vec3_t b ) {
	return a.x * b[0] + a.y * b[1] + a.z * b[2];
}

inline Vector &Vector::operator*=( float a ) {
	x *= a;
	y *= a;
	z *= a;

	return *this;
}

inline int operator==( Vector a, Vector b ) {
	return ( ( a.x == b.x ) && ( a.y == b.y ) && ( a.z == b.z ) );
}

inline int operator==( vec3_t a, Vector b ) {
	return ( ( a[0] == b.x ) && ( a[1] == b.y ) && ( a[2] == b.z ) );
}

inline int operator==( Vector a, vec3_t b ) {
	return ( ( a.x == b[0] ) && ( a.y == b[1] ) && ( a.z == b[2] ) );
}

inline int operator!=( Vector a, Vector b ) {
	return ( ( a.x != b.x ) || ( a.y != b.y ) || ( a.z != b.z ) );
}

inline int operator!=( vec3_t a, Vector b ) {
	return ( ( a[0] != b.x ) || ( a[1] != b.y ) || ( a[2] != b.z ) );
}

inline Vector &Vector::CrossProduct( Vector a, Vector b ) {
	x = a.y * b.z - a.z * b.y;
	y = a.z * b.x - a.x * b.z;
	z = a.x * b.y - a.y * b.x;

	return *this;
}

inline float Vector::length( void ) {
	float length;

	length = x * x + y * y + z * z;
	return (float)sqrt( length );
}

inline float Vector::normalize( void ) {
	float length, ilength;

	length = this->length();
	if ( length ) {
		ilength = 1 / length;
		x *= ilength;
		y *= ilength;
		z *= ilength;
	}

	return length;
}

inline float MaxValue( Vector a ) {
	float maxy;
	float maxz;
	float max;

	max = VECTOR_FABS( a.x );
	maxy = VECTOR_FABS( a.y );
	maxz = VECTOR_FABS( a.z );

	if ( maxy > max ) {
		max = maxy;
	}
	if ( maxz > max ) {
		max = maxz;
	}
	return max;
}

inline float Vector::toYaw( void ) {
	float yaw;

	if ( ( y == 0 ) && ( x == 0 ) ) {
		yaw = 0;
	} else {
		yaw = (float)( (int)( atan2( y, x ) * 180 / M_PI ) );
		if ( yaw < 0 ) {
			yaw += 360;
		}
	}

	return yaw;
}

inline Vector Vector::toAngles( void ) {
	float forward;
	float yaw, pitch;

	if ( ( x == 0 ) && ( y == 0 ) ) {
		yaw = 0;
		if ( z > 0 ) {
			pitch = 90;
		} else {
			pitch = 270;
		}
	} else {
		yaw = atan2( y, x ) * 180 / M_PI;
		if ( yaw < 0 ) {
			yaw += 360;
		}

		forward = (float)sqrt( x * x + y * y );
		pitch = atan2( z, forward ) * 180 / M_PI;
		if ( pitch < 0 ) {
			pitch += 360;
		}
	}

	return Vector( -pitch, yaw, 0 );
}

inline void Vector::AngleVectors( Vector *forward, Vector *left, Vector *up ) {
	float        angle;
	static float sr, sp, sy, cr, cp, cy; // static to help MS compiler fp bugs

	angle = yaw() * ( M_PI * 2 / 360 );
	sy = sin( angle );
	cy = cos( angle );

	angle = pitch() * ( M_PI * 2 / 360 );
	sp = sin( angle );
	cp = cos( angle );

	angle = roll() * ( M_PI * 2 / 360 );
	sr = sin( angle );
	cr = cos( angle );

	if ( forward ) {
		forward->setXYZ( cp * cy, cp * sy, -sp );
	}

	if ( left ) {
		left->setXYZ( sr * sp * cy + cr * -sy, sr * sp * sy + cr * cy, sr * cp );
	}

	if ( up ) {
		up->setXYZ( cr * sp * cy + -sr * -sy, cr * sp * sy + -sr * cy, cr * cp );
	}
}

extern Vector vec_zero;

#undef VECTOR_FABS

#endif /* Vector.h */
