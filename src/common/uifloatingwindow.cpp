#include "uifloatingwindow.h"
#include "uiwindowmanager.h"
#include "uibutton.h"
#include "uiwidget3d.h"
int UIChildSpaceWidget::KeyEvent( int key, int time ) {
	if ( m_parent ) {
		return m_parent->KeyEvent( key, 0 );
	}

	return 0;
}

UIFloatingWindow::UIFloatingWindow()
	: m_clickOffset( 0, 0 ), m_dragging( false ), m_titleBgColor( 0, 0, 0, 1 ), m_titleFgColor( 0, 0, 0, 1 ), m_minimized( false ), m_lastClickPoint( -20, -20 ),
	  m_lastClickTime( -20000 ) {
	m_allowactivate = true;
	m_noRescale = true;
	m_closeButton = new UIButton;
	m_minimizeButton = new UIButton;
	m_childSpace = new UIChildSpaceWidget;
	m_closeButton->m_noRescale = true;
	m_minimizeButton->m_noRescale = true;
	m_childSpace->m_noRescale = true;
}

void UBorderColor::CreateSolidBorder( const UColor &color, int type ) {
	UColor c( color );

	switch ( type ) {
	case 0:
		c.ScaleColor( 2.0f / 3.0f );
		break;

	case 1:
		c.ScaleColor( 1.0f / 3.0f );
		break;

	case 2: {
		UColorHSV hsv( color );

		hsv.s = 0.75f * hsv.s;
		hsv.v = ( 4.0f / 3.0f ) * hsv.v;
		UColor rgb( hsv );
		c = rgb;
	}
		break;
	}

	m_dark = c;
	m_reallyDark = c;
	m_light = c;
}


CLASS_DECLARATION( UIWidget, UIChildSpaceWidget, NULL ) {
	{ NULL, NULL }
};

Event UIFloatingWindow::W_ClosePressed( "floatingwindow_close_pressed", EV_DEFAULT, NULL, NULL, "Signal that the window was closed" );

Event UIFloatingWindow::W_MinimizePressed( "floatingwindow_minimize_pressed", EV_DEFAULT, NULL, NULL, "Signal that the window was minimized" );

CLASS_DECLARATION( UIWidget, UIFloatingWindow, NULL ) {
	{ &W_LeftMouseDown, &UIFloatingWindow::Pressed },
	{ &W_LeftMouseDragged, &UIFloatingWindow::Dragged },
	{ &W_LeftMouseUp, &UIFloatingWindow::Released },
	{ &UIFloatingWindow::W_ClosePressed, &UIFloatingWindow::ClosePressed },
	{ &UIFloatingWindow::W_MinimizePressed, &UIFloatingWindow::MinimizePressed },
	{ &W_SizeChanged, &UIFloatingWindow::SizeChanged },
	{ &W_Activated, &UIFloatingWindow::OnActivated },
	{ NULL, NULL }
};

void UIFloatingWindow::Create( UIWidget *parent, const UIRect2D &rect, const char *title, const UColor &bgColor, const UColor &fgColor ) {
	m_titleBgColor = bgColor;
	m_titleFgColor = fgColor;
	setTitle( title );
	m_noRescale = true;
	InitFrame( parent, rect, BORDER_NONE, "courier-14" );
}

void UIFloatingWindow::FrameInitialized( void ) {
	m_closeButton->m_noRescale = true;
	m_closeButton->InitFrame( this, m_frame.size.width - 18.0, 2.0f, 16.0f, 16.0f, -1, "marlett" );
	m_closeButton->setTitle( str( "r" ) );

	m_minimizeButton->m_noRescale = true;
	m_minimizeButton->InitFrame( this, m_frame.size.width - 36.0, 2.0f, 16.0f, 16.0f, -1, "marlett" );
	m_minimizeButton->setTitle( str( "0" ) );

	m_closeButton->Connect( this, W_Button_Pressed, W_ClosePressed );
	m_minimizeButton->Connect( this, W_Button_Pressed, W_MinimizePressed );

	Connect( this, W_SizeChanged, W_SizeChanged );
	Connect( this, W_Activated, W_Activated );

	m_childSpace->m_noRescale = true;
	m_childSpace->InitFrame( this, 2.0f, 20.0f, m_frame.size.width - 4.0, m_frame.size.height - 22.0, BORDER_NONE, "courier-14" );
	m_childSpace->setTitle( str( "Child space" ) );
	m_childSpace->AllowActivate( true );
}

void UIFloatingWindow::Released( Event *ev ) {
	if ( m_dragging ) {
		uWinMan.setFirstResponder( NULL );
		m_dragging = false;
		OnActivated( NULL );
	}
}

