#include "uimultilineedit.h"
#include "keycodes.h"
#include "uiwindowmanager.h"
#include "uiwidget3d.h"

template bool UList<str>::IterateFromTail( void );

Event EV_Time_Dragged( "_umledit_drag_timer", EV_DEFAULT, NULL, NULL, "Used to time mouse drag events" );
Event EV_UIMultiLineEdit_UpdateCvarEvent( "updatecvar", EV_DEFAULT, NULL, NULL, "Causes text box to update itself using the assigned cvar" );

Event EV_UIMultiLineEdit_SetEdit( "edit", EV_DEFAULT, "b", "bool", "Set whether or not the text is editable" );

str &UIMultiLineEdit::LineFromLineNumber( int line, bool restore ) {
	static str emptyLine( "" );
	void      *position;
	int        i;

	position = m_lines.getPosition();
	m_lines.IterateFromHead();
	i = 0;
	while ( i < line && m_lines.IsCurrentValid() ) {
		i++;
		m_lines.IterateNext();
	}

	if ( !m_lines.IsCurrentValid() ) {
		if ( restore ) {
			m_lines.setPosition( position );
		}

		return emptyLine;
	}

	str &result = m_lines.getCurrent();

	if ( restore ) {
		m_lines.setPosition( position );
	}

	return result;
}

void UIMultiLineEdit::PointToSelectionPoint( const UIPoint2D &point, UIMultiLineEditPoint *selection ) {
	int         line;
	int         column;
	float       x = 0;
	float       width = 0;
	const char *text;

	int top = m_vertScroll->m_topItem;

	line = top + (int)( point.y / m_font->getHeight() );
	if ( line >= m_lines.getCount() ) {
		line = m_lines.getCount() - 1;
	}

	if ( line < 0 ) {
		selection->line = 0;
		selection->column = 0;
		return;
	}

	text = LineFromLineNumber( line, true ).c_str();
	column = 0;
	while ( text[column] ) {
		if ( !( x < point.x ) ) {
			break;
		}

		width = m_font->getCharWidth( text[column] );
		column++;
		x += width;
	}

	if ( text[column] ) {
		if ( column ) {
			if ( ( width * -0.5 + x ) >= point.x ) {
				column--;
			}
		}
	}

	selection->line = line;
	selection->column = column;
}

void UIMultiLineEdit::MouseDown( Event *ev ) {
	UIPoint2D point = MouseEventToClientPoint( ev );

	PointToSelectionPoint( point, &m_selectionStart );
	m_selectionEnd = m_selectionStart;
	EnsureSelectionPointVisible( &m_selectionEnd );
	m_mouseState = 1;
	uWinMan.setFirstResponder( this );
}

void UIMultiLineEdit::MouseDragged( Event *ev ) {
	m_dragPoint = MouseEventToClientPoint( ev );
	PointToSelectionPoint( m_dragPoint, &m_selectionEnd );
	if ( !EventPending( EV_Time_Dragged ) ) {
		PostEvent( EV_Time_Dragged, 0 );
	}
}

void UIMultiLineEdit::DragTimer( Event *ev ) {
	int top;

	PointToSelectionPoint( m_dragPoint, &m_selectionEnd );
	top = m_vertScroll->m_topItem;
	EnsureSelectionPointVisible( &m_selectionEnd );
	if ( m_vertScroll->m_topItem != top ) {
		PostEvent( EV_Time_Dragged, 0.25f );
	}
}

void UIMultiLineEdit::BoundSelectionPoint( UIMultiLineEditPoint *pos ) {
	if ( pos->line >= m_lines.getCount() ) {
		pos->line = m_lines.getCount() - 1;
	}

	if ( pos->line < 0 ) {
		pos->line = 0;
	}

	str &line = LineFromLineNumber( pos->line, true );

	if ( pos->column > line.length() ) {
		pos->column = line.length();
	}

	if ( pos->column < 0 ) {
		pos->column = 0;
	}
}

void UIMultiLineEdit::Empty( void ) {
	m_lines.RemoveAllItems();
	m_lines.AddTail( str( "" ) );
	m_selectionStart.line = 0;
	m_selectionStart.column = 0;
	m_selectionEnd.line = 0;
	m_selectionEnd.column = 0;
	if ( m_vertScroll ) {
		m_vertScroll->m_numItems = 1;
		m_vertScroll->m_topItem = 0;
	}

	m_modified = false;
}

