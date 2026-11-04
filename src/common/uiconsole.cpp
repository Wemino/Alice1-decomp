#include "uiconsole.h"
#include "keycodes.h"
#include "uifloatingconsole.h"
#include "uivertscroll.h"
#include "uiwidget3d.h"

Event W_Console_ChildSizeChanged( "_console_childsizechanged", EV_DEFAULT, NULL, NULL, "Signal that the child area of the floating window has changed" );

UIConsole::UIConsole() : m_historyPosition( 0 ),
						 m_editLine( "" ),
						 m_scroll( NULL ),
						 m_firstLine( 0 ),
						 m_numLines( 0 ),
						 m_cursor( 0 ),
						 m_completionPrefix( "" ),
						 m_completionReset( true ),
						 m_consolehandler( NULL ) {
	int i;

	for ( i = 0; i < MAX_CONSOLE_LINES; i++ ) {
		m_lines[i].m_numRows = 0;
	}

	m_scroll = new UIVertScroll;
	m_scroll->m_noRescale = true;
	AllowActivate( true );
}

int UIConsole::getFirstLine( void ) {
	return m_firstLine;
}

void UIConsole::AddHistory( void ) {
	if ( m_history.IterateFromTail() ) {
		if ( m_history.getCurrent() != m_editLine ) {
			m_history.AddTail( m_editLine );
		}
	} else {
		m_history.AddTail( m_editLine );
	}

	while ( m_history.getCount() > 20 ) {
		m_history.IterateFromHead();
		m_history.RemoveCurrentSetNext();
	}

	m_historyPosition = 0;
}

CLASS_DECLARATION( UIWidget, UIConsole, NULL ) {
	{ &W_SizeChanged, &UIConsole::OnSizeChanged },
	{ NULL, NULL }
};

void UIFloatingConsole::FrameInitialized( void ) {
	UIWidget *parent;

	UIFloatingWindow::FrameInitialized();

	m_status = new UIStatusBar( 1, 20 );
	m_status->m_noRescale = true;
	parent = m_childSpace;
	m_status->InitFrame( parent, 0, 0, 20, 20, BORDER_NONE, "courier-14" );
	m_status->EnableSizeBox( this );
	m_status->setTitle( str( "" ) );
	m_edit = new UIConsole;
	m_edit->m_noRescale = true;
	m_edit->InitFrame( m_childSpace, 0, 0, 20, 20, BORDER_NONE, "courier-14" );
	setConsoleColor( m_consoleColor );
	setConsoleBackground( m_backgroundColor, m_backgroundAlpha );
	m_edit->setConsoleHandler( m_consolehandler );
	m_childSpace->Connect( this, W_SizeChanged, W_Console_ChildSizeChanged );
	m_childSpace->AllowActivate( false );
	OnChildSizeChanged( NULL );
	UIWidget::m_backgroundColor.a = 0;
	m_alpha = 1;
	m_childSpace->setBackgroundAlpha( 1 );
}

