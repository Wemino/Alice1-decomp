#ifndef __UIWIDGET_H__
#define __UIWIDGET_H__

#include "uifont.h"
#include "listener.h"

#define WF_STRETCH_VERTICAL		0x01
#define WF_STRETCH_HORIZONTAL	0x02
#define WF_NOPARENTCLIP			0x04
#define WF_TILESHADER			0x08
#define WF_ALWAYS_BOTTOM		0x10
#define WF_ALWAYS_TOP			0x20
#define WF_NOPARENTADJUST		0x40

#define WA_LEFT					0x01
#define WA_RIGHT				0x02
#define WA_TOP					0x08
#define WA_BOTTOM				0x10
#define WA_CENTERX				0x20
#define WA_CENTERY				0x40

#define D_NONE			0
#define D_FROM_LEFT		1
#define D_FROM_RIGHT	2
#define D_FROM_BOTTOM	3
#define D_FROM_TOP		4
#define D_FROM_POINT	5

#define MOTION_IN	0
#define MOTION_OUT	1

#define JUSTIFY_CENTER	0
#define JUSTIFY_LEFT	1
#define JUSTIFY_RIGHT	2

#define JUSTIFY_TOP		0
#define JUSTIFY_VCENTER	1
#define JUSTIFY_BOTTOM	2

#define BOXSTYLE_FILL	1
#define BOXSTYLE_BORDER	2

#define BORDER_NONE				0
#define BORDER_3D				1
#define BORDER_INDENT			2
#define BORDER_OUTLINE			3

class UIPoint2D {
public:
	float x;
	float y;

	UIPoint2D();
	UIPoint2D( float x, float y );
	UIPoint2D &operator-=( const UIPoint2D &p );
	UIPoint2D &operator+=( const UIPoint2D &p );
};

inline UIPoint2D::UIPoint2D() {
}

inline UIPoint2D::UIPoint2D( float x, float y ) {
	this->x = x;
	this->y = y;
}

inline UIPoint2D &UIPoint2D::operator-=( const UIPoint2D &p ) {
	x -= p.x;
	y -= p.y;

	return *this;
}

inline UIPoint2D &UIPoint2D::operator+=( const UIPoint2D &p ) {
	x += p.x;
	y += p.y;

	return *this;
}

inline bool operator!=( const UIPoint2D &a, const UIPoint2D &b ) {
	return ( a.x != b.x || a.y != b.y );
}

inline UIPoint2D operator+( const UIPoint2D &a, const UIPoint2D &b ) {
	return UIPoint2D( a.x + b.x, a.y + b.y );
}

inline UIPoint2D operator-( const UIPoint2D &a, const UIPoint2D &b ) {
	return UIPoint2D( a.x - b.x, a.y - b.y );
}

class UISize2D {
public:
	float width;
	float height;

	UISize2D();
	UISize2D( float width, float height );
};

inline UISize2D::UISize2D() {
}

inline UISize2D::UISize2D( float width, float height ) {
	this->width = width;
	this->height = height;
}

class UIRect2D {
public:
	UIPoint2D pos;
	UISize2D  size;

	UIRect2D();
	UIRect2D( float x, float y, float width, float height );
	UIRect2D( const UIPoint2D &pos, const UISize2D &size );

	float     getMinX( void ) const;
	float     getMinY( void ) const;
	float     getMaxX( void ) const;
	float     getMaxY( void ) const;
	UIPoint2D getUpperLeft( void ) const;
	UIPoint2D getUpperRight( void ) const;
	UIPoint2D getLowerLeft( void ) const;
	UIPoint2D getLowerRight( void ) const;
	UIRect2D &operator=( const UIRect2D &r );
	bool      contains( float x, float y );
	bool      contains( const UIPoint2D &p );
};

inline UIRect2D::UIRect2D() {
}

inline UIRect2D::UIRect2D( float x, float y, float width, float height ) {
	pos.x = x;
	pos.y = y;
	size.width = width;
	size.height = height;
}

inline UIRect2D::UIRect2D( const UIPoint2D &pos, const UISize2D &size ) {
	this->pos = pos;
	this->size = size;
}

inline float UIRect2D::getMinX( void ) const {
	return pos.x;
}

inline float UIRect2D::getMinY( void ) const {
	return pos.y;
}

inline float UIRect2D::getMaxX( void ) const {
	return pos.x + size.width;
}

inline float UIRect2D::getMaxY( void ) const {
	return pos.y + size.height;
}

