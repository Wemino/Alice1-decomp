#ifndef __UIFLOATINGWINDOW_H__
#define __UIFLOATINGWINDOW_H__

#include "uiwidget.h"

class UIChildSpaceWidget : public UIWidget {
public:
	CLASS_PROTOTYPE( UIChildSpaceWidget );

	virtual int KeyEvent( int key, int time );
};

class UIFloatingWindow : public UIWidget {
protected:
	UIPoint2D m_clickOffset;
	bool      m_dragging;
	UColor    m_titleBgColor;
	UColor    m_titleFgColor;

public:
	UIWidget *m_childSpace;
	bool      m_minimized;

protected:
	float     m_restoredHeight;
	UIPoint2D m_lastClickPoint;
	int       m_lastClickTime;
	UIWidget *m_closeButton;
	UIWidget *m_minimizeButton;

public:
	static Event W_ClosePressed;
	static Event W_MinimizePressed;

	CLASS_PROTOTYPE( UIFloatingWindow );

	UIFloatingWindow();
	virtual ~UIFloatingWindow();
	virtual void Draw( void );
	virtual void FrameInitialized( void );
	void         Pressed( Event *ev );
	void         Dragged( Event *ev );
	void         Released( Event *ev );
	void         ClosePressed( Event *ev );
	void         MinimizePressed( Event *ev );
	void         SizeChanged( Event *ev );
	void         OnActivated( Event *ev );
	void         Create( UIWidget *parent, const UIRect2D &rect, const char *title, const UColor &bgColor, const UColor &fgColor );
	UIWidget    *getChildSpace( void ) { return m_childSpace; }
	bool         IsMinimized( void ) { return m_minimized; }
};

#endif