int UIConsole::KeyEvent( int key, int time ) {
	int           len;
	UIVertScroll *scroll;
	UIVertScroll *scroll2;
	UIVertScroll *scroll3;
	const char   *completion;
	int           page;
	int           limit;

	if ( key != K_TAB && key != K_BACKSPACE ) {
		m_completionReset = true;
	}

	switch ( key ) {
	case K_BACKSPACE:
		if ( !m_cursor ) {
			break;
		}

		if ( m_completionReset ) {
			m_editLine = str( m_editLine, 0, m_cursor - 1 ) + ( m_editLine.c_str() + m_cursor );
			m_cursor--;
		} else {
			m_editLine = m_completionPrefix;
			len = m_editLine.length();
			m_cvarCompletionIndex = 0;
			m_commandCompletionIndex = 0;
			m_completionReset = true;
			m_cursor = len;
		}
		break;

	case K_DEL:
		len = m_editLine.length();
		if ( m_cursor >= len ) {
			break;
		}

		m_editLine = str( m_editLine, 0, m_cursor ) + ( m_editLine.c_str() + m_cursor + 1 );
		break;

	case K_MWHEELUP:
		scroll = m_scroll;
		scroll->AttemptScrollTo( scroll->m_topItem - 2 );
		break;

	case K_MWHEELDOWN:
		scroll = m_scroll;
		scroll->AttemptScrollTo( scroll->m_topItem + 2 );
		break;

	case K_PGUP:
		scroll = m_scroll;
		if ( scroll->getNumItems() < scroll->getPageHeight() ) {
			break;
		}

		scroll->setTopItem( max( 0, scroll->getTopItem() - scroll->getPageHeight() ) );
		break;

	case K_PGDN:
		scroll = m_scroll;
		scroll2 = scroll;
		scroll3 = scroll2;
		if ( scroll->getNumItems() < scroll3->getPageHeight() ) {
			break;
		}

		page = scroll2->getPageHeight();
		limit = scroll->getNumItems();
		page += scroll->getTopItem();
		limit -= scroll2->getPageHeight();
		scroll->setTopItem( ( page < limit ) ? ( scroll2->getPageHeight() + scroll->getTopItem() ) : ( scroll->getNumItems() - scroll2->getPageHeight() ) );
		break;

	case K_LEFTARROW:
		if ( m_cursor > 0 ) {
			m_cursor--;
		}
		break;

	case K_RIGHTARROW:
		len = m_editLine.length();
		if ( m_cursor < len ) {
			m_cursor++;
		}
		break;

	case K_HOME:
		if ( uii.IsKeyDown( K_CTRL ) ) {
			m_scroll->m_topItem = 0;
		} else {
			m_cursor = 0;
		}
		break;

	case K_END:
		if ( uii.IsKeyDown( K_CTRL ) ) {
			m_scroll->m_topItem = m_scroll->m_numItems;
		} else {
			m_cursor = m_editLine.length();
		}
		break;

	case K_UPARROW:
		if ( uii.IsKeyDown( K_CTRL ) ) {
			scroll = m_scroll;
			if ( scroll->m_topItem > 0 ) {
				scroll->m_topItem--;
			}
			break;
		}

		if ( !m_history.getCount() ) {
			break;
		}

		if ( !m_historyPosition ) {
			m_history.IterateFromTail();
			m_historyPosition = m_history.getPosition();
		} else {
			m_history.setPosition( m_historyPosition );
			if ( !m_history.IteratePrev() ) {
				break;
			}

			m_historyPosition = m_history.getPosition();
		}

		m_editLine = m_history.getCurrent();
		m_cursor = m_editLine.length();
		break;

	case K_DOWNARROW:
		if ( uii.IsKeyDown( K_CTRL ) ) {
			scroll = m_scroll;
			if ( scroll->m_topItem + scroll->m_pageHeight < scroll->m_numItems ) {
				scroll->m_topItem++;
			}
			break;
		}

		if ( !m_history.getCount() ) {
			break;
		}

		if ( !m_historyPosition ) {
			break;
		}

		m_history.setPosition( m_historyPosition );
		if ( !m_history.IterateNext() ) {
			m_editLine = "";
			m_cursor = 0;
			m_historyPosition = NULL;
			break;
		}

		m_historyPosition = m_history.getPosition();
		m_editLine = m_history.getCurrent();
		m_cursor = m_editLine.length();
		break;

	case K_ENTER:
		if ( !m_editLine.length() ) {
			break;
		}

		AddHistory();
		AddText( ( ">" + m_editLine + "\n" ).c_str() );
		if ( m_consolehandler ) {
			m_consolehandler( ( m_editLine + "\n" ).c_str() );
		}

		m_editLine = "";
		m_cursor = 0;
		break;

	case K_TAB:
		if ( m_completionReset ) {
			m_completionPrefix = m_editLine;
			m_completionReset = false;
			m_cvarCompletionIndex = 0;
			m_commandCompletionIndex = 0;
		}

		completion = uii.CompleteCommandByNumber( m_completionPrefix.c_str(), m_commandCompletionIndex++ );
		if ( !completion ) {
			completion = uii.CompleteVariableByNumber( m_completionPrefix.c_str(), m_cvarCompletionIndex++ );
		}

		if ( completion ) {
			m_editLine = completion + str( ' ' );
		} else {
			m_editLine = m_completionPrefix;
			m_completionReset = true;
		}

		m_cursor = m_editLine.length();
		break;
	}

	return 1;
}

UIFloatingConsole::~UIFloatingConsole() {
	if ( m_edit ) {
		delete m_edit;
		m_edit = NULL;
	}

	if ( m_status ) {
		delete m_status;
		m_status = NULL;
	}

	m_consolehandler = NULL;
}