inline UIPoint2D UIRect2D::getUpperLeft( void ) const {
	return UIPoint2D( pos.x, pos.y );
}

inline UIPoint2D UIRect2D::getUpperRight( void ) const {
	return UIPoint2D( pos.x + size.width, pos.y );
}

inline UIPoint2D UIRect2D::getLowerLeft( void ) const {
	return UIPoint2D( pos.x, pos.y + size.height );
}

inline UIPoint2D UIRect2D::getLowerRight( void ) const {
	return UIPoint2D( pos.x + size.width, pos.y + size.height );
}

inline UIRect2D &UIRect2D::operator=( const UIRect2D &r ) {
	pos = r.pos;
	size = r.size;

	return *this;
}

inline bool UIRect2D::contains( float x, float y ) {
	return ( x >= getMinX() ) && ( x < getMaxX() ) && ( y >= getMinY() ) && ( y < getMaxY() );
}

inline bool UIRect2D::contains( const UIPoint2D &p ) {
	return ( p.x >= getMinX() ) && ( p.x < getMaxX() ) && ( p.y >= getMinY() ) && ( p.y < getMaxY() );
}

inline UIRect2D operator+( const UIRect2D &a, const UIPoint2D &b ) {
	UIRect2D r;
	float    y, width, height;

	y = a.pos.y + b.y;
	width = a.size.width;
	height = a.size.height;

	r.pos.x = a.pos.x + b.x;
	r.pos.y = y;
	r.size.width = width;
	r.size.height = height;

	return r;
}

class UIReggedMaterial;

class UConnection {
protected:
	Event                         m_inevent;
	Event                         m_outevent;
	Container<SafePtr<Listener> > m_listeners;
	Container<Event *>            m_events;

public:
	UConnection( Event &inevent, Event &outevent );

	bool SendEvent( Listener *source, Event &ev );
	bool MatchesEvent( Event &ev ) { return ev == m_inevent; }
	bool AddListener( Listener *object, Event &ev );
	bool RemoveListener( Listener *object );
};

class USignal : public Listener {
public:
	CLASS_PROTOTYPE( USignal );
	Container<UConnection *> m_connections;

	virtual ~USignal();

	bool SendSignal( Event &ev );
	bool Connect( Listener *object, Event &inevent, Event &outevent );
	bool Disconnect( Listener *object, Event &ev );
	bool Disconnect( Listener *object );
};

extern Event W_Destroyed;
extern Event W_SizeChanged;
extern Event W_FrameChanged;
extern Event W_OriginChanged;
extern Event W_Activated;
extern Event W_Deactivated;
extern Event W_RealignWidget;
extern Event W_Draw;
extern Event W_MouseExited;
extern Event W_MouseEntered;
extern Event W_LeftMouseDragged;
extern Event W_RightMouseDragged;
extern Event W_CenterMouseDragged;
extern Event W_MouseMoved;
extern Event W_LeftMouseDown;
extern Event W_LeftMouseUp;
extern Event W_RightMouseDown;
extern Event W_RightMouseUp;
extern Event W_CenterMouseDown;
extern Event W_CenterMouseUp;
extern Event W_AnyMouseDown;
extern Event W_AnyMouseUp;
extern Event EV_Layout_Shader;

extern str active_group;

class UIKeyCmd {
public:
	int m_key;
	int m_delay;
	int m_executeTime;
	str m_command;

	UIKeyCmd() : m_key( 0 ), m_delay( 0 ), m_executeTime( -1 ) {}
};

