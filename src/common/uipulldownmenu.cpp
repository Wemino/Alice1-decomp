#include "uiwindowmanager.h"

#include "uipulldownmenu.h"
#include "uiwidget3d.h"

char *menu_font = "courier-14";

UIPulldownMenu::~UIPulldownMenu( void ) {
	int              i;
	uipull_describe *pd;

	for ( i = m_desc.NumObjects(); i > 0; i-- ) {
		pd = m_desc.ObjectAt( i );
		m_desc.RemoveObjectAt( i );
		if ( pd ) {
			delete pd;
		}
	}
}

Event EV_Pulldown_ChildKilled( "_ev_pulldown_child_killed", EV_DEFAULT, NULL, NULL, "Signaled when the sub menu is killed for one reason or another" );

Event EV_Pulldown_HighlightBGColor( "highlight_bgcolor", EV_DEFAULT, "fff", "r g b", "Set the background color of the highlighted text when a pulldown is used" );

Event EV_Pulldown_HighlightFGColor( "highlight_fgcolor", EV_DEFAULT, "fff", "r g b", "Set the foreground color of the highlighted text when a pulldown is used" );

CLASS_DECLARATION( UIWidget, UIPulldownMenu, NULL ) {
	{ &W_LeftMouseDown, &UIPulldownMenu::MousePressed },
	{ &W_LeftMouseUp, &UIPulldownMenu::MouseReleased },
	{ &W_LeftMouseDragged, &UIPulldownMenu::MouseDragged },
	{ &EV_Pulldown_ChildKilled, &UIPulldownMenu::ChildKilled },
	{ &EV_Pulldown_HighlightBGColor, &UIPulldownMenu::HighlightBGColor },
	{ &EV_Pulldown_HighlightFGColor, &UIPulldownMenu::HighlightFGColor },
	{ NULL, NULL }
};

UIRect2D *UIPulldownMenu::getAlignmentRect( UIRect2D *frame, UIWidget *widget ) {
	uipull_describe *item;
	int              height;
	int              h;
	int              i;

	if ( !widget ) {
		widget = m_parent;
		if ( !widget ) {
			widget = &uWinMan;
		}
	}

	frame->pos.x = 0;
	frame->pos.y = 0;
	frame->size.width = 0;
	frame->size.height = 0;
	*frame = widget->getClientFrame();
	height = m_font->getHeight();
	for ( i = 1; i <= m_desc.NumObjects(); i++ ) {
		item = m_desc.ObjectAt( i );
		if ( item->m_material ) {
			h = uii.GetShaderHeight( item->m_material->hMat );
			if ( h > height ) {
				height = h;
			}
		}
	}

	frame->size.height = height + 4;
	return frame;
}

uipull_describe *UIPulldownMenu::getPulldown( str name ) {
	int              i;
	uipull_describe *pd;

	for ( i = 1; i <= m_desc.NumObjects(); i++ ) {
		pd = m_desc.ObjectAt( i );
		if ( !strcmp( pd->title.c_str(), name.c_str() ) ) {
			return pd;
		}
	}

	return NULL;
}

void UIPulldownMenu::Create( UIWidget *parent, Listener *listener, const UIRect2D &rect ) {
	m_listener = listener;
	InitFrame( parent, rect.pos.x, rect.pos.y, rect.size.width, rect.size.height, BORDER_NONE, menu_font );
}

static UIPopupMenu *MenuFromPoint( float *point ) {
	UIWidget *widget;

	widget = uWinMan.FindResponder( *(UIPoint2D *)point );
	if ( !widget ) {
		return NULL;
	}

	return widget->isSubclassOf( UIPopupMenu ) ? (UIPopupMenu *)widget : NULL;
}

void UIPulldownMenu::ChildKilled( Event *ev ) {
	if ( m_selected != -1 )
		m_selected = -1;

	if ( this == uWinMan.getFirstResponder() )
		uWinMan.setFirstResponder( NULL );
}

float UIPulldownMenu::getDescWidth( uipull_describe *item ) {
	if ( item->m_material ) {
		return uii.GetShaderWidth( item->m_material->hMat );
	}

	return m_font->getWidth( item->title.c_str(), -1 ) + 8;
}

