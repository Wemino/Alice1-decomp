#include "uivertscroll.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"

Event W_Scrollbar_Positioned( "scrollbar_positioned", EV_DEFAULT, "i", "new_position", "Signaled when the user scrolls the view" );
Event EV_Scrollbar_Scroll( "_scrollbar_scroll", EV_DEFAULT, "ii", "scrollrate autorepeat", "scroll the scrollbar, at the specified rate.\nThe autorepeat is used for autoscrolling with the mouse button held down" );

UIVertScroll::UIVertScroll() : m_numItems( 0 ),
							   m_pageHeight( 0 ),
							   m_topItem( 0 ),
							   m_marlett( "marlett" ),
							   m_pressedButton( VS_NONE ),
							   m_thumbRect( 0, 0, 0, 0 ),
							   m_frameInitialized( false ),
							   m_thumbColor( 0, 0.5f, 1, 1 ),
							   m_borderColor( UBlack ) {
	m_arrowMaterial = uWinMan.RegisterShader( "ui/control/slider2_top.tga" );
	m_thumbMaterial = uWinMan.RegisterShader( "ui/control/slider2_indicator.tga" );
	m_barMaterial = uWinMan.RegisterShader( "ui/control/slider2_bar.tga" );
}

bool UIVertScroll::AttemptScrollTo( int position ) {
	int max;

	if ( position < 0 ) {
		position = 0;
	}

	max = m_numItems - m_pageHeight;

	if ( max < 0 ) {
		max = 0;
	}

	if ( position > max ) {
		position = max;
	}

	if ( position == m_topItem ) {
		return false;
	}

	m_topItem = position;

	Event ev( W_Scrollbar_Positioned );
	ev.AddInteger( m_topItem );
	SendSignal( ev );

	return true;
}

void UIVertScroll::MouseDown( Event *ev ) {
	float  x;
	float  y;
	int    amount;
	Event *event;

	x = ev->GetFloat( 1 );
	y = ev->GetFloat( 2 );
	UIPoint2D point( x, y );
	point -= m_screenFrame.pos;
	m_pressedButton = VS_NONE;

	if ( point.x < 0 || point.y < 0 || point.x > m_frame.size.width || point.y > m_frame.size.height ) {
		return;
	}

	amount = m_pageHeight;

	if ( m_numItems <= amount ) {
		return;
	}

	if ( point.y < 16 ) {
		m_pressedButton = VS_UP_ARROW;
		amount = -1;
	} else if ( point.y > m_frame.size.height - 16 ) {
		m_pressedButton = VS_DOWN_ARROW;
		amount = 1;
	} else if ( m_thumbRect.pos.y > point.y ) {
		m_pressedButton = VS_PAGE_UP;
		amount = -amount;
	} else if ( point.y >= m_thumbRect.pos.y + m_thumbRect.size.height ) {
		m_pressedButton = VS_PAGE_DOWN;
	} else {
		m_pressedButton = VS_THUMB;
		m_dragThumbOffset = m_topItem - getItemFromHeight( point.y );
		m_dragStartItem = m_topItem;
		uWinMan.setFirstResponder( this );
		amount = 0;
	}

	if ( amount == 0 ) {
		return;
	}

	event = new Event( EV_Scrollbar_Scroll );
	event->AddInteger( amount );
	event->AddInteger( 0 );
	CancelEventsOfType( EV_Scrollbar_Scroll );
	PostEvent( event, 0 );
	uWinMan.setFirstResponder( this );
}

void UIVertScroll::MouseDragged( Event *ev ) {
	UIPoint2D point( 0, 0 );

	if ( m_pressedButton == VS_THUMB ) {
		point.x = ev->GetFloat( 1 );
		point.y = ev->GetFloat( 2 );
		point.x -= m_screenFrame.pos.x;
		point.y -= m_screenFrame.pos.y;

		if ( point.x < -24.0f || point.x > m_frame.size.width + 24 ) {
			AttemptScrollTo( m_dragStartItem );
		} else {
			AttemptScrollTo( m_dragThumbOffset + getItemFromHeight( point.y ) );
		}
	}
}

void UIVertScroll::Scroll( Event *ev ) {
	float  rate;
	Event *event;

	if ( AttemptScrollTo( m_topItem + ev->GetInteger( 1 ) ) ) {
		if ( ev->GetInteger( 2 ) ) {
			rate = 0.1f;
		} else {
			rate = 0.2f;
		}

		event = new Event( EV_Scrollbar_Scroll );
		event->AddInteger( ev->GetInteger( 1 ) );
		event->AddInteger( 0 );
		PostEvent( event, rate );
	}
}