class UIWidget : public USignal {
	friend class UIWindowManager;
	friend class Menu;

protected:
	UIRect2D              m_frame;
	UIPoint2D             m_startingPos;
	UIPoint2D             m_origin;
	UIRect2D              m_screenFrame;
	UIPoint2D             m_screenOrigin;
	UIRect2D              m_clippedFrame;
	UIPoint2D             m_clippedOrigin;
	UColor                m_backgroundColor;
	UColor                m_foregroundColor;
	UBorderColor          m_border_color;
	int                   m_borderstyle;
	bool                  m_visible;
	bool                  m_enabled;
	UIFont               *m_font;
	UIWidget             *m_parent;
	Container<UIWidget *> m_children;
	str                   m_name;
	bool                  m_allowactivate;
	str                   m_cvarName;
	str                   m_cvarValue;
	str                   m_command;
	str                   m_mouseEnterCmd;
	str                   m_mouseExitCmd;
	int                   m_mouseEntered;
	Container<str *>      m_showCommands;
	Container<str *>      m_hideCommands;
	Container<UIKeyCmd *> m_keyCommands;
	Container<UIKeyCmd *> m_waitCommands;
	str                   m_title;
	float                 m_indent;
	float                 m_bottomIndent;

public:
	UIReggedMaterial *m_material;

protected:
	UIReggedMaterial *m_hoverMaterial;

public:
	bool m_mouseOver;

protected:
	int       m_direction;
	int       m_startDirection;
	int       m_motionType;
	float     m_motionDelay;
	float     m_motionStartTime;
	float     m_fadeInTime;
	float     m_alpha;
	float     m_screenAlpha;
	float     m_motionTime;
	UIPoint2D m_motionOrigin;
	str       m_stopSound;
	str       m_clickSound;
	int       m_align;
	int       m_flags;

public:
	bool m_dying;
	int  m_orderNumber;

protected:
	bool      m_noInput;
	int       m_fontJustifyHoriz;
	int       m_fontJustifyVert;
	float     m_fontAngle;
	float     m_fontScale;
	float     m_fontSpacingX;
	float     m_fontSpacingY;
	UIPoint2D m_fontPos;

public:
	str m_groupId;

protected:
	int m_staticShaderIndex;
	str m_staticShaderName;

public:
	bool m_noRescale;

protected:
	bool  m_nonScaled;
	float m_fadeOverlay;
	bool  m_forceScissor;
	bool  m_neverDraw;
	bool  m_inverseAlpha;
	bool  m_resetMotion;
	str   m_highlightTextWidget;
	void ( *m_commandHandler )( const char *, void * );

public:
	CLASS_PROTOTYPE( UIWidget );

	void setMouseOver( bool value ) { m_mouseOver = value; }
	UIWidget();
	virtual ~UIWidget();
	virtual void Draw( void );
	virtual void FrameInitialized( void );
	virtual void AlignPosition( void );
	virtual void Shutdown( void );
	virtual void InitFrame( UIWidget *parent, float x, float y, float w, float h, int border, const char *font );
	void         InitFrame( UIWidget *parent, const UIRect2D &rect, int border, const char *font );
	void         SetMaterial( UIReggedMaterial *mat );
	virtual void setShow( bool visible );
	virtual void setBackgroundColor( const UColor &color, bool setbordercolor );
	virtual void setForegroundColor( const UColor &color );
	virtual void setBackgroundAlpha( float alpha ) { m_alpha = alpha; }
	virtual int  KeyEvent( int key, int time );
	virtual void CharEvent( int ch );
	virtual void UpdateData( void );
	virtual void UpdateUIElement( void );
	virtual void LinkCvar( str cvarname );
	virtual void Realign( void );
	virtual void Print( const char *text ) {}
	void         LayoutShowIfAlive( Event *ev );

