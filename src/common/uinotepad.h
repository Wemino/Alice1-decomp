#ifndef __UINOTEPAD_H__
#define __UINOTEPAD_H__

#include "uimultilineedit.h"
#include "uifloatingwindow.h"

class UINotepad;
class uipopup_describe;
class UIStatusBar;
class UIPulldownMenu;

class UINotepadEdit : public UIMultiLineEdit {
protected:
	UINotepad *m_notepad;

public:
	CLASS_PROTOTYPE( UINotepadEdit );

	virtual void CharEvent( int ch );
	void         setNotepad( UINotepad *notepad );
	bool         GotoLine( int line );
	bool         FindText( const char *text, int offset );
	void         MousePressed( Event *ev );
};

#define TEXT_NONE			0
#define TEXT_GOTO			1
#define TEXT_FIND			2
#define TEXT_SAVEAS			3
#define TEXT_MESSAGE		4
#define TEXT_CLOSECONFIRM	5

class UINotepad : public UIFloatingWindow {
	friend class UINotepadEdit;

protected:
	class textinput_s {
	public:
		str text;
	};

	class timedmessage_s {
	public:
		int time;
		str message;
	};

	Container<Container<uipopup_describe *> *> m_popupLists;
	int                                        m_textState;
	textinput_s                                m_textInput;
	timedmessage_s                             m_timedMessage;
	str                                        m_lastFind;
	str                                        m_fileName;
	UINotepadEdit                             *m_edit;
	UIStatusBar                               *m_status;
	UIPulldownMenu                            *m_menu;

public:
	UINotepad();
	~UINotepad();
	bool Create( UIWidget *parent, const UIRect2D &rect, const char *filename );
	CLASS_PROTOTYPE( UINotepad );

	virtual void Draw( void );
	void         TimeMessage( const char *message, int time );
	void         ChildSizeChanged( Event *ev );
	void         setFileName( const char *name );
	bool         OpenFile( const char *name );
	bool         OpenFile( Event *ev );
	bool         ProcessControlEvents( int key );
	bool         ProcessCharEvent( int ch );
	void         SaveAs( Event *ev );
	void         Open( Event *ev );
	void         ClosePressed( Event *ev );
	void         OnCut( Event *ev );
	void         OnGoto( Event *ev );
	void         OnCopy( Event *ev );
	void         OnPaste( Event *ev );
	void         OnFind( Event *ev );
	void         Save( Event *ev );
};

extern Event W_Notepad_ChildSizeChanged;

#endif
