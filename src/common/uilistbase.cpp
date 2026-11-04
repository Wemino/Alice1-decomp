#include "uilistbase.h"
#include "uivertscroll.h"
#include "keycodes.h"
#include "uilistbox.h"
#include "uilist.h"
#include "uiwidget3d.h"

Event EV_UIListBase_ItemSelected
	(
	"listbase_item_selected",
	EV_DEFAULT,
	"i",
	"index",
	"Signaled when an item is selected"
	);

Event EV_UIListBase_ItemDoubleClicked
	(
	"listbase_item_doubleclicked",
	EV_DEFAULT,
	"i",
	"index",
	"Signaled when an item is double clicked"
	);

Event EV_Layout_AddListItem
	(
	"additem",
	EV_DEFAULT,
	"s",
	"itemname",
	"Add an item to the list"
	);

CLASS_DECLARATION( UIWidget, UIListBase, NULL ) {
	{ NULL, NULL }
};
class UIGridCell {
public:
	UIPoint2D pos;
	UISize2D  size;

	UIGridCell();
};

UIGridCell::UIGridCell() {
	size.height = size.width = 0;
}


int UIListBase::getNumItems( void ) {
	return -1;
}

UIListBox::UIListBox() {
	m_clickPoint.x = 0;
	m_clickPoint.y = 0;
}

void UIListBox::FrameInitialized( void ) {
	UIListBase::FrameInitialized();
	m_vertScroll->m_pageHeight = (int)( m_frame.size.height / m_font->getHeight() );
	m_vertScroll->m_numItems = m_itemlist.NumObjects();
}

void UIListBox::Draw( void ) {
	UColor bar( 0, 1, 1, 1 );
	UColor black = UBlack;
	UColor white = UWhite;
	int    i;
	float  y;

	i = m_vertScroll->m_topItem + 1;
	y = 0;
	while ( y < m_frame.size.height ) {
		if ( i > m_itemlist.NumObjects() ) {
			break;
		}

		if ( i == m_currentItem ) {
			DrawBox( 0, y, m_frame.size.width - 16.0, m_font->getHeight(), bar, 1 );
			m_font->setColor( black );
		} else {
			m_font->setColor( m_foregroundColor );
		}

		Print( m_font, m_indent, y, m_itemlist.ObjectAt( i ).m_displayName.c_str(), -1, 0, 0, 0, 1, 1 );
		if ( i == m_currentItem ) {
			DrawBoxWithSolidBorder( UIRect2D( 0, y, m_frame.size.width - 16.0, m_font->getHeight() ), UWhite, white, 1, BOXSTYLE_BORDER, 0.5 );
		}

		y += m_font->getHeight();
		i++;
	}
}

void UIListBox::DeleteItem( int index ) {
	m_itemlist.RemoveObjectAt( index );
	m_vertScroll->m_numItems = m_itemlist.NumObjects();
	if ( m_currentItem > getNumItems() ) {
		TrySelectItem( getNumItems() );
	}
}

str UIListBox::getItemText( int index ) {
	if ( ( index > 0 ) && ( index <= getNumItems() ) ) {
		return m_itemlist.ObjectAt( index ).m_displayName;
	}

	return str( "" );
}

void UIListBox::AddItem( const char *item, const char *alias ) {
	m_itemlist.AddObject( UIListItem( item, NULL ) );
	if ( !m_currentItem ) {
		m_currentItem = 1;
	}

	m_vertScroll->m_numItems = m_itemlist.NumObjects();
}

void UIListBase::TrySelectItem( int index ) {
	int num;
	int old;

	num = getNumItems();
	if ( !num ) {
		m_currentItem = num;
		return;
	}

	old = m_currentItem;
	if ( old != index ) {
		m_currentItem = index;
		if ( index > num ) {
			m_currentItem = num;
		}

		if ( m_currentItem < 1 ) {
			m_currentItem = 1;
		}

		if ( old != m_currentItem ) {
			Event ev( EV_UIListBase_ItemSelected );

			ev.AddInteger( m_currentItem );
			SendSignal( ev );
		}
	}

	if ( m_currentItem < m_vertScroll->m_topItem + 1 ) {
		m_vertScroll->m_topItem = m_currentItem - 1;
	}

	if ( m_currentItem >= m_vertScroll->m_pageHeight + m_vertScroll->m_topItem + 1 ) {
		m_vertScroll->m_topItem = m_currentItem - m_vertScroll->m_pageHeight;
	}
}

void UIListBox::TrySelectItem( int index ) {
	UIListBase::TrySelectItem( index );
	if ( getNumItems() ) {
		if ( m_cvarName.length() ) {
			uii.Cvar_Set( m_cvarName.c_str(), m_itemlist.ObjectAt( m_currentItem ).m_value.c_str() );
		}
	}
}

