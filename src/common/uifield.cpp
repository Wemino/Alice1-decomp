#include "uifield.h"
#include "keycodes.h"
#include "uiwidget3d.h"

UIFieldEdit::UIFieldEdit() {
	memset( m_buffer, 0, sizeof( m_buffer ) );
	m_buffer[0] = 0;
	m_cursor = 0;
}

CLASS_DECLARATION( UIWidget, UIField, NULL ) {
	{ NULL, NULL }
};
UIField::UIField() {
	AllowActivate( true );
}

void UIField::Draw( void ) {
	char        dest[256];
	const char *visible;
	float       x;
	float       textEnd;
	float       widthToCursor;
	float       pipeWidth;
	float       caretWidth;
	float       caret;
	int         iy;
	int         start;

	UpdateData();
	if ( ( m_edit.m_cursor >= 0 ) && ( m_edit.m_cursor < 256 ) ) {
		strncpy( dest, m_edit.m_buffer, m_edit.m_cursor );
		dest[m_edit.m_cursor] = 0;
	}

	x = m_indent;
	textEnd = m_font->getWidth( m_edit.m_buffer, -1 ) + x;
	widthToCursor = m_font->getWidth( dest, -1 );
	start = 0;
	caretWidth = m_font->getCharWidth( '|' );
	pipeWidth = 0;
	if ( m_edit.m_cursor == (int)strlen( m_edit.m_buffer ) ) {
		pipeWidth = caretWidth;
	}

	if ( textEnd <= m_frame.size.width ) {
		start = 0;
	} else if ( widthToCursor < textEnd - m_frame.size.width ) {
		start = m_edit.m_cursor;
	} else {
		while ( m_font->getWidth( &m_edit.m_buffer[start], -1 ) + x + pipeWidth > m_frame.size.width ) {
			start++;
		}
	}

	visible = &m_edit.m_buffer[start];
	for ( caret = x - 1.0; start < m_edit.m_cursor; start++ ) {
		caret = m_font->getCharWidth( m_edit.m_buffer[start] ) + caret;
	}

	if ( caret > m_frame.size.width ) {
		caret = m_frame.size.width;
	}

	if ( m_frame.size.height - m_font->getHeight() < m_bottomIndent * 2 ) {
		iy = ( m_frame.size.height - m_font->getHeight() ) * 0.5;
	} else {
		iy = m_frame.size.height - m_font->getHeight() - m_bottomIndent;
	}

	m_font->setColor( m_foregroundColor );
	Print( m_font, m_indent, iy, va( "%s", visible ), -1, 0, 0, 0, 1.0f, 1.0f );
	if ( IsActive() ) {
		if ( ( uii.realtime / 250 ) & 1 ) {
			Print( m_font, caret, iy, "|", -1, 0, 0, 0, 1.0f, 1.0f );
		}
	}
}

void UIField::CharEvent( int ch ) {
	int len;

	if ( ch == 'v' - 'a' + 1 || ch == 'c' - 'a' + 1 ) {
		return;
	}

	len = strlen( m_edit.m_buffer );

	if ( ch == 'h' - 'a' + 1 ) { // ctrl-h is backspace
		if ( m_edit.m_cursor > 0 ) {
			memmove( m_edit.m_buffer + m_edit.m_cursor - 1, m_edit.m_buffer + m_edit.m_cursor, len + 1 - m_edit.m_cursor );
			m_edit.m_cursor--;
			if ( m_cvarName.length() ) {
				uii.Cvar_Set( m_cvarName.c_str(), m_edit.m_buffer );
			}
		}
		return;
	}

	if ( ch == 'a' - 'a' + 1 ) { // ctrl-a is home
		m_edit.m_cursor = 0;
		return;
	}

	if ( ch == 'e' - 'a' + 1 ) { // ctrl-e is end
		m_edit.m_cursor = len;
		return;
	}

	//
	// ignore any other non printable chars
	//
	if ( ch < 32 ) {
		return;
	}

	len = strlen( m_edit.m_buffer );
	if ( len == sizeof( m_edit.m_buffer ) - 1 ) {
		return; // all full
	}

	memmove( m_edit.m_buffer + m_edit.m_cursor + 1, m_edit.m_buffer + m_edit.m_cursor, len + 1 - m_edit.m_cursor );
	m_edit.m_buffer[m_edit.m_cursor] = ch;
	m_edit.m_cursor++;
	if ( m_edit.m_cursor == len + 1 ) {
		m_edit.m_buffer[m_edit.m_cursor] = 0;
	}
	if ( m_cvarName.length() ) {
		uii.Cvar_Set( m_cvarName.c_str(), m_edit.m_buffer );
	}
}

void UIField::UpdateData( void ) {
	if ( m_cvarName.length() ) {
		str::snprintf( m_edit.m_buffer, sizeof( m_edit.m_buffer ), "%s", uii.Cvar_Get( m_cvarName.c_str(), "" ) );
		if ( m_edit.m_cursor > strlen( m_edit.m_buffer ) ) {
			m_edit.m_cursor = strlen( m_edit.m_buffer );
		}
	}
}


int UIField::KeyEvent( int key, int time ) {
	int len;

	if ( key == 'l' ) {
		if ( uii.IsKeyDown( K_CTRL ) ) {
			return 1;
		}
	} else if ( ( key == K_ENTER ) || ( key == K_KP_ENTER ) ) {
		if ( m_cvarName.length() ) {
			uii.Cvar_Set( m_cvarName.c_str(), m_edit.m_buffer );
		}

		if ( m_commandHandler ) {
			m_commandHandler( va( "%s\n", m_edit.m_buffer ), NULL );
		}

		if ( m_command.length() ) {
			uii.Cbuf_AddText( ( m_command + ' ' + m_edit.m_buffer + '\n' ).c_str() );
		}

		return 1;
	} else if ( ( key == K_INS ) || ( key == K_KP_INS ) ) {
		if ( uii.IsKeyDown( K_SHIFT ) ) {
			return 1;
		}
	}

	len = strlen( m_edit.m_buffer );
	if ( key == K_DEL ) {
		if ( m_edit.m_cursor < len ) {
			memmove( &m_edit.m_buffer[m_edit.m_cursor], &m_edit.m_buffer[m_edit.m_cursor + 1], len - m_edit.m_cursor );
			if ( m_cvarName.length() ) {
				uii.Cvar_Set( m_cvarName.c_str(), m_edit.m_buffer );
			}
		}

		return 1;
	} else if ( key == K_RIGHTARROW ) {
		if ( m_edit.m_cursor < len ) {
			m_edit.m_cursor++;
		}

		return 1;
	} else if ( key == K_LEFTARROW ) {
		if ( m_edit.m_cursor > 0 ) {
			m_edit.m_cursor--;
		}

		return 1;
	}

	if ( ( key == K_HOME ) || ( ( tolower( key ) == 'a' ) && uii.IsKeyDown( K_CTRL ) ) ) {
		m_edit.m_cursor = 0;
		return 1;
	}

	if ( ( key == K_END ) || ( ( tolower( key ) == 'e' ) && uii.IsKeyDown( K_CTRL ) ) ) {
		m_edit.m_cursor = len;
		return 1;
	}

	return key == K_INS;
}
