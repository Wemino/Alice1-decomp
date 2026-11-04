#ifndef __UIFIELD_H__
#define __UIFIELD_H__

#include "uiwidget.h"

class UIFieldEdit {
public:
	char m_buffer[256];
	int  m_cursor;

	UIFieldEdit();
};

class UIField : public UIWidget {
private:
	UIFieldEdit m_edit;

public:
	UIField();
	virtual int KeyEvent( int key, int time );
	CLASS_PROTOTYPE( UIField );

	virtual void CharEvent( int ch );
	virtual void UpdateData( void );
	virtual void Draw( void );
};

#endif
