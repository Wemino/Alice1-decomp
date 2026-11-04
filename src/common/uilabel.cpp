#include "ui_init.h"
#include "uilabel.h"
#include "uiwidget3d.h"

Event EV_UILabel_LinkString( "linkstring", EV_DEFAULT, "is", "value string", "Creates a link from the specified value to a string.Use this if you want the label to display a string different from the value of the cvar" );

Event EV_UILabel_DropShadow( "dropshadow", EV_DEFAULT, "i", "value", "Adds a drop shadow to the text (double render in black).Use this if you want the text to have a drop shadow" );

class linkstring {
public:
	str value;
	str string;

	linkstring( str value, str string );
};

linkstring::linkstring( str value, str string )
	: value( value ), string( string ) {
}

UILabel::UILabel() {
	AllowActivate( false );
	m_shadow = 0;
}

UILabel::~UILabel( void ) {
	int         i;
	linkstring *element;

	for ( i = m_linkStrings.NumObjects(); i > 0; i-- ) {
		element = m_linkStrings.ObjectAt( i );
		m_linkStrings.RemoveObjectAt( i );
		if ( element ) {
			delete element;
		}
	}
}

CLASS_DECLARATION( UIWidget, UILabel, NULL ) {
	{ &W_MouseEntered, &UILabel::MouseEntered },
	{ &W_MouseExited, &UILabel::MouseExited },
	{ &EV_UILabel_LinkString, &UILabel::LinkString },
	{ &EV_UILabel_DropShadow, &UILabel::SetDropShadow },
	{ NULL, NULL }
};

void UILabel::MouseExited( Event *ev ) {
	m_mouseOver = false;
}

void UILabel::LinkString( Event *ev ) {
	str         value;
	str         text;
	linkstring *element;

	value = ev->GetString( 1 );
	text = ev->GetString( 2 );
	element = new linkstring( value, text );
	m_linkStrings.AddObject( element );
}

void UILabel::MouseEntered( Event *ev ) {
	m_mouseOver = true;
	if ( m_command.length() ) {
		uii.Cbuf_AddText( ( m_command + '\n' ).c_str() );
	}
}

void UILabel::SetDropShadow( Event *ev ) {
	m_shadow = ev->GetInteger( 1 );
}

void UILabel::SetLabel( str label ) {
	m_label = label;
}

int UILabel::FindLinkString( str value ) {
	int i;

	for ( i = 1; i <= m_linkStrings.NumObjects(); i++ ) {
		if ( !Q_stricmp( value.c_str(), m_linkStrings.ObjectAt( i )->value.c_str() ) ) {
			return i;
		}
	}

	return 0;
}

void UILabel::Draw( void ) {
	str         value;
	const char *text;
	cvar_t     *cvar;
	int         index;

	if ( m_cvarName.length() ) {
		text = uii.Cvar_Get( m_cvarName.c_str(), "" );
		if ( m_linkStrings.NumObjects() ) {
			cvar = UI_FindCvar( m_cvarName.c_str() );
			if ( cvar ) {
				if ( cvar->latchedString ) {
					value = cvar->latchedString;
				} else {
					value = cvar->string;
				}

				index = FindLinkString( value );
				if ( index ) {
					text = m_linkStrings.ObjectAt( index )->string.c_str();
				}
			}
		}
	} else {
		if ( m_label.length() ) {
			text = m_label.c_str();
		} else {
			text = m_title.c_str();
		}
	}

	if ( text && *text ) {
		if ( m_shadow ) {
			float offset = m_fontScale;

			m_font->setColor( UColor( 0, 0, 0, 1.0 ) );
			if ( m_fontPos.x != -1.0 ) {
				Print( m_font, offset + m_fontPos.x, m_fontPos.y + offset, text, -1, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0, 1.0 );
			} else {
				PrintJustified( m_font, getClientFrame() + UIPoint2D( offset, offset ), m_fontJustifyHoriz, m_fontJustifyVert, text, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0, 1.0 );
			}
		}

		m_font->setColor( UColor( m_foregroundColor.r, m_foregroundColor.g, m_foregroundColor.b, m_screenAlpha * m_foregroundColor.a ) );
		if ( m_fontPos.x != -1.0 ) {
			Print( m_font, m_fontPos.x, m_fontPos.y, text, -1, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0, 1.0 );
		} else {
			PrintJustified( m_font, getClientFrame(), m_fontJustifyHoriz, m_fontJustifyVert, text, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0, 1.0 );
		}
	}
}
