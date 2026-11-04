#include "uibindbutton.h"
#include "keycodes.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"

class translate_t {
public:
	str   key;
	str   translated;
	float scale;
};

translate_t transTable[128];

int transTableNum;

Event EV_UIBindButton_Command( "bindcommand", EV_DEFAULT, "s", "cmd", "Command to bind" );

UIBindButton::UIBindButton() {
	m_waitingForKey = 0;
	m_alternate = 0;
	m_keyMaterial = 0;
	m_hasKeyImage = false;
	m_bindingIndex = -1;
}

UIBindButton::UIBindButton( str bindSound, str pressSound ) {
	m_waitingForKey = 0;
	m_bindingIndex = -1;
	m_alternate = 0;
	m_keyMaterial = 0;
	m_bindSound = bindSound;
	m_pressSound = pressSound;
	m_keyMaterial = uWinMan.RegisterShader( "ui/load/blank" );
	SetMaterial( m_keyMaterial );
	m_hasKeyImage = false;
}

CLASS_DECLARATION( UIButton, UIBindButton, NULL ) {
	{ &W_AnyMouseDown, &UIBindButton::Pressed },
	{ &EV_UIBindButton_Command, &UIBindButton::SetCommand },
	{ NULL, NULL }
};
void UIBindButton::SetAlternate( int alternate ) {
	m_alternate = alternate;
}

void UIBindButton::Pressed( void ) {
	m_waitingForKey = 1;
	uWinMan.setBindActive( this );
}

void UIBindButton::DrawPressed( void ) {
	DrawUnpressed();
}

void UI_LoadTransTable( const char *filename ) {
	char        path[MAX_OSPATH];
	char       *buf;
	const char *text;
	const char *token;

	transTableNum = 0;
	strcpy( path, filename );
	COM_DefaultExtension( path, sizeof( path ), ".SCR" );
	if ( FS_ReadFileEx( path, (void **)&buf, qtrue ) != -1 ) {
		text = buf;
		while ( *text ) {
			if ( transTableNum >= 128 ) {
				Com_Error( ERR_DROP, "UI_LoadTransTable: Too many keybind translations." );
			}

			token = COM_GetToken( &text, qtrue );
			if ( !*token ) {
				break;
			}

			transTable[transTableNum].key = token;
			token = COM_GetToken( &text, qtrue );
			if ( !*token ) {
				Com_Error( ERR_DROP, "UI_LoadTransTable: Missing translated name." );
			}

			transTable[transTableNum].translated = token;
			token = COM_GetToken( &text, qtrue );
			if ( !*token ) {
				Com_Error( ERR_DROP, "UI_LoadTransTable: Missing scale param." );
			}

			transTable[transTableNum].scale = atof( token );
			transTableNum++;
		}

		FS_FreeFile( buf );
	} else {
		Com_DPrintf( "Warning: UI_LoadTransTable", "couldn't load translation text file %s", path );
	}
}


void UIBindButton::SetCommand( Event *ev ) {
	m_bindCommand = ev->GetString( 1 );
	m_bindingIndex = uWinMan.AddBinding( m_bindCommand );
}

void UIBindButton::SetCommand( str cmd ) {
	m_bindCommand = cmd;
	m_bindingIndex = uWinMan.AddBinding( m_bindCommand );
}

void UIBindButton::Pressed( Event *ev ) {
	int key;
	int bit;

	int mask = ev->GetInteger( 3 );
	if ( m_waitingForKey ) {
		key = K_MOUSE1;
		bit = 1;
		for ( ; key <= K_MOUSE5; key++ ) {
			if ( !( mask & bit ) ) {
				bit <<= 1;
				continue;
			}

			KeyEvent( key, 0 );
			bit <<= 1;
		}
	} else if ( mask & 1 ) {
		if ( m_parent->isSubclassOf( UIFakkBindList ) ) {
			if ( ( (UIFakkBindList *)m_parent )->SetActiveRow( this ) ) {
				m_waitingForKey = 1;
				uWinMan.m_bindactive = this;
				uii.StartLocalSound( m_pressSound.c_str() );
			}
		} else {
			m_waitingForKey = 1;
			uWinMan.m_bindactive = this;
			uii.StartLocalSound( m_pressSound.c_str() );
		}
	}
}

