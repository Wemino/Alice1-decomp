#include "uinotepad.h"
#include "keycodes.h"
#include "uiwidget3d.h"
#include "uiwindowmanager.h"
#include "uistatusbar.h"
#include "uipulldownmenu.h"

Event EV_Notepad_SaveAs( "_notepad_saveas", EV_DEFAULT, NULL, NULL, "Event sent when user selected Save As..." );
Event EV_Notepad_Save( "_notepad_save", EV_DEFAULT, NULL, NULL, "Event sent when user selected Save" );
Event EV_Notepad_Open( "_notepad_open", EV_DEFAULT, NULL, NULL, "Event sent when user selected Open" );
Event EV_Notepad_OpenFile( "openfile", EV_DEFAULT, "s", "nameOfFile", "called to open a file in the notepad" );
Event EV_Notepad_Find( "_notepad_find", EV_DEFAULT, NULL, NULL, "Event sent when user selected Find" );
Event EV_Notepad_Goto( "_notepad_goto", EV_DEFAULT, NULL, NULL, "Event sent when user selected Go to line" );
Event EV_Notepad_Copy( "_notepad_copy", EV_DEFAULT, NULL, NULL, "Event sent when user selected Copy" );
Event EV_Notepad_Cut( "_notepad_cut", EV_DEFAULT, NULL, NULL, "Event sent when user selected Cut" );
Event EV_Notepad_Paste( "_notepad_paste", EV_DEFAULT, NULL, NULL, "Event sent when user selected Paste" );
Event W_Notepad_ChildSizeChanged( "_notepad_childsizechanged", EV_DEFAULT, NULL, NULL, "Signal that the child area of the floating window has changed" );

class UINotepadKey {
public:
	char   key;
	Event *ev;
};

UINotepadKey controlEvents[] = {
	{ 'o', &EV_Notepad_Open },
	{ 's', &EV_Notepad_Save },
	{ 'a', &EV_Notepad_SaveAs },
	{ 'w', &UIFloatingWindow::W_ClosePressed },
	{ 'f', &EV_Notepad_Find },
	{ 'g', &EV_Notepad_Goto },
	{ 'c', &EV_Notepad_Copy },
	{ 'x', &EV_Notepad_Cut },
	{ 'v', &EV_Notepad_Paste },
	{ 0, NULL }
};

void UINotepadEdit::setNotepad( UINotepad *notepad ) {
	m_notepad = notepad;
}

UINotepad::~UINotepad( void ) {
	Container<uipopup_describe *> *list;
	uipopup_describe              *desc;

	while ( m_popupLists.NumObjects() ) {
		list = m_popupLists.ObjectAt( 1 );
		while ( list->NumObjects() ) {
			desc = list->ObjectAt( 1 );
			list->RemoveObjectAt( 1 );
			delete desc;
		}

		m_popupLists.RemoveObjectAt( 1 );
		delete list;
	}
}

bool UINotepad::Create( UIWidget *parent, const UIRect2D &rect, const char *filename ) {
	Container<uipopup_describe *> *list;
	uipopup_describe              *item;
	int                            i;

	UIFloatingWindow::Create( parent, rect, "", UBlue, UWhite );

	m_edit = new UINotepadEdit;
	m_edit->setNotepad( this );
	m_edit->InitFrame( m_childSpace, UIRect2D( 0.0f, 0.0f, 20.0f, 20.0f ), BORDER_NONE, "courier-14" );
	m_edit->setBackgroundColor( UWhite, true );
	m_edit->setForegroundColor( UBlack );
	m_edit->setFont( "courier-14" );

	m_status = new UIStatusBar( 1, 20.0f );
	m_status->InitFrame( m_childSpace, UIRect2D( 0.0f, 0.0f, 20.0f, 20.0f ), BORDER_NONE, "courier-14" );
	m_status->EnableSizeBox( this );

	m_menu = new UIPulldownMenu;
	m_menu->CreateAligned( m_childSpace, this );
	m_menu->setForegroundColor( UBlack );

	list = new Container<uipopup_describe *>;
	item = new uipopup_describe( "Open (Ctrl-O)", UIP_EVENT, &EV_Notepad_Open, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "Save (Ctrl-S)", UIP_EVENT, &EV_Notepad_Save, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "Save As...(Ctrl-A)", UIP_EVENT, &EV_Notepad_SaveAs, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "", UIP_SEPARATOR, NULL, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "Close (Ctrl-W)", UIP_EVENT, &UIFloatingWindow::W_ClosePressed, NULL );
	list->AddObject( item );
	m_popupLists.AddObject( list );
	for ( i = 1; i <= list->NumObjects(); i++ ) {
		m_menu->AddUIPopupDescribe( "File", list->ObjectAt( i ) );
	}

	list = new Container<uipopup_describe *>;
	item = new uipopup_describe( "Copy (Ctrl-C)", UIP_EVENT, &EV_Notepad_Copy, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "Cut (Ctrl-X)", UIP_EVENT, &EV_Notepad_Cut, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "Paste (Ctrl-V)", UIP_EVENT, &EV_Notepad_Paste, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "", UIP_SEPARATOR, NULL, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "Find (Ctrl-F)", UIP_EVENT, &EV_Notepad_Find, NULL );
	list->AddObject( item );
	item = new uipopup_describe( "Go to line... (Ctrl-G)", UIP_EVENT, &EV_Notepad_Goto, NULL );
	list->AddObject( item );
	m_popupLists.AddObject( list );
	for ( i = 1; i <= list->NumObjects(); i++ ) {
		m_menu->AddUIPopupDescribe( "Edit", list->ObjectAt( i ) );
	}

	setFileName( "" );
	OpenFile( filename );
	m_childSpace->Connect( this, W_SizeChanged, W_Notepad_ChildSizeChanged );
	m_childSpace->SendSignal( W_SizeChanged );
	m_childSpace->AllowActivate( false );
	return true;
}

