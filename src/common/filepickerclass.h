#ifndef __FILEPICKERCLASS_H__
#define __FILEPICKERCLASS_H__

#include "uilistctrl.h"

class UIFloatingWindow;

class FilePickerClass : public USignal {
protected:
	UIFloatingWindow *m_window;
	UIListCtrl       *m_listCtrl;
	str               m_currentPath;
	str               m_rootPath;
	str               m_extension;

	void SetupFiles( void );
	void GotoParentDirectory( void );
	void GotoSubDirectory( str subdir );
	void Initialize( const char *root_directory, const char *current_directory, const char *ext );
	void CloseWindow( void );

public:
	FilePickerClass();
	~FilePickerClass();
	CLASS_PROTOTYPE( FilePickerClass );

	virtual void FileSelected( str &currentDirectory, str &partialName, str &fullname );
	virtual void FileChosen( str &currentDirectory, str &partialName, str &fullname );

protected:
	void FileSelected( Event *ev );
	void FileChosen( Event *ev );

public:

	void Setup( const char *root_directory, const char *current_directory, const char *ext );
};

class FilePickerItem : public UIListCtrlItem {
protected:
	str m_strings[3];

public:
	FilePickerItem( str filename, str date, str size );

	virtual int  getListItemType( int index );
	virtual str  getListItemString( int index );
	virtual int  getListItemValue( int index );
	virtual void DrawListItem( int index, const UIRect2D &drawRect, bool selected );
};

#endif
