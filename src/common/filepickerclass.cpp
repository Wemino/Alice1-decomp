#include "filepickerclass.h"
#include "uifloatingwindow.h"

void FilePickerClass::Initialize( const char *root_directory, const char *current_directory, const char *ext ) {
	m_rootPath = root_directory;
	if ( m_rootPath.length() > 1 && m_rootPath[m_rootPath.length() - 1] != '/' ) {
		m_rootPath += "/";
	}

	m_currentPath = current_directory;
	if ( m_currentPath.length() > 1 && m_currentPath[m_currentPath.length() - 1] != '/' ) {
		m_currentPath += "/";
	}

	m_extension = ext;
	SetupFiles();
}

void FilePickerClass::GotoParentDirectory( void ) {
	int i;

	if ( m_currentPath == m_rootPath ) {
		return;
	}

	i = m_currentPath.length() - 2;
	while ( i > 0 ) {
		if ( m_currentPath[i] == '/' ) {
			break;
		}
		i--;
	}

	if ( m_currentPath[i] == '/' ) {
		i++;
	}

	m_currentPath = str( m_currentPath, 0, i );
	SetupFiles();
}

void FilePickerClass::GotoSubDirectory( str subdir ) {
	m_currentPath += subdir;
	m_currentPath += "/";
	SetupFiles();
}

void FilePickerClass::FileChosen( Event *ev ) {
	UIListCtrlItem *item;

	item = m_listCtrl->GetItem( m_listCtrl->getCurrentItem() );
	str name = item->getListItemString( 0 );
	if ( name[0] == '[' ) {
		str dir;

		dir = str( name, 1, strlen( name.c_str() ) - 1 );
		GotoSubDirectory( dir );
	} else if ( name[0] == '.' ) {
		GotoParentDirectory();
	} else {
		str fullname;

		fullname = m_currentPath + name;
		FileChosen( m_currentPath, name, fullname );
	}
}

FilePickerClass::FilePickerClass() {
	m_window = new UIFloatingWindow;
	m_window->Create( NULL, UIRect2D( UIPoint2D( 100, 50 ), UISize2D( 400, 300 ) ), "File Picker", UBlue, UWhite );
	m_listCtrl = new UIListCtrl;
	UIWidget *childspace = m_window->m_childSpace;
	m_listCtrl->InitFrame( childspace, childspace->getClientFrame(), BORDER_NONE, "courier-14" );
	m_listCtrl->setBackgroundColor( UWhite, true );
	m_listCtrl->setForegroundColor( UBlack );
	m_listCtrl->AddColumn( "File Name", 0, 175, false, false );
	m_listCtrl->AddColumn( "Date", 1, 125, false, false );
	m_listCtrl->AddColumn( "Size", 2, 100, true, false );

	m_listCtrl->Connect( this, EV_UIListBase_ItemDoubleClicked, EV_UIListBase_ItemDoubleClicked );
	m_listCtrl->Connect( this, EV_UIListBase_ItemSelected, EV_UIListBase_ItemSelected );
	m_listCtrl->AllowActivate( true );
}

void FilePickerClass::Setup( const char *root_directory, const char *current_directory, const char *ext ) {
	Initialize( root_directory, current_directory, ext );
}

CLASS_DECLARATION( USignal, FilePickerClass, NULL ) {
	{ &EV_UIListBase_ItemSelected, &FilePickerClass::FileSelected },
	{ &EV_UIListBase_ItemDoubleClicked, &FilePickerClass::FileChosen },
	{ NULL, NULL }
};
void FilePickerClass::FileSelected( str &currentDirectory, str &partialName, str &fullname ) {
}

void FilePickerClass::FileChosen( str &currentDirectory, str &partialName, str &fullname ) {
}

void FilePickerClass::CloseWindow( void ) {
	PostEvent( EV_Remove, 0 );
}

FilePickerItem::FilePickerItem( str filename, str date, str size ) {
	m_strings[0] = filename;
	m_strings[1] = date;
	m_strings[2] = size;
}

int FilePickerItem::getListItemValue( int index ) {
	return atol( m_strings[index].c_str() );
}

int FilePickerItem::getListItemType( int index ) {
	return 0;
}

void FilePickerItem::DrawListItem( int index, const UIRect2D &drawRect, bool selected ) {
}


str FilePickerItem::getListItemString( int index ) {
	return m_strings[index];
}

FilePickerClass::~FilePickerClass() {
	if ( m_listCtrl ) {
		delete m_listCtrl;
		m_listCtrl = NULL;
	}

	if ( m_window ) {
		delete m_window;
		m_listCtrl = NULL;
	}
}

void FilePickerClass::SetupFiles( void ) {
	str    mappath;
	str    work;
	char **filenames;
	int    numfiles;
	int    i;

	m_listCtrl->DeleteAllItems();

	mappath = m_currentPath;
	if ( m_currentPath != m_rootPath ) {
		m_listCtrl->AddItem( new FilePickerItem( "..", "", "" ) );
	}

	filenames = FS_ListFiles( mappath.c_str(), "/", &numfiles );
	for ( i = 0; i < numfiles; i++ ) {
		char date[128];
		char size[128];

		if ( filenames[i][0] == '.' ) {
			continue;
		}

		work = "[";
		work += str( filenames[i] );
		work += "]";

		str fullname;

		fullname = mappath + filenames[i];
		FS_FileTime( fullname.c_str(), date, size );
		m_listCtrl->AddItem( new FilePickerItem( work, date, "" ) );
	}

	FS_FreeFileList( filenames );

	filenames = FS_ListFiles( mappath.c_str(), m_extension.c_str(), &numfiles );
	for ( i = 0; i < numfiles; i++ ) {
		char date[128];
		char size[128];
		str  fullname;

		work = str( filenames[i] );
		fullname = mappath + work;
		FS_FileTime( fullname.c_str(), date, size );
		m_listCtrl->AddItem( new FilePickerItem( work, date, size ) );
	}

	FS_FreeFileList( filenames );

	m_window->setTitle( mappath );
}

void FilePickerClass::FileSelected( Event *ev ) {
	UIListCtrlItem *item;

	item = m_listCtrl->GetItem( m_listCtrl->getCurrentItem() );
	str name = item->getListItemString( 0 );
	if ( ( name[0] != '[' ) && ( name[0] != '.' ) ) {
		str fullname;

		fullname = m_currentPath + name;
		FileSelected( m_currentPath, name, fullname );
	}
}
