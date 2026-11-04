#include "uiwindowmanager.h"
#include "uipulldownmenu.h"

Event EV_UIPulldownMenuContainer_AddPopup( "addpopup", EV_DEFAULT, "ssss", "menuname title type string", "Adds a popup to the list box.\nmenuname - the name of the menu to add this to\ntitle - the string to display\ntype - type of item this is (command,cvar,event_name)\nstring - the data that corresponds to the correct type\n" );
Event EV_UIPulldownMenuContainer_MenuShader( "menushader", EV_DEFAULT, "ss", "menuname shader", "Adds a menu to the container and sets the shader.\nmenuname - the name of the menu to add this to\nshader - the string to display" );
Event EV_UIPulldownMenuContainer_SelectedMenuShader( "selmenushader", EV_DEFAULT, "ss", "menuname shader", "Adds a menu to the container and sets the shader when it's selected.\nmenuname - the name of the menu to add this to\nshader - the string to display" );
Event EV_UIPulldownMenuContainer_PopupHighlightFGColor( "popup_highlight_fgcolor", EV_DEFAULT, "sffff", "menu r g b a", "Set the highlight background color of the popup menumenuname - the name of the popup menu to color\n" );
Event EV_UIPulldownMenuContainer_HighlightBGColor( "highlight_bgcolor", EV_DEFAULT, "sffff", "menu r g b a", "Set the highlight foreground color of the pulldown menumenuname - the name of the popup menu to color\n" );
Event EV_UIPulldownMenuContainer_HighlightFGColor( "highlight_fgcolor", EV_DEFAULT, "sffff", "menu r g b a", "Set the highlight background color of the pulldown menumenuname - the name of the popup menu to color\n" );
Event EV_UIPulldownMenuContainer_PopupHighlightBGColor( "popup_highlight_bgcolor", EV_DEFAULT, "sffff", "menu r g b a", "Set the highlight foreground color of the popup menumenuname - the name of the popup menu to color\n" );
Event EV_UIPulldownMenuContainer_PopupFGColor( "popup_fgcolor", EV_DEFAULT, "sffff", "menu r g b a", "Set the background color of the popup menumenuname - the name of the popup menu to color\n" );
Event EV_UIPulldownMenuContainer_PopupBGColor( "popup_bgcolor", EV_DEFAULT, "sffff", "menu r g b a", "Set the foreground color of the popup menumenuname - the name of the popup menu to color\n" );

class UIPulldownMenuContainer : public UIWidget {
protected:
	Container<uipopup_describe *> m_popupDescs;
	Container<char *>             m_popupData;
	UIPulldownMenu               *m_pulldown;

public:
	UIPulldownMenuContainer();
	virtual ~UIPulldownMenuContainer();
	CLASS_PROTOTYPE( UIPulldownMenuContainer );

	virtual void FrameInitialized( void );
	virtual void setBackgroundColor( const UColor &color, bool setbordercolor );
	virtual void setBackgroundAlpha( float f );
	virtual void setForegroundColor( const UColor &color );
	void         AddPopup( Event *ev );
	void         SetMenuShader( Event *ev );
	void         SetSelectedMenuShader( Event *ev );
	void         SetPopupHighlightFGColor( Event *ev );
	void         SetPopupHighlightBGColor( Event *ev );
	void         SetPopupBGColor( Event *ev );
	void         SetPopupFGColor( Event *ev );
	void         SetHighlightBGColor( Event *ev );
	void         SetHighlightFGColor( Event *ev );
};

CLASS_DECLARATION( UIWidget, UIPulldownMenuContainer, NULL ) {
	{ &EV_UIPulldownMenuContainer_AddPopup, &UIPulldownMenuContainer::AddPopup },
	{ &EV_UIPulldownMenuContainer_MenuShader, &UIPulldownMenuContainer::SetMenuShader },
	{ &EV_UIPulldownMenuContainer_SelectedMenuShader, &UIPulldownMenuContainer::SetSelectedMenuShader },
	{ &EV_UIPulldownMenuContainer_PopupHighlightFGColor, &UIPulldownMenuContainer::SetPopupHighlightFGColor },
	{ &EV_UIPulldownMenuContainer_PopupHighlightBGColor, &UIPulldownMenuContainer::SetPopupHighlightBGColor },
	{ &EV_UIPulldownMenuContainer_PopupFGColor, &UIPulldownMenuContainer::SetPopupFGColor },
	{ &EV_UIPulldownMenuContainer_PopupBGColor, &UIPulldownMenuContainer::SetPopupBGColor },
	{ &EV_UIPulldownMenuContainer_HighlightFGColor, &UIPulldownMenuContainer::SetHighlightFGColor },
	{ &EV_UIPulldownMenuContainer_HighlightBGColor, &UIPulldownMenuContainer::SetHighlightBGColor },
	{ NULL, NULL }
};

void UIPulldownMenuContainer::FrameInitialized( void ) {
	AllowActivate( false );
	m_pulldown->setBackgroundColor( m_backgroundColor, true );
	m_pulldown->setForegroundColor( m_foregroundColor );
}

void UIPulldownMenuContainer::setBackgroundAlpha( float f ) {
	m_alpha = f;
	m_pulldown->setBackgroundAlpha( f );
}

