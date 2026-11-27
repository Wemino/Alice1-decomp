#include "uistatusbar.h"
#include "uiwindowmanager.h"

void UIWindowSizer::setTargetWidget( UIWidget *w ) {
	m_targetWidget = w;
}

UIWidget *UIWindowSizer::getTargetWidget( void ) {
	return m_targetWidget;
}

CLASS_DECLARATION( UIWidget, UIWindowSizer, NULL ) {
	{ &W_LeftMouseDown, &UIWindowSizer::MouseDown },
	{ &W_LeftMouseUp, &UIWindowSizer::MouseUp },
	{ &W_LeftMouseDragged, &UIWindowSizer::MouseDragged },
	{ NULL, NULL }
};

UIWindowSizer::UIWindowSizer() : m_targetWidget( NULL ), m_dragging( 0 ), m_dragStart( 0, 0 ) {
}

UIWindowSizer::UIWindowSizer( UIWidget *w ) : m_dragging( 0 ), m_dragStart( 0, 0 ) {
	m_targetWidget = w;
}

void UIWindowSizer::FrameInitialized( void ) {
	setFont( "marlett" );
}

void UIWindowSizer::Draw( void ) {
	m_font->setColor( UWhite );
	Print( m_font, 0, 0, "o", -1, 0, 0, 0, 1.0f, 1.0f );
	m_font->setColor( UBlack );
	Print( m_font, 0, 0, "p", -1, 0, 0, 0, 1.0f, 1.0f );
}

void UIWindowSizer::MouseUp( Event *ev ) {
	if ( uWinMan.getFirstResponder() == this ) {
		uWinMan.setFirstResponder( NULL );
	}

	m_dragging = 0;
}

CLASS_DECLARATION( UIWidget, UIStatusBar, NULL ) {
	{ &W_RealignWidget, &UIStatusBar::ParentSized },
	{ &W_SizeChanged, &UIStatusBar::SelfSized },
	{ NULL, NULL }
};
UIStatusBar::UIStatusBar() {
	m_sizeBoxWidget = NULL;
	m_created = false;
	m_sizer = 0;
	m_barAlign = 0;
}

void UIStatusBar::AlignBar( int align, float height ) {
	m_barAlign = align;
	m_barHeight = height;
}

void UIStatusBar::DontAlignBar( void ) {
	m_barAlign = 0;
}

void UIStatusBar::SelfSized( Event *ev ) {
	if ( !m_sizeBoxWidget && m_sizer ) {
		delete m_sizer;
		m_sizer = NULL;
	} else if ( m_sizeBoxWidget && !m_sizer ) {
		m_sizer = new UIWindowSizer( m_sizeBoxWidget );
		m_sizer->InitFrame( this, 0, 0, 16.0f, 16.0f, BORDER_NONE, "courier-14" );
	} else if ( m_sizer ) {
		if ( m_sizer->m_targetWidget != m_sizeBoxWidget ) {
			m_sizer->m_targetWidget = m_sizeBoxWidget;
		}
	}

	if ( m_sizer ) {
		UIPoint2D pos( m_frame.size.width - m_sizer->getSize().width, m_frame.size.height - m_sizer->getSize().height );

		m_sizer->setFrame( UIRect2D( pos, m_sizer->getSize() ) );
	}
}

void UIStatusBar::ParentSized( Event *ev ) {
	if ( m_barAlign != 0 ) {
		switch ( m_barAlign ) {
		case 1: {
			UISize2D size = m_parent->getSize();

			setFrame( UIRect2D( 0, size.height - m_barHeight, size.width, m_barHeight ) );
		}
			break;
		}
	}
}

void UIStatusBar::FrameInitialized( void ) {
	m_created = true;
	Connect( this, W_SizeChanged, W_SizeChanged );
	if ( m_parent ) {
		m_parent->Connect( this, W_SizeChanged, W_RealignWidget );
	}

	SelfSized( NULL );
	ParentSized( NULL );
}

void UIStatusBar::Draw( void ) {
	switch ( m_barAlign ) {
	case 1:
		DrawBox( 0, 0, m_frame.size.width, 1.0f, m_border_color.m_dark, 1.0f );
		break;
	}

	m_font->setColor( m_foregroundColor );
	PrintJustified( m_font, getClientFrame(), JUSTIFY_LEFT, JUSTIFY_VCENTER, m_title.c_str(), 0, 0, 0, 1.0f, 1.0f );
	if ( m_sizer ) {
		m_sizer->setForegroundColor( m_foregroundColor );
		m_sizer->setBackgroundColor( m_backgroundColor, true );
		m_sizer->setBackgroundAlpha( 0 );
	}
}

void UIWindowSizer::MouseDown( Event *ev ) {
	m_dragStart.x = ev->GetFloat( 1 );
	m_dragStart.y = ev->GetFloat( 2 );
	m_dragging = 1;
	uWinMan.setFirstResponder( this );
}

void UIWindowSizer::MouseDragged( Event *ev ) {
	UIPoint2D pos( 0, 0 );
	UISize2D  size( 0, 0 );
	UIPoint2D delta;

	if ( m_dragging == 1 ) {
		pos.x = ev->GetFloat( 1 );
		pos.y = ev->GetFloat( 2 );
		delta = pos - m_dragStart;
		if ( delta.x != 0 || delta.y != 0 ) {
			m_dragStart = pos;
			size = m_targetWidget->getSize();
			size.width = delta.x + size.width;
			size.height = delta.y + size.height;
			if ( size.width < 32 ) {
				size.width = 32;
			}

			if ( size.height < 42 ) {
				size.height = 42;
			}

			m_targetWidget->setSize( size );
		}
	}
}

UIStatusBar::UIStatusBar( int align, float height ) {
	m_sizeBoxWidget = NULL;
	m_created = false;
	m_sizer = NULL;
	AlignBar( align, height );
}

void UIStatusBar::EnableSizeBox( UIWidget *sizebox ) {
	m_sizeBoxWidget = sizebox;
	if ( m_created ) {
		SelfSized( NULL );
	}
}