void UIFloatingConsole::setConsoleHandler( void ( *consolehandler )( const char *text ) ) {
	if ( m_edit ) {
		m_edit->setConsoleHandler( consolehandler );
	} else {
		m_consolehandler = consolehandler;
	}
}

void UIFloatingConsole::OnChildSizeChanged( Event *ev ) {
	UIWidget *child = m_childSpace;
	UIRect2D  rect( 0, 0, child->getSize().width, child->getSize().height - m_status->getSize().height );

	m_edit->setFrame( rect );
}

void UIFloatingConsole::setConsoleColor( const UColor &color ) {
	m_consoleColor = color;

	if ( m_edit ) {
		m_edit->setForegroundColor( color );
	}

	if ( m_status ) {
		m_status->setForegroundColor( color );
	}
}

void UIFloatingConsole::setConsoleBackground( const UColor &color, float alpha ) {
	m_backgroundColor = color;
	m_alpha = alpha;
	m_backgroundAlpha = alpha;

	if ( m_edit ) {
		m_edit->setBackgroundAlpha( alpha );
		m_edit->setBackgroundColor( color, 1 );
	}

	if ( m_status ) {
		m_status->setBackgroundAlpha( alpha );
		m_status->setBackgroundColor( color, 1 );
	}
}

void UIFloatingConsole::Clear( void ) {
	if ( m_edit ) {
		m_edit->Clear();
	}
}

void UIConsole::CalcLineBreaks( item *line ) {
	str         current( "" );
	str         word( "" );
	const char *p;
	int         used;
	int         width;
	int         charwidth;
	int         spacewidth;
	int         i;
	int         pos;

	used = 0;
	width = 0;
	spacewidth = m_font->getCharWidth( ' ' );
	line->m_numRows = 0;
	p = line->m_text.c_str();
	for ( ; *p; p++ ) {
		if ( *p == ' ' ) {
			current.append( word + ' ' );
			used += width + spacewidth;
			word = "";
			width = 0;
		} else {
			charwidth = m_font->getCharWidth( *p );

			if ( width + charwidth + used > m_frame.size.width - m_scroll->getSize().width ) {
				if ( !used ) {
					line->m_rowLength[line->m_numRows] = word.length();
					used = charwidth;
					current = str( *p );
					width = 0;
					word = "";
				} else {
					line->m_rowLength[line->m_numRows] = current.length();
					used = width;
					current = word;
					width = charwidth;
					word = str( *p );
				}

				line->m_numRows++;
				if ( line->m_numRows == MAX_CONSOLE_ROWS - 1 ) {
					break;
				}
			} else {
				word += *p;
				width += charwidth;
			}
		}
	}

	if ( *p || width || used ) {
		line->m_rowLength[line->m_numRows++] = -1;
	}
	if ( 0 ) {
		pos = ( word == str( "" ) );
	}
	pos = 0;
	for ( i = 0; i < line->m_numRows; i++ ) {
		line->m_rowStart[i] = pos;
		if ( line->m_rowLength[i] != -1 ) {
			pos += line->m_rowLength[i];
		}
	}
}

void UIConsole::OnSizeChanged( Event *ev ) {
	int  i;
	int  lines;
	int  total;
	int  visible;
	int  accum;
	int  top;
	int  count;
	bool atstart;
	bool atend;

	lines = (int)( m_frame.size.height / (double)m_font->getHeight() );
	total = 0;
	top = -1;
	visible = 0;
	accum = 0;
	atstart = false;
	atend = false;

	m_scroll->InitFrameAlignRight( this );

	if ( ev ) {
		if ( m_scroll->m_topItem == 0 ) {
			atstart = true;
		}
		if ( m_scroll->m_topItem + m_scroll->m_pageHeight >= m_scroll->m_numItems ) {
			atend = true;
		}
	}

	lines--;
	if ( lines < 1 ) {
		lines = 1;
	}
	m_scroll->setPageHeight( lines );

	for ( i = m_firstLine; i != -1; i = getNextItem( i ) ) {
		accum += m_lines[i].m_numRows;
		if ( accum >= m_scroll->m_topItem && top == -1 ) {
			top = i;
		}
		CalcLineBreaks( &m_lines[i] );
		count = m_lines[i].m_numRows;
		total += count;
		if ( top == -1 || top == i ) {
			visible += count;
		}
	}

	m_scroll->setNumItems( total );
	if ( top == -1 || visible > m_scroll->m_numItems - m_scroll->m_pageHeight ) {
		atend = true;
	}
	if ( atend ) {
		m_scroll->m_topItem = m_scroll->m_numItems - m_scroll->m_pageHeight;
	} else if ( atstart ) {
		m_scroll->m_topItem = 0;
	} else {
		m_scroll->m_topItem = visible;
	}
}

