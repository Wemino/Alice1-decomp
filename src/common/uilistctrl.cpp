#include <cmath>
#include "uilistctrl.h"
#include "uiwindowmanager.h"
#include "uivertscroll.h"
#include "uiwidget3d.h"

UIListCtrl *UIListCtrl::s_qsortobject;
int         UIListCtrl::s_qsortcolumn;
bool        UIListCtrl::s_qsortreverse;

float listctrl_header_margin_x = 2.0f;
float listctrl_header_margin_y = 2.0f;

UIListCtrl::UIListCtrl() {
	m_clickPoint.x = 0;
	m_clickPoint.y = 0;
	m_resizingColumn = 0;
	Connect( this, W_SizeChanged, W_SizeChanged );
}

void UIListCtrl::DrawColumns( void ) {
	int          i;
	int          x;
	int          height;
	double       fontheight;
	UColor       bgcolor;
	UColor       bordercolor;
	columndef_t *column;

	x = 0;
	fontheight = m_font->getHeight();
	height = (int)( fontheight + ( listctrl_header_margin_y + listctrl_header_margin_y ) );
	bgcolor.r = UGrey.r;
	bgcolor.g = UGrey.g;
	bgcolor.b = UGrey.b;
	bordercolor.r = UBlack.r;
	bordercolor.g = UBlack.g;
	bordercolor.b = UBlack.b;
	bordercolor.a = m_screenAlpha;
	bgcolor.a = m_screenAlpha;
	m_font->setColor( bordercolor );
	for ( i = 1; i <= m_columnlist.NumObjects(); i++ ) {
		column = &m_columnlist.ObjectAt( i );
		int      w = column->m_width + 1;
		UIRect2D rect;
		rect.pos.x = x;
		rect.pos.y = 0;
		rect.size.width = w;
		rect.size.height = height;
		DrawBoxWithSolidBorder( rect, bgcolor, bordercolor, 1, BOXSTYLE_FILL | BOXSTYLE_BORDER, m_screenAlpha );
		Print( m_font, x + listctrl_header_margin_x, listctrl_header_margin_y, column->m_title.c_str(), -1, 0, 0, 0, 1, 1 );
		x += column->m_width;
	}

	if ( x < m_frame.size.width ) {
		UIRect2D rect( x, 0, ( m_frame.size.width - x ) + 1.0f, height );
		DrawBoxWithSolidBorder( rect, bgcolor, bordercolor, 1, BOXSTYLE_FILL | BOXSTYLE_BORDER, m_screenAlpha );
	}
}

void UIListCtrl::DrawContent( void ) {
	int             row;
	int             col;
	int             fontHeight;
	int             rowTop;
	int             x;
	float           fy;
	UIListCtrlItem *item;
	columndef_t    *column;
	UColor         *rowBg;
	UColor         *rowFg;

	fontHeight = m_font->getHeight();
	rowTop = getHeaderHeight();
	UColor selectedBg;
	UColor selectedFg;
	UColor normalBg;
	UColor normalFg;

	selectedBg.r = UBlue.r;
	selectedBg.g = UBlue.g;
	selectedBg.b = UBlue.b;
	selectedFg.r = UYellow.r;
	selectedFg.g = UYellow.g;
	selectedFg.b = UYellow.b;
	normalBg.r = m_backgroundColor.r;
	normalBg.g = m_backgroundColor.g;
	normalBg.b = m_backgroundColor.b;
	normalFg.r = m_foregroundColor.r;
	normalFg.g = m_foregroundColor.g;
	normalFg.b = m_foregroundColor.b;
	selectedBg.a = m_screenAlpha;
	selectedFg.a = m_screenAlpha;
	normalBg.a = m_screenAlpha;
	normalFg.a = m_screenAlpha;

	for ( row = m_vertScroll->m_topItem + 1; row <= m_itemlist.NumObjects(); row++, rowTop += fontHeight ) {
		item = m_itemlist.ObjectAt( row );
		x = 0;
		if ( row == m_currentItem ) {
			rowBg = &selectedBg;
			rowFg = &selectedFg;
		} else {
			rowBg = &normalBg;
			rowFg = &normalFg;
		}

		m_font->setColor( *rowFg );
		fy = rowTop;
		if ( fy > m_frame.size.height ) {
			break;
		}

		for ( col = 1; col <= m_columnlist.NumObjects(); col++ ) {
			column = &m_columnlist.ObjectAt( col );
			UIRect2D rect( x, fy, column->m_width, fontHeight );

			switch ( item->getListItemType( column->m_name ) ) {
			case 0:
				DrawBox( rect, *rowBg, m_screenAlpha );
				Print( m_font, rect.pos.x, rect.pos.y, item->getListItemString( column->m_name ).c_str(), -1, 0, 0, 0, 1, 1 );
				break;

			case 1:
				item->DrawListItem( column->m_name, rect, row == m_currentItem );
				break;
			}

			x += column->m_width;
		}

		if ( x < m_frame.size.width ) {
			DrawBox( x, fy, m_frame.size.width - x, fontHeight, *rowBg, m_screenAlpha );
		}
	}
}