CLASS_DECLARATION( UIWidget, UIVertScroll, NULL ) {
	{ &W_LeftMouseDown, &UIVertScroll::MouseDown },
	{ &W_LeftMouseUp, &UIVertScroll::MouseUp },
	{ &W_LeftMouseDragged, &UIVertScroll::MouseDragged },
	{ &W_MouseEntered, &UIVertScroll::MouseEnter },
	{ &W_MouseExited, &UIVertScroll::MouseLeave },
	{ &EV_Scrollbar_Scroll, &UIVertScroll::Scroll },
	{ NULL, NULL }
};
void UIVertScroll::DrawArrow( float y, const char *arrow, bool pressed ) {
	UIRect2D rect( 0, y, m_frame.size.width, 16 );
	UColor   fill( m_backgroundColor );
	float    rgba[4];

	rgba[0] = 1;
	rgba[1] = 1;
	rgba[2] = 1;
	rgba[3] = 1;

	m_marlett.setColor( m_foregroundColor );

	if ( m_numItems <= m_pageHeight ) {
		m_marlett.setColor( m_border_color.m_dark );
	} else if ( pressed ) {
		fill = m_border_color.m_dark;

		if ( m_backgroundColor.r == 0 && m_backgroundColor.g == 0 && m_backgroundColor.b == 0 ) {
			m_marlett.setColor( UGrey );
		} else {
			m_marlett.setColor( m_border_color.m_light );
		}
	}

	DrawBoxWithSolidBorder( rect, fill, m_borderColor, 1, BOXSTYLE_FILL | BOXSTYLE_BORDER, m_screenAlpha );

	if ( isScrollable() ) {
		DrawMac3DBox( rect, pressed, m_border_color, 1, m_screenAlpha );
	}

	uii.SetColor( rgba );

	if ( arrow[0] == '5' ) {
		DrawPicStretched( rect.pos.x, rect.pos.y, rect.size.width, rect.size.height, 0, 0, 1, 1, m_arrowMaterial->hMat );
	} else {
		DrawPicStretched( rect.pos.x, rect.pos.y, rect.size.width, rect.size.height, 1, 1, 0, 0, m_arrowMaterial->hMat );
	}
}

void UIVertScroll::DrawThumb( void ) {
	UIRect2D area( 0, 16, m_frame.size.width, m_frame.size.height - 32 );
	float    rgba[4];
	float    total;
	float    height;
	float    over;

	total = m_numItems;
	height = max( 6, ( m_pageHeight * area.size.height ) / total );

	rgba[0] = 1;
	rgba[1] = 1;
	rgba[2] = 1;
	rgba[3] = 1;

	m_thumbRect = UIRect2D( 0, ( area.size.height * m_topItem ) / total, area.size.width, height );

	over = ( m_thumbRect.pos.y + m_thumbRect.size.height ) - area.size.height;

	if ( over > 0 ) {
		m_thumbRect.pos.y -= over;
	}

	m_thumbRect.pos.y += area.pos.y;

	uii.SetColor( rgba );
	DrawPicStretched( m_thumbRect.pos.x, m_thumbRect.pos.y, m_thumbRect.size.width, m_thumbRect.size.height, 0, 0, 1, 1, m_thumbMaterial->hMat );
}

void UIVertScroll::Draw( void ) {
	UIRect2D area;
	float    rgba[4];

	rgba[0] = 1;
	rgba[1] = 1;
	rgba[2] = 1;
	rgba[3] = 1;

	area = getClientFrame();
	area.pos.y += 16;
	area.size.height -= 32;
	uii.SetColor( rgba );
	DrawPicStretched( area.pos.x, area.pos.y, area.size.width, area.size.height, 0, 0, 1, 1, m_barMaterial->hMat );
	DrawArrow( 0, "5", m_pressedButton == VS_UP_ARROW );
	DrawArrow( m_frame.size.height - 16, "6", m_pressedButton == VS_DOWN_ARROW );

	if ( isScrollable() ) {
		DrawThumb();
	}
}

int UIVertScroll::getItemFromHeight( float y ) {
	y -= 16;

	return (int)( ( y * m_numItems ) / ( m_frame.size.height - 32 ) );
}

void UIVertScroll::MouseUp( Event *ev ) {
	CancelEventsOfType( EV_Scrollbar_Scroll );

	if ( uWinMan.getFirstResponder() == this ) {
		uWinMan.setFirstResponder( NULL );
	}

	m_pressedButton = VS_NONE;
}

void UIVertScroll::InitFrameAlignRight( UIWidget *parent ) {
	UIRect2D client = parent->getClientFrame();
	UIRect2D rect( client.getMaxX() - 16, 0, 16, client.size.height );

	if ( m_frameInitialized ) {
		setFrame( rect );
	} else {
		InitFrame( parent, rect.pos.x, rect.pos.y, rect.size.width, rect.size.height, -1, "courier-14" );
		m_frameInitialized = true;
	}
}

void UIVertScroll::MouseEnter( Event *ev ) {
	uWinMan.ActivateControl( this );
}

void UIVertScroll::MouseLeave( Event *ev ) {
}


UColor &( UColor::*UColor_plusEquals )( const UColor &c ) = &UColor::operator+=;
