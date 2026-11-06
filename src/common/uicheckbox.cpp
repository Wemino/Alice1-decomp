#include "uicheckbox.h"
#include "keycodes.h"
#include "ui_init.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"

UIReggedMaterial *highlight_material;

Event EV_UICheckBox_CheckedCommand( "checked_command", EV_DEFAULT, "s", "command", "Command to execute when checkbox is checked" );
Event EV_UICheckBox_UncheckedCommand( "unchecked_command", EV_DEFAULT, "s", "command", "Command to execute when checkbox is checked" );

Event EV_UICheckBox_CheckedShader( "checked_shader", EV_DEFAULT, "s", "shader", "Set the shader of the small button when it is checked" );

Event EV_UICheckBox_UnCheckedShader( "unchecked_shader", EV_DEFAULT, "s", "shader", "Set the shader of the small button when it is unchecked" );

UICheckBox::UICheckBox() {
	AllowActivate( true );
	m_checkWidth = m_checkHeight = 16.0f;
	m_pressed = false;
	m_indent = 0;
	m_checkedMaterial = NULL;
	m_uncheckedMaterial = NULL;
	if ( !highlight_material ) {
		highlight_material = uWinMan.RegisterShader( "highlight" );
	}
}

int UICheckBox::KeyEvent( int key, int time ) {
	if ( key == K_ENTER ) {
		Released( NULL );
		return 1;
	}

	return 0;
}

void UICheckBox::SetCheckedCommand( Event *ev ) {
	m_checkedCommand = ev->GetString( 1 );
}

void UICheckBox::SetUncheckedCommand( Event *ev ) {
	m_uncheckedCommand = ev->GetString( 1 );
}

void UICheckBox::UpdateCvar( void ) {
	if ( m_cvarName.length() ) {
		UI_SetCvarInt( m_cvarName.c_str(), m_checked );
	}

	if ( m_command.length() ) {
		if ( m_checked ) {
			uii.Cbuf_AddText( ( m_command + " 1\n" ).c_str() );
		} else {
			uii.Cbuf_AddText( ( m_command + " 0\n" ).c_str() );
		}
	}

	if ( m_commandHandler ) {
		m_commandHandler( va( "%d", m_checked ), this );
	}
}

void UICheckBox::Released( Event *ev ) {
	m_checked = !m_checked;
	if ( m_checked ) {
		uii.Cbuf_AddText( m_checkedCommand.c_str() );
	} else {
		uii.Cbuf_AddText( m_uncheckedCommand.c_str() );
	}

	m_pressed = false;
	UpdateCvar();
}

void UICheckBox::MouseEntered( Event *ev ) {
	int buttons;

	buttons = ev->GetInteger( 3 );
	uWinMan.ActivateControl( this );
	if ( buttons & 1 ) {
		m_pressed = true;
	}
}

void UICheckBox::SetCheckedShader( Event *ev ) {
	m_checkedMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void UICheckBox::SetUncheckedShader( Event *ev ) {
	m_uncheckedMaterial = uWinMan.RegisterShader( ev->GetString( 1 ) );
}

void UICheckBox::Draw( void ) {
	UIWidget *text;
	float     x;
	float     y;

	text = m_parent->FindWidget( m_highlightTextWidget );
	if ( text ) {
		if ( m_mouseOver ) {
			text->setForegroundColor( UColor( 0.1f, 0.5f, 0.5f, 1.0f ) );
		} else {
			text->setForegroundColor( UColor( 0.199f, 0.043f, 0.043f, 1.0f ) );
		}
	}

	UpdateData();
	if ( !m_pressed ) {
		Draw3DBox( 0, 0, m_frame.size.width, m_frame.size.height, false, m_border_color, m_screenAlpha );
	}

	SetColor( m_foregroundColor, m_screenAlpha );
	y = ( m_frame.size.height - m_checkHeight ) * 0.5;
	if ( m_checked ) {
		if ( m_checkedMaterial ) {
			DrawPicStretched( m_indent, y, m_checkWidth, m_checkHeight, 0, 0, 1, 1, m_checkedMaterial->hMat );
		} else {
			DrawBox( m_indent, y, m_checkWidth, m_checkHeight, UBlue, m_screenAlpha );
		}
	} else {
		if ( m_uncheckedMaterial ) {
			DrawPicStretched( m_indent, y, m_checkWidth, m_checkHeight, 0, 0, 1, 1, m_uncheckedMaterial->hMat );
		} else {
			DrawBox( m_indent, y, m_checkWidth, m_checkHeight, UBlack, m_screenAlpha );
		}
	}

	if ( m_mouseOver && highlight_material ) {
		DrawPicStretched( m_indent, y, m_checkWidth, m_checkHeight, 0, 0, 1, 1, highlight_material->hMat );
	}

	x = m_indent + m_indent + m_checkWidth;
	DrawTitle( x, ( m_frame.size.height - getTitleHeight() ) * 0.5 - 1.0 );
}

void UICheckBox::CharEvent( int ch ) {
	if ( ch == ' ' ) {
		Released( NULL );
	}
}

CLASS_DECLARATION( UIWidget, UICheckBox, NULL ) {
	{ &W_LeftMouseDown, &UICheckBox::Pressed },
	{ &W_LeftMouseUp, &UICheckBox::Released },
	{ &W_MouseEntered, &UICheckBox::MouseEntered },
	{ &W_MouseExited, &UICheckBox::MouseExited },
	{ &EV_UICheckBox_CheckedCommand, &UICheckBox::SetCheckedCommand },
	{ &EV_UICheckBox_UncheckedCommand, &UICheckBox::SetUncheckedCommand },
	{ &EV_UICheckBox_CheckedShader, &UICheckBox::SetCheckedShader },
	{ &EV_UICheckBox_UnCheckedShader, &UICheckBox::SetUncheckedShader },
	{ NULL, NULL }
};

void UICheckBox::Pressed( Event *ev ) {
	m_pressed = true;
}

void UICheckBox::MouseExited( Event *ev ) {
	m_pressed = false;
}

bool UICheckBox::isChecked( void ) {
	return m_checked;
}

void UICheckBox::UpdateData( void ) {
	if ( m_cvarName.length() ) {
		m_checked = UI_GetCvarInt( m_cvarName.c_str(), 0 ) != 0;
	}
}
