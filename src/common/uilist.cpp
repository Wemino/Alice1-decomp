#include "uilist.h"
#include "uilistbase.h"
#include "keycodes.h"
#include "ui_init.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"

int UIListIndex::KeyEvent( int key, int time ) {
	if ( key == K_RIGHTARROW ) {
		ScrollNext();
		UpdateData();
		return 1;
	}

	if ( key == K_LEFTARROW ) {
		ScrollPrev();
		UpdateData();
		return 1;
	}

	return 0;
}

void UIList::ScrollNext( void ) {
	m_currentItem++;
	if ( m_currentItem > m_itemList.NumObjects() ) {
		m_currentItem = m_itemList.NumObjects();
	}
}

void UIList::ScrollLoop( void ) {
	m_currentItem++;
	if ( m_currentItem > m_itemList.NumObjects() ) {
		m_currentItem = 1;
	}
}

void UIList::UpdateData( void ) {
	if ( m_currentItem ) {
		if ( m_cvarName.length() ) {
			uii.Cvar_Set( m_cvarName.c_str(), m_itemList.ObjectAt( m_currentItem )->m_value.c_str() );
		}

		if ( m_command.length() ) {
			uii.Cbuf_AddText( ( m_command + ' ' + m_itemList.ObjectAt( m_currentItem )->m_value + '\n' ).c_str() );
		}
	}
}

void UIList::Pressed( Event *ev ) {
	float x;
	float y;
	bool  hit;

	m_clicked = true;
	m_pressed = true;
	x = ev->GetFloat( 1 );
	y = ev->GetFloat( 2 );
	FrameInitialized();
	if ( m_prevRegion->contains( x, y ) ) {
		m_prevPressed = true;
		ScrollPrev();
	} else {
		hit = m_nextRegion->contains( x, y );
		m_nextPressed = true;
		if ( hit ) {
			ScrollNext();
		} else {
			ScrollLoop();
		}
	}
	UpdateData();
}

void UIList::UpdateUIElement( void ) {
	const char *value;
	int         i;

	if ( m_cvarName.length() ) {
		value = UI_GetCvarString( m_cvarName.c_str(), NULL );
		if ( value ) {
			for ( i = 1; i <= m_itemList.NumObjects(); i++ ) {
				if ( !str::cmp( value, m_itemList.ObjectAt( i )->m_value.c_str() ) ) {
					m_currentItem = i;
					break;
				}
			}
		} else {
			m_currentItem = 1;
			UpdateData();
		}
	}
}

void UIList::Draw( void ) {
	str       text;
	UColor    white( 1.0f, 1.0f, 1.0f, 1.0f );
	UIRect2D  rect;
	UIWidget *widget;
	int       handle;

	rect.pos.x = 0.0f;
	rect.pos.y = 0.0f;
	rect.size = m_frame.size;
	UpdateUIElement();
	if ( m_currentItem ) {
		if ( m_itemList.ObjectAt( m_currentItem )->m_displayName.length() ) {
			text = m_itemList.ObjectAt( m_currentItem )->m_displayName;
		} else if ( m_itemList.ObjectAt( m_currentItem )->m_value.length() ) {
			text = m_itemList.ObjectAt( m_currentItem )->m_value;
		}

		m_font->getWidth( text.c_str(), -1 );
		if ( m_mouseOver ) {
			m_font->setColor( UColor( 0.1f, 0.5f, 0.5f, 1.0f ) );
		} else {
			m_font->setColor( m_foregroundColor );
		}

		PrintJustified( m_font, rect, m_fontJustifyHoriz, m_fontJustifyVert, text.c_str(), 0, 0, 0, 1.0f, 1.0f );
	}

	uii.SetColor( white );
	if ( m_prevPressed ) {
		handle = m_prevPressedMaterial->hMat;
	} else {
		handle = m_prevMaterial->hMat;
	}

	DrawPicStretched( 2.0f, 2.0f, m_arrowWidth - 4.0, m_frame.size.height - 4.0, 0.0f, 0.0f, 1.0f, 1.0f, handle );
	if ( m_nextPressed ) {
		handle = m_nextPressedMaterial->hMat;
	} else {
		handle = m_nextMaterial->hMat;
	}

	DrawPicStretched( m_frame.size.width - m_arrowWidth + 2.0, 2.0, m_arrowWidth - 4.0, m_frame.size.height - 4.0, 0.0f, 0.0f, 1.0f, 1.0f, handle );
	widget = m_parent->FindWidget( m_highlightTextWidget );
	if ( widget ) {
		if ( m_mouseOver ) {
			widget->setForegroundColor( UColor( 0.1f, 0.5f, 0.5f, 1.0f ) );
		} else {
			widget->setForegroundColor( UColor( 0.199f, 0.043f, 0.043f, 1.0f ) );
		}
	}
}

