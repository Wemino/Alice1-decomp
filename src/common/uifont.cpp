#include "uifont.h"
#include "cl_ui.h"
#include "uiwidget3d.h"

UIFont::UIFont( const char *name ) {
	color.r = 0;
	color.g = 0;
	color.b = 0;
	color.a = 1;

	font = uii.LoadFont( name );
	if ( !font ) {
		uii.Error( ERR_DROP, "Couldn't load font %s\n", name );
	}
}

UIFont::~UIFont() {
}

void UIFont::setColor( UColor c ) {
	color = c;
}

void UIFont::setAlpha( float alpha ) {
	color.a = alpha;
}

void UIFont::setFont( const char *fontname ) {
	font = uii.LoadFont( fontname );
	if ( !font ) {
		uii.Error( ERR_DROP, "Couldn't load font %s\n", fontname );
	}
}

void UIFont::Print( float x, float y, const char *text, int maxlen, float angle, float hspacing, float vspacing, float sx, float sy ) {
	if ( !font ) {
		uii.Error( ERR_DROP, "No font loaded to print \"%s\"!\n", text );
	}

	if ( !m_nonScaled ) {
		sx *= UI_GetWidthScale();
		sy *= UI_GetHeightScale();
		x *= UI_GetWidthScale();
		y *= UI_GetHeightScale();
	}

	uii.SetColor( color );
	uii.DrawString( font, text, x, y, angle, hspacing, vspacing, sx, sy, maxlen );
}

int UIFont::getWidth( const char *text, int maxlen ) {
	float maxwidths = 0;
	float widths = 0;
	int   i;
	int   index;

	if ( !font ) {
		return 0;
	}

	for ( i = 0; text[i]; i++ ) {
		if ( ( maxlen != -1 ) && ( i >= maxlen ) ) {
			break;
		}

		if ( text[i] == '\t' ) {
			index = font->indirection[' '];
			if ( ( index >= 0 ) && ( index < 256 ) ) {
				widths += font->locations[index].size[0] * 3.0;
				if ( widths > maxwidths ) {
					maxwidths = widths;
				}
			}
		} else if ( text[i] == '\n' ) {
			widths = 0;
		} else {
			index = font->indirection[(unsigned char)text[i]];
			if ( ( index >= 0 ) && ( index < 256 ) ) {
				widths += font->locations[index].size[0];
				if ( widths > maxwidths ) {
					maxwidths = widths;
				}
			}
		}
	}

	return (int)(float)( maxwidths * 256.0 );
}

int UIFont::getCharWidth( char ch ) {
	int index;

	if ( ch == '\t' ) {
		index = font->indirection[' '];
		if ( ( index >= 0 ) && ( index < 256 ) ) {
			return (int)( font->locations[index].size[0] * 256.0 * 3.0 );
		}
	} else {
		index = font->indirection[(unsigned char)ch];
		if ( ( index >= 0 ) && ( index < 256 ) ) {
			return (int)( font->locations[index].size[0] * 256.0 );
		}
	}

	return 0;
}

int UIFont::getHeight( void ) {
	if ( !font ) {
		return 16;
	}

	return (int)font->height;
}

UIFont::UIFont( void ) {
	color.r = 0;
	color.g = 0;
	color.b = 0;
	color.a = 1;
	font = NULL;
	setColor( UBlack );
}

int UIFont::getHeight( const char *text, int maxlen ) {
	float height;
	int   i;

	if ( !font ) {
		return 0;
	}

	height = 0;
	height += getHeight();

	for ( i = 0; text[i]; i++ ) {
		if ( ( maxlen != -1 ) && ( i >= maxlen ) ) {
			break;
		}

		if ( text[i] == '\n' ) {
			height += getHeight();
		}
	}

	return (int)height;
}

void UIFont::PrintJustified( const UIRect2D &rect, int horz, int vert, const char *text, float angle, float hspacing, float vspacing, float sx, float sy ) {
	float x;
	float y;
	int   width;
	int   height;

	width = 0;
	if ( horz == JUSTIFY_LEFT ) {
		if ( vert == JUSTIFY_TOP ) {
			Print( rect.pos.x, rect.pos.y, text, -1, angle, hspacing, vspacing, sx, sy );
			return;
		}
	} else {
		width = (int)( getWidth( text, -1 ) * sx + hspacing );
	}

	height = (int)( getHeight( text, -1 ) * sy + vspacing );

	switch ( horz ) {
	case JUSTIFY_CENTER:
		x = ( rect.size.width - width ) * 0.5 + rect.pos.x;
		break;

	case JUSTIFY_LEFT:
		x = rect.pos.x;
		break;

	case JUSTIFY_RIGHT:
		x = rect.pos.x + rect.size.width - width;
		break;

	default:
		x = 0;
		break;
	}

	switch ( vert ) {
	case JUSTIFY_TOP:
		y = rect.pos.y;
		break;

	case JUSTIFY_VCENTER:
		y = ( rect.size.height - height ) * 0.5 + rect.pos.y;
		break;

	case JUSTIFY_BOTTOM:
		y = rect.pos.y + rect.size.height - height;
		break;

	default:
		y = 0;
		break;
	}

	Print( x, y, text, -1, angle, hspacing, vspacing, sx, sy );
}