void UIMultiLineEdit::setData( const char *text ) {
	str  line( "" );
	char ch[2];

	ch[1] = 0;
	if ( !text ) {
		Empty();
		return;
	}

	m_lines.RemoveAllItems();
	while ( *text ) {
		if ( *text == '\n' ) {
			m_lines.AddTail( line );
			line = "";
		} else if ( *text != '\r' ) {
			ch[0] = *text;
			line.append( ch );
		}

		text++;
	}

	m_lines.AddTail( line );
	m_selectionEnd.column = 0;
	m_selectionEnd.line = 0;
	m_selectionStart.column = 0;
	m_selectionStart.line = 0;
	if ( m_vertScroll ) {
		m_vertScroll->m_numItems = m_lines.getCount();
		m_vertScroll->m_topItem = 0;
	}

	m_modified = false;
}

void UIMultiLineEdit::UpdateCvarEvent( Event *ev ) {
	const char *value;

	if ( m_cvarName.length() ) {
		value = uii.Cvar_Get( m_cvarName.c_str(), "" );
		if ( value ) {
			setData( value );
		}
	}
}

void UIMultiLineEdit::CopySelection( void ) {
	UIMultiLineEditPoint *first;
	UIMultiLineEditPoint *second;
	int                   i;

	if ( !IsSelectionEmpty() ) {
		str line;
		str text( "" );

		SortSelection( &first, &second );
		line = LineFromLineNumber( first->line, true );
		text += line.c_str() + first->column;
		if ( first->line != second->line ) {
			for ( i = first->line + 1; i < second->line; i++ ) {
				text += "\n" + LineFromLineNumber( i, true );
			}

			line = LineFromLineNumber( second->line, true );
			line.CapLength( second->column );
			text += "\n" + line;
		} else {
			text.CapLength( second->column - first->column );
		}

		uii.SetClipboard( text.c_str() );
	}
}

void UIMultiLineEdit::DeleteSelection( void ) {
	UIMultiLineEditPoint *first;
	UIMultiLineEditPoint *second;
	int                   i;
	int                   j;
	int                   start;
	int                   end;
	str                  *line;

	if ( ( m_selectionEnd.column == m_selectionStart.column ) && ( m_selectionEnd.line == m_selectionStart.line ) ) {
		return;
	}

	m_modified = true;
	SortSelection( &first, &second );
	if ( first->line == second->line ) {
		line = &LineFromLineNumber( first->line, true );
		end = line->length() + ( first->column - second->column );
		start = first->column;
		while ( start < end ) {
			( *line )[start] = ( *line )[second->column + start - first->column];
			start++;
		}

		line->CapLength( end );
		second->line = first->line;
		second->column = first->column;
		EnsureSelectionPointVisible( first );
	} else {
		if ( second->line - first->line > 1 ) {
			i = 0;
			m_lines.IterateFromHead();
			for ( ; m_lines.IsCurrentValid() && ( i < second->line ); i++ ) {
				if ( i > first->line ) {
					m_lines.RemoveCurrentSetPrev();
					second->line--;
					i--;
				}

				m_lines.IterateNext();
			}
		}

		j = 0;
		m_lines.IterateFromHead();
		for ( ; m_lines.IsCurrentValid() && ( j < first->line ); j++ ) {
			m_lines.IterateNext();
		}

		if ( j == first->line ) {
			line = &m_lines.getCurrent();
			line->CapLength( first->column );
			m_lines.IterateNext();
			line->append( m_lines.getCurrent().c_str() + second->column );
			m_lines.RemoveCurrentSetPrev();
			second->line = first->line;
			second->column = first->column;
			m_vertScroll->m_numItems = m_lines.getCount();
			EnsureSelectionPointVisible( first );
		}
	}
}

void UIMultiLineEdit::CharEvent( int ch ) {
	str *line;
	int  i;

	if ( m_editable ) {
		if ( ( ( ch >= 32 ) && ( ch < 127 ) ) || ( ch == '\t' ) ) {
			DeleteSelection();
			m_modified = true;
			line = &LineFromLineNumber( m_selectionStart.line, true );
			line->append( " " );
			for ( i = line->length() - 1; i > m_selectionStart.column; i-- ) {
				( *line )[i] = ( *line )[i - 1];
			}

			( *line )[m_selectionStart.column] = ch;
			m_selectionStart.column++;
			m_selectionEnd.column++;
		} else if ( ch == '\b' ) {
			if ( IsSelectionEmpty() ) {
				m_extendSelection = true;
				KeyEvent( K_LEFTARROW, 0 );
				m_extendSelection = false;
			}

			DeleteSelection();
		} else if ( ch == '\r' ) {
			DeleteSelection();
			m_modified = true;
			line = &LineFromLineNumber( m_selectionStart.line, false );

			str rest;

			rest = line->c_str() + m_selectionStart.column;
			line->CapLength( m_selectionStart.column );
			if ( !m_lines.IsCurrentValid() ) {
				m_lines.AddTail( rest );
			} else {
				m_lines.InsertAfterCurrent( rest );
			}

			m_selectionStart.line++;
			m_selectionStart.column = 0;
			m_selectionEnd = m_selectionStart;
			m_vertScroll->m_numItems = m_lines.getCount();
			EnsureSelectionPointVisible( &m_selectionEnd );
		}
	}
}