float UIPulldownMenu::getDescHeight( uipull_describe *item ) {
	if ( item->m_material ) {
		return uii.GetShaderHeight( item->m_material->hMat );
	}

	return m_font->getHeight();
}

void UIPulldownMenu::CreateAligned( UIWidget *parent, Listener *listener ) {
	UIRect2D rect;
	UIRect2D frame;

	setFont( menu_font );
	rect = *getAlignmentRect( &frame, parent );
	Create( parent, listener, rect );
}

void UIPulldownMenu::Realign( void ) {
	UIRect2D frame;

	getAlignmentRect( &frame, NULL );
	setFrame( frame );
}

void UIPulldownMenu::Draw( void ) {
	uipull_describe *item;
	float            x;
	float            width;
	float            height;
	int              i;

	x = 0;
	for ( i = 1; i <= m_desc.NumObjects(); i++ ) {
		item = m_desc.ObjectAt( i );
		width = getDescWidth( item );
		height = getDescHeight( item );
		if ( i == m_selected ) {
			m_font->setColor( m_highlightFgColor );
			if ( item->m_selectedMaterial ) {
				DrawPicStretched( x, 0, width, height, 0, 0, 1, 1, item->m_selectedMaterial->hMat );
			} else {
				DrawBox( x, 0, width, m_frame.size.height, m_highlightBgColor, 1.0f );
			}
		} else {
			m_font->setColor( m_foregroundColor );
		}

		if ( item->m_material ) {
			if ( i != m_selected ) {
				DrawPicStretched( x, 0, width, height, 0, 0, 1, 1, item->m_material->hMat );
			}
		} else {
			Print( m_font, x + 4.0f, 2.0f, item->title.c_str(), -1, 0, 0, 0, 1, 1 );
		}

		x += width;
	}
}

void UIPulldownMenu::MouseReleased( Event *ev ) {
	float        y;
	float        point[2];
	UIPopupMenu *menu;

	if ( this == uWinMan.getFirstResponder() ) {
		uWinMan.setFirstResponder( NULL );
		y = ev->GetFloat( 2 );
		point[0] = ev->GetFloat( 1 );
		point[1] = y;
		menu = MenuFromPoint( point );
		if ( menu ) {
			menu->MouseReleased( ev );
		}
	}

	if ( m_selected != -1 ) {
		m_submenu->Disconnect( this, W_Destroyed );
		delete m_submenu;
		m_selected = -1;
	}
}

void UIPulldownMenu::MouseDragged( Event *ev ) {
	uipull_describe *item;
	uipull_describe *found;
	UIPopupMenu     *menu;
	UIPopupMenu     *popup;
	float            x;
	float            width;
	int              hit;
	int              i;

	hit = -1;
	UIPoint2D point = MouseEventToClientPoint( ev );
	UIRect2D  frame( 0, 0, 0, 0 );
	found = NULL;
	if ( getClientFrame().contains( point ) ) {
		x = 2;
		for ( i = 1; i <= m_desc.NumObjects(); i++ ) {
			item = m_desc.ObjectAt( i );
			width = getDescWidth( item );
			if ( point.x >= x && width + x > point.x ) {
				frame = UIRect2D( x, 0, width, m_frame.size.height );
				hit = i;
				found = item;
				break;
			}

			x += width;
		}
	}

	if ( hit == m_selected || hit == -1 ) {
		if ( m_selected == -1 ) {
			return;
		}

		float menupoint[2];

		menupoint[0] = point.x + m_screenFrame.pos.x;
		menupoint[1] = point.y + m_screenFrame.pos.y;
		menu = MenuFromPoint( menupoint );
		if ( !menu ) {
			popup = m_submenu;
			while ( popup->m_submenuIndex != -1 ) {
				popup = popup->m_submenu;
			}

			popup->MouseMoved( ev );
			return;
		}

		popup = menu;
		while ( popup->m_parentMenu ) {
			popup = popup->m_parentMenu;
		}

		if ( popup == m_submenu ) {
			menu->MouseMoved( ev );
		}

		return;
	}

	if ( !found ) {
		return;
	}

	if ( m_selected != -1 ) {
		m_submenu->Disconnect( this, W_Destroyed );
		delete m_submenu;
	}

	m_selected = hit;
	m_submenu = new UIPopupMenu;
	frame.pos += m_screenFrame.pos;
	m_submenu->Create( &found->m_popupDesc, m_listener, &frame, 1, -1.0f );
	m_submenu->setHighlightBGColor( found->m_highlightBgColor );
	m_submenu->setHighlightFGColor( found->m_highlightFgColor );
	m_submenu->setBackgroundColor( found->m_bgColor, true );
	m_submenu->setForegroundColor( found->m_fgColor );
	m_submenu->Connect( this, W_Destroyed, EV_Pulldown_ChildKilled );
}