int UIBindButton::KeyEvent( int key, int time ) {
	if ( m_waitingForKey ) {
		if ( key != K_ESCAPE && key ) {
			uWinMan.BindKeyToCommand( m_bindCommand, key, m_bindingIndex, m_alternate );
		}

		m_waitingForKey = 0;
		uWinMan.m_bindactive = NULL;
		uii.StartLocalSound( m_bindSound.c_str() );
		return 1;
	}

	if ( m_parent ) {
		return m_parent->KeyEvent( key, 0 );
	}

	return 0;
}

void UIBindButton::Clear( void ) {
	int first;
	int second;

	first = -1;
	second = -1;
	str keystring = uWinMan.GetKeyStringForCommand( m_bindCommand, m_bindingIndex, m_alternate, &first, &second );
	if ( m_alternate ) {
		if ( second > 0 ) {
			uWinMan.BindKeyToCommand( str( "" ), second, m_bindingIndex, m_alternate );
		}
	} else if ( first > 0 ) {
		uWinMan.BindKeyToCommand( str( "" ), first, m_bindingIndex, 0 );
	}
}

void UIBindButton::DrawUnpressed( void ) {
	str               unused;
	UIRect2D          frame = getClientFrame();
	int               index;
	int               len;
	int               len2;

	if ( uWinMan.m_bindactive == this ) {
		DrawBoxWithSolidBorder( frame, m_backgroundColor, m_border_color.m_original, 2, BOXSTYLE_BORDER, 1.0 );
	}

	if ( m_bindingIndex > 0 ) {
		str path;
		str keystring = uWinMan.GetKeyStringForCommand( m_bindCommand, m_bindingIndex, m_alternate, NULL, NULL );

		m_font->setColor( m_foregroundColor );
		if ( keystring != m_keyString ) {
			path = "textures/bind/" + keystring;
			len = uii.ReadFile( ( path + ".tga" ).c_str(), NULL, 1 );
			if ( len == -1 ) {
				len2 = uii.ReadFile( ( path + ".ftx" ).c_str(), NULL, 1 );
			} else {
				len2 = 0;
			}

			if ( len2 != -1 ) {
				m_keyMaterial = uWinMan.RegisterShader( path );
				if ( m_keyMaterial && m_keyMaterial->hMat ) {
					m_material = m_keyMaterial;
					m_hasKeyImage = true;
				} else {
					m_material = uWinMan.RegisterShader( "ui/load/blank" );
					m_hasKeyImage = false;
				}
			} else {
				m_material = uWinMan.RegisterShader( "ui/load/blank" );
				m_hasKeyImage = false;
			}

			m_keyString = keystring;
		}

		if ( !m_hasKeyImage ) {
			index = 0;
			while ( index < transTableNum ) {
				if ( !Q_stricmp( transTable[index].key.c_str(), keystring.c_str() ) ) {
					break;
				}

				index++;
			}

			if ( index == transTableNum ) {
				float x = frame.pos.x + 1.0;
				float y = frame.pos.y + 1.0;

				PrintJustified( m_font, UIRect2D( x, y, frame.size.width, frame.size.height ), m_fontJustifyHoriz, m_fontJustifyVert, keystring.c_str(), 0, 0, 0, 1.0, 1.0 );
			} else {
				if ( transTable[index].scale == -1.0f ) {
					float x = frame.pos.x + 1.0;
					float y = frame.pos.y + 1.0;

					PrintJustified( m_font, UIRect2D( x, y, frame.size.width, frame.size.height ), m_fontJustifyHoriz, m_fontJustifyVert, transTable[index].translated.c_str(), 0, 0, 0, 1.0f, 1.0f );
				} else {
					float x = frame.pos.x + 1.0;
					float y = frame.pos.y + 1.0;

					PrintJustified( m_font, UIRect2D( x, y, frame.size.width, frame.size.height ), m_fontJustifyHoriz, m_fontJustifyVert, transTable[index].translated.c_str(), 0, 0, 0, transTable[index].scale, transTable[index].scale );
				}
			}
		}
	}
}