	UIWidget    *getParent( void );
	bool         getShow( void );
	bool         IsVisible( void ) { return m_visible; }
	bool         IsDying( void ) { return m_dying; }
	void         setNoRescale( bool noRescale ) { m_noRescale = noRescale; }
	int          isDying( void ) { return m_dying; }
	bool         CanActivate( void );
	void         AllowActivate( bool allow );
	void         setTitle( str title );
	const char  *getTitle( void );
	int          isAlwaysOnBottom( void );
	void         setName( str name );
	void         LayoutNeverdraw( Event *ev );
	void         LayoutNoinput( Event *ev );
	int          getDirection( void );
	void         setDirection( int direction );
	float        getMotionTime( void );
	void         ExecuteShowCommands( void );
	void         ExecuteHideCommands( void );
	void         setMotionTime( float time );
	void         setMotionOrigin( float x, float y );
	void         setFontAngle( float value );
	void         setFontScale( float value );
	void         setFontSpacing( float x, float y );
	void         setFontPos( float x, float y );
	void         setFadeOverlay( float value );
	void         setMotionDelay( float value );
	UColor       getForegroundColor( void );
	float        getTitleWidth( void );
	void         setMotionType( int value );
	void         setHoverShader( UIReggedMaterial *material );
	int          getMotionType( void );
	int          getOrderNumber( void );
	void         setBorderColor( const UBorderColor &color );
	int          getBorderStyle( void );
	void         setBorderStyle( int style );
	void         setAlwaysOnBottom( bool always );
	void         setAlwaysOnTop( bool always );
	void         setParent( UIWidget *parent );
	bool         addChild( UIWidget *child );
	void         BringToFront( void );
	static void  SplitWidgets( Container<UIWidget *> *list, Container<UIWidget *> *bottom, Container<UIWidget *> *middle, Container<UIWidget *> *top );
	static void  CombineWidgets( Container<UIWidget *> *list, Container<UIWidget *> *bottom, Container<UIWidget *> *middle, Container<UIWidget *> *top );
	static void  ArrangeWidgetList( Container<UIWidget *> *list );
	UIWidget    *getFirstChild( void );
	bool         isEnabled( void );
	UIWidget    *getNextSibling( void );
	void         ActivateOrder( void );
	void         BringToFrontPropogated( void );
	UIWidget    *getNextChild( UIWidget *widget );
	UIWidget    *getPrevChild( UIWidget *widget );
	UIWidget    *getPrevSibling( UIWidget *widget );
	UIWidget    *getPrevSibling( void );
	bool         removeChild( UIWidget *child );
	void         Print( UIFont *font, float x, float y, const char *text, int maxlen, float angle, float hspacing, float vspacing, float sx, float sy );
	void         PrintJustified( UIFont *font, const UIRect2D &rect, int horz, int vert, const char *text, float angle, float hspacing, float vspacing, float sx, float sy );
	void         DrawTitle( float x, float y );
	float        getTitleHeight( void );
	void         setOrigin( const UIPoint2D &origin );
	void         PropogateCoordinateSystem( void );
	UIWidget    *getLastSibling( void );
	UIWidget    *FindWidget( str name );
	UIWidget    *findSibling( str name );
	UIRect2D     getFrame( void );
	void         Display( const UIRect2D &drawframe, float parent_alpha );
	UColor       getBackgroundColor( void );
	UBorderColor getBorderColor( void );
	UISize2D     getSize( void );
	UIPoint2D    getOrigin( void );
	UIPoint2D    getLocalPoint( const UIPoint2D &pos );
	UIPoint2D    getGlobalPoint( const UIPoint2D &pos );
	UIRect2D     getClientFrame( void );
	void         setFrame( const UIRect2D &rect );
	void         setSize( const UISize2D &size );
	const char  *getName( void );
	void         DrawPicStretched( float x, float y, float w, float h, float s1, float t1, float s2, float t2, int handle );
	void         DrawPicTiled( float x, float y, float w, float h, int handle );
	void         set2D( void );
	bool         SendSignal( Event &event );
	const char  *getLinkCvarName( void );
	bool         getNoRescale( void );
	float        TransformPtX( float x );
	float        TransformPtY( float y );
	UIWidget    *FindResponder( const UIPoint2D &pos );
	void         LayoutNoParentAdjustment( Event *ev );
	void         LayoutNoParentClipping( Event *ev );
	void         LayoutInverseAlpha( Event *ev );
	void         LayoutForceScissor( Event *ev );
	void         LayoutSize( Event *ev );
	void         OnSizeChanged( Event *ev );
	void         Hide( Event *ev );
	void         NoRescaleEvent( Event *ev );
	bool         IsActive( void );
	void         InitializeCommandHandler( void ( *fcn )( const char *, void * ) );
	UIWidget    *IsThisOrChildActive( void );
	void         DrawBox( float x, float y, float w, float h, const UColor &color, float alpha );
	void         Draw3DBox( float x, float y, float w, float h, bool t, const UBorderColor &border, float alpha );
	void         DrawBoxWithSolidBorder( const UIRect2D &r, const UColor &inside, const UColor &outside, int size, int style, float alpha );
	void         DrawBox( const UIRect2D &r, const UColor &color, float alpha );
	void         DrawMac3DBox( const UIRect2D &rect, bool indent, const UBorderColor &color, int inset, float alpha );
	void         Draw3DBox( const UIRect2D &rect, bool indent, const UBorderColor &color, float alpha );
	void         setFont( const char *which );
	void         setFontJustify( const char *horiz, const char *vert );
	void         Enable( void );
	void         Disable( void );
	void         LinkCommand( str text );
	void         LinkMouseEnterCmd( str text );
	void         LinkMouseExitCmd( str text );
	void         LayoutOrderNumber( Event *ev );
	void         LayoutName( Event *ev );
	void         LayoutGroupId( Event *ev );
	void         LayoutFont( Event *ev );
	void         LayoutFadeIn( Event *ev );
	void         LayoutFadeOverlay( Event *ev );
	void         LayoutClickSound( Event *ev );
	void         LayoutStopSound( Event *ev );
	void         LayoutInitData( Event *ev );
	void         LayoutMotionDelay( Event *ev );
	void         LayoutLinkCvar( Event *ev );
	void         LayoutFontJustify( Event *ev );
	void         LayoutFontAngle( Event *ev );
	void         LayoutFontScale( Event *ev );
	void         LayoutFontSpacing( Event *ev );
	void         LayoutFontPos( Event *ev );
	void         LayoutShader( Event *ev );
	void         LayoutTileShader( Event *ev );
	void         LayoutHoverShader( Event *ev );
	void         LayoutShowCvar( Event *ev );
	void         LayoutStaticShader( Event *ev );
	void         LayoutHighlightTextWidget( Event *ev );
	void         EnableEvent( Event *ev );
	void         DisableEvent( Event *ev );
	void         AllowActivateEvent( Event *ev );
	void         LayoutStuffCommand( Event *ev );
	void         LayoutMouseEnterCmd( Event *ev );
	void         LayoutMouseExitCmd( Event *ev );
	void         LayoutBgColor( Event *ev );
	void         LayoutFgColor( Event *ev );
	void         LayoutBorderColor( Event *ev );
	void         LayoutBorderStyle( Event *ev );
	void         LayoutStretch( Event *ev );
	void         LayoutRect( Event *ev );
	void         LayoutTitle( Event *ev );
	void         LayoutAliasCache( Event *ev );
	void         LayoutDirection( Event *ev );
	void         LayoutAlign( Event *ev );
	void         ResetMotion( int type );
	void         Motion( void );
	void         ShowCommand( Event *ev );
	void         HideCommand( Event *ev );
	void         KeyCommand( Event *ev );
	void         LinkWaitCommand( str command, int time );
	void         LayoutWaitCommand( Event *ev );
	void         LayoutTriggerWait( Event *ev );
	void         LayoutResetMotion( Event *ev );
	void         EnableGroup( Event *ev );
	void         DisableGroup( Event *ev );
	void         ActivateGroup( Event *ev );
	UIPoint2D    MouseEventToClientPoint( Event *ev );
};

