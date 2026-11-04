#ifndef __UILAYOUT_H__
#define __UILAYOUT_H__

#include "listener.h"
#include "stack.h"

class Script;
class UIWidget;
class UIWidgetContainer;

class UILayout : public Listener {
public:
	CLASS_PROTOTYPE( UILayout );
	Script            *m_script;
	Stack<Script *>    m_scriptStack;
	UIWidgetContainer *m_currentContainer;
	UIWidget          *m_currentWidget;

	UILayout( const char *name = NULL );
	void Load( const char *name );
	void ProcessCommands( void );

	UIWidget *getCurrentWidget( void );
	void      SkipLine( Event *ev );
	void      SkipToEndif( Event *ev );
	void      StartBlock( Event *ev );
	void      EndBlock( Event *ev );
	void      SkipBlock( Event *ev );
	void      CreateWidgetContainer( Event *ev );
};

#endif
