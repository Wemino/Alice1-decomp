#ifndef __UISTATUSBAR_H__
#define __UISTATUSBAR_H__

#include "uiwidget.h"

class UIWindowSizer : public UIWidget {
public:
	UIWidget *m_targetWidget;

protected:
	int       m_dragging;
	UIPoint2D m_dragStart;

public:
	UIWindowSizer();
	UIWindowSizer( UIWidget *w );
	CLASS_PROTOTYPE( UIWindowSizer );

	void      setTargetWidget( UIWidget *w );
	UIWidget *getTargetWidget( void );

	virtual void Draw( void );
	virtual void FrameInitialized( void );
	void         MouseDown( Event *ev );
	void         MouseDragged( Event *ev );
	void         MouseUp( Event *ev );
};

class UIStatusBar : public UIWidget {
protected:
	float          m_barHeight;
	int            m_barAlign;
	UIWidget      *m_sizeBoxWidget;
	bool           m_created;
	UIWindowSizer *m_sizer;

public:
	UIStatusBar();
	UIStatusBar( int align, float height );
	CLASS_PROTOTYPE( UIStatusBar );

	virtual void Draw( void );
	virtual void FrameInitialized( void );

	void AlignBar( int align, float height );
	void DontAlignBar( void );
	void SelfSized( Event *ev );
	void ParentSized( Event *ev );
	void EnableSizeBox( UIWidget *sizebox );
};

#endif