inline void UIWidget::InitFrame( UIWidget *parent, const UIRect2D &rect, int border, const char *font ) {
	InitFrame( parent, rect.pos.x, rect.pos.y, rect.size.width, rect.size.height, border, font );
}

inline void UIWidget::SetMaterial( UIReggedMaterial *mat ) {
	m_material = mat;
}

inline int UIWidget::isAlwaysOnBottom( void ) {
	return (unsigned char)( (unsigned int)m_flags >> 4 ) & 1;
}

inline void UIWidget::setFontAngle( float value ) {
	m_fontAngle = value;
}

inline void UIWidget::setFontScale( float value ) {
	m_fontScale = value;
}

inline void UIWidget::setFontSpacing( float x, float y ) {
	m_fontSpacingX = x;
	m_fontSpacingY = y;
}

inline void UIWidget::setFontPos( float x, float y ) {
	m_fontPos.x = x;
	m_fontPos.y = y;
}

inline void UIWidget::setFadeOverlay( float value ) {
	m_fadeOverlay = value;
}

inline void UIWidget::setMotionDelay( float value ) {
	m_motionDelay = value;
}

inline void UIWidget::setHoverShader( UIReggedMaterial *material ) {
	m_hoverMaterial = material;
}

class UIWidgetContainer : public UIWidget {
public:
	UIWidgetContainer();
	CLASS_PROTOTYPE( UIWidgetContainer );

	virtual void Realign( void );
	virtual void AlignPosition( void );
	virtual void Draw( void );

	UColor m_bgFill;
	int    m_fullscreen;
	int    m_vidMode;
	int    m_currentOrderNumber;
	int    m_maxOrderNumber;
	bool   m_controller;

	int          getVidMode( void ) { return m_vidMode; }
	int          getFullscreen( void ) { return m_fullscreen; }
	bool         getController( void ) { return m_controller; }
	virtual void setShow( bool visible );
	UIWidget    *SetActiveWidgetOrderNum( int num );
	void         SetActiveWidgetOrderNum( UIWidget *widget );
	UIWidget    *GetNextWidgetInOrder( void );
	UIWidget    *GetPrevWidgetInOrder( void );
	void         SetLastActiveWidgetOrderNum( void );
	void         SetBGFill( Event *ev );
	void         SetFullscreen( Event *ev );
	void         SetVidMode( Event *ev );
};

void SetColor( const UColor &color, float alpha );

#endif