void UIMultiLineEdit::PasteSelection( void ) {
	str text( uii.GetClipboard() );
	int i;

	DeleteSelection();
	for ( i = 0; i < text.length(); i++ ) {
		if ( text[i] == '\n' ) {
			CharEvent( '\r' );
		} else {
			CharEvent( text[i] );
		}
	}
}

UIMultiLineEdit::UIMultiLineEdit() : m_dragPoint( 0, 0 ) {
	m_vertScroll = NULL;
	m_mouseState = 0;
	m_extendSelection = false;
	m_editable = true;
	Empty();
}

int UIMultiLineEdit::KeyEvent( int key, int time ) {
	int                   ret;
	int                   line;
	UIMultiLineEditPoint *selection;

	ret = 0;
	switch ( key ) {
	case K_DOWNARROW:
		ret = 1;
		m_selectionEnd.line++;
		goto update;

	case K_UPARROW:
		m_selectionEnd.line--;
		goto handled;

	case K_LEFTARROW:
		m_selectionEnd.column--;
		if ( m_selectionEnd.column < 0 ) {
			m_selectionEnd.line--;
			m_selectionEnd.column = 999999;
		}

		if ( m_selectionEnd.line < 0 ) {
			m_selectionEnd.column = 0;
		}

		goto handled;

	case K_RIGHTARROW: {
		int column = m_selectionEnd.column;

		m_selectionEnd.column++;
		selection = &m_selectionEnd;
		BoundSelectionPoint( selection );
		if ( m_selectionEnd.column == column ) {
			m_selectionEnd.line++;
			m_selectionEnd.column = 0;
			if ( m_selectionEnd.line >= m_lines.getCount() ) {
				m_selectionEnd.line--;
				m_selectionEnd.column = 999999;
			}
		}
	}

		goto handled;

	case K_HOME:
		if ( uii.IsKeyDown( K_CTRL ) ) {
			m_selectionEnd.column = 0;
			m_selectionEnd.line = 0;
		} else {
			m_selectionEnd.column = 0;
		}

		goto handled;

	case K_END:
		if ( uii.IsKeyDown( K_CTRL ) ) {
			m_selectionEnd.column = 999999;
			m_selectionEnd.line = m_lines.getCount();
		} else {
			m_selectionEnd.column = 999999;
		}

		goto handled;

setline:
		m_selectionEnd.line = line;
handled:
		ret = 1;
update:
		selection = &m_selectionEnd;
		BoundSelectionPoint( selection );
		if ( !uii.IsKeyDown( K_SHIFT ) && !m_extendSelection ) {
			m_selectionStart = m_selectionEnd;
		}

		EnsureSelectionPointVisible( selection );
		break;

	default:
		break;

	case K_MWHEELUP:
		m_vertScroll->AttemptScrollTo( m_vertScroll->m_topItem - 2 );
		ret = 1;
		break;

	case K_MWHEELDOWN:
		m_vertScroll->AttemptScrollTo( m_vertScroll->m_topItem + 2 );
		ret = 1;
		break;

	case K_PGUP:
		line = m_vertScroll->m_topItem;
		if ( m_selectionEnd.line != line ) {
			goto setline;
		}

		m_selectionEnd.line -= m_vertScroll->m_pageHeight;
		goto handled;

	case K_PGDN: {
		int page = m_vertScroll->m_pageHeight;
		int top = m_vertScroll->m_topItem;

		if ( m_selectionEnd.line == top + page - 1 ) {
			m_selectionEnd.line += page;
		} else {
			m_selectionEnd.line = top + page - 1;
		}
	}

		goto handled;

	case K_INS:
		if ( !IsSelectionEmpty() ) {
			if ( uii.IsKeyDown( K_CTRL ) ) {
				CopySelection();
			} else if ( uii.IsKeyDown( K_SHIFT ) ) {
				PasteSelection();
			}
		}

		ret = 1;
		break;

	case K_DEL:
		if ( IsSelectionEmpty() ) {
			m_extendSelection = true;
			KeyEvent( K_RIGHTARROW, 0 );
			ret = 1;
			m_extendSelection = false;
		} else {
			if ( uii.IsKeyDown( K_SHIFT ) ) {
				CopySelection();
				ret = 1;
				DeleteSelection();
			} else {
				ret = 1;
				DeleteSelection();
			}
		}

		break;
	}

	return ret;
}

