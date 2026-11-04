#ifndef __UILISTBASE_H__
#define __UILISTBASE_H__

#include "uiwidget.h"

class UIVertScroll;

class UIListBase : public UIWidget {
protected:
	int           m_currentItem;
	UIVertScroll *m_vertScroll;

public:
	UIListBase();
	CLASS_PROTOTYPE( UIListBase );

	virtual void FrameInitialized( void );
	virtual int  KeyEvent( int key, int time );
	virtual void TrySelectItem( int index );
	virtual int  getNumItems( void );
	virtual void DeleteAllItems( void );
	virtual void DeleteItem( int index );
	int          getCurrentItem( void );
};

inline int UIListBase::getCurrentItem( void ) {
	return m_currentItem;
}

extern Event EV_UIListBase_ItemSelected;
extern Event EV_UIListBase_ItemDoubleClicked;
extern Event EV_Layout_AddListItem;

#endif