void UIPulldownMenuContainer::setBackgroundColor( const UColor &color, bool setbordercolor ) {
	UIWidget::setBackgroundColor( color, setbordercolor );
	m_pulldown->setBackgroundColor( color, setbordercolor );
}

void UIPulldownMenuContainer::setForegroundColor( const UColor &color ) {
	UIWidget::setForegroundColor( color );
	m_pulldown->setForegroundColor( color );
}

UIPulldownMenuContainer::UIPulldownMenuContainer() {
	m_pulldown = new UIPulldownMenu;
	m_pulldown->CreateAligned( this, this );
}

void UIPulldownMenuContainer::AddPopup( Event *ev ) {
	str               menuname = ev->GetString( 1 );
	str               title = ev->GetString( 2 );
	str               type = ev->GetString( 3 );
	str               string = ev->GetString( 4 );
	int               t;
	char             *data;
	uipopup_describe *desc;

	t = UI_PopupTypeStringToInt( type );
	data = new char[string.length() + 1];
	strcpy( data, string.c_str() );
	desc = new uipopup_describe( title, t, data, NULL );

	m_popupData.AddObject( data );
	m_popupDescs.AddObject( desc );
	m_pulldown->AddUIPopupDescribe( menuname.c_str(), desc );
}

void UIPulldownMenuContainer::SetMenuShader( Event *ev ) {
	str               menuname = ev->GetString( 1 );
	str               shader = ev->GetString( 2 );
	UIReggedMaterial *material;

	material = uWinMan.RegisterShader( shader );
	m_pulldown->setPulldownShader( menuname.c_str(), material );
}

void UIPulldownMenuContainer::SetSelectedMenuShader( Event *ev ) {
	str               menuname = ev->GetString( 1 );
	str               shader = ev->GetString( 2 );
	UIReggedMaterial *material;

	material = uWinMan.RegisterShader( shader );
	m_pulldown->setSelectedPulldownShader( menuname.c_str(), material );
}

void UIPulldownMenuContainer::SetPopupHighlightFGColor( Event *ev ) {
	str   menuname;
	float r;
	float g;
	float b;
	float a;

	menuname = ev->GetString( 1 );
	r = ev->GetFloat( 2 );
	g = ev->GetFloat( 3 );
	b = ev->GetFloat( 4 );
	a = ev->GetFloat( 5 );
	m_pulldown->setPopupHighlightFGColor( menuname, UColor( r, g, b, a ) );
}

void UIPulldownMenuContainer::SetPopupHighlightBGColor( Event *ev ) {
	str   menuname;
	float r;
	float g;
	float b;
	float a;

	menuname = ev->GetString( 1 );
	r = ev->GetFloat( 2 );
	g = ev->GetFloat( 3 );
	b = ev->GetFloat( 4 );
	a = ev->GetFloat( 5 );
	m_pulldown->setPopupHighlightBGColor( menuname, UColor( r, g, b, a ) );
}

void UIPulldownMenuContainer::SetHighlightFGColor( Event *ev ) {
	float r;
	float g;
	float b;
	float a;

	r = ev->GetFloat( 1 );
	g = ev->GetFloat( 2 );
	b = ev->GetFloat( 3 );
	a = ev->GetFloat( 4 );
	m_pulldown->setHighlightFGColor( UColor( r, g, b, a ) );
}

void UIPulldownMenuContainer::SetHighlightBGColor( Event *ev ) {
	float r;
	float g;
	float b;
	float a;

	r = ev->GetFloat( 1 );
	g = ev->GetFloat( 2 );
	b = ev->GetFloat( 3 );
	a = ev->GetFloat( 4 );
	m_pulldown->setHighlightBGColor( UColor( r, g, b, a ) );
}

void UIPulldownMenuContainer::SetPopupBGColor( Event *ev ) {
	str   menuname;
	float r;
	float g;
	float b;
	float a;

	menuname = ev->GetString( 1 );
	r = ev->GetFloat( 2 );
	g = ev->GetFloat( 3 );
	b = ev->GetFloat( 4 );
	a = ev->GetFloat( 5 );
	m_pulldown->setPopupBGColor( menuname, UColor( r, g, b, a ) );
}

void UIPulldownMenuContainer::SetPopupFGColor( Event *ev ) {
	str   menuname;
	float r;
	float g;
	float b;
	float a;

	menuname = ev->GetString( 1 );
	r = ev->GetFloat( 2 );
	g = ev->GetFloat( 3 );
	b = ev->GetFloat( 4 );
	a = ev->GetFloat( 5 );
	m_pulldown->setPopupFGColor( menuname, UColor( r, g, b, a ) );
}

UIPulldownMenuContainer::~UIPulldownMenuContainer() {
	int               i;
	int               num;
	uipopup_describe *desc;
	char             *data;

	num = m_popupDescs.NumObjects();
	for ( i = num; i > 0; i-- ) {
		desc = m_popupDescs.ObjectAt( i );
		m_popupDescs.RemoveObjectAt( i );
		if ( desc ) {
			delete desc;
		}
	}

	num = m_popupData.NumObjects();
	for ( i = num; i > 0; i-- ) {
		data = m_popupData.ObjectAt( i );
		m_popupData.RemoveObjectAt( i );
		if ( data ) {
			delete data;
		}
	}
}