void UIConsole::AddText( const char *text ) {
	item *line;
	int   scrollpos;
	bool  atBottom;
	int   total;
	int   value;
	int   i;

	atBottom = ( m_scroll->m_pageHeight + m_scroll->m_topItem >= m_scroll->m_numItems );
	scrollpos = m_scroll->m_topItem;
	if ( m_numLines == 0 ) {
		m_numLines = 1;
		m_lines[m_firstLine].m_text = "";
		m_lines[m_firstLine].m_numRows = 0;
	}

	line = &m_lines[getLastItem()];
	while ( *text ) {
		if ( *text == '\n' ) {
			CalcLineBreaks( line );
			line = &m_lines[AddLine()];
			scrollpos -= line->m_numRows;
			line->m_numRows = 0;
			line->m_text = "";
		} else {
			line->m_text += *text;
		}

		text++;
	}

	CalcLineBreaks( line );
	total = 0;
	for ( i = m_firstLine; i != -1; i = getNextItem( i ) ) {
		total += m_lines[i].m_numRows;
	}

	m_scroll->setNumItems( total );
	if ( !atBottom && scrollpos <= m_scroll->m_numItems - m_scroll->m_pageHeight ) {
		value = ( scrollpos < 0 ) ? 0 : scrollpos;
	} else {
		value = m_scroll->m_numItems - m_scroll->m_pageHeight;
	}

	m_scroll->m_topItem = value;

	if ( line->m_numRows == MAX_CONSOLE_ROWS - 1 ) {
		AddText( "\n" );
	}
}

void UIConsole::CharEvent( int ch ) {
	char c = ch;

	if ( c >= 32 && c <= 127 ) {
		m_completionReset = true;
		if ( m_cursor > m_editLine.length() ) {
			m_cursor = m_editLine.length();
		}

		if ( m_cursor < 0 ) {
			m_cursor = 0;
		}

		if ( m_cursor == m_editLine ) {
			m_editLine += c;
		} else if ( !m_cursor ) {
			m_editLine = str( c ) + m_editLine;
		} else {
			m_editLine = str( m_editLine, 0, m_cursor ) + c + ( m_editLine.c_str() + m_cursor );
		}

		m_cursor++;
	}
}

UIFloatingConsole::UIFloatingConsole() : m_status( NULL ),
										 m_consolehandler( NULL ),
										 m_consoleColor( 0, 0, 0, 1 ),
										 m_backgroundColor( 0, 0, 0, 1 ) {
	m_noRescale = true;
	setConsoleColor( UWhite );
	setConsoleBackground( UBlack, 1 );
}

void UIConsole::FrameInitialized( void ) {
	Connect( this, W_SizeChanged, W_SizeChanged );
	OnSizeChanged( NULL );
}

void UIConsole::DrawBottomLine( void ) {
	static str prompt( ">" );
	int        promptWidth;
	int        y;
	int        width;
	int        textWidth;
	int        x;

	promptWidth = m_font->getWidth( prompt.c_str(), -1 );
	y = (int)m_frame.size.height - m_font->getHeight();
	if ( m_completionReset || ( m_completionPrefix.length() >= m_editLine.length() ) ) {
		Print( m_font, 0.0, y, ( prompt + m_editLine ).c_str(), -1, 0.0, 0.0, 0.0, 1.0, 1.0 );
	} else {
		width = m_font->getWidth( m_completionPrefix.c_str(), -1 );
		textWidth = m_font->getWidth( m_editLine.c_str() + m_completionPrefix.length(), -1 );
		Print( m_font, 0.0, y, ( prompt + m_completionPrefix ).c_str(), -1, 0.0, 0.0, 0.0, 1.0, 1.0 );
		Print( m_font, promptWidth + width, y, m_editLine.c_str() + m_completionPrefix.length(), -1, 0.0, 0.0, 0.0, 1.0, 1.0 );
		UIRect2D rect( promptWidth + width, y, textWidth, m_font->getHeight() );
		DrawBoxWithSolidBorder( rect, UBlack, URed, 1, BOXSTYLE_BORDER, 1.0 );
	}

	if ( m_cursor > m_editLine.length() ) {
		m_cursor = m_editLine.length();
	}

	if ( m_cursor < 0 ) {
		m_cursor = 0;
	}

	if ( uii.realtime % 750 > 375 ) {
		if ( IsActive() ) {
			x = m_font->getWidth( m_editLine.c_str(), m_cursor );
			x += promptWidth;
			UIRect2D rect( x, y, 1.0, m_font->getHeight() );
			DrawBox( rect, m_foregroundColor, 1.0 );
		}
	}
}