void UIList::CharEvent( int key ) {
}

UIList::UIList() {
	m_arrowWidth = 15.0f;
	m_indent = 0.0f;
	m_currentItem = 0;
	m_nextRegion = NULL;
	m_prevRegion = NULL;
	m_prevPressed = false;
	m_nextPressed = false;
	AllowActivate( true );
	m_prevMaterial = uWinMan.RegisterShader( "ui/control/hslider_prev" );
	if ( !m_prevMaterial ) {
		uii.Printf( "UIList::Ulist : Could not register shader ui/control/hslider_prev" );
	}

	m_nextMaterial = uWinMan.RegisterShader( "ui/control/hslider_next" );
	if ( !m_nextMaterial ) {
		uii.Printf( "UIList::Ulist : Could not register shader ui/control/hslider_next" );
	}

	m_nextPressedMaterial = uWinMan.RegisterShader( "ui/control/hslider_next_pressed" );
	m_prevPressedMaterial = uWinMan.RegisterShader( "ui/control/hslider_prev_pressed" );
}

void UIList::AddItem( str item, str alias ) {
	UIListItem *li;

	li = new UIListItem;
	li->m_value = item;
	li->m_displayName = alias;
	m_itemList.AddObject( li );
	m_currentItem = 1;
}

int UIList::KeyEvent( int key, int time ) {
	if ( key == K_RIGHTARROW ) {
		ScrollNext();
		UpdateData();
		if ( m_commandHandler ) {
			m_commandHandler( m_itemList.ObjectAt( m_currentItem )->m_value.c_str(), 0 );
		}

		return 1;
	}

	if ( key == K_LEFTARROW ) {
		ScrollPrev();
		UpdateData();
		if ( m_commandHandler ) {
			m_commandHandler( m_itemList.ObjectAt( m_currentItem )->m_value.c_str(), 0 );
		}

		return 1;
	}

	return 0;
}

void UIList::LayoutAddListItem( Event *ev ) {
	str alias;
	str item;

	item = ev->GetString( 1 );
	if ( ev->NumArgs() > 1 ) {
		alias = ev->GetString( 2 );
	}

	AddItem( item, alias );
}

UIList::~UIList() {
	int         i;
	UIListItem *item;

	for ( i = m_itemList.NumObjects(); i > 0; i-- ) {
		item = m_itemList.ObjectAt( i );
		m_itemList.RemoveObjectAt( i );
		if ( item ) {
			delete item;
		}
	}

	if ( m_prevRegion ) {
		delete m_prevRegion;
	}

	if ( m_nextRegion ) {
		delete m_nextRegion;
	}
}

CLASS_DECLARATION( UIWidget, UIList, NULL ) {
	{ &W_LeftMouseDown, &UIList::Pressed },
	{ &W_LeftMouseUp, &UIList::Released },
	{ &W_MouseEntered, &UIList::MouseEntered },
	{ &W_MouseExited, &UIList::Released },
	{ &EV_Layout_AddListItem, &UIList::LayoutAddListItem },
	{ NULL, NULL }
};
void UIList::FrameInitialized( void ) {
	m_prevRegion = new UIRect2D( m_clippedFrame.pos.x, m_clippedFrame.pos.y, m_arrowWidth, m_frame.size.height );
	m_nextRegion = new UIRect2D( ( m_clippedFrame.size.width - m_arrowWidth ) + m_clippedFrame.pos.x, m_clippedFrame.pos.y, m_arrowWidth, m_frame.size.height );
}

void UIList::ScrollPrev( void ) {
	m_currentItem--;
	if ( m_currentItem <= 0 ) {
		m_currentItem = 1;
	}
}

void UIList::Released( Event *ev ) {
	m_clicked = false;
	m_pressed = false;
	m_prevPressed = false;
	m_nextPressed = false;
}

void UIList::MouseEntered( Event *ev ) {
	uWinMan.ActivateControl( this );
}

