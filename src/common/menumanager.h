#ifndef __MENUMANAGER_H__
#define __MENUMANAGER_H__

#include "listener.h"
#include "stack.h"

class Menu;

class MenuManager : public Listener {
protected:
	Container<Menu *> m_menus;
	Stack<Menu *>     m_showMenuStack;
	Stack<Menu *>     m_pushMenuStack;
	bool              m_locked;
	bool              m_controller;

	Menu *SwapMenu( Menu *menu, bool visible );

public:
	CLASS_PROTOTYPE( MenuManager );

	MenuManager();
	virtual ~MenuManager();

	Menu                      *CurrentMenu( void );
	int                        AddMenu( Menu *menu );
	__declspec( nothrow ) void DeleteMenu( Menu *menu );
	void                       Lock( Event *ev );
	void                       Unlock( Event *ev );
	bool                       isLocked( void ) { return m_locked; }
	bool                       isController( void ) { return m_controller; }
	bool                       SetController( bool controller );
	void                       ResetCVars( const char *name );
	bool                       RestoreCVars( const char *name );
	void                       SaveCVars( const char *name );
	bool                       PushMenu( str name );
	void                       PushMenu( Event *ev );
	bool                       ForceMenu( str name );
	bool                       ShowMenu( str name );
	void                       PopMenu( qboolean restore_cvars );
	bool                       ClearMenus( unsigned char force );
	void                       PassEventToWidget( str name, Event *ev );
	Menu                      *FindMenu( str name );
	Menu                      *FindMenu( str name, bool controller );
	void                       RealignMenus( void );
	void                       DeleteAllMenus( void );
	void                       UpdateAllMenus( void );
	void                       ListMenus( void );
	void                       CheckRestart( void );
};

extern MenuManager menuManager;

#endif
