#ifndef __UIMULTILINEEDIT_H__
#define __UIMULTILINEEDIT_H__

#include "uiwidget.h"
#include "ulist.h"
#include "uivertscroll.h"

class UIMultiLineEditPoint {
public:
	int line;
	int column;
};

class UIMultiLineEdit : public UIWidget {
	friend class UINotepad;

protected:
	UIMultiLineEditPoint m_selectionStart;
	UIMultiLineEditPoint m_selectionEnd;
	UIPoint2D            m_dragPoint;
	UList<str>           m_lines;
	UIVertScroll        *m_vertScroll;
	int                  m_mouseState;
	bool                 m_extendSelection;
	bool                 m_editable;
	bool                 m_modified;

public:
	UIMultiLineEdit();
	CLASS_PROTOTYPE( UIMultiLineEdit );

	virtual void Draw( void );
	virtual void FrameInitialized( void );
	virtual int  KeyEvent( int key, int time );
	virtual void CharEvent( int ch );

	void SortSelection( UIMultiLineEditPoint **first, UIMultiLineEditPoint **second );
	bool IsSelectionEmpty( void );
	void EnsureSelectionPointVisible( UIMultiLineEditPoint *pos );
	void BoundSelectionPoint( UIMultiLineEditPoint *pos );
	void MouseDown( Event *ev );
	void MouseUp( Event *ev );
	void MouseDragged( Event *ev );
	void DragTimer( Event *ev );
	void SizeChanged( Event *ev );
	void SetEdit( Event *ev );
	void UpdateCvarEvent( Event *ev );
	void PointToSelectionPoint( const UIPoint2D &point, UIMultiLineEditPoint *selection );
	str &LineFromLineNumber( int line, bool restore );
	void getData( str &data );
	void setData( const char *text );
	void Empty( void );
	void CopySelection( void );
	void PasteSelection( void );
	void DeleteSelection( void );
	void getCaretPoint( UIPoint2D *pos );
	void setModified( bool value );
	bool isModified( void );
};

inline void UIMultiLineEdit::setModified( bool value ) {
	m_modified = value;
}

inline bool UIMultiLineEdit::isModified( void ) {
	return m_modified;
}

#endif
