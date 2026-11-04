#ifndef __UILISTBOX_H__
#define __UILISTBOX_H__

#include "uilistbase.h"

class UIListItem;

class UIListBoxPoint {
public:
	float x;
	float y;
};

class UIListBox : public UIListBase {
public:
	UIListBox();
	CLASS_PROTOTYPE( UIListBox );

	virtual void Draw( void );
	virtual void FrameInitialized( void );
	virtual void TrySelectItem( int index );
	virtual void DeleteAllItems( void );
	virtual void DeleteItem( int index );

	Container<UIListItem> m_itemlist;
	int                   m_clickTime;
	int                   m_clickItem;
	UIListBoxPoint        m_clickPoint;

	int  getNumItems( void );
	str  getItemText( int index );
	void AddItem( const char *item, const char *alias );
	void MouseReleased( Event *ev );
	void MousePressed( Event *ev );
	void LayoutAddListItem( Event *ev );
};

#endif
