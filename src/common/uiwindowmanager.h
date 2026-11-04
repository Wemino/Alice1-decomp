#ifndef __UIWINDOWMANAGER_H__
#define __UIWINDOWMANAGER_H__

#include "uiwidget.h"

class Binding {
public:
	str m_command;
	int m_key1;
	int m_key2;
};

class UIReggedMaterial {
public:
	str name;
	int hMat;
};

class UIWindowManager : public UIWidget {
protected:
	int               m_lastButtons;
	UIPoint2D         m_lastMousePos;
	SafePtr<UIWidget> m_mouseOverWidget;
	SafePtr<UIWidget> m_firstResponder;
	UIWidget         *m_activeControl;
	UIWidget         *m_backgroundWidget;
	UIReggedMaterial *m_cursor;
	str               m_cursorname;
	bool              m_showcursor;

public:
	CLASS_PROTOTYPE( UIWindowManager );

	Container<UIReggedMaterial *> m_materials;
	bool                          m_dead;
	UIWidget                     *m_bindactive;
	Container<Binding *>          m_bindings;

	UIWindowManager();
	virtual ~UIWindowManager();
	virtual void Shutdown( void );
	void         Init( const UIRect2D &rect, const char *font );

	void              setFirstResponder( UIWidget *responder );
	void              ActivateControl( UIWidget *control );
	void              ActivateFirstInContainer( void );
	UIWidget         *FindNextControl( UIWidget *control );
	UIWidget         *FindPrevControl( UIWidget *control );
	void              DeactivateCurrentSmart( void );
	UIWidget         *getFirstResponder( void );
	UIWidget         *getResponder( const UIPoint2D &pos );
	UIWidget         *ActiveControl( void );
	void              setBackgroundWidget( UIWidget *widget );
	UIWidget         *BindActive( void );
	bool              IsDead( void ) { return m_dead; }
	void              setBindActive( UIWidget *widget );
	void              showCursor( bool show );
	void              CharEvent( int ch );
	virtual int       KeyEvent( int key, int time );
	void              DeactivateCurrentControl( void );
	void              RegisterShadersFromList( void );
	UIReggedMaterial *RegisterShader( const str &name );
	UIReggedMaterial *RefreshShader( const str &name );
	UIReggedMaterial *RefreshStaticShader( const str &name, const str &image );
	void              CreateMenus( void );
	void              ServiceEvents( void );
	void              UpdateViews( void );
	str               GetKeyStringForCommand( str command, int index, int shift, int *first, int *second );
	void              BindKeyToCommand( str command, int key, int index, int shift );
	void              setCursor( const char *name );
	int               AddBinding( str name );
	void              ViewEvent( UIWidget *widget, Event &ev, float *pos, int buttons );
};

inline UIWidget *UIWindowManager::BindActive( void ) {
	return m_bindactive;
}

inline void UIWindowManager::setBindActive( UIWidget *widget ) {
	m_bindactive = widget;
}

extern UIWindowManager   uWinMan;
extern UIReggedMaterial *highlight_material;

#endif
