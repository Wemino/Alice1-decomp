#ifndef __UICONSOLE_H__
#define __UICONSOLE_H__

#include "uiwidget.h"
#include "ulist.h"

class UIVertScroll;

#define MAX_CONSOLE_LINES	300
#define MAX_CONSOLE_ROWS	10

class UIConsole : public UIWidget {
public:
	class item {
	public:
		str m_text;
		int m_numRows;
		int m_rowStart[MAX_CONSOLE_ROWS];
		int m_rowLength[MAX_CONSOLE_ROWS];
	};

protected:
	UList<str>    m_history;
	void         *m_historyPosition;
	item          m_lines[MAX_CONSOLE_LINES];
	str           m_editLine;
	UIVertScroll *m_scroll;
	int           m_firstLine;
	int           m_numLines;
	int           m_cursor;
	str           m_completionPrefix;
	bool          m_completionReset;
	int           m_commandCompletionIndex;
	int           m_cvarCompletionIndex;
	void ( *m_consolehandler )( const char *text );

public:
	CLASS_PROTOTYPE( UIConsole );

	virtual void FrameInitialized( void );
	virtual void Draw( void );
	virtual void CharEvent( int ch );
	virtual int  KeyEvent( int key, int time );

	void setConsoleHandler( void ( *consolehandler )( const char *text ) );
	void AddText( const char *text );
	void AddHistory( void );

	void OnSizeChanged( Event *ev );
	void DrawBottomLine( void );
	void CalcLineBreaks( item *line );

	void Clear( void );
	int  getFirstLine( void );
	int  getLastItem( void );
	int  AddLine( void );
	int  getNextItem( int index );

	UIConsole();
};

inline void UIConsole::setConsoleHandler( void ( *consolehandler )( const char *text ) ) {
	m_consolehandler = consolehandler;
}

extern Event W_Console_ChildSizeChanged;

#endif
