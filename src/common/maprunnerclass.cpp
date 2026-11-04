#include "maprunnerclass.h"
#include "uipickfileclass.h"

void MapRunnerClass::FileChosen( str &currentDirectory, str &partialName, str &fullname ) {
	str command;

	command = "map " + str( fullname, 5, fullname.length() - 4 );
	command += "\n";
	Cbuf_AddText( command.c_str() );
	CloseWindow();
}

CLASS_DECLARATION( FilePickerClass, MapRunnerClass, NULL ) {
	{ NULL, NULL }
};

CLASS_DECLARATION( FilePickerClass, UIPickFileClass, NULL ) {
	{ NULL, NULL }
};
UIPickFileClass::~UIPickFileClass() {
	if ( m_retEvent ) {
		delete m_retEvent;
		m_retEvent = NULL;
	}
}


void PickFile( const char *filename, Listener *listener, Event *ev ) {
	str              dir;
	UIPickFileClass *picker;
	int              i;

	picker = new UIPickFileClass;
	picker->m_retEvent = new Event( *ev );
	picker->m_retObj = listener;
	if ( filename && *filename && strchr( filename, '/' ) ) {
		dir = filename;
		i = dir.length() - 1;
		while ( i > 0 ) {
			if ( dir[i] == '/' ) {
				break;
			}
			i--;
		}

		dir = str( dir, 0, i + 1 );
	} else {
		dir = "";
	}

	picker->Setup( "", dir.c_str(), ".*" );
}

void ViewSpawnerClass::FileChosen( str &currentDirectory, str &partialName, str &fullname ) {
	str command;

	command = "viewspawn " + fullname;
	command += "\n";
	Cbuf_AddText( command.c_str() );
	CloseWindow();
}

CLASS_DECLARATION( FilePickerClass, ViewSpawnerClass, NULL ) {
	{ NULL, NULL }
};

void UIPickFileClass::FileChosen( str &currentDirectory, str &partialName, str &fullname ) {
	if ( m_retObj ) {
		if ( m_retEvent ) {
			m_retEvent->AddString( fullname );
			m_retObj->ProcessEvent( m_retEvent );
			m_retEvent = NULL;
			m_retObj = NULL;
		}
	}

	CloseWindow();
}
