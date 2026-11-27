#ifndef __UILIST_H__
#define __UILIST_H__

#include "uiwidget.h"

class UIListItem {
public:
	str m_value;
	str m_displayName;

	UIListItem();
	UIListItem( const char *item, const char *alias );
	~UIListItem();

	void operator=( const UIListItem &item );
};

inline UIListItem::UIListItem() {
}

inline UIListItem::UIListItem( const char *item, const char *alias ) : m_value( *item ) {
	if ( alias ) {
		m_displayName = str( *alias );
	} else {
		m_displayName = str( *item );
	}
}

inline UIListItem::~UIListItem() {
}

inline void UIListItem::operator=( const UIListItem &item ) {
	m_value = item.m_value;
	m_displayName = item.m_displayName;
}

class UIList : public UIWidget {
protected:
	Container<UIListItem *> m_itemList;
	int                     m_currentItem;
	float                   m_arrowWidth;
	UIRect2D               *m_nextRegion;
	UIRect2D               *m_prevRegion;
	bool                    m_pressed;
	bool                    m_clicked;
	UIReggedMaterial       *m_prevMaterial;
	UIReggedMaterial       *m_prevPressedMaterial;
	UIReggedMaterial       *m_nextMaterial;
	UIReggedMaterial       *m_nextPressedMaterial;
	bool                    m_prevPressed;
	bool                    m_nextPressed;

public:
	UIList();
	virtual ~UIList();
	CLASS_PROTOTYPE( UIList );

	virtual void FrameInitialized( void );
	virtual int  KeyEvent( int key, int time );
	virtual void CharEvent( int key );
	virtual void UpdateData( void );
	virtual void UpdateUIElement( void );
	virtual void Draw( void );

	void ScrollPrev( void );
	void ScrollLoop( void );
	void ScrollNext( void );
	void AddItem( str item, str alias );
	void LayoutAddListItem( Event *ev );
	void Released( Event *ev );
	void Pressed( Event *ev );
	void MouseEntered( Event *ev );
};

class UIListIndex : public UIList {
public:
	virtual int KeyEvent( int key, int time );
};

#endif
