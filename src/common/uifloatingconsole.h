#ifndef __UIFLOATINGCONSOLE_H__
#define __UIFLOATINGCONSOLE_H__

#include "uiconsole.h"
#include "uifloatingwindow.h"
#include "uistatusbar.h"

class UIFloatingConsole : public UIFloatingWindow {
protected:
	UIStatusBar       *m_status;
	SafePtr<UIConsole> m_edit;
	void ( *m_consolehandler )( const char *text );
	UColor m_consoleColor;
	UColor m_backgroundColor;
	float  m_backgroundAlpha;

public:
	UIFloatingConsole();
	CLASS_PROTOTYPE( UIFloatingConsole );

	virtual ~UIFloatingConsole();
	virtual void FrameInitialized( void );

	void OnClosePressed( Event *ev );
	void setConsoleColor( const UColor &color );
	void setConsoleBackground( const UColor &color, float alpha );
	void setConsoleHandler( void ( *consolehandler )( const char *text ) );
	void Clear( void );
	void OnChildSizeChanged( Event *ev );
	void AddText( const char *text );
};

inline void UIFloatingConsole::AddText( const char *text ) {
	if ( m_edit ) {
		m_edit->AddText( text );
	}
}

#endif
