#ifndef __UIFONT_H__
#define __UIFONT_H__

#include "ucolor.h"
#include "tr_types.h"

class UIRect2D;

class UIFont {
protected:
	unsigned int  m_listbase;
	UColor        color;
	fontheader_t *font;

public:
	bool m_nonScaled;

	UIFont();
	UIFont( const char *name );
	void setColor( UColor c );
	void setNonScaled( bool nonScaled ) { m_nonScaled = nonScaled; }
	int  getHeight( void );
	int  getWidth( const char *text, int maxlen );
	int  getCharWidth( char ch );
	int  getHeight( const char *text, int maxlen );
	~UIFont();
	void setAlpha( float alpha );
	void setFont( const char *fontname );
	void Print( float x, float y, const char *text, int maxlen, float angle, float hspacing, float vspacing, float sx, float sy );
	void PrintJustified( const UIRect2D &rect, int horz, int vert, const char *text, float angle, float hspacing, float vspacing, float sx, float sy );
};

#endif