void UIListBox::MousePressed( Event *ev ) {
	UIListBoxPoint pt;
	float          px;
	float          py;
	float          dx;
	float          dy;
	int            top;

	px = ev->GetFloat( 1 );
	py = ev->GetFloat( 2 );
	top = m_vertScroll->m_topItem;
	pt.x = px - m_screenFrame.pos.x;
	pt.y = py - m_screenFrame.pos.y;
	TrySelectItem( (int)( ( top + 1 ) + pt.y / m_font->getHeight() ) );
	if ( ( m_clickTime + 500 > uii.realtime ) && ( m_currentItem == m_clickItem ) ) {
		dx = m_clickPoint.x - pt.x;
		dy = m_clickPoint.y - pt.y;
		if ( ( fabs( dx ) <= 2.0 ) && ( fabs( dy ) <= 2.0 ) ) {
			Event event( EV_UIListBase_ItemDoubleClicked );

			event.AddInteger( m_currentItem );
			SendSignal( event );
			if ( m_commandHandler ) {
				m_commandHandler( m_itemlist.ObjectAt( m_currentItem ).m_displayName.c_str(), NULL );
			}

			m_clickTime = 0;
			return;
		}
	}

	m_clickTime = uii.realtime;
	m_clickItem = m_currentItem;
	m_clickPoint = pt;
}

void UIListBox::DeleteAllItems( void ) {
	m_itemlist.ClearObjectList();
	m_currentItem = 0;
	m_vertScroll->m_numItems = 0;
	m_vertScroll->m_topItem = 0;
}

void UIListBox::LayoutAddListItem( Event *ev ) {
	if ( ev->NumArgs() > 1 ) {
		AddItem( ev->GetString( 1 ), ev->GetString( 2 ) );
	} else {
		AddItem( ev->GetString( 1 ), NULL );
	}
}

void UIListBox::MouseReleased( Event *ev ) {
}

CLASS_DECLARATION( UIListBase, UIListBox, NULL ) {
	{ &W_LeftMouseDown, &UIListBox::MousePressed },
	{ &W_LeftMouseUp, &UIListBox::MouseReleased },
	{ &EV_Layout_AddListItem, &UIListBox::LayoutAddListItem },
	{ NULL, NULL }
};
UIListBase::UIListBase() {
	m_currentItem = 0;
	m_vertScroll = NULL;
	AllowActivate( true );
}

void UIListBase::DeleteAllItems( void ) {
}

void UIListBase::DeleteItem( int index ) {
}

void UIListBase::FrameInitialized( void ) {
	m_vertScroll = new UIVertScroll;
	m_vertScroll->InitFrame( this, m_frame.size.width - 16.0, 0, 16, m_frame.size.height, -1, "courier-14" );
	m_vertScroll->m_topItem = 0;
}

int UIListBase::KeyEvent( int key, int time ) {
	int delta;
	int result;

	delta = 0;
	result = 0;
	switch ( key ) {
	case K_DOWNARROW:
	case K_RIGHTARROW:
		delta = 1;
		result = 1;
		break;

	case K_UPARROW:
	case K_LEFTARROW:
		delta = -1;
		result = 1;
		break;

	case K_MWHEELUP:
		m_vertScroll->AttemptScrollTo( m_vertScroll->m_topItem - 2 );
		result = 1;
		break;

	case K_MWHEELDOWN:
		m_vertScroll->AttemptScrollTo( m_vertScroll->m_topItem + 2 );
		result = 1;
		break;

	case K_HOME:
		TrySelectItem( 1 );
		result = 1;
		break;

	case K_END:
		TrySelectItem( getNumItems() );
		result = 1;
		break;

	case K_PGUP:
		if ( m_currentItem - 1 != m_vertScroll->m_topItem ) {
			TrySelectItem( m_vertScroll->m_topItem + 1 );
		} else {
			delta = -m_vertScroll->m_pageHeight;
		}
		result = 1;
		break;

	case K_PGDN:
		if ( m_currentItem != m_vertScroll->m_topItem + m_vertScroll->m_pageHeight ) {
			TrySelectItem( m_vertScroll->m_topItem + m_vertScroll->m_pageHeight );
		} else {
			delta = m_vertScroll->m_pageHeight;
		}
		result = 1;
		break;
	}

	if ( delta ) {
		TrySelectItem( m_currentItem + delta );
	}

	return result;
}


int UIListBox::getNumItems( void ) {
	return m_itemlist.NumObjects();
}
