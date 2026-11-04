#ifndef __UICHECKBOX_H__
#define __UICHECKBOX_H__

#include "uiwidget.h"

class UICheckBox : public UIWidget {
protected:
	str               m_checkedCommand;
	str               m_uncheckedCommand;
	UIReggedMaterial *m_checkedMaterial;
	UIReggedMaterial *m_uncheckedMaterial;
	bool              m_checked;
	bool              m_pressed;
	float             m_checkWidth;
	float             m_checkHeight;

public:
	UICheckBox();
	CLASS_PROTOTYPE( UICheckBox );

	virtual void Draw( void );
	virtual int  KeyEvent( int key, int time );
	virtual void UpdateData( void );
	void         CharEvent( int ch );
	void         Pressed( Event *ev );
	void         MouseExited( Event *ev );
	void         MouseEntered( Event *ev );
	bool         isChecked( void );
	void         Released( Event *ev );
	void         UpdateCvar( void );
	void         SetCheckedCommand( Event *ev );
	void         SetUncheckedCommand( Event *ev );
	void         SetCheckedShader( Event *ev );
	void         SetUncheckedShader( Event *ev );
};

#endif