CLASS_DECLARATION( UIWidget, UIMultiLineEdit, NULL ) {
	{ &W_LeftMouseDown, &UIMultiLineEdit::MouseDown },
	{ &W_LeftMouseUp, &UIMultiLineEdit::MouseUp },
	{ &W_LeftMouseDragged, &UIMultiLineEdit::MouseDragged },
	{ &EV_Time_Dragged, &UIMultiLineEdit::DragTimer },
	{ &W_SizeChanged, &UIMultiLineEdit::SizeChanged },
	{ &EV_UIMultiLineEdit_UpdateCvarEvent, &UIMultiLineEdit::UpdateCvarEvent },
	{ &EV_UIMultiLineEdit_SetEdit, &UIMultiLineEdit::SetEdit },
	{ NULL, NULL }
};

class UIOffset2D {
public:
	float x;
	float y;

	UIOffset2D &Clear( void );
};

UIOffset2D &UIOffset2D::Clear( void ) {
	x = 0;
	y = 0;
	return *this;
}

void UIMultiLineEdit::SizeChanged( Event *ev ) {
	m_vertScroll->m_pageHeight = (int)( m_frame.size.height / m_font->getHeight() );
	m_vertScroll->InitFrameAlignRight( this );
}

void UIMultiLineEdit::SortSelection( UIMultiLineEditPoint **first, UIMultiLineEditPoint **second ) {
	if ( m_selectionStart.line < m_selectionEnd.line ) {
		*first = &m_selectionStart;
		*second = &m_selectionEnd;
	} else {
		if ( m_selectionStart.line <= m_selectionEnd.line && m_selectionStart.column <= m_selectionEnd.column ) {
			*first = &m_selectionStart;
			*second = &m_selectionEnd;
		} else {
			*first = &m_selectionEnd;
			*second = &m_selectionStart;
		}
	}
}

void UIMultiLineEdit::EnsureSelectionPointVisible( UIMultiLineEditPoint *pos ) {
	int top;

	top = m_vertScroll->m_topItem;
	if ( ( top > pos->line ) || ( pos->line >= m_vertScroll->m_topItem + m_vertScroll->m_pageHeight ) ) {
		if ( top > pos->line ) {
			top = pos->line;
		} else {
			top = pos->line - m_vertScroll->m_pageHeight + 1;
			if ( top < 0 ) {
				top = 0;
			}
		}

		m_vertScroll->m_topItem = top;
	}
}

bool UIMultiLineEdit::IsSelectionEmpty( void ) {
	return ( m_selectionStart.column == m_selectionEnd.column ) && ( m_selectionStart.line == m_selectionEnd.line );
}

void UIMultiLineEdit::SetEdit( Event *ev ) {
	m_editable = ev->GetInteger( 1 ) != 0;
}

void UIMultiLineEdit::getData( str &data ) {
	data = "";

	int i = 0;

	m_lines.IterateFromHead();
	for ( ; m_lines.IsCurrentValid(); i++ ) {
		data.append( m_lines.getCurrent() );
		if ( i != m_lines.getCount() - 1 ) {
			data.append( "\n" );
		}

		m_lines.IterateNext();
	}
}

void UIMultiLineEdit::FrameInitialized( void ) {
	if ( m_vertScroll ) {
		delete m_vertScroll;
	}

	m_vertScroll = new UIVertScroll;
	m_vertScroll->m_pageHeight = (int)( m_frame.size.height / m_font->getHeight() );
	m_vertScroll->m_topItem = 0;
	m_vertScroll->m_numItems = m_lines.getCount();
	m_vertScroll->InitFrameAlignRight( this );
	Connect( this, W_SizeChanged, W_SizeChanged );
	AllowActivate( true );
}