void UINotepad::SaveAs( Event *ev ) {
	m_textState = TEXT_SAVEAS;
	m_textInput.text = "";
}

void UINotepad::Draw( void ) {
	float  line;
	float  column;
	UColor color;

	column = m_edit->m_selectionEnd.column;
	line = m_edit->m_selectionEnd.line;
	color.r = URed.r * 0.5;
	color.g = URed.g * 0.5;
	color.b = URed.b * 0.5;
	color.a = 0.5 * URed.a;
	m_status->setBackgroundColor( color, true );
	m_status->setForegroundColor( UWhite );
	switch ( m_textState ) {
	case TEXT_GOTO:
		m_status->setTitle( "Goto line (tab cancels): " + m_textInput.text );
		break;
	case TEXT_FIND:
		m_status->setTitle( "Find text (tab cancels): " + m_textInput.text );
		break;
	case TEXT_SAVEAS:
		m_status->setTitle( "Save As (tab cancels): " + m_textInput.text );
		break;
	case TEXT_CLOSECONFIRM:
		m_status->setTitle( "Save " + m_fileName + "? (yes/no/cancel) " + m_textInput.text );
		break;
	case TEXT_MESSAGE:
		if ( uii.realtime <= m_timedMessage.time ) {
			m_status->setBackgroundColor( getBackgroundColor(), true );
			m_status->setForegroundColor( URed );
			m_status->setTitle( m_timedMessage.message );
			break;
		}

		m_textState = TEXT_NONE;

	default:
		m_status->setBackgroundColor( getBackgroundColor(), true );
		m_status->setForegroundColor( UBlack );
		m_status->setTitle( str( va( "Line %d, column %d", (int)line + 1, (int)column + 1 ) ) );
		break;
	}

	UIFloatingWindow::Draw();
}

bool UINotepadEdit::GotoLine( int line ) {
	if ( line < 1 ) {
		return false;
	}

	if ( line - 1 >= m_lines.getCount() ) {
		return false;
	}

	m_selectionStart.line = line - 1;
	m_selectionStart.column = 0;
	m_selectionEnd = m_selectionStart;
	m_selectionEnd.column = 999999;
	BoundSelectionPoint( &m_selectionEnd );
	EnsureSelectionPointVisible( &m_selectionEnd );
	return true;
}