void UIFloatingWindow::MinimizePressed( Event *ev ) {
	UISize2D size( 0, 0 );

	size = getSize();

	if ( m_minimized ) {
		m_minimized = false;
		size.height = m_restoredHeight;
		m_minimizeButton->setTitle( "0" );
	} else {
		m_minimized = true;
		m_restoredHeight = size.height;
		size.height = 20;
		m_minimizeButton->setTitle( "1" );
	}

	setSize( size );
	uWinMan.ActivateControl( this );
}

UIFloatingWindow::~UIFloatingWindow() {
	if ( m_minimizeButton ) {
		delete m_minimizeButton;
	}

	if ( m_closeButton ) {
		delete m_closeButton;
	}

	if ( m_childSpace ) {
		delete m_childSpace;
	}
}

void UIFloatingWindow::Draw( void ) {
	UColor       bgcolor( 0, 0, 0, 1 );
	UColor       fgcolor( 0, 0, 0, 1 );
	UColor       darker;
	UBorderColor border;
	float        height;

	if ( IsThisOrChildActive() ) {
		bgcolor = m_titleBgColor;
		fgcolor = m_titleFgColor;
		border.CreateSolidBorder( bgcolor, 2 );
	} else {
		bgcolor = UGrey;
		fgcolor = UBlack;
		darker.a = bgcolor.a;
		darker.r = bgcolor.r * ( 2.0f / 3.0f );
		darker.g = bgcolor.g * ( 2.0f / 3.0f );
		darker.b = bgcolor.b * ( 2.0f / 3.0f );

		border.m_dark = darker;
		border.m_reallyDark = darker;
		border.m_light = darker;
	}

	setForegroundColor( fgcolor );

	m_closeButton->setForegroundColor( fgcolor );
	m_closeButton->setBackgroundColor( bgcolor, true );

	m_minimizeButton->setForegroundColor( fgcolor );
	m_minimizeButton->setBackgroundColor( bgcolor, true );

	if ( !m_minimized ) {
		DrawBoxWithSolidBorder( getClientFrame(), UWhite, UGrey, 1, BOXSTYLE_BORDER, 1.0f );
	}

	height = 20.0 < m_frame.size.height ? 20.0f : m_frame.size.height;
	DrawBox( 0.0f, 0.0f, m_frame.size.width, height, bgcolor, 1.0f );

	height = 20.0 < m_frame.size.height ? 20.0f : m_frame.size.height;
	Draw3DBox( 0.0f, 0.0f, m_frame.size.width, height, 0, border, 1.0f );

	DrawTitle( 3.0f, 3.0f );
}

void UIFloatingWindow::Pressed( Event *ev ) {
	float dx;
	float dy;

	m_clickOffset = MouseEventToClientPoint( ev );
	if ( uii.realtime - 500 < m_lastClickTime ) {
		dx = m_lastClickPoint.x - m_clickOffset.x;
		dy = m_lastClickPoint.y - m_clickOffset.y;
		if ( ( fabs( dx ) <= 2.0 ) && ( fabs( dy ) <= 2.0 ) ) {
			Event minimize( W_MinimizePressed );

			ProcessEvent( minimize );
			m_lastClickTime = -20000;
		} else {
			m_lastClickTime = uii.realtime;
		}
	} else {
		m_lastClickTime = uii.realtime;
	}

	m_lastClickPoint = m_clickOffset;
	if ( m_clickOffset.y > 18.0f ) {
		return;
	}

	uWinMan.setFirstResponder( this );
	m_dragging = true;
}

void UIFloatingWindow::Dragged( Event *ev ) {
	if ( m_dragging ) {
		UIPoint2D point = MouseEventToClientPoint( ev );
		UIPoint2D delta = point - m_clickOffset;
		UIPoint2D pos = delta;

		pos += m_frame.pos;
		setFrame( UIRect2D( pos, getSize() ) );
	}
}

void UIFloatingWindow::OnActivated( Event *ev ) {
	UIWidget *widget;

	if ( IsActive() && m_childSpace->getFirstChild() ) {
		for ( widget = m_childSpace->getFirstChild(); widget; widget = m_childSpace->getNextChild( widget ) ) {
			if ( widget->CanActivate() ) {
				uWinMan.ActivateControl( widget );
				return;
			}
		}
	}
}

void UIFloatingWindow::ClosePressed( Event *ev ) {
	PostEvent( EV_Remove, 0 );
}

void UIFloatingWindow::SizeChanged( Event *ev ) {
	UIRect2D rect( 2.0f, 20.0f, m_frame.size.width - 4.0, m_frame.size.height - 22.0 );

	if ( !( rect.size.width <= 0 ) && !( rect.size.height <= 0 ) ) {
		m_childSpace->setFrame( rect );
		m_closeButton->setFrame( UIRect2D( m_frame.size.width - 18.0, 2.0f, 16.0f, 16.0f ) );
		m_minimizeButton->setFrame( UIRect2D( m_frame.size.width - 36.0, 2.0f, 16.0f, 16.0f ) );
	}
}