void UIMultiLineEdit::Draw( void ) {
	UColor                white( UWhite );
	UColor                selection( 0, 0, 0.5f, 1.0f );
	UIMultiLineEditPoint *first;
	UIMultiLineEditPoint *second;
	int                   i;
	int                   line;
	float                 y;
	const char           *text;
	int                   length;
	int                   endx;
	int                   width;
	int                   x2;
	int                   w;
	int                   restlen;
	float                 fwidth;

	first = NULL;
	second = NULL;
	SortSelection( &first, &second );
	i = 0;
	m_lines.IterateFromHead();
	while ( i < m_vertScroll->m_topItem ) {
		i++;
		m_lines.IterateNext();
	}

	y = 0;
	line = m_vertScroll->m_topItem;
	while ( m_lines.IsCurrentValid() ) {
		if ( !( y < m_frame.size.height ) ) {
			return;
		}

		text = m_lines.getCurrent().c_str();
		length = m_lines.getCurrent().length();
		endx = 0;
		if ( line < first->line || line > second->line ) {
			m_font->setColor( m_foregroundColor );
			Print( m_font, 0, y, text, -1, 0, 0, 0, 1, 1 );
		} else {
			width = m_font->getWidth( text, -1 );
			fwidth = width;
			if ( line > first->line && line < second->line ) {
				DrawBox( 0, y, fwidth, m_font->getHeight(), selection, 1.0f );
				m_font->setColor( white );
				Print( m_font, 0, y, text, -1, 0, 0, 0, 1, 1 );
			} else {
				if ( line == first->line && line == second->line ) {
					int x;

					if ( first->column == second->column ) {
						endx = m_font->getWidth( text, first->column );
						m_font->setColor( m_foregroundColor );
						Print( m_font, 0, y, text, -1, 0, 0, 0, 1, 1 );
					} else {
						x = m_font->getWidth( text, first->column );
						restlen = second->column - first->column;
						x2 = x + m_font->getWidth( &text[first->column], restlen );
						endx = x2;
						if ( x != 0 ) {
							m_font->setColor( m_foregroundColor );
							Print( m_font, 0, y, text, first->column, 0, 0, 0, 1, 1 );
						}

						w = x2 - x;
						if ( w != 0 ) {
							DrawBox( x, y, w, m_font->getHeight(), selection, 1.0f );
							m_font->setColor( white );
							Print( m_font, x, y, &text[first->column], second->column - first->column, 0, 0, 0, 1, 1 );
						}

						if ( length - second->column ) {
							m_font->setColor( m_foregroundColor );
							Print( m_font, endx, y, &text[second->column], -1, 0, 0, 0, 1, 1 );
						}

						if ( first == &m_selectionEnd ) {
							endx = x;
						} else {
							endx = x2;
						}
					}

					m_font->getWidth( text, second->column );
					m_font->getWidth( text, first->column );
				} else if ( line == first->line ) {
					float fx;
					int   x;

					x = m_font->getWidth( text, first->column );
					if ( first->column != 0 ) {
						m_font->setColor( m_foregroundColor );
						Print( m_font, 0, y, text, first->column, 0, 0, 0, 1, 1 );
					}

					fx = x;
					if ( fx < fwidth ) {
						m_font->setColor( white );
						DrawBox( fx, y, fwidth - fx, m_font->getHeight(), selection, 1.0f );
						Print( m_font, fx, y, &text[first->column], -1, 0, 0, 0, 1, 1 );
					}

					if ( first == &m_selectionEnd ) {
						endx = x;
					}
				} else if ( line == second->line ) {
					float fx;
					int   x;

					x = m_font->getWidth( text, second->column );
					if ( x != 0 ) {
						m_font->setColor( white );
						DrawBox( 0, y, x, m_font->getHeight(), selection, 1.0f );
						Print( m_font, 0, y, text, second->column, 0, 0, 0, 1, 1 );
					}

					fx = x;
					if ( fx < fwidth ) {
						m_font->setColor( m_foregroundColor );
						Print( m_font, fx, y, &text[second->column], -1, 0, 0, 0, 1, 1 );
					}

					if ( second == &m_selectionEnd ) {
						endx = x;
					}
				}
			}
		}

		if ( m_selectionEnd.line == line && uii.realtime % 750 >= 375 && IsActive() ) {
			DrawBox( endx, y, 2.0f, m_font->getHeight(), UBlack, 1.0f );
		}

		line++;
		y += m_font->getHeight();
		m_lines.IterateNext();
	}
}

void UIMultiLineEdit::MouseUp( Event *ev ) {
	CancelEventsOfType( EV_Time_Dragged );
	if ( uWinMan.getFirstResponder() == this ) {
		uWinMan.setFirstResponder( NULL );
	}

	if ( m_mouseState == 1 ) {
		EnsureSelectionPointVisible( &m_selectionEnd );
	}

	m_mouseState = 0;
}
