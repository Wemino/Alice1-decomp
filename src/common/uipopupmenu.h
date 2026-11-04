#ifndef __UIPOPUPMENU_H__
#define __UIPOPUPMENU_H__

#include "uiwidget.h"

enum {
	UIP_NONE,
	UIP_EVENT,
	UIP_EVENT_STRING,
	UIP_SUBMENU,
	UIP_CMD,
	UIP_CVAR,
	UIP_SEPARATOR
};

class uipopup_describe {
public:
	str   m_title;
	void *m_userData;
	int   m_type;
	void *m_data;

	uipopup_describe();
	uipopup_describe( str title, int type, void *data, void *userData );
};

inline uipopup_describe::uipopup_describe( void ) {
	m_userData = NULL;
	m_type = UIP_NONE;
	m_data = NULL;
}

inline uipopup_describe::uipopup_describe( str title, int type, void *data, void *userData ) : m_title( title ) {
	m_userData = userData;
	m_type = type;
	m_data = data;
}

int UI_PopupTypeStringToInt( str type );

class UIPopupMenu : public UIWidget {
	friend class UIPulldownMenu;

protected:
	Container<uipopup_describe *> *m_describe;
	int                            m_selection;
	Listener                      *m_listener;
	UIPopupMenu                   *m_parentMenu;
	UIPopupMenu                   *m_submenu;
	int                            m_submenuIndex;
	UIFont                         m_marlett;
	bool                           m_dismissOnSelect;
	UColor                         m_highlightFgColor;
	UColor                         m_highlightBgColor;

public:
	UIPopupMenu();
	~UIPopupMenu();
	CLASS_PROTOTYPE( UIPopupMenu );

	virtual void Draw( void );

	void              setParentMenu( UIPopupMenu *parent );
	void              setHighlightFGColor( UColor color );
	void              setHighlightBGColor( UColor color );
	void              Dismiss( void );
	void              MouseMoved( Event *ev );
	void              MouseReleased( Event *ev );
	uipopup_describe *getDescribeFromPoint( const UIPoint2D &pos );
	void              setSelection( int sel );
	void              setNextSelection( void );
	void              setPrevSelection( void );
	void              MouseExited( Event *ev );
	virtual float     getDescribeHeight( uipopup_describe *item );
	virtual float     getDescribeWidth( uipopup_describe *item );
	void              MakeSubMenu( void );
	uipopup_describe *getSelectedDescribe( void );
	void              Create( Container<uipopup_describe *> *describe, Listener *target, UIRect2D *rect, int dropDown, float width );
	void              Create( Container<uipopup_describe *> *describe, Listener *target, const UIPoint2D &pos );
};

inline void UIPopupMenu::setParentMenu( UIPopupMenu *parent ) {
	m_parentMenu = parent;
}

inline void UIPopupMenu::setHighlightFGColor( UColor color ) {
	m_highlightFgColor = color;
}

inline void UIPopupMenu::setHighlightBGColor( UColor color ) {
	m_highlightBgColor = color;
}

#endif