bool UINotepadEdit::FindText( const char *text, int offset ) {
	bool                  wrapped = false;
	str                   search( text );
	UIMultiLineEditPoint *first;
	UIMultiLineEditPoint *second;
	int                   line;
	int                   pos;

	search.tolower();
	SortSelection( &first, &second );

	for ( ;; ) {
		pos = -1;
		line = 0;
		m_lines.IterateFromHead();

		for ( ; m_lines.IsCurrentValid(); line++ ) {
			if ( line >= first->line || wrapped ) {
				if ( line > first->line && wrapped ) {
					break;
				}

				if ( line == first->line && !wrapped ) {
					const char *at = m_lines.getCurrent().c_str() + first->column;

					if ( *at ) {
						str rest( &at[offset] );

						rest.tolower();
						const char *found = strstr( rest.c_str(), search.c_str() );

						if ( found ) {
							pos = found - rest.c_str() + first->column + offset;
							break;
						}
					}
				} else {
					str current = m_lines.getCurrent();

					current.tolower();
					const char *found = strstr( current.c_str(), search.c_str() );

					if ( found ) {
						pos = found - current.c_str();
						break;
					}
				}
			}

			m_lines.IterateNext();
		}

		if ( pos == -1 ) {
			if ( wrapped ) {
				return false;
			}

			wrapped = true;
		} else {
			m_selectionStart.column = pos;
			m_selectionEnd.column = pos + strlen( text );
			m_selectionEnd.line = line;
			m_selectionStart.line = line;
			EnsureSelectionPointVisible( &m_selectionEnd );
			return true;
		}
	}
}

void UINotepad::Save( Event *ev ) {
	str data;

	if ( !m_fileName.length() ) {
		SaveAs( NULL );
	}

	m_edit->getData( data );
	m_edit->setModified( false );
	uii.WriteTextFile( m_fileName.c_str(), data.c_str(), data.length() );
	TimeMessage( ( "Saved " + m_fileName ).c_str(), 3000 );
}

void UINotepad::setFileName( const char *name ) {
	setTitle( str( name ) + " - Notepad" );
	m_fileName = name;
}

void UINotepad::OnFind( Event *ev ) {
	m_textState = TEXT_FIND;
	m_textInput.text = m_lastFind;
}

UINotepad::UINotepad() : m_textState( TEXT_NONE ),
						 m_edit( NULL ) {
}

bool UINotepad::OpenFile( const char *name ) {
	char *buffer;

	buffer = NULL;
	if ( !name ) {
		return false;
	}

	if ( uii.ReadFile( name, &buffer, 0 ) == -1 ) {
		return false;
	}

	setFileName( name );
	if ( m_edit ) {
		m_edit->Empty();
		m_edit->setData( buffer );
	}

	uii.FreeFile( buffer );
	return true;
}

bool UINotepad::ProcessCharEvent( int ch ) {
	int line;
	int c;

	if ( ProcessControlEvents( ch ) ) {
		return true;
	}

	if ( m_textState == TEXT_NONE || m_textState == TEXT_MESSAGE ) {
		return false;
	}

	if ( ch == '\b' ) {
		if ( m_textInput.text.length() ) {
			m_textInput.text.CapLength( m_textInput.text.length() - 1 );
			return true;
		}

		return true;
	}

	if ( ch != '\r' ) {
		if ( ch == K_ESCAPE || ch == '\t' ) {
			m_textState = TEXT_NONE;
		} else if ( ch >= ' ' && ch <= '~' ) {
			if ( m_textState == TEXT_CLOSECONFIRM ) {
				m_textInput.text = "";
			}

			m_textInput.text += (char)ch;
		}

		return true;
	}

	switch ( m_textState ) {
	case TEXT_GOTO:
		if ( !( m_textInput.text == "" ) ) {
			line = atoi( m_textInput.text.c_str() );
			if ( !m_edit->GotoLine( line ) ) {
				TimeMessage( ( "Line '" + m_textInput.text + "' doesn't exist." ).c_str(), 3000 );
				return true;
			}
		}

		break;

	case TEXT_FIND:
		if ( !( m_textInput.text == "" ) ) {
			if ( !m_edit->FindText( m_textInput.text.c_str(), 1 ) ) {
				TimeMessage( ( "Text: '" + m_textInput.text + "' could not be found." ).c_str(), 3000 );
			}

			m_lastFind = m_textInput.text;
			return true;
		}

		break;

	case TEXT_CLOSECONFIRM:
		m_textState = TEXT_NONE;
		if ( m_textInput.text == "" ) {
			return true;
		}

		c = tolower( m_textInput.text[0] );
		if ( c != 'n' ) {
			if ( c != 'y' ) {
				return true;
			}

			Save( NULL );
		}

		PostEvent( EV_Remove, 0 );
		return true;

	case TEXT_SAVEAS:
		m_textState = TEXT_NONE;
		if ( m_textInput.text == "" ) {
			return true;
		}

		setFileName( m_textInput.text.c_str() );
		Save( NULL );
		return true;

	default:
		break;
	}

	m_textState = TEXT_NONE;
	return true;
}

