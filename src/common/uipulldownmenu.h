#ifndef __UIPULLDOWNMENU_H__
#define __UIPULLDOWNMENU_H__

#include "uipopupmenu.h"

class uipull_describe {
public:
	str                           title;
	UColor                        m_highlightFgColor;
	UColor                        m_highlightBgColor;
	UColor                        m_fgColor;
	UColor                        m_bgColor;
	UIReggedMaterial             *m_material;
	UIReggedMaterial             *m_selectedMaterial;
	Container<uipopup_describe *> m_popupDesc;

	uipull_describe();
};

class UIPulldownMenu : public UIWidget {
protected:
	Container<uipull_describe *> m_desc;
	Listener                    *m_listener;
	int                          m_selected;
	UIPopupMenu                 *m_submenu;
	UColor                       m_highlightBgColor;
	UColor                       m_highlightFgColor;

public:
	UIPulldownMenu();
	~UIPulldownMenu();
	CLASS_PROTOTYPE( UIPulldownMenu );

	virtual void Draw( void );
	virtual void Realign( void );

	void             ChildKilled( Event *ev );
	void             MouseReleased( Event *ev );
	uipull_describe *getPulldown( str name );
	void             HighlightBGColor( Event *ev );
	void             HighlightFGColor( Event *ev );
	float            getDescWidth( uipull_describe *item );
	float            getDescHeight( uipull_describe *item );
	UIRect2D        *getAlignmentRect( UIRect2D *frame, UIWidget *widget );
	void             setHighlightFGColor( UColor color );
	void             setHighlightBGColor( UColor color );
	void             AddUIPopupDescribe( const char *title, uipopup_describe *desc );
	void             setPopupHighlightBGColor( str name, UColor color );
	void             setPopupHighlightFGColor( str name, UColor color );
	void             setPopupBGColor( str name, UColor color );
	void             setPopupFGColor( str name, UColor color );
	void             setPulldownShader( const char *name, UIReggedMaterial *shader );
	void             setSelectedPulldownShader( const char *name, UIReggedMaterial *shader );
	void             MouseDragged( Event *ev );
	void             MousePressed( Event *ev );
	void             Create( UIWidget *parent, Listener *listener, const UIRect2D &rect );
	void             CreateAligned( UIWidget *parent, Listener *listener );
};

inline void UIPulldownMenu::setHighlightFGColor( UColor color ) {
	m_highlightFgColor = color;
}

inline void UIPulldownMenu::setHighlightBGColor( UColor color ) {
	m_highlightBgColor = color;
}

#endif
