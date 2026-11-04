#ifndef __UIBUTTON_H__
#define __UIBUTTON_H__

#include "uiwidget.h"

class UIButtonBase : public UIWidget {
public:
	UIButtonBase();
	CLASS_PROTOTYPE( UIButtonBase );

	int m_pressed;
	str m_hoverSound;

	void Action( void );
	void Pressed( Event *ev );
	void Dragged( Event *ev );
	void Released( Event *ev );
	void MouseEntered( Event *ev );
	void MouseExited( Event *ev );
	void SetHoverSound( Event *ev );
};

class UIButton : public UIButtonBase {
public:
	UIButton();
	CLASS_PROTOTYPE( UIButton );

	virtual void Draw( void );
	virtual int  KeyEvent( int key, int time );
	virtual void DrawPressed( void );
	virtual void DrawUnpressed( void );
};

class ToggleCVar : public USignal {
private:
	str       m_cvar;
	UIButton *m_button;

public:
	ToggleCVar( UIButton *button = NULL, const char *cvar = NULL );
	CLASS_PROTOTYPE( ToggleCVar );

	void setCVar( const char *cvar );
	void setButton( UIButton *button );
	void Press( Event *ev );
};

class ExecCmd : public USignal {
private:
	UIButton *m_button;
	str       m_command;

public:
	ExecCmd( UIButton *button = NULL, const char *cmd = NULL );
	CLASS_PROTOTYPE( ExecCmd );

	void setCommand( const char *cmd );
	void setButton( UIButton *button );
	void Press( Event *ev );
};

extern Event W_Button_Pressed;
extern Event W_Button_HoverSound;

#endif
