#ifndef __UILISTCTRL_H__
#define __UILISTCTRL_H__

#include "uilistbase.h"

class UIListCtrlItem;

class UIListCtrl : public UIListBase {
public:
	class columndef_t {
	public:
		str  m_title;
		int  m_name;
		int  m_width;
		bool m_numeric;
		bool m_reverseSort;
	};

protected:
	Container<UIListCtrlItem *> m_itemlist;
	Container<columndef_t>      m_columnlist;
	int                         m_resizingColumn;
	int                         m_resizeOffset;
	int                         m_clickTime;
	int                         m_clickItem;
	UIPoint2D                   m_clickPoint;
	int ( *m_comparefunction )( const UIListCtrlItem *i1, const UIListCtrlItem *i2, int columnname );

	static UIListCtrl *s_qsortobject;
	static int         s_qsortcolumn;
	static bool        s_qsortreverse;

public:
	CLASS_PROTOTYPE( UIListCtrl );

	virtual void FrameInitialized( void );
	virtual void Draw( void );
	UIListCtrl();
	virtual void DeleteAllItems( void );
	virtual void DeleteItem( int index );

	void            RemoveAllColumns( void );
	static int      StringNumberCompareFunction( const UIListCtrlItem *i1, const UIListCtrlItem *i2, int columnname );
	static int      QsortCompare( const void *e1, const void *e2 );
	static int      StringCompareFunction( const UIListCtrlItem *i1, const UIListCtrlItem *i2, int columnname );
	void            SetCompareFunction( int ( *func )( const UIListCtrlItem *i1, const UIListCtrlItem *i2, int columnname ) );
	int             getHeaderHeight( void );
	int             getNumItems( void ) { return m_itemlist.NumObjects(); }
	UIListCtrlItem *GetItem( int item );
	int             FindItem( UIListCtrlItem *item );
	void            SortByColumn( int column );
	void            AddItem( UIListCtrlItem *item );
	void            InsertItem( UIListCtrlItem *item, int position );
	void            AddColumn( str title, int name, int width, bool numeric, bool reverse_sort );
	void            OnSizeChanged( Event *ev );
	void            DrawColumns( void );
	void            MouseEntered( Event *ev );
	void            MousePressed( Event *ev );
	void            MouseReleased( Event *ev );
	void            MouseDragged( Event *ev );
	void            DrawContent( void );
};

inline void UIListCtrl::SetCompareFunction( int ( *func )( const UIListCtrlItem *i1, const UIListCtrlItem *i2, int columnname ) ) {
	m_comparefunction = func;
}

class UIListCtrlItem {
public:
	virtual ~UIListCtrlItem();
	virtual int  getListItemType( int index ) = 0;
	virtual str  getListItemString( int index ) = 0;
	virtual int  getListItemValue( int index ) = 0;
	virtual void DrawListItem( int index, const UIRect2D &drawRect, bool selected ) = 0;
};

inline UIListCtrlItem::~UIListCtrlItem() {
}

#endif