void UIConsole::Draw( void ) {
	int   i;
	int   y;
	int   line;
	int   total;
	int   top;
	int   index;
	int   rows;
	item *current;

	m_font->setColor( m_foregroundColor );
	m_scroll->setSolidBorderColor( m_backgroundColor );
	m_scroll->setBackgroundColor( m_backgroundColor, true );
	m_scroll->setBackgroundAlpha( m_alpha );
	m_scroll->setForegroundColor( m_foregroundColor );
	if ( m_numLines ) {
		rows = m_scroll->m_pageHeight;
		y = (int)m_frame.size.height - ( rows + 2 ) * m_font->getHeight();
		line = m_firstLine;
		top = m_scroll->m_topItem - 1;
		total = 0;
		while ( line != -1 ) {
			total += m_lines[line].m_numRows;
			if ( total >= top ) {
				break;
			}

			line = getNextItem( line );
		}

		if ( line == -1 ) {
			return;
		}

		index = m_lines[line].m_numRows - total + top;
		for ( i = 0; i < m_scroll->m_pageHeight + 1; i++ ) {
			while ( line != -1 && index >= m_lines[line].m_numRows ) {
				line = getNextItem( line );
				index = 0;
			}

			if ( index >= 0 ) {
				if ( line == -1 || index >= m_lines[line].m_numRows ) {
					break;
				}

				current = &m_lines[line];
				Print( m_font, 0.0f, y, current->m_text.c_str() + current->m_rowStart[index], current->m_rowLength[index], 0.0f, 0.0f, 0.0f, 1.0f, 1.0f );
			}

			index++;
			y += m_font->getHeight();
		}
	}

	DrawBottomLine();
}

CLASS_DECLARATION( UIFloatingWindow, UIFloatingConsole, NULL ) {
	{ &W_Console_ChildSizeChanged, &UIFloatingConsole::OnChildSizeChanged },
	{ &UIFloatingWindow::W_ClosePressed, &UIFloatingConsole::OnClosePressed },
	{ NULL, NULL }
};
void UIFloatingConsole::OnClosePressed( Event *ev ) {
	SendSignal( UIFloatingWindow::W_ClosePressed );
}

int UIConsole::getNextItem( int index ) {
	int next;

	if ( index == -1 ) {
		return index;
	}

	next = index + 1;

	if ( m_numLines < MAX_CONSOLE_LINES ) {
		if ( next <= m_firstLine ) {
			if ( ( m_numLines + m_firstLine ) >= ( next + MAX_CONSOLE_LINES ) ) {
				return -1;
			}
		} else if ( ( next - m_firstLine ) >= m_numLines ) {
			return -1;
		}
	}

	if ( next >= MAX_CONSOLE_LINES ) {
		next = 0;
	}

	if ( next == m_firstLine ) {
		return -1;
	}

	return next;
}

int UIConsole::getLastItem( void ) {
	int index;

	index = m_numLines + m_firstLine - 1;

	if ( index >= MAX_CONSOLE_LINES ) {
		index -= MAX_CONSOLE_LINES;
	}

	return index;
}

void UIConsole::Clear( void ) {
	int i;

	for ( i = 0; i < MAX_CONSOLE_LINES; i++ ) {
		m_lines[i].m_numRows = 0;
	}

	m_numLines = 0;
	m_firstLine = 0;
	m_cursor = 0;
	m_editLine = "";
	if ( m_scroll ) {
		m_scroll->m_numItems = 0;
	}
}

int UIConsole::AddLine( void ) {
	int index;

	index = getLastItem() + 1;

	if ( index >= MAX_CONSOLE_LINES ) {
		index = 0;
	}

	if ( m_numLines >= MAX_CONSOLE_LINES ) {
		m_firstLine++;
		if ( m_firstLine >= MAX_CONSOLE_LINES ) {
			m_firstLine = 0;
		}
	} else {
		m_numLines++;
	}

	return index;
}

