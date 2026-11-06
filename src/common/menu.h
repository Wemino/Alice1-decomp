#ifndef __MENU_H__
#define __MENU_H__

#include "listener.h"

class UIWidget;

class Menu : public Listener {
public:
	int  m_fullscreen;
	int  m_vidMode;
	bool m_controller;

	Container<UIWidget *> m_widgets;
	str                   m_name;

	Menu();
	Menu( str name );
	virtual ~Menu();
	CLASS_PROTOTYPE( Menu );

	void      setName( str name );
	int       getFullscreen( void ) { return m_fullscreen; }
	void      setFullscreen( int fullscreen ) { m_fullscreen = fullscreen; }
	void      setVidMode( int vidMode ) { m_vidMode = vidMode; }
	void      setController( bool controller ) { m_controller = controller; }
	bool      ResetCVars( const char *name );
	bool      RestoreCVars( const char *name );
	void      CheckRestart( void );
	void      AddMenuItem( UIWidget *widget );
	void      Update( void );
	void      PassEventToWidget( str name, Event &ev );
	void      ForceShow( void );
	void      RealignWidgets( void );
	UIWidget *GetContainerWidget( void );
	void      ActivateMenu( void );
	void      SaveCVars( const char *name );
	void      CopyCVars( Menu *menu );
	qboolean  isVisible( void );
	void      ForceHide( void );
	float     GetMaxMotionTime( void );
	void      HideMenu( Event *ev );
	void      ShowMenu( Event *ev );
};

#endif
