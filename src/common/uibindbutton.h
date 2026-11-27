#ifndef __UIBINDBUTTON_H__
#define __UIBINDBUTTON_H__

#include "uilabel.h"
#include "uibutton.h"

class UIBindButton : public UIButton {
protected:
	str               m_bindCommand;
	int               m_bindingIndex;
	int               m_waitingForKey;
	int               m_alternate;
	str               m_bindSound;
	str               m_pressSound;
	str               m_keyString;
	bool              m_hasKeyImage;
	UIReggedMaterial *m_keyMaterial;

public:
	UIBindButton();
	UIBindButton( str bindSound, str pressSound );
	CLASS_PROTOTYPE( UIBindButton );

	virtual void DrawPressed( void );
	virtual void DrawUnpressed( void );
	virtual int  KeyEvent( int key, int time );

	void SetAlternate( int alternate );
	void SetCommand( Event *ev );
	void SetCommand( str cmd );
	void Pressed( void );
	void Clear( void );
	str  getPressSound( void ) { return m_pressSound; }
	void Pressed( Event *ev );
};

class bind_t;
class UIWidget3D;
class UIVertScroll;

class UIFakkBindList : public UIWidget {
protected:
	bool                  m_widgetsCreated;
	UIVertScroll         *m_vertScroll;
	UIReggedMaterial     *m_pressKeyMaterial;
	UIWidget             *m_pressKeyLabel;
	Container<UIWidget *> m_bindWidgets;
	int                   m_activeRow;
	int                   m_activeColumn;
	bind_t               *m_bind;
	int                   m_animTimer;
	int                   m_animRow;
	UIWidget3D           *m_alice3D;

public:
	UIFakkBindList();
	virtual ~UIFakkBindList();
	CLASS_PROTOTYPE( UIFakkBindList );

	virtual void FrameInitialized( void );
	virtual void Draw( void );
	virtual int  KeyEvent( int key, int time );
	void         Highlight( UIWidget *label );
	int          SetActiveRow( UIWidget *label );
	void         DrawPressKey( UIRect2D rect );
	void         Filename( Event *ev );
	void         CreateBindWidgets( void );
	void         SetAnimState( void );
};

class UIFakkBindListLabel : public UILabel {
protected:
	UIFakkBindList *m_bindList;
	UIBindButton   *m_bindButton;

public:
	UIFakkBindListLabel();
	UIFakkBindListLabel( UIFakkBindList *list );

	UIBindButton *getBindButton( void );
	void          Pressed( Event *ev );
	void          MouseEntered( Event *ev );
	void          setBindButton( UIBindButton *button );
	CLASS_PROTOTYPE( UIFakkBindListLabel );
};

inline UIBindButton *UIFakkBindListLabel::getBindButton( void ) {
	return m_bindButton;
}

inline void UIFakkBindListLabel::setBindButton( UIBindButton *button ) {
	m_bindButton = button;
}

#endif
