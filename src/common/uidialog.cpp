#include "uidialog.h"
#include "ui_init.h"
#include "uilabel.h"
#include "uibutton.h"

UIDialog::~UIDialog() {
	if ( m_label ) {
		delete m_label;
	}

	if ( m_okButton ) {
		delete m_okButton;
	}

	if ( m_cancelButton ) {
		delete m_cancelButton;
	}
}

UIDialog::UIDialog() : m_label( NULL ),
					   m_okButton( NULL ),
					   m_cancelButton( NULL ) {
}

void UIDialog::FrameInitialized( void ) {
	UIRect2D  rect;
	UIWidget *parent;
	float     y;

	UIFloatingWindow::FrameInitialized();

	m_label = new UILabel;
	rect = m_childSpace->getClientFrame();
	m_label->InitFrame( m_childSpace, rect, BORDER_NONE, "courier-14" );

	m_okButton = new UIButton;
	m_okButton->setTitle( str( "Ok" ) );
	y = rect.size.height - 32.0 - 6.0;
	parent = m_childSpace;
	m_okButton->InitFrame( parent, 6.0f, y, 64.0f, 32.0f, BORDER_3D, "courier-14" );
	m_okButton->Connect( this, W_Button_Pressed, UIFloatingWindow::W_ClosePressed );

	m_cancelButton = new UIButton;
	m_cancelButton->setTitle( str( "Cancel" ) );
	parent = m_childSpace;
	m_cancelButton->InitFrame( parent, rect.size.width - 64.0 - 6.0, y, 64.0f, 32.0f, BORDER_3D, "courier-14" );
	m_cancelButton->Connect( this, W_Button_Pressed, UIFloatingWindow::W_ClosePressed );

	m_minimizeButton->ProcessEvent( new Event( "hide" ) );
}

void UIDialog::SetLabelMaterial( UIReggedMaterial *mat ) {
	if ( m_label ) {
		m_label->m_material = mat;
		m_label->setTitle( "" );
	}
}

void UIDialog::SetOkMaterial( UIReggedMaterial *mat ) {
	if ( m_okButton ) {
		m_okButton->m_material = mat;
		m_okButton->setTitle( "" );
	}
}

void UIDialog::SetCancelMaterial( UIReggedMaterial *mat ) {
	if ( m_cancelButton ) {
		m_cancelButton->m_material = mat;
		m_cancelButton->setTitle( "" );
	}
}

void UIDialog::LinkCvar( str cvarname ) {
	cvar_t *cvar;

	if ( m_label ) {
		cvar = UI_FindCvar( cvarname.c_str() );
		if ( cvar ) {
			str   text;
			char  buffer[260];
			char *ptr;
			char *next;

			strncpy( buffer, cvar->string, sizeof( buffer ) );
			ptr = buffer;
			do {
				next = strchr( ptr, '$' );
				if ( next ) {
					*next = 0;
				}
				if ( strlen( ptr ) ) {
					text += str( ptr );
				}
				text += '\n';
				if ( !next ) {
					break;
				}
				ptr = next + 1;
				*next = '$';
			} while ( ptr );

			m_label->SetLabel( text );
		}
	}
}

void UIDialog::SetOKCommand( str command ) {
	if ( m_okButton ) {
		m_okButton->LinkCommand( command );
	}
}