void UIPulldownMenu::HighlightBGColor( Event *ev ) {
	float r;
	float g;
	float b;

	r = ev->GetFloat( 1 );
	g = ev->GetFloat( 2 );
	b = ev->GetFloat( 3 );
	m_highlightBgColor = UColor( r, g, b, 1 );
}

void UIPulldownMenu::HighlightFGColor( Event *ev ) {
	float r;
	float g;
	float b;

	r = ev->GetFloat( 1 );
	g = ev->GetFloat( 2 );
	b = ev->GetFloat( 3 );
	m_highlightFgColor = UColor( r, g, b, 1 );
}

void UIPulldownMenu::setPopupHighlightBGColor( str name, UColor color ) {
	uipull_describe *item;

	item = getPulldown( name );
	if ( !item ) {
		return;
	}

	item->m_highlightBgColor = color;
}

void UIPulldownMenu::setPopupHighlightFGColor( str name, UColor color ) {
	uipull_describe *item;

	item = getPulldown( name );
	if ( !item ) {
		return;
	}

	item->m_highlightFgColor = color;
}

void UIPulldownMenu::setPopupBGColor( str name, UColor color ) {
	uipull_describe *item;

	item = getPulldown( name );
	if ( !item ) {
		return;
	}

	item->m_bgColor = color;
}

void UIPulldownMenu::setPopupFGColor( str name, UColor color ) {
	uipull_describe *item;

	item = getPulldown( name );
	if ( !item ) {
		return;
	}

	item->m_fgColor = color;
}

uipull_describe::uipull_describe()
	: m_highlightFgColor( 0, 0, 0, 1 ), m_highlightBgColor( 0, 0, 0, 1 ), m_fgColor( 0, 0, 0, 1 ), m_bgColor( 0, 0, 0, 1 ) {
	m_material = NULL;
	m_selectedMaterial = NULL;
	m_highlightFgColor = UWhite;
	m_highlightBgColor = UBlue;
	m_bgColor = UGrey;
	m_fgColor = UBlack;
}

UIPulldownMenu::UIPulldownMenu() : m_listener( 0 ),
								   m_selected( -1 ),
								   m_highlightBgColor( 0, 0, 0, 1 ),
								   m_highlightFgColor( 0, 0, 0, 1 ) {
	m_highlightBgColor = UBlue;
	m_highlightFgColor = UWhite;
}

void UIPulldownMenu::AddUIPopupDescribe( const char *title, uipopup_describe *desc ) {
	uipull_describe *item;

	item = getPulldown( title );
	if ( !item ) {
		item = new uipull_describe;
		item->title = title;
		m_desc.AddObject( item );
	}

	if ( item ) {
		item->m_popupDesc.AddObject( desc );
	}
}

void UIPulldownMenu::setPulldownShader( const char *name, UIReggedMaterial *shader ) {
	uipull_describe *item;

	item = getPulldown( name );
	if ( !item ) {
		item = new uipull_describe;
		item->title = name;
		m_desc.AddObject( item );
	}

	if ( item ) {
		item->m_material = shader;
	}

	Realign();
}

void UIPulldownMenu::setSelectedPulldownShader( const char *name, UIReggedMaterial *shader ) {
	uipull_describe *item;

	item = getPulldown( name );
	if ( !item ) {
		item = new uipull_describe;
		item->title = name;
		m_desc.AddObject( item );
	}

	if ( item ) {
		item->m_selectedMaterial = shader;
	}

	Realign();
}

void UIPulldownMenu::MousePressed( Event *ev ) {
	uWinMan.setFirstResponder( this );
	MouseDragged( ev );
}
