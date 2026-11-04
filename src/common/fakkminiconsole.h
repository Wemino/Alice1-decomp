#ifndef __FAKKMINICONSOLE_H__
#define __FAKKMINICONSOLE_H__

#include "uiwidget.h"

#define BOX_MOVING_OUT	0
#define BOX_MOVING_IN	1
#define BOX_OUT			2
#define BOX_IN			3

class FakkMiniconsole : public UIWidget {
protected:
	Container<str> m_lines;
	int            m_maxLines;
	bool           m_realshow;
	int            m_boxstate;
	int            m_boxTime;
	int            m_boxSpeed;

public:
	FakkMiniconsole();
	CLASS_PROTOTYPE( FakkMiniconsole );

	virtual void Draw( void );

	void         Create( const UISize2D &size, const UColor &fgColor, const UColor &bgColor, float alpha );
	void         setShowState( void );
	void         OnSizeChanged( Event *ev );
	void         PostMoveinEvent( void );
	void         ChangeBoxState( int state );
	void         HandleBoxMoving( void );
	void         MoveInEvent( Event *ev );
	void         VerifyBoxOut( void );
	virtual void Print( const char *text );
	void         setRealShow( bool b );
};

#endif