void UIListCtrl::AddColumn( str title, int name, int width, bool numeric, bool reverse_sort ) {
	columndef_t column;

	column.m_title = title;
	column.m_name = name;
	column.m_width = width;
	column.m_numeric = numeric;
	column.m_reverseSort = reverse_sort;
	m_columnlist.AddObject( column );
}

void UIListCtrl::RemoveAllColumns( void ) {
	m_columnlist.ClearObjectList();
}

void UIListCtrl::MousePressed( Event *ev ) {
	UIPoint2D    point = MouseEventToClientPoint( ev );
	int          column;
	int          columnend;
	int          hit;
	int          end;
	int          i;
	int          width;
	int          top;
	columndef_t *col;
	float        dx;
	float        dy;

	if ( m_clickSound.length() ) {
		uii.StartLocalSound( m_clickSound.c_str() );
	}

	if ( point.y < getHeaderHeight() ) {
		column = 0;
		columnend = 0;
		hit = 0;
		end = 0;
		for ( i = 1; i <= m_columnlist.NumObjects(); i++ ) {
			width = m_columnlist.ObjectAt( i ).m_width;
			end += width;
			if ( abs( end - point.x ) <= 2.0f ) {
				column = i;
				columnend = end;
			} else if ( point.x > end - width && end > point.x ) {
				hit = i;
			}
		}

		if ( column ) {
			col = &m_columnlist.ObjectAt( column );
			m_resizingColumn = column;
			m_resizeOffset = columnend - col->m_width;
			uWinMan.setFirstResponder( this );
		} else if ( hit ) {
			SortByColumn( m_columnlist.ObjectAt( hit ).m_name );
		}
	} else {
		top = m_vertScroll->m_topItem;
		TrySelectItem( top + (int)( ( point.y - getHeaderHeight() ) / m_font->getHeight() ) + 1 );
		if ( m_clickTime + 500 > uii.realtime && m_currentItem == m_clickItem ) {
			dx = m_clickPoint.x - point.x;
			dy = m_clickPoint.y - point.y;
			if ( abs( dx ) <= 2.0f && abs( dy ) <= 2.0f ) {
				Event doubleclicked( EV_UIListBase_ItemDoubleClicked );

				doubleclicked.AddInteger( m_currentItem );
				SendSignal( doubleclicked );
				m_clickTime = 0;
				return;
			}
		}

		m_clickTime = uii.realtime;
		m_clickItem = m_currentItem;
		m_clickPoint = point;
	}
}

void UIListCtrl::Draw( void ) {
	DrawColumns();
	DrawContent();
}

int UIListCtrl::FindItem( UIListCtrlItem *item ) {
	return m_itemlist.IndexOfObject( item );
}

void UIListCtrl::DeleteItem( int index ) {
	m_itemlist.RemoveObjectAt( index );
	m_vertScroll->m_numItems = m_itemlist.NumObjects();
	if ( m_currentItem > getNumItems() ) {
		TrySelectItem( getNumItems() );
	}
}

void UIListCtrl::DeleteAllItems( void ) {
	m_itemlist.ClearObjectList();
	m_currentItem = 0;
	m_vertScroll->m_numItems = 0;
	m_vertScroll->m_topItem = 0;
}

void UIListCtrl::OnSizeChanged( Event *ev ) {
	float header;

	if ( m_vertScroll ) {
		header = getHeaderHeight();
		m_vertScroll->InitFrame( this, m_frame.size.width - 16.0, 0, 16, m_frame.size.height, -1, "courier-14" );
		m_vertScroll->m_pageHeight = (int)( ( m_frame.size.height - header ) / (double)m_font->getHeight() );
		m_vertScroll->m_numItems = m_itemlist.NumObjects();
	}
}

void UIListCtrl::MouseDragged( Event *ev ) {
	UIPoint2D    point = MouseEventToClientPoint( ev );
	columndef_t *column;
	int          width;

	if ( m_resizingColumn ) {
		column = &m_columnlist.ObjectAt( m_resizingColumn );
		width = (int)( point.x - m_resizeOffset );
		if ( width >= 600 ) {
			width = 600;
		}

		column->m_width = ( width <= 0 ) ? 0 : width;
	}
}

int UIListCtrl::StringCompareFunction( const UIListCtrlItem *i1, const UIListCtrlItem *i2, int columnname ) {
	if ( ( (UIListCtrlItem *)i1 )->getListItemType( columnname ) || ( (UIListCtrlItem *)i2 )->getListItemType( columnname ) ) {
		return 0;
	}

	return str::icmp( ( (UIListCtrlItem *)i1 )->getListItemString( columnname ).c_str(), ( (UIListCtrlItem *)i2 )->getListItemString( columnname ).c_str() );
}

