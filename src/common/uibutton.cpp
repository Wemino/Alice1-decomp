#include "uibutton.h"
#include "keycodes.h"
#include "ui_init.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"

void UIButtonBase::Action( void ) {
	if ( m_clickSound.length() ) {
		uii.StartLocalSound( m_clickSound.c_str() );
	}

	if ( m_command.length() ) {
		uii.Cbuf_AddText( ( m_command + '\n' ).c_str() );
	}
}

void UIButtonBase::Released( Event *ev ) {
	if ( m_pressed != 1 ) {
		m_pressed = 0;
		return;
	}

	if ( uWinMan.getFirstResponder() == this ) {
		uWinMan.setFirstResponder( NULL );
	}

	m_pressed = 0;
	if ( ev && !getClientFrame().contains( MouseEventToClientPoint( ev ) ) ) {
		m_mouseOver = false;
	} else {
		if ( m_clickSound.length() ) {
			uii.StartLocalSound( m_clickSound.c_str() );
		}

		if ( m_command.length() ) {
			uii.Cbuf_AddText( ( m_command + '\n' ).c_str() );
		}

		if ( ev && getClientFrame().contains( MouseEventToClientPoint( ev ) ) ) {
			SendSignal( W_Button_Pressed );
		}
	}
}

void UIButtonBase::SetHoverSound( Event *ev ) {
	m_hoverSound = ev->GetString( 1 );
}

UIButtonBase::UIButtonBase() : m_pressed( 0 ) {
	AllowActivate( true );
}

int UIButton::KeyEvent( int key, int time ) {
	int i;

	if ( key == K_ENTER ) {
		Action();
	} else {
		for ( i = 1; i <= m_keyCommands.NumObjects(); i++ ) {
			if ( key == m_keyCommands.ObjectAt( i )->m_key ) {
				uii.Cbuf_AddText( m_keyCommands.ObjectAt( i )->m_command.c_str() );
				return 1;
			}
		}

		return 0;
	}

	return 1;
}

UIButton::UIButton() {
	setBorderStyle( BORDER_NONE );
}

void ExecCmd::Press( Event *ev ) {
	if ( m_command.length() ) {
		uii.Cbuf_AddText( ( m_command + '\n' ).c_str() );
	}
}

ToggleCVar::ToggleCVar( UIButton *button, const char *cvar ) {
	m_button = NULL;
	setButton( button );
	if ( cvar ) {
		setCVar( cvar );
	}
}

ExecCmd::ExecCmd( UIButton *button, const char *cmd ) {
	m_button = NULL;
	setButton( button );
	setCommand( cmd );
}

Event W_Button_Pressed( "button_pressed", EV_DEFAULT, NULL, NULL, "Signal that the button was pressed" );

Event W_Button_HoverSound
	(
	"hoversound",
	EV_DEFAULT,
	NULL,
	NULL,
	"Set the sound to play when this buttonignal that the button was pressed"
	);

CLASS_DECLARATION( UIWidget, UIButtonBase, NULL ) {
	{ &W_LeftMouseDown, &UIButtonBase::Pressed },
	{ &W_LeftMouseUp, &UIButtonBase::Released },
	{ &W_LeftMouseDragged, &UIButtonBase::Dragged },
	{ &W_MouseEntered, &UIButtonBase::MouseEntered },
	{ &W_MouseExited, &UIButtonBase::MouseExited },
	{ &W_Button_HoverSound, &UIButtonBase::SetHoverSound },
	{ NULL, NULL }
};

void UIButtonBase::Pressed( Event *ev ) {
	m_pressed = 1;
	m_mouseOver = true;
	uWinMan.setFirstResponder( this );
}

void UIButtonBase::Dragged( Event *ev ) {
	m_mouseOver = getClientFrame().contains( MouseEventToClientPoint( ev ) );
}

void UIButtonBase::MouseEntered( Event *ev ) {
	m_mouseOver = true;
	uWinMan.ActivateControl( this );
	if ( m_hoverSound.length() ) {
		uii.StartLocalSound( m_hoverSound.c_str() );
	}
}

CLASS_DECLARATION( UIButtonBase, UIButton, NULL ) {
	{ NULL, NULL }
};
void UIButton::DrawPressed( void ) {
	UIRect2D frame = getClientFrame();

	if ( m_borderstyle ) {
		Draw3DBox( frame, true, m_border_color, m_screenAlpha );
	}

	m_font->setColor( m_foregroundColor );
	if ( m_fontPos.x != -1.0f ) {
		Print( m_font, m_fontPos.x, m_fontPos.y, m_title.c_str(), -1, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0f, 1.0f );
	} else {
		PrintJustified( m_font, UIRect2D( frame.pos.x + 1.0f, frame.pos.y + 1.0f, frame.size.width, frame.size.height ),
			m_fontJustifyHoriz, m_fontJustifyVert, m_title.c_str(), 0, 0, 0, 1.0f, 1.0f );
	}
}

void UIButton::DrawUnpressed( void ) {
	m_font->setColor( m_foregroundColor );
	m_font->setAlpha( m_screenAlpha );
	if ( m_fontPos.x != -1.0f ) {
		Print( m_font, m_fontPos.x, m_fontPos.y, m_title.c_str(), -1, m_fontAngle, m_fontSpacingX, m_fontSpacingY, 1.0f, 1.0f );
	} else {
		PrintJustified( m_font, getClientFrame(), m_fontJustifyHoriz, m_fontJustifyVert, m_title.c_str(), 0, 0, 0, 1.0f, 1.0f );
	}
}

void UIButton::Draw( void ) {
	if ( m_pressed == 1 && m_screenFrame.contains( TransformPtX( uii.mouseX ), TransformPtY( uii.mouseY ) ) ) {
		DrawPressed();
	} else {
		DrawUnpressed();
	}
}


CLASS_DECLARATION( USignal, ToggleCVar, NULL ) {
	{ &W_Button_Pressed, &ToggleCVar::Press },
	{ NULL, NULL }
};
void ToggleCVar::setButton( UIButton *button ) {
	if ( m_button ) {
		m_button->Disconnect( this, W_Button_Pressed );
	}

	m_button = button;
	if ( button ) {
		button->Connect( this, W_Button_Pressed, W_Button_Pressed );
	}
}

void ToggleCVar::setCVar( const char *cvar ) {
	m_cvar = cvar;
}

void ToggleCVar::Press( Event *ev ) {
	if ( m_cvar.length() ) {
		UI_SetCvarInt( m_cvar.c_str(), UI_GetCvarInt( m_cvar.c_str(), 0 ) == 0 );
	}
}


CLASS_DECLARATION( USignal, ExecCmd, NULL ) {
	{ &W_Button_Pressed, &ExecCmd::Press },
	{ NULL, NULL }
};
void ExecCmd::setButton( UIButton *button ) {
	if ( m_button ) {
		m_button->Disconnect( this, W_Button_Pressed );
	}

	m_button = button;
	if ( button ) {
		button->Connect( this, W_Button_Pressed, W_Button_Pressed );
	}
}

void ExecCmd::setCommand( const char *cmd ) {
	m_command = cmd;
}


void UIButtonBase::MouseExited( Event *ev ) {
	m_mouseOver = false;
}