void UINotepadEdit::CharEvent( int ch ) {
	if ( !m_notepad->ProcessCharEvent( ch ) ) {
		UIMultiLineEdit::CharEvent( ch );
	}
}

bool UINotepad::OpenFile( Event *ev ) {
	return OpenFile( ev->GetString( 1 ) );
}

void UIMultiLineEdit::getCaretPoint( UIPoint2D *pos ) {
	pos->x = m_selectionEnd.column;
	pos->y = m_selectionEnd.line;
}

CLASS_DECLARATION( UIFloatingWindow, UINotepad, NULL ) {
	{ &W_Notepad_ChildSizeChanged, &UINotepad::ChildSizeChanged },
	{ &EV_Notepad_SaveAs, &UINotepad::SaveAs },
	{ &EV_Notepad_Save, &UINotepad::Save },
	{ &EV_Notepad_Open, &UINotepad::Open },
	{ &EV_Notepad_OpenFile, ( void ( UINotepad::* )( Event * ) )( bool ( UINotepad::* )( Event * ) )&UINotepad::OpenFile },
	{ &UIFloatingWindow::W_ClosePressed, &UINotepad::ClosePressed },
	{ &EV_Notepad_Find, &UINotepad::OnFind },
	{ &EV_Notepad_Goto, &UINotepad::OnGoto },
	{ &EV_Notepad_Copy, &UINotepad::OnCopy },
	{ &EV_Notepad_Paste, &UINotepad::OnPaste },
	{ &EV_Notepad_Cut, &UINotepad::OnCut },
	{ NULL, NULL }
};

CLASS_DECLARATION( UIMultiLineEdit, UINotepadEdit, NULL ) {
	{ &W_LeftMouseDown, &UINotepadEdit::MousePressed },
	{ NULL, NULL }
};
void UINotepad::ChildSizeChanged( Event *ev ) {
	UIWidget *parent;

	m_menu->Realign();
	parent = m_childSpace;
	m_edit->setFrame( UIRect2D( 0, m_menu->getSize().height, parent->getSize().width,
		parent->getSize().height - 20.0 - m_menu->getSize().height ) );
}

void UINotepad::TimeMessage( const char *message, int time ) {
	m_textState = TEXT_MESSAGE;
	m_timedMessage.time = uii.realtime + time;
	m_timedMessage.message = message;
}

bool UINotepad::ProcessControlEvents( int key ) {
	UINotepadKey *entry;
	Event        *ev;

	if ( key < 1 || key > 'z' - 'a' + 1 ) {
		return false;
	}

	for ( entry = controlEvents; entry->ev; entry++ ) {
		if ( key + 'a' - 1 == entry->key ) {
			ev = new Event( entry->ev );
			PostEvent( ev, 0.0f );
			return true;
		}
	}

	return false;
}

void UINotepadEdit::MousePressed( Event *ev ) {
	if ( m_notepad->m_textState != TEXT_MESSAGE ) {
		m_notepad->m_textState = TEXT_NONE;
	}

	UIMultiLineEdit::MouseDown( ev );
}

void UINotepad::Open( Event *ev ) {
	uii.PickFile( m_fileName.c_str(), this, &EV_Notepad_OpenFile );
}

void UINotepad::ClosePressed( Event *ev ) {
	uWinMan.ActivateControl( this );
	if ( m_edit->isModified() ) {
		m_textState = TEXT_CLOSECONFIRM;
		m_textInput.text = "y";
	} else {
		PostEvent( EV_Remove, 0 );
	}
}

void UINotepad::OnGoto( Event *ev ) {
	m_textState = TEXT_GOTO;
	m_textInput.text = "";
}

void UINotepad::OnCopy( Event *ev ) {
	m_edit->CopySelection();
}

void UINotepad::OnPaste( Event *ev ) {
	m_edit->PasteSelection();
}

void UINotepad::OnCut( Event *ev ) {
	m_edit->CopySelection();
	m_edit->DeleteSelection();
}


bool UI_LoadNotepadFile( const char *name ) {
	UINotepad *notepad;

	notepad = new UINotepad;
	if ( !notepad->Create( NULL, UIRect2D( 100.0f, 100.0f, 450.0f, 300.0f ), name ) ) {
		delete notepad;
		return false;
	}

	uWinMan.ActivateControl( notepad );
	return true;
}

UColor ( *UColor_scale )( const UColor &c, float f ) = operator*;