void UIListCtrl::SortByColumn( int column ) {
	int             i;
	bool            numeric;
	bool            reverse;
	bool            visible;
	UIListCtrlItem *selected;

	selected = NULL;
	visible = false;
	for ( i = 1; i <= m_columnlist.NumObjects(); i++ ) {
		if ( m_columnlist.ObjectAt( i ).m_name == column ) {
			numeric = m_columnlist.ObjectAt( i ).m_numeric;
			reverse = m_columnlist.ObjectAt( i ).m_reverseSort;
			s_qsortcolumn = column;
			s_qsortobject = this;
			s_qsortreverse = reverse;
			if ( m_currentItem ) {
				selected = m_itemlist.ObjectAt( m_currentItem );
				visible = ( m_currentItem >= m_vertScroll->m_topItem + 1 ) && ( m_currentItem <= m_vertScroll->m_topItem + m_vertScroll->m_pageHeight );
			}

			if ( numeric ) {
				SetCompareFunction( StringNumberCompareFunction );
			} else {
				SetCompareFunction( StringCompareFunction );
			}

			m_itemlist.Sort( QsortCompare );
			if ( selected ) {
				if ( visible ) {
					TrySelectItem( FindItem( selected ) );
				} else {
					m_currentItem = FindItem( selected );
				}
			}

			return;
		}
	}
}

UIListCtrlItem *UIListCtrl::GetItem( int item ) {
	return m_itemlist.ObjectAt( item );
}

void UIListCtrl::AddItem( UIListCtrlItem *item ) {
	m_itemlist.AddObject( item );
	m_vertScroll->m_numItems = m_itemlist.NumObjects();
}

void UIListCtrl::InsertItem( UIListCtrlItem *item, int position ) {
	UIListCtrlItem *empty;
	int             i;

	if ( ( position < 1 ) || ( position > m_itemlist.NumObjects() ) ) {
		m_itemlist.AddObject( item );
		m_vertScroll->m_numItems = m_itemlist.NumObjects();
	} else {
		empty = NULL;
		m_itemlist.AddObject( empty );
		for ( i = m_itemlist.NumObjects(); i > position; i++ ) {
			m_itemlist.SetObjectAt( i, m_itemlist.ObjectAt( i - 1 ) );
		}

		m_itemlist.SetObjectAt( position, item );
	}

	m_vertScroll->m_numItems = m_itemlist.NumObjects();
}

void UIListCtrl::FrameInitialized( void ) {
	UIListBase::FrameInitialized();
	OnSizeChanged( NULL );
}

CLASS_DECLARATION( UIListBase, UIListCtrl, NULL ) {
	{ &W_SizeChanged, &UIListCtrl::OnSizeChanged },
	{ &W_LeftMouseDown, &UIListCtrl::MousePressed },
	{ &W_LeftMouseUp, &UIListCtrl::MouseReleased },
	{ &W_LeftMouseDragged, &UIListCtrl::MouseDragged },
	{ &W_MouseEntered, &UIListCtrl::MouseEntered },
	{ NULL, NULL }
};

class UIRegion2D {
public:
	UIPoint2D pos;
	UISize2D  size;

	UIRegion2D &ClearSize( void );
};

UIRegion2D &UIRegion2D::ClearSize( void ) {
	size.width = 0;
	size.height = 0;
	return *this;
}

void UIListCtrl::MouseEntered( Event *ev ) {
	uWinMan.ActivateControl( this );
}

void UIListCtrl::MouseReleased( Event *ev ) {
	m_resizingColumn = 0;
	if ( uWinMan.getFirstResponder() == this ) {
		uWinMan.setFirstResponder( NULL );
	}
}

int UIListCtrl::getHeaderHeight( void ) {
	if ( m_font ) {
		double height = m_font->getHeight();

		return (int)( height + ( listctrl_header_margin_y + listctrl_header_margin_y ) );
	}

	return (int)( ( listctrl_header_margin_y + listctrl_header_margin_y ) + 8.0 );
}

int UIListCtrl::StringNumberCompareFunction( const UIListCtrlItem *i1, const UIListCtrlItem *i2, int columnname ) {
	int val1;
	int val2;

	val1 = ( (UIListCtrlItem *)i1 )->getListItemValue( columnname );
	val2 = ( (UIListCtrlItem *)i2 )->getListItemValue( columnname );

	if ( val1 < val2 ) {
		return -1;
	}

	return val1 > val2;
}

int UIListCtrl::QsortCompare( const void *e1, const void *e2 ) {
	int val;

	val = s_qsortobject->m_comparefunction( *(UIListCtrlItem **)e1, *(UIListCtrlItem **)e2, s_qsortcolumn );
	if ( s_qsortreverse ) {
		val = -val;
	}

	return val;
}
