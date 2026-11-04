#include "fakkminiconsole.h"
#include "uiwidget3d.h"

Event EV_Minicon_Goin( "_minicon_goin", EV_DEFAULT, NULL, NULL, "Event to make the miniconsole disappear" );

FakkMiniconsole::FakkMiniconsole() {
	m_maxLines = 0;
	m_realshow = true;
	m_boxstate = BOX_IN;
	m_boxTime = uii.realtime;
	m_boxSpeed = 500;
}

void FakkMiniconsole::Print( const char *text ) {
	str *line;

	if ( !m_lines.NumObjects() ) {
		m_lines.AddObject( str( "" ) );
	}

	line = &m_lines.ObjectAt( m_lines.NumObjects() );
	while ( *text ) {
		if ( *text == '\n' ) {
			m_lines.AddObject( str( "" ) );
			line = &m_lines.ObjectAt( m_lines.NumObjects() );
		} else {
			*line += *text;
		}
		text++;
	}

	if ( line && line->length() > 128 ) {
		Print( "\n" );
	}

	if ( m_maxLines < 0 ) {
		m_maxLines = 1;
	}

	while ( m_lines.NumObjects() > m_maxLines ) {
		m_lines.RemoveObjectAt( 1 );
	}

	VerifyBoxOut();
}

CLASS_DECLARATION( UIWidget, FakkMiniconsole, NULL ) {
	{ &W_SizeChanged, &FakkMiniconsole::OnSizeChanged },
	{ &EV_Minicon_Goin, &FakkMiniconsole::MoveInEvent },
	{ NULL, NULL }
};
void FakkMiniconsole::OnSizeChanged( Event *ev ) {
	float height;

	height = m_frame.size.height;
	m_maxLines = (int)( height / m_font->getHeight() );
}

void FakkMiniconsole::PostMoveinEvent( void ) {
	if ( m_boxstate == BOX_OUT ) {
		CancelEventsOfType( EV_Minicon_Goin );
		PostEvent( EV_Minicon_Goin, 5.0f );
	}
}

void FakkMiniconsole::setShowState( void ) {
	if ( !m_realshow ) {
		setShow( false );
	} else {
		setShow( m_boxstate != BOX_IN );
	}
}

void FakkMiniconsole::Create( const UISize2D &size, const UColor &fgColor, const UColor &bgColor, float alpha ) {
	InitFrame( NULL, uii.vidWidth, 0, size.width, size.height, BORDER_NONE, "courier-14" );
	setBackgroundColor( bgColor, true );
	setForegroundColor( fgColor );
	setBackgroundAlpha( alpha );
	Connect( this, W_SizeChanged, W_SizeChanged );
	OnSizeChanged( NULL );
	m_boxSpeed = (int)( 3.0 * size.width );
	setShowState();
}

void FakkMiniconsole::ChangeBoxState( int state ) {
	m_boxstate = state;
	m_boxTime = uii.realtime;
	setShowState();
	if ( state == BOX_OUT ) {
		PostMoveinEvent();
	}
}

void FakkMiniconsole::HandleBoxMoving( void ) {
	UIRect2D newframe( 0, 0, 0, 0 );
	int      delta;

	if ( m_boxstate != BOX_OUT && m_boxstate != BOX_IN ) {
		delta = m_boxSpeed * ( uii.realtime - m_boxTime ) / 1000;
		m_boxTime += 1000 * delta / m_boxSpeed;
		switch ( m_boxstate ) {
		case BOX_MOVING_OUT:
			newframe = m_frame + UIPoint2D( -delta, 0 );
			if ( uii.vidWidth - newframe.size.width >= newframe.pos.x ) {
				newframe.pos.x = uii.vidWidth - newframe.size.width;
				ChangeBoxState( BOX_OUT );
			}

			break;

		case BOX_MOVING_IN:
			newframe = m_frame + UIPoint2D( delta, 0 );
			if ( newframe.pos.x >= uii.vidWidth ) {
				newframe.pos.x = uii.vidWidth;
				ChangeBoxState( BOX_IN );
			}

			break;

		default:
			newframe = m_frame;
			ChangeBoxState( BOX_IN );
			break;
		}

		setFrame( newframe );
	}
}

void FakkMiniconsole::Draw( void ) {
	int   i;
	float y;

	HandleBoxMoving();
	m_font->setColor( m_foregroundColor );
	i = m_lines.NumObjects();
	y = m_frame.size.height - m_font->getHeight();
	while ( y > -m_font->getHeight() && i >= 1 ) {
		m_font->Print( 0, y, m_lines.ObjectAt( i ).c_str(), -1, 0, 0, 0, 1, 1 );
		y -= m_font->getHeight();
		i--;
	}
}

void FakkMiniconsole::MoveInEvent( Event *ev ) {
	ChangeBoxState( BOX_MOVING_IN );
}

void FakkMiniconsole::setRealShow( bool b ) {
	m_realshow = b;
	setShowState();
}

void FakkMiniconsole::VerifyBoxOut( void ) {
	PostMoveinEvent();
	if ( m_boxstate != BOX_MOVING_OUT && m_boxstate != BOX_OUT ) {
		ChangeBoxState( BOX_MOVING_OUT );
	}
}

