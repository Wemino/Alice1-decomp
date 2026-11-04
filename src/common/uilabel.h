#ifndef __UILABEL_H__
#define __UILABEL_H__

#include "uiwidget.h"

class linkstring;

class UILabel : public UIWidget {
public:
	UILabel();
	virtual ~UILabel();
	CLASS_PROTOTYPE( UILabel );

	virtual void Draw( void );

	str                     m_label;
	Container<linkstring *> m_linkStrings;
	int                     m_shadow;

	void SetLabel( str label );
	void MouseExited( Event *ev );
	void LinkString( Event *ev );
	int  FindLinkString( str value );
	void SetDropShadow( Event *ev );
	void MouseEntered( Event *ev );
};

#endif
