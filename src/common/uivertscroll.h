#ifndef __UIVERTSCROLL_H__
#define __UIVERTSCROLL_H__

#include "uiwidget.h"

#define VS_NONE			0
#define VS_UP_ARROW		1
#define VS_DOWN_ARROW	2
#define VS_THUMB		3
#define VS_PAGE_DOWN	4
#define VS_PAGE_UP		5

class UIVertScroll : public UIWidget {
public:
	int m_numItems;
	int m_pageHeight;
	int m_topItem;

protected:
	UIFont            m_marlett;
	int               m_pressedButton;
	UIRect2D          m_thumbRect;
	UIReggedMaterial *m_arrowMaterial;
	UIReggedMaterial *m_thumbMaterial;
	UIReggedMaterial *m_barMaterial;
	int               m_dragThumbOffset;
	int               m_dragStartItem;
	bool              m_frameInitialized;

public:
	UColor m_thumbColor;
	UColor m_borderColor;

	UIVertScroll();
	CLASS_PROTOTYPE( UIVertScroll );

	virtual void Draw( void );

	void MouseEnter( Event *ev );
	void MouseLeave( Event *ev );
	void MouseUp( Event *ev );
	void InitFrameAlignRight( UIWidget *parent );
	bool AttemptScrollTo( int position );
	void MouseDown( Event *ev );
	void MouseDragged( Event *ev );
	void Scroll( Event *ev );
	int  getItemFromHeight( float y );
	void DrawArrow( float y, const char *arrow, bool pressed );
	void DrawThumb( void );
	void setNumItems( int value );
	void setPageHeight( int value );
	void setTopItem( int value );
	int  getTopItem( void );
	int  getPageHeight( void );
	int  getNumItems( void );
	bool isScrollable( void );
	void setSolidBorderColor( const UColor &color );
	void setThumbColor( const UColor &color );
};

inline void UIVertScroll::setNumItems( int value ) {
	m_numItems = value;
}

inline void UIVertScroll::setPageHeight( int value ) {
	m_pageHeight = value;
}

inline void UIVertScroll::setTopItem( int value ) {
	m_topItem = value;
}

inline int UIVertScroll::getTopItem( void ) {
	return m_topItem;
}

inline int UIVertScroll::getPageHeight( void ) {
	return m_pageHeight;
}

inline int UIVertScroll::getNumItems( void ) {
	return m_numItems;
}

inline bool UIVertScroll::isScrollable( void ) {
	return m_numItems > m_pageHeight;
}

inline void UIVertScroll::setSolidBorderColor( const UColor &color ) {
	m_borderColor = color;
}

inline void UIVertScroll::setThumbColor( const UColor &color ) {
	m_thumbColor = color;
}

extern Event W_Scrollbar_Positioned;

#endif
